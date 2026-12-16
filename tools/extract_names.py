#!/usr/bin/env python3
"""Extract recoverable names from a stripped Nintendo DS ROM.

This is a read-only companion for a ds-decomp/dsd project.  It does not edit
symbols.txt, source files, delinks, or any build file.  It only writes its
report to a new output directory.

What it recovers
----------------
* C++ RTTI type names in the ARM9 binary (Itanium mangling).
* CodeWarrior local-type RTTI suffixes, which embed the enclosing function
  name (e.g. ``...::GetLocationForMatchFunc$20718OccupationGrid_cpp``).
* Assert metadata: expression, source file, function name, line number.
* Structurally valid Itanium vtables: typeinfo pointer + function pointers.
* SDK/library build-info strings.
* Optional: names that ``dsd sig apply --all --dry`` would apply, without
  applying them.

Usage
-----
    python3 tools/extract_names.py
    python3 tools/extract_names.py --config config/c5sp/arm9/config.yaml \
                                   --output progress/extracted_names
"""

from __future__ import annotations

import argparse
import bisect
import csv
import json
import os
import re
import shutil
import struct
import subprocess
import sys
from collections import Counter, defaultdict
from dataclasses import dataclass, field
from pathlib import Path

try:
    import yaml
except ImportError:  # pragma: no cover - yaml is normally available
    yaml = None


ROOT = Path(__file__).resolve().parent.parent
DEFAULT_CONFIG = ROOT / "config" / "c5sp" / "arm9" / "config.yaml"
DEFAULT_OUTPUT = ROOT / "progress" / "extracted_names"

RTTI_RE = re.compile(rb"N[0-9][^\x00\r\n]{2,300}E\x00")
ASSERT_RE = re.compile(rb"Assertion \([^\x00]{0,240}")
SDK_RE = re.compile(rb"\[SDK\+[^\]]{1,120}\]")
SYM_RE = re.compile(
    r"^(?P<name>\S+)\s+kind:(?P<kind>\w+)\((?P<attrs>[^)]*)\)\s+"
    r"addr:(?P<addr>0x[0-9a-fA-F]+)(?P<tail>.*)$"
)
SECTION_RE = re.compile(
    r"^\s*(?P<name>\.\w+)\s+start:(?P<start>0x[0-9a-fA-F]+)\s+"
    r"end:(?P<end>0x[0-9a-fA-F]+)\s+kind:code\b"
)
LOCAL_SUFFIX_RE = re.compile(r"\$(?P<suffix>\d+)(?P<file>[A-Za-z0-9_]+)_(?P<ext>cpp|c)$")


# ---------------------------------------------------------------------------
# data model


@dataclass
class Symbol:
    name: str
    kind: str
    addr: int
    size: int | None
    attrs: str
    module: str


@dataclass
class Module:
    name: str
    path: Path
    base: int
    code_ranges: list[tuple[int, int]]
    symbols_path: Path | None
    delinks_path: Path | None
    symbols: list[Symbol] = field(default_factory=list)
    data: bytes = b""
    _index: dict[int, list[int]] | None = None

    def load(self) -> "Module":
        self.data = self.path.read_bytes()
        self.symbols = parse_symbols(self.symbols_path, self.name) if self.symbols_path else []
        return self

    @property
    def end(self) -> int:
        return self.base + len(self.data)

    def index(self) -> dict[int, list[int]]:
        if self._index is None:
            idx: dict[int, list[int]] = defaultdict(list)
            data = self.data
            for off in range(0, len(data) - 3, 4):
                value = struct.unpack_from("<I", data, off)[0]
                idx[value].append(self.base + off)
            self._index = idx
        return self._index

    def refs(self, value: int) -> list[int]:
        return self.index().get(value, [])

    def read_u32(self, addr: int) -> int | None:
        off = addr - self.base
        if 0 <= off <= len(self.data) - 4:
            return struct.unpack_from("<I", self.data, off)[0]
        return None

    def read_cstring(self, addr: int, max_len: int = 400) -> str | None:
        off = addr - self.base
        if not (0 <= off < len(self.data)):
            return None
        end = self.data.find(b"\x00", off, min(len(self.data), off + max_len))
        if end < 0:
            return None
        raw = self.data[off:end]
        if not raw or any(b < 0x20 or b > 0x7E for b in raw):
            return None
        return raw.decode("ascii")

    def is_code(self, addr: int) -> bool:
        return any(lo <= addr < hi for lo, hi in self.code_ranges)

    def is_data_addr(self, addr: int) -> bool:
        return self.base <= addr < self.end and not self.is_code(addr)

    def find_function(self, addr: int) -> Symbol | None:
        funcs = [s for s in self.symbols if s.kind == "function"]
        if not funcs:
            return None
        starts = [s.addr for s in funcs]
        i = bisect.bisect_right(starts, addr) - 1
        if i < 0:
            return None
        sym = funcs[i]
        if sym.size:
            return sym if sym.addr <= addr < sym.addr + sym.size else None
        if sym.addr == addr:
            return sym
        # size=0/unknown: use the next function as the upper bound.
        if i + 1 < len(funcs) and sym.addr <= addr < funcs[i + 1].addr:
            return sym
        return None


@dataclass
class RttiEntry:
    module: Module
    mangled: str
    name: str
    address: int
    kind: str = "class"  # class | local_type | cxxabi
    typeinfo: int | None = None
    vtable: int | None = None
    offset_to_top: int | None = None
    vfuncs: list[int] = field(default_factory=list)
    vtable_refs: list[int] = field(default_factory=list)
    enclosing_function: str | None = None
    enclosing_address: int | None = None
    rtti_suffix: int | None = None
    source_file: str | None = None


@dataclass
class FunctionName:
    address: int
    current_name: str
    recovered_name: str
    qualified_name: str
    confidence: str  # high | signature | derived
    evidence: str
    module: str
    source_file: str | None = None
    line: int | None = None
    rtti_suffix: int | None = None
    suggested_name: str | None = None


