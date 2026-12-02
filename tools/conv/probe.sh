#!/bin/bash

# Locate the canonical workspace and resolve split source/build resources.
WORKSPACE="$(dirname "$(readlink -f "$0")")"
while [ ! -f "$WORKSPACE/.workspace-root" ] && [ ! -d "$WORKSPACE/.git" ]; do
  [ "$WORKSPACE" != / ] || exit 1
  WORKSPACE="$(dirname "$WORKSPACE")"
done
ws_path() { python3 "$WORKSPACE/lib/workspace_paths.py" path "$1"; }
ws_group() { python3 "$WORKSPACE/lib/workspace_paths.py" group "$1"; }
export WORKSPACE
export -f ws_path ws_group 2>/dev/null || true

# Βήματα 2-5 του πλάνου: preprocessing, identity probes και αριθμητικός έλεγχος
# για FLOW 0-3 μιας οικογένειας εισόδων.
#
#   ./probe.sh                      NCHW, pilot Conv2 (N=1 C=32 K=32 P=Q=32)
#   ./probe.sh nchw_rsc             άλλη οικογένεια: nchw | nchw_rsc | flat | nchwc
#   EXTRA="-DB=8" TAG=_b8 ./probe.sh nchwc
#   EXTRA="-DCOMPACT=1" TAG=_compact ./probe.sh flat
#   SHAPE="-DN=1 -DC=32 -DK=64 -DP=16 -DQ=16" TAG=_conv3 ./probe.sh nchw
#
# Κάθε FLOW πηγαίνει σε δικό του φάκελο work_<οικογένεια><TAG>_flow<F>/ με:
#   input.c                η συγκεκριμένη είσοδος (μετά το gcc -E -P)
#   tiled_probe.{c,log}    --identity --tile με τα default tile sizes (32)
#   tiled_probe_t8.{c,log} το ίδιο με δοκιμαστικά tiles 8, για να φαίνονται οι
#                          βρόχοι των tiles (στο pilot όλα τα μεγέθη είναι <= 32)
set -u

FAMILY="${1:-nchw}"
SHAPE="${SHAPE:--DN=1 -DC=32 -DK=32 -DP=32 -DQ=32}"
EXTRA="${EXTRA:-}"
TAG="${TAG:-}"
FLOWS="${FLOWS:-0 1 2 3}"
PLUTO_DIR="${PLUTO_DIR:-$HOME/pluto}"
PLUTO="$PLUTO_DIR/polycc"
# Σε αυτή την έκδοση του Pluto τα --tile και --parallel είναι ενεργά από default
# (lib/program.cpp), ό,τι κι αν γράφει το -h. Το --noparallel κρατάει την έξοδο
# χωρίς OpenMP (#include <omp.h>, #pragma omp), που δεν χρειάζεται για το Ara.
FLAGS="--pet --identity --tile --noparallel --noprevector --nounrolljam --nointratileopt --debug"

SRC="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/reference"
INPUT="$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/reference/pluto_conv_${FAMILY}_input.c")"
[ -f "$INPUT" ] || { echo "Δεν βρέθηκε το $INPUT"; exit 1; }
[ -x "$PLUTO" ] || { echo "Δεν βρέθηκε εκτελέσιμο polycc στο $PLUTO"; exit 1; }

# Βήμα 2: ποια εγκατάσταση του Pluto χρησιμοποιείται
"$PLUTO_DIR/tool/pluto" -h > "$WORKSPACE/results/pluto_unroll_flow/conv/polycc_help.txt" 2>&1
{ git -C "$PLUTO_DIR" rev-parse HEAD; git -C "$PLUTO_DIR" submodule status; } \
    > "$WORKSPACE/results/pluto_unroll_flow/conv/pluto_commit.txt" 2>&1

checksum() { # $1 = αρχείο .c  ->  τυπώνει το checksum ή το σφάλμα
  if gcc -O1 -w "$1" -lm -o "${1%.c}.bin" 2> "${1%.c}.gcc.log"; then
    "./${1%.c}.bin"
  else
    echo "ΑΠΟΤΥΧΙΑ compile (δες ${1%.c}.gcc.log)"
  fi
}

for F in $FLOWS; do
  D="$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/reference/work_${FAMILY}${TAG}_flow$F")"
  mkdir -p "$D"
  # Βήμα 3: preprocessing
  gcc -E -P $SHAPE $EXTRA -DFLOW=$F "$INPUT" -o "$D/input.c" || exit 1
  (
    cd "$D" || exit 1
    # Βήμα 4: identity probes
    rm -f tile.sizes
    "$PLUTO" input.c $FLAGS -o tiled_probe.c > tiled_probe.log 2>&1
    yes 8 | head -12 > tile.sizes
    "$PLUTO" input.c $FLAGS -o tiled_probe_t8.c > tiled_probe_t8.log 2>&1
    rm -f tile.sizes

    echo "===================== $FAMILY$TAG FLOW $F  ($SHAPE $EXTRA)"
    # Βήμα 5: τα πραγματικά bands
    grep -E -A1 'T\(S[0-9]+\)' tiled_probe.log | head -4
    grep -E -A2 'Outermost tilable bands' tiled_probe.log | head -4
    grep -E -A2 'After tiling' tiled_probe.log | head -3
    # Αριθμητικός έλεγχος: και τα τρία πρέπει να τυπώνουν το ίδιο checksum
    ref="$(checksum input.c)"
    echo "input.c          $ref"
    for f in tiled_probe tiled_probe_t8; do
      if [ -s "$f.c" ]; then
        got="$(checksum "$f.c")"
        [ "$got" = "$ref" ] && ok="OK" || ok="ΔΙΑΦΟΡΑ!"
        printf '%-16s %s  %s\n' "$f.c" "$got" "$ok"
      else
        printf '%-16s %s\n' "$f.c" "δεν παράχθηκε (δες $f.log)"
      fi
    done
  )
done
