# Need for Speed ProStreet: problems, causes, fixes

How the port of the Xbox 360 game was made, for version 0.1.0: each problem, its cause, the fix and the evidence. Every number is measured.

## Sources (pinned)

| What | Where | Pin |
|---|---|---|
| Base (runtime) | the porting kit's `shared/xbox360` | `kit.lock` |
| Recompiler | XenonRecomp with the kit's changes, `tools/recomp` | `kit.lock` |
| Disc | Xbox 360, USA, title 45410822, `default.xex` of 4,812,800 bytes | (its SHA-256 is in `games/prostreet/game.json`) |

## 0. Import

Made with the kit's `new_port.sh`; the shared files come from the kit (`kit.lock`). No other port of this game is its
base and none of their code is in it. Bundle `io.github.sanyokkua.nfsprostreet`, variables `PROSTREET_*`.

## 1. The disc and a survey

See [RESEARCH-prostreet.md](RESEARCH-prostreet.md). The system update folder of the disc is not copied.

## 2. Recompile

83,843 functions, 830 jump tables, 0 unknown instructions.

- `dcbst` (82607A50) was not known: it writes a cache line back, nothing to do here.
- The table at 8286ECE4 came out with 1 entry: its nearest compare is about another register. The index is masked to 6 bits, so it has 64.
- Check: a list of 828 tables made independently has all its labels in ours.

## 3. Build and boot

- The game ended after 0.9 s: the game's XAudio library reads the XMA chip's registers (7FEA1800) itself. The kit now has them.
- The 3D menu had a cyan and a black band below row 256: the scene is drawn in three tiles, and its first clear, with the scissor wide open, was
  taken for the size of the first tile. Fixed in the kit; a replayed menu frame now equals the tile by tile drawing (73 dB).
- With a saved career: menu, career, first race day, and a race of the game's own drivers against each other (the player's car by the autopilot):
  three laps, 3rd place, the result, back to the menu and a second start.
- `games/prostreet/hooks.cpp`: the frame function 825B6368 gets whole steps of 1/60 s; the mixer (827F5860) never drops a voice for lost
  time; Direct3D's wait for the GPU (8286B308) gives the core away.
- `PROSTREET_AUTOPILOT=1` (tests only): the game's own driver steers the player's car.

## 4. Fixes found while playing

- **28 pipelines compiled in play, stops up to 3.5 s.** `games/prostreet/shaders.cpp` reads the 39 effects of the disc's files, 110 pairs of
  shaders, and lists the 20140 pipelines they can need; the installer makes them. What the files do not tell are the blend modes set by the game's
  code and the draws of Direct3D itself. Two of the last kind stayed missing until the lengths of its clear shaders in the program were right
  (vertex 0x8202DDC8: 27 words, pixel 0x8202D9EC: 9). The test starts
  without a list from an earlier run, which would hide a missing pipeline.
- **Each new build needs its graphics made again** (the set is stamped with the program): 1 to 2 minutes on an M1 Pro, longer on a busy Mac.
- **The test drive differed between 30 and 60.** The scripted controls were set once a picture and overwritten by the game in between. They are now
  set before each world step (822A9D00). Then 30 and 60 pictures a second are the same at every step over 37 s in 4 runs (time, speed, place; four decimals logged).
- **Split screen: the lower half was black** but for lights and gauges. The scene is drawn in tiles of 256 rows, the lower half begins at row 360:
  for it Direct3D sets an empty scissor in tile one, and the runtime, which draws everything in the first tile, left those 412 draws out. Fixed in
  the kit with a test; the frame then equals tile by tile drawing (mean difference 0.0015 of 255).

- **3x at 60 fell to 47 to 58 for some seconds soon after a race start.** The GPU had time left; the game's main thread needed 17 to 18.6 ms a
  picture. 44 % of its time was spent in the signal handler: the game copies matrices of 64 bytes with eight 8-byte loads and stores on 4-byte
  borders, and an ordered 8-byte access that crosses 16 bytes traps on the Mac. The kit now does such an access as two of 4 bytes. The same race:
  mean 53.2, lowest 46.8 before; mean 59.9, lowest 56.3 after. In three
  runs of 92 s, one of them with 2x anti-aliasing: mean 60, no second below 59.

- **The career map left a strip at the lower edge uncovered** at 16:10: its ground is larger than the 16:9 picture, but less than twice as wide,
  and stops a hair inside the picture at its own end. Quads of maps are now told by covering the old picture to 0.99 and being wider or taller than
  it, and are widened before anything is cut (`sub_82265CA8` in `games/prostreet/hooks.cpp`).