# ---------------------------------------------------------------------------
# loading


def load_yaml(path: Path):
    text = path.read_text(encoding="utf-8")
    if yaml is not None:
        return yaml.safe_load(text)
    # Tiny fallback for the handful of scalar keys this script needs.
    out: dict[str, str] = {}
    for line in text.splitlines():
        m = re.match(r"^([A-Za-z0-9_]+):\s*(.+?)\s*$", line)
        if m and not m.group(2).startswith(("[", "{")):
            out[m.group(1)] = m.group(2).strip("'\"")
    return out


def parse_symbols(path: Path | None, module: str) -> list[Symbol]:
    if not path or not path.exists():
        return []
    symbols: list[Symbol] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        m = SYM_RE.match(line.strip())
        if not m:
            continue
        attrs = m.group("attrs")
        size = None
        sm = re.search(r"\bsize=(0x[0-9a-fA-F]+)", attrs)
        if sm:
            size = int(sm.group(1), 16)
        symbols.append(
            Symbol(
                name=m.group("name"),
                kind=m.group("kind"),
                addr=int(m.group("addr"), 16),
                size=size,
                attrs=m.group("attrs") + m.group("tail").strip(),
                module=module,
            )
        )
    symbols.sort(key=lambda s: s.addr)
    return symbols


def parse_code_ranges(path: Path | None) -> list[tuple[int, int]]:
    if not path or not path.exists():
        return []
    ranges: list[tuple[int, int]] = []
    for line in path.read_text(encoding="utf-8").splitlines():
        m = SECTION_RE.match(line)
        if m:
            ranges.append((int(m.group("start"), 16), int(m.group("end"), 16)))
    return ranges


def make_module(
    name: str,
    path: Path,
    base: int,
    delinks_path: Path | None,
    symbols_path: Path | None,
) -> Module:
    module = Module(
        name=name,
        path=path,
        base=base,
        code_ranges=parse_code_ranges(delinks_path),
        symbols_path=symbols_path,
        delinks_path=delinks_path,
    )
    return module.load()


def load_modules(config_path: Path) -> list[Module]:
    cfg = load_yaml(config_path)
    cfg_dir = config_path.parent
    rom_cfg_path = (cfg_dir / cfg["rom_config"]).resolve()
    rom_cfg = load_yaml(rom_cfg_path)
    extract_dir = rom_cfg_path.parent

    modules: list[Module] = []

    main = cfg["main_module"]
    main_yaml = load_yaml(extract_dir / rom_cfg["arm9_config"])
    modules.append(
        make_module(
            "main",
            extract_dir / rom_cfg["arm9_bin"],
            int(main_yaml["base_address"]),
            cfg_dir / main["delinks"],
            cfg_dir / main["symbols"],
        )
    )

    for auto in cfg.get("autoloads", []) or []:
        name = auto.get("name")
        key = name.lower() if name else ""
        if key not in ("itcm", "dtcm"):
            continue
        entry = rom_cfg.get(key)
        if not entry:
            continue
        base = int(load_yaml(extract_dir / entry["config"])["base_address"])
        modules.append(
            make_module(
                name,
                extract_dir / entry["bin"],
                base,
                cfg_dir / auto["delinks"],
                cfg_dir / auto["symbols"],
            )
        )

    overlays_cfg_path = extract_dir / rom_cfg.get("arm9_overlays", "")
    if rom_cfg.get("arm9_overlays") and overlays_cfg_path.exists():
        overlays_cfg = load_yaml(overlays_cfg_path)
        by_id = {int(o["id"]): o for o in (cfg.get("overlays", []) or [])}
        ov_dir = overlays_cfg_path.parent
        for entry in overlays_cfg.get("overlays", []) or []:
            oid = int(entry["id"])
            ocfg = by_id.get(oid)
            if not ocfg:
                continue
            modules.append(
                make_module(
                    ocfg["name"],
                    ov_dir / entry["file_name"],
                    int(entry["base_address"]),
                    cfg_dir / ocfg["delinks"],
                    cfg_dir / ocfg["symbols"],
                )
            )

    return [m for m in modules if m.path.exists()]


# ---------------------------------------------------------------------------
# demangling


def simple_itanium_demangle(mangled: str) -> str | None:
    """Demangle the N...E subset used by CodeWarrior RTTI names."""
    if not (mangled.startswith("N") and mangled.endswith("E")):
        return None
    body = mangled[1:-1]
    parts: list[str] = []
    i = 0
    while i < len(body):
        j = i
        while j < len(body) and body[j].isdigit():
            j += 1
        if j == i:
            return None
        length = int(body[i:j])
        name = body[j : j + length]
        if len(name) != length or not name:
            return None
        parts.append(name)
        i = j + length
    return "::".join(parts) if parts else None


def demangle_many(mangled_names: list[str]) -> dict[str, str]:
    result: dict[str, str] = {}
    if not mangled_names:
        return result
    payload = "\n".join("_Z" + n for n in mangled_names)
    try:
        proc = subprocess.run(
            ["c++filt"],
            input=payload,
            text=True,
            capture_output=True,
            check=False,
        )
        if proc.returncode == 0:
            for mangled, demangled in zip(mangled_names, proc.stdout.splitlines()):
                if demangled and not demangled.startswith("_Z") and demangled != "_Z" + mangled:
                    result[mangled] = demangled
    except FileNotFoundError:
        pass
    for mangled in mangled_names:
        if mangled not in result:
            demangled = simple_itanium_demangle(mangled)
            if demangled:
                result[mangled] = demangled
    return result


# ---------------------------------------------------------------------------
# RTTI / vtable extraction


