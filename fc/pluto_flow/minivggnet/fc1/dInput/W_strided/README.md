# fc1/dInput/W_strided

The forward weights stay in `W[c][k]`. The MAC uses `vlse32.v` across input features with a byte stride of `sizeof(float) * output_features`. Pluto emits an innermost scalar reduction here. The RVV lowering groups independent input features in lanes and keeps Pluto’s outer tile bounds and each output’s reduction order.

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
T(S2): (1, n/32, c/1024, k/512, n, c, k)
```
