#!/bin/sh
# pause the sweep, run the Spike top-10 of dWeights_pluto_order/NCHW with a long limit, resume the sweep
cd ~/pluto_work_runs/pluto_flow_conv2_2_20261203
S=36487.pts-2.coroni
touch runs/STOP
while pgrep -f "^python3 scripts/worker_coroni" >/dev/null; do sleep 5; done
rm -f runs/STOP
python3 scripts/worker_coroni.py --build dw_nchw_top10 --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --timeout 300 --session $S --execute > dw_nchw_top10.log 2>&1
echo "top10 exit $?" >> dw_nchw_top10.log
python3 scripts/worker_coroni.py --build out --runs runs --tags L2_V1024,L4_V2048,L2_V4096 --exclude-cells dWeights_pluto_order/NCHW --timeout 30 --session $S --execute > sweep_20261203f.log 2>&1
