#!/bin/bash
# No --identity. Same 17 combinations as the conv1_1/conv2_1 sweep. One Pluto run at a time, 2 GiB limit, no core dumps.
S=$1; out=$S/results.tsv; : > $out
BASE="--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --nounrolljam --debug"
one(){ k=$1; name=$2; shift 2; d=$S/runs/$k/$name; mkdir -p $d; cp $S/src/$k.c $d/input.c
 echo "$BASE $*" > $d/flags.txt
 ( cd $d; ulimit -v 2097152; ulimit -c 0; timeout 120 stdbuf -oL ~/pluto/polycc input.c $BASE "$@" -o out.c > log 2>&1; echo $? > rc )
 sched=$(grep -m1 '^T(S1)' $d/log | sed 's/T(S1): //')
 bw=$(grep -A1 'Outermost tilable' $d/log | sed -n 2p | sed 's/).*//' | grep -oE 't[0-9]+' | wc -l)
 maxd=$(grep -oE 'Dimensional reuse of dimension [0-9]+:' $d/log | grep -oE '[0-9]+' | sort -n | tail -1)
 oob=no; [ -n "$maxd" ] && [ "$maxd" -ge "$bw" ] && oob=YES
 err=$(grep -m1 -oE 'corrupted size vs. prev_size|double free or corruption[^ ]*|free\(\): invalid next size \(fast\)|Assertion.*|Segmentation fault' $d/log)
 tiled=$(grep -A1 'After tiling' $d/log | grep -m1 'T(S1)' | sed 's/T(S1): //')
 printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$k" "$name" "$(cat $d/rc)" "$bw" "$oob" "$err" "$sched" "$tiled" >> $out; }
for src in $S/src/*.c; do k=$(basename $src .c)
 for it in --intratileopt --nointratileopt; do for pv in --prevector --noprevector; do for par in --noparallel --parallel; do for dt in --nodiamond-tile --diamond-tile; do
  one $k "x$(echo "$it$pv$par$dt" | tr -d '-')" $it $pv $par $dt; done; done; done; done
 one $k xlastwriter --intratileopt --prevector --noparallel --nodiamond-tile --lastwriter
done
echo DONE > $S/DONE
