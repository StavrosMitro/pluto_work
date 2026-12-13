#!/bin/sh
# 2026-12-04 21:55 UTC: step 4 of chain_prepacked.sh (other reduction variants, NO_CHECK) continues with --timeout 75
# instead of 120 (user). Every grouped reduction variant with us>=2 hangs on the board (74/74 TIMEOUT on L2_V1024,
# Spike instruction counts like their plain twins); the slowest finished run took 54 s. Runs already done keep their
# status (timeout 120 s); the worker skips them. Ends with "chain done" in chain_prepacked.log like the original chain.
cd ~/pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203 || exit 1
S=36487.pts-2.coroni
RED=dWeights_reduction_NCHW,dWeights_reduction_flat
W="python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --session $S --execute"
step() { log=$1; shift; $W "$@" > $log 2>&1; rc=$?; echo "exit $rc" >> $log; [ $rc -eq 0 ] || { echo "chain stopped at $log" >> chain_prepacked.log; exit 1; }; }
while pgrep -f "^python3 scripts/worker_coroni.py" > /dev/null; do sleep 10; done
[ -f runs/STOP ] && { echo "STOP present, resume not started" >> chain_prepacked.log; exit 1; }
step sweep_reduction_75s.log --build out --cells $RED --timeout 75
echo "chain done" >> chain_prepacked.log
