# Stride-2 NHWC: Pluto cache tiles and RVV register blocks

**Ready for manual board checks (2026-11-05).** Four Pluto/native full-output checks passed; 21/21 Spike binary-VLEN runs passed, with 204 eligible kernel-VLEN checks and two datasets. FPGA ISA/link/set-footprint audit passed for 7 full and 7 short binaries. See [readiness](../../../../../artifacts/conv/nhwc_s2/build/READINESS.json) and [first board runs](BOARD_RUNS.md).

ResNet-18 **layer4.0.conv1**, FP32, N=1, C=256, K=512, input 14x14 -> output 7x7, kernel 3x3, stride 2, pad 1. Vector axis: output channels k.

## Current pipeline

```text
conv_nhwc_s2.c: k -> oj -> oi -> r -> s -> c, one SCoP statement
    | stock Pluto --pet --noparallel --identity --nounrolljam
    | tile.sizes = TK 1 1 3 3 256
pluto/tk{128,64,32,512}/out.c: k tile -> oj -> oi -> r -> s -> c -> vector k
    | pluto2rvv.py: parse schedule, register-block pixels, RVV strip inside tile
kernels/<group>/: 16 kernels plus table.c
    | common main.c / ref_data0.h / build scripts
build/<group>.spike and build/fpga/nhwc_s2_<group>.fpga.bin
```

**Cache tiling comes only from Pluto and tile.sizes.** There is no manual kt loop in the input. Pluto never performs unroll-and-jam. The new script adds pixel register blocks and interchanges the independent k strip around the unchanged r/s/c reduction loops, preserving the term order of each output. It copies the Pluto cache-tile loop and its bounds; unsupported schedules stop explicitly.

Bias initialization is outside the scalar SCoP, so the convolution has one statement. RVV initializes its accumulators directly from the bias vector, copying it to the other sum registers. It stores each output once. `vsetvli` and bias initialization are inside the k strip, outside r/s/c. The stride is taken from the parsed input expression `I[0][2*oj+r][2*oi+s][c]`.

Both native checksum and full elementwise checks passed for all four Pluto outputs: `checksum 97.0 reference 97.0`. Each source/output/schedule/command is retained under `pluto/`; no scratch directory is required to reproduce it.

## Groups and LLC

| Group | Weight layout | TK | Weight tile | Role |
|---|---|---:|---:|---|
| l4c1_tk512 | RSCK (one packed tile is identical) | 512 | 4.5 MiB | Untiled baseline |
| l4c1_tk128_pack / _rsck | packed / RSCK | 128 | 1.125 MiB | Largest selected fitting tile / conflict control |
| l4c1_tk64_pack / _rsck | packed / RSCK | 64 | 576 KiB | Smaller fitting tile / conflict control |
| l4c1_tk32_pack / _rsck | packed / RSCK | 32 | 288 KiB | Smaller fitting tile / conflict control |

The LLC is 2 MiB, 8 ways: 256 KiB per way, with 64-byte lines in L2 bitstreams and 128-byte lines in L4. Padded I is 256 KiB, O is 98 KiB, W is 4.5 MiB.

In ordinary RSCK each k tile consists of 2304 segments spaced 2048 bytes apart. The segment set groups retain 18 distinct weight lines per set, above the 8 ways, for every selected TK. A smaller TK alone does not solve these set conflicts. In packed `[K/TK][3][3][C][TK]`, each tile is contiguous. The approximate peak weight occupancy is 5/3/2 lines per set for TK128/64/32, leaving room for the input/output working data. With actual FPGA ELF addresses, the complete modeled data footprint (full padded I plus active W/O/bias tile) peaks at 7/5/4 lines per set for packed TK128/64/32 and 20 for RSCK, for both line sizes. Code and stack are outside this footprint bound. TK256 needs 2.25 MiB of weights and is excluded. These are working-set/set-mapping estimates, not measured cache-miss claims.

The same WAT macro selects both layouts; all 48 packed/RSCK kernel-body pairs are identical. Packing and padding are done before timing. The measured interval is the kernel, including its bias loads, not end-to-end packing cost. Packing copies 4.5 MiB and should be evaluated separately for training updates/inference reuse.

A small TK can reduce vector utilization: VLEN8192 has 256 FP32 elements at m1, so TK128 fills at most 50%. Input-channel blocking for large VLEN remains a future experiment.

## Register-block selection

Enumerate output blocks Up,Uq in 1..7. A block fits if `(Up*Uq + weight_buffers)*LMUL <= 32`. First prefer the fewest blocks, `ceil(7/Up)*ceil(7/Uq)`; then the greatest register use. Keep tied spatial shapes. No scalar-only unroll sweep.

| LMUL | ld blocks | db blocks |
|---:|---|---|
| 1 | 4x7, 7x4 | 4x7, 7x4 |
| 2 | 2x7, 7x2 | 2x7, 7x2 |
| 4 | 1x7, 7x1 | 2x3, 3x2 |
| 8 | 1x3, 3x1 | 1x2, 2x1 |

There are 16 kernels/group, 7 groups, **112 generated kernels**. Up to four rectangular regions cover main blocks and tail rows/columns. `ld` uses one weight vector. `db` unrolls c by two and issues the next weight load after the first FMA on the previous weight. Both use scalar inputs and unit-stride weight vectors, with no spatial slides.

`kernels/manifest.json` links each source to its parsed Pluto output and records every register region. `kernels/selection.csv` records fitting candidates and the selection decision. `STATIC_AUDIT.json` records provenance/register checks and matched packed/RSCK bodies.

## Reproduction and validation

```sh
python3 nhwc_s2/run_pluto.py
python3 nhwc_s2/pluto2rvv.py
bash nhwc_s2/build_spike.sh
bash nhwc_s2/run_spike.sh 256 1024 4096
bash nhwc_s2/build_fpga.sh
```

One Pluto/GCC/compiler process at a time, with a 2 GiB address-space limit and a code-size guard before native compilation. Stock ~/pluto and ~/ara are unchanged. Spike runs at most two simulations concurrently, with a 300-second deadline per binary-VLEN.

Spike checks dataset 0 and deterministic random data against an independent scalar convolution, element by element, and validates the existing board reference table. Larger LMULs are skipped only when the preceding LMUL already covers TK. Spike cycle-CSR values are instruction indicators, not FPGA cycle measurements or evidence of LLC performance.

The matrix exercised 104 distinct kernels. The remaining 8 generated TK32/m8 variants are skipped at all three VLENs because m4 already covers TK; all 112 sources were compiled.

FPGA uses dataset 0 and the precomputed reference. Full binaries contain 16 kernels/group. `build/fpga/smoke/` contains independently linked, one-entry-table binaries for short first runs (m1, ld, 4x7); they reuse the same tested kernel and harness objects. Board runs are performed by the user. Results and final build audit are under `build/`.

## Cleanup

The previous manual-tiling generated outputs were deleted with user authorization (630 files, 58,260,695 bytes), not archived. `MANUAL_OUTPUT_CLEANUP.json` retains the deletion inventory/hashes. The shared harness, data, reference generator/table and build scripts were reused. The scalar input and both generators now implement the Pluto-tiled pipeline above.