def scan_rtti(modules: list[Module]) -> list[RttiEntry]:
    raw: list[tuple[Module, str, int]] = []
    for module in modules:
        seen: set[str] = set()
        for m in RTTI_RE.finditer(module.data):
            mangled = m.group()[:-1].decode("latin1")
            if mangled in seen:
                continue
            seen.add(mangled)
            raw.append((module, mangled, module.base + m.start()))

    demangled = demangle_many([m for _, m, _ in raw])
    entries: list[RttiEntry] = []
    for module, mangled, address in raw:
        name = demangled.get(mangled)
        if not name or "::" not in name:
            continue
        kind = "class"
        if name.startswith("__cxxabiv1::"):
            kind = "cxxabi"
        elif LOCAL_SUFFIX_RE.search(name):
            kind = "local_type"
        entries.append(RttiEntry(module=module, mangled=mangled, name=name, address=address, kind=kind))
    return entries


def attach_typeinfo_and_vtables(entries: list[RttiEntry]) -> None:
    for entry in entries:
        module = entry.module
        # A typeinfo struct is {vptr, name_ptr}; the name pointer is at T+4.
        typeinfos: list[int] = []
        for ref in module.refs(entry.address):
            t = ref - 4
            vptr = module.read_u32(t)
            if vptr is None:
                continue
            if not module.is_data_addr(vptr):
                continue
            if module.read_u32(t + 4) != entry.address:
                continue
            typeinfos.append(t)
        if not typeinfos:
            continue
        # Prefer the typeinfo that has a vtable; fall back to the first one.
        chosen: tuple[int, int, int, list[int]] | None = None
        for t in dict.fromkeys(typeinfos):
            for ref in module.refs(t):
                if ref < module.base or module.is_code(ref):
                    continue
                offset = module.read_u32(ref - 4)
                first = module.read_u32(ref + 4)
                if offset is None or first is None:
                    continue
                if not _plausible_offset(offset):
                    continue
                if not module.is_code(first):
                    continue
                vfuncs: list[int] = []
                a = ref + 4
                while len(vfuncs) < 512:
                    value = module.read_u32(a)
                    if value is None or not module.is_code(value):
                        break
                    vfuncs.append(value)
                    a += 4
                if vfuncs:
                    chosen = (t, ref, offset, vfuncs)
                    break
            if chosen:
                break
        entry.typeinfo = typeinfos[0]
        if chosen:
            entry.typeinfo, entry.vtable, entry.offset_to_top, entry.vfuncs = chosen
            if entry.vtable is not None:
                entry.vtable_refs = [
                    ref
                    for ref in module.refs(entry.vtable + 4)
                    if module.is_code(ref)
                ]


def _plausible_offset(value: int) -> bool:
    # Itanium offset-to-top is 0 or a small signed value; it is never a
    # pointer into the module.
    return value == 0 or value < 0x10000 or value >= 0xFFFF0000


def parse_local_type(entry: RttiEntry) -> None:
    m = LOCAL_SUFFIX_RE.search(entry.name)
    if not m:
        return
    entry.rtti_suffix = int(m.group("suffix"))
    entry.source_file = f"{m.group('file')}.{m.group('ext')}"
    prefix = entry.name[: m.start()]
    if "::" in prefix:
        scope, func = prefix.rsplit("::", 1)
        entry.enclosing_function = f"{scope}::{func}"
    else:
        entry.enclosing_function = prefix


def map_local_types_to_functions(entries: list[RttiEntry]) -> list[FunctionName]:
    """A local static functor's vptr is installed inside the enclosing function.

    Find the code reference to the vtable pointer (the first vfunc address),
    then map that reference to the containing function.
    """
    results: list[FunctionName] = []
    for entry in entries:
        if entry.kind != "local_type" or not entry.enclosing_function:
            continue
        if not entry.vfuncs:
            continue
        # The object's vptr points at the first vfunc slot (vtable + 4). The
        # enclosing function contains that address in its literal pool.
        vtable_pointer = entry.vtable + 4 if entry.vtable is not None else entry.vfuncs[0]
        containing: Symbol | None = None
        for ref in entry.module.refs(vtable_pointer):
            if not entry.module.is_code(ref):
                continue
            containing = entry.module.find_function(ref)
            if containing:
                break
        if containing is None:
            continue
        entry.enclosing_address = containing.addr
        results.append(
            FunctionName(
                address=containing.addr,
                current_name=containing.name,
                recovered_name=entry.enclosing_function,
                qualified_name=entry.enclosing_function,
                confidence="high",
                evidence=(
                    f"RTTI local type {entry.name} "
                    f"(typeinfo {hex(entry.typeinfo) if entry.typeinfo else '?'}, "
                    f"vtable {hex(entry.vtable) if entry.vtable else '?'})"
                ),
                module=entry.module.name,
                source_file=entry.source_file,
                rtti_suffix=entry.rtti_suffix,
            )
        )
    return results


# ---------------------------------------------------------------------------
# asserts


def find_assert_handlers(modules: list[Module]) -> tuple[list[tuple[Module, Symbol, str]], list[str]]:
    handlers: list[tuple[Module, Symbol, str]] = []
    strings: list[str] = []
    for module in modules:
        for m in ASSERT_RE.finditer(module.data):
            text = m.group().decode("latin1")
            if text not in strings:
                strings.append(text)
            addr = module.base + m.start()
            for ref in module.refs(addr):
                handler = module.find_function(ref)
                if handler:
                    handlers.append((module, handler, text))
    # dedupe
    seen: set[tuple[str, int]] = set()
    unique: list[tuple[Module, Symbol, str]] = []
    for module, handler, text in handlers:
        key = (module.name, handler.addr)
        if key not in seen:
            seen.add(key)
            unique.append((module, handler, text))
    return unique, strings


def arm_bl_target(pc: int, ins: int) -> int:
    imm = ins & 0xFFFFFF
    if imm & 0x800000:
        imm -= 0x1000000
    return pc + 8 + imm * 4


