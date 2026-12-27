# Architecture

How the port works. Building it: [Development](development.md). Facts about one game: [game notes](games/prostreet.md).

## In short

The game's program was written for the Xbox 360, with a PowerPC processor, its own graphics chip and its own system. The installer
translates the program once into C++ (XenonRecomp) and compiles it for the Mac. The runtime in `engine/x360` answers what the program asks
of the console: memory, files, threads, graphics, sound and controllers. Graphics are drawn with Metal. Hand-written code in
`games/prostreet/` changes only what a Mac or a setting needs.

## From your disc to the app

Once, when the player installs:

```mermaid
flowchart LR
    ISO["disc image<br/>(Xbox 360)"] -->|"check, copy"| GAME["the disc's files"]
    GAME -->|"default.xex"| RC["translator<br/>(XenonRecomp, built on your Mac)"]
    RC --> SRC["the program as C++"]
    SRC --> CLANG["clang<br/>(Command Line Tools)"]
    KIT["from the installer: runtime,<br/>settings menu, libraries"] --> CLANG
    CLANG --> APP["the app"]
    GAME -->|"title picture"| APP
    APP -->|"reads the disc's shaders"| PIPE["prepared graphics<br/>(cache/gpu)"]
```

## While you play

```mermaid
flowchart TB
    INPUT["controller, keyboard"] --> MAIN["main thread:<br/>window, settings menu, pads"]
    MAIN --> CODE["the game's own threads:<br/>translated program and hooks"]
    CODE --> SYS["system: files, threads, time"]
    CODE -->|"graphics commands"| GFX["command thread: draws with Metal"]
    CODE --> SND["sound: the game's mixer,<br/>XMA decoded by FFmpeg"]
    GFX --> PIC["picture thread: shape, colors,<br/>draws the menu"]
    MAIN -->|"settings menu"| PIC
    PIC --> SCREEN["screen"]
```

## Parts

| Part | Where | What it does |
|---|---|---|
| Translator | `tools/recomp` | finds the program's functions and turns them into C++ |
| System | `engine/x360/kernel`, `engine/x360/cpu` | memory, files, threads, the console's calls |
| Graphics | `engine/x360/gpu` | reads the console's graphics commands and draws them with Metal; its shaders are translated |
| Sound | `engine/x360/audio`, `third_party/ffmpeg` | output and the XMA decoder |
| Window and picture | `engine/x360/host` | window, pads, the settings rows all Xbox 360 ports share, the player's folder |
| This game | `games/prostreet/` | disc check, hooks, the Frame Rate row, the list of shaders, test drivers |
| Settings menu | `overlay/`, `games/prostreet/game.cpp` | the menu and this game's rows and control names |
| Installer | `installer/`, `mac/` | the installer app and the steps it runs |

The files listed in `kit.lock` are the porting kit's and are the same in every port. Where the runtime's code comes from:
[provenance.md](provenance.md).

## Different from the console

- Frame Rate 60 draws each world step; the world still steps 60 times a second, as on the console.
- The picture can be larger, or wider or taller than 16:9. Menus and gauges are cut at their old edge.
- The mixer never drops a voice because the Mac ran something else for a moment.
- Waits for the graphics chip give the processor core away.
- There is no network and no title update.
