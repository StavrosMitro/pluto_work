# fc1/fwd/NC

The RVV lowering keeps each output strip in registers for one of four 1,024-term reduction tiles.

[tiled.c](tiled.c) is Pluto's output. Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
[simple.c](simple.c) shows inline RVV in the loops. The harness and variant
metadata are in [harness/check.c](harness/check.c) and
[measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (0, n, k, 0)
T(S2): (1, n, k, c)
```

## After tiling

```text
T(S1): (0, n/32, k/512, n, k, 0, 0)
T(S2): (1, n/32, k/512, c/1024, n, k, c)
```

## After intra-tile optimization

```text
T(S1): (0, n/32, k/512, n, k, 0, 0)
T(S2): (1, n/32, k/512, c/1024, n, c, k)
```
