# fc1/dWeights/NC

The 32 samples fit within one reduction tile. Vector lanes cover output channels. One vector of `dO` can feed several independent `dW` accumulators.

[tiled.c](tiled.c) is Pluto's output. Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
[simple.c](simple.c) shows inline RVV in the loops. The harness and variant
metadata are in [harness/check.c](harness/check.c) and
[measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, c, k, 0)
T(S2): (1, c, k, n)
```

## After tiling

```text
T(S1): (0, c/32, k/512, c, k, 0, 0)
T(S2): (1, c/32, k/512, n/960, c, k, n)
```

## After intra-tile optimization

```text
T(S1): (0, c/32, k/512, c, k, 0, 0)
T(S2): (1, c/32, k/512, n/960, c, n, k)
```
