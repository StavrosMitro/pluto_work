#!/bin/sh
# wait for the paused conv2_2 worker, then the grouped_sp reduction step of conv2_2, then the conv2_1 chain (waits for it)
cd ~/pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203 || exit 1
while pgrep -f "^python3 scripts/worker_coroni.py" > /dev/null; do sleep 10; done
rm -f runs/STOP
(setsid nohup sh scripts/chain_prepacked_grouped_sp.sh > chain_prepacked_grouped_sp.out 2>&1 &)
sleep 5
cd ../pluto_flow_conv2_1_20261204 && sh scripts/chain_conv2_1.sh > chain_conv2_1.out 2>&1
