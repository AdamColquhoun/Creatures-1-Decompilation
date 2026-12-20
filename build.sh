#!/usr/bin/env bash
# =====================================================================================================================
#  Creatures 1 (1996) reconstructed source: one-step build.
#
#  Compiles and links the main game (Creatures.exe) and the nine applet "kits" into 32-bit Windows executables that
#  import MFC40.DLL by ordinal and MSVCRT40.DLL by name, like the 1996 originals. They run on Windows 95 through XP
#  (the target the reconstruction was checked against).
#
#  Usage:   ./build.sh                 build everything
#           ./build.sh game            only Creatures.exe
#           ./build.sh <kit>...        only the named kits (breederskit funeralkit hatchery healthkit injector
#                                       observation ownerskit sciencekit scorekit)
#           ./build.sh clean           remove build/
#
#  Linking needs YOUR OWN COPY OF THE GAME. The executables' resources (menus, dialogs, bitmaps, strings, icons) are
#  the publisher's data and are not in this repository: at link time tools/link/extract_res.py copies them out of the
#  original executables in the game folder (Creatures.exe, "Breeder's Kit.exe", ...; each target names its original in
#  <target>/link/original_exe.txt). Point C1_ORIGINAL_DIR at that folder:
#           C1_ORIGINAL_DIR="/path/to/Creatures" ./build.sh
#  Without it the programs still compile and link, but without resources, and they will not run (a warning says so).
#
#  Env:     C1_ORIGINAL_DIR (folder of the installed original game, for the resources), BUILD_DIR (output folder,
#           default build/), JOBS (parallel compiles, default: number of CPUs), CXX (default clang++), PYTHON
#           (default python3), MINGW (MinGW sysroot holding the Windows headers and import libraries; default
#           /usr/i686-w64-mingw32/sys-root/mingw)
#  Output:  build/<target>/<Exe>, plus a .map file and link.log next to it.
#
#  Needs:   clang++ (with the i686-pc-windows-msvc target), lld-link, llvm-dlltool, python3 (standard library only),
#           and the i686 MinGW-w64 headers and import libraries (Fedora: mingw32-headers mingw32-crt). See docs/BUILDING.md.
# =====================================================================================================================
set -u
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CXX="${CXX:-clang++}"
MINGW="${MINGW:-/usr/i686-w64-mingw32/sys-root/mingw}"
BUILD_DIR="${BUILD_DIR:-$ROOT/build}"
JOBS="${JOBS:-$(nproc 2>/dev/null || echo 2)}"
PYTHON="${PYTHON:-python3}"
C1_ORIGINAL_DIR="${C1_ORIGINAL_DIR:-}"
KITS=(breederskit funeralkit hatchery healthkit injector observation ownerskit sciencekit scorekit)

die() { echo "build.sh: $*" >&2; exit 1; }
for t in "$CXX" lld-link llvm-dlltool "$PYTHON"; do command -v "$t" >/dev/null || die "missing tool: $t"; done
[ -f "$MINGW/include/windows.h" ] || die "MinGW headers not found under $MINGW (set MINGW=...)"
if [ -n "$C1_ORIGINAL_DIR" ]; then
    [ -f "$C1_ORIGINAL_DIR/Creatures.exe" ] || die "C1_ORIGINAL_DIR=$C1_ORIGINAL_DIR does not hold Creatures.exe"
else
    echo "build.sh: WARNING: C1_ORIGINAL_DIR is not set: the executables are linked WITHOUT their resources (menus," >&2
    echo "          dialogs, bitmaps, strings) and will not run. Set it to the folder of your copy of the game." >&2
fi

# Code-generation flags. They reproduce the original's binary interface (Visual C++ 4 / MFC 4.0, 32-bit x86):
#   - MSVC C++ ABI (class layout, name mangling, __thiscall), no SSE/MMX (the original targets a 486/Pentium);
#   - -fno-delete-null-pointer-checks: the reconstruction keeps the original's NULL tests on `this`;
#   - -fno-threadsafe-statics: VC++ 4 had no thread-safe local statics;
#   - -fno-builtin-<fn> for the C library calls the original made through MSVCRT40.DLL (listed in */link/nobuiltin.txt)
#     so the compiler keeps them as real calls instead of inlining them;
#   - -mno-incremental-linker-compatible: writes 0, not the compile time, into each object's COFF timestamp, so
#     builds are reproducible (the link adds /Brepro for the same reason).
BASEFLAGS=(--target=i686-pc-windows-msvc -mno-sse -mno-mmx -fms-extensions -fno-ms-compatibility -std=c++17 -w
           -fno-delete-null-pointer-checks -O1 -fno-threadsafe-statics -mno-incremental-linker-compatible)

