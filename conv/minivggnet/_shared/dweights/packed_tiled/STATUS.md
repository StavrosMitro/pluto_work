# Packed cache-tiled dWeights progress

Implemented for conv1_1, conv1_2, conv2_1, conv2_2 in their own packed_tiled case directories. No changes to the existing gather kernels or historical results.

- Full Pluto → unchanged TileMind → final stock Pluto completed for all four shapes. Tk/TL/TD selected by the solver; source operands, packed panels, output/partial and padding/guard scratch are in the shared 2MiB constraint.
- The generated RVV implementation packs dY with unit-stride loads/stores and X im2col with unit-stride loads / strided stores. Both packings execute inside the timed entry.
- All four scalar Pluto outputs and host lowerings passed full-N32 integer and fractional datasets against independent oracles. Address/UB checks cover row padding, odd reduction padding, feature slices and batch boundaries.
- Final FPGA and Spike ABI builds completed. All 16 layer/VLEN final measurement executables passed Spike numerical validation. ELF audits verified runtime, timer placement, original buffers and exact packed scratch sizes.
- 60 hardware run slots prepared: four layers, five bitstreams, three reset/load executions. Total includes padding + both packings + GEMM + combine; four component counters are printed after the total timer.
- The initial power interruption left PS Linux UART unresponsive; that initialization failure did not execute a kernel and is archived in board_runs/bootstrap_uart_failure.json. After the user rebooted the board on 2026-11-16, PS Linux returned and the background runner automatically resumed initialization. Current progress is in the live state files below.
- The runner checks PS Linux before launching the board worker and can wait for its return. It always programs fresh PL initially and uses local SHA-verified binary cache.

Current authoritative state: [runner_status.json](fpga_single_sweep/runner_status.json), [board status](fpga_single_sweep/board_runs/status.json), [comparison](fpga_single_sweep/board_runs/COMPARISON.md).
