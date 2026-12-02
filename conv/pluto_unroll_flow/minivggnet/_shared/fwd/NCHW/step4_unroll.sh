#!/usr/bin/env bash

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

# Step 4: unroll-and-jam on the tile sweep, as done for the stream convolution
# (PLUTO_COMMANDS.md, runs 3 and 4): in every step2_tiles/<folder>, with the
# folder's own input.c and tile.sizes,
#
#   out_unrolled.c       no --ufactor (Pluto's default factor, 8)
#   out_unrolled_uN.c    --ufactor=N, N = 2, 3, 4, 8
#
# Each run goes in a scratch copy of the folder (Pluto writes hidden files
# where it runs); only out_unrolled*.{c,log} are copied back.
set -u
HERE="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW"
D="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/step2_tiles"
SCRATCH="${SCRATCH:-$(mktemp -d)}"

one() { # $1 = folder, $2 = factor or "default"
  f="$1"; u="$2"
  if [ "$u" = default ]; then out=out_unrolled; flag=""; else out=out_unrolled_u$u; flag="--ufactor=$u"; fi
  w="$SCRATCH/$(basename "$f")_$u"
  mkdir -p "$w"
  cp "$f/input.c" "$f/tile.sizes" "$w/"
  (
    cd "$w" || exit 1
    ulimit -v 3000000
    # shellcheck disable=SC2086
    timeout 600 ~/pluto/polycc input.c --pet --noparallel $flag --debug -o "$out.c" > "$out.log" 2>&1
  )
  cp "$w/$out.c" "$w/$out.log" "$f/" 2>/dev/null
  rm -rf "$w"
}
export -f one
export SCRATCH

for f in "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/step2_tiles/"fp*_v*_m*; do
  for u in default 2 3 4 8; do
    echo "$f $u"
  done
done | xargs -P 2 -n 2 bash -c 'one "$0" "$1"'
rmdir "$SCRATCH" 2>/dev/null
echo done
