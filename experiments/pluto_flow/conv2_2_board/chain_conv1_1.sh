#!/bin/sh
# 2026-12-05: conv1_1 pluto_flow board sweep with the same steps, limits, bitstreams, harness and build flags as conv2_2,
# conv2_1 and conv1_2 (chain_conv1_2.sh). conv1_1 has no dInput cells (first layer). The planar sc/sp kernels use two
# slides as in the other layers (user, 2026-12-05). fwd_fused_conv_relu/NHWC is left out everywhere, also from the Spike
# sample (user). Reductions: simple (checked), then only *_grouped_sp with 35 s; a us=1 TIMEOUT is run once more with 75 s.
# The build and the Spike checks start once the conv1_2 chain has reached its board steps (15 cores, one build at a
# time); the board steps start only after the conv1_2 chain has ended with "chain done". Steps stop the chain on failure.
cd ~/pluto_work_runs/pluto_flow_conv1_1_20261205 || exit 1
C12=../pluto_flow_conv1_2_20261205/chain_conv1_2.log
S=36487.pts-2.coroni
RED=dWeights_reduction_NCHW,dWeights_reduction_flat
FUSED=fwd_fused_conv_relu/NHWC
CELLS8=fwd/NCHW,fwd/FLAT,fwd/NHWC,dWeights_pluto_order/NCHW,dWeights_pluto_order/NHWC,$RED
log() { echo "$(date -u +%FT%TZ) $*" >> chain_conv1_1.log; }
log "start; waiting for the conv1_2 chain to reach its board steps"
while ! grep -q "board steps start" $C12 && pgrep -f "^sh scripts/chain_conv1_2" > /dev/null; do sleep 60; done
[ -f out/tasks.json ] || python3 scripts/build.py --layer conv1_1 --src src --out out --stage fpga --cells $CELLS8 --jobs 15 > build_fpga.log 2>&1 || { log "build failed"; exit 1; }
log "binaries ready"
if [ ! -f out/spike_sample.json ]; then
  python3 scripts/build.py --layer conv1_1 --src src --out out --stage spike --sample 0.03 --cells $CELLS8 --jobs 15 > spike_sample.log 2>&1 || { log "spike sample failed to run"; exit 1; }
fi
python3 -c "
import json, sys
r = json.load(open('out/spike_sample.json')); ok = sum(1 for x in r if x['check'] and x['bad'] == '0')
print('spike sample: %d/%d PASS' % (ok, len(r))); sys.exit(0 if ok == len(r) else 1)" >> chain_conv1_1.log 2>&1 || { log "spike sample not all PASS; board steps not started"; exit 1; }
if [ ! -f dw_nchw_top10/tasks.json ]; then
  python3 scripts/spike_all.py --cells dWeights_pluto_order/NCHW --out out_spike_dw_nchw --jobs 15 --top 10 --top-cell dWeights_pluto_order/NCHW > spike_dw_nchw.log 2>&1 || { log "spike_all failed"; exit 1; }
  mkdir -p dw_nchw_top10 && cp out_spike_dw_nchw/top10_tasks.json dw_nchw_top10/tasks.json || { log "no top-10"; exit 1; }
fi
if [ ! -f red_grouped_sp/tasks.json ]; then
  mkdir -p red_grouped_sp && python3 -c "
import json
t = [x for x in json.load(open('out/tasks.json')) if x['cell'] in ('dWeights_reduction_NCHW', 'dWeights_reduction_flat') and x['variant'].endswith('_grouped_sp')]
json.dump(t, open('red_grouped_sp/tasks.json', 'w'), indent=1); print('grouped_sp tasks', len(t))" >> chain_conv1_1.log 2>&1 || { log "no grouped_sp tasks"; exit 1; }
fi
log "binaries, Spike sample and top-10 ready; waiting for the conv1_2 chain"
while pgrep -f "^sh scripts/chain_conv1_2" > /dev/null; do sleep 60; done
grep -q "chain done" $C12 || { log "conv1_2 chain ended without chain done; conv1_1 board steps not started"; exit 1; }
while pgrep -f "worker_coroni.py" > /dev/null; do sleep 60; done
W="python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --session $S --execute"
step() { l=$1; shift; $W "$@" > $l 2>&1; rc=$?; echo "exit $rc" >> $l; [ $rc -eq 0 ] || { log "chain stopped at $l"; exit 1; }; }
log "board steps start"
step sweep_main.log --build out --exclude-cells dWeights_pluto_order/NCHW,$RED,$FUSED --timeout 30
step sweep_dw_nchw_top10.log --build dw_nchw_top10 --timeout 300
step sweep_reduction_simple.log --build out --cells $RED --variants simple --timeout 300
step sweep_reduction_grouped_sp35.log --build red_grouped_sp --timeout 35
python3 scripts/move_short_timeouts.py --build red_grouped_sp --runs runs --dest runs/timeout35s_20261205 --below 75 > move_short_timeouts.log 2>&1 || { log "move_short_timeouts failed"; exit 1; }
step sweep_reduction_grouped_sp_rerun75.log --build red_grouped_sp --timeout 75
log "chain done"
