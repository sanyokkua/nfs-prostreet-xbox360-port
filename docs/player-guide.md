# Player guide

How to use the port after it is installed. Installing: [README](../README.md#install). Something does not work:
[Troubleshooting](troubleshooting.md).

## Controls

A controller works as on the Xbox 360. Connect it before or while you play.

| Controller (Xbox / PlayStation) | In the game |
|---|---|
| Right trigger (R2) | accelerate |
| Left trigger (L2) | brake, reverse |
| Left stick left and right | steer |
| A (Cross) | handbrake, accept |
| B (Circle) | nitrous, back |
| X (Square) | change view |
| Y (Triangle) | look back |
| LB (L1) | clutch |
| Right stick up and down | shift up, shift down |
| Start (Options) | pause |
| Back (Share) | reset car |
| D-pad up | arrows on the road |
| D-pad down | best line |
| D-pad left | leaderboard |
| D-pad right | minimap |
| RB (R1), left stick click (L3), right stick click (R3) | no known use |

The keyboard works when no controller is connected. You can change this under **Controls** in the settings menu, and give every control
another key there.

| Key | In the game |
|---|---|
| W | accelerate |
| S | brake, reverse |
| A, D | steer |
| Space, Return, keypad Enter | handbrake, accept |
| Escape, Backspace, left Alt (Option) | nitrous, back |
| Left Shift | change view |
| F | look back |
| Q | clutch |
| E | RB (R1) |
| I, K | shift up, shift down |
| P | pause |
| Tab | reset car |
| Up, Down, Left, Right | D-pad: arrows on the road, best line, leaderboard, minimap |
| Keypad 8, keypad 2 | left stick up, down |
| J, L | right stick left, right |
| Z, C | left stick click, right stick click |

## Settings menu

| | Controller | Keyboard and mouse |
|---|---|---|
| Open and close | **Back + Start** (Share + Options) | **F1** (**fn+F1** on a MacBook) or **Cmd+,** |
| Choose a section | up / down, then **A** | arrows, then Return, or the mouse |
| Choose a setting | up / down | arrows, or the mouse |
| Change it | left / right | arrows, or click the arrows |
| Go back | **B** | Esc |
| Jump to the sections | **LB** (L1) | Q |
| Jump to **Exit Game** and **Close Menu** | **RB** (R1) | E |

The game gets no input while the menu is open. The game does not pause: pause it first.

The choices rise from left to right. Defaults are in **bold**.

| Section | Setting | Choices | What it does |
|---|---|---|---|
| Graphics | Display mode | Window, **Full Screen** | window or whole screen; Cmd+F switches too |
| Graphics | VSync | Off, **On** | shows a picture only when the screen is ready |
| Graphics | Aspect Ratio | **16:9 (Original)**, Screen, 16:10, 21:9, 32:9 | the shape of the picture; see below |
| Graphics | Resolution Scale | **1x**, 2x, 3x, 4x, 5x | draws the game with more detail; needs a restart |
| Graphics | Anti-Aliasing | **Original**, 2x, 4x | calmer edges above 1x; applies after you start the game again |
| Graphics | Anisotropic Filtering | **Original**, 2x, 4x, 8x, 16x | sharper roads and walls seen at a slant |
| Graphics | Sharpening | **Off (Original)**, 25%, 50%, 75%, 100% | crisper edges in the finished picture |
| Graphics | Detail Distance | **Original**, 1.5x, 2x, 3x | things keep their full detail farther away |
| Graphics | Motion Blur | Off, **On (Original)** | the smear at speed |
| Graphics | Bloom | Off, 50%, **100% (Original)**, 150%, 200% | the glow of bright lights and sky |
| Graphics | Picture Look | **Original**, Warm, Cool, Classic, Vivid, Black and White | ready-made colors |
| Graphics | Brightness | -50 to +50, **+0** | lighter or darker |
| Graphics | Contrast | 50% to 150%, **100%** | difference between light and dark |
| Graphics | Gamma | 50% to 200%, **100%** | brightness of the middle tones |
| Graphics | Saturation | 0% to 200%, **100%** | how strong the colors are |
| Graphics | Warmth | -100 to +100, **+0** | towards blue or orange |
| Graphics | Frame Rate | **30 (Original)**, 60 | pictures a second; the race runs at the same speed |
| Graphics | Show FPS | **Off**, On | pictures a second, and the slowest one in milliseconds |
| Graphics | FPS Corner | **Top left**, Top right, Bottom left, Bottom right | where these numbers stand |
| Graphics | FPS Size | Small, **Medium**, Large | how big these numbers are |
| Sound | Master Volume | 0% to **100%** | volume of the whole game |
| Sound | Mute | **Off**, On | silence; the volume you chose is kept |
| Sound | Mute in Background | **Off**, On | silence while another app is in front |
| Controls | Vibration | Off, **On** | rumble of the controller |
| Controls | Stick Dead Zone | **Original**, 5% to 25% | ignores small stick movements |
| Controls | Trigger Dead Zone | **Original**, 5% to 25% | ignores the first bit of the way of both triggers |
| Controls | Keyboard as Controller | Off, **Without a controller**, With the first controller, As one more controller | when the keyboard plays: only without a controller, together with the first one for player 1, or as the next player |
| Controls | Test controller and keys | Start test | shows what the game receives; hold **B** or press Esc to end it |
| Controls | Keyboard keys | Reset to default | puts every key back to its default |
| Other | Game files, Saves, Logs | Open | opens the folder in Finder, behind the game |
| Other | About | - | the port's version, license and credits |
| Other | All settings | Reset to default | puts every setting and key back to its default |

## Picture and speed

**Resolution Scale** draws the game with more detail than the original. The menu names the best step for your display. Above it you gain
little, and a slower Mac can lose speed. At 1x the picture always has the console's own 4x anti-aliasing. **Original** then means 2x
anti-aliasing at a scale of 2x, and none above that.

| Scale | Picture size | Good for |
|---|---|---|
| 1x (original) | 1280×720 | the console's picture |
| 2x | 2560×1440 | fills a MacBook Air 13" (2560×1664) or a 1440p monitor |
| 3x | 3840×2160 | fills a 4K TV |
| 4x | 5120×2880 | smoother edges; too heavy for 60 pictures a second on an M1 Pro |
| 5x | 6400×3600 | smoother edges; about 37 pictures a second on an M1 Pro |

Count your display's real pixels. On a Retina Mac that is more than the "looks like" size in System Settings.

With **Aspect Ratio** other than 16:9, a wider picture shows more at the sides, a taller one more above and below. Nothing is stretched.
**Screen** takes the shape of your screen or window. Menus, gauges, dialogs and films stay 16:9 in the middle. Loading screens and fades
cover the whole picture.

**Measured** on an M1 Pro, full screen, Frame Rate 60, a career race of eight cars, with
Anisotropic Filtering 16x and Detail Distance 3x:

| Resolution Scale | Anti-Aliasing | Pictures a second: mean, lowest |
|---|---|---|
| 3x | Original | 60, 59 |
| 3x | 2x | 60, 59 |
| 4x | Original | 53, 50 |
| 5x | Original | 37, 33 |

In a session of six minutes at 3x (menus, a drag race and a grip race of eight cars) each minute
had 58 to 60 pictures a second. Other Macs, 1x and 2x are not measured. 4x with anti-aliasing is slower than 4x alone: take Frame Rate 30. Speed at 30 is not measured.

**First start.** The installer prepares the game's graphics (shaders), so the first start is as quick as every other: in two starts after an installation
the game opened them in less than a second. After an update of macOS, or when the folder `cache/` is missing or damaged, the game prepares them again before the
menu. A screen shows the progress. This takes 1 to 2 minutes on an M1 Pro, longer on a busy Mac, and happens once. **Rebuild** prepares them too.

Nothing has to be prepared while you play.

## Saving and quitting

The game saves your career and alias as on the console. To quit, choose **Exit Game** in the settings menu, press **Cmd+Q** or close the
window. Progress after your last save is lost.

## Files and folders

The installer accepts a disc image (`.iso`, `.xiso`) or a folder with the files of the disc. Before installing you can change where the
app, the game files, the saves and the logs go. **Stop** during the installation removes what was written.

Everything is in `~/Library/Application Support/Need for Speed ProStreet/`, unless you chose other places in the installer. In Finder:
**Go > Go to Folder**. The settings menu opens the game files, saves and logs too (**Other**).

| Folder | What is inside |
|---|---|
| `saves/` | your saves. Copy this folder to back them up |
| `player/` | `settings.ini`, the choices of the settings menu |
| `game/` | the files from your disc |
| `logs/` | logs of the game and the installer |
| `cache/` | prepared graphics (shaders); made again at the next start when missing |
| `install.json`, `paths.ini` | where everything was installed. **Rebuild** and **Remove** need them: do not delete them |

The installed app takes about 56 MB, the prepared graphics about 100 MB and the files from the disc about 5.1 GB.

## Update and remove

**Update:** download the new installer, open it and choose **Rebuild**. It does not ask for the disc again and takes about as long as an installation. Saves and settings
stay. An installer of the same version shows **Reinstall** instead.

**Remove:** open the installer and choose **Remove**. Your saves and settings stay unless you tick **Also delete my saves and settings**.

Quit the game before you rebuild or remove it.

After installing you can delete the `.dmg` file and the installer. Keep your disc image: a new installation needs it. Download the installer again to update or remove the
game.
