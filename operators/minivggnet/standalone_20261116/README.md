# MiniVGGNet standalone operators — tiling και simple RVV

**Καθαρισμός 2026-11-17:** Οι παλιές Softmax πηγές αφαιρέθηκαν. Η ενεργή scalar βάση είναι στο [../softmax/](../softmax/README.md). Τα αριθμητικά σύνολα παρακάτω αφορούν την ιστορική συλλογή.

**Νεότερο Pooling/Softmax flow (2026-11-17):**
[πρώτα reordering/vector pragmas, μετά tiling και simple RVV](../pool_softmax_reordered_20261117/README.md).
Οι BN παραμένουν εδώ αμετάβλητες. Οι παρακάτω Pooling/Softmax εκδοχές διατηρούνται ως προηγούμενη βάση.

Full widths 32/64/512, batch32, CIFAR100. NCHW και NHWC· BN5/Softmax έχουν κοινό NC layout.

**47/47 cases PASS.** 31 byte-unique RVV programs passed actual Spike VLEN512 with 3 datasets; 62 ABI object compilations and machine audits passed. No unrolling, overcomputation or FPGA execution.

[Αναλυτική αναφορά](../../../docs/VGGNET_OPERATORS_TILING_RVV_20261116.md) · [Έλεγχοι](../../../results/operators/vggnet_20261116/SUMMARY.json) · [Flow](../../../experiments/operators/vggnet_20261116/README.md)

