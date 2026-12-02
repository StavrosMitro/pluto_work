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

# Pluto's own schedule (no --identity, no tiling) for every FLOW of the NCHWc
# input (B = 8, 16) and of the classic NCHW input, to see whether the order
# written in the input changes what Pluto chooses. 2 runs at a time, 2 GB each.
set -u
HERE="$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/out_of_plan/C1_sched_flows"
one() { # $1 = name, $2 = source file, $3 = gcc flags
  d="$(ws_path "$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/fwd/NCHWc/out_of_plan/C1_sched_flows/$1")"; mkdir -p "$d"; cd "$d" || exit 1
  gcc -E -P $3 "$2" -o input.c
  echo "~/pluto/polycc input.c --pet --noparallel --notile --nounrolljam --debug -o out.c > out.log 2>&1" > command.txt
  ( ulimit -v 2000000; timeout 600 ~/pluto/polycc input.c --pet --noparallel --notile --nounrolljam --debug -o out.c > out.log 2>&1 )
  rc=$?
  gcc -w input.c -o i.bin; gcc -w out.c -o o.bin 2>/dev/null
  printf '%s\t%s\t%s\t%s\t%s\n' "$1" "$rc" "$(grep '^T(S1)' out.log | head -1 | sed 's/^T(S1): //')" \
    "$(grep '^T(S1)' out.log | tail -1 | sed 's/^T(S1): //')" "$(./i.bin) / $( [ -x o.bin ] && ./o.bin)"
  rm -f i.bin o.bin .srcfilename .outfilename .regtile
}
export -f one; export HERE
C=$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared
{
  for b in 8 16; do for f in 0 1 2 3; do
    echo "nchwc_b${b}_flow$f|$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/reference/pluto_conv_nchwc_input.c|-DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DB=$b -DFLOW=$f"; done; done
  for f in 0 1 2 3; do
    echo "nchw_flow$f|$WORKSPACE/conv/pluto_unroll_flow/minivggnet/_shared/reference/pluto_conv_nchw_input.c|-DN=1 -DC=32 -DK=32 -DP=32 -DQ=32 -DFLOW=$f"; done
} | xargs -P 2 -I{} bash -c 'IFS="|" read -r n s f <<< "{}"; one "$n" "$s" "$f"' | sort > "$WORKSPACE/results/pluto_unroll_flow/conv/nchwc/out_of_plan/C1_sched_flows/results.tsv"
cut -f1,2,4,5 "$WORKSPACE/results/pluto_unroll_flow/conv/nchwc/out_of_plan/C1_sched_flows/results.tsv" | column -t -s $'\t'