def thumb_bl_target(pc: int, hw1: int, hw2: int) -> int:
    s = (hw1 >> 10) & 1
    imm10 = hw1 & 0x3FF
    j1 = (hw2 >> 13) & 1
    j2 = (hw2 >> 11) & 1
    imm11 = hw2 & 0x7FF
    i1 = 1 - (j1 ^ s)
    i2 = 1 - (j2 ^ s)
    imm = (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1)
    if imm & (1 << 24):
        imm -= 1 << 25
    target = pc + 4 + imm
    if (hw2 >> 12) & 1 == 0:  # BLX: align to word
        target &= ~3
    return target


def find_calls_to(modules: list[Module], target: int) -> list[tuple[Module, int]]:
    hits: list[tuple[Module, int]] = []
    for module in modules:
        for lo, hi in module.code_ranges:
            # ARM BL
            for addr in range(lo, hi - 3, 4):
                ins = module.read_u32(addr)
                if ins is not None and (ins & 0xFF000000) == 0xEB000000:
                    if arm_bl_target(addr, ins) == target:
                        hits.append((module, addr))
            # Thumb BL / BLX
            for addr in range(lo, hi - 3, 2):
                off = addr - module.base
                if off < 0 or off + 4 > len(module.data):
                    continue
                hw1, hw2 = struct.unpack_from("<HH", module.data, off)
                if (hw1 & 0xF800) != 0xF000:
                    continue
                if (hw2 & 0xC000) != 0xC000:
                    continue
                if thumb_bl_target(addr, hw1, hw2) == target:
                    hits.append((module, addr))
    # dedupe by (module, address); a Thumb halfword scan can also see an ARM
    # word as two halfwords, so keep the first occurrence.
    seen: set[tuple[str, int]] = set()
    unique: list[tuple[Module, int]] = []
    for module, addr in hits:
        key = (module.name, addr)
        if key not in seen:
            seen.add(key)
            unique.append((module, addr))
    return unique


def ror32(value: int, rot: int) -> int:
    rot &= 31
    if rot == 0:
        return value & 0xFFFFFFFF
    return ((value >> rot) | (value << (32 - rot))) & 0xFFFFFFFF


def decode_arm_call_args(module: Module, call_addr: int, func_start: int) -> dict[int, tuple[str, int]]:
    found: dict[int, tuple[str, int]] = {}
    for i in range(1, 33):
        addr = call_addr - 4 * i
        if addr < func_start:
            break
        ins = module.read_u32(addr)
        if ins is None:
            continue
        rd = (ins >> 12) & 0xF
        if rd in found:
            continue
        # LDR Rd, [PC, #+/-imm]
        if (ins & 0x0F7F0000) == 0x051F0000:
            imm = ins & 0xFFF
            literal = addr + 8 + imm if (ins & (1 << 23)) else addr + 8 - imm
            value = module.read_u32(literal)
            if value is not None:
                found[rd] = ("ptr", value)
        # MOV Rd, #imm
        elif (ins & 0x0FE00000) == 0x03A00000:
            imm8 = ins & 0xFF
            rot = ((ins >> 8) & 0xF) * 2
            found[rd] = ("int", ror32(imm8, rot))
        # MOVW Rd, #imm16
        elif (ins & 0x0FF00000) == 0x03000000:
            imm16 = ((ins >> 4) & 0xF000) | (ins & 0xFFF)
            found[rd] = ("int", imm16)
        # ADD Rd, PC, #+/-imm
        elif (ins & 0x0F7F0000) == 0x028F0000:
            imm = ins & 0xFFF
            literal = addr + 8 + imm if (ins & (1 << 23)) else addr + 8 - imm
            found[rd] = ("ptr", literal)
        # MOV Rd, Rm
        elif (ins & 0x0FF00000) == 0x01A00000:
            rm = ins & 0xF
            if rm in found:
                found[rd] = found[rm]
        if all(r in found for r in (0, 1, 2, 3)):
            break
    return found


def scan_asserts(modules: list[Module]) -> tuple[list[FunctionName], list[str], list[str]]:
    handlers, format_strings = find_assert_handlers(modules)
    results: list[FunctionName] = []
    source_files: list[str] = []
    for module, handler, _format_text in handlers:
        # Record the runtime handler itself as a derived name.
        results.append(
            FunctionName(
                address=handler.addr,
                current_name=handler.name,
                recovered_name="__assert",
                qualified_name="__assert",
                confidence="derived",
                evidence=f"contains the assert format string {_format_text!r}",
                module=module.name,
            )
        )
        for call_module, call_addr in find_calls_to(modules, handler.addr):
            containing = call_module.find_function(call_addr)
            if containing is None:
                continue
            args = decode_arm_call_args(call_module, call_addr, containing.addr)
            strings: dict[int, str] = {}
            ints: dict[int, int] = {}
            for reg, (kind, value) in args.items():
                if kind == "ptr":
                    text = call_module.read_cstring(value)
                    if text:
                        strings[reg] = text
                else:
                    ints[reg] = value
            source_file = next(
                (s for s in strings.values() if s.endswith((".c", ".cpp", ".h", ".hpp"))),
                None,
            )
            line = ints.get(3)
            # r0=expression, r1=file, r2=function, r3=line in this assert ABI.
            func = strings.get(2)
            if not func or not re.match(r"^[A-Za-z_~][A-Za-z0-9_:~<>$]*$", func):
                continue
            results.append(
                FunctionName(
                    address=containing.addr,
                    current_name=containing.name,
                    recovered_name=func,
                    qualified_name=func,
                    confidence="high",
                    evidence=(
                        f"assert at {hex(call_addr)}; expression={strings.get(0)!r}, "
                        f"file={source_file!r}, line={line}"
                    ),
                    module=call_module.name,
                    source_file=source_file,
                    line=line,
                )
            )
            if source_file and source_file not in source_files:
                source_files.append(source_file)
    return results, source_files, format_strings


