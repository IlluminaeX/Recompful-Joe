# Recompful Joe — notes for Claude / contributors

Static-recompilation PC port of **Viewtiful Joe (GameCube, US GVJE08)** on top of `wiikit/` (MIT, vendored with this port's changes). Windows x64 only.

## Hard rules
- NEVER commit or ship game data or anything derived from it: disc images, `orig/`, `main.dol`, `.eff/.dat/.rel`, generated code (`recompful.dll`, symbols, stamps), texture dumps, shader caches, logs, saves, personal ini/keys. `.gitignore` covers these; `vj/release.ps1` audits the staged zip and aborts on any hit.
- Credit everything used (wiikit, Kenney CC0 glyphs, dtk, SDL3, LLVM-mingw, Python) in `NOTICE.txt` and the README.
- Publishing (release, listings) only when the maintainer says so.
- Nothing personal in the repo: no user names, local paths or emails.

## Layout
- `vj/` the game layer: `app.cpp` (exe entry), `module.cpp` + `build_module.py` (game DLL built on the player's PC), `setup.py` (disc extract → recompile → compile; prints `STEP/PROGRESS/DONE/ERROR/WRONG`), `vj-hooks.txt`, `names*.{py,tsv}`, `launcher/` (C# launcher), `buttons/` (CC0 glyphs), `recomplauncher.json`, `package.ps1`, `release.ps1`.
- `wiikit/` recompiler (`recomp/`, `ppc.py`) and runtime (`runtime/`: GX/OpenGL, AX, SI, EXI, DVD, `overlay.inc` F1 menu, `glyphs.cpp` texture hooks).
- `docs/dev/` developer notes. `tools/`, `build/`, `dist/`, `orig/` are local and git-ignored.

## Build
`powershell -File build.ps1` (runtime + launcher + package) and `powershell -File release.ps1 -Version X` (package, audit, zip, SHA-256; publishes nothing). Needs a local `tools/` with llvm-mingw, CMake, standalone Python and `dtk.exe`. Close the game before rebuilding (a running exe is locked). After renaming the exe the game module must be rebuilt (`--prepare --force`).

## Gotchas
- Gameplay stalls are usually a missing device behaviour, not a CPU bug. Debug with frame dumps (`--dump DIR --dump-every N`) and counters before guessing.
- Never-written XFBs decode green: `present()` shows black for them. FMV writes YUY2 into the XFB from the CPU.
- Generated code is disposable: change behaviour via hooks, not by editing it.
- Controls: Cross/A jump, Circle/B zoom, Square/X punch, Triangle/Y kick, Back/Select = Z, Start pause, L/R VFX slow / Mach speed.
