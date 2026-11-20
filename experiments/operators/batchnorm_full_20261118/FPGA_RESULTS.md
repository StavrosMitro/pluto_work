# Full MiniVGGNet BN5 training forward and BN1–BN5 full backward: FPGA cycles

Status: **COMPLETE**, 57/57 runs. Outcomes: `{'NUMERICAL_FAIL': 38, 'TRAP': 19}`.

Full MiniVGGNet, batch32. Complete forward/backward outputs and scratch; one call per binary, periodic finite input, no warmup.
Initialization, checking and printing are outside the fenced cycle timer. Same dataset/timing scope for all variants.
Fresh reset/load and DDR binary verification for each image; normal startup/exit LLC flush. No cold-cache claim.
Paired ping-pong input banks, up to two chunks per bank. Spatial backward retains four ordered seeds; NC batch reductions use only useful m1. Scalar channel/feature work remains C. L4_V512 excluded.

## Best measured

| Case | Architecture | Simple cycles | Best cycles | Speedup | LMUL | Factors | Source |
|---|---|---:|---:|---:|---:|---|---|

[All measurements / provenance](MEASUREMENTS.json) · [Source catalogue](UNROLL_CATALOGUE.json) · [Clobber audit](REGISTER_AUDIT.json)
[Raw results](board_runs/)

A partial best is provisional. Non-PASS attempts do not contribute cycles to the ranking.
