# Changelog

## 1.2

- Frame interpolation (F1 > Frame interpolation = Auto, ini `interpolation = auto|0`, `--no-interp`): whenever the picture is shown faster than 60 fps (Frame limit above 60, or VSync on a screen above 60 Hz) in-between frames made from the motion between the game's frames are shown, so 120/144/180 Hz screens get smooth motion; at 60 or less it is off. The game itself still runs at 60; the cost is about one frame (17 ms) of delay. Experimental: fast or new things on screen can show small artifacts. The fps counter no longer reads thousands with VSync on.
- Real 16:9 (launcher: WIDESCREEN next to FULLSCREEN; F1 > Aspect ratio; ini `aspect = 16:9`): the 3D world is widened (more of the stage at both sides) and everything 2D (menus and backgrounds, HUD at the screen edges, text, film-strip frame, fades) is drawn over the whole 16:9 screen; movies stay 4:3 with bars. `--stretch` gives the old stretched picture.
- Fixed: a stale movie frame (e.g. a still of Joe transformed) could flash during loads and cutscenes, and the picture could jump between 4:3 and 16:9.
- Frame interpolation is not used in cutscenes (movies and the film-strip cutscenes) and shows the game's flashes at once; it only blends when the match is good, so there is less smearing and ghosting.
- Fixed: with frame interpolation, 30 fps movies and scenes looked like they flickered or juddered (the repeat of each picture restarted the interpolation); repeats are now ignored.
- Audio: the log now says what the audio device runs at, and a device that takes nothing for 200 ms gets its stream restarted instead of dropping sound for good (for "sound stuttering" reports).
- RetroAchievements (casual mode, retroachievements.org): sign in from the launcher's ACHIEVEMENTS button or in the game under F1 > RetroAchievements (type your user name and password; a keyboard is needed). The disc hash is made while the game is built (also from .rvz/.wia/.ciso/.gcz). RecompLauncher users get an on/off setting.
- Recomp Achievements (RecompLauncher's own system): the game reports named events (movies and stage files starting, save loads) to RecompLauncher. The list of achievements for them is hosted by RecompLauncher.

## 1.1.1
- `run.log` is now always written to the data folder, also when the game is started from RecompLauncher (it was empty there, so crash reports had no log).

## 1.1
- Fullscreen is the default (switch it in the launcher or with F1 / F11).
- Start pauses; while the game shows the "When you've had enough" prompt it skips the cutscene instead. Back / Select no longer is Z; the analog triggers are Z (Devil Trigger). The prompt pictures show Start / Esc and the trigger.
- New keyboard defaults: Space jump, J or left click punch, K or right click kick, F Devil Trigger, Q VFX slow, E Mach speed, Esc or Enter Start. An older `keys.txt` is kept as `keys.old.txt` and replaced.
- Esc no longer opens a pause box (it is Start); closing the F1 menu with Esc or Enter does not press Start.
- F3 became F2 and shows only the frame rate; it no longer reads 0 fps during movies.
- F1 menu and F2 counter restyled after the launcher (crimson stripes, yellow bar, Impact lettering).

## 1.0
- First release: launcher, one-time compile from your own disc, render scale 1x-4x, fit-to-height picture, F1 options menu, F3 info, gamepad and keyboard remapping, Xbox/PlayStation/Switch button prompts, Dolphin-compatible memory card.
- Crash reports: a crash writes the exception, the address and a stack trace into `data/run.log`; `run.log` starts with the version, Windows version, CPU/RAM and your settings; bug report template on GitHub.
