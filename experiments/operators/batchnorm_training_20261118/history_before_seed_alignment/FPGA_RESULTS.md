# Spatial batch normalization training forward: real FPGA cycles

Status: **COMPLETE**, 35/35 runs. Outcomes: `{'NUMERICAL_FAIL': 16, 'TRAP': 18, 'TIMEOUT': 1}`.

Batch32; complete output, x_norm and seven channel arrays. One call per binary, periodic finite input, no warmup.
Initialization, checking and printing are outside the fenced cycle timer. Same dataset/timing scope for all variants.
Fresh reset/load and DDR binary verification for each image; normal startup/exit LLC flush. No cold-cache claim.
Full inner-strip unroll; two alternating banks of up to two chunks, with next-group loads before current arithmetic/stores. Ordered reductions share one seed. Scalar channel phases remain C. L4_V512 excluded.

## Best measured

| Case | Architecture | Simple cycles | Best cycles | Speedup | LMUL | Factors | Source |
|---|---|---:|---:|---:|---:|---|---|

[All measurements / provenance](MEASUREMENTS.json) · [Source catalogue](UNROLL_CATALOGUE.json) · [Clobber audit](UNROLL_AUDIT.json)
[Raw results](board_runs/)

A partial best is provisional. Non-PASS attempts do not contribute cycles to the ranking.
