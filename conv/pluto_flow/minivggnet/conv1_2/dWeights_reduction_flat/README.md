# conv1_2 dWeights FLAT with reduction

The preparation step inserts two zero slots per spatial row in the flattened gradient. Pluto covers all 32 input channels with one channel tile and splits the skewed batch/spatial reduction into 435 tiles of up to 80 elements. RVV uses `vfredusum.vs`.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (k, c, r, s, n, 1087n+t)
```

## After tiling

```text
T(S1): (k/32, c/40, r/40, s/40, n/80, (1087n+t)/80, k, c, r, s, n, 1087n+t)
```
