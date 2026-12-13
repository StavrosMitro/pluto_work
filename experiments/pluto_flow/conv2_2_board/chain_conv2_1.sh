#!/bin/sh
# 2026-12-04: conv2_1 pluto_flow board sweep with the same steps, limits, bitstreams, harness and build flags as conv2_2
# (../pluto_flow_conv2_2_prepacked_20261203/scripts/chain_prepacked.sh + chain_prepacked_resume.sh). fwd_fused_conv_relu/NHWC
# is not run (user). Reductions: simple (checked) and then only *_grouped_sp (user, 22:08 UTC), timeout 35 s (user, ~22:25 UTC; a us=1 TIMEOUT is run once more with 75 s) (user, 21:55 UTC; grouped us>=2 variants hang). The binaries and the Spike
# top-10 of dWeights_pluto_order/NCHW are made first (kept if already there); the board steps start only after the conv2_2
# chain has ended with "chain done". Steps stop the chain on failure.
cd ~/pluto_work_runs/pluto_flow_conv2_1_20261204 || exit 1
S=36487.pts-2.coroni
RED=dWeights_reduction_NCHW,dWeights_reduction_flat
FUSED=fwd_fused_conv_relu/NHWC
CELLS10=fwd/NCHW,fwd/FLAT,fwd/NHWC,dInput/NCHW,dInput/FLAT,dInput/NHWC,dWeights_pluto_order/NCHW,dWeights_pluto_order/NHWC,$RED
log() { echo "$(date -u +%FT%TZ) $*" >> chain_conv2_1.log; }
log "start"
[ -f out/tasks.json ] || python3 scripts/build.py --layer conv2_1 --src src --out out --stage fpga --cells $CELLS10 --jobs 15 > build_fpga.log 2>&1 || { log "build failed"; exit 1; }
if [ ! -f dw_nchw_top10/tasks.json ]; then
  python3 scripts/spike_all.py --cells dWeights_pluto_order/NCHW --out out_spike_dw_nchw --jobs 15 --top 10 --top-cell dWeights_pluto_order/NCHW > spike_dw_nchw.log 2>&1 || { log "spike_all failed"; exit 1; }
  mkdir -p dw_nchw_top10 && cp out_spike_dw_nchw/top10_tasks.json dw_nchw_top10/tasks.json || { log "no top-10"; exit 1; }
fi
log "binaries and top-10 ready; waiting for the conv2_2 chain"
while pgrep -f "^sh scripts/chain_prepacked" > /dev/null; do sleep 60; done
grep -q "chain done" ../pluto_flow_conv2_2_prepacked_20261203/chain_prepacked.log || { log "conv2_2 chain ended without chain done; conv2_1 board steps not started"; exit 1; }
W="python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --session $S --execute"
step() { l=$1; shift; $W "$@" > $l 2>&1; rc=$?; echo "exit $rc" >> $l; [ $rc -eq 0 ] || { log "chain stopped at $l"; exit 1; }; }
log "board steps start"
step sweep_main.log --build out --exclude-cells dWeights_pluto_order/NCHW,$RED,$FUSED --timeout 30
step sweep_dw_nchw_top10.log --build dw_nchw_top10 --timeout 300
step sweep_reduction_simple.log --build out --cells $RED --variants simple --timeout 300
step sweep_reduction_grouped_sp35.log --build red_grouped_sp --timeout 35
python3 scripts/move_short_timeouts.py --build red_grouped_sp --runs runs --dest runs/timeout35s_20261204 --below 75 > move_short_timeouts.log 2>&1 || { log "move_short_timeouts failed"; exit 1; }
step sweep_reduction_grouped_sp_rerun75.log --build red_grouped_sp --timeout 75
log "chain done"
