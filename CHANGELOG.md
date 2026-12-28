# Changelog

## 1.4.2

- Much fuller logs for reports. `run.log`: a time on every line, the window and screen, graphics errors, a note when the picture stops for 5 s or more and once a minute how it runs, the last lines of a run that did not end properly, and a summary at the end (it survives the launcher's trimming). `setup.log`: version and PC details, drives, the disc image's size, a time on every line, and long errors are no longer cut short. User folders are cut out.

## 1.4.1

- Possible fix for an all-black screen (reported on integrated Intel graphics, not reproduced): the game checks that its picture reaches the window and draws it another way if it does not. `run.log` says what it found.
- `run.log` notes when the L button is seen released or pressed again very quickly, to help track down a held button slipping out.
- Fixed: setup failed with "extraction failed: ... not found" when the disc image was on a different drive from the game.

## 1.4

- New F1 menu: the launcher's colours, clearer rows, and Video and Controls pages of their own. It opens with both sticks pressed in (L3 + R3) as well as F1 or the Guide button, and is fully usable with a gamepad (d-pad or left stick, A to confirm, B to go back).
- RetroAchievements (retroachievements.org) was removed from the game and the launcher. Recomp Achievements (RecompLauncher) stays.
- European disc: the "60Hz mode?" question and its confirmation screen are skipped, and the game starts straight in 60 Hz. This also fixes the game answering its own menus and starting by itself, and sometimes staying at 50 Hz.
- Savestates, four slots: F5 saves, F8 loads, or use the F1 menu (Guide button on a gamepad) to save, load and pick the slot. A state can be loaded after restarting the game, and from the title menu; loading during a movie skips the movie first. States are kept in `data/saves/states`. A state does not turn the memory card back, and cannot be taken during movies.
- Start (Options) now skips the film-strip cutscenes and movies with a tap, also where no "press Z" line is shown. The film strip was not being recognised (it also means frame interpolation now stays off in those cutscenes, as intended).
- Z (the triggers, or F) no longer skips cutscenes; only Start does, as in Viewtiful Joe 2. It still works for the Devil Trigger tutorial.
- Laptops with two graphics cards now use the NVIDIA or AMD one without setting it by hand in Windows.
- Fixed: `run.log` lost its first lines (version, Windows, settings, card, audio; also GPU on some runs) because the game's own output was written over them. Crash reports now carry them. Log lines now show file names only, never folders.

## 1.3

- After an update the launcher says so ("Update installed. Press RECOMPILE once to finish") instead of the first-run text: an older build stays on disk and no uninstall is needed.
- Launcher text follows the Language row live (English, French, German, Spanish, Italian).
- Keyboard: Enter / Keypad Enter now jump and confirm like Space; Esc is Start (pause, skip cutscene). The default `keys.txt` is version 3 (an older one is kept as `keys.old.txt`).
- Holding Start for 0.6 s also presses Z, so the opening film (which skips with Z but shows no prompt) can be skipped with Start.
- Fixed the cutscene-skip detection timer starting in an overflowing state (Start could stay Z / not skip).
- European disc (GVJP08) supported by the same port: pick a US or a European disc image, the launcher and setup recognise it and build for it (switching disc rebuilds automatically). Languages (English, French, German, Italian, Spanish) are chosen in the game, as on the console; the button-prompt replacement also covers the French/German/Italian/Spanish "skip" and tutorial text images.
- Launcher: new calmer look (red, blue and ink instead of yellow), a Language row, window buttons without gaps, title flush left, and the version shown is now taken from the game version (it said 1.0.0).
- European disc: the game follows the console language, which is English unless set: ini `language = en|fr|de|es|it|nl` (or `--language es`) picks it; both launchers have a Language setting (only the European disc has more than English).
- Fixed (European disc): green flashes and a coloured line at the bottom of the picture at start-up (the "Licensed by Nintendo" and memory card screens, intro movies).
- European disc: the game's own "60Hz mode?" question is answered Yes at start so it runs at its intended speed instead of 50 Hz (ini `pal60 = 0` or `--no-pal60` keeps 50 Hz).
- Fixed: updating from an older version kept the old compiled game (`recompful.dll`) when the runtime files it was checked against had not changed, so new game fixes did not apply until a full reinstall. The check now covers every input of the compiled game (hooks, glue code, setup scripts), so an update rebuilds it by itself (about a minute, no disc extraction).
- Fixed: stutter with frame interpolation while the game itself alternates between 60 and 30 fps (the blend freezed or jumped). Interpolation now shows those pictures as they are until the frame gaps are even again.
- Resolution "Auto" stops at 2x on integrated Intel graphics (HD/UHD/Iris/Xe/Arc 130T-140V), which could not keep up at 3x (slow game, stuttering sound). Pick a higher resolution in the F1 menu if you want it.
- RecompLauncher: the "Aspect ratio" setting is now "Widescreen" (On 16:9 / Off 4:3).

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
