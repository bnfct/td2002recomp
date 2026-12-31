# Test Drive Overdrive: Windows port notes

This is how the Xbox game (TD Overdrive: The Brotherhood of Speed, XDK 4361,
title ID 0x49470007) became a native Windows 10/11 program, and how to
rebuild it.

## Layout

The folders are listed in [BUILDING.md](../BUILDING.md). `td2002` is the frontend, `default.xbe`; `tdgame` is the
race, `TDGame.xbe`.

The game is two Xbox executables. The frontend (menus, garage, movies)
starts a race with `XLaunchNewImage("\Device\CdRom0;TDGame.xbe")`, and the
race goes back with `...;DEFAULT.xbe`. Each is recompiled on its own, and
`scripts/link_single.py` links the two into one `TDOverdrive.exe`. The toolkit
passes the launch data page from one to the other (see "Image hand-off").

## Build

See [BUILDING.md](../BUILDING.md).

## What runs on what

| Xbox part | On Windows |
|---|---|
| Window and its events | SDL3 (`fb_present_sdl.c`); the renderer's swap chain draws into the SDL window's HWND |
| NV2A graphics | the toolkit's pushbuffer LLE to Vulkan (`nv2a_pb_vk.c`), or Direct3D 11 (`nv2a_pb_d3d11.c`) |
| Sound (DirectSound / MCPX APU) | the toolkit's software voices and C mix, output through SDL3 audio; the DSP emulator is not built in |
| Controllers | SDL3 gamepads; keyboard and mouse through `src/td_controls.c` (`[controls]`) |
| Bink movies | the game's own decoder, its frames uploaded from guest memory (below) |
| Kernel | the toolkit's kernel HLE |

The `XBOXRECOMP_WIN_SDL3` CMake option (ON in both workbenches) selects the
SDL3 host on Windows in place of the toolkit's Win32/XAudio2 host.

## Fixes made for this game

These are all in the toolkit patch unless noted.

- **Kernel handles reused too soon** (`kernel_bridge.c`). When the frontend
  shuts down to start a race, it closes some handles twice. With the
  lowest-free handle number taken first, a stale second close hit the
  stream thread's new handle, so `NtResumeThread` failed and the frontend
  waited forever for that thread. Handle numbers are now handed out
  round-robin, so a stale number does not come back soon.
- **Image hand-off** (new `kernel_launch.c/.h`). `HalReturnToFirmware(2)`
  with a launch data page starts the exe mapped to the image the page
  names (in the package, the same exe again), with the page in the
  `XBOXRECOMP_LAUNCH_DATA` environment variable (hex). The new process puts
  the page back at the address the kernel exports. `main.c` maps each image
  to `@race` / `@frontend` (the same exe with `XBOXRECOMP_IMAGE` set, only in
  the single exe) and to file names for the separate build-tree exes. The
  first one that exists is started.
- **One exe** (`scripts/link_single.py`, `single/launcher.c`). Both images
  use the same guest addresses and symbol names, so the race's objects and
  its copy of the toolkit are renamed `tdr_*` with llvm-objcopy before the
  link. The launcher picks an image and allows one running game at a time:
  two instances share the cache folder, and a race crashed while loading
  when two ran together.
- **One window across the hand-off** (`kernel_launch.c`,
  `fb_present_sdl.c`). It is still two processes. The new one opens its
  window hidden at the old one's place and size, and shows it at its first
  present. The old one keeps its last frame up, muted, until then (20 s at
  most).
- **Missing sounds** (`XBOXRECOMP_APU_DSP OFF` in both `CMakeLists.txt`). The
  console's effect programs, run on the toolkit's DSP emulator, lost what the
  game sends through a submix (engines, tyres, 3D sounds); only music came
  through. The toolkit's C mix plays them. The console's own reverb and other
  DSP effects are not reproduced.
- **Bink frames written by the CPU** (`nv2a_pb_d3d11.c`). The movie player
  writes each decoded frame straight into the front buffer and flips with
  no draw. The D3D11 backend showed its own stale copy of that surface.
  When a flip had no draw and the guest's bytes changed, they are now
  decoded (A8R8G8B8, X1R5G5B5 or R5G6B5) and uploaded before presenting.
- **Game speed** (both `src/main.c`, `RECOMP_FLIP_PACING=1` by default). The
  game advances its world and race clock one 60 Hz step per flip and relies on
  the flip waiting for the vblank. The toolkit leaves that hold off by default,
  so a fast PC ran the race well above real time. `RECOMP_TRACE=pacing` prints
  the flip intervals (about 16.7 ms when right); `RECOMP_FLIP_PACING=0` turns
  the hold off.
- **Gamma ramp** (`nv2a_pb_d3d11.c`, `xbox_PresentGammaRamp`). The game
  sets a brightening gamma ramp (64 -> 73, 128 -> 136), which the Xbox
  applies at scanout through the RAMDAC palette. Those port writes reached
  nothing on PC, so everything showed a little darker than on a TV. Each
  workbench's `recomp_manual.c` wraps the XDK routine that writes the ramp
  (frontend `sub_000B4272`, race `sub_000EE9A2`) and hands it over, and the
  presenter runs the back buffer through it before the overlays. Dumps at
  window scale 2 read the frame before it (`RECOMP_WINDOW_SCALE=1` dumps
  the back buffer).
