#!/bin/sh
# 2026-12-07 (user): the two other bitstreams, L2_V2048 and L4_V4096 (LLC 2 MiB, FP32, no-probe builds of 2026-12-02),
# for every measured layer, but not exhaustive: per cell the best 40 of each measured bitstream (L2_V1024, L4_V2048,
# L2_V4096), union, each variant once per new bitstream (newbits_select.py, newbits_prepare.py). The conv binaries are
# rebuilt from each layer's own run root and must have the measured md5; operators reuse the ops sweep's binaries.
# Board steps as in the first sweep: 30 s; dWeights_pluto_order/NCHW (its Spike top 10) 300 s; reductions simple 300 s,
# grouped_sp 35 s and a us=1 TIMEOUT once more with 75 s; operators 30 s. They start after the ops chain's "chain done".
cd ~/pluto_work_runs/pluto_flow_newbits_20261207 || exit 1
S=36487.pts-2.coroni
OPS=../pluto_flow_ops_20261207
RED=dWeights_reduction_NCHW,dWeights_reduction_flat
log() { echo "$(date -u +%FT%TZ) $*" >> chain_newbits.log; }
log "start"
for x in conv2_2:pluto_flow_conv2_2_prepacked_20261203 conv2_1:pluto_flow_conv2_1_20261204 conv1_2:pluto_flow_conv1_2_20261205 conv1_1:pluto_flow_conv1_1_20261205; do
  L=${x%%:*}; O=../${x#*:}
  [ -f $L/red_grouped_sp/tasks.json ] || python3 scripts/newbits_prepare.py --layer $L --old $O --sel scripts/newbits_selection.json > prepare_$L.log 2>&1 || { log "prepare $L failed (prepare_$L.log)"; exit 1; }
  log "$L: $(tail -1 prepare_$L.log)"
done
log "conv binaries ready; waiting for the ops chain"
while pgrep -f "^sh scripts/chain_ops" > /dev/null; do sleep 60; done
grep -q "chain done" $OPS/chain_ops.log || { log "ops chain ended without chain done; board steps not started"; exit 1; }
python3 scripts/newbits_prepare.py --ops $OPS > prepare_operators.log 2>&1 || { log "prepare operators failed"; exit 1; }
log "$(tail -1 prepare_operators.log)"
while pgrep -f "worker_coroni.py" > /dev/null; do sleep 60; done
step() { d=$1; l=$2; shift 2; (cd $d && python3 ../scripts/worker_coroni.py --runs runs --tags L2_V2048,L4_V4096 --session $S --execute "$@") > $d/$l 2>&1; rc=$?; echo "exit $rc" >> $d/$l; [ $rc -eq 0 ] || { log "chain stopped at $d/$l"; exit 1; }; }
log "board steps start"
for L in conv2_2 conv2_1 conv1_2 conv1_1; do
  step $L sweep_main.log --build out --exclude-cells dWeights_pluto_order/NCHW,$RED --timeout 30
  step $L sweep_dw_nchw.log --build out --cells dWeights_pluto_order/NCHW --timeout 300
  step $L sweep_reduction_simple.log --build out --cells $RED --variants simple --timeout 300
  step $L sweep_reduction_grouped_sp35.log --build red_grouped_sp --timeout 35
  (cd $L && python3 ../scripts/move_short_timeouts.py --build red_grouped_sp --runs runs --dest runs/timeout35s_20261207 --below 75) > $L/move_short_timeouts.log 2>&1 || { log "move_short_timeouts $L failed"; exit 1; }
  step $L sweep_reduction_grouped_sp_rerun75.log --build red_grouped_sp --timeout 75
  log "$L done"
done
step operators sweep_operators.log --build out --timeout 30
log "chain done"
