#!/bin/sh
# 2026-12-04 ~22:25 UTC (user): the grouped_sp reductions continue with --timeout 35 instead of 75. A TIMEOUT of a us=1
# task (us=1 does not hang; on L2_V1024 NCHW two runs took 39 s) is moved to runs/timeout35s_20261204/ and run once
# more with 75 s. us>=2 TIMEOUTs (known hang) stay. Ends with "chain done" in chain_prepacked.log like the original chain.
cd ~/pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203 || exit 1
S=36487.pts-2.coroni
W="python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --session $S --execute"
step() { log=$1; shift; $W "$@" > $log 2>&1; rc=$?; echo "exit $rc" >> $log; [ $rc -eq 0 ] || { echo "chain stopped at $log" >> chain_prepacked.log; exit 1; }; }
step sweep_reduction_grouped_sp35.log --build red_grouped_sp --timeout 35
python3 scripts/move_short_timeouts.py --build red_grouped_sp --runs runs --dest runs/timeout35s_20261204 --below 75 > move_short_timeouts.log 2>&1 || { echo "chain stopped at move_short_timeouts.log" >> chain_prepacked.log; exit 1; }
step sweep_reduction_grouped_sp_rerun75.log --build red_grouped_sp --timeout 75
echo "chain done" >> chain_prepacked.log
