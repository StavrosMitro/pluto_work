#!/bin/sh
# 2026-12-07: pluto_flow minivggnet batchnorm (bn1_bn2, bn3_bn4, bn5) and max pooling (pool1, pool2) board sweep, "fair"
# with respect to the conv layers (user): the same compiler flags, runtime, bitstreams (L2_V1024, L4_V2048, L2_V4096),
# worker, timeout (30 s with the worker's adaptive rule, PL reprogrammed after five consecutive timeouts) and Spike rule
# as chain_conv1_2.sh. One kernel per binary, HOST_EXPECTED + DATASETS=1: the dataset-0 reference is made once per cell
# on Spike and linked as a blob (build_ops.py). The 3% Spike sample (same seed) must pass, else the chain stops.
# Pluto keeps --maxfuse in these cells (user, 2026-12-07; conv uses --nofuse). Batchnorm runs first, then max pooling.
cd ~/pluto_work_runs/pluto_flow_ops_20261207 || exit 1
S=36487.pts-2.coroni
BN=bn1_bn2/bwd/NCHW,bn1_bn2/bwd/NHWC,bn1_bn2/fwd/NCHW,bn1_bn2/fwd/NHWC,bn3_bn4/bwd/NCHW,bn3_bn4/bwd/NHWC,bn3_bn4/fwd/NCHW,bn3_bn4/fwd/NHWC,bn5/bwd/NC,bn5/fwd/NC
POOL=pool1/bwd/NCHW,pool1/bwd/NHWC,pool1/bwd/NHWC_to_NCHW,pool1/fwd/NCHW,pool1/fwd/NCHW_to_NHWC,pool1/fwd/NHWC,pool2/bwd/NCHW,pool2/bwd/NHWC,pool2/bwd/NHWC_to_NCHW,pool2/fwd/NCHW,pool2/fwd/NCHW_to_NHWC,pool2/fwd/NHWC
log() { echo "$(date -u +%FT%TZ) $*" >> chain_ops.log; }
log "start"
[ -f out/tasks.json ] || python3 scripts/build_ops.py --src src --out out --stage fpga --jobs 15 > build_fpga.log 2>&1 || { log "build failed"; exit 1; }
log "binaries ready"
if [ ! -f out/spike_sample.json ]; then
  python3 scripts/build_ops.py --src src --out out --stage spike --sample 0.03 --jobs 15 > spike_sample.log 2>&1 || { log "spike sample failed to run"; exit 1; }
fi
python3 -c "
import json, sys
r = json.load(open('out/spike_sample.json')); ok = sum(1 for x in r if x['check'] and x['bad'] == '0')
print('spike sample: %d/%d PASS' % (ok, len(r))); sys.exit(0 if ok == len(r) else 1)" >> chain_ops.log 2>&1 || { log "spike sample not all PASS; board steps not started"; exit 1; }
log "binaries and Spike sample ready; waiting for a free board"
while pgrep -f "worker_coroni.py" > /dev/null; do sleep 60; done
W="python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --session $S --execute"
step() { l=$1; shift; $W "$@" > $l 2>&1; rc=$?; echo "exit $rc" >> $l; [ $rc -eq 0 ] || { log "chain stopped at $l"; exit 1; }; }
log "board steps start"
step sweep_batchnorm.log --build out --cells $BN --timeout 30
step sweep_maxpool.log --build out --cells $POOL --timeout 30
log "chain done"
