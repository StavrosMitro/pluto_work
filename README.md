# Pluto / Ara workspace

Kernels are organized by model, layer, operation and tensor layout.

- [Convolution kernels](conv) — `minivggnet/<layer>/{fwd,dInput,dWeights}/<layout>/` and ResNet-18.
- [Fully connected kernels](fc/minivggnet) — FC1 forward, dWeights and fused update.
- [BN and MaxPooling](operators/minivggnet/standalone_20261116/README.md) — per-shape Pluto fusion, tiling and simple RVV, forward/backward.
- [Pooling normal layer flow](operators/minivggnet/pool_softmax_reordered_20261117/README.md) — loop reordering and SIMD-axis discovery before cache tiling.
- [Softmax + cross entropy](operators/minivggnet/softmax/README.md) — original scalar and handwritten simple RVV; no loop fusion.
- [TileMind adapter](tools/tilemind/README.md) and [Pluto TSS](tools/pluto_tss/README.md).
- [Shared generators](conv/minivggnet/_shared) and [common helpers](lib/conv).
- [FPGA tools](tools/fpga), [experiment definitions](experiments), [network integration](networks).
- [Results](results) and [compiled artifacts](artifacts) are separate local data roots.
- [Documentation](docs) and [TODO](todo/README.md).

Start with the [convolution index](conv/INDEX.md), [FC index](fc/minivggnet/fc1/INDEX.md)
or [tools index](tools/INDEX.md). Each index links to its parent and immediate contents.

See [the workspace guide](docs/RESTRUCTURE.md) for resource locations, checks,
the verified backup and recovery. The old directory aliases have been removed.