- **SDL3 host on Windows**: `d3d11_host_win_sdl.c`, `xbox_sdl_host.h`,
  SDL audio/input guards, and static winpthread (no extra DLL).
- **Debug aid** (`kernel_rtl.c`): a critical section remembers the guest
  call chain of the thread that took it, and the contention report prints it.

Workbench-side (`src/main.c`, `config/`):

- devkit RAM (128 MB). The Bink player allocates 22 MB at once.
- D3D11 is the default backend on Windows.
- each workbench loads its own XBE (`TD_XBE_NAME`).
- the game files are found beside the exe when the working directory has none.
- missed functions are seeded in `config/seed_functions.json`: the frontend's
  stream thread (0x3BBF0) and a jump-table case (0x16464, with its function
  0x16390); the race's stream thread (0x81AC0).
- `[storage] ram_cache = false`: the race reads the Z: cache the frontend
  wrote, so the cache must be on disk.

## Debugging

Environment variables the toolkit reads (comma-separated lists):

- `RECOMP_STDIO_LOG=file`: log to a file. The child logs to `file.race` or
  `file.frontend` (separate exes: `file.<exe>`).
- `RECOMP_DEBUG=pad_script=@file,watchdog=N,d3d11_dump=prefix`: scripted
  pad input, quit after N seconds, PNG dump of presented frames.
- `RECOMP_TRACE=prof=250,suspend,flip,peek=va[:n]`: sampling profiler,
  thread suspend/resume, per-flip stats, memory peeks.
- `XBOXRECOMP_LAUNCH_DATA=<hex>` with `XBOXRECOMP_IMAGE=race`: start the race
  straight away, with a captured launch page.
- `RECOMP_AUDIO_VOLUME=0`: silent run; `audio_wav` still records the mix.

An `[ICALL] Failed to resolve VA 0x...` line names code the disassembler
missed. Add it to `config/seed_functions.json`, then analyze, recomp and
build.

## Known limits

- The menus and the race are still two processes, one at a time apart from
  the overlap at each switch.
- The menu car is lit only by what the game sends: one directional light,
  no point lights, and an eye position of zero. The shading matches that
  data, so it stays fairly dark even with the gamma ramp.
- The race exe (TDGame.xbe) has 13 table jumps the lifter did not turn into
  switches. All their targets are already function starts, so none failed
  in testing.

## Default volumes

New profiles start with music and effects at 10 of 10. The game's own defaults
(3 and 8) are about 19 dB under the intro for music. `src/main.c` patches the
profile template at 0x001320EC / 0x001320F0 before the entry point. Saved
profiles keep their own values.

## Custom Music and the song on the Pause screen

`src/td_music.c/.h`, compiled into both programs. The game can play the Xbox's
user soundtracks (ST.DB); its functions for them are replaced, so the Sound
screen lists one, the "Custom Music" folder beside the program:

- menus: 0x4A540 names, 0x4A660 id, 0x4A670 number of songs, 0x4A4A0 play;
  race: 0x7C2E0, 0x7C240. Profile (*0x17C4E0, race *0x197770): +0x4BC bit 0 a user
  soundtrack, bits 1-16 its song, +0x4C8 its id, +0x4C0 the game's own song.
- The game still opens one of its own WMAs (all are 44.1 kHz stereo) for the
  stream; `sub_0004A720` / `sub_0007C390`, which decode one 8 KB block, are given
  our samples instead. Volume, pause and fades stay the game's.
- Pause (1.7.3): the game only mutes its stream (0x1B6B58 is set meanwhile). For own songs
  `sub_0007C490` keeps the 16 waiting blocks, lets silence go round and puts them back; it
  repeats up to about 0.3 s. The game's own songs still run on muted, as on the Xbox.
- Media Foundation decodes on a thread, 3 s ahead; SDL converts the rate and
  channels. Over 9 minutes or not decodable: "[MUSIC] left out" in the log.
- Our calls on the Soundtrack row are in `td_music_keys` (START still leaves).
  Its Pause display is `td_now_playing` in tdgame/src/recomp_manual.c.
- `TD_MUSIC_DIR` points the game at another folder in tests.
- A manual function that replaces a generated one without calling `_gen` must have
  nothing after `(void)` on its line, or the generator emits it as well.

## The main menu's EXIT GAME item

The wheel menu holds six entries and the game uses five. `src/recomp_manual.c`
adds the sixth (wrappers on sub_0001B260, sub_00029DA0, sub_0001FD00) and posts
the window's own close when it is chosen. The icon is the game's `Unavailable`
picture. The sixth place (far left) is 6.5 units off its ring in the game's own
table at 0x13BFC0; sub_0001B260's wrapper corrects it, for PC SETTINGS too.
Text is English only. After editing `recomp_manual.c` run
`td2002 recomp` first, or `build` refuses the stale code.

## Vulkan

