# conv1_2 dInput NHWC

Pluto marks the zero pass for prevectorization. The MAC stays scalar in `simple.c` and follows the full `r,s,k` reduction for each output. The RVV unrolls rotate and pack the RSCK weights into RSKC so the MAC uses unit-stride vectors across independent input channels.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, n, h, w, c, 0, 0, 0)
T(S2): (1, n, h, w, c, r, 2r+s, 93r+31s+k)
```

## After tiling

```text
T(S1): (0, n/32, h/32, w/32, c/512, n, h, w, c, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, h/80, w/80, c/80, r/160, (2r+s)/160, (93r+31s+k)/512, n, h, w, c, r, 2r+s, 93r+31s+k)
```

## Comparing preparation costs

The current harness reports `packing` separately from `padding`, `kernel`
and `compaction`. `total` is padding + kernel + compaction and matches the
prepacked-weight timing scope of batch_tiling. `total_with_packing` adds
rotation and packing for comparisons that charge preparation to both flows.
The timed padding uses FP32 RVV zero-fill and row copies. Legacy results
include packing in `padding` for packed variants and use the older copy path.

Packed variants expose `pad_dO_data()` and `prepare_dinput_weights()` for
callers that time the stages separately. The layout-specific `pad_dO_*()`
entry point still prepares both the padded gradient and the weights.
