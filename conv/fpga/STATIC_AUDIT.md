# NCHWc static audit — 2026-10-15

The user authorized bug fixes, followed by FPGA verification and a complete
six-bitstream sweep. No new FPGA measurements were performed during this
audit. No Spike run, Pluto run, datatype/tiling/LMUL change, or RTL edit was made.

## Hardware update, 2026-10-15 18:31 Europe/Athens

The full six-bitstream sweep is STOPPED, not running. Its first run,
L2_V256 flat_conv1_2, was interrupted after 1047 s without completion.
Original record: `fpga/logs/batches/20261015_180552_253957.json`.
The explicit user-requested retry reprogrammed PL with L2_V256, verified
binary MD5 `01404dbad5532f3d67e57755460df1e7`, and imposed a 120 s limit.
It again did not complete: sentinel `0xDEADDEAD`, console length 0.
The board script timed out at 120 s and asserted reset; GPIO412=1 was
independently confirmed. The trap fields do not contain the valid trap
marker, so this does not establish a hardware trap or a kernel FAIL.
Diagnostics were fetched with verified MD5; SD sync/unmount confirmed.
Retry record: `fpga/logs/batches/20261015_1827_retry120.json`.
PL reprogramming alone did not resolve the symptom. Diagnose L2_V256
startup/progress before restarting the long sweep; 53 batch runs were not
started. The initial 1.5–2 hour estimate is no longer established.

The new L4_V2048 pilot remains clean: flat 468 PASS / 0 FAIL (102 s),
new NCHWc conv1_2 B16 2 PASS / 0 FAIL (7 s), conv2_2 B16 2 PASS / 0 FAIL
(6 s), expanded diagnostic 144/144 cases / zero wrong elements (8 s).
Earlier NCHW 918/918 PASS (277 s) uses the unchanged current binary.
These validate the pilot builds without isolating the causal effect of
the NCHWc memory clobbers from other build/layout changes.

The earlier sections below record the static audit before this deployment.

## Findings and changes

`nchwc/pluto2rvv.py` emitted vector loads/stores with pointer operands only:

```c
asm volatile("vle" SEWS ".v v16, (%0)" :: "r"(address));
```

The compiler sees a register input containing an address, but no memory
read/write. `volatile` preserves the asm side effect; it does not declare
the pointed-to memory. All vector loads/stores now include a `memory`
clobber. The generator was rerun, yielding the same 14 kernels and seven
tables. Removing just the new clobber from each generated file reproduces
its previous source byte for byte. Accumulators, weight registers, FMA
order, dynamic strips, loop bounds, and initialization rules are unchanged.

The existing `fence; csrr cycle` in `nchwc/main.c` also lacked a compiler
memory barrier. It now includes `memory`. This adds no hardware fence to
the instruction stream; it tells the compiler that memory accesses must
respect the existing fence boundary.

On a convolution mismatch, the test now prints the dataset number and
checks the scalar-visible packed input, weights, and bias against the
original integer arrays. This runs only after a failure, outside the timed
kernel. It does not establish what an Ara load observes through the memory
system. Its clean case and a deliberately corrupted weight were verified
on the host: respectively zero mismatches and exactly one W mismatch.

## What the audit establishes

- All seven groups / 14 generated kernels pass both existing reference
  datasets with scalar RVV operations at gcc -O0. At emulated VLEN 256,
  m8 has VLMAX 64, so all existing B values (8/16/32/64) fit; the same active
  lengths apply to these m8 kernels at every larger target VLEN.
- The old and new B16 p1q2 ELF functions have the same instruction counts
  and vector mnemonic counts. Scalar register allocation and relocation
  addresses differ. The old/new counts are 349 instructions for conv1_2
  and 361 for conv2_2, each including 64 FMA sites, 36 vector load sites,
  four vector store sites, and two vsetvli sites (loops execute these sites
  repeatedly). This is not a proof that the old compiler reordered a
  memory access incorrectly.
- The checked address arithmetic agrees with the array dimensions: first
  cb initializes bias once, later cb loads partial sums; input padding,
  weight block/row/channel strides, output row/pixel strides, and register
  group alignment are consistent. No additional loop/index bug was found.
- Every rebuilt ELF passed the build's no-double instruction scan. The
  seven NCHWc binaries were rebuilt; the already prepared flat correction
  and extended diagnostic remain ready in `fpga/bin/`.

## Limits and next measurement

The missing compiler memory effects are real source-level defects. They
are **not established as the cause of the observed B16 hardware failure**.
The old hardware results remain 0/2 PASS for B16 in each layer, with the
first mismatch at k=8 in the random dataset. The original 80-case diagnostic
passed; B8/B32/B64 convolution binaries passed. The expanded diagnostic's
144 cases passed only in the host scalar model so far.

Copy all current binaries and `md5sums.txt` to the SD after preserving its
results. First rerun L4_V2048 flat, both B16 convolution binaries, and the
expanded diagnostic. If B16 still fails, inspect its dataset/packing output
and T6 results; do not claim that memory barriers resolved it. Start the
full six-bitstream benchmark sweep after the pilot passes. Current estimate:
roughly 1.5–2 hours for all nine convolution binaries on all six bitstreams,
including reprogramming before each run; refine from the new pilot timing.

## Artifacts

- Previous sources/binaries: `fpga/static_audit/20261015_175234/`.
- Rebuild: `fpga/build_nchwc_memory_fix.log`.
- Current checksums: `fpga/bin/md5sums.txt` (authoritative for the next SD copy).
- Seven host checks: `fpga/host_checks/20261015_175415_378933/` through
  `fpga/host_checks/20261015_175417_751510/`.
- Packing diagnostic fault injection: `fpga/host_checks/20261015_175557_633957/`.
- Measured FPGA results: unchanged in `fpga/results/` and generated `RESULTS.md`.
