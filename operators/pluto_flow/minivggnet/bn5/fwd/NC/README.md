# bn5/fwd/NC

Full FP32 training forward with batch 32.
Pluto selected a 32-channel tile. The NC case spans all 32 samples.
The RVV lowering uses channel lanes.

[scalar.c](scalar.c) is the Pluto input. [tiled.c](tiled.c) comes directly from
the [recorded command](pluto_command.txt). [simple.c](simple.c) shows inline
RVV. The [harness](harness/check.c) compares against a higher-precision reference.
The [manifest](measurements.csv) lists the available unrolls.

## Before tiling

```text
T(S1): (c, n, s, 0, 1, 1, 1, 1, 0, 10)
T(S2): (c, s, n, 0, 1, 1, 1, 1, 1, 6)
T(S3): (c, s, n, 0, 1, 1, 1, 1, 1, 7)
T(S4): (c, n, s, 0, 1, 1, 1, 1, 0, 5)
T(S5): (c, s, n+31, 0, 1, 1, 1, 1, 1, 9)
T(S6): (c, s, n+31, 1, 0, 0, 1, 1, 0, 4)
T(S7): (c, s, n, 0, 1, 1, 1, 1, 1, 8)
T(S8): (c, s, n+31, 1, 1, 0, 1, 1, 0, 3)
T(S9): (c, s, n+31, 1, 0, 1, 0, 1, 0, 2)
T(S10): (c, s, n+62, 1, 0, 1, 1, 0, 0, 1)
T(S11): (c, s, n+62, 1, 0, 1, 1, 1, 0, 0)
```

## After tiling

```text
T(S1): (c/32, n/512, s/3264, c, n, s, 0, 1, 1, 1, 1, 0, 10)
T(S2): (c/32, s/512, n/3264, c, s, n, 0, 1, 1, 1, 1, 1, 6)
T(S3): (c/32, s/512, n/3264, c, s, n, 0, 1, 1, 1, 1, 1, 7)
T(S4): (c/32, n/512, s/3264, c, n, s, 0, 1, 1, 1, 1, 0, 5)
T(S5): (c/32, s/512, zT5, c, s, n+31, 0, 1, 1, 1, 1, 1, 9)
T(S6): (c/32, s/512, zT5, c, s, n+31, 1, 0, 0, 1, 1, 0, 4)
T(S7): (c/32, s/512, n/3264, c, s, n, 0, 1, 1, 1, 1, 1, 8)
T(S8): (c/32, s/512, zT5, c, s, n+31, 1, 1, 0, 1, 1, 0, 3)
T(S9): (c/32, s/512, zT5, c, s, n+31, 1, 0, 1, 0, 1, 0, 2)
T(S10): (c/32, s/512, zT5, c, s, n+62, 1, 0, 1, 1, 0, 0, 1)
T(S11): (c/32, s/512, zT5, c, s, n+62, 1, 0, 1, 1, 1, 0, 0)
```

## After intra-tile optimization

```text
T(S1): (c/32, n/512, s/3264, c, s, n, 0, 1, 1, 1, 1, 0, 10)
T(S2): (c/32, s/512, n/3264, c, n, s, 0, 1, 1, 1, 1, 1, 6)
T(S3): (c/32, s/512, n/3264, c, n, s, 0, 1, 1, 1, 1, 1, 7)
T(S4): (c/32, n/512, s/3264, c, s, n, 0, 1, 1, 1, 1, 0, 5)
T(S5): (c/32, s/512, zT5, c, n+31, s, 0, 1, 1, 1, 1, 1, 9)
T(S6): (c/32, s/512, zT5, c, n+31, s, 1, 0, 0, 1, 1, 0, 4)
T(S7): (c/32, s/512, n/3264, c, n, s, 0, 1, 1, 1, 1, 1, 8)
T(S8): (c/32, s/512, zT5, c, n+31, s, 1, 1, 0, 1, 1, 0, 3)
T(S9): (c/32, s/512, zT5, c, n+31, s, 1, 0, 1, 0, 1, 0, 2)
T(S10): (c/32, s/512, zT5, c, n+62, s, 1, 0, 1, 1, 0, 0, 1)
T(S11): (c/32, s/512, zT5, c, n+62, s, 1, 0, 1, 1, 1, 0, 0)
```
