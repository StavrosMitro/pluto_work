#!/bin/bash
S=$1; out=$S/results.tsv; : > $out
for id in "" --identity; do for t in --tile --notile; do for it in --intratileopt --nointratileopt; do
for pv in --prevector --noprevector; do for par in --noparallel --parallel; do for dt in --nodiamond-tile --diamond-tile; do
 name=$(echo "x$id$t$it$pv$par$dt" | tr -d '-'); d=$S/runs/$name; mkdir -p $d; cp $S/src.c $d/input.c
 ( cd $d; ulimit -v 2097152; ulimit -c 0; timeout 60 ~/pluto/polycc input.c --pet --nounrolljam $id $t $it $pv $par $dt -o out.c > log 2>&1; echo $? > rc )
 sched=$(grep -m1 '^T(S1)' $d/log | sed 's/T(S1): //'); skew=$(echo "$sched" | grep -qE '[0-9][a-z]|[a-z]\+[a-z0-9]' && echo SKEW || echo none)
 printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "${id:-free}" $t $it $pv $par $dt "$(cat $d/rc)" $skew "$sched" >> $out
done; done; done; done; done; done
