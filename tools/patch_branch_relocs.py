#!/usr/bin/env python3
"""Rewrite intra-object branch placeholders in a CodeWarrior ELF object so
they match the convention used by ds-decomp's delink objects (the instruction
encodes the relocation addend), while preserving opcode/form bits.

This is a no-op semantically: these objects are only used for objdiff.
Usage: patch_branch_relocs.py file.o [file.o ...]
"""
import sys

from elftools.elf.elffile import ELFFile

# ARM ELF relocation types for branches
R_ARM_PC24 = 1
R_ARM_CALL = 28
R_ARM_JUMP24 = 29
R_ARM_THM_CALL = 10
R_ARM_THM_JUMP24 = 30
ARM_TYPES = (R_ARM_PC24, R_ARM_CALL, R_ARM_JUMP24)
THUMB_TYPES = (R_ARM_THM_CALL, R_ARM_THM_JUMP24)


def enc_arm(old, addend):
    return (old & 0xFF000000) | ((addend >> 2) & 0x00FFFFFF)


def enc_thumb(old_hw1, old_hw2, addend):
    v = addend & 0x1FFFFFF
    S = (v >> 24) & 1
    I1 = (v >> 23) & 1
    I2 = (v >> 22) & 1
    imm10 = (v >> 12) & 0x3FF
    imm11 = (v >> 1) & 0x7FF
    J1 = (I1 ^ S) ^ 1
    J2 = (I2 ^ S) ^ 1
    hw1 = (old_hw1 & 0xF800) | (S << 10) | imm10
    hw2 = (old_hw2 & 0xD000) | (J1 << 13) | (J2 << 11) | imm11
    return hw1, hw2


def patch(path):
    data = bytearray(open(path, 'rb').read())
    changed = 0
    with open(path, 'rb') as f:
        elf = ELFFile(f)
        symtab = elf.get_section_by_name('.symtab')
        for sec in elf.iter_sections():
            if sec['sh_type'] != 'SHT_RELA':
                continue
            tsec = elf.get_section(sec['sh_info'])
            if tsec is None or not (tsec['sh_flags'] & 0x4):  # SHF_EXECINSTR
                continue
            base = tsec['sh_offset']
            for r in sec.iter_relocations():
                t = r['r_info_type']
                if t not in ARM_TYPES and t not in THUMB_TYPES:
                    continue
                sym = symtab.get_symbol(r['r_info_sym'])
                if sym['st_shndx'] == 'SHN_UNDEF':
                    continue  # external: object already matches target
                off = base + r['r_offset']
                addend = r['r_addend']
                if t in THUMB_TYPES:
                    old1 = data[off] | (data[off + 1] << 8)
                    old2 = data[off + 2] | (data[off + 3] << 8)
                    h1, h2 = enc_thumb(old1, old2, addend)
                    data[off] = h1 & 0xFF
                    data[off + 1] = (h1 >> 8) & 0xFF
                    data[off + 2] = h2 & 0xFF
                    data[off + 3] = (h2 >> 8) & 0xFF
                else:
                    old = int.from_bytes(data[off:off + 4], 'little')
                    w = enc_arm(old, addend)
                    data[off:off + 4] = w.to_bytes(4, 'little')
                changed += 1
    if changed:
        open(path, 'wb').write(data)
    return changed


if __name__ == '__main__':
    total = 0
    for p in sys.argv[1:]:
        total += patch(p)
    if len(sys.argv) > 2:
        print(f"patched {total} relocations in {len(sys.argv) - 1} files")
