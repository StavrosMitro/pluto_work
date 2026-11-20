# What unrolling Pluto can produce for the classic NCHW convolution

Written 2026-10-14. The same map as `dse/PLUTO_UNROLL_MAP.md` for the stream
convolution, for the classic loop nest `k, oj, oi, c, r, s` (`conv_nchw.c`):
from (schedule, `tile.sizes`, unroll factor) to the unrolling Pluto really
produces, measured on 141 runs. Every vectorized kernel is based on one of
these Pluto outputs; what Pluto cannot produce comes from `gen_kernels.py`.

## How the runs were made and measured

Pilot layer (C = K = 32, P = Q = 32), tile of `oi` = 16 (two strips per row,
so the tile loop of `oi` can become the dynamic strip loop):

```bash
gcc -E -P -DB=1 -DC=32 -DK=32 -DP=32 -DQ=32 conv_nchw.c -o input.c
# tile.sizes: one number per line, for k oj oi c r s
~/pluto/polycc input.c --pet --noparallel --identity --ufactor=U --debug -o out.c > out.log 2>&1
```

"sk" runs leave out `--identity` (Pluto's own schedule; the tile lines are then
for `k`, `oj`, `oi`, `c`, `2c+r`, `6c+2r+s`). Factor 1 means `--nounrolljam`.
Each folder under `pluto/` has `input.c`, `tile.sizes`, `out.c`, `out.log` and
the exact command in `command.txt`. All 141 outputs give the reference
checksum (-6895.0).

The tool is `pluto_probe.py`, the same measurement as for the stream:
counters on every vector-loop body, the body that does most of the work gives
(Uk, Up, Uc, Ur, Us), where **Up is the number of output rows `oj` in that
body**, and a run-time check that every output element gets its terms in `c`,
`r`, `s` order.

## Summary

### What the tile sizes do with `--identity`

