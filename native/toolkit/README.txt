MusicRecomp
===========
Play your own copy of Wii Music on a Windows 10 or 11 PC.
Built on MusicRecomp's, ResortRecomp's, PartyRecomp's and Party9Recomp's
launcher and runtime by Lane Carle (crazyman12).

MusicRecomp contains NO part of the game: no code, no pictures, no sounds,
nothing made from them. You need your own Wii Music disc (USA, R64E01),
copied to your PC as a disc image, and Dolphin installed (only its
DolphinTool is used, to extract the disc). The launcher then translates your
copy into a PC program and builds it, here, on your own PC.

Wii Music belongs to its makers. MusicRecomp isn't made, sponsored, or
endorsed by Nintendo or anyone else who made the game.

STATUS: EARLY VERSION (0.1.0). See "WHAT'S BEEN TESTED" at the end.


FIRST TIME
----------
1. Keep this folder somewhere with about 2 GB free (not inside Program Files).
2. Open Launcher.exe.
3. Play tab: pick your disc image, and DolphinTool.exe from your Dolphin
   folder under "Disc tools". Press "Set up the game".
4. Wait. The disc is extracted (a minute), then the game's code is
   translated and built with the compiler in the builder folder: about
   5 minutes.
5. Press Play.

CONTROLLERS AND MULTIPLAYER
---------------------------
Up to four players. Wii Remotes take player 1, 2, 3 and 4 first, then
Joy-Cons and gamepads, in the order they connect (even mid-game). The
keyboard and mouse always play as player 1 too.

Wii Remotes: pair each one once (Launcher > Wii Remote tab), then play as on
the Wii. No sensor bar is needed: a Wii Remote Plus or MotionPlus points with
its gyro. Hold it still for a moment after it connects, then point at the
middle of the screen and press A to centre it. C re-centres, F9 / F10 flip
left-right / up-down. A plain Wii Remote points by tilting it.

Nintendo Switch Joy-Cons: pair them once (Launcher > Joy-Con tab: hold the
sync button on the rail until the lights move, then click "The lights are
moving"). Hold the right one upright, its top towards the screen:
  A = A   ZR = B   stick = d-pad   Y = 1   B = 2   X = -   + = +
  HOME = HOME   R or pressing the stick re-centres the pointer
With both connected, the left Joy-Con is the Nunchuk (stick, ZL = Z, L = C).
A left Joy-Con on its own is a Wii Remote (right arrow = A, ZL = B).
The two are your two hands.

Gamepads (Xbox, PlayStation, Switch Pro and others):
  A = A   B or right trigger = B   X = 1   Y = 2   Start = +   Back = -
  Guide/PS/Home = HOME   d-pad or left stick = d-pad
  right stick = pointer (click it to centre); a pad with a gyro points by
  turning it
  RIGHT BUMPER = the right hand   LEFT BUMPER = the left hand

Keyboard and mouse:
  mouse = pointer, left click = A, right click = B
  Z = A   X = B   1, 2   Enter = +   Backspace = -   H = HOME   arrows = d-pad
  SPACE = the right hand   V or F = the left hand   W A S D tilt
  N takes the Nunchuk out or plugs it in, I J K L its stick, Q = C, E = Z

Playing, by kind of instrument:
  Piano type (keys, drums, percussion)   SPACE and V, one for each hand;
      hold B, C or Z as you play to change the sound
  Guitar type   SPACE strums; hold B, C or Z to change the sound
  Horn type (trumpet, flute, sax)   1 and 2; W and S raise and lower it
  Violin type (violin, cello)   hold B, C or Z, and hold SPACE: the bow goes
      back and forth for as long as you hold both

THE MOUSE AS THE POINTER
Move the mouse over the game window and it points for player 1, even with a
Wii Remote or gamepad in player 1's hands. It keeps the pointer while you
hold it still, until the remote or pad itself points somewhere else; move the
mouse again to take the pointer back.

THE FIRST TIME YOU PLAY: STUTTER
--------------------------------
The first time each scene appears, your graphics card has to prepare the
shaders it draws with, and the game waits for them. They're kept (in
%APPDATA%\Wii Music Recomp), so from then on that scene loads and plays
smoothly.

ONLINE
------
Launcher > Online. Everyone plays the host's game and save; only controller
input travels, so it stays smooth. Input delay is measured when everyone has
joined: about 50 ms on a home network. Each PC plays as one player.
The easiest way is a relay server (no port forwarding for anyone but the
relay's computer). It runs on Ubuntu or Windows: see relay\SERVER-SETUP.txt,
or on Windows just double-click relay\Start relay.bat. A relay you already
run for another of these games works for Wii Music too.

YOUR SAVE
---------
Kept in the "save" folder here. Play tab > Save data exports and imports it.

WHAT'S IN THIS FOLDER
---------------------
Launcher.exe            the launcher
PairRemote.exe          pairs a Wii Remote with Windows
PairJoyCon.exe          pairs Nintendo Switch Joy-Cons with Windows
builder\                the translator (DolRecomp), the runtime as source,
                        the graphics library, and a C compiler (GCC)
relay\                  the online room server, and how to run it
licenses\               the licence of every part (GPL-3.0)
*.dll                   libraries the game and launcher use
After setting up, you'll also have: game\ (your extracted disc),
MusicRecomp-Game.exe (your build), save\, and build-log.txt.
Don't share those: they're made from your copy of the game.

WHAT'S BEEN TESTED
------------------
Played by test scripts on this build:
- Boot, the health screen, making a new save, choosing a Mii, saving.
- The lessons on the piano, guitar, trumpet and violin: every note pressed
  on the keyboard was heard.
- Online: two players through a relay, with 0 desyncs and both players'
  pictures identical.

Not yet tried: playing with a real Wii Remote and Nunchuk or Joy-Cons, and
the Jam, video and minigame menus beyond the lessons. The Wii Balance Board
isn't supported. Please report anything that goes wrong.
