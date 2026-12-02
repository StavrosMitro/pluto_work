# MiniVGGNet max pooling backward

Batch 32, non-overlapping 2×2 windows, stride 2. Layouts: NCHW,
NHWC, and NHWC gradients/indices converted to NCHW input gradients.

Each `pool1/<layout>/` and `pool2/<layout>/` contains:

- `scalar.c`: specialized reference, including initial zeroing.
- `pluto_input.c`, `reordered.c`, `tiled.c`: routing input and actual Pluto outputs.
- `simple.c`: handwritten RVV assembly; scalar loops and addresses remain C.
- `unrolls/`: maximal feasible register blocks with useful LMUL values.
- `provenance.json`: flow parameters and transformation details.

The generic supplied algorithms are retained in each top-level layout directory.
For these complete static shapes the routing writes all four positions of every
disjoint window, so the preceding zero pass is redundant. Its elimination is a
coverage argument, not a claim that Pluto fused the two passes.

Only LLC tiling is used: batch tiles of 8 for pool1 and 16 for pool2,
each with a 1.5 MiB data footprint under the 2 MiB budget.

Vector configuration is set once before `tile_n`, with no memory clobber.
Data assembly declares all written vector registers and a memory clobber.
The returned VL is retained for strip mining. No function calls or vector
configuration changes occur inside these kernels.

The hoisted simple kernels passed 60 Spike checks across both ABIs and five
VLENs. All 72 FPGA images passed build and preflight validation. The FPGA sweep
contains 252 tasks on L2_V1024, L4_V2048, L2_V4096 and L4_V4096; L4_V512 is
excluded. Timeout: 8 seconds, no retry, reprogram after five consecutive
timeouts.

[Live FPGA results](../../../../experiments/operators/maxpool_backward_20261118/FPGA_RESULTS.md)
and [source catalogue](../../../../experiments/operators/maxpool_backward_20261118/UNROLL_CATALOGUE.json).
