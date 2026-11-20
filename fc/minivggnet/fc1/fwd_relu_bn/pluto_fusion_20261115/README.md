# fc1: forward + ReLU + training BN

[Pluto C](out.c) · [Input](input.c) · [Log](pluto.log) · [Audit](AUDIT.json) · [Συγκεντρωμένη αναφορά](../../../../../experiments/fusion/minivggnet_forward_relu_bn_20261115/README.md)

BN channels=512, spatial_size=1, reduction elements=32. Native input/output checks PASS σε τρία datasets. Χωρίς tiling, unrolling ή RVV generation.
