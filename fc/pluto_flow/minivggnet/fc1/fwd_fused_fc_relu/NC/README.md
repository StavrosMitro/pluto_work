# fc1/fwd_fused_fc_relu/NC

Pluto schedules four 1,016-term reduction tiles and a final 32-term tile. The ReLU pass follows the full reduction and uses `vfmax.vf` before storing `R`.

[tiled.c](tiled.c) is Pluto's output. Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
[simple.c](simple.c) shows inline RVV in the loops. The harness and variant
metadata are in [harness/check.c](harness/check.c) and
[measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (n, k, 0, 0)
T(S2): (n, k, 1, c)
T(S3): (n, k, 2, 0)
```

## After tiling

```text
T(S1): (n/32, k/512, 0, 0, n, k, 0, 0)
T(S2): (n/32, k/512, 1, c/1016, n, k, 1, c)
T(S3): (n/32, k/512, 2, 0, n, k, 2, 0)
```

## After intra-tile optimization

```text
T(S1): (n/32, k/512, 0, 0, n, k, 0, 0)
T(S2): (n/32, k/512, 1, c/1016, n, 1, c, k)
T(S3): (n/32, k/512, 2, 0, n, k, 2, 0)
```
