# Initial FPGA preflight, excluded from performance results

The initial driver had no explicit whole-BSS initialization and used a scalar output poison loop plus data-pointer-based dispatch/logging. The first binary produced setup/total timeouts and stale-looking console text. No completed PASS result was obtained. These attempts are preserved here as infrastructure diagnostics and are not treated as kernel performance measurements.

The revised common driver zeros BSS with vector stores before main logging, uses vector output poisoning outside timing, and dispatches at most four kernels by direct calls without a name/function pointer table. Native/Spike driver validation is repeated. No production RVV source was modified. This change does not prove a specific hardware/cache root cause of the initial failure.
