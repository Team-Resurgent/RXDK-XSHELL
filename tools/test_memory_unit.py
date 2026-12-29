"""Check that looking at a memory unit does not write over it.

RXDK's XReadMUMetaData once asked for a write instead of a read (the desktop
value of IRP_MJ_READ), so choosing Memory Unit Tools overwrote the unit's volume
header with whatever was in memory. Boots the relinked XShell in xemu with a
blank unit in port 1, opens the unit chooser and compares the unit's image.

Usage: python tools/test_memory_unit.py <work dir>
"""
import struct
import sys
from pathlib import Path

import xemu_input

ROOT = Path(__file__).resolve().parent.parent
XBE = ROOT / "analysis" / "xshell_rxdk.xbe"
# Settings and Tools, Memory Unit Tools.
STEPS = ["wait:200", "x", "wait:30"] + ["down"] * 4 + ["wait:20", "a", "wait:90"]


def blank_unit():
    """An 8 MB unit formatted the way xemu formats a new one."""
    data = bytearray(8 * 1024 * 1024)
    data[:4096] = struct.pack("<IIIIH", 0x58544146, 0x12345678, 4, 1, 0).ljust(4096, b"\xff")
    data[4096:4100] = struct.pack("<I", 0xFFFFFFF8)
    return bytes(data)


def main(work):
    image = Path(work).resolve() / "memory_unit.img"
    image.parent.mkdir(parents=True, exist_ok=True)
    before = blank_unit()
    image.write_bytes(before)  # -snapshot does not cover a memory unit
    original = xemu_input.config

    def config(folder, iso):
        path = original(folder, iso)
        path.write_text(path.read_text(encoding="utf-8")
                        + "[input.peripherals.port1]\nperipheral_type_0 = 1\n"
                        f"peripheral_param_0 = '{image}'\n", encoding="utf-8")
        return path

    xemu_input.config = config
    try:
        xemu_input.main(str(XBE), "memory_unit", work, *STEPS)
    finally:
        xemu_input.config = original
    ok = image.read_bytes()[:4096] == before[:4096]
    print("OK: the unit's header is untouched" if ok
          else "FAIL: the unit's header was overwritten")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
