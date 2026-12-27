# Development

Build, run, test and release. How the parts fit together: [Architecture](architecture.md). Rules: [AGENTS.md](../AGENTS.md).

## What you need

- A Mac with Apple Silicon, macOS 15 or newer, Apple's Command Line Tools and [Homebrew](https://brew.sh).
- Your own disc image of a supported version ([game notes](games/prostreet.md#supported-discs)).

## Build and run

From the root of the repository. Disc files go to the ignored folder `game/prostreet/`.

```sh
brew install cmake ninja                                     # for SDL3, which the build makes into build/deps
/usr/bin/python3 -IB mac/copy_disc.py --game prostreet "/path/to/disc.iso" game/prostreet
tools/build.sh prostreet                                     # translate and build, as the installer does; TRANSLATE=1: translate again
tools/play.sh prostreet                                      # play this build, with a player folder of its own
```

`tools/build.sh` translates again when `tools/recomp` or `recomp.toml` changed.

## Tests

```sh
tests/host_test.py build/host-test                           # the window, the settings menu and a pad without a game
installer/test.sh
/usr/bin/python3 -IB -m unittest discover -s tests -p 'test_*.py'
tests/cpu_test.sh build/test-cpu
tests/kernel_test.sh build/test-kernel
tests/audio_test.sh build/test-audio
tests/shader_test.sh build/test-shader
tests/gpu_test.sh build/test-gpu
tests/recompiler_test.sh build/test-recompiler
clang++ -std=c++20 games/prostreet/tests/frame_steps_test.cpp -o build/frame_steps_test && build/frame_steps_test
```

`tests/host_test.py` needs SDL3 first: `tools/build_deps.sh --sdl3-only`.

## Diagnostics

| Variable | What it does |
|---|---|
| `PROSTREET_NO_UI=1` | the installer without a window |
| `PROSTREET_IMPORT_ISO`, `PROSTREET_INSTALL_DIR`, `PROSTREET_DATA_DIR` | its disc image, app folder, data folder |
| `PROSTREET_ACTION` | `install`, `rebuild` or `remove` |
| `PROSTREET_DELETE_SAVES=1` | `remove` also deletes saves and settings |
| `PROSTREET_STOP_AFTER=<step>` | stop after an install step |
| `PROSTREET_OVERLAY_SCRIPT="<seconds>:<action>,..."` | drive the settings menu |
| `PROSTREET_OVERLAY_PAD=...` | a scripted pad for the settings menu |
| `PROSTREET_OVERLAY_SHOT=<prefix>` | save pictures of it |
| `PROSTREET_PLAYER_DIR` | another player folder |
| a setting's key, for example `PROSTREET_SCALE=3`, `PROSTREET_FRAME_RATE=60`, `PROSTREET_DETAIL=300` | sets a row at the start; only the row's own values |
| `PROSTREET_AUTOPILOT=1` | tests: the game's own driver steers the player's car |
| `PROSTREET_WIN=1` | tests: the other engines give up after 30 s |
| `PROSTREET_TEST_DRIVE=1`, `PROSTREET_CAR_LOG=1` | tests: the same drive each time; time, speed and place before every world step |
| `PROSTREET_CAPTURE_AT=<world time>` | with `X360_GPU_CAPTURE=999999999` and `X360_DUMP_DIR=<folder>`: capture the next frame after that moment |
| `PROSTREET_RACE="track,opponents,car,their cars,event"` | straight into a race without menus |
| `PROSTREET_WORLD_REST=own` or a number | tests: leave the world's rest of a step alone, or set it |
| `X360_PAD="3:START,5~9:RT"`, `X360_PAD_FILE` | a pad that plays by a script (`engine/x360/host/pad_script.cpp`) |
| `X360_GAME_DIR`, `X360_IMAGE_DIR` | disc files and translated data of a developer's build |
| `X360_LOG_STDERR=1`, `X360_NO_DIALOG=1` | log to the terminal; no message boxes |
| `X360_FRAME_LOG=1`, `X360_PICTURE_LOG=1`, `X360_MOTION_LOG=1` | frame times and steps; the window's picture; motion |
| `X360_NO_PREPARE=1` | do not prepare graphics before the menu |
| `X360_GPU_CAPTURE=<frame>` | with `X360_DUMP_DIR=<folder>`: capture a frame for `tests/gpu_test.sh <folder> play` |

`tools/play.sh` passes the variables through, but sets `PROSTREET_PLAYER_DIR`, `X360_GAME_DIR` and `X360_IMAGE_DIR` itself: choose them with `PLAYER_DIR`,
`GAME_DIR` and `BUILD_DIR`. With a throwaway `HOME` the installer refuses `/Applications`: set `PROSTREET_INSTALL_DIR` too.

## Make the installer

```sh
tools/make_dmg.sh "/path/to/disc.iso" build/release/prostreet   # into build/dmg/; checks that no game code is inside
```

It wants a clean working tree, and the same version in `VERSION` and `installer/installer.json`.

## Release

1. Change `VERSION`, `installer/installer.json` and `CHANGELOG.md`. When a setting, a key or the version changes, make
   `games/prostreet/menu.json` again (documentation standard of the porting kit, section 9).
2. `python3 tools/kit_check.py .` and `tools/publish_check.sh`.
3. In the porting kit: `/usr/bin/python3 -IB tools/docs_check.py --release <this repo>`.
4. Make the installer, install from it with a throwaway `HOME` and `PROSTREET_INSTALL_DIR`, play.
5. Push, tag and release only after explicit approval.

The full list: the porting kit's [release-and-installer.md](https://github.com/sanyokkua/porting-kit/blob/main/docs/release-and-installer.md).
