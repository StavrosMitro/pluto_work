# Convolution kernels

Browse by model, layer, operation and layout:

- MiniVGGNet: [conv1_1](minivggnet/conv1_1), [conv1_2](minivggnet/conv1_2),
  [conv2_1](minivggnet/conv2_1), [conv2_2](minivggnet/conv2_2).
- ResNet-18: [layer4.0.conv1](resnet18/layer4_0_conv1/fwd/NHWC).
- [Shared generators and parameterized kernels](minivggnet/_shared).
- [Results](../results/README.md), [artifacts](../artifacts/README.md),
  [tools](../tools), [migration guide](../docs/RESTRUCTURE.md).
- [Fair FPGA measurement protocol](../docs/conv/FAIR_MEASUREMENTS.md): timing scope,
  one kernel per executable, reset/PL policy and grouped-result remeasurements.

Each MiniVGGNet case follows `<layer>/{fwd,dInput,dWeights}/<layout>/implementations/`.
Use the layer indexes to browse the physical directories; the old aliases have been removed.
