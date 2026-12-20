#!/usr/bin/env bash
# Proves that a source change did not change the generated code: rebuilds the given targets (default: all) into a
# temporary folder and compares every object file, byte for byte, with tools/codegen-baseline.sha256 (recorded from
# the reconstruction before the commenting pass). With C1_ORIGINAL_DIR set (see build.sh) the linked executables,
# resources included, are compared too. Comment-only edits must give "codegen unchanged".
# The build is reproducible (no timestamps in objects; lld-link /Brepro), so any difference is a real code change.
#
# Usage: [C1_ORIGINAL_DIR=/path/to/game] tools/check_codegen.sh [game|<kit>...]
set -u
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TMP="$(mktemp -d)"; trap 'rm -rf "$TMP"' EXIT
targets=("$@"); [ ${#targets[@]} -eq 0 ] && targets=(game breederskit funeralkit hatchery healthkit injector observation ownerskit sciencekit scorekit)
CCACHE_DISABLE=1 BUILD_DIR="$TMP" JOBS="${JOBS:-2}" "$ROOT/build.sh" "${targets[@]}" > "$TMP/build.log" 2>&1
grep -E 'COMPILE FAILED|lld-link rc [1-9]|undefined symbols: [1-9]|BUILD FAILED|failed|not found' "$TMP/build.log"
pattern='\.obj$'
[ -n "${C1_ORIGINAL_DIR:-}" ] && pattern='\.(obj|exe)$'
cd "$TMP"
bad=0
for t in "${targets[@]}"; do
    while read -r sum path; do
        [ -f "$path" ] || { echo "MISSING $path"; bad=1; continue; }
        [ "$(sha256sum "$path" | cut -d' ' -f1)" = "$sum" ] || { echo "CHANGED $path"; bad=1; }
    done < <(grep " $t/" "$ROOT/tools/codegen-baseline.sha256" | grep -E "$pattern")
done
what="objects"; [ -n "${C1_ORIGINAL_DIR:-}" ] && what="objects and executables"
[ $bad -eq 0 ] && echo "codegen unchanged ($what): ${targets[*]}" || echo "CODEGEN DIFFERS"
exit $bad
