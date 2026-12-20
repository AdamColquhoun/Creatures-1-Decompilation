# Building

## Requirements

The build is a cross-build from Linux. It was tested on Fedora 45 with these tool versions:

| Tool | Tested version | Fedora package |
|---|---|---|
| clang++ (with the `i686-pc-windows-msvc` target) | 23.1.6 | `clang` |
| lld-link, llvm-dlltool | LLD / LLVM 23.1.6 | `lld`, `llvm` |
| MinGW-w64 i686 headers | 14.0.0 | `mingw32-headers` |
| MinGW-w64 i686 import libraries | 14.0.0 | `mingw32-crt` |
| Python 3 (standard library only) | 3.15 | `python3` |

To link programs that run, you also need **your own copy of the game** (the GOG release was used). The executables' resources (menus, dialogs, bitmaps, strings, icons) belong to the publisher, so this repository does not contain them. At link time, `tools/link/extract_res.py` copies them out of the original executables in the game folder. Each target names its original in `<target>/link/original_exe.txt`: `Creatures.exe`, `Breeder's Kit.exe`, `Funeral Kit.exe`, `Hatchery.exe`, `Health Kit.exe`, `Injector.exe`, `Observation.exe`, `Owner's Kit.exe`, `Science Kit.exe` and `Score Kit.exe`. Creatures.exe 1.0.0.4 carries a DRM wrapper, and its two resources of its own are left out.

From MinGW the build takes only the Windows SDK headers and the import stubs for system DLLs such as kernel32 and user32. No MinGW runtime code is linked in.

## Build

```sh
export C1_ORIGINAL_DIR="/path/to/Creatures"   # the folder holding your Creatures.exe and the kits
./build.sh                 # all ten programs
./build.sh game            # Creatures.exe only
./build.sh healthkit       # one kit (or several, space separated)
./build.sh clean
```

The output goes to `build/<target>/<Program>.exe`. The output names are the project's short names (`BreedersKit.exe`, `HealthKit.exe`, ...). To run one in place of an original, copy it over the original's file (keep a backup), for example `build/healthkit/HealthKit.exe` over `Health Kit.exe`. Output, with a linker map and `link.log` beside it. A clean build of everything takes well under a minute on a desktop machine. Every target must report `lld-link rc 0, undefined symbols: 0`.

Without `C1_ORIGINAL_DIR`, everything still compiles and links, but without resources, and the programs will not run (the build warns).

Environment variables:
- `C1_ORIGINAL_DIR`: the game folder, for the resources.
- `PYTHON`: the Python interpreter.
- `JOBS`: number of parallel compiles.
- `CXX`: the compiler.
- `MINGW`: the sysroot path.
- `BUILD_DIR`: the output folder.

## How the build matches the 1996 binaries

The originals were built with Microsoft Visual C++ 4.x against MFC 4.0 (`MFC40.DLL`) and the C runtime `MSVCRT40.DLL`. Clang in MSVC mode reproduces their binary interface:

- **Compiler flags.** These are in `build.sh`: the MSVC C++ ABI, no SSE/MMX, `-fno-threadsafe-statics`, and `-fno-delete-null-pointer-checks` (several functions test `this` against NULL, as the original does).
- **`-fno-builtin-*`.** Applied to the C library functions that the original called through MSVCRT40, so they stay real calls. The lists are in `*/link/nobuiltin.txt`.
- **`toolchain/msvc-shim/`.** Three tiny forced-include headers:
  - MFC's message-map member pointers are single-inheritance (4 bytes);
  - a minimal `<new>`;
  - a workaround that stops clang from treating `atoi` as pure.
- **`*/src/mfc_min.h`, `*/src/mfc_app.h`.** Stand-in declarations of the parts of MFC 4.0 that the code uses, laid out byte for byte like the real library. They are not Microsoft's headers. `layout_check.h` holds compile-time size and offset checks against the original's layouts.
- **`*/imports/*.def`.** The import tables:
  - MFC40.DLL is imported by **ordinal only**, as in the original. Every ordinal was identified from call sites in the original exes and checked against `mfc40.dll` 4.1.6140 (Windows XP).
  - MSVCRT40.DLL is imported by name.
  - The kits import DSOUND.DLL ordinal 1 (DirectSoundCreate).

  These files are frozen outputs of the reconstruction project's import-resolution tooling. `llvm-dlltool` turns them into import libraries at build time.
- **`*/link/unit_order.txt`.** The order of the object files on the link line. It is the order of each unit's code in the original image, so C++ static constructors run in the original's order.
- **`*/link/link_options.txt`.** Extra linker options; each is commented with its reason.
- **`toolchain/crt0/c1_crt0.cpp`.** Start-up code. It stands in for Visual C++ 4's static `crtexe` start-up (Microsoft's code, which the reconstruction does not contain). It also supplies a few helpers that clang emits and VC++ 4 did not. It is link scaffolding, not reconstructed game code.
- **Resources.** Extracted at link time from the user's original executables (see Requirements). They are never stored in the repository.

## Running

The executables need `MFC40.DLL` and `MSVCRT40.DLL`. Both ship with Windows 95/98/NT4/2000/XP and with the game. They also need the game's data files: copy the built exe over the original in an installed copy of Creatures 1. The reconstruction was validated on Windows XP SP3 against the GOG release (Creatures.exe 1.0.0.4). The standalone Creatures.exe loads the original's saved worlds and exported creatures, and the original loads the standalone's. Each standalone kit connects to the original game and works.

## Proving a change is comment-only

```sh
tools/check_codegen.sh            # or: tools/check_codegen.sh game healthkit
```

This rebuilds into a temporary folder and compares every object file byte for byte, and also every executable when `C1_ORIGINAL_DIR` is set, with `tools/codegen-baseline.sha256`. That file was recorded from the validated reconstruction before the commenting pass. The build is reproducible: objects are compiled with `-mno-incremental-linker-compatible` (COFF timestamp 0), the link uses `/Brepro`, and the check runs with ccache disabled. So `codegen unchanged` proves that the compiled program is identical to the validated one.

If you change code on purpose, re-record the baseline afterwards:
`(cd build && sha256sum */*.exe */obj/*.obj) > tools/codegen-baseline.sha256`
