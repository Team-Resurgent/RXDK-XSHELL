"""Check that the initialisers of the launcher's global objects are run.

Usage: python test_initialisers.py [xbe]
The C runtime calls what is in its table before main. A launcher built without one
of these starts with that object never made. Reads the built XBE and its map
(analysis/xshell_rxdk.xbe by default); no emulator.
"""
import struct
import sys
from pathlib import Path

import xemu_launch
import xemu_trace

ROOT = Path(__file__).resolve().parent.parent
# In the order the console ran them.
WANTED = ("MakeConfig", "MakeSounds", "MakeHardDisk", "MakeMemoryUnits", "MakeProgramList")


def main(xbe=ROOT / "analysis" / "xshell_rxdk.xbe"):
    xbe = Path(xbe).resolve()
    map_file = xbe.with_suffix(".map")
    symbols = xemu_trace.relocated(xemu_trace.symbols(map_file), map_file, xbe)
    data, word, base = xemu_launch.header(xbe)

    def read(va):
        for i in range(word(0x11C)):
            at = word(0x120) - base + 0x38 * i
            start, size, raw = word(at + 4), word(at + 8), word(at + 12)
            if start <= va < start + size:
                return struct.unpack_from("<I", data, raw + va - start)[0]
        raise SystemExit(f"{va:08x} is in no section")

    run = [read(va) for va in range(symbols["___xc_a"], symbols["___xc_z"], 4)]
    run = [va for va in run if va]
    found = [name for va in run for name in WANTED if symbols.get("_" + name) == va]
    if found != list(WANTED) or len(run) != len(WANTED):
        raise SystemExit(f"FAILED: the table runs {len(run)} functions, {found or 'none'} of them ours")
    print(f"OK: all {len(WANTED)} initialisers are run, in order")


if __name__ == "__main__":
    main(*sys.argv[1:])