# ---------------------------------------------------------------------------
# SDK / library names


def scan_sdk_strings(modules: list[Module]) -> list[dict[str, str]]:
    found: list[dict[str, str]] = []
    seen: set[str] = set()
    for module in modules:
        for m in SDK_RE.finditer(module.data):
            text = m.group().decode("latin1")
            key = text
            if key in seen:
                continue
            seen.add(key)
            found.append(
                {
                    "name": text,
                    "address": f"0x{module.base + m.start():08x}",
                    "kind": "build_info",
                    "module": module.name,
                    "source": "SDK build-info string",
                }
            )
    return found


def find_dsd(explicit: str | None) -> Path | None:
    candidates: list[Path] = []
    if explicit:
        candidates.append(Path(explicit))
    which = shutil.which("dsd")
    if which:
        candidates.append(Path(which))
    candidates.append(Path.home() / ".local" / "share" / "decompnet" / "toolchains" / "dsd" / "dsd")
    for candidate in candidates:
        if candidate.exists() and os.access(candidate, os.X_OK):
            return candidate
    return None


def run_dsd_signatures(config_path: Path, dsd: Path | None) -> dict:
    if dsd is None:
        return {"available": False, "error": "dsd not found", "matches": [], "unmatched": []}
    cmd = [str(dsd), "sig", "apply", "-c", str(config_path), "-a", "-d"]
    try:
        proc = subprocess.run(
            cmd,
            cwd=ROOT,
            capture_output=True,
            text=True,
            timeout=180,
            check=False,
        )
    except Exception as exc:  # noqa: BLE001
        return {"available": False, "error": str(exc), "matches": [], "unmatched": []}
    output = re.sub(r"\x1b\[[0-9;]*m", "", (proc.stdout or "") + (proc.stderr or ""))
    matches: list[dict[str, str]] = []
    unmatched: list[str] = []
    current = ""
    for line in output.splitlines():
        m = re.search(r"Applying signature:\s*(.+?)\s*$", line)
        if m:
            current = m.group(1)
            continue
        if "No matching function found" in line and current:
            unmatched.append(current)
            continue
        m = re.search(
            r"Renamed\s+(function|symbol)\s+at\s+(0x[0-9a-fA-F]+)\s+in\s+(.+?)\s+to\s+'(.+)'",
            line,
        )
        if m:
            matches.append(
                {
                    "name": m.group(4),
                    "address": m.group(2),
                    "kind": m.group(1),
                    "module": m.group(3),
                    "signature": current,
                    "source": "dsd signature (dry run)",
                }
            )
    return {
        "available": True,
        "error": None if proc.returncode == 0 else f"exit {proc.returncode}",
        "matches": matches,
        "unmatched": unmatched,
        "command": " ".join(cmd),
    }


# ---------------------------------------------------------------------------
# report helpers


def sanitize(name: str) -> str:
    value = re.sub(r"[^A-Za-z0-9_]+", "_", name)
    value = re.sub(r"_+", "_", value).strip("_")
    if not value:
        value = "_"
    if value[0].isdigit():
        value = "_" + value
    return value


def unique_suggestion(base: str, used: set[str], suffix: str | None = None) -> str:
    candidate = base + (f"_{suffix}" if suffix else "")
    if candidate not in used:
        used.add(candidate)
        return candidate
    i = 2
    while f"{candidate}_{i}" in used:
        i += 1
    candidate = f"{candidate}_{i}"
    used.add(candidate)
    return candidate


def build_function_rows(
    rtti_functions: list[FunctionName],
    assert_functions: list[FunctionName],
    sdk_matches: list[dict[str, str]],
) -> tuple[list[FunctionName], list[dict[str, str]]]:
    rows: list[FunctionName] = []
    used: set[str] = set()

    for fn in rtti_functions:
        fn.suggested_name = unique_suggestion(
            sanitize(fn.qualified_name),
            used,
            str(fn.rtti_suffix) if fn.rtti_suffix is not None else None,
        )
        rows.append(fn)

    for fn in assert_functions:
        if fn.confidence == "high":
            fn.suggested_name = unique_suggestion(sanitize(fn.recovered_name), used)
        else:
            fn.suggested_name = unique_suggestion(sanitize(fn.recovered_name), used)
        rows.append(fn)

    sdk_rows: list[dict[str, str]] = []
    for match in sdk_matches:
        sdk_rows.append(
            {
                "address": match["address"],
                "current_name": "",
                "recovered_name": match["name"],
                "qualified_name": match["name"],
                "confidence": "signature",
                "evidence": f"dsd signature {match.get('signature', '')} (dry run)",
                "module": match.get("module", ""),
                "source_file": "",
                "line": "",
                "rtti_suffix": "",
                "suggested_name": match["name"],
            }
        )
    return rows, sdk_rows


def build_derived_rows(entries: list[RttiEntry]) -> list[dict[str, str]]:
    rows: list[dict[str, str]] = []
    used: set[str] = set()
    for entry in entries:
        if entry.kind != "local_type" or not entry.enclosing_function or not entry.vfuncs:
            continue
        for slot, vfunc in enumerate(entry.vfuncs):
            containing = entry.module.find_function(vfunc)
            current = containing.name if containing else ""
            base = sanitize(entry.enclosing_function) + "_Functor"
            suffix = str(entry.rtti_suffix) if entry.rtti_suffix is not None else None
            suggestion = unique_suggestion(base, used, suffix)
            rows.append(
                {
                    "address": f"0x{vfunc:08x}",
                    "current_name": current,
                    "derived_name": f"{entry.enclosing_function}::Functor::vfunc_{slot}",
                    "suggested_name": suggestion,
                    "confidence": "derived",
                    "evidence": f"RTTI local type {entry.name}; slot {slot}",
                    "module": entry.module.name,
                }
            )
    return rows


