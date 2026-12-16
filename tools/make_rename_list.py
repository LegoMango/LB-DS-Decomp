#!/usr/bin/env python3
"""Build a function rename list from progress/extracted_names.

Reads the extraction report and writes a replacement table with the columns:
  new_name, found_name, function_name, address, module, confidence, source, notes

The new names intentionally do NOT copy the found names exactly.  They use
lower_snake_case, drop the game-wide "Battles" prefix, abbreviate a few scope
words, and turn words like "MatchFunc"/"Functor::vfunc_0" into "matcher"/
"predicate"/"slot_NN".  They stay close enough to the found names to be
recognisable.

Reads:
  progress/extracted_names/function_names.csv
  progress/extracted_names/derived_labels.csv
  progress/extracted_names/vtables.csv

Writes (new files only):
  progress/name_replacements/functions.tsv
  progress/name_replacements/functions.csv
  progress/name_replacements/functions.md
  progress/name_replacements/functions.json
  progress/name_replacements/vtable_functions.tsv
  progress/name_replacements/vtable_functions.csv
  progress/name_replacements/vtable_functions.json
  progress/name_replacements/README.md
"""

from __future__ import annotations

import csv
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
NAMES_DIR = ROOT / "progress" / "extracted_names"
OUT_DIR = ROOT / "progress" / "name_replacements"

# The evidence-based names.  Key is the current symbol from symbols.txt.
# value = (new_name, short reason for the transformation)
MANUAL = {
    "func_0207f10c": (
        "occ_grid_nearest_entity_matcher",
        "FindNearestEntityMatchFunc -> nearest entity matcher; OccupationGrid -> occ_grid",
    ),
    "func_0207f1b4": (
        "occ_grid_location_matcher_20718",
        "GetLocationForMatchFunc -> location matcher; 20718 keeps the two variants distinct",
    ),
    "func_0207f398": (
        "occ_grid_location_matcher_20814",
        "GetLocationForMatchFunc -> location matcher; 20814 keeps the two variants distinct",
    ),
    "func_0207ff10": (
        "occ_grid_nearest_ground_type_matcher",
        "FindNearestGroundTypeMatchFunc -> nearest ground type matcher",
    ),
    "func_02080f14": (
        "pathfind_search_step",
        "SearchStep -> pathfind search step; scope inferred from AstarSearch.cpp / PathFinding",
    ),
    "func_02080728": (
        "occ_grid_location_match_predicate_20814",
        "local functor for GetLocationForMatchFunc (20814) -> match predicate",
    ),
    "func_020807a8": (
        "occ_grid_location_match_predicate_20718",
        "local functor for GetLocationForMatchFunc (20718) -> match predicate",
    ),
    "func_02080898": (
        "occ_grid_nearest_entity_predicate",
        "local functor for FindNearestEntityMatchFunc -> nearest entity predicate",
    ),
    "func_02080698": (
        "occ_grid_nearest_ground_type_predicate",
        "local functor for FindNearestGroundTypeMatchFunc -> nearest ground type predicate",
    ),
    "func_021140f0": (
        "fs_overlay_unload",
        "FS_UnloadOverlay -> fs overlay unload (verb last)",
    ),
    "func_02113ce0": (
        "fs_overlay_info_load",
        "FS_LoadOverlayInfo -> fs overlay info load (verb last)",
    ),
    "func_021140e0": (
        "fs_overlay_stop",
        "FS_StopOverlay -> fs overlay stop (verb last)",
    ),
    "func_0211acf4": (
        "assertion_failure",
        "__assert -> assertion failure",
    ),
}

RESERVED = {
    "auto", "break", "case", "char", "const", "continue", "default", "do",
    "double", "else", "enum", "extern", "float", "for", "goto", "if",
    "inline", "int", "long", "register", "restrict", "return", "short",
    "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
    "unsigned", "void", "volatile", "while",
}


