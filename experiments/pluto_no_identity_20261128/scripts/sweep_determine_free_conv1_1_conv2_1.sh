#!/bin/bash
# Free scheduling (no --identity) + --determine-tile-size on all fwd/dInput kernels, one run at a time.
S=$1; out=$S/results.tsv; : > $out
BASE="--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --nounrolljam --debug"
one(){ k=$1; name=$2; shift 2; d=$S/runs/$k/$name; mkdir -p $d; cp $S/src/$k.c $d/input.c
 ( cd $d; ulimit -v 2097152; ulimit -c 0; timeout 60 ~/pluto/polycc input.c $BASE "$@" -o out.c > log 2>&1; echo $? > rc )
 sched=$(grep -m1 '^T(S1)' $d/log | sed 's/T(S1): //'); bw=$(grep -A1 'Outermost tilable' $d/log | sed -n 2p | grep -o 't[0-9]*' | wc -l)
 maxd=$(grep -o 'Dimensional reuse of dimension [0-9]*:' $d/log | grep -o '[0-9]*' | sort -n | tail -1)
 oob=no; [ -n "$maxd" ] && [ "$maxd" -ge "$bw" ] && oob=YES
 err=$(grep -m1 -oE 'corrupted[^\n]*|double free[^\n]*|free\(\)[^\n]*|Assertion[^\n]*|Segmentation fault|Aborted' $d/log | head -c 90)
 printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$k" "$name" "$(cat $d/rc)" "$bw" "$oob" "$err" "$sched" >> $out; }
for src in $S/src/*.c; do k=$(basename $src .c)
 for it in --intratileopt --nointratileopt; do for pv in --prevector --noprevector; do for par in --noparallel --parallel; do for dt in --nodiamond-tile --diamond-tile; do
  one $k "$(echo "x$it$pv$par$dt" | tr -d '-')" $it $pv $par $dt; done; done; done; done
 for extra in --lastwriter; do
  one $k "extra$(echo $extra | tr -d '=-')" --intratileopt --prevector --noparallel --nodiamond-tile $extra; done
done
echo DONE > $S/DONE
