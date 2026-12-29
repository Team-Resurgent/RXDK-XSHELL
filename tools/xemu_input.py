"""Drive a controller in xemu by editing what XInputGetState returns.

Usage: python xemu_input.py <xbe> <name> <work dir> <step>...
Steps, run in order, one frame being one controller poll:
  wait:N      let N frames pass
  run:N       stop intercepting for N seconds, then take over again (for long
              work such as a wipe: much faster than waiting frame by frame)
  up down left right start back a b x y black white
              press for a few frames, then release
  shot:label  save the screen to <work dir>/<name>_label.png, from the console's
              frame buffer (so it works with the host's display off)
  launch:N    press A, stop intercepting, let the console run N seconds,
              save <name>_launched.png (what A starts is a different program)
Works on the original XBE and on the relinked one.
"""
import socket
import struct
import subprocess
import sys
import time
import zlib
from pathlib import Path

from xemu_test import KIT, config, make_iso
from xemu_trace import GDB_PORT, Gdb, relocated, symbols

ROOT = Path(__file__).resolve().parent.parent
DIGITAL = {"up": 1, "down": 2, "left": 4, "right": 8, "start": 0x10, "back": 0x20}
ANALOG = ["a", "b", "x", "y", "black", "white"]
HOLD = 4
SCANOUT = 0xFD600800  # NV2A: where the picture being shown starts in memory
WIDTH, HEIGHT = 640, 480


def get_state_address(xbe):
    """Where XInputGetState is: from the map for our build, else the original's."""
    if xbe.name in ("xshell_5849.xbe", "xshell_rxdk.xbe"):
        map_file = xbe.with_suffix(".map")
        table = relocated(symbols(map_file), map_file, xbe)
        return table["_XInputGetState@8"]
    return 0x199E23


class Pad:
    def __init__(self, gdb, poll):
        self.gdb, self.poll = gdb, poll
        self.packet, self.last, self.frames = 0, None, 0
        gdb.ask(f"Z0,{poll:x},1")

    def run(self, seconds):
        """Let the console run freely, then stop it and intercept again."""
        self.gdb.ask(f"z0,{self.poll:x},1")
        self.gdb.send("c")
        time.sleep(seconds)
        self.gdb.sock.sendall(b"\x03")
        self.gdb.receive(30)
        self.gdb.ask(f"Z0,{self.poll:x},1")

    def finish(self):
        """Called after the last step, with the emulator still running."""

    def frame(self, button=None):
        """Run to the next poll and replace the state it returns."""
        self.gdb.send("c")
        self.gdb.receive(60)
        sp = self.gdb.registers()["esp"]
        back, _, state = self.gdb.words(sp, 3)
        self.gdb.ask(f"z0,{self.poll:x},1")
        self.gdb.ask(f"Z0,{back:x},1")
        self.gdb.send("c")
        self.gdb.receive(10)
        if button != self.last:
            self.packet, self.last = self.packet + 1, button
        analog = bytes(255 if name == button else 0 for name in ANALOG) + b"\0\0"
        data = struct.pack("<IH", self.packet + 1000, DIGITAL.get(button, 0)) + analog + bytes(8)
        self.gdb.ask(f"M{state:x},{len(data):x}:{data.hex()}")
        self.gdb.ask(f"z0,{back:x},1")
        self.gdb.ask(f"Z0,{self.poll:x},1")
        self.frames += 1


def save_screen(gdb, path):
    """Write the picture the console is showing, 640x480 X8R8G8B8, as a PNG."""
    start = gdb.words(SCANOUT, 1)[0]
    pixels = bytearray()
    for at in range(0, WIDTH * HEIGHT * 4, 0x800):
        pixels += bytes.fromhex(gdb.ask(f"m{0x80000000 + start + at:x},800"))
    rows = bytearray()
    for y in range(HEIGHT):
        line = pixels[y * WIDTH * 4:(y + 1) * WIDTH * 4]
        rgb = bytearray(WIDTH * 3)
        rgb[0::3], rgb[1::3], rgb[2::3] = line[2::4], line[1::4], line[0::4]
        rows += b"\0" + rgb

    def chunk(kind, body):
        return (struct.pack(">I", len(body)) + kind + body
                + struct.pack(">I", zlib.crc32(kind + body)))

    header = struct.pack(">IIBBBBB", WIDTH, HEIGHT, 8, 2, 0, 0, 0)
    path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header)
                     + chunk(b"IDAT", zlib.compress(bytes(rows))) + chunk(b"IEND", b""))


def main(xbe, name, work, *steps):
    xbe, work = Path(xbe).resolve(), Path(work).resolve()
    work.mkdir(parents=True, exist_ok=True)
    iso = make_iso(xbe, work, name)
    settings = config(work, iso)
    settings.write_text(settings.read_text(encoding="utf-8") + "[input.bindings]\nport1 = 'keyboard'\n",
                        encoding="utf-8")
    process = subprocess.Popen(
        [str(KIT / "xemu.exe"), "-config_path", str(settings), "-snapshot",
         "-accel", "tcg", "-S", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        pad = Pad(Gdb(), get_state_address(xbe))
        for step in steps:
            kind, _, value = step.partition(":")
            try:
                if kind == "wait":
                    for _ in range(int(value)):
                        pad.frame()
                elif kind == "run":
                    pad.run(int(value))
                elif kind == "launch":
                    pad.frame("a")  # one poll is enough: the launcher exits
                    pad.gdb.ask(f"z0,{pad.poll:x},1")
                    pad.gdb.send("c")
                    time.sleep(int(value))
                    subprocess.run(
                        ["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File",
                         str(ROOT / "tools" / "capture_window.ps1"), "-ProcessId", str(process.pid),
                         "-Path", str(work / f"{name}_launched.png")], check=False)
                elif kind == "shot":
                    save_screen(pad.gdb, work / f"{name}_{value}.png")
                else:
                    for _ in range(HOLD):
                        pad.frame(kind)
                    for _ in range(HOLD):
                        pad.frame()
            except socket.timeout:
                print(f"no controller poll during '{step}' after {pad.frames} frames")
                subprocess.run(
                    ["powershell", "-NoProfile", "-ExecutionPolicy", "Bypass", "-File",
                     str(ROOT / "tools" / "capture_window.ps1"), "-ProcessId", str(process.pid),
                     "-Path", str(work / f"{name}_stopped.png")], check=False)
                return
            print(f"{step}: ok at frame {pad.frames}")
        pad.finish()
    finally:
        process.kill()


if __name__ == "__main__":
    main(*sys.argv[1:])
