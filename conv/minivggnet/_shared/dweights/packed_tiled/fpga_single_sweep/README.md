# FPGA: flow-tiled packed dWeights

[Live comparison](board_runs/COMPARISON.md) · [State](board_runs/status.json) · [Per-phase CSV](board_runs/phase_measurements.csv).

60 run slots: four layers × five bitstreams × three independent reset/load executions. Common executable limit 60s for comparison with the completed historical packed/direct-gather matched series. All compiled binaries are pre-fetched locally and SHA256 verified; coroni is not used during measurement. No systemd is used.

Both-ABI compilation, final-source Spike validation for all 16 VLEN/layer images, common runtime/timer audit and exact packed scratch size audit are complete before READY. All four layers also passed two full-N32 native datasets against scalar stock Pluto and independent expected gradients. Odd-reduction and 16-row padding were checked separately with address/UB sanitizers.

The outer timer includes padding, dY packing, X im2col packing, GEMM and output combination. `PROFILE dy_pack=... x_im2col=... gemm=... combine=...` is printed after the timer, allowing the packing cost to be seen separately without excluding it from total. Per-phase counters themselves execute inside total. No value packing happens during untimed setup.

Initial programming is always fresh, including after FPGA power interruption. Finished FINAL records are preserved on resume and skipped only with the same binary hash. Global FPGA lock, full DDR verification, no timeout retry and reprogramming after five consecutive timeouts follow the existing Board transport. This series starts at L2/V1024 and ends at L4/V512; all five pinned architectures are included.

```sh
python3 -B minivggnet/_shared/dweights/packed_tiled/fpga_single_sweep/worker.py
python3 -B minivggnet/_shared/dweights/packed_tiled/fpga_single_sweep/run.py --detach
```

`run.py --detach` creates a plain independent Python process. State and logs are `runner_status.json` and `runner.log`; reports are refreshed as tasks complete. For a graceful stop, create `board_runs/STOP`; remove it before resume.
