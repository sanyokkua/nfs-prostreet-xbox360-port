# Troubleshooting

## Installing

| Problem | What to do |
|---|---|
| macOS says the installer cannot be opened | Allow it once: see [macOS blocks the installer](#macos-blocks-the-installer) |
| macOS says the file is damaged | Delete it and download it again from [Releases](https://github.com/sanyokkua/nfs-prostreet-xbox360-port/releases/latest) |
| Command Line Tools are missing | Open Terminal, type `xcode-select --install`, wait until it finishes, press **Try again** in the installer |
| The installer refuses your disc image | It must be a supported version: see "Supported discs" in the [game notes](games/prostreet.md#supported-discs) |
| Not enough disk space | Free the amount the installer asks for. Part of it is needed only while installing |
| "Quit Need for Speed ProStreet first" | The game is running. Quit it, then press **Try again** |
| The installation stops with an error | Try once more. If it stops again, report it with the installer's log (below) |

### macOS blocks the installer

The installer is not checked by Apple, so macOS blocks it the first time. Do this only with a file from this project's
[Releases](https://github.com/sanyokkua/nfs-prostreet-xbox360-port/releases/latest) page. The pictures are an example: your installer has another name.

1. Open the installer once and close the message with **Done**.
2. Open **System Settings > Privacy & Security** and scroll down to **Security**. Click **Open Anyway** next to the installer's name.

   <img src="screenshots/macos/1-privacy-and-security.webp" width="480" alt="The Security section of Privacy & Security, with Open Anyway next to the blocked installer">

3. macOS asks once more. Click **Open Anyway**.

   <img src="screenshots/macos/2-open-anyway.webp" width="260" alt="macOS asks whether to open the installer, with the buttons Open Anyway and Done">

4. Confirm with Touch ID or your Mac password. The installer opens, and macOS does not ask for this copy again.

   <img src="screenshots/macos/3-touch-id-or-password.webp" width="260" alt="macOS asks for Touch ID or an administrator's password">

You do not need to change **Allow applications from**.

## Playing

| Problem | What to do |
|---|---|
| The game runs slowly | Lower **Resolution Scale** in the settings menu, then quit and start the game again. Or set **Frame Rate** to 30, which works at once |
| A screen says it prepares the graphics (shaders) | Wait: 1 to 2 minutes on an M1 Pro, longer on a busy Mac. The installer and **Rebuild** prepare them, so the first start is normally quick. The game does it again, once, after an update of macOS or when the prepared files are missing or damaged |
| "The game's files are not installed" | Open the installer and choose **Rebuild**. If the message comes back, choose **Remove**, keep your saves, and install again from your disc image |
| "The game had to stop" | Start it again. If it happens again, report it with the log (below) |
| The controller does nothing | Check it in the settings menu: **Controls > Test controller and keys** |
| The settings menu does not open with F1 | On a MacBook press **fn+F1**, or use **Cmd+,** |
| A setting made things worse | **Other > All settings > Reset to default** |

## Known issues

| What you see | When | What to do |
|---|---|---|
| Motion is slightly uneven though 60 pictures are drawn | Frame Rate 60, in some sessions | Start the game again: it differs from start to start |
| Well under 60 pictures a second | 4x or 5x on an M1 Pro | Take 3x or lower |
| The sound drops out for a moment | the Mac is busy with other work | Close other heavy programs |
| A picture stops for a moment, once | something was not prepared by the installer | Nothing to do; the log names it |
| No downloadable cars | always: title updates are not used | - |
| No online play | always: the game is told there is no network | - |

**Not tested:** two controllers at once, controllers other than a PS4 one, unplugging a controller in play, vibration Off; the sound against the films; the installer's window used by hand; Macs other
than an M1 Pro; the career after its first race day (the second one opens); upgrades, damage and repair; switching Display mode while you play; VSync Off; split
screen in shapes other than 16:9 and 21:9; Mute in Background, Stick Dead Zone and Keyboard as Controller in the game.

## Logs and reports

1. Write down what you did, what you expected and what happened.
2. Open the logs: settings menu, **Other > Logs**. The game's log is `prostreet.log`; earlier runs end in `.1` to `.5`. The installer writes
   a file named `install-` with the date and time.
3. Open an [issue](https://github.com/sanyokkua/nfs-prostreet-xbox360-port/issues) with the game, the port's version, your Mac, the macOS
   version, a screenshot and the log.

Read the log before you attach it: it can contain folder names of your Mac. Never attach game files.
