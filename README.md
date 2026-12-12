# Recompful Joe

A PC port of the GameCube game **Viewtiful Joe (US GVJE08 or Europe GVJP08)**, built from **your own disc** on your own PC.
Nothing from the game is in this download: no game files and no recompiled game code.

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

**[Download the latest release](https://github.com/IlluminaeX/Recompful-Joe/releases/latest)** (Windows x64 zip, with SHA-256).

## Features
- Plays at any window size; the picture always scales to the full window height.
- Render scale up to 4x, VSync, frame limit and anisotropic filtering (press F1 for the options menu, F2 for the frame rate).
- Xbox, PlayStation or Switch button prompts replace the GameCube ones in the game's own screens.
- Remappable gamepad buttons and keyboard keys, rumble, up to 4 pads.

## Requirements
- **Windows 10 or 11, 64-bit only.**
- A GPU with OpenGL 4.5.
- About 1.5 GB free disk space and a minute or two for the one-time build.
- Your own Viewtiful Joe disc image (US or Europe): `.iso`, `.rvz`, `.gcm`, `.wia`, `.ciso` or `.gcz`.

## First run
1. Start **Recompful Joe Launcher.exe**.
2. Click **Browse** and choose your disc image.
3. Click **COMPILE GAME**. The disc is read, the game code is translated and compiled for your PC (once).
4. **PLAY** unlocks when it finishes. Later runs go straight to PLAY.

A wrong region or a different game is rejected by its game ID.
You can also start `Recompful Joe.exe` directly; if the game is not built yet it opens the launcher.

## Controls
Default is *by label*: Cross / A = jump (the game's A), Circle / B = the game's B.
Keyboard keys are in `keys.txt` inside the data folder (see below). Gamepads are hot-pluggable, up to 4 players, with rumble.
Switch to *by position* in the launcher if you prefer the GameCube layout.
X / Square punches, Y / Triangle kicks, L / R are VFX slow and Mach speed, the analog triggers are Z (Devil Trigger), Start pauses and, while the game asks "When you've had enough...", skips the cutscene (Back / Select does nothing). The game's on-screen A, B, L, R, Start and stick prompts show the buttons of the pad you last used (Xbox, PlayStation or Switch); the keyboard shows its own keys where the game names Start or Z. Change this under *Button icons* in the launcher, or drop your own PNGs into `data/textures/buttons/<xbox|playstation|switch|keyboard>/` (`a b l r z start stick_l stick_r`).

| Action | Keyboard / mouse | Gamepad |
|---|---|---|
| Move | WASD or arrows | left stick / d-pad |
| Jump | Space | A / Cross |
| Punch | J, left click | X / Square |
| Kick | K, right click | Y / Triangle |
| Zoom (camera) | Backspace, C | B / Circle, right stick |
| Devil Trigger (Z) | F | LT / RT |
| VFX slow / Mach speed | Q / E | L / R |
| Pause, skip cutscene (Start) | Esc or Enter | Start |
| Settings menu / fps | F1 / F2 | Guide button |
| Fullscreen | F11 or Alt+Enter | |

## Achievements
- **RetroAchievements** (casual): turn it on in the launcher (ACHIEVEMENTS button) or the RecompLauncher setting, then sign in with your retroachievements.org account in the launcher or in the game's F1 menu (RetroAchievements page; typing needs a keyboard). The game's own set for Viewtiful Joe on GameCube is used as it is; popups appear in the corner. Your password is sent only to retroachievements.org; the game keeps a sign-in token.
- **Recomp Achievements** (RecompLauncher): the game reports events to RecompLauncher when it is started from it; nothing happens without it. Its list for this game is kept by RecompLauncher (a draft is in `vj/achievements`).

## Where files go
Everything generated lives in the `data` folder next to the exe (never shared, never inside the download):
`orig` (your extracted disc, so the `.iso` can be deleted afterwards), `recompful.dll` (the compiled game), `recompful.ini` (settings), `keys.txt`,
`saves` (Dolphin-compatible memory card), `cache` (shader cache), `setup.log`, `run.log`.
Set the `RECOMPLAUNCHER_DATA` environment variable to put it somewhere else. To move the game, move the whole folder.

## Updating
Never uninstall. After an update, PLAY opens the Recompful Joe launcher with "Update installed. Press RECOMPILE once to finish": press it (about a minute) and your saves, settings and extracted disc stay. If a build ever seems stuck, delete `recompful.dll` and `recompful.stamp` in the `data` folder and press COMPILE.

## RecompLauncher
`recomplauncher.json` lets RecompLauncher install, prepare and run this port. Setup prints `progress` lines and
`wrong-input` for a bad disc.

## Troubleshooting
Check `setup.log` (build) and `run.log` (game) in the data folder. To rebuild the game, press COMPILE GAME again
(or run `Recompful Joe.exe --prepare --force --game=<disc>`).

## Reporting problems
Open an issue at https://github.com/IlluminaeX/Recompful-Joe/issues and attach the log from the `data` folder next to the exe: `run.log` for the game (it holds the newest run; after a crash it ends with a `==== CRASH ====` block), `setup.log` for the one-time compile. The log lists your version, Windows version and settings, and contains no folder or user names. Never attach game files, disc images or saves. RecompLauncher users get the same log in the crash report it offers to send.

## Building from source
`build.ps1` (`vj/package.ps1`) builds the runtime and launcher and packages `dist/RecompfulJoe`; `release.ps1` (`vj/release.ps1`) also audits that no game data is inside and writes the zip and checksum. It needs a `tools/` folder with LLVM-mingw, CMake, a standalone Python and `dtk` (not included in this repository). `wiikit/` is the recompilation runtime this port is built on, with this port's changes.

## Credits
- **wiikit** by Samuele Voltan (MIT): recompiler and runtime.
- **Kenney** (CC0): controller button glyphs.
- **RetroAchievements** (retroachievements.org): achievements, via the rcheevos library and the rl-achievements SDK (MIT).
- LLVM-mingw, Python, SDL3 and dtk are bundled in the release under their own licenses; see `NOTICE.txt`.
- *Viewtiful Joe* is a Capcom game. This is an unofficial fan project and contains none of its assets.

## Licenses
See `LICENSE` and `NOTICE.txt`.
