#!/bin/sh
# 2026-12-03: sweep of the rebuilt binaries (vectorized padding, prepacked dInput weights), fresh root; the earlier
# root pluto_flow_conv2_2_20261203 stays as evidence. Steps stop the chain on failure, so a dead board does not
# make the next steps fail one after the other.
# 1) all cells except the three slow ones (30 s)  2) Spike top-10 of dWeights_pluto_order/NCHW (300 s)
# 3) simple of the reduction cells (checked on the board, ~100 s check, 300 s)  4) other reduction variants (NO_CHECK, 120 s)
cd ~/pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203 || exit 1
S=36487.pts-2.coroni
RED=dWeights_reduction_NCHW,dWeights_reduction_flat
W="python3 scripts/worker_coroni.py --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --session $S --execute"
step() { log=$1; shift; $W "$@" > $log 2>&1; rc=$?; echo "exit $rc" >> $log; [ $rc -eq 0 ] || { echo "chain stopped at $log" >> chain_prepacked.log; exit 1; }; }
step sweep_main.log --build out --exclude-cells dWeights_pluto_order/NCHW,$RED --timeout 30
step sweep_dw_nchw_top10.log --build dw_nchw_top10 --timeout 300
step sweep_reduction_simple.log --build out --cells $RED --variants simple --timeout 300
step sweep_reduction.log --build out --cells $RED --timeout 120
echo "chain done" >> chain_prepacked.log
