# conv2_1 Forward + ReLU NHWC

With `--maxfuse`, the first reduction tile starts from bias. After the last reduction tile for each spatial tile, RVV applies `vfmax.vf` and stores `R`. The convolution result is also available in `O`.

The Pluto output is [tiled.c](tiled.c). Run the command in
[pluto_command.txt](pluto_command.txt) from this directory to reproduce it.
The RVV lowering is in [simple.c](simple.c). The harness and variant metadata
are in [harness/check.c](harness/check.c) and [measurements.csv](measurements.csv).

## Before tiling

```text
T(S1): (n, h, w, k, 0, 0, 0, 0)
T(S2): (n, h, w, k, r, 2r+s, 93r+31s+c, 1)
T(S3): (n, h, w, k, 2, 6, 279, 2)
```

## After tiling

```text
T(S1): (n/32, h/8, w/8, k/512, 0, 0, 0, n, h, w, k, 0, 0, 0, 0)
T(S2): (n/32, h/8, w/8, k/512, r/8, (2r+s)/8, (93r+31s+c)/8, n, h, w, k, r, 2r+s, 93r+31s+c, 1)
T(S3): (n/32, h/8, w/8, k/512, 2, 6, 279, n, h, w, k, 2, 6, 279, 2)
```

## After intra-tile optimization

```text
T(S1): (n/32, h/8, w/8, k/512, 0, 0, 0, n, h, w, 0, 0, 0, k, 0)
T(S2): (n/32, h/8, w/8, k/512, r/8, (2r+s)/8, (93r+31s+c)/8, n, h, w, r, 2r+s, 93r+31s+c, k, 1)
T(S3): (n/32, h/8, w/8, k/512, 2, 6, 279, n, h, w, k, 2, 6, 279, 2)
```