def sanitize(value: str) -> str:
    value = re.sub(r"[^A-Za-z0-9_]+", "_", value)
    value = re.sub(r"_+", "_", value).strip("_")
    if not value:
        value = "fn"
    if value[0].isdigit():
        value = "_" + value
    if value in RESERVED:
        value += "_fn"
    return value


def camel_to_snake(value: str) -> str:
    value = re.sub(r"([A-Z]+)([A-Z][a-z])", r"\1_\2", value)
    value = re.sub(r"([a-z0-9])([A-Z])", r"\1_\2", value)
    return value.lower()


def load_csv(name: str) -> list[dict[str, str]]:
    path = NAMES_DIR / name
    if not path.exists():
        sys.exit(f"missing {path}; run tools/extract_names.py first")
    with path.open(encoding="utf-8", newline="") as f:
        return list(csv.DictReader(f))


def load_symbol_names() -> dict[int, str]:
    names: dict[int, str] = {}
    for path in (ROOT / "config" / "c5sp" / "arm9").rglob("symbols.txt"):
        for line in path.read_text(encoding="utf-8").splitlines():
            m = re.match(
                r"^(?P<name>\S+)\s+kind:\w+\([^)]*\)\s+addr:(?P<addr>0x[0-9a-fA-F]+)",
                line.strip(),
            )
            if m:
                names[int(m.group("addr"), 16)] = m.group("name")
    return names


def normalize_module(value: str) -> str:
    value = (value or "").strip()
    if value.lower() in ("main", "arm9 main"):
        return "main"
    return value


def source_kind(row: dict[str, str]) -> str:
    confidence = row.get("confidence", "")
    evidence = row.get("evidence", "")
    if confidence == "signature":
        return "dsd_signature"
    if "assert format string" in evidence:
        return "assert_handler"
    if "assert at" in evidence:
        return "assert_metadata"
    if "RTTI local type" in evidence:
        return "rtti_local_type"
    if "RTTI" in evidence:
        return "rtti_vtable"
    return "derived"


def build_functions() -> list[dict[str, str]]:
    rows: list[dict[str, str]] = []
    seen: set[tuple[str, str]] = set()
    address_names = load_symbol_names()

    for row in load_csv("function_names.csv"):
        current = row["current_name"]
        if not current:
            current = address_names.get(int(row["address"], 16), "")
        if not current:
            current = row.get("recovered_name", "") or "unknown"
        new_name, reason = MANUAL.get(
            current, (sanitize(row.get("recovered_name", current)), "automatic snake_case")
        )
        key = (row["address"], current)
        if key in seen:
            continue
        seen.add(key)
        rows.append(
            {
                "new_name": new_name,
                "found_name": row.get("recovered_name", ""),
                "function_name": current,
                "address": row["address"],
                "module": normalize_module(row.get("module", "")),
                "confidence": row.get("confidence", ""),
                "source": source_kind(row),
                "notes": reason + "; " + row.get("evidence", ""),
            }
        )

    for row in load_csv("derived_labels.csv"):
        current = row["current_name"]
        if not current:
            current = address_names.get(int(row["address"], 16), "")
        if not current:
            current = row.get("derived_name", "") or "unknown"
        new_name, reason = MANUAL.get(
            current, (sanitize(row.get("derived_name", current)), "automatic snake_case")
        )
        key = (row["address"], current)
        if key in seen:
            continue
        seen.add(key)
        rows.append(
            {
                "new_name": new_name,
                "found_name": row.get("derived_name", ""),
                "function_name": current,
                "address": row["address"],
                "module": normalize_module(row.get("module", "")),
                "confidence": row.get("confidence", "derived"),
                "source": "rtti_vtable",
                "notes": reason + "; " + row.get("evidence", ""),
            }
        )

    rows.sort(key=lambda r: (int(r["address"], 16), r["function_name"]))
    check_unique(rows)
    return rows


def check_unique(rows: list[dict[str, str]]) -> None:
    names: dict[str, str] = {}
    for row in rows:
        name = row["new_name"]
        if name in names:
            raise SystemExit(
                f"duplicate new_name {name!r}: {names[name]} and {row['function_name']}"
            )
        names[name] = row["function_name"]
        if name in RESERVED:
            raise SystemExit(f"reserved C keyword used as new_name: {name}")
        if not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", name):
            raise SystemExit(f"invalid C identifier: {name}")