def write_csv(path: Path, headers: list[str], rows: list[list[object]]) -> None:
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(headers)
        writer.writerows(rows)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--config", default=str(DEFAULT_CONFIG), help="path to config/<version>/arm9/config.yaml")
    parser.add_argument("--output", default=str(DEFAULT_OUTPUT), help="output directory")
    parser.add_argument("--dsd", default=None, help="path to the dsd executable (optional)")
    args = parser.parse_args()

    config_path = Path(args.config).resolve()
    output = Path(args.output).resolve()
    if not config_path.exists():
        print(f"error: config not found: {config_path}", file=sys.stderr)
        return 1

    modules = load_modules(config_path)
    if not modules:
        print("error: no modules loaded", file=sys.stderr)
        return 1

    entries = scan_rtti(modules)
    attach_typeinfo_and_vtables(entries)
    for entry in entries:
        if entry.kind == "local_type":
            parse_local_type(entry)

    rtti_functions = map_local_types_to_functions(entries)
    assert_functions, assert_files, assert_formats = scan_asserts(modules)
    sdk_strings = scan_sdk_strings(modules)
    dsd = find_dsd(args.dsd)
    sig_result = run_dsd_signatures(config_path, dsd)

    source_files: list[str] = list(assert_files)
    for entry in entries:
        if entry.source_file and entry.source_file not in source_files:
            source_files.append(entry.source_file)
    source_files.sort()

    function_rows, sdk_rows = build_function_rows(rtti_functions, assert_functions, sig_result["matches"])
    derived_rows = build_derived_rows(entries)

    # Existing named symbols (context, not extracted from the ROM).
    existing: list[Symbol] = []
    for module in modules:
        for sym in module.symbols:
            if sym.kind != "function":
                continue
            if re.match(r"^(func_|\.L_|__sinit_|data_|_dsd_)", sym.name):
                continue
            existing.append(sym)

    # ------------------------------------------------------------------
    # write outputs
    output.mkdir(parents=True, exist_ok=True)

    rtti_rows: list[list[object]] = []
    for entry in sorted(entries, key=lambda e: (e.kind != "class", e.name)):
        if entry.kind == "local_type" and entry.enclosing_function:
            suggested = sanitize(entry.enclosing_function + "_Functor")
            if entry.rtti_suffix is not None:
                suggested += f"_{entry.rtti_suffix}"
        else:
            suggested = sanitize(entry.name)
        ref_functions = []
        for ref in entry.vtable_refs:
            fn = entry.module.find_function(ref)
            ref_functions.append(f"0x{ref:08x}:{fn.name if fn else '?'}")
        rtti_rows.append(
            [
                entry.name,
                entry.mangled,
                entry.kind,
                entry.module.name,
                f"0x{entry.address:08x}",
                f"0x{entry.typeinfo:08x}" if entry.typeinfo else "",
                f"0x{entry.vtable:08x}" if entry.vtable else "",
                entry.offset_to_top if entry.offset_to_top is not None else "",
                len(entry.vfuncs),
                " ".join(f"0x{v:08x}" for v in entry.vfuncs),
                entry.enclosing_function or "",
                entry.rtti_suffix if entry.rtti_suffix is not None else "",
                entry.source_file or "",
                suggested,
                " ".join(ref_functions),
            ]
        )
    write_csv(
        output / "rtti_classes.csv",
        [
            "name",
            "mangled",
            "kind",
            "module",
            "name_address",
            "typeinfo_address",
            "vtable_address",
            "offset_to_top",
            "vfunc_count",
            "vfunc_addresses",
            "enclosing_function",
            "rtti_suffix",
            "source_file",
            "suggested_symbol",
            "vtable_pointer_ref_functions",
        ],
        rtti_rows,
    )

    ordinary = sorted(e.name for e in entries if e.kind in ("class", "cxxabi"))
    (output / "rtti_classes.txt").write_text("\n".join(ordinary) + "\n", encoding="utf-8")

    scope_counts: Counter[str] = Counter()
    scope_examples: dict[str, list[str]] = defaultdict(list)
    for entry in entries:
        if entry.kind == "cxxabi":
            continue
        parts = entry.name.split("::")
        for i in range(1, len(parts)):
            scope = "::".join(parts[:i])
            scope_counts[scope] += 1
            if len(scope_examples[scope]) < 3:
                scope_examples[scope].append(entry.name)
    (output / "rtti_scopes.txt").write_text(
        "\n".join(sorted(scope_counts)) + "\n", encoding="utf-8"
    )
    write_csv(
        output / "rtti_scopes.csv",
        ["scope", "rtti_names_below", "examples"],
        [
            [scope, count, " | ".join(scope_examples[scope])]
            for scope, count in sorted(scope_counts.items())
        ],
    )

    local_entries = sorted((e for e in entries if e.kind == "local_type"), key=lambda e: e.name)
    (output / "local_types.txt").write_text(
        "\n".join(
            f"{e.name}  [typeinfo {hex(e.typeinfo) if e.typeinfo else '?'}"
            f", vtable {hex(e.vtable) if e.vtable else '?'}]"
            for e in local_entries
        )
        + "\n",
        encoding="utf-8",
    )

    vtable_rows: list[list[object]] = []
    for entry in sorted(entries, key=lambda e: e.name):
        if not entry.vtable:
            continue
        for slot, vfunc in enumerate(entry.vfuncs):
            current = entry.module.find_function(vfunc)
            if entry.kind == "local_type" and entry.enclosing_function:
                base = sanitize(entry.enclosing_function + "_Functor")
                if entry.rtti_suffix is not None:
                    base += f"_{entry.rtti_suffix}"
            else:
                base = sanitize(entry.name)
            vtable_rows.append(
                [
                    entry.name,
                    entry.mangled,
                    entry.module.name,
                    f"0x{entry.typeinfo:08x}" if entry.typeinfo else "",
                    f"0x{entry.vtable:08x}",
                    entry.offset_to_top if entry.offset_to_top is not None else "",
                    slot,
                    f"0x{vfunc:08x}",
                    current.name if current else "",
                    f"{base}_vfunc_{slot:02d}",
                ]
            )
    write_csv(
        output / "vtables.csv",
        [
            "class_name",
            "mangled",
            "module",
            "typeinfo_address",
            "vtable_address",
            "offset_to_top",
            "slot",
            "vfunc_address",
            "vfunc_current_name",
            "suggested_vfunc_label",
        ],
        vtable_rows,
    )

    (output / "vtables.txt").write_text(
        "\n".join(
            f"{row[7]}  {row[9]}  ({row[8]})" for row in vtable_rows
        )
        + "\n",
        encoding="utf-8",
    )

    vtable_ref_rows: list[list[object]] = []
    for entry in sorted(entries, key=lambda e: e.name):
        if not entry.vtable or not entry.vtable_refs:
            continue
        for ref in entry.vtable_refs:
            fn = entry.module.find_function(ref)
            vtable_ref_rows.append(
                [
                    entry.name,
                    entry.mangled,
                    entry.module.name,
                    f"0x{entry.vtable + 4:08x}",
                    f"0x{ref:08x}",
                    fn.name if fn else "",
                    f"0x{fn.addr:08x}" if fn else "",
                    "object vptr reference (likely construction/instantiation site)",
                ]
            )
    write_csv(
        output / "vtable_refs.csv",
        [
            "class_name",
            "mangled",
            "module",
            "vtable_pointer",
            "ref_address",
            "containing_function",
            "containing_function_address",
            "evidence",
        ],
        vtable_ref_rows,
    )

    fn_rows: list[list[object]] = []
    for fn in function_rows:
        fn_rows.append(
            [
                f"0x{fn.address:08x}",
                fn.current_name,
                fn.recovered_name,
                fn.qualified_name,
                fn.confidence,
                fn.evidence,
                fn.module,
                fn.source_file or "",
                fn.line if fn.line is not None else "",
                fn.rtti_suffix if fn.rtti_suffix is not None else "",
                fn.suggested_name or "",
            ]
        )
    for row in sdk_rows:
        fn_rows.append(
            [
                row["address"],
                row["current_name"],
                row["recovered_name"],
                row["qualified_name"],
                row["confidence"],
                row["evidence"],
                row["module"],
                row["source_file"],
                row["line"],
                row["rtti_suffix"],
                row["suggested_name"],
            ]
        )
    fn_rows.sort(key=lambda r: (r[0], r[2]))
    write_csv(
        output / "function_names.csv",
        [
            "address",
            "current_name",
            "recovered_name",
            "qualified_name",
            "confidence",
            "evidence",
            "module",
            "source_file",
            "line",
            "rtti_suffix",
            "suggested_name",
        ],
        fn_rows,
    )

    (output / "function_names.txt").write_text(
        "\n".join(f"{r[0]}  {r[2]}  ({r[4]})" for r in fn_rows) + "\n",
        encoding="utf-8",
    )

    write_csv(
        output / "derived_labels.csv",
        [
            "address",
            "current_name",
            "derived_name",
            "suggested_name",
            "confidence",
            "evidence",
            "module",
        ],
        [
            [
                r["address"],
                r["current_name"],
                r["derived_name"],
                r["suggested_name"],
                r["confidence"],
                r["evidence"],
                r["module"],
            ]
            for r in derived_rows
        ],
    )

    (output / "source_files.txt").write_text("\n".join(source_files) + "\n", encoding="utf-8")

    sdk_all = list(sdk_strings)
    for match in sig_result["matches"]:
        sdk_all.append(
            {
                "name": match["name"],
                "address": match["address"],
                "kind": match["kind"],
                "module": match.get("module", ""),
                "source": f"dsd signature {match.get('signature', '')} (dry run)",
            }
        )
    write_csv(
        output / "sdk_names.csv",
        ["name", "address", "kind", "module", "source"],
        [[x["name"], x["address"], x["kind"], x["module"], x["source"]] for x in sdk_all],
    )

    write_csv(
        output / "existing_named_symbols.csv",
        ["name", "address", "size", "module"],
        [
            [
                sym.name,
                f"0x{sym.addr:08x}",
                f"0x{sym.size:x}" if sym.size else "",
                sym.module,
            ]
            for sym in sorted(existing, key=lambda s: s.addr)
        ],
    )

    summary = {
        "config": str(config_path),
        "output": str(output),
        "modules": [m.name for m in modules],
        "rtti_total": len(entries),
        "rtti_classes": sum(1 for e in entries if e.kind == "class"),
        "rtti_cxxabi": sum(1 for e in entries if e.kind == "cxxabi"),
        "rtti_local_types": sum(1 for e in entries if e.kind == "local_type"),
        "classes_with_vtable": sum(1 for e in entries if e.vtable),
        "rtti_scopes": len(scope_counts),
        "vtable_refs": len(vtable_ref_rows),
        "recovered_functions": len(function_rows),
        "derived_labels": len(derived_rows),
        "source_files": source_files,
        "assert_formats": assert_formats,
        "sdk_strings": sdk_strings,
        "dsd": sig_result,
        "existing_named_functions": len(existing),
    }
    (output / "all_names.json").write_text(json.dumps(summary, indent=2), encoding="utf-8")

    top_namespaces = Counter(e.name.split("::")[0] for e in entries if e.kind in ("class", "local_type"))
    namespace_lines = "\n".join(f"- `{name}`: {count}" for name, count in top_namespaces.most_common())

    high_rows = [fn for fn in function_rows if fn.confidence == "high"]
    high_lines = "\n".join(
        f"| `0x{fn.address:08x}` | `{fn.current_name}` | `{fn.recovered_name}` | "
        f"{fn.source_file or ''}{':' + str(fn.line) if fn.line is not None else ''} | {fn.evidence} |"
        for fn in sorted(high_rows, key=lambda f: f.address)
    )

    derived_lines = "\n".join(
        f"| `{r['address']}` | `{r['current_name']}` | `{r['suggested_name']}` | {r['evidence']} |"
        for r in derived_rows
    )

    sdk_lines = "\n".join(
        f"| `{x['address']}` | `{x['name']}` | {x['kind']} | {x['source']} |" for x in sdk_all
    )
    if not sdk_lines:
        sdk_lines = "| — | — | — | — |"

    report = f"""# Extracted names — LEGO Battles (C5SP)

Generated by `tools/extract_names.py` from the extracted ROM and the
`dsd` project config.  This run is **read-only**: no `symbols.txt`, source,
delink, or build file was modified.

## Summary

- **{len(entries)} RTTI names** in the scanned binaries:
  - {summary['rtti_classes']} ordinary `Battles::...` classes
  - {summary['rtti_local_types']} CodeWarrior local-type RTTI entries
  - {summary['rtti_cxxabi']} `__cxxabiv1::...` RTTI names
- **{summary['classes_with_vtable']}** classes have a structurally valid
  Itanium vtable (typeinfo pointer + function pointers).
- **{sum(len(e.vtable_refs) for e in entries)}** code references to object
  vptrs were found (likely construction/instantiation sites); see
  `vtable_refs.csv`.
- **{len(high_rows)} high-confidence function names** mapped to addresses
  ({len({fn.recovered_name for fn in high_rows})} unique names).
- **{len(derived_rows)} derived labels** for RTTI local-type functors.
- **{len(existing)}** function symbols already had non-`func_` names in the
  config (listed separately for context).
- Assert format strings found: {', '.join(repr(x) for x in assert_formats) or 'none'}
- Source files recovered: {', '.join(f'`{x}`' for x in source_files) or 'none'}

Top-level namespaces:

{namespace_lines}

## High-confidence function names

These are the names with direct RTTI or assert evidence.  The address is the
containing function from `symbols.txt`.

| address | current | recovered | source | evidence |
|---|---|---|---|---|
{high_lines or '| — | — | — | — | — |'}

### Derived labels

These are *not* original names.  They are readable labels made from the
recovered RTTI local-type names and vtable slots.  Use them only if you want
a systematic naming scheme.

| address | current | suggested | evidence |
|---|---|---|---|
{derived_lines or '| — | — | — | — |'}

## SDK / library names

Build-info strings come straight from the ROM.  `dsd signature (dry run)`
entries are names the project's signature database would apply; they were
**not** written to `symbols.txt`.

| address | name | kind | source |
|---|---|---|---|
{sdk_lines}

## Files

| file | contents |
|---|---|
| `rtti_classes.csv` | all RTTI entries with typeinfo/vtable/vfunc addresses |
| `rtti_classes.txt` | plain sorted class names |
| `rtti_scopes.txt` | namespace/class scopes inferred from RTTI nesting |
| `rtti_scopes.csv` | scopes with occurrence counts and examples |
| `local_types.txt` | CodeWarrior local-type RTTI names and their vtable |
| `vtables.csv` | one row per virtual slot: class, vtable, function address |
| `vtables.txt` | compact `vfunc address  derived label` list |
| `vtable_refs.csv` | code references to each object vptr (construction sites) |
| `function_names.csv` | recovered function names, confidence, evidence |
| `function_names.txt` | compact `address name (confidence)` list |
| `derived_labels.csv` | suggested functor/vfunc labels |
| `source_files.txt` | recovered source file names |
| `sdk_names.csv` | SDK build-info and signature matches |
| `existing_named_symbols.csv` | function symbols that already had names |
| `all_names.json` | machine-readable summary |

## How to use a name

Nothing here is applied automatically.  To apply one by hand, edit the
matching `symbols.txt`, for example:

```diff
-func_02080f14 kind:function(arm,size=0xaa4) addr:0x02080f14
+SearchStep kind:function(arm,size=0xaa4) addr:0x02080f14
```

Then update the corresponding `src/auto/*.c` symbol and run:

```bash
dsd format -c config/c5sp/arm9/config.yaml
```

The `suggested_name` columns are C-identifier-safe (`::` replaced with `_`).
For the two `GetLocationForMatchFunc` variants the RTTI suffix is appended so
the names stay unique.

## Caveats

- A retail DS ROM is stripped; there is no original symbol table.  Class
  names come from RTTI, and function names come from the few places where the
  compiler embedded them (assert metadata and local-type RTTI).
- RTTI gives types, not method names.  `vtables.csv` can be used to name
  constructors/destructors and virtual slots systematically, but the labels
  are derived.
- Only one assert site survived in this build, so only one function name
  (`SearchStep`) comes from asserts.
- The scoped names (e.g. `Battles::Sim::OccupationGrid::GetLocationForMatchFunc`)
  come from RTTI nesting.  `SearchStep` is only the raw name embedded in the
  assert; its exact class/namespace is not proven by that string alone.
- Overlays contain no RTTI or assert strings in this build; the extraction is
  effectively ARM9-only.
- `dsd signature` names cover library code only; they are not original game
  function names.
"""
    (output / "report.md").write_text(report, encoding="utf-8")

    print(f"wrote {output}")
    print(
        f"  {len(entries)} RTTI names, {summary['classes_with_vtable']} vtables, "
        f"{len(high_rows)} high-confidence functions, {len(derived_rows)} derived labels"
    )
    if sig_result.get("available"):
        print(
            f"  dsd signatures: {len(sig_result.get('matches', []))} matches, "
            f"{len(sig_result.get('unmatched', []))} unmatched"
        )
    else:
        print(f"  dsd signatures skipped: {sig_result.get('error')}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
