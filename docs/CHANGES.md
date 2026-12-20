# Changes in this release copy

Relative to the working reconstruction in `../Creatures_1/` (`creatures1/src`, `applets/<kit>/src`):

## Layout
- The source was moved into one folder per program: `game/`, and `kits/<kit>/`.
- The link inputs are kept beside each program: frozen import `.def` files, unit order, `-fno-builtin` list and linker options.
- One build script, `build.sh`, builds all ten programs. It replaces `xpvalidate/standalone/build.sh` and `kits/build-kit.sh`, and needs no Python packages and none of the reconstruction tooling.
- Resources are extracted at link time from the user's copy of the game (`C1_ORIGINAL_DIR`), as in C2SOURCE. No `.res` files are stored.
- Builds are reproducible (`-mno-incremental-linker-compatible`, `/Brepro`). `tools/check_codegen.sh` compares every object and executable with `tools/codegen-baseline.sha256`.

## Comments
- **Plain-English commentary.** Added to every file, about 12,500 comment lines in all: a file overview, a summary above every function, inline notes on the logic, file formats and CAOS strings, and class and member descriptions in the headers.
- **450 new review findings,** tagged `REVIEW-BUG` / `REVIEW-QUIRK`. None were fixed (docs/BUGS_AND_QUIRKS.md, docs/review/).
- **Existing comments.** Kept as they were, except these corrections:
  - `game/src/ddeserver.h`: the header said POKE starts the script and EXECUTE only stores it. It is the other way round (XTYP_EXECUTE starts it, XTYP_POKE stores it; see F14 in ddeserver.cpp).
  - `game/src/score.h`, `game/src/soundmanager.h`: removed stale "not reconstructed yet" notes. All those functions are reconstructed.
  - `game/src/messages.cpp` `PurgeMessages`: it said the function runs whenever an object is deleted; its only caller is `Creature::Kill`.
  - `game/src/sfcapp.cpp`: the sound cache is 512 KB, not 512 sounds (SetCacheSize takes kilobytes).
  - `game/src/sfcdoc.cpp` `UpdatePopulationScore`: the population is added to a running total, not recorded.
  - `kits/hatchery/src/hatcheryview.h`: "Privileges" is read from HKCU only, not "HKLM / HKCU". A new egg set is six eggs (three of each sex), not three.
- **QUIRK-7 and QUIRK-8.** These were flagged only in the validation notes. They are now also tagged in the source, at `SFCDoc::DeleteContents` and `SFCApp::OnFileOpen`, as the project's rule (a NOTES entry plus a source comment) requires.

## Code
- **No code was changed.** Every object file and executable is byte-for-byte identical to the validated reconstruction (`tools/check_codegen.sh`: "codegen unchanged (objects and executables)" for all ten programs).
