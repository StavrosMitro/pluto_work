# conv1_1 Forward FLAT

Vector lanes traverse three coalesced spatial tiles of 512, 512 and 64 elements. Each output strip accumulates all 27 products. The harness compacts the result into rows of 32 elements after convolution.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, n, k, t, 0, 0, 0)
T(S2): (1, n, k, t, c, 2c+r, 6c+2r+s)
```

## After tiling

```text
T(S1): (0, n/32, k/8, t/512, n, k, t, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, k/16, t/512, c/32, (2c+r)/32, (6c+2r+s)/32, n, k, t, c, 2c+r, 6c+2r+s)
```

## After intra-tile optimization

```text
T(S1): (0, n/32, k/8, t/512, n, k, t, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, k/16, t/512, c/32, (2c+r)/32, (6c+2r+s)/32, n, k, c, 2c+r, 6c+2r+s, t)
```
