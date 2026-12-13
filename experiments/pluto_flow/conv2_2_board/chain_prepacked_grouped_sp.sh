#!/bin/sh
# 2026-12-04 22:08 UTC (user): in the reduction cells only the *_grouped_sp variants are run from now on (the best kind
# in theory and in the 201 L2_V1024 runs so far), timeout 75 s. Task list: red_grouped_sp/tasks.json (all grouped_sp of
# both reduction cells, us>=2 included: they hang and are recorded as TIMEOUT). plain and grouped stay NOT_RUN except
# the ones already measured. Ends with "chain done" in chain_prepacked.log like the original chain.
cd ~/pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203 || exit 1
S=36487.pts-2.coroni
W="python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --session $S --execute"
step() { log=$1; shift; $W "$@" > $log 2>&1; rc=$?; echo "exit $rc" >> $log; [ $rc -eq 0 ] || { echo "chain stopped at $log" >> chain_prepacked.log; exit 1; }; }
step sweep_reduction_grouped_sp.log --build red_grouped_sp --timeout 75
echo "chain done" >> chain_prepacked.log
