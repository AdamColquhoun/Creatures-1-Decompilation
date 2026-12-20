# Creatures (1996): Reconstructed Source Code

![Creatures title screen](docs/title.png)

The source code of **Creatures** (Millennium Interactive / Cyberlife Technology, 1996), rebuilt function by function from its Windows executables: the main game and its nine applet kits. It is C++ for MFC 4.0 and Win32, with DirectDraw and DirectSound.

The aim is **faithful behaviour, not improvement**. The original's bugs are kept and marked in the source: see [docs/BUGS_AND_QUIRKS.md](docs/BUGS_AND_QUIRKS.md).

## Contents

| Folder | Program | Functions | What it is |
|---|---|---:|---|
| `game/` | `Creatures.exe` | 1,065 | The game: world, norns (brain, biochemistry, genome), objects, CAOS scripts |
| `kits/hatchery/` | `Hatchery.exe` | 126 | Pick an egg and send it into the world |
| `kits/breederskit/` | `Breeder's Kit.exe` | 328 | Fertility, pregnancy, aphrodisiac shop |
| `kits/healthkit/` | `Health Kit.exe` | 431 | Health scanner, drives, medicines |
| `kits/sciencekit/` | `Science Kit.exe` | 380 | Genetics, chemical graphs, brain decisions, injections |
| `kits/ownerskit/` | `Owner's Kit.exe` | 323 | Owner's details, certificate, family tree, photos |
| `kits/funeralkit/` | `Funeral Kit.exe` | 276 | Graves and epitaphs |
| `kits/injector/` | `Injector.exe` | 223 | Inject objects from `.cob` files |
| `kits/observation/` | `Observation.exe` | 140 | Overview of every creature, alerts |
| `kits/scorekit/` | `Score Kit.exe` | 221 | The world's score |
| | **Total** | **3,513** | |

Each program folder is self-contained:
- `src/`: the code;
- `imports/`: the DLL import tables;
- `link/`: the link order and options.

The kits' shared framework (bitmaps, sprites, sound, registry, property sheet) is repeated in each kit, because each copy matches its own executable.

Other folders:
- `toolchain/`: compiler shims and the start-up code;
- `tools/`: the resource extractor, the codegen check and the bug-list generator;
- `docs/`: the documentation.

## Building

```sh
export C1_ORIGINAL_DIR="/path/to/Creatures"    # your own copy of the game (for the programs' resources)
./build.sh                                     # or: ./build.sh game | ./build.sh healthkit ...
```

The build is a Linux cross-build with clang, lld and the MinGW-w64 headers. It produces `build/<target>/<Program>.exe`. All ten programs compile and link with 0 undefined symbols. Each imports `MFC40.DLL` by ordinal and `MSVCRT40.DLL` by name, like the originals. The resources (menus, dialogs, bitmaps) are not in this repository: they are extracted from your copy of the game at link time. Requirements and details: [docs/BUILDING.md](docs/BUILDING.md).

`tools/check_codegen.sh` proves that the build is byte-for-byte identical to the validated reconstruction: every object file, and with `C1_ORIGINAL_DIR` set every executable too.

## How it was verified

- **Function by function.** Every function was tested against the original machine code, with the original and the reconstruction running on the same inputs.
- **On real Windows XP.** Calls traced from the real game on Windows XP were replayed through both, and **2,948 of 3,513 functions** were checked that way. Every other function has a recorded reason: it is unreachable, dead code, or needs a trigger that was never produced.
- **As whole programs.** The standalone builds ran on XP and exchanged saved worlds, exported creatures and registry data with the original programs in both directions.

See [docs/PROVENANCE.md](docs/PROVENANCE.md).

**Changing code voids these checks** for the functions you change. Keep fixes separate from the faithful reconstruction.

## Reading the code

Every file starts with a `---- Overview (plain English) ----` block, and every function has a plain-English summary. Start with [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md), a map of the source.

In the game, a good path is:
1. `game/src/sfcapp.cpp` (start-up);
2. `sfcdoc.cpp` `Tick()` (the main loop);
3. then `creature.cpp`, `brain.cpp`, `biochemistry.cpp` and `macro.cpp` (the CAOS script language).

Comment tags (details in [docs/PROVENANCE.md](docs/PROVENANCE.md)):
- `// 0x0040ad80`: the address in the original executable;
- `QUIRK-n` / `KQUIRK-n`: an original bug confirmed on real Windows XP, kept;
- `ORIGINAL BUG` / `ORIGINAL QUIRK`: an original defect or oddity noted during reconstruction, kept;
- `REVIEW-BUG R-xx-nn` / `REVIEW-QUIRK R-xx-nn`: found in the release code review, kept.

`python3 tools/gen_bugs.py` regenerates [docs/BUGS_AND_QUIRKS.md](docs/BUGS_AND_QUIRKS.md) from these tags. That file currently lists about 600 entries, with a highlights section at the top. The review's per-unit reports, with severities, are in [docs/review/](docs/review/).

## Legal

Creatures, its executables, resources and data belong to their copyright holders. This repository contains reconstructed source code. The only original material it includes is the title screen in `docs/title.png`. Otherwise: the build reads the resources from your own copy of the game, and the game data is needed to run the programs.
