# Project TD2002

An unofficial, free Windows port of the Xbox game *TD Overdrive: The Brotherhood of Speed* (2002).

**You need your own copy of the European Xbox version.** No game files are included here or in the
download.

## Play

1. Download `ProjectTD2002-1.0-windows.zip` from [Releases](https://github.com/bnfct/td2002recomp/releases) and extract it into a folder of its own.
2. Put your copy of the game into the `game file` folder: the disc image (`.iso`), or the folder
   extracted from it. Any name will do.
3. Start `ProjectTD2002.exe`. The first start unpacks a disc image once (1.3 GB of free space).

Windows 10 or 11, 64-bit, and a graphics card with Vulkan 1.3. The picture also needs Microsoft's
[Visual C++ Redistributable (x64)](https://aka.ms/vs/17/release/vc_redist.x64.exe), which most PCs
already have. Without either the game uses Direct3D 11, which is slower. The program is not signed,
so Windows may ask before it runs it.

The USA version (*Test Drive*) does not work yet.

## What it does

- Any resolution, wide picture in races, unlimited frame rate
- Xbox, PlayStation, Switch Pro, Steam and other controllers, with matching button pictures
- Trigger vibration on Xbox One and Series controllers; the DualShock 4 light bar flashes when the
  police chase you
- Keyboard with keys you can change, and the mouse in menus
- Redrawn HUD and maps, higher resolution car textures (the original ones are a setting away)
- Your own songs as the soundtrack

## Known problems

- One crash in the middle of a race was seen after raising the render scale to 4x. The cause is not
  known.
- Tested on one PC, with an RTX 2070 SUPER. Reports from other graphics cards are welcome: please
  attach `TDOverdrive.log` and `TDOverdrive_race.log`.

## Legal

This project is not made, approved or supported by the game's publishers or developers, or by
Microsoft. All names belong to their owners. Please do not ask for the game's files here, and do not
link to them.

Built with [xboxrecomp](https://github.com/apexJCL/xboxrecomp). Its changed source is in
[`source`](source), and all licences are in [`licenses`](licenses). Button pictures:
[Kenney's Input Prompts](https://kenney.nl/assets/input-prompts) (CC0).

SHA-256 of `ProjectTD2002-1.0-windows.zip`: `19209e60a452b68277f92d33f8b2b585d85181c2600e69de0c0b7dabf3d31452`
