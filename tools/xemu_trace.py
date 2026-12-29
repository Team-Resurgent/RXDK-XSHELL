"""Boot an XBE in xemu with breakpoints at its startup milestones.

Usage: python xemu_trace.py <xbe> <map file> <work dir> [extra hex address...]
Reports which breakpoints are reached, and where the CPU is at the end.
"""
import re
import socket
import struct
import subprocess
import sys
import time
from pathlib import Path

from xemu_test import KIT, config, make_iso

GDB_PORT = 4477
MILESTONES = ["_XapiTitleStartup", "_mainXapiStartup", "_mainCRTStartup", "__rtinit", "__cinit", "_mainXapiStartup@4", "_main", "_XapiBootToDash@12",
              "_XapiCallThreadNotifyRoutines@4", "__amsg_exit", "_abort", "_exit"]


class Gdb:
    def __init__(self):
        for _ in range(60):
            try:
                self.sock = socket.create_connection(("127.0.0.1", GDB_PORT), timeout=5)
                return
            except OSError:
                time.sleep(0.5)
        raise SystemExit("no debugger connection")

    def send(self, text):
        self.sock.sendall(f"${text}#{sum(text.encode()) & 0xFF:02x}".encode())

    def receive(self, timeout):
        self.sock.settimeout(timeout)
        data = b""
        while not re.search(rb"\$[^#]*#..", data):
            data += self.sock.recv(4096)
        self.sock.sendall(b"+")
        return re.search(rb"\$([^#]*)#..", data).group(1).decode()

    def ask(self, text, timeout=10):
        self.send(text)
        return self.receive(timeout)

    def registers(self):
        raw = bytes.fromhex(self.ask("g")[:128])
        names = "eax ecx edx ebx esp ebp esi edi eip eflags".split()
        return dict(zip(names, struct.unpack_from("<10I", raw)))

    def words(self, address, count):
        reply = self.ask(f"m{address:x},{4 * count:x}")
        if reply.startswith("E"):
            return []
        return list(struct.unpack(f"<{len(reply) // 8}I", bytes.fromhex(reply)))


def symbols(map_file):
    found = {}
    text = Path(map_file).read_text(errors="replace")
    if text.startswith("Address"):  # lld's map: image-relative, symbols indented
        exe = Path(map_file).with_suffix(".exe").read_bytes()
        base = struct.unpack_from("<I", exe, struct.unpack_from("<I", exe, 0x3C)[0] + 52)[0]
        for line in text.splitlines():
            match = re.match(r"([0-9a-f]{8}) [0-9a-f]{8} +\d+ {17}(.+)$", line)
            if match:
                found.setdefault(match.group(2), base + int(match.group(1), 16))
        return found
    for line in text.splitlines():
        match = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s", line)
        if match:
            found.setdefault(match.group(1), int(match.group(2), 16))
    return found


def relocated(table, map_file, xbe):
    """Turn linker addresses into XBE addresses, matching sections by name."""
    exe = Path(map_file).with_suffix(".exe").read_bytes()
    pe = struct.unpack_from("<I", exe, 0x3C)[0]
    count, opt = struct.unpack_from("<H", exe, pe + 6)[0], struct.unpack_from("<H", exe, pe + 20)[0]
    base = struct.unpack_from("<I", exe, pe + 52)[0]
    linked = []
    for i in range(count):
        name, size, rva = struct.unpack_from("<8sII", exe, pe + 24 + opt + 40 * i)
        linked.append((name.rstrip(b"\0"), base + rva, size))
    x = Path(xbe).read_bytes()
    u = lambda o: struct.unpack_from("<I", x, o)[0]
    xbase, loaded = u(0x104), {}
    for i in range(u(0x11C)):
        head = u(0x120) - xbase + 0x38 * i
        name = x[u(head + 20) - xbase:].split(b"\0")[0][:8]
        loaded[name] = u(head + 4)
    out = {}
    for symbol, address in table.items():
        for name, start, size in linked:
            if start <= address < start + size and name in loaded:
                out[symbol] = loaded[name] + address - start
    return out


def main(xbe, map_file, work, *extra):
    work = Path(work).resolve()
    work.mkdir(parents=True, exist_ok=True)
    table = relocated(symbols(map_file), map_file, xbe)
    wanted = {table[n]: n for n in MILESTONES if n in table}
    wanted.update({int(a, 16): a for a in extra})
    print("breakpoints:", {n: hex(a) for a, n in wanted.items()})
    iso = make_iso(Path(xbe).resolve(), work, "trace")
    process = subprocess.Popen(
        [str(KIT / "xemu.exe"), "-config_path", str(config(work, iso)), "-snapshot",
         "-accel", "tcg", "-S", "-gdb", f"tcp:127.0.0.1:{GDB_PORT}"],
        cwd=work, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        gdb = Gdb()
        for address in wanted:
            print(" set", wanted[address], gdb.ask(f"Z1,{address:x},1") if len(wanted) <= 4
                  else gdb.ask(f"Z0,{address:x},1"))
        deadline = time.time() + 90
        gdb.send("c")
        while time.time() < deadline:
            try:
                gdb.receive(max(1, deadline - time.time()))
            except socket.timeout:
                break
            r = gdb.registers()
            name = wanted.get(r["eip"], hex(r["eip"]))
            stack = gdb.words(r["esp"], 6)
            print(f"hit {name}  stack: {' '.join(f'{v:08x}' for v in stack)}")
            for kind in ("Z0", "Z1"):
                gdb.ask(f"{kind.lower()},{r['eip']:x},1")
            gdb.send("c")
        gdb.sock.sendall(b"\x03")
        try:
            gdb.receive(10)
            r = gdb.registers()
            print("stopped at eip", hex(r["eip"]), "esp", hex(r["esp"]))
            print("stack:", " ".join(f"{v:08x}" for v in gdb.words(r["esp"], 32)))
            header = gdb.words(0x10000, 1)
            print("image at 0x10000:", "XBEH" if header == [0x48454258] else header)
        except (socket.timeout, OSError) as error:
            print("could not stop the CPU:", error)
    finally:
        process.kill()


if __name__ == "__main__":
    main(*sys.argv[1:])