The game draws through its own Vulkan 1.3 renderer, `nv2a_pb_vk.c` in the
toolkit (toolkit patch); no DXVK. It needs VK_KHR_push_descriptor. Shaders are
the HLSL the Direct3D 11 backend generates, compiled to SPIR-V at run time by
`dxcompiler.dll` (`vk_dxc.c`), then kept in `<HDD>/ShaderCache/spirv`; pipelines
in `ShaderCache/spirv-pipelines.bin`.

- **dxcompiler.dll** must have the SPIR-V back end; the Windows SDK's has not.
  `third_party/dxc` holds the copy Visual Studio 2022 installs (vcpackages).
- **Fallback**: without that DLL or a Vulkan 1.3 driver the game draws through
  Direct3D 11. `RECOMP_PB_BACKEND=d3d11` picks it by hand.
- **Not drawn on Vulkan**: ambient occlusion (`render.ao`), screen shaders
  (`present.shader`), `textures.detile`, mods' 3D debug drawing.
- **Comparing**: `RECOMP_DEBUG=d3d11_dump=<prefix>` writes the game's frames,
  and on Vulkan also `<prefix>screen_NNNN.png`, the finished window picture.
  Window photos are black while the display sleeps.
- **Open: a race stopped at 4x on 2026-12-22** (user report), no crash event, no
  driver reset, not reproduced. Since then both images always log beside the exe
  (`host_stdio_setup`), and `hang_thread` logs and dumps after 10 s without a frame.
- Tested on one card only (NVIDIA RTX 2070 SUPER), without a validation layer.

## Widescreen and the race map

- **Any window shape** (toolkit patch): `display.aspect = "auto"`, the shipped
  default, follows the window's client size once it has held still for 8 flips
  (`nv2a_host_aspect_follow`), from 4:3 up to 6:1. The HUD and the menus keep
  their 4:3 place in the middle.
- **Culling at the sides** (`tdgame/src/recomp_manual.c`, `sub_00078900`): the
  camera setup makes the side planes every model is culled against (+0x190,
  +0x194). The override rebuilds them for the widened view, plus 2%.
- **Race map** (toolkit patch): D3D8's SetViewport sends the viewport as the
  NV2A window clip (0x2B4, 0x2C0, 0x2E0), which the toolkit ignored, so the
  112x112 map drew past its frame. `nv2a_draw_box` applies it now.
- **Sun, lamps, smoke** (toolkit patch): these are flat sprites the game places
  itself, so the backend took them for HUD: cut at the 4:3 edge, or stretched
  when a batch spanned the frame. `nv2a_aspect_glow` now draws them like the 3D
  when they add light, or test depth without writing it (the HUD writes it).
- **Test switches** (race): `TD_TEST_TRACK=n` starts track n (0..38; 4 and 37
  are sunny) in place of the saved one; `TD_TEST_NOCULL=1` turns the side
  culling off to compare.
- **Second culling test** (`tdgame/src/recomp_manual.c`, `sub_000736C0`): a
  model crossing a side plane is tested again by its box's corners in the 4:3
  clip space; seven drawing functions use it. The override narrows the matrix's
  x column during the test. Without it, buildings vanished at the sides.
- **Car select** stays 4:3 at any window size, like the other menus: `td2002/src/main.c`
  calls `nv2a_host_wide_set(0)`, which clips the menu program's 3D to its own picture
  (`set_vp` in nv2a_pb_vk.c). It was wide from 0.9.1 to 1.7.4, with a blurred side fill from
  1.5.0; the user had both taken out.
- **Big sprite batches**: past 33 vertices the backend only samples a batch's x
  range, which missed smoke past the edge; `nv2a_aspect_glow` takes `count`.

## Story scenes and films

The story's conversations ("Vidi Mail") are 174 rows of up to 24 lines at
0x146420, 0x28 bytes a line: text, speaker, sound file, portrait film, seconds.
One screen plays them all (`sub_00026820` start, `sub_00027090` per frame); the
profile's +0x10 says which. A line stays up for the length of its sound file.

Checked in full: all 873 lines come up and stay exactly as long as their
speech, the opening garage scene, the four end-of-chapter scenes, the ending
film (230 s, sound in step from start to end), A and START to skip, a lost and
a won story race with what follows, and the drivers' shouts during a race.
Every sound file the tables name exists in all five languages, but for one: the
English disc has `LLSP01` split into `LLSP01_A` and `_B`, so that shout is
silent in English, as on the Xbox. 19 portrait films named in the win/lose
tables do not exist either; no conversation uses those tables.

The films send one stereo pair to all three speaker pairs. Added up at full
level they came out 1.5 times too loud and clipped, so `apu_dsp.c` mixes the
centre and rear pairs at half: the film's own level, no clipping.

Test switches (environment): `TD_TEST_STORY=first:last[:frames]` plays a range
of conversations, `TD_TEST_CITY=0..4` an end-of-chapter scene (4: the ending),
`TD_TEST_MISSION=n` starts at a mission, `TD_TEST_WIN=1` wins the race,
`TD_TEST_LOG=file` collects the story log across restarts, and `TD_TEST_TALK=n`
has the race's drivers shout.

