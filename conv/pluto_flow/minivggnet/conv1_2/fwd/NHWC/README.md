# conv1_2 Forward NHWC

Vector lanes traverse the 32 output channels. Pluto separates the bias pass and emits 35 reduction tiles for each spatial tile.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, n, h, w, k, 0, 0, 0)
T(S2): (1, n, h, w, k, r, 2r+s, 93r+31s+c)
```

## After tiling

```text
T(S1): (0, n/32, h/32, w/32, k/512, n, h, w, k, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, h/8, w/8, k/512, r/8, (2r+s)/8, (93r+31s+c)/8, n, h, w, k, r, 2r+s, 93r+31s+c)
```

## After intra-tile optimization

```text
T(S1): (0, n/32, h/32, w/32, k/512, n, h, w, k, 0, 0, 0, 0, 0, 0)
T(S2): (1, n/32, h/8, w/8, k/512, r/8, (2r+s)/8, (93r+31s+c)/8, n, h, w, r, 2r+s, 93r+31s+c, k)
```
