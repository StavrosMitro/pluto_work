# bn1_bn2/fwd/NHWC

Full FP32 training forward with batch 32.
Pluto selected a 32-channel tile. The spatial cases keep sample tiles of 8.
The RVV lowering uses channel lanes.

[scalar.c](scalar.c) is the Pluto input. [tiled.c](tiled.c) comes directly from
the [recorded command](pluto_command.txt). [simple.c](simple.c) shows inline
RVV. The [harness](harness/check.c) compares against a higher-precision reference.
The [manifest](measurements.csv) lists the available unrolls.

## Before tiling

```text
T(S1): (c, n, s, 0, 1, 1, 1, 1, 6)
T(S2): (c, n, s, 0, 1, 1, 1, 1, 7)
T(S3): (c, n, s, 0, 1, 1, 1, 1, 8)
T(S4): (c, n, s, 0, 1, 1, 1, 1, 5)
T(S5): (c, n+31, s+1023, 0, 1, 1, 1, 1, 10)
T(S6): (c, n+31, s+1023, 1, 0, 0, 1, 1, 4)
T(S7): (c, n, s, 0, 1, 1, 1, 1, 9)
T(S8): (c, n+31, s+1023, 1, 1, 0, 1, 1, 3)
T(S9): (c, n+31, s+1023, 1, 0, 1, 0, 1, 2)
T(S10): (c, n+62, s+2046, 1, 0, 1, 1, 0, 1)
T(S11): (c, n+62, s+2046, 1, 0, 1, 1, 1, 0)
```

## After tiling

```text
T(S1): (c/32, n/8, c, n, s, 0, 1, 1, 1, 1, 6)
T(S2): (c/32, n/8, c, n, s, 0, 1, 1, 1, 1, 7)
T(S3): (c/32, n/8, c, n, s, 0, 1, 1, 1, 1, 8)
T(S4): (c/32, n/8, c, n, s, 0, 1, 1, 1, 1, 5)
T(S5): (c/32, zT4, c, n+31, s+1023, 0, 1, 1, 1, 1, 10)
T(S6): (c/32, zT4, c, n+31, s+1023, 1, 0, 0, 1, 1, 4)
T(S7): (c/32, n/8, c, n, s, 0, 1, 1, 1, 1, 9)
T(S8): (c/32, zT4, c, n+31, s+1023, 1, 1, 0, 1, 1, 3)
T(S9): (c/32, zT4, c, n+31, s+1023, 1, 0, 1, 0, 1, 2)
T(S10): (c/32, zT4, c, n+62, s+2046, 1, 0, 1, 1, 0, 1)
T(S11): (c/32, zT4, c, n+62, s+2046, 1, 0, 1, 1, 1, 0)
```

## After intra-tile optimization

```text
T(S1): (c/32, n/8, n, s, c, 0, 1, 1, 1, 1, 6)
T(S2): (c/32, n/8, n, s, c, 0, 1, 1, 1, 1, 7)
T(S3): (c/32, n/8, n, s, c, 0, 1, 1, 1, 1, 8)
T(S4): (c/32, n/8, n, s, c, 0, 1, 1, 1, 1, 5)
T(S5): (c/32, zT4, n+31, s+1023, c, 0, 1, 1, 1, 1, 10)
T(S6): (c/32, zT4, n+31, s+1023, c, 1, 0, 0, 1, 1, 4)
T(S7): (c/32, n/8, n, s, c, 0, 1, 1, 1, 1, 9)
T(S8): (c/32, zT4, n+31, s+1023, c, 1, 1, 0, 1, 1, 3)
T(S9): (c/32, zT4, n+31, s+1023, c, 1, 0, 1, 0, 1, 2)
T(S10): (c/32, zT4, n+62, s+2046, c, 1, 0, 1, 1, 0, 1)
T(S11): (c/32, zT4, n+62, s+2046, c, 1, 0, 1, 1, 1, 0)
```
