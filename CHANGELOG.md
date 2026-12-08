# Changelog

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
