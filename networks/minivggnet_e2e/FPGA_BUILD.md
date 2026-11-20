# FPGA flavor of the end-to-end MiniVGGNet: build, code comparison, timeout (nothing was run on the board)

Build: `FLAVORS=fpga ./build.sh <net>` -> `build/bin/e2e_<net>_fpga.{elf,fpga.bin}`. Kernels are compiled with the flags of their measured builds (`-O3 -fno-fast-math -ffp-contract=off`, `-march=rv64imafc_zve64f`, plus `-fno-unroll-loops` for dense_sources, BN and pooling, `-fno-math-errno` for BN); the network sources (main, timing) with the flags of `tools/fpga/build_fpga.sh`. Checks in `build.sh`: no double-precision instruction, no int64<->float conversion, image end < `0x4E000000`, every NOBITS section inside `[__bss_start, timer)` (cleared by `main()` with vector stores), `.bin` ends at `__bss_start`. Done flag `0x5FFFF020 = 0x600DF00D` is written at the end of `main()` (also when a comparison failed: the console says PASS/FAIL).

## Images

| net | .fpga.bin | image end | margin to 0x4E000000 | md5 |
|---|---|---|---|---|
| nchw_L2_V1024 | 9.77 MiB | 0x4AE06188 | 50.0 MiB | b3c25b21deb1d36d7f54f892f5b06493 |
| nhwc_L2_V1024 | 9.78 MiB | 0x4D28B088 | 13.5 MiB | a80bfb923470a0d493539e696dfae442 |
| mix_L2_V1024 | 9.78 MiB | 0x4BA8B888 | 37.5 MiB | 0c0121213a945b1e32ca92fcec523188 |
| nhwc_L4_V2048 | 9.78 MiB | 0x4D28C508 | 13.5 MiB | 5243ed42856b60265f1cdbb5c96c5f30 |
| mix_L4_V2048 | 9.78 MiB | 0x4BF12008 | 32.9 MiB | 9bea9df38b539400d7564077821bba5e |
| nchw_L4_V2048 | 9.76 MiB | 0x4B43F108 | 43.8 MiB | 496b9e60b2d6009ca289aee9a4d68ff6 |

The `.bin` embeds 9 MB of host reference (`ref.bin`) next to the 1.2 MB of images: deploy in 16 MB chunks as `networks/minivggnet/board.py` does.

## Code comparison with the measured ELF (normalized, `compare_code.py`)

IDENTICAL = same instruction sequence after normalizing addresses, branch targets and auipc/%lo pairs. DIFFERENT (n) = n instructions differ; no measured ELF = the image of the measurement is not on this machine or on coroni (searched `~/pluto_work_runs`).

| slot | nchw_L2_V1024 | nhwc_L2_V1024 | mix_L2_V1024 | nhwc_L4_V2048 | mix_L4_V2048 | nchw_L4_V2048 |
|---|---|---|---|---|---|---|
| conv1_1.fwd | DIFFERENT (1 instructions) | DIFFERENT (2312 instructions) | DIFFERENT (1 instructions) | DIFFERENT (2312 instructions) | DIFFERENT (1 instructions) | DIFFERENT (1 instructions) |
| bn1,bn2.fwd | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| conv1_2.fwd | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| pool1.fwd | IDENTICAL | DIFFERENT (87 instructions) | IDENTICAL | DIFFERENT (87 instructions) | IDENTICAL | DIFFERENT (87 instructions) |
| conv2_1.fwd | DIFFERENT (838 instructions) | no ELF | no ELF | no ELF | no ELF | no ELF |
| bn3,bn4.fwd | IDENTICAL | no ELF | no ELF | no ELF | no ELF | IDENTICAL |
| conv2_2.fwd | no comparable function | no comparable function | no comparable function | no comparable function | no comparable function | no comparable function |
| pool2.fwd | DIFFERENT (82 instructions) | IDENTICAL | IDENTICAL | DIFFERENT (89 instructions) | DIFFERENT (89 instructions) | DIFFERENT (82 instructions) |
| fc1.fwd | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| bn5.fwd | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| fc2.fwd | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| softmax_ce | no comparable function | no comparable function | no comparable function | no comparable function | no comparable function | no comparable function |
| fc2.dW | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| fc2.dIn | no slot (stand-in in the step file) | no slot (stand-in in the step file) | no slot (stand-in in the step file) | no slot (stand-in in the step file) | no slot (stand-in in the step file) | no slot (stand-in in the step file) |
| bn5.bwd | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| fc1.dIn | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| fc1.dW | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| pool2.bwd | DIFFERENT (103 instructions) | IDENTICAL | IDENTICAL | DIFFERENT (122 instructions) | DIFFERENT (122 instructions) | DIFFERENT (103 instructions) |
| bn3,bn4.bwd | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| conv2_2.dIn | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| conv2_2.dW | no ELF | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| conv2_1.dIn | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| conv2_1.dW | IDENTICAL | no ELF | no ELF | no ELF | no ELF | IDENTICAL |
| pool1.bwd | DIFFERENT (100 instructions) | DIFFERENT (122 instructions) | DIFFERENT (101 instructions) | DIFFERENT (122 instructions) | DIFFERENT (101 instructions) | DIFFERENT (100 instructions) |
| bn1,bn2.bwd | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| conv1_2.dIn | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| conv1_2.dW | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL | IDENTICAL |
| conv1_1.dW | no ELF | no ELF | no ELF | no ELF | no ELF | no ELF |
| **identical** | **11/28** | **11/28** | **12/28** | **9/28** | **10/28** | **11/28** |

