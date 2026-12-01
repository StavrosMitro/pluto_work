#!/bin/bash
S=/tmp/claude-1000/-home-stavros-pluto-work/fef95c80-8bd1-45ad-9382-8598fff7d50f/scratchpad/asan; BIN=${BIN:-$S/pluto/tool/pluto}; OUT=${OUT:-$S/asan.tsv}; : > $OUT
E=/home/stavros/pluto_work/experiments/pluto_no_identity_20261128
FL="--pet --tile --determine-tile-size --cache-size=2097152 --data-element-size=4 --nounrolljam --debug --intratileopt --prevector --noparallel --nodiamond-tile"
export ASAN_OPTIONS=detect_leaks=0
one(){ local k=$1 src=$2 tag=$3 d; shift 3; d=$S/w/$(basename $BIN)/$k/$tag; rm -rf $d; mkdir -p $d; cp $src $d/input.c
 ( cd $d; systemd-run --user --scope -q -p MemoryMax=2G -p MemorySwapMax=0 timeout 120 $BIN input.c $FL "$@" -o out.c > log 2>&1; echo $? > rc )
 e=$(grep -m1 -oE 'AddressSanitizer: [a-z-]+' $d/log | sed 's/AddressSanitizer: //'); at=$(grep -m1 -E '^ *#0 ' $d/log | grep -oE '[a-z_]+\.(cpp|c):[0-9]+'); reg=$(grep -m1 -oE 'located [0-9]+ bytes (after|before|inside of) [0-9]+-byte region' $d/log)
 idx=$(grep -oE 'Dimensional reuse of dimension [0-9]+:' $d/log | grep -oE '[0-9]+' | sort -n | tail -1); bw=$(grep -A1 'Outermost tilable' $d/log | sed -n 2p | sed 's/).*//' | grep -oE 't[0-9]+' | wc -l)
 printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' $k "$tag" "$(cat $d/rc)" "${e:-none}" "${at:--}" "${reg:--}" $bw "$idx" >> $OUT; }
declare -A NEED=([conv1_1_dInput_NHWC]=93 [conv2_1_fwd_NHWC]=93 [conv2_1_dInput_NHWC]=189 [conv1_2_fwd_NHWC]=93 [conv1_2_dInput_NHWC]=93 [conv2_2_fwd_NHWC]=189 [conv2_2_dInput_NHWC]=189 [conv1_1_dWeights_NCHW]=992 [conv1_1_dWeights_NHWC]=992 [conv1_1_dWeights_FLAT]=1087 [conv2_1_dWeights_NCHW]=240 [conv2_1_dWeights_NHWC]=240 [conv2_1_dWeights_FLAT]=287)
for k in $(printf '%s\n' "${!NEED[@]}" | sort); do n=${NEED[$k]}; one $k $E/inputs/coeff_fix/$k.c default; one $k $E/inputs/coeff_fix/$k.c cb$((n-1)) --coeff-bound=$((n-1)); one $k $E/inputs/coeff_fix/$k.c cb$n --coeff-bound=$n; one $k $E/inputs/coeff_fix/$k.c cb2048 --coeff-bound=2048; done
for p in conv1_1 conv2_1 conv1_2 conv2_2; do for op in fwd dInput; do for lay in NCHW FLAT NHWC; do k=${p}_${op}_$lay; [ -n "${NEED[$k]}" ] && continue
 for src in $E/inputs/conv1_1_conv2_1/$k.c $E/inputs/conv1_2_conv2_2/$k.c; do [ -f $src ] && { one OK_$k $src default; one OK_$k $src cb2048 --coeff-bound=2048; }; done; done; done; done
for k in conv1_2_dInput_NHWC_repo conv2_2_dInput_NHWC_repo; do one OK_$k $E/inputs/repo_nhwc/$k.c default; one OK_$k $E/inputs/repo_nhwc/$k.c cb2048 --coeff-bound=2048; done
for k in conv1_1_fwd_NCHW conv1_1_fwd_NHWC conv2_1_dInput_NHWC conv2_1_fwd_NCHW; do one ID_$k $E/inputs/conv1_1_conv2_1/$k.c identity --identity; one ID_$k $E/inputs/conv1_1_conv2_1/$k.c identity_cb2048 --identity --coeff-bound=2048; done
echo DONE >> $OUT.done
