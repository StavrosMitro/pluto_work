#!/usr/bin/env bash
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
HERE="$(cd "$(dirname "$0")" && pwd)"
D="$HERE/step2_tiles"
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

for f in "$D"/fp*_v*_m*; do
  for u in default 2 3 4 8; do
    echo "$f $u"
  done
done | xargs -P 2 -n 2 bash -c 'one "$0" "$1"'
rmdir "$SCRATCH" 2>/dev/null
echo done
