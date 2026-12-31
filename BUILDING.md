# Building Project TD2002

This is the complete source of release 1.0. You need 64-bit Windows 10 or 11, about 3 GB of free space, and no
file of the game to build it.

## What you need

1. [Python](https://www.python.org/downloads/) 3.10 or later and [git](https://git-scm.com/downloads).
2. CMake and Ninja: `python -m pip install cmake ninja`
3. The compiler: download
   [llvm-mingw-20260922-ucrt-x86_64.zip](https://github.com/mstorsjo/llvm-mingw/releases/download/20260922/llvm-mingw-20260922-ucrt-x86_64.zip)
   and extract it into `td2002\third_party`, so that `td2002\third_party\llvm-mingw-20260922-ucrt-x86_64\bin` exists.

Keep the repository in a short path, such as `C:\src\td2002recomp`.

## Build

    python build.py

The first run also downloads and builds SDL 3.4.22, and downloads librashader, whose checksum it verifies.
The result is `td2002\build-single\TDOverdrive.exe`. With the versions above it is byte for byte the program in
the 1.0 download (SHA-256 `33eceac614920b9829f55f9afc6748ac0833b9e2277fbfbe331cc53f4e260f7e`).

## Run

Download the program from [Releases](https://github.com/bnfct/td2002recomp/releases), extract it, and replace its
`ProjectTD2002.exe` with your `TDOverdrive.exe`, renamed. The download also has the DLLs, the settings file and the
car textures. The game itself comes from your own copy, as described in the [README](README.md).

## Where things are

| Folder | What is in it |
|---|---|
| `td2002/src/recomp/gen` | The menus' program (`default.xbe`), recompiled from machine code to C |
| `tdgame/src/recomp/gen` | The race program (`TDGame.xbe`), recompiled the same way |
| `td2002/src`, `tdgame/src` | The port's own code: PC settings, controls, music, HUD, fixes to the game (`recomp_manual.c`) |
| `td2002/single` | The start of the program: finds your game, unpacks the ISO, starts the menus and races |
| `td2002/external/xboxrecomp` | The [xboxrecomp](https://github.com/apexJCL/xboxrecomp) toolkit with this port's changes: graphics, sound, controllers, the Xbox's system calls |
| `td2002/patches/toolkit` | The same changes as one patch, against toolkit commit `f3ed095e` |
| `td2002/scripts` | Links the two programs into one, and draws the car textures, HUD, map and button pictures |
| `td2002/config`, `tdgame/config` | What the recompiler was told about the game, and the profile the compiler optimises by |
| `docs/PORT.md` | How the port works, fix by fix |

## The recompiled code

The files in `src/recomp/gen` are generated: each function is named after its address in the original program,
`sub_00011000` for example. Do not edit them. To change what a function does, write your own version in
`recomp_manual.c`, as the ones there do.

To generate them again you need your own copy of the game, `default.xbe` and `TDGame.xbe`. `td2002.cmd` and
`tdgame.cmd` with `analyze` and `recomp` run the [xboxrecomp-cli](https://github.com/apexJCL/xboxrecomp-cli)
tool, which reads `game.toml`.

## What is not here

- The game: no program, disc image, picture, sound, film or level.
- The disassembler's listings, which contain the game's own data. `analyze` writes them from your copy.
- `cars.pack`, the redrawn car textures. It is in the download; `make_cars.py` writes it from your copy.
