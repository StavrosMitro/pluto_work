# conv2_2: forward + ReLU + training BN

[Pluto C](out.c) · [Input](input.c) · [Log](pluto.log) · [Audit](AUDIT.json) · [Συγκεντρωμένη αναφορά](../../../../../../experiments/fusion/minivggnet_forward_relu_bn_20261115/README.md)

BN channels=64, spatial_size=256, reduction elements=8192. Native input/output checks PASS σε τρία datasets. Χωρίς tiling, unrolling ή RVV generation.
