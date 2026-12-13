#!/bin/sh
# 2026-12-08 (user): resume of chain_newbits.sh and chain_fc.sh after the "not started" runs. On the noprobes_20261202
# bitstreams the CVA6 stopped starting binaries for hours, each time from the first dWeights_pluto_order/NCHW run on
# L4_V4096, through PL reprogramming, until a PS reboot. Changes, all approved by the user:
# - the not-started results of conv2_2 / conv2_1 were moved to runs/not_started_20261208 (archive_not_started.py) and run
#   again here (the worker skips tasks that have a status.json); TIMEOUTs of kernels that started stay;
# - the worker now reboots the PS and runs a not-started task once more (worker_coroni.py, 2026-12-08);
# - dWeights_pluto_order/NCHW on L4_V4096 runs last, after the FC sweep, so that it cannot spoil the other runs.
# Steps, timeouts and the 35 s -> 75 s rule are those of chain_newbits.sh; FC as chain_fc.sh (its binaries and Spike
# sample are ready in ../pluto_flow_fc_20261207).
cd ~/pluto_work_runs/pluto_flow_newbits_20261207 || exit 1
S=36487.pts-2.coroni
RED=dWeights_reduction_NCHW,dWeights_reduction_flat
FCR=../pluto_flow_fc_20261207
log() { echo "$(date -u +%FT%TZ) $*" >> chain_newbits.log; }
step() { d=$1; l=$2; t=$3; shift 3; (cd $d && python3 ../scripts/worker_coroni.py --runs runs --tags $t --session $S --execute "$@") > $d/$l 2>&1; rc=$?; echo "exit $rc" >> $d/$l; [ $rc -eq 0 ] || { log "chain stopped at $d/$l"; exit 1; }; }
log "resume start (chain_resume_20261208.sh)"
while pgrep -f "worker_coroni.py" > /dev/null; do sleep 30; done
for L in conv2_2 conv2_1 conv1_2 conv1_1; do
  step $L sweep_main_r.log L2_V2048,L4_V4096 --build out --exclude-cells dWeights_pluto_order/NCHW,$RED --timeout 30
  step $L sweep_dw_nchw_L2_V2048.log L2_V2048 --build out --cells dWeights_pluto_order/NCHW --timeout 300
  step $L sweep_reduction_simple_r.log L2_V2048,L4_V4096 --build out --cells $RED --variants simple --timeout 300
  step $L sweep_reduction_grouped_sp35_r.log L2_V2048,L4_V4096 --build red_grouped_sp --timeout 35
  (cd $L && python3 ../scripts/move_short_timeouts.py --build red_grouped_sp --runs runs --dest runs/timeout35s_20261208 --below 75) >> $L/move_short_timeouts.log 2>&1 || { log "move_short_timeouts $L failed"; exit 1; }
  step $L sweep_reduction_grouped_sp_rerun75_r.log L2_V2048,L4_V4096 --build red_grouped_sp --timeout 75
  log "$L done (dWeights_pluto_order/NCHW on L4_V4096 comes last)"
done
step operators sweep_operators.log L2_V2048,L4_V4096 --build out --timeout 30
log "operators done"
(cd $FCR && python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096,L2_V2048,L4_V4096 --session $S --execute \
  --build out --timeout 120) > $FCR/sweep_fc.log 2>&1
rc=$?; echo "exit $rc" >> $FCR/sweep_fc.log
[ $rc -eq 0 ] || { log "chain stopped at $FCR/sweep_fc.log"; exit 1; }
echo "$(date -u +%FT%TZ) chain done (board steps run by ../pluto_flow_newbits_20261207/scripts/chain_resume_20261208.sh)" >> $FCR/chain_fc.log
log "fc done"
for L in conv2_2 conv2_1 conv1_2 conv1_1; do
  step $L sweep_dw_nchw_L4_V4096.log L4_V4096 --build out --cells dWeights_pluto_order/NCHW --timeout 300
done
log "chain done"
