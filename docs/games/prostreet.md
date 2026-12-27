# Game notes: Need for Speed ProStreet (Xbox 360)

Facts about this game for developers and AI agents. How each was found: [the log](../PORTING-prostreet.md).

## The game

| | |
|---|---|
| Developer, publisher | EA Black Box, Electronic Arts ([reference](https://en.wikipedia.org/wiki/Need_for_Speed:_ProStreet)) |
| Year, genre | 2007, racing |
| Engine | EA Black Box (porting kit: [`docs/engines/nfs-blackbox.md`](https://github.com/sanyokkua/porting-kit/blob/main/docs/engines/nfs-blackbox.md)), XDK 2.0.6132 |
| Original picture and speed | 1280x720, 30 pictures a second; the world steps 60 times a second |
| Files on the disc | 57 files, 5,495,112,692 bytes: `default.xex`; `NFS/ZDIR.BIN` indexes the archives `NFS/00GLOBAL.BIN` to `21SOUND.BIN`; `Movies/*.vp6` (VP6 movies, decoded by the game); sound is XMA |

Text is in 15 languages, speech in English.

## Supported discs

| Version | Works | Program | SHA-1 or SHA-256 of the program |
|---|---|---|---|
| USA (title id 45410822, media id 23801945) | yes | `default.xex`, 4,812,800 bytes | SHA-256 `4f8b623a2a1ed06555b57da4e70411574ac962bce4b81bb100629ecc518275c2` |

How the installer recognises the disc: by the SHA-256 of `default.xex` (`games/prostreet/game.json`, `installer/probe.py`). It copies
`default.xex`, `Movies` and `NFS`. A title update is a relinked program with other addresses. It is not used, so there are no downloadable cars.

## What is special in this game

- **Clock:** the frame function takes milliseconds in 16.16 and the world takes whole steps of 1/60 s. The port gives each frame whole
  steps, and holds the rest of a step in the middle. Frame Rate 30 or 60 changes only how many vblanks a picture takes.
- **Picture shape:** the game still draws 1280x720 and the finished picture is stretched. The views the game itself widens show more; menus
  and gauges stay 16:9 in the middle and end at the old edge (`engine/x360/host/picture_edge.h`). Loading screens and fades cover the
  whole picture.
- **Scene:** drawn with 4x anti-aliasing in three tiles; the shadow map is 1600x1600 and keeps that size at every Resolution Scale.
- **Graphics made ready ahead:** `games/prostreet/shaders.cpp` reads the 39 effects of the disc's files and the few shaders inside the
  program, and lists the pipelines they can need (20140 from 154 shaders). The installer makes them.
- **Settings only this game has:** Frame Rate (`games/prostreet/game.cpp`).

## Traps

| What happens | Why | What to do |
|---|---|---|
| Hooks do nothing or crash on another disc | their addresses are for the USA program only | check the SHA-256 |
| Frames with no world step or two | a measured frame time that wobbles | the frame function needs whole steps of 1/60 s |
| A test drive differs between 30 and 60 | controls set once a picture are overwritten by the game | set them before each world step (`822A9D00`) |
| `PROSTREET_RACE` with a career event ends in a crash | the menus' data is not there | test the other modes through the menus |
| The game's own driver turns off at the start of a drift | cause unknown | drive some metres by hand (a file `HANDS` in the folder of `X360_DUMP_DIR`), Reset Car, delete the file |
| A setting from the environment is ignored | the value is not one of the row's own (`PROSTREET_DETAIL=300`, not `3`) | use the row's value |
| A list of pipelines kept from an earlier run hides a missing one | the test reads the old list | delete it before the test |

## Addresses and hooks

Valid only for the program above. How we know: read in the code, seen in a run, or concluded.

| What | Address | How we know |
|---|---|---|
| Frame function, milliseconds in 16.16; main loop | `825B6368`; `825B6778` | hooked, seen in runs |
| World update (adds up seconds); rest of a step | `822A9E10`; float at `82BFD7E4` | hooked, seen in runs |
| One world step; simulation time | `822A9D00`; float at `82B8F324` | seen in runs |
| setjmp, longjmp | `82A28DB0`, `82A26C50` | `games/prostreet/recomp.toml` |
| Views, menus and gauges, signs above cars, mirror | `821DECCC`, `82284184`, `826D8568`, `82276488` | hooked, seen in runs |
| Matrix sent last (cleared to send it again) | word at `82BFD5C8` | read in the code |
| Corners of a menu or gauge quad; the object they belong to | `82265CA8`; `82403090` | hooked, seen in runs |
| Bloom strength, share of the motion blur, size by which models are picked | `82278070`, `822835F8`, `821DE7B8` | hooked, seen in runs |
| Mixer's drop of voices; Direct3D's turn of a GPU wait | `827F5860`; `8286B308` | hooked |
| Table of the script functions | `825D9FD0` to `825DB800` | read in the code |
| The game's driver for a player on, off | `825E47D8`, `825E4858` | used by the test switches |
| Straight into a race without menus (left from the demo) | word `82BFCF88` = 1 before `825B6778` | seen in a run |

## Fixes

| Problem | Cause | Fix | Log |
|---|---|---|---|
| Ends after 0.9 s | the game's XAudio library drives the XMA chip's registers itself | registers in the runtime | [3](../PORTING-prostreet.md#3-build-and-boot) |
| Cyan and black bands in the 3D menu | the first clear of a tiled scene was taken for the tile's size | runtime | [3](../PORTING-prostreet.md#3-build-and-boot) |
| Lower half of a split screen black | Direct3D sets an empty scissor in the first tile | runtime, with a test | [4](../PORTING-prostreet.md#4-fixes-found-while-playing) |
| Pipelines compiled in play, stops of seconds | shaders were not known ahead | made by the installer | [4](../PORTING-prostreet.md#4-fixes-found-while-playing) |
| "MISSING STRING" above the pause menu in a taller picture | the game leaves texts just outside 16:9 | cut at the old edge | [4](../PORTING-prostreet.md#4-fixes-found-while-playing) |
| Pictures without a world step at 60 | frame times add up a little short of 1/60 s | rest of a step held in the middle | [4](../PORTING-prostreet.md#4-fixes-found-while-playing) |
