#!/usr/bin/env python3
"""Builds TDOverdrive.exe, the program of Project TD2002, from this repository.

    python build.py [extra CMake options]

Needs Python 3.10 or later, git, CMake and Ninja on PATH, and the llvm-mingw
compiler: see BUILDING.md. No file of the game is needed.
"""
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
MENUS, RACE = ROOT / "td2002", ROOT / "tdgame"
PARTY = MENUS / "third_party"
TOOLKIT = MENUS / "external" / "xboxrecomp"
TOOLCHAIN = ROOT / "cmake" / "llvm-mingw-x86_64.cmake"
SDL_TAG = "release-3.4.22"


def run(*args):
    print(">", " ".join(map(str, args)), flush=True)
    subprocess.run([str(a) for a in args], check=True)


def need(name):
    path = shutil.which(name)
    if not path:
        sys.exit(f"{name} is not on PATH, see BUILDING.md")
    return path


def main():
    if os.name != "nt":
        sys.exit("this script builds on Windows only")
    cmake, ninja = need("cmake"), need("ninja")
    llvm = next(PARTY.glob("llvm-mingw-*"), None)
    if not llvm:
        sys.exit(f"no llvm-mingw-... folder in {PARTY}, see BUILDING.md")
    common = ["-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={ninja}", f"-DCMAKE_TOOLCHAIN_FILE={TOOLCHAIN}",
              f"-DLLVM_MINGW_ROOT={llvm}", "-DCMAKE_BUILD_TYPE=Release"]

    if not (PARTY / "SDL3" / "lib" / "cmake" / "SDL3").is_dir():
        src, bld = PARTY / "SDL3-src", PARTY / "SDL3-build"
        if not src.is_dir():
            run(need("git"), "clone", "--depth", "1", "--branch", SDL_TAG,
                "https://github.com/libsdl-org/SDL.git", src)
        run(cmake, "-S", src, "-B", bld, *common, f"-DCMAKE_INSTALL_PREFIX={PARTY / 'SDL3'}",
            "-DSDL_SHARED=ON", "-DSDL_STATIC=OFF", "-DSDL_TEST_LIBRARY=OFF", "-DSDL_TESTS=OFF",
            "-DSDL_EXAMPLES=OFF")
        run(cmake, "--build", bld)
        run(cmake, "--install", bld)

    for folder in (MENUS, RACE):
        run(cmake, "-S", folder, "-B", folder / "build-win", *common,
            f"-DXBOXRECOMP_DIR={TOOLKIT}", *sys.argv[1:])
        run(cmake, "--build", folder / "build-win")

    run(sys.executable, MENUS / "scripts" / "link_single.py")
    print(f"\nDone: {MENUS / 'build-single' / 'TDOverdrive.exe'}")


if __name__ == "__main__":
    main()
