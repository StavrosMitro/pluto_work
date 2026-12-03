# conv1_1 dWeights NHWC in Pluto order

Vector lanes traverse output channels. Each lane accumulates its own weight gradient.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, r, s, c, k, 0, 0, 0)
T(S2): (1, r, s, c, k, n, 31n+h, 992n+31h+w)
```

## After tiling

```text
T(S1): (0, r/32, s/32, c/32, k/512, r, s, c, k, 0, 0, 0, 0, 0, 0)
T(S2): (1, r/32, s/8, c/8, k/512, n/16, (31n+h)/16, (992n+31h+w)/16, r, s, c, k, n, 31n+h, 992n+31h+w)
```

## After intra-tile optimization

```text
T(S1): (0, r/32, s/32, c/32, k/512, r, s, c, k, 0, 0, 0, 0, 0, 0)
T(S2): (1, r/32, s/8, c/8, k/512, n/16, (31n+h)/16, (992n+31h+w)/16, r, s, c, n, 31n+h, 992n+31h+w, k)
```