Differences found, with the reason as far as it is known:
- `conv1_1.fwd` / `conv2_1.fwd` (dense_sources 39, 57, ...): 1 instruction resp. a different stack frame. The harness arrays `input`/`D` became pointers to the network tensors, so the compiler addresses neighbouring data (`bias`) from a different base symbol.
- pooling `simple.c` and `pool2.fwd`: the measured harness compiled the kernel in the translation unit of its timed `kernel()` wrapper (operators/maxpool_*/prepare_fpga.py); including it the same way matched worse for the unrolled `pool1.fwd` (identical as a separate unit) and did not change the `simple` ones, so the exact flag/TU recipe of those images is not reproduced yet.
- No comparable image: tilemind (conv1_1/conv2_1 dIn/dW, conv2_1 fwd NHWC), dense N=32 legacy twins (2009...), softmax, BN training bn1/bn2 and the NCHW-backward BN of bn1..bn4: the ELF of their measurement is not in `~/pluto_work_runs` or has no function of that size.

## Timeout estimate for the board

Board clock 50 MHz. kernels = sum of the isolated board cycles of the selected slots (bn1,bn2 and bn3,bn4: ×2, one measured call per layer); glue = Spike instructions of the glue ops (ReLU, dropout apply, bias gradients, copies in/out of kernel globals) taken as 1x..3x cycles; init+prep = Spike instructions of `init` (He init, hash) and `prep` (weight packing, masks) at 1x..3x. Stand-ins have no board measurement and are listed apart.

| net | kernels (M cycles) | glue (M) | init+prep (M) | stand-ins | total low (s) | total high (s) | **suggested board timeout** |
|---|---|---|---|---|---|---|---|
| nchw_L2_V1024 | 1365 | 0.4 | 37.3 | fc2.dIn | 28.1 | 29.6 | 60 s |
| nhwc_L2_V1024 | 1165 | 0.7 | 42.4 | fc2.dIn, bn3,bn4.bwd, bn1,bn2.bwd | 24.2 | 25.9 | 60 s (+ the TIMEOUT stand-in, unbounded) |
| mix_L2_V1024 | 1155 | 0.6 | 42.3 | fc2.dIn, bn3,bn4.bwd | 24.0 | 25.7 | 60 s (+ the TIMEOUT stand-in, unbounded) |
| nchw_L4_V2048 | 844 | 0.2 | 36.7 | fc2.dIn | 17.6 | 19.1 | 40 s |
| nhwc_L4_V2048 | 822 | 0.4 | 42.3 | fc2.dIn, bn3,bn4.bwd, bn1,bn2.bwd | 17.3 | 19.0 | 40 s (+ the TIMEOUT stand-in, unbounded) |
| mix_L4_V2048 | 748 | 0.3 | 42.2 | fc2.dIn, bn3,bn4.bwd | 15.8 | 17.5 | 40 s (+ the TIMEOUT stand-in, unbounded) |

The suggested timeout is twice the high estimate rounded up to 10 s. The board timeout so far was 10 s for single kernels (`timeout origin: GPIO reset release`): it has to be raised.

## Which networks can go to the board

| net | can go to the board? | why |
|---|---|---|
| nchw_L2_V1024 | **yes, after** the fc2 dIn stand-in is checked alone | all kernels completed on the board of this bitstream (`board` column of RESULTS.md); fc2 dIn is a plain RVV loop with no board measurement (plan §10: run it alone first). The numerical-FAIL kernels are known (RESULTS.md notes) |
| nhwc_L2_V1024 | **no** | the BN NHWC backward stand-in is the simple kernel that TIMED OUT on the board (register sweep, both bitstreams): it needs the new BN NHWC (G1) first |
| mix_L2_V1024 | **no** | the BN NHWC backward stand-in is the simple kernel that TIMED OUT on the board (register sweep, both bitstreams): it needs the new BN NHWC (G1) first |
| nchw_L4_V2048 | **yes, after** the fc2 dIn stand-in is checked alone | all kernels completed on the board of this bitstream (`board` column of RESULTS.md); fc2 dIn is a plain RVV loop with no board measurement (plan §10: run it alone first). The numerical-FAIL kernels are known (RESULTS.md notes) |
| nhwc_L4_V2048 | **no** | the BN NHWC backward stand-in is the simple kernel that TIMED OUT on the board (register sweep, both bitstreams): it needs the new BN NHWC (G1) first |
| mix_L4_V2048 | **no** | the BN NHWC backward stand-in is the simple kernel that TIMED OUT on the board (register sweep, both bitstreams): it needs the new BN NHWC (G1) first |
