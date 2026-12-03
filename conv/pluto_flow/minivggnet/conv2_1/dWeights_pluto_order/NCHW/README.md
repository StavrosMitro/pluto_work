# conv2_1 dWeights NCHW in Pluto order

Vector lanes traverse the three horizontal tap positions. Each lane accumulates its own weight gradient.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, k, c, r, s, 0, 0, 0)
T(S2): (1, k, c, r, s, n, 15n+h, 240n+15h+w)
```

## After tiling

```text
T(S1): (0, k/32, c/32, r/32, s/512, k, c, r, s, 0, 0, 0, 0, 0, 0)
T(S2): (1, k/32, c/8, r/8, s/512, n/8, (15n+h)/8, (240n+15h+w)/8, k, c, r, s, n, 15n+h, 240n+15h+w)
```

## After intra-tile optimization

```text
T(S1): (0, k/32, c/32, r/32, s/512, k, c, r, s, 0, 0, 0, 0, 0, 0)
T(S2): (1, k/32, c/8, r/8, s/512, n/8, (15n+h)/8, (240n+15h+w)/8, k, c, r, n, 15n+h, 240n+15h+w, s)
```
