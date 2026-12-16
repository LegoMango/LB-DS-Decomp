#!/usr/bin/env python3
"""python tools/fix_header.py ROM: write the two DS header checksums into a rebuilt ROM.

ds-decomp's `dsd rom build` leaves these two fields empty, so the rebuilt ROM differs from the original in
exactly those 4 bytes:

  -  0x6Ch: secure area checksum. CRC-16 with polynomial 0x1021, initial value 0x0001, input not reflected, output
     reflected, final xor 0xFFFF, over the ROM's bytes 0x0000..0x006B; stored big endian.
  - 0x15Eh: header checksum. CRC-16 with polynomial 0x8005, initial value 0xFFFF, input and output reflected, final
     xor 0x0000, over the ROM's bytes 0x0000..0x015D with the secure area checksum already written; stored
     little endian.

Both are computed over the rebuilt ROM's own bytes (they were at mastering time), so a rebuild ends up identical
to the original, byte for byte, with no data read from it.
"""
import struct
import sys
from pathlib import Path

# (offset, endian, poly, init, reflect_in, reflect_out, xorout, last byte covered), in write order: the header
# checksum covers the secure area checksum, so it goes last
CHECKSUMS = [
    (0x006C, "big", 0x1021, 0x0001, False, True, 0xFFFF, 0x006B),
    (0x015E, "little", 0x8005, 0xFFFF, True, True, 0x0000, 0x015D),
]


def reflected(value: int, bits: int) -> int:
    out = 0
    for _ in range(bits):
        out = (out << 1) | (value & 1)
        value >>= 1
    return out


def crc16(data: bytes, poly: int, init: int, reflect_in: bool, reflect_out: bool, xorout: int) -> int:
    crc = init
    for byte in data:
        if reflect_in:
            byte = reflected(byte, 8)
        crc ^= byte << 8
        crc &= 0xFFFF
        for _ in range(8):
            crc = ((crc << 1) ^ poly) & 0xFFFF if crc & 0x8000 else (crc << 1) & 0xFFFF
    if reflect_out:
        crc = reflected(crc, 16)
    return crc ^ xorout


def fix(path: Path) -> None:
    rom = bytearray(path.read_bytes())
    for at, endian, poly, init, refine, refout, xorout, last in CHECKSUMS:
        value = crc16(rom[:last + 1], poly, init, refine, refout, xorout)
        old = rom[at:at + 2]
        rom[at:at + 2] = value.to_bytes(2, endian)
        print(f"{path}: header {at:#06x}: {old.hex()} -> {rom[at:at + 2].hex()}")
    path.write_bytes(rom)


def main(argv: list[str]) -> int:
    if len(argv) != 2:
        print(__doc__, file=sys.stderr)
        return 1
    fix(Path(argv[1]).resolve())
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
