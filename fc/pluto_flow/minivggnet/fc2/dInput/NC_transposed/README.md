# fc2/dInput/NC_transposed

The kernel consumes `dO_T[k][n]` and writes `dI_T[c][n]` directly as `W · dO_T`. Vector lanes are consecutive batch entries. The API starts and ends with transposed activations, so its timing starts with `dO_T` already available.

[tiled.c](tiled.c) is Pluto's output. Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
[simple.c](simple.c) shows inline RVV in the loops. The harness and variant
metadata are in [harness/check.c](harness/check.c) and
[measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, c, n, 0)
T(S2): (1, c, n, k)
```

## After tiling

```text
T(S1): (0, c/32, n/512, c, n, 0, 0)
T(S2): (1, c/32, n/512, k/1024, c, n, k)
```

## After intra-tile optimization

```text
T(S1): (0, c/32, n/512, c, n, 0, 0)
T(S2): (1, c/32, n/512, k/1024, c, k, n)
```
