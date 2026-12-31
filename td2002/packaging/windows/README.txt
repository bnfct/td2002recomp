Test Drive Overdrive - native Windows port (static recompilation)
==================================================================

This folder runs the original Xbox game "TD Overdrive: The Brotherhood of
Speed" (Test Drive 2002) natively on Windows 10 and 11. The game's own code
was recompiled from its two Xbox executables; the window, sound and input
go through SDL3, and the graphics through the port's own Vulkan renderer.

Start the game with TDOverdrive.exe.

Files
-----
  TDOverdrive.exe       the whole game, menus and races
  SDL3.dll              window, sound, keyboard, mouse and gamepads
  librashader.dll       optional screen shaders
  dxcompiler.dll        Microsoft's shader compiler, used by the Vulkan
                        renderer. If the game does not start or draws wrongly,
                        move this file out of the folder and it uses Windows'
                        own Direct3D 11
  config.default.toml   every option with its default (do not edit)
  game_files\           the game's own files, from your own copy of the game
  Custom Music\         your own songs, see below

On the Xbox the menus and the races were two programs, and the console
restarted between them. Here both are in TDOverdrive.exe. At each switch the
game starts its other half in the background, which takes over the window's
place with its first picture, so the last picture stays up while it loads.

EXIT GAME on the main menu closes the game.

Only one copy of the game runs at a time: starting it again brings the
running one to the front.

Controls
--------
Any gamepad SDL3 knows (Xbox, PlayStation, Switch Pro, most others) works
as the Xbox controller. The keyboard keys are the 2002 PC version's:

  Up / Down arrow     accelerate / brake and reverse
  Left / Right arrow  steer
  V / C               gear up / gear down
  Space               handbrake
  Q                   change camera
  A                   look behind
  Z                   headlights
  X                   horn
  Escape              pause

Change them in the game: OPTIONS, CONTROLS, KEYBOARD KEYS. A key that is
already in use swaps places with the old one. The same CONTROLS page picks
the button pictures (AUTOMATIC shows those of the controller you use),
how the keyboard steers, vibration, the sticks' dead zones, and has the
game's own page for the controller's buttons.

A DualShock 4 works by cable or Bluetooth, with vibration. Its light bar is
orange, and flashes red and blue while the police chase you or while your own
police siren is on. The CONTROLS page sets its colour, brightness and the
police flashing, or turns it off.

On a Nintendo controller the buttons go by their letters: A selects, B goes
back.

Xbox One and Xbox Series controllers also vibrate in the triggers: by cable,
Xbox Wireless Adapter or Bluetooth, with nothing to install. VIBRATION on the
same page turns that off.

  Menus:   arrow keys move, Enter or Space accepts, Escape or Backspace goes
           back, X opens OPTIONS, Y is the Y button
  Mouse:   point at an entry and click it, the right button goes back, the
           wheel moves the selection
  Films:   any button, Enter, Space, Escape or a click leaves them
  Pong (loading screen): up / down arrow takes the left paddle, Enter ends it
  F10      the options menu (resolution scale, filtering, fullscreen and more)

Two players: connect two controllers, or set KEYBOARD PLAYS to A PLAYER OF
ITS OWN: the keyboard is then player 1 and the first controller player 2.

Options
-------
Video settings are in the game: main menu, OPTIONS, PC SETTINGS (resolution,
fullscreen, aspect ratio, HUD, FRAME RATE, VSync, gamma, FPS counter and
more). Too dark or too bright: GAMMA; 1.00 is the Xbox picture. FRAME RATE only adds pictures: the race itself always runs at 60 steps a
second. It shows about one step (17 ms) later; 60 (ORIGINAL) does not. The race
uses them too.

Change other options in the F10 menu, or write them into config\config.toml
next to TDOverdrive.exe (create it; any key from config.default.toml can
go there). For example:

  [present]
  fullscreen = true

  [render]
  scale = 2

Saves and the game's cache are kept in
%LOCALAPPDATA%\xboxrecomp\49470007 (the game's Xbox title ID).

Custom Music
------------
Copy songs into the "Custom Music" folder (folders inside it work too). In
the game go to OPTIONS, AUDIO CONFIGURATION, Soundtrack, and press left or
right until it says Custom Music. Accept plays the next song. The choice is
kept, in races too, and the Pause screen shows what is playing.

  Formats: MP3, M4A, AAC, FLAC, WMA, WAV, and OGG and Opus where Windows has
           its Web Media Extensions (from the Microsoft Store)
  Length:  up to 9 minutes; longer songs are left out
  Order:   by file name. Title, artist and album come from the song's tags,
           or from a file name like "Artist - Title.mp3"

If it crashes or freezes
------------------------
The game writes TDOverdrive.log (menus) and TDOverdrive_race.log (races)
next to TDOverdrive.exe, and keeps the previous ones as .old.log. If the
picture stops for 10 seconds it also writes TDOverdrive_freeze.dmp.
Copy these files before you start the game again.

Requirements
------------
  Windows 10 or 11, 64-bit, with a graphics card and driver for
  Vulkan 1.3. Without it the game falls back to Direct3D 11.
  On a slow PC set PC SETTINGS, GRAPHICS QUALITY to LOW and FRAME RATE to
  60 (ORIGINAL). With Direct3D 11, AUTOMATIC quality draws at 640x480.
  Windows "N" editions need the Media Feature Pack (Settings > Apps >
  Optional features), which provides Media Foundation.

Licences
--------
The recompilation toolkit (xboxrecomp) is MIT licensed, with parts under
other licences listed in licenses\xboxrecomp-NOTICE. SDL3 is under the zlib
licence (licenses\SDL3-LICENSE.txt). dxcompiler.dll is Microsoft's DirectX
Shader Compiler. The button pictures are from Kenney's Input Prompts
(www.kenney.nl, CC0). The game itself, its code and its files belong to
their owners: this port contains none of them except what you place in
game_files from your own copy.
