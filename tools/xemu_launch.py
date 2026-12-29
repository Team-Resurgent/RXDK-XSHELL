"""Check that the relink with src/ starts programs the way the console's code does.

Usage: python tools/xemu_launch.py <work dir> [--force FLAGS] <step>...
Steps are xemu_input.py's; they must end in the console restarting (starting a
program, or choosing another language). The same steps run on the relink with
src/ (xshell_rxdk.xbe) and on the one without (xshell_5849.xbe), and at
HalReturnToFirmware the kind of restart and the launch data page are compared.

--force FLAGS asks the first-run questions named by the bits of FLAGS, as
StartupStep knows them (1 language, 2 clock, 4 time zone, 8 daylight saving).

Examples, from the program list and from the first-run questions:
  python tools/xemu_launch.py out/launch wait:300 down wait:60 a wait:600
  python tools/xemu_launch.py out/launch --force 1 wait:300 down a wait:600
"""
import struct
import sys
from pathlib import Path

import console_map
import xemu_input

ROOT = Path(__file__).resolve().parent.parent
BUILDS = ("xshell_rxdk", "xshell_5849")
HAL_RETURN_TO_FIRMWARE, LAUNCH_DATA_PAGE = 49, 164  # kernel ordinals
STARTUP_STEP = 0x2B6AA
CONSOLE_CODE = 0x11000  # where .xstext starts in the console's binary


class Restarted(Exception):
    pass


def header(xbe):
    data = xbe.read_bytes()
    word = lambda offset: struct.unpack_from("<I", data, offset)[0]
    return data, word, word(0x104)


def kernel_slot(xbe, ordinal):
    """The address in the loaded image of the kernel import `ordinal`."""
    data, word, base = header(xbe)
    sections = []
    for i in range(word(0x11C)):
        at = word(0x120) - base + 0x38 * i
        sections.append((word(at + 4), word(at + 8), word(at + 12), word(at + 16)))
    for key in (0x5B6D40B6, 0xEFB1F152, 0x46437DCD):  # retail, debug, Chihiro
        table = word(0x158) ^ key
        for address, _, raw, size in sections:
            if address <= table < address + size:
                offset = raw + table - address
                for n in range(400):
                    entry = word(offset + 4 * n)
                    if not entry:
                        break
                    if entry == 0x80000000 | ordinal:
                        return table + 4 * n
    raise SystemExit(f"{xbe.name} does not import kernel ordinal {ordinal}")


def startup_step(xbe):
    if xbe.name == "xshell_rxdk.xbe":
        map_file = xbe.with_suffix(".map")
        table = xemu_input.relocated(xemu_input.symbols(map_file), map_file, xbe)
        return table[console_map.functions()[STARTUP_STEP]]
    data, word, base = header(xbe)
    for i in range(word(0x11C)):
        at = word(0x120) - base + 0x38 * i
        if data[word(at + 20) - base:].split(b"\0")[0] == b".xstext":
            return word(at + 4) + STARTUP_STEP - CONSOLE_CODE
    raise SystemExit(f"{xbe.name} has no .xstext section")


def run(xbe, work, force, steps):
    """What the steps made `xbe` hand to the kernel: (routine, page)."""
    seen = {}

    class Pad(xemu_input.Pad):
        def __init__(self, gdb, poll):
            if force:
                at = startup_step(xbe)
                gdb.ask(f"Z0,{at:x},1")
                gdb.send("c")
                gdb.receive(120)
                stack = gdb.registers()["esp"]
                flags = gdb.words(stack, 3)[2] | force
                gdb.ask(f"M{stack + 8:x},4:{struct.pack('<I', flags).hex()}")
                gdb.ask(f"z0,{at:x},1")
            super().__init__(gdb, poll)
            self.reboot = None
            registers = gdb.registers

            def watched():
                values = registers()
                if self.reboot and values["eip"] == self.reboot:
                    routine = gdb.words(values["esp"], 2)[1]
                    page = gdb.words(seen["pointer"], 1)[0]
                    words = []
                    if page:
                        for i in range(0, 0x400, 0x80):
                            words += gdb.words(page + 4 * i, 0x80)
                    seen["result"] = routine, struct.pack(f"<{len(words)}I", *words)
                    raise Restarted
                return values

            gdb.registers = watched

        def frame(self, button=None):
            if not self.reboot and self.frames:
                # The kernel has filled in the image's imports by the first poll.
                self.reboot = self.gdb.words(kernel_slot(xbe, HAL_RETURN_TO_FIRMWARE), 1)[0]
                seen["pointer"] = self.gdb.words(kernel_slot(xbe, LAUNCH_DATA_PAGE), 1)[0]
                self.gdb.ask(f"Z0,{self.reboot:x},1")
            super().frame(button)

    original = xemu_input.Pad
    xemu_input.Pad = Pad
    try:
        xemu_input.main(str(xbe), xbe.stem, work, *steps)
    except Restarted:
        pass
    finally:
        xemu_input.Pad = original
    return seen.get("result")


def describe(result):
    if not result:
        return "did not restart"
    routine, page = result
    if not page:
        return f"restart {routine}, no launch data"
    kind, title = struct.unpack_from("<II", page)
    path = page[8:0x208].split(b"\0")[0].decode("latin-1")
    return f"restart {routine}, type {kind:#x}, title {title:#x}, path '{path}'"


def main(work, *steps):
    force = 0
    if steps and steps[0] == "--force":
        force, steps = int(steps[1], 0), steps[2:]
    results = []
    for name in BUILDS:
        results.append(run(ROOT / "analysis" / f"{name}.xbe", work, force, steps))
        print(f"{name}: {describe(results[-1])}")
    if not all(results):
        print("FAIL: a build did not restart the console")
        return 1
    (routine, page), (expected_routine, expected_page) = results
    wrong = []
    if routine != expected_routine:
        wrong.append(f"kind of restart {routine}, the console's {expected_routine}")
    differing = [i for i, (a, b) in enumerate(zip(page, expected_page)) if a != b]
    if differing or len(page) != len(expected_page):
        wrong.append(f"launch data differs at {len(differing)} bytes, "
                     f"first {differing[:1]}")
    for message in wrong:
        print(f"FAIL: {message}")
    if not wrong:
        print("OK: both builds restart the console the same way")
    return 1 if wrong else 0


if __name__ == "__main__":
    sys.exit(main(*sys.argv[1:]))
