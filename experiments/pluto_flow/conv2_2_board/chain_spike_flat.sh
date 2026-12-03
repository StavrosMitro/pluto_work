#!/bin/sh
cd ~/pluto_work_runs/pluto_flow_conv2_2_20261203
while pgrep -f "^python3 scripts/spike_all.py --cells dWeights_reduction_NCHW" >/dev/null; do sleep 30; done
python3 scripts/spike_all.py --cells dWeights_reduction_flat --jobs 15 --out out_spike_dwflat --top 10 --top-cell dWeights_reduction_flat > spike_dwflat.log 2>&1
