# conv1_2 dWeights NCHW with reduction

Vector lanes traverse up to 24 consecutive width positions within each Pluto reduction tile. RVV uses `vfredusum.vs`. Scheduled variants group dO loads and can use multiple vector accumulators per result.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (k, c, r, s, n, 31n+h, 992n+31h+w)
```

## After tiling

```text
T(S1): (k/32, c/16, r/16, s/16, n/24, (31n+h)/24, (992n+31h+w)/24, k, c, r, s, n, 31n+h, 992n+31h+w)
```
