"""Link the frontend and the race into one TDOverdrive.exe.

Both programs are complete: generated code, host code and the whole toolkit,
with the same symbol names. The race's objects and toolkit libraries are
copied with every symbol they define renamed tdr_*, the frontend keeps its
names except WinMain/main, and single/launcher.c picks one at start. System
libraries, SDL3 and the DSP library are shared.

    python scripts/link_single.py            (after both `build windows`)

Writes build-single/TDOverdrive.exe.
"""
import re, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent.parent          # td2002
RACE = HERE.parent / "tdgame"
OUT = HERE / "build-single"
BIN = next((HERE / "third_party").glob("llvm-mingw-*")) / "bin"


def tool(name):
    return str(BIN / (name + ".exe"))


def link_line(build, target):
    """(objects, link items) of target's link edge in build.ninja."""
    t = (build / "build.ninja").read_text(encoding="utf-8")
    m = re.search(r"^build %s\.exe: \S+ (.*?) \|.*?\n(.*?)\n\n" % target, t, re.S | re.M)
    objs = [build / o for o in m.group(1).split()]
    libs = re.search(r"^  LINK_LIBRARIES = (.*)$", m.group(2), re.M).group(1)
    return objs, libs.replace("$:", ":").split()


def defined(files):
    out = subprocess.run([tool("llvm-nm"), "--defined-only", "--extern-only",
                          "--format=just-symbols", *map(str, files)],
                         check=True, stdout=subprocess.PIPE, text=True).stdout
    return {s for s in (l.strip() for l in out.splitlines())
            if s and not s.endswith(":")}


def main():
    fb, rb = HERE / "build-win", RACE / "build-win"
    fobj, flib = link_line(fb, "td2002_recomp")
    robj, rlib = link_line(rb, "tdgame_recomp")
    own = lambda libs: list(dict.fromkeys(l for l in libs if l.startswith("xboxrecomp/")))
    tmp = OUT / "race"
    tmp.mkdir(parents=True, exist_ok=True)
    rfiles = robj + [rb / l for l in own(rlib)]
    syms = defined(rfiles)
    (tmp / "syms.txt").write_text("".join(f"{s} tdr_{s}\n" for s in sorted(syms)))
    (tmp / "front.txt").write_text("WinMain tdf_WinMain\nmain tdf_main\n")

    def redefine(src, dst, table):
        subprocess.run([tool("llvm-objcopy"), f"--redefine-syms={table}",
                        str(src), str(dst)], check=True)
        return str(dst)

    race = [redefine(f, tmp / f"{i:02d}_{f.name}", tmp / "syms.txt")
            for i, f in enumerate(rfiles)]
    front = [redefine(f, tmp / "front_main.obj", tmp / "front.txt")
             if f.name == "main.c.obj" else str(f) for f in fobj]
    cc = tool("x86_64-w64-mingw32-clang")
    lobj = tmp / "launcher.obj"
    sobj = tmp / "setup.obj"
    for src, obj in (("launcher", lobj), ("td_setup", sobj)):
        subprocess.run([cc, "-O2", "-Wall", "-c", str(HERE / f"single/{src}.c"), "-o", str(obj)],
                       check=True)
    fown = [str(fb / l) for l in own(flib)]
    shared = [l for l in flib if not l.startswith("xboxrecomp/")]
    exe = OUT / "TDOverdrive.exe"
    rsp = tmp / "link.rsp"
    items = [str(lobj), str(sobj), *front, *race, *fown, *shared, "-lbcrypt", "-lgdi32", "-lshell32"]
    rsp.write_text("\n".join(f'"{i}"'.replace("\\", "/") for i in items))
    subprocess.run([cc, "-mwindows", "-s", "-Wl,--no-insert-timestamp",
                    f"-Wl,-Map={OUT / 'TDOverdrive.map'}",
                    f"@{rsp}", "-o", str(exe)], check=True)
    print(f"linked {exe} ({exe.stat().st_size / 1e6:.0f} MB, {len(syms)} race symbols)")


if __name__ == "__main__":
    sys.exit(main())
