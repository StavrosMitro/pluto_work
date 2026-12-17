# Forward reduction-channel unroll: Uc2 versus Uc4

Existing FPGA measurements only; no new kernel generation or execution. Source: `latest_kernel_measurements.csv`, SHA256 cb4b4ac601173ae6610674e169f48ad7de5d06eae098bfd2f6448eab7f6f85a2.

Use PASS/reference-ok benchmark data0, generated g_ kernels, slides. Match layout, layer, architecture and every name factor except Uc. Each pair also uses the same binary MD5 and variant. These are architecture/configuration cases, not repeated trials. Positive change means Uc4 needs more cycles.

| Layout | Matched cases | Uc4 wins | Median extra cycles with Uc4 |
|---|---:|---:|---:|
| nchw | 24 | 0 | 7.17% |
| flat | 24 | 1 | 2.15% |

These isolated pairs use Uk8, LMUL1/2 and, for NCHW, Up1. Both conv1_2 and conv2_2 and all six bitstreams are represented. This is not an exhaustive sweep of every Uc/output-block combination.

The single Flat win is conv1_2 L2_V4096, m2/Uk8: 2,624,489 cycles at Uc2 versus 2,621,910 at Uc4 (0.0983% fewer). No repeated-trial evidence establishes a stable benefit at that margin.

Observed slower execution is established; instruction-fetch/cache or scalar scheduling causes have not been isolated with hardware counters. The data do not prove that Uc8/16/full unrolling can never win.

[All48 matched pairs](uc2_vs_uc4_slides.csv).

## Compiled-code explanation: two representative matched pairs

Inspected the existing conv1_2_200 ELF files; converting them to flat binaries reproduced the measured binary MD5 exactly. Compared m2/Uk8 (NCHW Up1), slides, Uc2 versus Uc4. The channel loop is straight-line up to its single backedge. The following full-C counts multiply its static instruction count by32/Uc; they are derived counts, not measured counters. Outer-loop/prologue work is excluded.

| Layout | Uc | Function bytes | Hot-loop instructions over C32 | Hot-loop stack ld/sd per iteration |
|---|---:|---:|---:|---:|
| nchw | 2 | 1846 | 5328 | 0/0 |
| nchw | 4 | 3520 | 6400 | 29/7 |
| flat | 2 | 1790 | 5344 | 0/0 |
| flat | 4 | 3488 | 6392 | 40/5 |

Both Uc choices execute2592 vector instructions over C32 in these examples:2304 FMAs,192 slides and96 input vector loads. Increasing Uc does not add accumulators or independent FMA chains. It expands the compiler scheduling/address-generation region. Scalar integer live ranges overflow available registers in the Uc4 examples, introducing stack traffic in the hot channel loop and more scalar instructions overall. Vector-register feasibility alone does not exclude this cost.

This supplies a concrete generated-code explanation for why reduced branch overhead can lose. It does not allocate the measured cycle penalty exactly among scalar issue, loads, dependencies and instruction fetch; cache misses were not measured. The function grows from roughly1.8KiB to3.4KiB, but size alone does not prove an instruction-cache-capacity problem.

[Assembly and count evidence](uc_unroll_assembly/summary.json). No kernels were changed and no new numerical/hardware runs were launched.