- **"MISSING STRING" above the pause menu** with Aspect Ratio Screen. The game leaves some texts and pictures just outside its 16:9 picture, where
  the console's screen hid them; a taller or wider picture has room there. The four corners of each quad of menus and gauges come from 82265CA8
  (called by 82403090 for one object's pictures or letters), and what lies past the old edge is cut there (`engine/x360/host/picture_edge.h`).
- **Films were stretched in other shapes than 16:9,** and the captions over the tutorial films stood beside their places. 822861C0 draws a film's
  picture from its three planes, with corners at 1 set in the code and without the menus' matrix. While it runs, the vertices that go to
  DrawVerticesUP (82856C90) are made narrower or lower, so a film is 16:9 in the middle, with black beside it.
- **The backdrop of the race day card ended at the old right edge** at 21:9. It is two plain covers; one ends at 0.989 of the picture's height and was
  taken for a small picture and cut. Covers now count from 0.98 of the picture on, and are never cut.
- **About three pictures in ten seconds without a step of the world** at 60, and now and then one with two. The world (822A9E10) adds up the frames'
  time, rounded, and runs a step for each full 1/60 s; the rest is at 82BFD7E4. The sum came a little short, so a step was lost every three seconds.
  With whole steps given, the rest is now held in the middle of a step: of 2979 pictures of a race none stood still, against 16 of 2958 before.
  Steps keep their size of 1/60 s; the world no longer runs 0.5 % slow.
- **Loading screens, dialogs and fades covered only the 16:9 part** of a wider or taller picture. These covers are quads with a white texture of 32x32
  (texture places 1/64 to 63/64); those that reach from edge to edge now go on to the new edge (82265CA8). The ground of the race day map is one
  picture twice as wide as the screen; it runs on past the edge too.

Looked for, because sibling games had them, and not there: shadows that vanish after the garage (the function that joins shadows, 82270748, is
never called in races, restarts and race days) and holes from a depth copy (after the scene's depth is written back only full-screen quads test it).

## 5. The settings menu (overlay)

The shared menu of the kit on Metal. The game's own handles are in `games/prostreet/hooks.cpp` and `recomp.toml`:

| Row | Handle |
|---|---|
| Frame Rate | how many vblanks a picture takes (825B6368); the world steps by 1/60 s at both rates |
| Aspect Ratio | the projection of the views the game itself widens (821DECCC), the matrix of menus and gauges (82284184), signs above cars (826D8568), the mirror (82276488); menus and gauges end at the old edge (82265CA8) |
| Bloom | the strength the last pass gets (82278070) |
| Motion Blur | the share of the smeared picture (822835F8): the same function draws the player's car, so it cannot be left out |
| Detail Distance | how large a view shows things (821DE7B8), by which the game picks its models |

The proof of each row, and the rows left out: [settings-audit-prostreet.md](settings-audit-prostreet.md).

## 6. The installer and the kit

The kit's installer, unchanged; `installer/installer.json` and `games/prostreet/game.json` say what this game needs.

From the DMG, without the window, on an M1 Pro:

| Case | Result |
|---|---|
| An empty image; the disc of another game | refused before anything is written, with the reason |
| Install | 321 s (up to 1106 s on a busy Mac); app 56 MB, prepared graphics 102 MB, the disc's files 5.1 GB |
| Rebuild | 303 s; saves and settings the same byte for byte; starts with the set just made |
| First start after Install or Rebuild | the 20,140 prepared pipelines open in 0.4 to 0.9 s, 0 compiled in play |
| Rebuild and Remove while the game runs | refused |
| Graphics of another chip, a damaged file | taken as not valid: the same start makes all 20,140 again before the menu (60 and 104 s), the next start opens them in 0.3 s |
| Install stopped after its compile step | no app and no game files stay, only the log of that install; the next install works |
| Remove, saves kept or not | only saves and settings stay; nothing stays |

## 7. Release

0.1.0 is the first version (`CHANGELOG.md`). Releases: https://github.com/sanyokkua/nfs-prostreet-xbox360-port/releases.

## Pitfalls (each cost a run)

- A leftover of the demo (82BFCF88, `PROSTREET_RACE`) starts a race without menus. With the name of another event it ends in 825430B8: the
  menus' data is not there. Test the other modes through the menus.
- A setting's value from the environment must be one of the row's own (`PROSTREET_DETAIL=300`, not 3): another is ignored without a word.
- On a busy Mac scripted buttons are lost or come early: press step by step and look at a picture between.
- The game's own driver turns off the course at the start line of a drift: a file `HANDS` in the folder of `X360_DUMP_DIR` gives the car to the
  pad. After some metres by hand and Reset Car, without the file, it drives to the end.
