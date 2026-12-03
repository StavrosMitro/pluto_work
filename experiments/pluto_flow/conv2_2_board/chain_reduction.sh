#!/bin/sh
# after the sweep of the other cells: the two reduction cells (simple compared on the board, the rest NO_CHECK)
cd ~/pluto_work_runs/pluto_flow_conv2_2_20261203
while pgrep -f "^python3 scripts/worker_coroni" >/dev/null; do sleep 30; done
python3 scripts/worker_coroni.py --build out --runs runs --tags L2_V1024,L4_V2048,L2_V4096 \
    --cells dWeights_reduction_NCHW,dWeights_reduction_flat --timeout 120 --session 36487.pts-2.coroni --execute > sweep_reduction.log 2>&1