| Layer | Layout | Mode | Scalar | Fused | Tiled | Simple RVV assembly |
|---|---|---|---|---|---|---|
| bn1 | NCHW | training | [C](bn1/NCHW/training/scalar.c) | [C](bn1/NCHW/training/fused.c) | [C](bn1/NCHW/training/tiled.c) | [C](bn1/NCHW/training/simple.c) |
| bn1 | NCHW | inference | [C](bn1/NCHW/inference/scalar.c) | [C](bn1/NCHW/inference/fused.c) | [C](bn1/NCHW/inference/tiled.c) | [C](bn1/NCHW/inference/simple.c) |
| bn1 | NCHW | backward_full | [C](bn1/NCHW/backward_full/scalar.c) | [C](bn1/NCHW/backward_full/fused.c) | [C](bn1/NCHW/backward_full/tiled.c) | [C](bn1/NCHW/backward_full/simple.c) |
| bn1 | NCHW | backward_input | [C](bn1/NCHW/backward_input/scalar.c) | [C](bn1/NCHW/backward_input/fused.c) | [C](bn1/NCHW/backward_input/tiled.c) | [C](bn1/NCHW/backward_input/simple.c) |
| bn1 | NHWC | training | [C](bn1/NHWC/training/scalar.c) | [C](bn1/NHWC/training/fused.c) | [C](bn1/NHWC/training/tiled.c) | [C](bn1/NHWC/training/simple.c) |
| bn1 | NHWC | inference | [C](bn1/NHWC/inference/scalar.c) | [C](bn1/NHWC/inference/fused.c) | [C](bn1/NHWC/inference/tiled.c) | [C](bn1/NHWC/inference/simple.c) |
| bn1 | NHWC | backward_full | [C](bn1/NHWC/backward_full/scalar.c) | [C](bn1/NHWC/backward_full/fused.c) | [C](bn1/NHWC/backward_full/tiled.c) | [C](bn1/NHWC/backward_full/simple.c) |
| bn1 | NHWC | backward_input | [C](bn1/NHWC/backward_input/scalar.c) | [C](bn1/NHWC/backward_input/fused.c) | [C](bn1/NHWC/backward_input/tiled.c) | [C](bn1/NHWC/backward_input/simple.c) |
| bn2 | NCHW | training | [C](bn2/NCHW/training/scalar.c) | [C](bn2/NCHW/training/fused.c) | [C](bn2/NCHW/training/tiled.c) | [C](bn2/NCHW/training/simple.c) |
| bn2 | NCHW | inference | [C](bn2/NCHW/inference/scalar.c) | [C](bn2/NCHW/inference/fused.c) | [C](bn2/NCHW/inference/tiled.c) | [C](bn2/NCHW/inference/simple.c) |
| bn2 | NCHW | backward_full | [C](bn2/NCHW/backward_full/scalar.c) | [C](bn2/NCHW/backward_full/fused.c) | [C](bn2/NCHW/backward_full/tiled.c) | [C](bn2/NCHW/backward_full/simple.c) |
| bn2 | NCHW | backward_input | [C](bn2/NCHW/backward_input/scalar.c) | [C](bn2/NCHW/backward_input/fused.c) | [C](bn2/NCHW/backward_input/tiled.c) | [C](bn2/NCHW/backward_input/simple.c) |
| bn2 | NHWC | training | [C](bn2/NHWC/training/scalar.c) | [C](bn2/NHWC/training/fused.c) | [C](bn2/NHWC/training/tiled.c) | [C](bn2/NHWC/training/simple.c) |
| bn2 | NHWC | inference | [C](bn2/NHWC/inference/scalar.c) | [C](bn2/NHWC/inference/fused.c) | [C](bn2/NHWC/inference/tiled.c) | [C](bn2/NHWC/inference/simple.c) |
| bn2 | NHWC | backward_full | [C](bn2/NHWC/backward_full/scalar.c) | [C](bn2/NHWC/backward_full/fused.c) | [C](bn2/NHWC/backward_full/tiled.c) | [C](bn2/NHWC/backward_full/simple.c) |
| bn2 | NHWC | backward_input | [C](bn2/NHWC/backward_input/scalar.c) | [C](bn2/NHWC/backward_input/fused.c) | [C](bn2/NHWC/backward_input/tiled.c) | [C](bn2/NHWC/backward_input/simple.c) |
| bn3 | NCHW | training | [C](bn3/NCHW/training/scalar.c) | [C](bn3/NCHW/training/fused.c) | [C](bn3/NCHW/training/tiled.c) | [C](bn3/NCHW/training/simple.c) |
| bn3 | NCHW | inference | [C](bn3/NCHW/inference/scalar.c) | [C](bn3/NCHW/inference/fused.c) | [C](bn3/NCHW/inference/tiled.c) | [C](bn3/NCHW/inference/simple.c) |
| bn3 | NCHW | backward_full | [C](bn3/NCHW/backward_full/scalar.c) | [C](bn3/NCHW/backward_full/fused.c) | [C](bn3/NCHW/backward_full/tiled.c) | [C](bn3/NCHW/backward_full/simple.c) |
| bn3 | NCHW | backward_input | [C](bn3/NCHW/backward_input/scalar.c) | [C](bn3/NCHW/backward_input/fused.c) | [C](bn3/NCHW/backward_input/tiled.c) | [C](bn3/NCHW/backward_input/simple.c) |
| bn3 | NHWC | training | [C](bn3/NHWC/training/scalar.c) | [C](bn3/NHWC/training/fused.c) | [C](bn3/NHWC/training/tiled.c) | [C](bn3/NHWC/training/simple.c) |
| bn3 | NHWC | inference | [C](bn3/NHWC/inference/scalar.c) | [C](bn3/NHWC/inference/fused.c) | [C](bn3/NHWC/inference/tiled.c) | [C](bn3/NHWC/inference/simple.c) |
| bn3 | NHWC | backward_full | [C](bn3/NHWC/backward_full/scalar.c) | [C](bn3/NHWC/backward_full/fused.c) | [C](bn3/NHWC/backward_full/tiled.c) | [C](bn3/NHWC/backward_full/simple.c) |
| bn3 | NHWC | backward_input | [C](bn3/NHWC/backward_input/scalar.c) | [C](bn3/NHWC/backward_input/fused.c) | [C](bn3/NHWC/backward_input/tiled.c) | [C](bn3/NHWC/backward_input/simple.c) |
| bn4 | NCHW | training | [C](bn4/NCHW/training/scalar.c) | [C](bn4/NCHW/training/fused.c) | [C](bn4/NCHW/training/tiled.c) | [C](bn4/NCHW/training/simple.c) |
| bn4 | NCHW | inference | [C](bn4/NCHW/inference/scalar.c) | [C](bn4/NCHW/inference/fused.c) | [C](bn4/NCHW/inference/tiled.c) | [C](bn4/NCHW/inference/simple.c) |
| bn4 | NCHW | backward_full | [C](bn4/NCHW/backward_full/scalar.c) | [C](bn4/NCHW/backward_full/fused.c) | [C](bn4/NCHW/backward_full/tiled.c) | [C](bn4/NCHW/backward_full/simple.c) |
| bn4 | NCHW | backward_input | [C](bn4/NCHW/backward_input/scalar.c) | [C](bn4/NCHW/backward_input/fused.c) | [C](bn4/NCHW/backward_input/tiled.c) | [C](bn4/NCHW/backward_input/simple.c) |
| bn4 | NHWC | training | [C](bn4/NHWC/training/scalar.c) | [C](bn4/NHWC/training/fused.c) | [C](bn4/NHWC/training/tiled.c) | [C](bn4/NHWC/training/simple.c) |
| bn4 | NHWC | inference | [C](bn4/NHWC/inference/scalar.c) | [C](bn4/NHWC/inference/fused.c) | [C](bn4/NHWC/inference/tiled.c) | [C](bn4/NHWC/inference/simple.c) |
| bn4 | NHWC | backward_full | [C](bn4/NHWC/backward_full/scalar.c) | [C](bn4/NHWC/backward_full/fused.c) | [C](bn4/NHWC/backward_full/tiled.c) | [C](bn4/NHWC/backward_full/simple.c) |
| bn4 | NHWC | backward_input | [C](bn4/NHWC/backward_input/scalar.c) | [C](bn4/NHWC/backward_input/fused.c) | [C](bn4/NHWC/backward_input/tiled.c) | [C](bn4/NHWC/backward_input/simple.c) |
| bn5 | NC | training | [C](bn5/NC/training/scalar.c) | [C](bn5/NC/training/fused.c) | [C](bn5/NC/training/tiled.c) | [C](bn5/NC/training/simple.c) |
| bn5 | NC | inference | [C](bn5/NC/inference/scalar.c) | [C](bn5/NC/inference/fused.c) | [C](bn5/NC/inference/tiled.c) | [C](bn5/NC/inference/simple.c) |
| bn5 | NC | backward_full | [C](bn5/NC/backward_full/scalar.c) | [C](bn5/NC/backward_full/fused.c) | [C](bn5/NC/backward_full/tiled.c) | [C](bn5/NC/backward_full/simple.c) |
| bn5 | NC | backward_input | [C](bn5/NC/backward_input/scalar.c) | [C](bn5/NC/backward_input/fused.c) | [C](bn5/NC/backward_input/tiled.c) | [C](bn5/NC/backward_input/simple.c) |
| pool1 | NCHW | forward | [C](pool1/NCHW/forward/scalar.c) | — | [C](pool1/NCHW/forward/tiled.c) | [C](pool1/NCHW/forward/simple.c) |
| pool1 | NCHW | backward | [C](pool1/NCHW/backward/scalar.c) | — | [C](pool1/NCHW/backward/tiled.c) | [C](pool1/NCHW/backward/simple.c) |
| pool1 | NHWC | forward | [C](pool1/NHWC/forward/scalar.c) | — | [C](pool1/NHWC/forward/tiled.c) | [C](pool1/NHWC/forward/simple.c) |
| pool1 | NHWC | backward | [C](pool1/NHWC/backward/scalar.c) | — | [C](pool1/NHWC/backward/tiled.c) | [C](pool1/NHWC/backward/simple.c) |
| pool2 | NCHW | forward | [C](pool2/NCHW/forward/scalar.c) | — | [C](pool2/NCHW/forward/tiled.c) | [C](pool2/NCHW/forward/simple.c) |
| pool2 | NCHW | backward | [C](pool2/NCHW/backward/scalar.c) | — | [C](pool2/NCHW/backward/tiled.c) | [C](pool2/NCHW/backward/simple.c) |
| pool2 | NHWC | forward | [C](pool2/NHWC/forward/scalar.c) | — | [C](pool2/NHWC/forward/tiled.c) | [C](pool2/NHWC/forward/simple.c) |
| pool2 | NHWC | backward | [C](pool2/NHWC/backward/scalar.c) | — | [C](pool2/NHWC/backward/tiled.c) | [C](pool2/NHWC/backward/simple.c) |