# build_target <name> <dir> <exe> <winlibs...>
build_target() {
    local name="$1" dir="$2" exe="$3"; shift 3
    local out="$BUILD_DIR/$name" src="$dir/src"
    echo "== $name -> build/$name/$exe"
    mkdir -p "$out/obj" "$out/lib"
    rm -f "$out"/obj/*.obj "$out"/obj/*.err

    local fl=("${BASEFLAGS[@]}")
    for f in $(cat "$dir/link/nobuiltin.txt"); do fl+=("-fno-builtin-$f"); done
    fl+=(-c -D_X86_=1 -D__USE_MINGW_ANSI_STDIO=0 "-I$src" "-I$ROOT/toolchain/msvc-shim" -isystem "$MINGW/include"
         -include no_builtin_labels.h -include msvc_prelude.h -include windows.h)

    # 1. compile every unit
    export OUT="$out" CXX
    printf '%s\n' "$src"/*.cpp | xargs -P "$JOBS" -I{} bash -c \
        'b=$(basename "{}" .cpp); "$CXX" "$@" "{}" -o "$OUT/obj/$b.obj" 2> "$OUT/obj/$b.err" || echo "COMPILE FAILED: $b (see build/'"$name"'/obj/$b.err)"' \
        _ "${fl[@]}"
    local nsrc nobj
    nsrc=$(ls "$src"/*.cpp | wc -l); nobj=$(ls "$out"/obj/*.obj 2>/dev/null | wc -l)
    echo "   compiled $nobj of $nsrc units"
    [ "$nobj" -eq "$nsrc" ] || return 1

    # 2. start-up code (link scaffolding standing in for Microsoft's VC++ 4 crtexe; see toolchain/crt0/c1_crt0.cpp)
    "$CXX" "${BASEFLAGS[@]}" -c -D_X86_=1 -isystem "$MINGW/include" "$ROOT/toolchain/crt0/c1_crt0.cpp" \
        -o "$out/obj/_crt0.obj" 2> "$out/obj/_crt0.err" || { echo "   crt0 failed"; return 1; }

    # 3. import libraries from the frozen .def files (MFC40 by ordinal, MSVCRT40 by name, DSOUND by ordinal)
    local libs=()
    for d in "$dir"/imports/*.def; do
        local l="$out/lib/$(basename "$d" .def).lib"
        llvm-dlltool -m i386 -d "$d" -l "$l" || { echo "   dlltool failed on $d"; return 1; }
        libs+=("$l")
    done
    for l in "$@"; do libs+=("$MINGW/lib/lib$l.a"); done

    # 4. resources, copied out of the user's own original executable (never stored in the repository)
    local res=()
    if [ -n "$C1_ORIGINAL_DIR" ]; then
        local orig="$C1_ORIGINAL_DIR/$(cat "$dir/link/original_exe.txt")"
        [ -f "$orig" ] || { echo "   original not found: $orig"; return 1; }
        "$PYTHON" -I "$ROOT/tools/link/extract_res.py" "$orig" "$out/$name.res" > "$out/res.log" 2>&1 \
            || { echo "   resource extraction failed (see build/$name/res.log)"; return 1; }
        res=("$out/$name.res")
        echo "   resources: $(head -1 "$out/res.log")"
    else
        echo "   resources: none (C1_ORIGINAL_DIR not set)"
    fi

    # 5. link, units in the original's order (so static constructors run in the original's order)
    local objs=("$out/obj/_crt0.obj")
    while read -r u; do [ -n "$u" ] && objs+=("$out/obj/$u.obj"); done < "$dir/link/unit_order.txt"
    for o in "$out"/obj/*.obj; do                       # any unit not in the order file goes last
        case " ${objs[*]} " in *" $o "*) ;; *) objs+=("$o");; esac
    done
    local opts=()
    while read -r l; do [ -n "$l" ] && [ "${l:0:1}" != "#" ] && opts+=("$l"); done < "$dir/link/link_options.txt"
    lld-link /nologo /lldmingw /nodefaultlib /machine:x86 /subsystem:windows,4.0 /entry:WinMainCRTStartup \
        /base:0x400000 /fixed /Brepro /errorlimit:0 /out:"$out/$exe" /map:"$out/${exe%.*}.map" \
        "${objs[@]}" "${libs[@]}" "${res[@]}" "${opts[@]}" > "$out/link.log" 2>&1
    local rc=$?
    echo "   lld-link rc $rc, undefined symbols: $(grep -c 'undefined symbol' "$out/link.log")"
    return $rc
}

GAMELIBS=(kernel32 user32 gdi32 advapi32 comctl32 comdlg32 ddraw dsound ole32 oleaut32 shell32 winmm)
KITLIBS=(kernel32 user32 gdi32 advapi32 comctl32 comdlg32 ole32 oleaut32 shell32 winmm)

targets=("$@")
[ ${#targets[@]} -eq 0 ] && targets=(game "${KITS[@]}")
fail=0
for t in "${targets[@]}"; do
    case "$t" in
        clean) rm -rf "$BUILD_DIR"; echo "removed build/";;
        game)  build_target game "$ROOT/game" Creatures.exe "${GAMELIBS[@]}" || fail=1;;
        *)     [ -d "$ROOT/kits/$t" ] || die "unknown target: $t"
               build_target "$t" "$ROOT/kits/$t" "$(cat "$ROOT/kits/$t/link/exe_name.txt")" "${KITLIBS[@]}" || fail=1;;
    esac
done
[ $fail -eq 0 ] && echo "BUILD OK" || echo "BUILD FAILED"
exit $fail
