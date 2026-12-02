#!/bin/bash
# Sequential flag sweep on all conv2_1 kernels; detects skew in Pluto's step-1 schedule.
S=$1; R=/home/stavros/pluto_work/conv/tilemind_flow/minivggnet/conv2_1; out=$S/results.tsv; : > $out
one(){ # kernel name flags...
 k=$1; name=$2; shift 2; d=$S/runs/$k/$name; mkdir -p $d; cp $S/src/$k.c $d/input.c
 ( cd $d; ulimit -v 2097152; ulimit -c 0; timeout 60 ~/pluto/polycc input.c --pet --nounrolljam --debug "$@" -o out.c > log 2>&1; echo $? > rc )
 sched=$(grep -m1 '^T(S1)' $d/log | sed 's/T(S1): //'); band=$(grep -A1 'Outermost tilable' $d/log | tail -1 | grep -o 't[0-9]*' | wc -l)
 skew=$(echo "$sched" | grep -qE '[0-9][a-z]|[a-z]\+[a-z0-9]' && echo SKEW || echo none)
 printf '%s\t%s\t%s\t%s\t%s\t%s\n' "$k" "$name" "$(cat $d/rc)" "$skew" "$band" "$sched" >> $out; }
mkdir -p $S/src
for op in fwd dInput dWeights; do for lay in NCHW FLAT NHWC; do k=${op}_$lay; cp $R/$op/$lay/history/tilemind/n32_fp32/flow/probe/input.c $S/src/$k.c
 for id in "" --identity; do for t in --tile --notile; do for it in --intratileopt --nointratileopt; do
 for pv in --prevector --noprevector; do for par in --noparallel --parallel; do for dt in --nodiamond-tile --diamond-tile; do
  one $k "$(echo "x${id:-free}$t$it$pv$par$dt" | tr -d '-')" $id $t $it $pv $par $dt
 done; done; done; done; done; done
 for extra in --coeff-bound=1 --coeff-bound=2 --maxfuse --nofuse --rar --lastwriter --nodepbound; do
  one $k "extra$(echo $extra | tr -d '=-')" --tile --intratileopt --prevector --noparallel --nodiamond-tile $extra
 done
done; done
echo DONE > $S/DONE
