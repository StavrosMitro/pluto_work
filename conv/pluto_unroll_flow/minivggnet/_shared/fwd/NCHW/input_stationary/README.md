# nchw input-stationary kernels

Spatial q SIMD; vector input reuse across output channels.

Both layers are included. 794 final source entries; see [manifest](../../../../../../experiments/input_stationary/manifest.json) for exact accepted names and hashes.

| Group | Kernels |
|---|---:|
| conv1_2 | 457 |
| conv2_2 | 337 |

`conv.c` is the scalar specification. `grid/` contains authentic Pluto outputs and logs.
`kernels/<group>/` contains the final manifest sources. `bin/` will contain isolated FPGA images after host acceptance.
`diagnostic_kernels/`, `pilot_kernels/` and `pluto/` are investigation artifacts, not the final deployable set.

Full procedure: [README](../../../../../../experiments/input_stationary/README.md). Acceptance: [RESULTS](../../../../../../experiments/input_stationary/RESULTS.md). No FPGA runs in this preparation.
