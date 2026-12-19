# What's different about Wii Music

MusicRecomp is SportsRecomp's launcher and runtime, moved to Wii Music (USA, R64E01). The game comes from the same studio
as Wii Sports, keeps its "RP" file names, and is a bigger program on a later SDK (2008): 6 MB of code in `main.dol`, no
modules. [SportsRecomp's notes](https://github.com/Hottuck71/SportsRecomp/blob/main/docs/WII-SPORTS.md) on the Miis'
light maps and the copy stamps hold here too. This page is what had to change.

## Addresses

Found again in Wii Music's `main.dol` by matching function bodies against Wii Sports's and Wii Sports Resort's
(`scripts/port_addresses.py`), the rest by hand (`scripts/dolhunt.py`): `native/replacements.txt`, the `#define`s at the
top of `native/src/audio.c` and `fake_remote.c`, and the hooks in `native/src/main.c`.

## Playing without a Wii Remote (gesture.c)

The game hears a note in each hand's accelerometer: a hand brought down and stopped. A key or bumper makes that motion:
12 cm down in 5 fields, then gently back up, which doesn't sound. The violin and cello sound while B, C or Z is held and
the remote keeps moving, so holding Space with one of them draws the bow from side to side. The horns only listen to 1
and 2, and to how high the remote is tilted.

This was measured by sound: two runs of the lessons with the same inputs, except that one of them plays, and the
difference between their two recordings (`--wav`). Every press of the right hand on the piano and the left hand on the
piano, every strum, every horn button and every stroke of the bow was heard.

## More than one remote

Its WUD library reports a remote that connects with a record (name at 0, Bluetooth address at 0x40, handle at 0x56), as
Wii Sports Resort's does, not with the bare handle that Wii Sports and Wii Play use. Given a handle, the first remote
works by luck and every other one lands on its channel, and then none of them points (`enter_connect` in
`fake_remote.c`).

## The graphics FIFO

A display list recorded with the whole buffer as its size puts the FIFO's end before its start. The write gatherer wraps
only when it reaches the end itself, as the hardware does (`native/src/main.c`).

## What has been tested

Played by test scripts on this build: the health screen, making a new save, choosing a Mii, and the lessons on the piano,
guitar, trumpet and violin. Saving, exporting and importing a save. Online: two players through a relay, 0 desyncs.

Not yet tried: the lessons with a real Wii Remote and Nunchuk or Joy-Cons, the Wii Balance Board's drums (not supported:
the drum kit plays with the hands only), and the Jam, custom jam, video and minigame menus beyond the lessons.
