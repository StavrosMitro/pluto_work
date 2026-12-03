# conv1_2 Forward NCHW

Vector lanes traverse output width. The bias pass is separate. The convolution uses height tiles of 16 rows. The accumulation retains the skewed channel and tap tiles selected by Pluto.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, n, k, h, w, 0, 0, 0)
T(S2): (1, n, k, h, w, c, 2c+r, 6c+2r+s)
```

## After tiling

```text
T(S1): (0, n/32, k/8, h/32, w/512, n, k, h, w, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, k/16, h/16, w/512, c/32, (2c+r)/32, (6c+2r+s)/32, n, k, h, w, c, 2c+r, 6c+2r+s)
```

## After intra-tile optimization

```text
T(S1): (0, n/32, k/8, h/32, w/512, n, k, h, w, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, k/16, h/16, w/512, c/32, (2c+r)/32, (6c+2r+s)/32, n, k, h, c, 2c+r, 6c+2r+s, w)
```
