"""Where a function of the console's XShell is in our build.

tools/console_functions.tsv records it by the console's address and the name in
the linked program, which is how the tests name what to watch.
"""
import re
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXE = ROOT / "analysis" / "xshell_rxdk.exe"
MAP = ROOT / "analysis" / "xshell_rxdk.map"
TOOLS = Path(__file__).resolve().parent


def rows(name):
    text = (TOOLS / name).read_text(encoding="utf-8")
    return [line.split("\t") for line in text.splitlines() if line]


def functions():
    """{console address: name in the linked program}"""
    return {int(address, 16): name for address, name in rows("console_functions.tsv")}


def symbols(map_file=MAP):
    """{name: address} from lld's map, which demangles most C++ names."""
    out = {}
    for line in map_file.read_text(encoding="utf-8", errors="replace").splitlines():
        found = re.match(r"([0-9a-f]{8}) [0-9a-f]{8} +\d+ {17}(.+?)\s*$", line)
        if found:  # the map is relative to the image base
            out.setdefault(found.group(2), 0x10000 + int(found.group(1), 16))
    return out


def plain(symbol):
    """`Class::name` or `name`, however the map spells it."""
    nested = re.match(r"__ZN(\d+)", symbol)
    if nested:
        at = nested.end()
        owner = symbol[at:at + int(nested.group(1))]
        length = re.match(r"\d+", symbol[at + len(owner):]).group(0)
        start = at + len(owner) + len(length)
        return f"{owner}::{symbol[start:start + int(length)]}"
    outer = re.match(r"__ZL?(\d+)", symbol)
    if outer:
        return symbol[outer.end():outer.end() + int(outer.group(1))]
    return re.sub(r"^[_@]|@\d+$|\(.*", "", symbol)


def read(exe, address, size):
    """Bytes at a virtual address of a linked program; zeros where it holds none."""
    header = struct.unpack_from("<I", exe, 0x3C)[0]
    count = struct.unpack_from("<H", exe, header + 6)[0]
    optional = struct.unpack_from("<H", exe, header + 20)[0]
    base = struct.unpack_from("<I", exe, header + 24 + 28)[0]
    for i in range(count):
        virtual, rva, stored, raw = struct.unpack_from("<IIII", exe, header + 24 + optional + 40 * i + 8)
        offset = address - base - rva
        if 0 <= offset < max(virtual, stored):
            return exe[raw + offset:raw + min(offset + size, stored)].ljust(size, b"\0")
    raise ValueError(f"{address:08x} is in no section")


def flat(exe, base=0x10000):
    """The program as it is loaded: the byte at address a is image[a - base]."""
    header = struct.unpack_from("<I", exe, 0x3C)[0]
    count = struct.unpack_from("<H", exe, header + 6)[0]
    optional = struct.unpack_from("<H", exe, header + 20)[0]
    out = bytearray()
    for i in range(count):
        virtual, rva, stored, raw = struct.unpack_from("<IIII", exe, header + 24 + optional + 40 * i + 8)
        end = rva + max(virtual, stored)
        out += bytes(max(0, end - len(out)))
        out[rva:rva + min(virtual or stored, stored)] = exe[raw:raw + min(virtual or stored, stored)]
    return bytes(out)
