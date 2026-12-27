# Need for Speed ProStreet research dossier

Facts found before the port was written, each with its source. No game data: hashes, names, sizes and addresses, never bytes of the executable.
The searches are from 2026-12-24.

## 1. Identity

| Item | Value | How found |
|---|---|---|
| Game, studio, year | Need for Speed ProStreet, EA Black Box, 2007 | disc |
| Platform, CPU, GPU | Xbox 360: three PowerPC cores with VMX128, Xenos | - |
| Region, media id, title id | USA, 23801945, 45410822 | XEX header |
| Executable | `default.xex`, 4,812,800 bytes, base 82000000, entry 82A679C8; no other module | XEX header |
| XDK | 2.0.6132 | XEX header |
| Title updates | update 2 is a relinked program with other addresses; not used, so no downloadable cars | public ports' notes, not checked by us |

## 2. Disc facts

57 files, 5,495,112,692 bytes. `NFS/ZDIR.BIN` indexes the numbered archives `NFS/00GLOBAL.BIN` to `21SOUND.BIN` (tracks, sound, scenes,
cars; shaders in `00GLOBAL.BIN`). `Movies/*.vp6`: 30 VP6 movies, English only, decoded by the game's own code. Sound: XMA through EA's
mixer. Program SHA-256 `4f8b623a2a1ed06555b57da4e70411574ac962bce4b81bb100629ecc518275c2`; code 82140000-82ADCED4; 349 imports;
34,328 `.pdata` entries. Text in 15 languages, speech in English.

## 3. Engine evidence

EA Black Box's own engine. Evidence: the main loop, the 1/3600 s frame quantiser and the 1/60 s world stepper have the same shape as
in Need for Speed Most Wanted (2005) on the same console; the same mixer; the menu packages (`.fng`); a table of named script functions.

## 4. References

| Link | What it gives | Licence | Region / build | Last updated | Verified how |
|---|---|---|---|---|---|
| [prostreet-ios](https://github.com/DogFoxX/prostreet-ios) | recompilation, title update 2: list of faults | GPL-3.0 | USA + TU2 | 2026-12 | notes only, no code |
| [prostreet-nx](https://github.com/Wivi2013/prostreet-nx) | recompilation: files, updates | GPL-3.0 | USA + TU2 | 2026-12 | README only |
| [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) | the recompiler | MIT | - | - | used, with our changes |
| [FusionFix](https://fusionfix.io/games/nfsps/) | PC version: why uneven step counts stutter | - | PC | 2026-12 | read |

### Searches run

| Query | Where | Date | Result |
|---|---|---|---|
| 1. Recomp, decomp or port of this exact game | GitHub, web | 2026-12-24 | five projects, see above; ideas and facts only |
| 2. The same game on another console or on PC | GitHub, web | 2026-12-24 | PC fixes and mods; no console decompilation found |
| 3. The same engine or the same SDK build | porting kit | 2026-12-24 | Need for Speed Most Wanted on our own runtime: used as the base |
| 4. Symbols: demos, prototypes, debug builds, PDB/MAP/STABS, SDK signatures | GitHub, web, the program | 2026-12-24 | no symbols found; the program names about 250 script functions itself |
| 5. Platform tooling: recompilers, emulator source, wikis, emulator issue tracker | GitHub, web | 2026-12-24 | XenonRecomp; Xenia's issue lists for this title |

## 5. Symbols found

None. Functions are known by reading the program and by its own table of script functions (825D9FD0-825DB800), which holds names
and addresses.

## 6. Risks

| Risk | Evidence | Mitigation |
|---|---|---|
| CPU recompiler availability | 0 unknown instructions; every one of 828 jump tables of an independent list found | done |
| Runtime and GPU coverage | menus, films, every kind of event, the career's start and split screen run | done |
| Compile time of generated code with Apple clang | 388 files; a whole installation took 5 to 6 minutes on an M1 Pro | done |
| Legal: own disc only; symbol facts (names, addresses, types) from public lists, never vendor or commit a prototype, debug build, leaked SDK or anything derived from their bytes; reference licences | the player's disc is the only source; nothing of it is in the repository | |

## 7. Decision

The port is built on the porting kit's own Xbox 360 runtime.

- GPU approach: the console's command stream is read and drawn with Metal; its shaders are translated to Metal.
- Disc check: SHA-256 of `default.xex`, sizes of the other files.
