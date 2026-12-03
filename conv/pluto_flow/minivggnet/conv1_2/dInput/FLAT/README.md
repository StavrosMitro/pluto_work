# conv1_2 dInput FLAT

Vector lanes traverse three coalesced spatial tiles of 512, 512 and 64 elements. RVV unrolls rotate and pack the KCRS weights into KRSC during preparation. The harness times output compaction separately.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, n, c, t, 0, 0, 0)
T(S2): (1, n, c, t, k, 2k+r, 6k+2r+s)
```

## After tiling

```text
T(S1): (0, n/32, c/32, t/512, n, c, t, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, c/16, t/512, k/24, (2k+r)/24, (6k+2r+s)/24, n, c, t, k, 2k+r, 6k+2r+s)
```

## After intra-tile optimization

```text
T(S1): (0, n/32, c/32, t/512, n, c, t, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, c/16, t/512, k/24, (2k+r)/24, (6k+2r+s)/24, n, c, k, 2k+r, 6k+2r+s, t)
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
