#!/bin/sh
# run the two fixed simple kernels (vd=v16) with a long limit, then resume the sweep without the slow cells;
# Spike of dWeights_reduction_flat starts after the NCHW Spike run (15 cores at most)
cd ~/pluto_work_runs/pluto_flow_conv2_2_20261203
S=36487.pts-2.coroni
EX=dWeights_pluto_order/NCHW,dWeights_reduction_NCHW,dWeights_reduction_flat
python3 scripts/worker_coroni.py --build simple_fix_20261203 --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --timeout 300 --session $S --execute > simple_fix_20261203.log 2>&1
echo "simple_fix exit $?" >> simple_fix_20261203.log
python3 scripts/worker_coroni.py --build out --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --exclude-cells $EX --timeout 30 --session $S --execute > sweep_20261203h.log 2>&1
