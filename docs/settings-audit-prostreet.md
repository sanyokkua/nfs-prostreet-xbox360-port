# Settings audit

Version 0.1.0, state of 2026-12-26.

One line per row of the settings menu (`engine/x360/host/rows.cpp`, `games/prostreet/game.cpp`). A row is `proven` when its effect was seen in
this game: a picture, a log line, a measurement. `host`: seen with the stand-in console of `tests/host_test.py` only. `open`: not tried.

| Page | Row | How proven | Status (2026-12-26) |
|---|---|---|---|
| Graphics | Display mode | races played in a window and in full screen, set before the start; switching during play not tried | partly |
| Graphics | VSync | the choice is kept over a restart and applied to the window's layer; tearing not looked at | host |
| Graphics | Aspect Ratio | whole races in full screen at Screen (3456x2168) and 32:9, a scripted drive at 16:10, 21:9 and 32:9: gauges and menus keep their shape in the middle, wide pictures show more at the sides, tall ones more above. Dialogs stay 16:9; their covers, loading screens and fades reach the edges. Films stay 16:9 in the middle, with their captions in place (seen at 16:9, 16:10 and 21:9), and the card of a race day reaches the edges at 21:9. A race and the pause menu seen at 16:10 and 21:9. Split screen seen at 21:9 | proven in races |
| Graphics | Resolution Scale | the same recorded frame at 3x: the game draws 3840x2160, lines and lettering are finer | proven |
| Graphics | Anti-Aliasing | the same recorded frame at 3x with 4x: calmer edges. At 1x it changes nothing: the console's own 4x is always on there | proven |
| Graphics | Anisotropic Filtering | the same recorded frame at 16x: the far road is sharper (difference 1.8 of 255 in the mean, 65 at most) | proven |
| Graphics | Detail Distance | the same moment of a scripted drive at 3x: 178,490 corners of models in the scene against 172,094, in the same 391 draws | proven |
| Graphics | Motion Blur | the same moment: Off leaves the roadsides sharp, the car looks the same | proven |
| Graphics | Bloom | the same moment at 0% and 200%: no glow, and more of it around bright paint and sky | proven |
| Graphics | Picture Look, Brightness, Contrast, Gamma, Saturation, Warmth | on a standing picture in the menu each was changed and set back (Warm, +25, 125%, 130%, 180%, +80): each changes it as it says, and Original gives the same picture again | proven |
| Graphics | Frame Rate | the world steps by 1/60 s at both rates; the same scripted drive at 30 and 60 gives the same time, speed and place, to the last of the four decimals logged, at every step over 37 s (4 runs) | proven |
| Graphics | Show FPS, FPS Corner, FPS Size | On, top right, Large: seen on the picture; kept in settings.ini | proven |
| Sound | Master Volume | the value reaches the runtime | host |
| Sound | Mute | the kit's shared window test; not tried in this game | open |
| Sound | Mute in Background | needs a real switch between apps with sound | open |
| Controls | Vibration | felt with a PS4 controller over Bluetooth; Off not tried | proven (On) |
| Controls | Stick Dead Zone | the kit's input-map test; not seen in the game | open |
| Controls | Trigger Dead Zone | the kit's input-map test; not seen in the game | open |
| Controls | Keyboard as Controller | the kit's input-map test; not seen in the game | open |

## Resolution Scale

The game's own picture is 1280x720. 1x is the default. Best step, the smallest that fills the display: MacBook Air 13" (2560x1664) and a 1440p
monitor 2x, a 4K TV 3x.

Measured on 2026-12-26 with nothing else running, a career race of eight at 60 in full screen on an M1 Pro, with 16x filtering and Detail
Distance 3x, from the start of the race on. 3x was run three times, 3x with 2x anti-aliasing, 4x and 5x once. The menu recommends up to 3x.

| Resolution Scale | Anti-Aliasing | Pictures a second: mean, lowest | GPU, ms a picture: mean |
|---|---|---|---|
| 3x | Original | 60.0, 59 | 11.4 |
| 3x | 2x | 60.0, 59 | 12.9 |
| 4x | Original | 52.9, 49.5 | 19.0 |
| 5x | Original | 36.5, 33.3 | 28.0 |

Where 60 is missed the game drops to an uneven mix of one, two and three steps a picture. On an M1 Pro 3x is the choice for 60; for 4x with
anti-aliasing take Frame Rate 30 (not measured at 30).

At 3x one picture in about 1470 moved the world by two steps, none by no step. On the screen (120 Hz) the time a picture stayed differed from run
to run: in two runs every picture of the race stayed 16.7 ms, in two others about 31 % stayed 12.5 or 20.8 ms. Open.

## Rows left out

| Row | Why |
|---|---|
| HDR | the game's scene and last picture hold 8 bits a color, cut at white: there is no more range to show |
| Frame Rate above 60 | the world steps 60 times a second; more pictures would show the same step twice |
| Ambient Occlusion | tried: hardly visible even at its strongest, and smoke and dust are in the scene before it could be added, so what is behind them would get dark |
| Shadows | the shadow map keeps its own size, 1600x1600, at every Resolution Scale; a larger one was not tried |
| Depth of Field, Reflections, Particles | no single value found that only makes them better |