- **The tiles of `k` and `oj` decide which of the two is unrolled.** Measured
  for factors 3, 4 and 5 with the tile of `c` = 1 (main body (Uk, Up)):

  | tile of `k` \ tile of `oj` | 1 | 2 | U |
  |---|---|---|---|
  | 1 | (U, U) | (U, 1) | (U, U) |
  | 2 | (1, U) | (1, 1) | (1, 1) |
  | U | (1, U) | (U, 1) | (U, U) |

  So with tile 1 both are unrolled (the stream rule "`k` is always unrolled,
  tile 1 too" now holds for `oj` as well, which gives U x U sums), and a tile
  of 2, below the factor, switches a loop off: that tile holds 2 values, the
  unrolled body never runs and the leftover loop does the work one at a time.
  The settings used for each family:
  - `1 2 16 . 3 3` (tile of `oj` = 2): only `k` unrolled, (U, 1, 1, 1, 1);
  - `2 1 16 . 3 3` (tile of `k` = 2): only `oj` unrolled, (1, U, ., ., .);
  - `1 1 16 . 3 3`: both, (U, U, ., ., .);
  - `2 2 16 . 3 3`: nothing.
  With factor 2 the tile of 2 is not below the factor, so it switches nothing
  off: Uk = 2 alone is not reachable.
- **A tile of `k` above 1 puts the `k` point loop inside `c`** (loop order
  `k-blocks, oj, strip, c, k, ...`).
- **`c` is unrolled when its tile is at least the factor, but only when `oj` is
  unrolled too.** With the tile of `oj` = 2 the `c` unroll sits in the body that
  never runs.
- **`r` and `s`** get the factor only where it is real (2 or 3); from 4 up their
  unrolled bodies never run. The vectorization writes the 9 taps out anyway.
- **Where the sums can stay in registers across `c`.** With tile of `c` = 1 and a
  tile above 1 on `oj` or `k`, the
  `oj` (or `k`) point loop ends up inside `c`, so the sums are loaded and stored
  once per channel. With tile of `c` = 32 the order is `k, oj, c` and the sums
  stay in registers over all 32 channels.
- **One factor for every loop, at most 15**, as for the stream.
- **Pluto does not count registers across loops.** Its cost (31 - 2U) is per
  loop, so it accepts (U, U) with U^2 sums: from U = 6 up (36 sums) nothing of
  that can be vectorized with the sums in registers.

### What Pluto can produce

| Unrolling (Uk, Up, Uc) | Setting (`tile.sizes` k oj oi c r s) | Sums | Fits |
|---|---|---|---|
| (U, 1, 1) for U = 3 to 15 | `1 2 16 1 3 3` or `1 2 16 32 3 3` or `U 2 16 . 3 3` | U | U <= 31 at m1, 15 at m2, 7 at m4, 3 at m8 |
| (1, U, 1) for U = 2 to 15 | `2 1 16 1 3 3` or `U 1 16 1 3 3` | U | same |
| (1, U, U) for U = 2 to 5 | `2 1 16 U 3 3` or `2 1 16 32 3 3` | U | same |
| (U, U, 1) for U = 2 to 15 | `1 1 16 1 3 3`, `1 U 16 1 3 3`, `U U 16 1 3 3` | U^2 | only U <= 5 |
| (U, U, U) for U = 2 to 5 | `1 1 16 U 3 3` or `1 1 16 32 3 3` | U^2 | only U <= 5 |
| (1, 1, 1) | factor 1, or `2 2 16 . 3 3` | 1 | all |
| Pluto's own schedule | `1 1 16 32 65 193` or `U 1 16 32 65 193`, factor 1, 2, 3, 8 | 1 | `s` unrolled only (2 or 3) |
| Pluto's own schedule | `U U 16 32 65 193` | U^2 | (2,2), (3,3), (8,8) |
| Pluto's own schedule | `1 U 16 32 65 193` | U | (1,2), (1,3), (1,8) |

### What Pluto cannot produce (taken from `gen_kernels.py --set missing`)

- **Uk or Up from 16 to 31.** Pluto stops at 15.
- **Uk = 2 alone.** At factor 2 a tile of 2 does not switch `oj` off.
- **Different factors on `k` and `oj`**, for example (4, 2) or (2, 8): one
  factor for every loop. The script writes every pair with Uk != Up and
  Uk x Up <= 31.
- **`c` unrolled without `oj`**: (1, 1, Uc) and (Uk, 1, Uc), the same set as
  for the stream.

### The tile sweep (step 2) and unroll-jam on it (step 4)

The 48 folders of `step2_tiles/` (Pluto's own schedule, tile of `oi` = VLMAX)
hold only three different `out.c`: tile 8, tile 16, and the whole row (every
VLMAX from 32 up, because `oi` has 32 iterations). Unroll-jam on them
(`out_unrolled_u{2,3,4,8}.c`, `out_unrolled.c`) behaves as for the stream:
only `s` is unrolled (2 + 1 leftover, all 3, or a body that never runs), all
240 outputs give the checksum. Details: `step2_tiles/results_unrolled_factors.tsv`.

## Every run

| Run | `tile.sizes` (k oj oi c r s) | Factor | Main body (Uk, Up, Uc, Ur, Us) | Share | Other bodies | Loop order | `k` outside `c` | Order kept | Statements in file | Vectorized as |
|---|---|---|---|---|---|---|---|---|---|---|
| `id_k1_p1_c1_u1` | `1 1 16 1 3 3` | 1 | (1, 1, 1, 1, 1) | 100% | - | k oj strip c r s oi | yes | yes | 1 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p1_c32_u1` | `1 1 16 32 3 3` | 1 | (1, 1, 1, 1, 1) | 100% | - | k oj strip c r s oi | yes | yes | 1 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p1_c1_u2` | `1 1 16 1 3 3` | 2 | (2, 2, 1, 2, 2) | 44% | (2,2,1,1,1) 33%; (2,2,1,2,1) 22% | k oj strip c r s oi | yes | no | 31 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p1_c2_u2` | `1 1 16 2 3 3` | 2 | (2, 2, 2, 2, 2) | 44% | (2,2,2,1,1) 33%; (2,2,2,2,1) 22% | k oj strip c-blocks c r s oi | yes | no | 63 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p1_c32_u2` | `1 1 16 32 3 3` | 2 | (2, 2, 2, 2, 2) | 44% | (2,2,2,1,1) 33%; (2,2,2,2,1) 22% | k oj strip c r s oi | yes | no | 63 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p2_c1_u2` | `1 2 16 1 3 3` | 2 | (2, 2, 1, 2, 2) | 44% | (2,2,1,1,1) 33%; (2,2,1,2,1) 22% | k oj-blocks strip c oj r s oi | yes | no | 62 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p2_c2_u2` | `1 2 16 2 3 3` | 2 | (2, 2, 2, 2, 2) | 44% | (2,2,2,1,1) 33%; (2,2,2,2,1) 22% | k oj-blocks strip c-blocks oj c r s oi | yes | no | 126 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p2_c32_u2` | `1 2 16 32 3 3` | 2 | (2, 2, 2, 2, 2) | 44% | (2,2,2,1,1) 33%; (2,2,2,2,1) 22% | k oj-blocks strip oj c r s oi | yes | no | 63 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p1_c1_u2` | `2 1 16 1 3 3` | 2 | (1, 2, 1, 2, 2) | 44% | (1,2,1,1,1) 33%; (1,2,1,2,1) 22% | k-blocks oj strip c k r s oi | no | no | 30 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p1_c2_u2` | `2 1 16 2 3 3` | 2 | (1, 2, 2, 2, 2) | 44% | (1,2,2,1,1) 33%; (1,2,2,2,1) 22% | k-blocks oj strip c-blocks k c r s oi | no | no | 62 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p1_c32_u2` | `2 1 16 32 3 3` | 2 | (1, 2, 2, 2, 2) | 44% | (1,2,2,1,1) 33%; (1,2,2,2,1) 22% | k-blocks oj strip k c r s oi | yes | no | 31 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c1_u2` | `2 2 16 1 3 3` | 2 | (2, 2, 1, 2, 2) | 44% | (2,2,1,1,1) 33%; (2,2,1,2,1) 22% | k-blocks oj-blocks strip c k oj r s oi | no | no | 62 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c2_u2` | `2 2 16 2 3 3` | 2 | (2, 2, 2, 2, 2) | 44% | (2,2,2,1,1) 33%; (2,2,2,2,1) 22% | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | no | 126 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c32_u2` | `2 2 16 32 3 3` | 2 | (2, 2, 2, 2, 2) | 44% | (2,2,2,1,1) 33%; (2,2,2,2,1) 22% | k-blocks oj-blocks strip k oj c r s oi | yes | no | 63 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p1_c1_u3` | `1 1 16 1 3 3` | 3 | (3, 3, 1, 3, 3) | 88% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6% | k oj strip c r s oi | yes | no | 121 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p1_c32_u3` | `1 1 16 32 3 3` | 3 | (3, 3, 3, 3, 3) | 82% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6%; (3,3,1,1,1) 5% | k oj strip c r s oi | yes | no | 364 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p1_c3_u3` | `1 1 16 3 3 3` | 3 | (3, 3, 3, 3, 3) | 82% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6%; (3,3,1,1,1) 5% | k oj strip c-blocks c r s oi | yes | no | 364 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p2_c1_u3` | `1 2 16 1 3 3` | 3 | (3, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip c oj r s oi | yes | yes | 242 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p2_c32_u3` | `1 2 16 32 3 3` | 3 | (3, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip oj c r s oi | yes | yes | 364 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p2_c3_u3` | `1 2 16 3 3 3` | 3 | (3, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip c-blocks oj c r s oi | yes | yes | 728 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p3_c1_u3` | `1 3 16 1 3 3` | 3 | (3, 3, 1, 3, 3) | 88% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6% | k oj-blocks strip c oj r s oi | yes | no | 242 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p3_c32_u3` | `1 3 16 32 3 3` | 3 | (3, 3, 3, 3, 3) | 82% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6%; (3,3,1,1,1) 5% | k oj-blocks strip oj c r s oi | yes | no | 364 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p3_c3_u3` | `1 3 16 3 3 3` | 3 | (3, 3, 3, 3, 3) | 82% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6%; (3,3,1,1,1) 5% | k oj-blocks strip c-blocks oj c r s oi | yes | no | 728 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k2_p1_c1_u3` | `2 1 16 1 3 3` | 3 | (1, 3, 1, 3, 3) | 94% | (1,1,1,1,1) 6% | k-blocks oj strip c k r s oi | no | no | 80 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p1_c32_u3` | `2 1 16 32 3 3` | 3 | (1, 3, 3, 3, 3) | 88% | (1,1,1,1,1) 6%; (1,3,1,1,1) 6% | k-blocks oj strip k c r s oi | yes | no | 121 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p1_c3_u3` | `2 1 16 3 3 3` | 3 | (1, 3, 3, 3, 3) | 88% | (1,1,1,1,1) 6%; (1,3,1,1,1) 6% | k-blocks oj strip c-blocks k c r s oi | no | no | 242 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c1_u3` | `2 2 16 1 3 3` | 3 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 242 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c32_u3` | `2 2 16 32 3 3` | 3 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 364 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c3_u3` | `2 2 16 3 3 3` | 3 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 728 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p3_c1_u3` | `2 3 16 1 3 3` | 3 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 242 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p3_c32_u3` | `2 3 16 32 3 3` | 3 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 364 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p3_c3_u3` | `2 3 16 3 3 3` | 3 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 728 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k3_p1_c1_u3` | `3 1 16 1 3 3` | 3 | (1, 3, 1, 3, 3) | 94% | (1,1,1,1,1) 6% | k-blocks oj strip c k r s oi | no | no | 80 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k3_p1_c32_u3` | `3 1 16 32 3 3` | 3 | (1, 3, 3, 3, 3) | 88% | (1,1,1,1,1) 6%; (1,3,1,1,1) 6% | k-blocks oj strip k c r s oi | yes | no | 121 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k3_p1_c3_u3` | `3 1 16 3 3 3` | 3 | (1, 3, 3, 3, 3) | 88% | (1,1,1,1,1) 6%; (1,3,1,1,1) 6% | k-blocks oj strip c-blocks k c r s oi | no | no | 242 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k3_p2_c1_u3` | `3 2 16 1 3 3` | 3 | (3, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip c k oj r s oi | no | yes | 242 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k3_p2_c32_u3` | `3 2 16 32 3 3` | 3 | (3, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 364 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k3_p2_c3_u3` | `3 2 16 3 3 3` | 3 | (3, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 728 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k3_p3_c1_u3` | `3 3 16 1 3 3` | 3 | (3, 3, 1, 3, 3) | 88% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6% | k-blocks oj-blocks strip c k oj r s oi | no | no | 242 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k3_p3_c32_u3` | `3 3 16 32 3 3` | 3 | (3, 3, 3, 3, 3) | 82% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6%; (3,3,1,1,1) 5% | k-blocks oj-blocks strip k oj c r s oi | yes | no | 364 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k3_p3_c3_u3` | `3 3 16 3 3 3` | 3 | (3, 3, 3, 3, 3) | 82% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6%; (3,3,1,1,1) 5% | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | no | 728 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p1_c1_u4` | `1 1 16 1 3 3` | 4 | (4, 4, 1, 1, 1) | 100% | - | k oj strip c r s oi | yes | yes | 341 | m1 ld, m1 sl |
| `id_k1_p1_c32_u4` | `1 1 16 32 3 3` | 4 | (4, 4, 4, 1, 1) | 100% | - | k oj strip c r s oi | yes | no | 1365 | m1 ld, m1 sl |
| `id_k1_p1_c4_u4` | `1 1 16 4 3 3` | 4 | (4, 4, 4, 1, 1) | 100% | - | k oj strip c-blocks c r s oi | yes | no | 1365 | m1 ld, m1 sl |
| `id_k1_p2_c1_u4` | `1 2 16 1 3 3` | 4 | (4, 1, 1, 1, 1) | 100% | - | k oj-blocks strip c oj r s oi | yes | yes | 682 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p2_c32_u4` | `1 2 16 32 3 3` | 4 | (4, 1, 1, 1, 1) | 100% | - | k oj-blocks strip oj c r s oi | yes | yes | 1365 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p2_c4_u4` | `1 2 16 4 3 3` | 4 | (4, 1, 1, 1, 1) | 100% | - | k oj-blocks strip c-blocks oj c r s oi | yes | yes | 2730 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k1_p4_c1_u4` | `1 4 16 1 3 3` | 4 | (4, 4, 1, 1, 1) | 100% | - | k oj-blocks strip c oj r s oi | yes | yes | 682 | m1 ld, m1 sl |
| `id_k1_p4_c32_u4` | `1 4 16 32 3 3` | 4 | (4, 4, 4, 1, 1) | 100% | - | k oj-blocks strip oj c r s oi | yes | no | 1365 | m1 ld, m1 sl |
| `id_k1_p4_c4_u4` | `1 4 16 4 3 3` | 4 | (4, 4, 4, 1, 1) | 100% | - | k oj-blocks strip c-blocks oj c r s oi | yes | no | 2730 | m1 ld, m1 sl |
| `id_k2_p1_c1_u4` | `2 1 16 1 3 3` | 4 | (1, 4, 1, 1, 1) | 100% | - | k-blocks oj strip c k r s oi | no | yes | 170 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p1_c32_u4` | `2 1 16 32 3 3` | 4 | (1, 4, 4, 1, 1) | 100% | - | k-blocks oj strip k c r s oi | yes | no | 341 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p1_c4_u4` | `2 1 16 4 3 3` | 4 | (1, 4, 4, 1, 1) | 100% | - | k-blocks oj strip c-blocks k c r s oi | no | no | 682 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c1_u4` | `2 2 16 1 3 3` | 4 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 682 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c32_u4` | `2 2 16 32 3 3` | 4 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 1365 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c4_u4` | `2 2 16 4 3 3` | 4 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 2730 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p4_c1_u4` | `2 4 16 1 3 3` | 4 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 682 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p4_c32_u4` | `2 4 16 32 3 3` | 4 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 1365 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p4_c4_u4` | `2 4 16 4 3 3` | 4 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 2730 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k4_p1_c1_u4` | `4 1 16 1 3 3` | 4 | (1, 4, 1, 1, 1) | 100% | - | k-blocks oj strip c k r s oi | no | yes | 170 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k4_p1_c32_u4` | `4 1 16 32 3 3` | 4 | (1, 4, 4, 1, 1) | 100% | - | k-blocks oj strip k c r s oi | yes | no | 341 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k4_p1_c4_u4` | `4 1 16 4 3 3` | 4 | (1, 4, 4, 1, 1) | 100% | - | k-blocks oj strip c-blocks k c r s oi | no | no | 682 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k4_p2_c1_u4` | `4 2 16 1 3 3` | 4 | (4, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 682 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k4_p2_c32_u4` | `4 2 16 32 3 3` | 4 | (4, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 1365 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k4_p2_c4_u4` | `4 2 16 4 3 3` | 4 | (4, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 2730 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `id_k4_p4_c1_u4` | `4 4 16 1 3 3` | 4 | (4, 4, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 682 | m1 ld, m1 sl |
| `id_k4_p4_c32_u4` | `4 4 16 32 3 3` | 4 | (4, 4, 4, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | no | 1365 | m1 ld, m1 sl |
| `id_k4_p4_c4_u4` | `4 4 16 4 3 3` | 4 | (4, 4, 4, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | no | 2730 | m1 ld, m1 sl |
| `id_k1_p1_c1_u5` | `1 1 16 1 3 3` | 5 | (5, 5, 1, 1, 1) | 88% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6% | k oj strip c r s oi | yes | yes | 781 | m1 ld, m1 sl |
| `id_k1_p1_c32_u5` | `1 1 16 32 3 3` | 5 | (5, 5, 5, 1, 1) | 82% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6%; (5,5,1,1,1) 5% | k oj strip c r s oi | yes | no | 3906 | m1 ld, m1 sl |
| `id_k1_p1_c5_u5` | `1 1 16 5 3 3` | 5 | (5, 5, 5, 1, 1) | 82% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6%; (5,5,1,1,1) 5% | k oj strip c-blocks c r s oi | yes | no | 3906 | m1 ld, m1 sl |
| `id_k1_p2_c1_u5` | `1 2 16 1 3 3` | 5 | (5, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip c oj r s oi | yes | yes | 1562 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p2_c32_u5` | `1 2 16 32 3 3` | 5 | (5, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip oj c r s oi | yes | yes | 3906 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p2_c5_u5` | `1 2 16 5 3 3` | 5 | (5, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip c-blocks oj c r s oi | yes | yes | 7812 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p5_c1_u5` | `1 5 16 1 3 3` | 5 | (5, 5, 1, 1, 1) | 88% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6% | k oj-blocks strip c oj r s oi | yes | yes | 1562 | m1 ld, m1 sl |
| `id_k1_p5_c32_u5` | `1 5 16 32 3 3` | 5 | (5, 5, 5, 1, 1) | 82% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6%; (5,5,1,1,1) 5% | k oj-blocks strip oj c r s oi | yes | no | 3906 | m1 ld, m1 sl |
| `id_k1_p5_c5_u5` | `1 5 16 5 3 3` | 5 | (5, 5, 5, 1, 1) | 82% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6%; (5,5,1,1,1) 5% | k oj-blocks strip c-blocks oj c r s oi | yes | no | 7812 | m1 ld, m1 sl |
| `id_k2_p1_c1_u5` | `2 1 16 1 3 3` | 5 | (1, 5, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj strip c k r s oi | no | yes | 312 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k2_p1_c32_u5` | `2 1 16 32 3 3` | 5 | (1, 5, 5, 1, 1) | 88% | (1,1,1,1,1) 6%; (1,5,1,1,1) 6% | k-blocks oj strip k c r s oi | yes | no | 781 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k2_p1_c5_u5` | `2 1 16 5 3 3` | 5 | (1, 5, 5, 1, 1) | 88% | (1,1,1,1,1) 6%; (1,5,1,1,1) 6% | k-blocks oj strip c-blocks k c r s oi | no | no | 1562 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k2_p2_c1_u5` | `2 2 16 1 3 3` | 5 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 1562 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c32_u5` | `2 2 16 32 3 3` | 5 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 3906 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p2_c5_u5` | `2 2 16 5 3 3` | 5 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 7812 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p5_c1_u5` | `2 5 16 1 3 3` | 5 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 1562 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p5_c32_u5` | `2 5 16 32 3 3` | 5 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 3906 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k2_p5_c5_u5` | `2 5 16 5 3 3` | 5 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 7812 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `id_k5_p1_c1_u5` | `5 1 16 1 3 3` | 5 | (1, 5, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj strip c k r s oi | no | yes | 312 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k5_p1_c32_u5` | `5 1 16 32 3 3` | 5 | (1, 5, 5, 1, 1) | 88% | (1,1,1,1,1) 6%; (1,5,1,1,1) 6% | k-blocks oj strip k c r s oi | yes | no | 781 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k5_p1_c5_u5` | `5 1 16 5 3 3` | 5 | (1, 5, 5, 1, 1) | 88% | (1,1,1,1,1) 6%; (1,5,1,1,1) 6% | k-blocks oj strip c-blocks k c r s oi | no | no | 1562 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k5_p2_c1_u5` | `5 2 16 1 3 3` | 5 | (5, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip c k oj r s oi | no | yes | 1562 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k5_p2_c32_u5` | `5 2 16 32 3 3` | 5 | (5, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 3906 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k5_p2_c5_u5` | `5 2 16 5 3 3` | 5 | (5, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 7812 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k5_p5_c1_u5` | `5 5 16 1 3 3` | 5 | (5, 5, 1, 1, 1) | 88% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6% | k-blocks oj-blocks strip c k oj r s oi | no | yes | 1562 | m1 ld, m1 sl |
| `id_k5_p5_c32_u5` | `5 5 16 32 3 3` | 5 | (5, 5, 5, 1, 1) | 82% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6%; (5,5,1,1,1) 5% | k-blocks oj-blocks strip k oj c r s oi | yes | no | 3906 | m1 ld, m1 sl |
| `id_k5_p5_c5_u5` | `5 5 16 5 3 3` | 5 | (5, 5, 5, 1, 1) | 82% | (1,1,1,1,1) 6%; (5,1,1,1,1) 6%; (5,5,1,1,1) 5% | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | no | 7812 | m1 ld, m1 sl |
| `id_k1_p1_c1_u6` | `1 1 16 1 3 3` | 6 | (6, 6, 1, 1, 1) | 88% | (1,1,1,1,1) 6%; (6,1,1,1,1) 6% | k oj strip c r s oi | yes | yes | 1555 | nothing fits (more sums than registers) |
| `id_k1_p2_c1_u6` | `1 2 16 1 3 3` | 6 | (6, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip c oj r s oi | yes | yes | 3110 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p2_c32_u6` | `1 2 16 32 3 3` | 6 | (6, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip oj c r s oi | yes | yes | 9331 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p2_c6_u6` | `1 2 16 6 3 3` | 6 | (6, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip c-blocks oj c r s oi | yes | yes | 18662 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k2_p1_c1_u6` | `2 1 16 1 3 3` | 6 | (1, 6, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj strip c k r s oi | no | yes | 518 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k6_p2_c1_u6` | `6 2 16 1 3 3` | 6 | (6, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip c k oj r s oi | no | yes | 3110 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k6_p2_c32_u6` | `6 2 16 32 3 3` | 6 | (6, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 9331 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k6_p2_c6_u6` | `6 2 16 6 3 3` | 6 | (6, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 18662 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p1_c1_u7` | `1 1 16 1 3 3` | 7 | (7, 7, 1, 1, 1) | 77% | (1,1,1,1,1) 12%; (7,1,1,1,1) 11% | k oj strip c r s oi | yes | yes | 2801 | nothing fits (more sums than registers) |
| `id_k1_p2_c1_u7` | `1 2 16 1 3 3` | 7 | (7, 1, 1, 1, 1) | 88% | (1,1,1,1,1) 12% | k oj-blocks strip c oj r s oi | yes | yes | 5602 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p2_c32_u7` | `1 2 16 32 3 3` | 7 | (7, 1, 1, 1, 1) | 88% | (1,1,1,1,1) 12% | k oj-blocks strip oj c r s oi | yes | yes | 19608 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p2_c7_u7` | `1 2 16 7 3 3` | 7 | (7, 1, 1, 1, 1) | 88% | (1,1,1,1,1) 12% | k oj-blocks strip c-blocks oj c r s oi | yes | yes | 39216 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k2_p1_c1_u7` | `2 1 16 1 3 3` | 7 | (1, 7, 1, 1, 1) | 88% | (1,1,1,1,1) 12% | k-blocks oj strip c k r s oi | no | yes | 800 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k7_p2_c1_u7` | `7 2 16 1 3 3` | 7 | (7, 1, 1, 1, 1) | 88% | (1,1,1,1,1) 12% | k-blocks oj-blocks strip c k oj r s oi | no | yes | 5602 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k7_p2_c32_u7` | `7 2 16 32 3 3` | 7 | (7, 1, 1, 1, 1) | 88% | (1,1,1,1,1) 12% | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 19608 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k7_p2_c7_u7` | `7 2 16 7 3 3` | 7 | (7, 1, 1, 1, 1) | 88% | (1,1,1,1,1) 12% | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 39216 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl |
| `id_k1_p1_c1_u8` | `1 1 16 1 3 3` | 8 | (8, 8, 1, 1, 1) | 100% | - | k oj strip c r s oi | yes | yes | 4681 | nothing fits (more sums than registers) |
| `id_k1_p2_c1_u8` | `1 2 16 1 3 3` | 8 | (8, 1, 1, 1, 1) | 100% | - | k oj-blocks strip c oj r s oi | yes | yes | 9362 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p2_c32_u8` | `1 2 16 32 3 3` | 8 | (8, 1, 1, 1, 1) | 100% | - | k oj-blocks strip oj c r s oi | yes | yes | 37449 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p2_c8_u8` | `1 2 16 8 3 3` | 8 | (8, 1, 1, 1, 1) | 100% | - | k oj-blocks strip c-blocks oj c r s oi | yes | yes | 74898 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p8_c1_u8` | `1 8 16 1 3 3` | 8 | (8, 8, 1, 1, 1) | 100% | - | k oj-blocks strip c oj r s oi | yes | yes | 9362 | nothing fits (more sums than registers) |
| `id_k2_p1_c1_u8` | `2 1 16 1 3 3` | 8 | (1, 8, 1, 1, 1) | 100% | - | k-blocks oj strip c k r s oi | no | yes | 1170 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k8_p2_c1_u8` | `8 2 16 1 3 3` | 8 | (8, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c k oj r s oi | no | yes | 9362 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k8_p2_c32_u8` | `8 2 16 32 3 3` | 8 | (8, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 37449 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k8_p2_c8_u8` | `8 2 16 8 3 3` | 8 | (8, 1, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip c-blocks k oj c r s oi | no | yes | 74898 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k12_p2_c1_u12` | `12 2 16 1 3 3` | 12 | (12, 1, 1, 1, 1) | 75% | (1,1,1,1,1) 25% | k-blocks oj-blocks strip c k oj r s oi | no | yes | 45242 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k1_p1_c1_u12` | `1 1 16 1 3 3` | 12 | (12, 12, 1, 1, 1) | 56% | (1,1,1,1,1) 25%; (12,1,1,1,1) 19% | k oj strip c r s oi | yes | yes | 22621 | nothing fits (more sums than registers) |
| `id_k1_p2_c1_u12` | `1 2 16 1 3 3` | 12 | (12, 1, 1, 1, 1) | 75% | (1,1,1,1,1) 25% | k oj-blocks strip c oj r s oi | yes | yes | 45242 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k2_p1_c1_u12` | `2 1 16 1 3 3` | 12 | (1, 12, 1, 1, 1) | 75% | (1,1,1,1,1) 25% | k-blocks oj strip c k r s oi | no | yes | 3770 | m1 ld, m2 ld, m1 sl, m2 sl |
| `id_k15_p2_c1_u15` | `15 2 16 1 3 3` | 15 | (15, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj-blocks strip c k oj r s oi | no | yes | 108482 | m1 ld, m2 ld, m1 sl |
| `id_k1_p1_c1_u15` | `1 1 16 1 3 3` | 15 | (15, 15, 1, 1, 1) | 88% | (1,1,1,1,1) 6%; (15,1,1,1,1) 6% | k oj strip c r s oi | yes | yes | 54241 | nothing fits (more sums than registers) |
| `id_k1_p2_c1_u15` | `1 2 16 1 3 3` | 15 | (15, 1, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip c oj r s oi | yes | yes | 108482 | m1 ld, m2 ld, m1 sl |
| `id_k2_p1_c1_u15` | `2 1 16 1 3 3` | 15 | (1, 15, 1, 1, 1) | 94% | (1,1,1,1,1) 6% | k-blocks oj strip c k r s oi | no | yes | 7232 | m1 ld, m2 ld, m1 sl |
| `sk_k1_p1_c32_u1` | `1 1 16 32 65 193` | 1 | (1, 1, 1, 1, 1) | 100% | - | k oj strip c r s oi | yes | yes | 1 | m1 ld, m2 ld, m4 ld, m8 ld |
| `sk_k1_p1_c32_u2` | `1 1 16 32 65 193` | 2 | (1, 1, 1, 1, 2) | 67% | (1,1,1,1,1) 33% | k oj strip c r s oi | yes | yes | 3 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `sk_k1_p2_c32_u2` | `1 2 16 32 65 193` | 2 | (1, 2, 1, 1, 2) | 67% | (1,2,1,1,1) 33% | k oj-blocks strip oj c r s oi | yes | yes | 7 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `sk_k2_p1_c32_u2` | `2 1 16 32 65 193` | 2 | (1, 1, 1, 1, 2) | 67% | (1,1,1,1,1) 33% | k-blocks oj strip k c r s oi | yes | yes | 3 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `sk_k2_p2_c32_u2` | `2 2 16 32 65 193` | 2 | (2, 2, 1, 1, 2) | 67% | (2,2,1,1,1) 33% | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 15 | m1 ld, m2 ld, m4 ld, m1 sl, m2 sl, m4 sl |
| `sk_k1_p1_c32_u3` | `1 1 16 32 65 193` | 3 | (1, 1, 1, 1, 3) | 100% | - | k oj strip c r s oi | yes | yes | 4 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `sk_k1_p3_c32_u3` | `1 3 16 32 65 193` | 3 | (1, 3, 1, 1, 3) | 94% | (1,1,1,1,1) 6% | k oj-blocks strip oj c r s oi | yes | yes | 13 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `sk_k3_p1_c32_u3` | `3 1 16 32 65 193` | 3 | (1, 1, 1, 1, 3) | 100% | - | k-blocks oj strip k c r s oi | yes | yes | 4 | m1 ld, m2 ld, m4 ld, m8 ld, m1 sl, m2 sl, m4 sl |
| `sk_k3_p3_c32_u3` | `3 3 16 32 65 193` | 3 | (3, 3, 1, 1, 3) | 88% | (1,1,1,1,1) 6%; (3,1,1,1,1) 6% | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 40 | m1 ld, m2 ld, m1 sl, m2 sl |
| `sk_k1_p1_c32_u8` | `1 1 16 32 65 193` | 8 | (1, 1, 1, 1, 1) | 100% | - | k oj strip c r s oi | yes | yes | 9 | m1 ld, m2 ld, m4 ld, m8 ld |
| `sk_k1_p8_c32_u8` | `1 8 16 32 65 193` | 8 | (1, 8, 1, 1, 1) | 100% | - | k oj-blocks strip oj c r s oi | yes | yes | 73 | m1 ld, m2 ld |
| `sk_k8_p1_c32_u8` | `8 1 16 32 65 193` | 8 | (1, 1, 1, 1, 1) | 100% | - | k-blocks oj strip k c r s oi | yes | yes | 9 | m1 ld, m2 ld, m4 ld, m8 ld |
| `sk_k8_p8_c32_u8` | `8 8 16 32 65 193` | 8 | (8, 8, 1, 1, 1) | 100% | - | k-blocks oj-blocks strip k oj c r s oi | yes | yes | 585 | nothing fits (more sums than registers) |
