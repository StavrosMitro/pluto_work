# Spike input-stationary study

In progress. See `status.json` and `measurements.csv` for the accepted subset.

The full inventory is 8,138 new input-stationary sources plus the previous 200 NCHW conv1_2 kernels, 100 NCHW conv2_2 kernels, 98 double-buffered NCHWc register-blocked kernels, and 1,174 double-buffered scheduled NCHWc kernels. Both layers are included.

## Interpretation

- One established small-integer dataset, exact elementwise independent integer convolution reference, poisoned output before every kernel.
- Actual RISC-V execution under Spike, not the host RVV model. The 4,972 audited prepared kernel objects are reused unchanged; the other 3,166 sources are compiled using the same no-D FP32 flags.
- VLEN 256 and 4096, every accepted new LMUL including variants that FPGA selection would skip for no VL gain. The installed Spike rejects VLEN above 4096.
- The metric is the `instret` delta around the indirect kernel call. This includes a small common call/CSR wrapper cost. It excludes reference, input packing, poisoning, comparison and printf.
- Spike models one retired instruction per cycle in `riscv/execute.cc`; vector element count, lanes, Ara pipelines, memory latency and double-buffer overlap are not cycle modeled. These counts rank instruction cost only.
- A vector memory instruction counts as one retired instruction even if it transfers many elements. Loads/stores and byte traffic need a separate trace for shortlisted kernels.
- Correctness includes all modes; the shortlist uses double buffering for both NCHWc paths and the preceding-LMUL VL gain eligibility filter.

## Equality checks

`os_convergence.csv` records proven complete output retention; this is a dataflow statement. `identical_machine_code.csv` requires exact function bytes and equivalent symbolic relocations, preserving registers, branch offsets, external array names and offsets. Equal instruction counts alone never establish equivalent code. A negative byte match does not exclude equivalence under register renaming or loop permutation.

The 168 statically classified OS-converged new kernels all have Pluto `ufactor=1`. This is scheduler convergence, not evidence that a larger unroll factor caused convergence. The input-channel SIMD/reduction variant can be output stationary while still using different arithmetic instructions from the previous output-channel SIMD/FMA variant.

## Reproduce/resume

```sh
python3 input_stationary/spike.py --baselines --vlens 256 4096 --batch 24 --timeout 600
python3 input_stationary/spike_report.py
```

Successful batches are cached by exact ELF bytes, Spike executable and command. Batch logs print BEGIN and RESULT immediately, record trap cause/PC/mtval if encountered, and are bounded by 600 s. At most two heavy child processes share the project-wide lock; each is limited to 2 GiB. No FPGA or SD access.

## Dynamic memory profiling, ready for the shortlist

The installed Spike was directly probed and rejects `-g` and `--log-commits`; see `feature_probe/`. `build_histogram_spike.py` enables the upstream PC histogram by rebuilding only execute.cc/processor.cc, whose histogram macro does not change architectural state layout. The original simulator, libraries and sources remain unchanged. The resulting `trace_bin/spike` passed48 original-pilot numerical and exact-instret comparisons.

`build_histogram_spike.py --vl-hook` additionally records the actual active VL at statically identified vector memory PCs. This host-side counter is in `spike_vl_trace.h`; it changes no target registers, memory or counters. Its per-PC execution count must match the independent upstream histogram. `spike_memory.py --pilot` passed48 original-pilot cases, checking exact original instret, full integer reference and agreement of vector element counts with the accepted semantic model.

The profiler counts all scalar and vector data-memory instructions in each kernel, including compiler-generated accesses. Scalar byte widths come from the actual machine opcode; vector payload bytes are the sum of actual active VL times4 for supported unmasked, unsegmented e32 loads/stores. These include strided payload only, not the gaps between elements or cache-line/AXI traffic. It excludes reference, packing, poison and printing. Masked/segmented/unknown vector memory instructions or kernel helper calls are rejected instead of silently undercounted.

After the primary sweep completes:

```sh
python3 input_stationary/spike_memory.py        # prepare concrete top-six selection
python3 input_stationary/spike_memory.py --run  # actual memory profiles
```

The selection includes the six best per path/layer/VLEN and the best proven-input-reuse kernel if OS convergence dominates that shortlist. Complete shortlisting and profiling remain separate stages; the current memory measurements in `memory/pilot_*` are instrumentation validation, not a claim to have profiled the final best kernels.

Historical OS is the previous study's family name. Some NCHWc RB variants retain output across a cb tile and reload between cb tiles, rather than retaining it over the full C reduction. The new168-case complete-retention proof is a stricter property.

Raw run `seconds` values include orchestration/slot wait and host load; they are not kernel performance measurements. Only the recorded retired-instruction count is used for this initial ranking.