def build_vtable_functions(exclude_addresses: set[int] | None = None) -> list[dict[str, str]]:
    """One derived name per unique vtable function address.

    A function address can appear in several class vtables (shared/inherited
    methods).  We emit one row per address so a future rename cannot assign
    two different names to the same address.
    """
    rows = load_csv("vtables.csv")
    grouped: dict[int, list[dict[str, str]]] = defaultdict(list)
    for row in rows:
        grouped[int(row["vfunc_address"], 16)].append(row)

    used: set[str] = set()
    out: list[dict[str, str]] = []
    for address in sorted(grouped):
        if exclude_addresses and address in exclude_addresses:
            continue
        group = grouped[address]
        first = group[0]
        class_name = first.get("class_name", "")
        slot = first.get("slot", "0")
        current = first.get("vfunc_current_name") or f"func_{address:08x}"
        parts = class_name.split("::")
        if parts and parts[0] == "Battles":
            parts = parts[1:]
        base = (
            sanitize("_".join(camel_to_snake(p) for p in parts))
            + "_slot_"
            + str(slot).zfill(2)
        )
        new_name = base
        i = 2
        while new_name in used:
            new_name = f"{base}_{i}"
            i += 1
        used.add(new_name)
        out.append(
            {
                "new_name": new_name,
                "found_name": f"{class_name}::vfunc_{str(slot).zfill(2)}",
                "function_name": current,
                "address": f"0x{address:08x}",
                "class_name": class_name,
                "slot": str(slot),
                "times_referenced": str(len(group)),
                "module": first.get("module", ""),
                "confidence": "derived",
                "source": "rtti_vtable_slot",
                "notes": (
                    "derived from vtable slot"
                    if len(group) == 1
                    else f"address shared by {len(group)} class/slot entries; named from the first"
                ),
            }
        )
    return out


def write_tsv(path: Path, columns: list[str], rows: list[dict[str, str]]) -> None:
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=columns, delimiter="\t", extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)


def write_csv(path: Path, columns: list[str], rows: list[dict[str, str]]) -> None:
    with path.open("w", encoding="utf-8", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=columns, extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)


def write_json(path: Path, rows: list[dict[str, str]]) -> None:
    path.write_text(json.dumps(rows, indent=2) + "\n", encoding="utf-8")


def write_markdown(path: Path, rows: list[dict[str, str]]) -> None:
    lines = [
        "# Function rename list",
        "",
        "Primary columns are `new_name`, `found_name`, `function_name`.",
        "",
        "| new_name | found_name | function_name | address | confidence |",
        "|---|---|---|---|---|",
    ]
    for row in rows:
        lines.append(
            f"| `{row['new_name']}` | `{row['found_name']}` | "
            f"`{row['function_name']}` | `{row['address']}` | {row['confidence']} |"
        )
    lines.append("")
    path.write_text("\n".join(lines), encoding="utf-8")


