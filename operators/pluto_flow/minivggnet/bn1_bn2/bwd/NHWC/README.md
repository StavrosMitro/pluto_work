# bn1_bn2/bwd/NHWC

Full FP32 training backward with batch 32.
Pluto selected a 32-channel tile. The spatial cases keep sample tiles of 8.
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
T(S5): (c, n, s, 1, 1)
T(S6): (c, n, s, 9, 1)
T(S7): (c, n, s, 7, 1)
T(S8): (c, n, s, 5, 0)
T(S9): (c, n, s, 3, 0)
T(S10): (c, 0, 0, 0, 0)
T(S11): (c, n+31, s+1023, 5, 1)
```

## After tiling

```text
T(S1): (c/32, 0, c, 0, 0, 8, 1)
T(S2): (c/32, 0, c, 0, 0, 6, 1)
T(S3): (c/32, 0, c, 0, 0, 4, 1)
T(S4): (c/32, 0, c, 0, 0, 2, 1)
T(S5): (c/32, n/8, c, n, s, 1, 1)
T(S6): (c/32, n/8, c, n, s, 9, 1)
T(S7): (c/32, n/8, c, n, s, 7, 1)
T(S8): (c/32, n/8, c, n, s, 5, 0)
T(S9): (c/32, n/8, c, n, s, 3, 0)
T(S10): (c/32, 0, c, 0, 0, 0, 0)
T(S11): (c/32, zT4, c, n+31, s+1023, 5, 1)
```

## After intra-tile optimization

```text
T(S1): (c/32, 0, 0, 0, c, 8, 1)
T(S2): (c/32, 0, 0, 0, c, 6, 1)
T(S3): (c/32, 0, 0, 0, c, 4, 1)
T(S4): (c/32, 0, 0, 0, c, 2, 1)
T(S5): (c/32, n/8, n, s, c, 1, 1)
T(S6): (c/32, n/8, n, s, c, 9, 1)
T(S7): (c/32, n/8, n, s, c, 7, 1)
T(S8): (c/32, n/8, n, s, c, 5, 0)
T(S9): (c/32, n/8, n, s, c, 3, 0)
T(S10): (c/32, 0, 0, 0, c, 0, 0)
T(S11): (c/32, zT4, n+31, s+1023, c, 5, 1)
```
