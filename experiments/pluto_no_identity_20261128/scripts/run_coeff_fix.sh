#!/bin/bash
# --determine-tile-size without --identity, one flag combo, varying --coeff-bound. Sequential, 2 GiB, no cores.
S=$1; SP=$2; out=$S/results.tsv; : > $out
FL="--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --nounrolljam --debug --intratileopt --prevector --noparallel --nodiamond-tile"
one(){ k=$1; src=$2; cb=$3; d=$S/runs/$k/cb$cb; mkdir -p $d; cp $src $d/input.c; X=; [ "$cb" != default ] && X=--coeff-bound=$cb
 echo "$FL $X" > $d/flags.txt
 ( cd $d; ulimit -v 2097152; ulimit -c 0; timeout 120 stdbuf -oL ~/pluto/polycc input.c $FL $X -o out.c > log 2>&1; echo $? > rc )
 bw=$(grep -A1 'Outermost tilable' $d/log | sed -n 2p | sed 's/).*//' | grep -oE 't[0-9]+' | wc -l)
 err=$(grep -m1 -oE 'corrupted size vs. prev_size|double free or corruption[^ ]*|free\(\): invalid next size \(fast\)|Assertion.*' $d/log)
 printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\n' "$k" "$cb" "$(cat $d/rc)" "$bw" "$err" "$(grep -m1 '^T(S1)' $d/log | sed 's/T(S1): //')" "$(grep -A1 'After tiling' $d/log | grep -m1 'T(S1)' | sed 's/T(S1): //')" >> $out; }
declare -A NEED=([conv1_1_dInput_NHWC]=93 [conv2_1_fwd_NHWC]=93 [conv2_1_dInput_NHWC]=189 [conv1_2_fwd_NHWC]=93 [conv1_2_dInput_NHWC]=93 \
 [conv2_2_fwd_NHWC]=189 [conv2_2_dInput_NHWC]=189 [conv1_1_dWeights_NCHW]=992 [conv1_1_dWeights_NHWC]=992 [conv1_1_dWeights_FLAT]=1087 \
 [conv2_1_dWeights_NCHW]=240 [conv2_1_dWeights_NHWC]=240 [conv2_1_dWeights_FLAT]=287)
for k in $(printf '%s\n' "${!NEED[@]}" | sort); do n=${NEED[$k]}; for cb in default $((n-1)) $n 2048; do one $k $S/src/$k.c $cb; done; done
# side effects on kernels that already worked: same combo, --coeff-bound=2048, compare with the sweep's out.c
for pair in determine_free:conv1_1 determine_free:conv2_1 determine_free_12_22:conv1_2 determine_free_12_22:conv2_2; do sw=${pair%%:*}; L=${pair##*:}
 for op in fwd dInput; do for lay in NCHW FLAT NHWC; do k=${L}_${op}_$lay; ref=$SP/$sw/runs/$k/xintratileoptprevectornoparallelnodiamondtile
  [ "$(cat $ref/rc)" = 0 ] || continue; one OK_$k $SP/$sw/src/$k.c 2048
  cmp -s $ref/out.c $S/runs/OK_$k/cb2048/out.c && echo "OK_$k same_out" >> $S/side.txt || echo "OK_$k CHANGED" >> $S/side.txt; done; done; done
for k in conv1_2_dInput_NHWC_repo conv2_2_dInput_NHWC_repo; do ref=$SP/determine_free_repo_nhwc/runs/$k/xintratileoptprevectornoparallelnodiamondtile; one OK_$k $SP/determine_free_repo_nhwc/src/$k.c 2048
 cmp -s $ref/out.c $S/runs/OK_$k/cb2048/out.c && echo "OK_$k same_out" >> $S/side.txt || echo "OK_$k CHANGED" >> $S/side.txt; done
