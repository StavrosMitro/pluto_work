# bn5/bwd/NC

Full FP32 training backward with batch 32.
Pluto selected a 32-channel tile. The NC case spans all 32 samples.
The RVV lowering uses channel lanes.

[scalar.c](scalar.c) is the Pluto input. [tiled.c](tiled.c) comes directly from
the [recorded command](pluto_command.txt). [simple.c](simple.c) shows inline
RVV. The [harness](harness/check.c) compares against a higher-precision reference.
The [manifest](measurements.csv) lists the available unrolls.

## Before tiling

```text
T(S1): (c, 0, 0, 8, 1)
T(S2): (c, 0, 0, 6, 1)
T(S3): (c, 0, 0, 4, 1)
T(S4): (c, 0, 0, 2, 1)
T(S5): (c, s, n, 1, 1)
T(S6): (c, s, n, 9, 1)
T(S7): (c, s, n, 7, 1)
T(S8): (c, s, n, 5, 0)
T(S9): (c, s, n, 3, 0)
T(S10): (c, 0, 0, 0, 0)
T(S11): (c, s, n+31, 5, 1)
```

## After tiling

```text
T(S1): (c/32, 0, 0, c, 0, 0, 8, 1)
T(S2): (c/32, 0, 0, c, 0, 0, 6, 1)
T(S3): (c/32, 0, 0, c, 0, 0, 4, 1)
T(S4): (c/32, 0, 0, c, 0, 0, 2, 1)
T(S5): (c/32, s/5224, n/2728, c, s, n, 1, 1)
T(S6): (c/32, s/5224, n/2728, c, s, n, 9, 1)
T(S7): (c/32, s/5224, n/2728, c, s, n, 7, 1)
T(S8): (c/32, s/5224, n/2728, c, s, n, 5, 0)
T(S9): (c/32, s/5224, n/2728, c, s, n, 3, 0)
T(S10): (c/32, 0, 0, c, 0, 0, 0, 0)
T(S11): (c/32, s/5224, zT5, c, s, n+31, 5, 1)
```

## After intra-tile optimization

```text
T(S1): (c/32, 0, 0, 0, 0, c, 8, 1)
T(S2): (c/32, 0, 0, 0, 0, c, 6, 1)
T(S3): (c/32, 0, 0, 0, 0, c, 4, 1)
T(S4): (c/32, 0, 0, 0, 0, c, 2, 1)
T(S5): (c/32, s/5224, n/2728, s, n, c, 1, 1)
T(S6): (c/32, s/5224, n/2728, s, n, c, 9, 1)
T(S7): (c/32, s/5224, n/2728, s, n, c, 7, 1)
T(S8): (c/32, s/5224, n/2728, s, n, c, 5, 0)
T(S9): (c/32, s/5224, n/2728, s, n, c, 3, 0)
T(S10): (c/32, 0, 0, 0, 0, c, 0, 0)
T(S11): (c/32, s/5224, zT5, s, n+31, c, 5, 1)
```
