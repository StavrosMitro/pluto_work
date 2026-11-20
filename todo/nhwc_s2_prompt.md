# Continue stride-2 NHWC: Pluto tile.sizes pipeline is ready for the board

Work in `~/pluto_work/conv/`. Speak Greek to the user, briefly. Read `~/pluto_work/todo/nhwc_s2.md` and `conv/resnet18/layer4_0_conv1/fwd/NHWC/README.md`.

## Goal and fixed decisions

ResNet-18 layer4.0.conv1, FP32, N=1, C=256, K=512, 14x14 input to7x7 output, 3x3, stride2, pad1. NHWC, vector output channels k.

Cache tiling comes **only from stock Pluto using tile.sizes**. No hand-written cache-tile loop in the scalar input. Always `--nounrolljam`; our Python script does register blocking and RVV. Do not modify/rebuild ~/pluto or ~/ara. One Pluto/GCC/compiler at a time,2GiB memory limit; at most two Spike simulations. Board runs are performed by the user.

The user explicitly approved **both packed and RSCK weights** and **deletion of old generated manual-tiling outputs**. Those decisions are settled: do not ask again. The630 old outputs were deleted, not archived, with hashes in `nhwc_s2/MANUAL_OUTPUT_CLEANUP.json`. Shared main/reference/data/build scripts were reused.

## Implemented pipeline

`nhwc_s2/conv_nhwc_s2.c`: exactly one SCoP statement, loops k,oj,oi,r,s,c, bias initialized outside SCoP. Logical W is RSCK.

`run_pluto.py` runs `~/pluto/polycc input.c --pet --noparallel --identity --nounrolljam --debug -o out.c`, with tile.sizes TK,1,1,3,3,256 for TK128/64/32/512. It uses bounded scratch work, then preserves successful input/output/log/command/tile sizes/schedule/vector bounds under `pluto/tk<TK>/`. All four native checks pass checksum97/reference97 and full elementwise comparison.

`pluto2rvv.py` parses the actual tiled output and validates its domain, stride2 addresses and supported loop structure. It copies the k tile loop/bounds from Pluto. It register-blocks oj/oi, preserves r/s/c term order and moves the independent k strip around those reduction loops. Dynamic vsetvli and vector bias seeding are outside r/s/c. Weights use WAT for packed/RSCK; input scalar broadcasts use vfmacc.vf. db unrolls c by2, alternating two weight vector buffers with the next load after the first FMA. Unsupported schedules fail explicitly. The currently supported spatial loops have full0..6 ranges.

There are112 sources:7 groups x16 kernels. Groups: TK512 baseline; TK128/64/32 packed and RSCK. Register blocks prefer fewest passes over the weight tile, then greatest registers, retaining tied shapes. All tails are handled. `kernels/manifest.json`, `kernels/selection.csv`, `STATIC_AUDIT.json` record provenance and budgets. All48 packed/RSCK bodies match.

## Validation and artifacts, completed2026-11-05

Spike VLEN256/1024/4096:21/21 binary-VLEN runs,204 eligible kernel-VLEN checks PASS,0FAIL, two datasets and independent full output/reference-table checks.104 unique kernels were tested;8 TK32/m8 sources are always skipped at these VLENs because m4 already covers TK. All112 sources compiled. See `build/validation.json`; avoid rerunning completed checks without a change/concern.

FPGA:7 full group images in `build/fpga/`,7 one-kernel images in `build/fpga/smoke/` (m1/ld/4x7). All14 passed ISA/no-D/no-whole-vector-spill/link/stack/table checks. The short images link the same main/kernel objects with a one-entry table; no instruction bytes were patched. See `build/READINESS.json`.

SD archive: `build/nhwc_s2_sd.tar.gz`, extracted at SD root into `/conv/nhwc_s2/`. `BOARD_RUNS.md` has manual short-run commands using the existing aligned loader, poll helper and condump. Full images have16 cases and need an appropriate whole-program time limit; start with single-kernel images.

## LLC conclusions and measurement scope

LLC2MiB,8ways,64B/128B lines. W4.5MiB, padded I256KiB, O98KiB. Packed TK128/64/32 weight tiles:1.125MiB/576KiB/288KiB. TK256 exceeds capacity. RSCK tiles map2304 segments,2048bytes apart, to conflicting sets. Actual ELF-address footprint audit for full padded I plus active W/O/bias tile peaks at7/5/4 lines per set packed,20 RSCK. This excludes code/stack and is a footprint bound, not a cache-miss measurement.

Small TK limits VL utilization at large VLEN. C blocking is a separate future experiment. Padding/packing is outside the current kernel interval; include its4.5MiB copy cost separately when studying training updates. Spike cycle CSR is an instruction indicator, not Ara cycles or cache performance. No new stride2 FPGA execution has been performed by the agent.

## Next

The user performs initial board runs, then we analyze FPGA cycles. Additional oj cache tiling, C blocking, other layers/layouts/batches and packing overhead are later work. Keep source tiling in Pluto and register blocking in Python throughout.
