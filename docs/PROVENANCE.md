# Provenance and validation

## Where this code comes from

This source was reconstructed by reverse-engineering the original 1996 executables of *Creatures* (Millennium Interactive / Cyberlife Technology), as shipped in the GOG release:
- `Creatures.exe` 1.0.0.4;
- the nine applet kits: BreedersKit, FuneralKit, Hatchery, HealthKit, Injector, observation, OwnersKit, ScienceKit and ScoreKit.

Out of scope: `Backup.exe`, the launcher, the uninstaller, `MSREG32.DLL` and the GOG DLL. They are support programs, not game code.

The working project lives in `../Creatures_1/` (Ghidra projects, ReAgent configuration, behavior tests, XP traces and the full NOTES files). This folder is the clean, release-shaped copy of its source:

| Here | Came from (`../Creatures_1/...`) |
|---|---|
| `game/src/` | `creatures1/src/` |
| `kits/<kit>/src/` | `applets/<kit>/src/` |
| `toolchain/msvc-shim/` | `xpvalidate/msvc-shim/` |
| `toolchain/crt0/c1_crt0.cpp` | `xpvalidate/standalone/c1_crt0.cpp` |
| `game/imports/*.def`, `kits/*/imports/*.def` | `xpvalidate/standalone/out/lib/`, `.../kits/out/<kit>/lib/` (outputs of `mfc40_imports.py` / `kit_imports.py`) |
| `*/link/unit_order.txt` | outputs of `unit_order.py` / `kit_unit_order.py` |
| `*/link/nobuiltin.txt` | `build.sh`'s list / `kit_imports.py nobuiltin <kit>` |
| `game/link/link_options.txt` | `xpvalidate/standalone/link_aliases.txt` |
| `tools/link/extract_res.py` | `xpvalidate/standalone/extract_res.py` (itself adapted from C2SOURCE's) |

No original game data is included, apart from the README's title screen (`docs/title.png`): no other images, no sounds, genomes or scripts, and none of the executables' own resources (menus, dialogs, icons, bitmaps). The build extracts the resources from the user's copy of the game at link time (docs/BUILDING.md), and the game data is needed to run the programs. All of it remains the property of its copyright holders.

## How the reconstruction was checked

The full details are in `../Creatures_1/xpvalidate/FINAL-REPORT.md`. In summary:

1. **Function by function.** Each function was decompiled and rewritten, then gated by a behavior test that runs the original machine code and the reconstruction side by side on the same inputs. The results: main game 1065 functions, 13139 matching test lines and 0 differences; kits 175 units and 0 differences.
2. **On real Windows XP.** The original programs ran in a Windows XP SP3 virtual machine under a tracer. Each traced call was replayed through both the original code and the reconstruction, and both had to give the same result as XP did.
   - Main game: **986 of 1065** functions checked this way.
   - Kits: **1962 of 2448** functions checked.
   - Every function left unchecked has a recorded reason: 432 are provably unreachable, 99 are dead code, 23 need a trigger that was never produced, and 11 hit tool limits or could not be judged.
3. **Whole program.** The standalone builds (what `build.sh` produces) ran on XP. They exchange saved worlds, exported creatures and registry data with the original programs in both directions.

During validation, reconstruction mistakes were found and fixed: F01-F14, D01-D19, KF01-KF14 and KD01-KD08, listed in the NOTES files of the working project. **Bugs in the original game were deliberately kept**, so that the programs behave like the 1996 release. They are flagged in the source; see BUGS_AND_QUIRKS.md.

## Comment conventions in the source

- `// 0x0040ad80`: the address of the function (or global) in the original executable. A comment that names another exe refers to that program's address.
- `// RE_CLASS(...)` / `// RE_HOOK(name, address)`: the index used by the reverse-engineering tooling. These are kept so that every function can be traced back to the binary.
- `// ---- Overview (plain English) ----` and the function-level comments: the plain-English commentary added for release.
- `QUIRK-n` (main game) / `KQUIRK-n` (kits): original bugs found and confirmed during XP validation, and kept.
- `ORIGINAL BUG` / `ORIGINAL QUIRK`: original-program defects and oddities noted while the code was being reconstructed, and kept.
- `REVIEW-BUG R-xx-nn` / `REVIEW-QUIRK R-xx-nn`: defects and oddities found in the release code review. Also kept, not fixed.
