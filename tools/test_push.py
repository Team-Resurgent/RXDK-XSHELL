"""Checks push_xshell.py against an in-memory stand-in for the console: it finds
C: under either name, keeps the console's own XBE once, and does not resend
files that are already there.

Usage: python tools/test_push.py
"""
import builtins, contextlib, ftplib, getpass, importlib.util, io, sys, tempfile
from pathlib import Path

SCRIPT = Path(__file__).resolve().parent.parent / "push_xshell.py"
files, dirs = {}, set()


class Fake:
    data = 0  # transfers and listings, each of which takes a data port
    def __init__(s): s.at = "/"
    def connect(s, *a, **k): pass
    def login(s, *a): pass
    def quit(s): pass
    def voidcmd(s, c): pass
    def cwd(s, p):
        if p not in dirs: raise ftplib.error_perm("550")
        s.at = p
    def mkd(s, p): dirs.add(p)
    def size(s, p):
        if p not in files: raise ftplib.error_perm("550")
        return len(files[p])
    def storbinary(s, cmd, f): Fake.data += 1; files[s.at + "/" + cmd[5:]] = f.read()
    def retrlines(s, c, cb):
        Fake.data += 1
        for p, d in files.items():
            folder, _, n = p.rpartition("/")
            if folder == s.at: cb(f"-rw 1 a a {len(d)} Jan 1 2000 {n}")
    def rename(s, a, b): files[s.at + "/" + b] = files.pop(s.at + "/" + a)
ftplib.FTP = Fake
builtins.input = getpass.getpass = lambda *a: "x"
spec = importlib.util.spec_from_file_location("push", SCRIPT)
sys.argv = ["push"]
push = importlib.util.module_from_spec(spec)
spec.loader.exec_module(push)

with tempfile.TemporaryDirectory() as temporary:
    push.XBE = Path(temporary) / "XShell.xbe"
    push.XBE.write_bytes(b"new build")
    assets = [p for p in push.ASSETS.rglob("*") if p.is_file()]
    json_count = sum(p.suffix == ".json" for p in assets)
    for root in push.ROOTS:
        files.clear()
        dirs.clear()
        dirs.add(root)
        files[root + "/xshell.xbe"] = b"old"
        for run in (1, 2):
            Fake.data = 0
            with contextlib.redirect_stdout(io.StringIO()):
                push.main()
        # The second time: the JSON, one listing and the XBE.
        assert Fake.data == json_count + 2, (root, Fake.data)
        assert files[root + "/xshell.xbe"] == b"new build", root
        assert files[root + "/xshell_original.xbe"] == b"old", root
        assert len(files) == len(assets) + 2, root
        print(f"{root}: passed")
