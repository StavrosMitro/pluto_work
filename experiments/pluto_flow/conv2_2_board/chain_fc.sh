#!/bin/sh
# 2026-12-07 (user): the pluto_flow minivggnet fully connected layers fc1 and fc2 (batch 32) on every bitstream we
# measure: L2_V1024, L4_V2048, L2_V4096 (October builds) and L2_V2048, L4_V4096 (noprobes_20261202 builds), each
# variant on the bitstreams of its maximal_vlens. All variants (no previous FC board measurement to select from), the
# fused cell left out. Same compiler flags, runtime, worker and Spike rule as the conv and operator chains
# (build_fc.py); HOST_EXPECTED + DATASETS=1, the dataset-0 reference made once per cell on Spike. The 3% Spike sample
# must pass. Timeout 120 s: no FC board time is known yet; the worker's adaptive rule (2.5 x slowest run per cell and
# bitstream, after five runs) shortens it. Starts after the L2_V2048 / L4_V4096 chain's "chain done".
cd ~/pluto_work_runs/pluto_flow_fc_20261207 || exit 1
S=36487.pts-2.coroni
NB=../pluto_flow_newbits_20261207
FC=fc1/dInput/NC_transposed,fc1/dInput/W_packed,fc1/dInput/W_strided,fc1/dWeights/NC,fc1/fwd/NC,fc2/dInput/NC_transposed,fc2/dInput/W_packed,fc2/dInput/W_strided,fc2/dWeights/NC,fc2/fwd/NC
log() { echo "$(date -u +%FT%TZ) $*" >> chain_fc.log; }
log "start"
[ -f out/tasks.json ] || python3 scripts/build_fc.py --src src --out out --stage fpga --cells $FC --jobs 15 > build_fpga.log 2>&1 || { log "build failed"; exit 1; }
log "$(tail -1 build_fpga.log)"
if [ ! -f out/spike_sample.json ]; then
  python3 scripts/build_fc.py --src src --out out --stage spike --sample 0.03 --cells $FC --jobs 15 > spike_sample.log 2>&1 || { log "spike sample failed to run"; exit 1; }
fi
python3 -c "
import json, sys
r = json.load(open('out/spike_sample.json')); ok = sum(1 for x in r if x['check'] and x['bad'] == '0')
print('spike sample: %d/%d PASS' % (ok, len(r))); sys.exit(0 if ok == len(r) else 1)" >> chain_fc.log 2>&1 || { log "spike sample not all PASS; board steps not started"; exit 1; }
log "binaries and Spike sample ready; waiting for the L2_V2048 / L4_V4096 chain"
while pgrep -f "^sh scripts/chain_newbits" > /dev/null; do sleep 60; done
grep -q "chain done" $NB/chain_newbits.log || { log "newbits chain ended without chain done; board steps not started"; exit 1; }
while pgrep -f "worker_coroni.py" > /dev/null; do sleep 60; done
log "board steps start"
python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096,L2_V2048,L4_V4096 --session $S --execute \
  --build out --timeout 120 > sweep_fc.log 2>&1
rc=$?; echo "exit $rc" >> sweep_fc.log
[ $rc -eq 0 ] || { log "chain stopped at sweep_fc.log"; exit 1; }
log "chain done"
