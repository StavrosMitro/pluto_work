#!/bin/sh
# 2026-12-05: conv1_2 pluto_flow board sweep with the same steps, limits, bitstreams, harness and build flags as conv2_2
# and conv2_1 (chain_conv2_1.sh). The planar sc/sp kernels use two slides as in conv2_x (user, 2026-12-05).
# fwd_fused_conv_relu/NHWC is left out everywhere, also from the Spike sample (user: fused is of no interest). Reductions: simple (checked),
# then only *_grouped_sp with 35 s; a us=1 TIMEOUT is run once more with 75 s.
# Before the board: binaries, the 3% Spike sample (same seed and rule; every sampled run must pass, else the chain stops),
# the Spike top-10 of dWeights_pluto_order/NCHW and the grouped_sp task list. Steps stop the chain on failure.
cd ~/pluto_work_runs/pluto_flow_conv1_2_20261205 || exit 1
S=36487.pts-2.coroni
RED=dWeights_reduction_NCHW,dWeights_reduction_flat
FUSED=fwd_fused_conv_relu/NHWC
CELLS10=fwd/NCHW,fwd/FLAT,fwd/NHWC,dInput/NCHW,dInput/FLAT,dInput/NHWC,dWeights_pluto_order/NCHW,dWeights_pluto_order/NHWC,$RED
log() { echo "$(date -u +%FT%TZ) $*" >> chain_conv1_2.log; }
log "start"
# a build started by an earlier copy of this chain (19:55 UTC) may still run: wait for it, its caches are reused
while pgrep -f "scripts/build.py --layer conv1_2" > /dev/null; do sleep 30; done
[ -f out/tasks.json ] || python3 scripts/build.py --layer conv1_2 --src src --out out --stage fpga --cells $CELLS10 --jobs 15 > build_fpga.log 2>&1 || { log "build failed"; exit 1; }
log "binaries ready"
if [ ! -f out/spike_sample.json ]; then
  python3 scripts/build.py --layer conv1_2 --src src --out out --stage spike --sample 0.03 --cells $CELLS10 --jobs 15 > spike_sample.log 2>&1 || { log "spike sample failed to run"; exit 1; }
fi
python3 -c "
import json, sys
r = json.load(open('out/spike_sample.json')); ok = sum(1 for x in r if x['check'] and x['bad'] == '0')
print('spike sample: %d/%d PASS' % (ok, len(r))); sys.exit(0 if ok == len(r) else 1)" >> chain_conv1_2.log 2>&1 || { log "spike sample not all PASS; board steps not started"; exit 1; }
if [ ! -f dw_nchw_top10/tasks.json ]; then
  python3 scripts/spike_all.py --cells dWeights_pluto_order/NCHW --out out_spike_dw_nchw --jobs 15 --top 10 --top-cell dWeights_pluto_order/NCHW > spike_dw_nchw.log 2>&1 || { log "spike_all failed"; exit 1; }
  mkdir -p dw_nchw_top10 && cp out_spike_dw_nchw/top10_tasks.json dw_nchw_top10/tasks.json || { log "no top-10"; exit 1; }
fi
if [ ! -f red_grouped_sp/tasks.json ]; then
  mkdir -p red_grouped_sp && python3 -c "
import json
t = [x for x in json.load(open('out/tasks.json')) if x['cell'] in ('dWeights_reduction_NCHW', 'dWeights_reduction_flat') and x['variant'].endswith('_grouped_sp')]
json.dump(t, open('red_grouped_sp/tasks.json', 'w'), indent=1); print('grouped_sp tasks', len(t))" >> chain_conv1_2.log 2>&1 || { log "no grouped_sp tasks"; exit 1; }
fi
log "binaries, Spike sample and top-10 ready; waiting for a free board"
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
