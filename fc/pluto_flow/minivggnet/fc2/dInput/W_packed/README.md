# fc2/dInput/W_packed

`prepare_weights()` builds `WT[k][c]` from the forward weights. The MAC loads consecutive input features with `vle32.v`. The harness times packing, the kernel and their combined cost.

[tiled.c](tiled.c) is Pluto's output. Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
[simple.c](simple.c) shows inline RVV in the loops. The harness and variant
metadata are in [harness/check.c](harness/check.c) and
[measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, n, c, 0)
T(S2): (1, n, c, k)
```

## After tiling

```text
T(S1): (0, n/32, c/512, n, c, 0, 0)
T(S2): (1, n/32, c/512, k/1024, n, c, k)
```

## After intra-tile optimization

```text
T(S1): (0, n/32, c/512, n, c, 0, 0)
T(S2): (1, n/32, c/512, k/1024, n, k, c)
```
