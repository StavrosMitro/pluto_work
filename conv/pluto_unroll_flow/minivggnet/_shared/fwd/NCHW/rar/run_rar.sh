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

# --rar on the classic NCHW convolution: Pluto's loop order with and without
# --rar, per layer shape, untiled. Without --pet (with --pet, --rar is ignored).
# One folder per (shape, rar|norar); at most 2 runs at a time, 2 GB each.
set -u
HERE="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/rar"
one() { # $1 = tag, $2 = shape flags, $3 = rar|norar
  d="$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/rar/$1_$3")"; mkdir -p "$d"; cd "$d" || exit 1
  gcc -E -P $2 "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHW/conv_nchw.c" -o input.c
  flag=""; [ "$3" = rar ] && flag="--rar"
  echo "~/pluto/polycc input.c --noparallel --notile --nounrolljam $flag --debug -o out.c > out.log 2>&1" > command.txt
  ( ulimit -v 2000000; timeout 600 ~/pluto/polycc input.c --noparallel --notile --nounrolljam $flag --debug -o out.c > out.log 2>&1 )
  rc=$?
  gcc -w input.c -o in.bin && gcc -w out.c -o out.bin 2>/dev/null
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$1" "$3" "$rc" "$(grep -m1 'Number of deps' out.log | grep -o '[0-9]*$')" \
    "$(grep '^T(S2)' out.log | tail -1 | sed 's/^T(S2): //')" "$(./in.bin)" "$( [ -x out.bin ] && ./out.bin)"
  rm -f .srcfilename .outfilename .regtile in.bin out.bin
}
export -f one; export HERE
printf 'shape\trar\trc\tdeps\tschedule_S2\tchecksum_in\tchecksum_out\n' > "$WORKSPACE/results/pluto_unroll_flow/conv/nchw/rar/results.tsv"
while read -r tag shape; do
  for m in norar rar; do echo "$tag|$shape|$m"; done
done <<'LIST' | xargs -P 2 -I{} bash -c 'IFS="|" read -r t s m <<< "{}"; one "$t" "$s" "$m"' >> "$WORKSPACE/results/pluto_unroll_flow/conv/nchw/rar/results.tsv"
pilot -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32
K64_C32_P32 -DB=1 -DC=32 -DK=64 -DP=32 -DQ=32
K32_C64_P32 -DB=1 -DC=64 -DK=32 -DP=32 -DQ=32
K64_C8_P8 -DB=1 -DC=8 -DK=64 -DP=8 -DQ=8
K64_C8_P4 -DB=1 -DC=8 -DK=64 -DP=4 -DQ=4
K128_C16_P4 -DB=1 -DC=16 -DK=128 -DP=4 -DQ=4
K16_C64_P56 -DB=1 -DC=64 -DK=16 -DP=56 -DQ=56
LIST
column -t -s $'\t' "$WORKSPACE/results/pluto_unroll_flow/conv/nchw/rar/results.tsv"