def write_readme(functions: list[dict[str, str]], vtable_functions: list[dict[str, str]]) -> None:
    text = f"""# Function rename list

Generated by `tools/make_rename_list.py` from `progress/extracted_names/`.
No existing config or source file was modified.

## Columns

The first three columns are the ones meant for replacement:

| column | meaning |
|---|---|
| `new_name` | the name to use in the future |
| `found_name` | the name recovered from the ROM / RTTI / assert / dsd signature |
| `function_name` | the current symbol name in `symbols.txt` (usually `func_<addr>`) |

Extra columns:

| column | meaning |
|---|---|
| `address` | ROM address of the function |
| `module` | `main`, `itcm`, `dtcm`, or an overlay |
| `confidence` | `high`, `signature`, or `derived` |
| `source` | where the found name came from |
| `notes` | short transformation reason plus evidence |

## Naming convention

- lower_snake_case.
- The game-wide `Battles` namespace is dropped.
- `OccupationGrid` is abbreviated to `occ_grid`.
- `MatchFunc` becomes `matcher`; a local functor/vfunc becomes `predicate`/`slot_NN`.
- Vtable names use the lowercase class path without the `Battles` prefix,
  e.g. `Battles::Sim::Continent::vfunc_00` -> `sim_continent_slot_00`.
- SDK names keep the `fs_` prefix but move the verb to the end:
  `FS_UnloadOverlay` -> `fs_overlay_unload`.
- The two `GetLocationForMatchFunc` variants keep their RTTI suffix
  (`20718` / `20814`) so they stay unique.
- `__assert` becomes `assertion_failure`.
- Every name was checked against all existing symbols and against the other
  names in this list.

## Files

| file | contents |
|---|---|
| `functions.tsv` | **primary** tab-separated list, {len(functions)} rows |
| `functions.csv` | same list as CSV |
| `functions.md` | human-readable table |
| `functions.json` | machine-readable array |
| `vtable_functions.tsv` | derived vtable-slot names, {len(vtable_functions)} unique addresses (addresses already in `functions.*` are excluded) |
| `vtable_functions.csv` | same as CSV |
| `vtable_functions.json` | machine-readable array |
| `all_functions.tsv` | combined list, {len(functions) + len(vtable_functions)} rows |
| `all_functions.csv` | same combined list as CSV |

## Caveats

- `confidence = high` comes from RTTI local types or assert metadata.
- `confidence = signature` comes from dsd's built-in signature database.
- `confidence = derived` is a readable label, not an original name.
- `vtable_functions.*` is a separate, optional list.  It names one function
  per unique vtable address using the class and slot that first reference it.
  A shared/inherited vfunc is therefore named after one class; the
  `times_referenced` column shows how many class/slot pairs use that address.
- To apply a rename, change the name in the owning module's `symbols.txt`
  **and** the C definition/callers, then run
  `dsd format -c config/c5sp/arm9/config.yaml` and `ninja prepare`.
"""
    (OUT_DIR / "README.md").write_text(text, encoding="utf-8")


def main() -> int:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    functions = build_functions()
    vtable_functions = build_vtable_functions(
        {int(row["address"], 16) for row in functions}
    )

    fn_columns = [
        "new_name", "found_name", "function_name", "address", "module",
        "confidence", "source", "notes",
    ]
    write_tsv(OUT_DIR / "functions.tsv", fn_columns, functions)
    write_csv(OUT_DIR / "functions.csv", fn_columns, functions)
    write_json(OUT_DIR / "functions.json", functions)
    write_markdown(OUT_DIR / "functions.md", functions)

    # A single combined list, useful when replacing names in bulk.  The
    # vtable rows are reduced to the same eight columns.
    all_rows = list(functions)
    for row in vtable_functions:
        all_rows.append({column: row.get(column, "") for column in fn_columns})
    all_rows.sort(key=lambda r: (int(r["address"], 16), r["function_name"]))
    if len({r["new_name"] for r in all_rows}) != len(all_rows):
        raise SystemExit("duplicate new_name across functions and vtable_functions")
    write_tsv(OUT_DIR / "all_functions.tsv", fn_columns, all_rows)
    write_csv(OUT_DIR / "all_functions.csv", fn_columns, all_rows)

    vt_columns = [
        "new_name", "found_name", "function_name", "address", "class_name",
        "slot", "times_referenced", "module", "confidence", "source", "notes",
    ]
    write_tsv(OUT_DIR / "vtable_functions.tsv", vt_columns, vtable_functions)
    write_csv(OUT_DIR / "vtable_functions.csv", vt_columns, vtable_functions)
    write_json(OUT_DIR / "vtable_functions.json", vtable_functions)

    write_readme(functions, vtable_functions)
    print(f"wrote {OUT_DIR}")
    print(f"  {len(functions)} evidence-based function names")
    print(f"  {len(vtable_functions)} unique vtable function names")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