## PC SETTINGS, native resolution and the HUD's places

The Options wheel has a sixth entry, PC SETTINGS (src/recomp_manual.c, wrapper
of sub_000214D0). Its rows are the toolkit's own settings, so F10 shows the
same values; they apply at once and are written to config.toml when the page
rests or closes. The race is a new process and reads that file at its start.

- `render.native`: the render scale is the smallest whole factor whose rows
  cover the window. At 1440p that is 3x, one drawn pixel per screen pixel; at
  1080p the game draws 1440 rows and at 2160p 2400, scaled down smoothly.
- `display.hud`: "4:3", "16:9" or "edges". tdgame/src/recomp_manual.c moves
  each HUD element as the game queues it; the renderer moves the corner map's
  small viewport (nv2a_pb_vk.c, set_vp; Vulkan only). Two players side by side
  keep the original places.
- `display.gamma` (hundredths, default 140, 100 = the Xbox ramp) is a curve in the
  present LUT; `display.brightness` is now a gain over it. Interpolated LUT plus a
  fine dither, so a lifted sky has no rings. D3D11 fallback applies neither.
- `render.size` = "WxH" or "native": scale and automatic aspect follow it instead
  of the client (`nv2a_host_size_get`); `present_place` fits it to the window. A
  window resizes to it (`swap_fit_size`), fullscreen stays borderless. The
  RESOLUTION row applies after 45 frames of rest (`s_res_next`) and sets aspect auto.
- A window resized under a resting mouse reports motion: `mouse_sdl.c` compares the
  global position and calls it a placement, or the menu row would jump.
- `overlay.stats_short`: plain FPS counter.
- **HUD blinked in races** (2026-12-28): night races draw into 17 to 19 surfaces (3
  screens, 6 reflection faces, a glow chain) and `RT_MAX` was 16. LRU eviction hit
  `s_drawn` in mid-frame, `tw_rec` stopped recording and the HUD, drawn last, was
  missing from every in-between picture. Now 64, `s_drawn` is never evicted, and a
  loss in mid-frame shows the finished picture. "evicted" in a race log is a bug.
- After a hitch the in-between pictures lost the sky and moved lights off their
  posts: past `TW_LATE` (45 ms) nothing is blended, and what goes with the camera
  is matched at any distance (`TW_WITH`).
- **Lamp glows jumped off their posts above 60 FPS** (2026-12-28): the glows are one
  batch of screen quads, and `tw_flat` paired them with the last frame's in list order;
  one wrong pair took the next lamp's partner, whose glow then stood still between
  guest frames. Now a pair must be each other's nearest (`TW_ASIDE`, `TW_QUADS`).
