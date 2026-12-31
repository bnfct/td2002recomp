# Project TD2002

![A race through Tokyo in a purple Plymouth Cuda, with the redrawn map, timers and speedometer](images/race.jpg)

**TD Overdrive: The Brotherhood of Speed, the 2002 Xbox street racer, running natively on Windows.**

This is an unofficial, free fan port, and not an emulator. The Xbox game's own program is translated ahead
of time into a 64-bit Windows program (static recompilation), and the console's graphics, sound and
controller parts are rebuilt for the PC underneath it. Races and handling are the Xbox game's; the picture,
the controls and the settings are brought up to date.

> [!IMPORTANT]
> No files of the game are included, here or in the download. **You need your own copy of the European Xbox
> version.**

[Why this exists](#why-this-exists) · [Getting started](#getting-started) · [Controls](#controls) · [Features](#features) ·
[Settings](#settings) · [Status](#status) · [Troubleshooting](#troubleshooting) · [How it was made](#how-it-was-made) · [Credits](#credits) · [Legal](#legal)

## Why this exists

The game did get a PC version, in December 2002, so why make another one? Because the Xbox version is the
better one to build on.

- **It looks better.** The old PC version has missing or broken graphics effects, especially in the lighting.
- **It came out in more of the world.** The old PC version was released only in North America.
- **The old PC version has aged badly.** It uses Direct3D 8, speeds up above 60 FPS, needs a hex edit for some
  widescreen resolutions, and was made long before today's controllers.

Project TD2002 starts from the Xbox game and gives it what a PC version should have today: true widescreen,
high frame rates at the correct game speed, modern controllers and proper settings. It is also a way to keep
the Xbox version playable on current hardware.

Sources: [PCGamingWiki](https://www.pcgamingwiki.com/wiki/TD_Overdrive:_The_Brotherhood_of_Speed),
[The Cutting Room Floor](https://tcrf.net/Test_Drive_%282002%29),
[Wikipedia](https://en.wikipedia.org/wiki/Test_Drive_%282002_video_game%29)

## Requirements

- Windows 10 or 11, 64-bit. The Windows version was also tested on a Steam Deck, through Wine
- A graphics card with Vulkan 1.3. Without it the game falls back to Direct3D 11, with
  [fewer features](#without-vulkan-13)
- Microsoft's [Visual C++ Redistributable (x64)](https://aka.ms/vs/17/release/vc_redist.x64.exe), which most
  PCs already have
- Your own copy of the game, as a disc image (`.iso`) or as a folder extracted from one
- 1.3 GB of free space to unpack a disc image. An extracted folder is played as it is

### Supported version

| Version | Works | SHA-1 of `default.xbe` |
| --- | --- | --- |
| Europe, *TD Overdrive: The Brotherhood of Speed* | Yes | `668486cad4988d7c181681128428901cd2930bbb` |
| USA, *Test Drive* | Not yet: it is recognised, but does not start | |

The program checks your copy at the start and tells you if it is another version, changed or incomplete.

## Getting started

1. Download `ProjectTD2002-1.0-windows.zip` from [Releases](https://github.com/bnfct/td2002recomp/releases) and extract it into a folder of its own, for example on
   your desktop. Not into Program Files.
2. Put your disc image, or the folder extracted from it, into the `game file` folder. The name does not
   matter.
3. Start `ProjectTD2002.exe`.

The first start unpacks a disc image once and shows its progress. After that the game starts at once, and you
may delete the `.iso` from the folder.

The program is not signed, so Windows may show "Windows protected your PC". **More info**, then **Run
anyway** starts it. To check your download, compare its SHA-256:

`19209e60a452b68277f92d33f8b2b585d85181c2600e69de0c0b7dabf3d31452`

## Controls

Xbox, PlayStation, Nintendo Switch Pro, Steam and most other controllers work without extra software. The
button pictures in the game follow the controller you use, and change to keys when you use the keyboard.

| Action | Keyboard | Xbox controller |
| --- | --- | --- |
| Accelerate | Up arrow | Right trigger |
| Brake, reverse | Down arrow | Left trigger |
| Steer | Left / Right arrow | Left stick |
| Gear up / down | V / C | |
| Handbrake | Space | |
| Change camera | Q | |
| Look behind | A | |
| Headlights | Z | |
| Horn, or siren in the police car | X | |
| Pause | Escape | Start |
| Menus: move, accept, back | Arrows, Enter, Escape, or the mouse | Stick or D-pad, A, B |
| More picture options | F10 | Back + left stick click, held |

The keyboard layout is that of the 2002 PC release. Every key can be changed under **OPTIONS, CONTROLS,
KEYBOARD KEYS**, and the rest of the controller's buttons are listed and changed under **CONTROLLER BUTTONS**.

![The Controls page with button pictures for an Xbox controller and the matching keys](images/controls.jpg)

## Features

![The start of a race at the Xbox's 640 x 480 in 4:3, and in wide high resolution](images/then-and-now.jpg)
*The same moment at the Xbox's own 640 x 480 and 4:3, and at the port's defaults. Both are drawn by the port.*

**Picture**
- Any resolution, up to 7680 x 4320, or your screen's own
- A truly wide picture in races, 21:9 and wider included: you see more at the sides, nothing is stretched.
  Menus, car select and films keep their 4:3 shape
- Unlimited frame rate, or matched to your display. The game itself still runs at its original 60 steps a
  second, so physics and clocks do not change
- The race HUD and every race map redrawn in high resolution, in the same places and colours. The HUD can sit
  at the edges of a wide screen or in its original place
- Sharper textures for all 44 cars, made from your own game's files while it runs. The Toyota Supra and the
  Plymouth Cuda are redrawn one by one. The originals are one setting away

**Controllers**
- Vibrating triggers on Xbox One and Series controllers: wheelspin, gear changes, braking and crashes
- The light bar of a DualShock 4 flashes red and blue while the police chase you, and with your own siren.
  Its colour and brightness can be changed, or it can be turned off
- Mouse in every menu, and keys you can change
- Two players with two controllers, or with the keyboard as a player of its own

**Your own music**
- Copy songs into the `Custom Music` folder and choose **Custom Music** under **OPTIONS, AUDIO CONFIGURATION,
  Soundtrack**. MP3, M4A, AAC, FLAC, WMA and WAV, up to 9 minutes each
- The Pause screen shows which song is playing

**Fixed along the way**
- Cars on a bridge no longer leave their shadow on the road below
- The roads on the race map no longer jump where two pieces of the map meet
- The logo films at the start can be skipped

## Settings

**OPTIONS, PC SETTINGS** is built into the game's own menu. Changes apply at once and are kept.

| Setting | Choices |
| --- | --- |
| Display mode | Window, full screen |
| Resolution | Native, 640 x 480 (Xbox), or 25 sizes from 800 x 600 to 7680 x 4320 |
| Graphics quality | Automatic, high, medium, low |
| Aspect ratio | Automatic, 4:3, 16:9, 16:10, 21:9 |
| HUD | Original 4:3, 16:9, window edges |
| Frame rate | 60 (original), match display, 120, 144, 165, 240, 360, unlimited |
| VSync | Automatic, on, off |
| Texture filtering | Standard, anisotropic 2x to 16x |
| Car texture | OG, high resolution |
| Screen scaling | Sharp, smooth, whole pixels |
| Gamma, brightness | Gamma 1.00 is the Xbox picture; the default is a brighter 1.40 |
| Movies | Original, stretch, zoom |
| FPS counter | Off, on, detailed |

**On a slow PC** set Graphics quality to low, Frame rate to 60 and Car texture to OG.

### Without Vulkan 1.3

On Direct3D 11 the game is slower, stays at 60 frames a second, and keeps the original HUD and most of the
original car textures.

## Status

The menus, story scenes, films, races, police chases and saving work.

What to expect from 1.0:
- **Tested on one Windows PC**, with a Ryzen 5 5600 and an RTX 2070 SUPER, **and on a Steam Deck**, where the
  Windows version was run through Wine. Other PCs and graphics cards are untested.
- **One open crash:** a race once stopped after the render scale was raised to 4x. The cause is not known.
- **Controllers:** a DualShock 4 (by cable) and a Switch Pro controller were tested. Most other kinds were only
  tried as simulated controllers, and Bluetooth is unconfirmed.
- **The USA version** does not work yet.

Reports from other PCs and controllers are very welcome under [Issues](https://github.com/bnfct/td2002recomp/issues).

## Troubleshooting

| Problem | What to do |
| --- | --- |
| It says this is not the European version | The copy is another release, changed, or only partly copied. Compare the SHA-1 [above](#supported-version) |
| It says a file is missing or damaged | Copy the game again from your own disc |
| Slow, or the frame rate stays at 60 | Update the graphics driver and install the [Visual C++ Redistributable](https://aka.ms/vs/17/release/vc_redist.x64.exe). Without them the game uses Direct3D 11 |
| Films or songs do not play on a Windows "N" edition | Install the Media Feature Pack: Settings, Apps, Optional features |
| A song is missing | It is longer than 9 minutes, or Windows cannot open it |
| Too dark or too bright | **OPTIONS, PC SETTINGS, Gamma** |

For anything else, open an [issue](https://github.com/bnfct/td2002recomp/issues), say what you were doing, and attach `TDOverdrive.log`
(menus) and `TDOverdrive_race.log` (races) from the program's folder. They can contain the path of that
folder, so look through them first.

Saved games are in `%LOCALAPPDATA%\xboxrecomp\49470007`.

## Source code

This repository holds the complete source of the release: the game's two programs recompiled to C, the port's own
code, and the changed toolkit. [BUILDING.md](BUILDING.md) says how to build it and where everything is, and
[docs/PORT.md](docs/PORT.md) how it works. [`licenses`](licenses) has the licences of everything used.

The recompiled code comes from the original game's programs, and the rights to it stay with their owners. The
game's files are not here: you need your own copy to play.

## How it was made

The whole port was made by prompting Anthropic's Claude AI. A human directs it, tests it and looks after it.

## Credits

- [xboxrecomp](https://github.com/apexJCL/xboxrecomp), the recompilation toolkit this port is built with
- [xemu](https://github.com/xemu-project/xemu), whose sound and graphics chip code the toolkit uses (LGPL 2.1)
- [SDL](https://github.com/libsdl-org/SDL) for the window and controllers
- [DirectXShaderCompiler](https://github.com/microsoft/DirectXShaderCompiler) for the shaders
- [Kenney's Input Prompts](https://kenney.nl/assets/input-prompts) for the button pictures (CC0)

## Legal

Project TD2002 is an unofficial, non-commercial fan project. It is not affiliated with, authorised, sponsored
or endorsed by Atari, Nacon, Microsoft, or any other current or former owner, developer or publisher of the
Test Drive series.

Test Drive, TD Overdrive, Xbox and all related names, logos and trademarks, and those of the cars, belong to
their respective owners. They are used here only to identify the game this project works with. All rights to
the original game remain with their respective owners.

No original game files are included. You need your own legally obtained copy of the game. Please do not ask
for, share or link to copies of the game here.

This project is free. It is not sold, and nobody may present it as an official product.

If you are a rights holder and have a concern, please open an [issue](https://github.com/bnfct/td2002recomp/issues) in this repository, and
it will be dealt with promptly.
