#!/usr/bin/env bash
# Step 2: the tile sweep, as done for the stream convolution
# (work_stream_tiles.O5vrpS): one folder per element type, VLEN and LMUL,
# Pluto's own schedule, tile of the vector loop (oi) = VLMAX.
#
#   ./step2_tiles.sh      -> step2_tiles/fp{16,32}_v{VLEN}_m{LMUL}/{input.c,tile.sizes,out.c,out.log}
#                            step2_tiles/results.tsv
#
# tile.sizes follows Pluto's band k, oj, oi, c, 2c+r, 6c+2r+s:
#   1  1  VLMAX  32  65  193
set -u
HERE="$(cd "$(dirname "$0")" && pwd)"
D="$HERE/step2_tiles"
mkdir -p "$D"
gcc -E -P -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32 "$HERE/conv_nchw.c" -o "$D/input.c"
gcc -w "$D/input.c" -o "$D/ref.bin" && "$D/ref.bin" > "$D/ref.txt"
REF="$(cat "$D/ref.txt")"
printf 'target\tVLEN\tLMUL\tVLMAX\ttile.sizes\tpluto\tchecksum\tschedule\n' > "$D/results.tsv"
for sew in 32 16; do
  for vlen in 256 512 1024 2048 4096 8192; do
    for lmul in 1 2 4 8; do
      vlmax=$((vlen / sew * lmul))
      f="$D/fp${sew}_v${vlen}_m${lmul}"
      mkdir -p "$f"
      cp "$D/input.c" "$f/input.c"
      printf '1\n1\n%d\n32\n65\n193\n' "$vlmax" > "$f/tile.sizes"
      (
        cd "$f" || exit 1
        ulimit -v 3000000
        timeout 300 ~/pluto/polycc input.c --pet --noparallel --nounrolljam --debug -o out.c > out.log 2>&1
      )
      rc=$?
      sum="-"
      if [ "$rc" = 0 ] && gcc -w "$f/out.c" -o "$f/out.bin" 2> "$f/build.log"; then
        got="$("$f/out.bin")"
        [ "$got" = "$REF" ] && sum="matches" || sum="$got"
      fi
      sched="$(grep -E '^T\(S2\)' "$f/out.log" | tail -1 | sed 's/^T(S2): //')"
      printf 'fp%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$sew" "$vlen" "$lmul" "$vlmax" \
        "$(tr '\n' ' ' < "$f/tile.sizes" | sed 's/ $//')" "$rc" "$sum" "$sched" >> "$D/results.tsv"
    done
  done
done
column -t -s $'\t' "$D/results.tsv"