- **Marker smoke jumped above 60 FPS** (1.6.3): each marker is several batches of up to 90
  screen quads in particle slot order. Nearest-first paired a puff with its neighbour, and
  greedy batch matching took another marker's batch. `tw_lineup` now lines up both the
  batches and the quads in order for the least total cost (place, size, turn, and the
  colour, whose alpha is the puff's age); the mutual-nearest pass takes what is left. A new
  puff moves with the one beside it. Check: `tween_dump=N:80:ends`; a frame at 1 and the
  next at 0 must be the same picture (skip "not blended", which are late frames).
- The running arrow boards step back every few frames: the title rewrites their
  texture in place (0x80C4D000 on track 26). That is the original, not a fault.
- `RECOMP_DEBUG=tween_dump=first:count:half` keeps pictures in memory and writes them
  at the end, so the race runs at full speed while it is recorded.

`[CONTIG] arena exhausted` in a race's log is normal: the game fills its
texture pool until an allocation fails (sub_00081D10).

## Controls: keyboard, button pictures, mouse

`src/td_controls.c/.h` is compiled into both programs; its settings are the
`[controls]` table of config.toml, changed on Options > CONTROLS (built in
src/recomp_manual.c like PC SETTINGS).

- Keys: twelve actions with the 2002 PC version's defaults (its manual, page 5).
  The menus read them in `sub_00052250` (always arrows, Enter, Escape), the race
  in `td_race_keys` and `sub_00024C90`, which writes the player's action word
  after the game's own mapping, so the controller page does not affect them.
- Pictures: `scripts/make_icons.py` turns Kenney's Input Prompts (CC0) into
  `src/td_icons.h`. The renderer asks for a replacement by the hash of the
  original texture (32x32, or 64x32 for the sticks' directions).
- Keys or buttons, by the device used last (`tdc_device_frame`, `pad_look`; handed
  between the menus and the race in `TD_LAST_DEVICE`). A key's picture takes the
  place of one of sixteen pictures only the French, Italian and Spanish controller
  page draws (`tdc_key_slot_name`), and `td_key_picture` changes the name the menu
  asks for: so Enter for A at the bottom and C for "gear down", also A on a pad, can
  be on one screen. The controller page's rows show each action's key. In the race
  the pictures of A, B and START themselves change.
- Texts that name a button ("Press START", English only): `tdc_key_words`, through
  `sub_00029DA0` in the menus and `sub_0004D290` in the race.
- Vidi Mail's Skip is START: Esc on the keyboard, and it can be clicked.
- `TD_ICON_LOG=1` logs the hashes of small textures that are not replaced.
- Mouse, menus: each text and picture the game queues is recorded, `ui_at` finds
  what is under the pointer, `ui_walk` presses the buttons that get there. Arrows
  blink, so their places count even while they are not drawn.
- Mouse, race: `td_race_mouse` sets the selection of the pause and result menus.
- Controllers: `td_pad_state` reports every connected one. Before, the game saw
  one only, and its two-player entry stayed locked.
- `keyboard_player = "own"`: the keys are player 1, the first controller player 2.

Text boxes: the menus' own box widget (sub_000169A0) breaks lines at spaces, at the
width in its style (+0x10, height +0x14, parts of the 4:3 screen). `td_text_boxes`
narrows the two that were too wide: Download (ran into the car's picture) and the
mission title. `TD_TEXT_LOG=1` logs the text table and each text drawn with its
width; `TD_TEST_SCREEN=n[:car]` or `n-m` opens menu screens (0..32, table 0x146218).

Test without a controller or a real mouse: `RECOMP_DEBUG=kbm_script=<file>` with
lines `<seconds> click X Y left`, `point X Y`, `scroll N`, `tap Key`,
`key down|up Key` (window pixels; the race process starts the file again).
`TD_TRACE_UI=1` logs what the menus draw and what a click hit.

## The loading screen between menu and race

- **The picture behind Pong** (toolkit patch): the menu's loading movie ends on
  the car's dashboard and calls `PersistDisplay`; on the console that memory
  survives the quick reboot, and the race draws Pong on the dashboard's screen
  without a clear. `kernel_launch.c` now carries the last presented target to
  the next process in shared memory (`XBOXRECOMP_LAUNCH_PICTURE`), and the
  D3D11 backend starts targets of that size from it until the first clear.
- **The switch can't be seen** (`fb_present_sdl.c`): both windows have the
  Windows open/close animation off, and the new one is shown cloaked, without
  focus, and uncovered two presents later. Before, it stood black for ~80 ms.
- **Side bars beside movies**: a CPU-written frame blanks the target's pads,
  which still held the race.
- **Pong is playable** (`tdgame/src/recomp_manual.c`). In the original a stick
  takes over a paddle, and the loaded race waits until START or A
  ("Press A to continue"). `sub_0007B020`/`sub_0007A8E0`: the main thread saw
  the player count while the loading thread had it cleared, so the wait ended
  at once; it now reads the last finished frame's values. With nobody playing
  the race still waits until Pong has been up 5 s (`TD_PONG_MS`; START or A
  skips it), since a PC loads in half a second. `sub_0007A7E0`: the d-pad
  (keyboard arrows) moves the paddle too. `sub_0008E400`: a connected pad the
  game failed to open is reported to it again.

- **No flicker when the resolution switches here**: `scale_drop` seeds the shown
  target it makes again (`launch_seed`), or one buffer of the two stays black.
- **Start-up films**: the game took a button only during the intro;
  `sub_00033050` (`td2002/src/recomp_manual.c`) takes one in the publisher film.

## More pictures than 60 a second

`present.fps` (PC SETTINGS, FRAME RATE; F10): `60`, `display` (the default),
75 to 360, `unlimited`. Vulkan only. The game still makes one 60 Hz step per
flip, so physics, clocks and sound are untouched. `nv2a_pb_vk_tween.h` keeps the
draws of each game frame; a thread of its own draws the newest one again with
camera, objects, wheels, smoke and HUD quads moved between the last two.

- Costs about one game frame (17 ms) of delay, some 30% more CPU at 165 Hz, and
  the GPU work of the extra pictures.
- 2D screens, films and the shape of the car's shadow stay at the game's rate.
- **Street lamps**: the car's vertex program lights it by the three nearest lamps
  (c168..c174). When a nearer lamp takes a slot, moving the constants halfway put
  a lamp on the car: a flash. `tw_rows` holds the lamp rows for that frame, and
  turns the light direction (c61) and object-to-world rows (c88..c90) as
  rotations. Night track 1, 78 such frames: flicker score 34700 before, 2234 now.
- **Reflections**: the game draws the cars' cube map itself, two of six faces a
  frame (20 a second). `sub_000799C0` (race) and `sub_00048430` (menu) are now
  called three times a frame for all six; `TD_TEST_REFL=1` gives the old way.
  The backend used to sample one face as a flat picture; `cube_live`/`cube_img`
  build a real cube, and `tw_faces` draws it again for every extra picture. The
  black shapes in it are the game's own (sent only to the faces, never to the
  main view). Cost on an RTX 2070 SUPER and Ryzen 5 5600 at 165 Hz: 0.36 to 0.47
  cores, GPU 32 to 37%; unlimited fell from about 1200 to 580 pictures a second.
- `RECOMP_TWEEN_DUMP=first:count[:ends|:half]` with `d3d11_dump` saves pictures in
  a row; with `ends`, each frame at 0 (should equal the one before) and at 1;
  with `half`, at 0.5 as well.
- Films went black when the native resolution switched during one: `scale_drop`
  now makes the shown target again.

## What the game costs to run

Measured on a Ryzen 5 5600 / RTX 2070 SUPER, muted, race track 37 and the menu
(process cycles, the figure Task Manager's percentage misses):

| | before | after |
| --- | --- | --- |
| race | ~7,000 Mcycles/s | ~830 |
| menu | ~7,100 | ~360 |
| race, frame interval p5..p95 | 13.0..20.2 ms | 15.9..17.4 ms |
| race on two logical CPUs (`host_cpus=0x3`) | below 60 FPS | 60 FPS |

- The game's D3D KickOff spins until the GPU takes the flush, and the renderer
  thread spun for the next kick: two busy cores. `config/spin_waits.json` in
  both workbenches lowers the four KickOff loops to waits, and `main.c` sets
  `kick_event` before the memory layout starts the renderer thread. KickOff
  stores DMA_PUT last, which nothing announced; the wrappers of
  `sub_000EDA20/EDA90` (race) and `sub_000B19B0/B1A20` (frontend) poke after it
  (`xbox_Nv2aPutPoke`). Without them the toolkit gives up the event wait after
  three missed kicks and polls again.
- `vtx_input_run` (nv2a_pb_vk.c) decodes a whole vertex stream with SSE2;
  over 200 million vertices on two tracks matched `nv2a_vtx_decode` bit for bit.
- `nv2a_pb_exec_run` copies index and inline vertex words as a block.
- One logical CPU is not enough: the race does not run right there.
- `link_single.py` writes `TDOverdrive.map`, so a `prof` sample can be named.

## The redrawn cars

`packaging/textures/cars.pack` (`textures.pack` in config.default.toml) is what ships. It joins
`supra.pack` and the two Plymouth Cudas: `python scripts/make_cars.py <game> packaging/textures/supra.pack
packaging/textures/cars.pack`. `scripts/make_cuda.py` draws the Cudas (2048 body, lamps, wheels) and needs
no dump: layout, palettes and keys come from `cars/Cars_A.xdt`. Its chrome lines follow the model's edges;
the body's two sizes share one picture, in the palette numbers both use.

The Supra:

`packaging/textures/supra.pack` holds the
Toyota Supra's body (2048x2048 for the game's 512 and 256), lamps and wheel, drawn by
`python scripts/make_supra.py <dump> <out.pack> [preview folder]`. The shapes are the
script's own; it reads only palettes and keys from the dump. Entries are recolour
entries, so every Paintshop colour uses the same drawing.

- The dump: `RECOMP_DEBUG=tex_dump=<folder>` (the Vulkan renderer writes it since this),
  Quick Race with the Supra picked, then the race.
- Use only palette numbers the original picture uses: the rest have alpha FE, which the
  car shader reads as a full mirror.
- Cars have two texture sets: `textures/` (player, garage) and `lores_pap/` (Quick Race
  page, opponents); lit and unlit lamps are separate pictures.
- The car's triangles stretch the picture unevenly, so a smooth curve drawn into it can
  come out with corners. The side window's frame is drawn as the camera sees it and
  carried back through the detailed mesh (`SIDE_AT`, `SIDE_TRI`). That mesh is not the
  one that draws first: the coarse one (1180 indices) shows other places of the picture.
  The panes are separate polygons; the frame has to cover their corners.
- `TD_TEST_CARS=1` owns all 44 cars for that run's profile.
- The white dashes on car roofs in the garage are the garage's reflection picture, shared
  by all cars; not redrawn.

## High resolution cars (PC SETTINGS, Car texture)

`textures.world`: "on" is High Resolution, "off" is OG; it switches live. Nothing is
shipped for it: the toolkit's `nv2a_tex_redraw.c` redraws the textures in worker threads
while the game runs (outlines traced and filled at 4 times the size, 4 mip levels), and the
guest's texture stands in until its redraw is done. The Supra's pack goes first.

- `src/td_cars.h` holds the hashes of the 339 car textures' index planes, so every paint
  palette is covered. Made by `python scripts/car_planes.py <game files>`.
- The menus and the opponents load a half size copy (`lores_pap`) made by dropping texels:
  thin lines come out dotted. `src/td_cars.c` unpacks the full size one from
  `cars/Cars_A.xdt` (SNK0: deflate-like, fixed 5 bit distance codes) and that is redrawn,
  under the bound palette for a body and under its own for the rest. Four have no
  matching full size version and are redrawn from the small one.
- Redrawn textures not used for 300 flips are let go as new ones come. Garage: about
  1000 MB in High Resolution, 640 MB in OG; a race: about 920 and 715 MB.
- `TD_TEST_CARS=0..6` puts six of the 38 cars Quick Race does not offer into the garage.

## Lost input (1.7.2)

- Symptom: the pad enumerates, then no `periodic slot 0` line (or reports just stop), the game
  draws on and hears nothing; keyboard and mouse go in as pad reports, so they die with it.
- Cause: XAPI guards its OHCI lists by raising to DISPATCH_LEVEL. Here guest threads, the DPC
  thread and the ISR ran in parallel. `RECOMP_DISPATCH_GATE` serializes them; both programs' main.c
  now set it unless the environment does (`=0` turns it off).
- Provoked by suspending, for 1 ms at random, a thread that is at raised IRQL (a test-only thread
  in kernel_hal.c, removed again): 4 of 12 starts lost the pad without the gate. With it 1 of 34 was silent for 1.5 s in an early
  run (slow or lost, not known; it reconnected), none of the 32 after that.
- Safety net in ohci.c (`ohci_silent_pad`): a plugged pad with no report for 1.5 s (2.5 s before its
  first) is unplugged and plugged in again; the wait doubles after three tries. Log:
  `silent for ... plugging it in again`, then `reports again`. It cannot help when the title's
  driver itself hangs.

## Car shadows under bridges (1.7.4)

- The race projects each car's silhouette along the sunlight (slots at `*0x1B9E20`, reach 20 units)
  and draws every road mesh in reach again with it (sub_00073280), with no height test: a car on a
  bridge also darkened the road below.
- Fix, in tdgame's recomp_manual.c: `oT1.x` = height above a level `TD_SHADOW_DROP` (8 units) below
  the car's lowest point, and texture stage 1 of shadows.xpu is a clip plane. Both programs are
  patched in guest memory as the title creates them; the constant is c[32].
- The object's origin is about 4 units above the road, so measure from the boxes' lowest point.
- Test used (removed again): lifting the shadow's caster 12 units. Old: a stray shadow on the road.
  New: none; at 4 units (a jump) the shadow stays.

## Slow PCs (1.8.0)

- **Where the time went** (`RECOMP_TRACE=d3d11_prof`, `[GPU-PROF]`: time per pass size, every 300
  flips): at 1920x1080 the picture is 2562x1440 and the cars' reflections were six 1218x768 cube
  faces, more pixels than the picture. `nv2a_host_square_scale_set(2)` in `tdgame/src/main.c`
  (the faces are the only squares this game draws) takes off their hor+ sides, which nothing
  reads, and caps their scale at 2, or 1 below high quality.
- **render.quality** (`nv2a_backend_common.c`): the scale the window asks for is n; medium takes
  (n+1)/2, low (n+2)/3, and low draws three of the six faces a flip (`face_rests`, only without
  in-between pictures). Auto: `gt_*` in nv2a_pb_vk.c times each command buffer up to the pass on
  the window; when half of 90 flips are late and need over 12.5 ms of the card, it goes one step
  down. It never goes up by itself; a new window size or setting starts it again. The step goes
  from the menus to the race and back in `RECOMP_QUALITY_STEP`.
- **Direct3D 11** runs where Vulkan 1.3 or VK_KHR_push_descriptor is missing. It has no timer: auto
  stays at 640x480, a picked quality follows the window. To test it, point `VK_DRIVER_FILES` at
  the SwiftShader of an installed browser, which lacks push descriptors.
- **Recorded play**: `config/play.profdata` in both workbenches, used by `CMakeLists.txt`
  (`-fprofile-use`). To record again after large changes: configure with `-DTD_PGO=generate`,
  play with `LLVM_PROFILE_FILE` set (it is written every 10 s), merge with `llvm-profdata merge`.
  Stale functions are only left out, never wrong.
- Measured on a Ryzen 5 5600 and RTX 2070 SUPER only; weak PCs are estimates.

## The redrawn HUD and map (1.9.0)

- `scripts/make_hud.py <game_files> [preview folder]` traces the original pictures into outlines
  and writes `tdgame/src/td_hud_data.h`. Run it after changing a shape, then build. With a
  preview folder it also writes every picture beside its original.
- `tdgame/src/td_hud.c` draws the outlines when the game first uses a texture (4 times the
  original size, map tiles 8 times), in worker threads, through the painter of the toolkit's
  `nv2a_tex_redraw.c`. A texture is known by the hash of its texels. Races share map tiles and
  swap two palette colours, so a tile is also told apart by the palette entries it uses.
- A city's roads are traced as one picture, so tiles meet exactly. The game shows a tile from
  the middle of its first texel to the middle of its last: `td_hud_draw` fits the tile to that.
- A road edge on a tile's border is moved 0.45 texels inwards (`off_seams`): a tile without
  road cannot know the race's colour.
- The game draws the start lights and dots with an alpha test and no blending. For the painter's
  pictures the Vulkan renderer blends instead (`s_draw_painted`), for soft edges.
- The Direct3D 11 fallback keeps the original pictures.
- Police mode for tests: `TD_TEST_TRACK=45`.

## Trigger motors (1.10.0)

SDL reads Xbox pads through XInput on Windows, which has only the two grip motors. Reading
stays there; only the output of a pad that SDL calls Xbox One goes another way, toolkit
`src/input/pad_motors.c`:

- One thread owns the pad and sends all four levels together. Callers store levels with an end
  time (triggers 200 ms, grips 1 s), so a pause, a stall or an exit leaves nothing running.
- `Windows.Gaming.Input` `Gamepad.put_Vibration` for cable and Xbox Wireless Adapter. It works
  only while the game's window has the focus. With several pads, the one whose sticks and
  triggers read the same as the port's is taken; until then SDL's rumble is used.
- Bluetooth (HID service in the device path): output report 3 if the device takes output
  reports, `Windows.Gaming.Input` if not, at most every 50 ms. The report carries a duration of
  0.4 s and is renewed. Three refusals: the other way is tried.
- The log says which: `[INPUT] trigger motors: port=0 by ...`.
- `RECOMP_NO_RUMBLE=1` and scripted input keep everything still.
  `RECOMP_TRIGGER_LOG=<file>` writes time, port, left, right (0..65535) for each step.
  `RECOMP_MOTORS_DRY=<file>` is the test to trust: with a controller connected, everything runs
  up to the last call, which writes all four levels to the file and sends nothing. 1.10.0
  shipped without any trigger vibration because only the first of the two was looked at.

The levels come from `sub_000487A0` in `tdgame/src/recomp_manual.c`, the race's motor mixer,
which runs once per game step for a player's car. Car physics: block 0x9F0 * [car + 4] at
[0x18D8C0]. 0x834 speed, 0x818 throttle, 0x81C brake, 0x968 engine speed, 0x8F0 its limit,
0x9DE gear (signed byte, -1 reverse); per wheel, 0x200 apart: 0x1C4 rotation, 0x1CC slip,
0x20C grip (0 rolling, 1 sliding, 2 in the air). Mixer, 24 bytes a port at 0x1E7EE0: two
levels, then for each an impulse and its steps left; the impulse grows by one per contact.

## Light bar (1.11.0)

SDL's HIDAPI driver reads a DualShock 4 by cable and Bluetooth, and does its vibration and light.
Over Bluetooth the first vibration or light switches the pad to its full reports until it is
paired or connected again (SDL's "auto" hint).

- Toolkit: `xbox_InputLightBase(rgb)` for every pad, `xbox_InputLightFlash(port, rgb1, rgb2, ms)`
  over half a second after its last call. `flush_light` in `xinput_device.c` works out the colour
  of the moment by the clock and sends it only when it changes. PlayStation family pads with an
  RGB light only.
- Race: `td_light` in `tdgame/src/recomp_manual.c`, once per game step for a player's car, beside
  the trigger levels. Car record: +0x18 role (1 racer, 2 a player's police car, 8 police traffic),
  +0x3A0 siren or chase state (0 none), +0x398 the car it is after, +0x10 the car's number.
  Police cars are the list at 0x1F0010 (next, -, number); `sub_00067830` turns a number into a
  record. The horn (bit 0x40 of 0x1ED490) switches +0x3A0 in `sub_00025370`.
- `RECOMP_LIGHT_LOG=<file>`: time, port, colour and SDL's answer for each colour sent.
- `RECOMP_MOTORS_DRY` covers these pads too: lines `sdl <port> grips <l> <r>`, nothing sent.
- Tests: track 16 meets a police car after about 28 s of full throttle, track 45 is the police
  mode; the pad script's name for the horn is `rthumb`.

## Controller kinds (1.12.0)

- `pad_icons` in `td_controls.c` picks the picture set from `xbox_InputPadFamily` and, for the
  first Steam Controller (28de:11xx), `xbox_InputPadIds`. `icon_set` uses it for AUTOMATIC. The
  setting is `controls.button_icons`; `controls.icons`, up to 1.11.0, is not read any more.
- `pad_letters` swaps A with B and X with Y for Nintendo pads (B with X for a GameCube one), only
  in what the game reads. SDL and the toolkit's own menu keep going by the button's place.
- `RECOMP_TEST_PAD=vvvv:pppp[:button]` opens SDL's virtual pad with those ids and no other. The
  button is pressed every 3 s from 12 s on. On a hidden desktop buttons also need
  `SDL_JOYSTICK_ALLOW_BACKGROUND_EVENTS=1`, and no `pad_script`, which takes the place of every pad.
  `TD_TRACE_UI=1` logs what the game gets as `[PAD]`.

## Light bar settings (1.13.0)

- `controls.light_bar`, `light_bar_brightness` and `light_bar_police`. `td_controls.c` scales the
  colour (`light_level`, `k_light`) and gives it to `xbox_InputLightBase`; the race calls
  `tdc_police_lights` once a frame while the police lights are on.
- The simulated pad of `RECOMP_TEST_PAD` has a light bar when its ids are a PlayStation one's.

## The end of a police chase (1.13.1)

- `sub_0001F640` clears a police car's +0x3A0 beyond 2000 units and sets it again in the next
  lines, so a car that lost the player keeps "chasing". `td_light` therefore also asks for the
  range of the lights under the radar (`sub_000377D0`: squared distance under 0x106BC0, 640000),
  and 0.8 of it to start again.
- Player's record: +0x3AC hits by the police (4: arrest), +0x3A4 the arrest's countdown,
  +0x3BC how many are after the player. 0x17258C, by player: the radar's lights, -1 for none; they
  blink, so do not read the chase from them.
- `TD_POLICE_LOG=1` logs each police car once a second.

