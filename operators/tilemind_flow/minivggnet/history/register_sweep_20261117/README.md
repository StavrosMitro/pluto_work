# Standalone tiled operators: simple και register-blocked RVV

Το `simple.c` είναι χωρίς unroll. Τα `unroll_*/kernel.c` χρησιμοποιούν vector assembly και πραγματικά ανεξάρτητα outputs/seeds σε registers. Το `host_model.c` είναι μόνο μοντέλο ελέγχου, όχι RVV παραγωγής.

Πλήρης κατάλογος: [INDEX.csv](INDEX.csv). Περιλαμβάνει κάθε ενεργό profile, LMUL, factors, peak physical VR και SHA256. Τα byte-identical BN layers μοιράζονται unroll sources ως ρητά aliases. Αρχεία παλαιότερων προσωρινών επιλογών εκτός INDEX.csv δεν συμμετέχουν.

Οι επαληθεύσεις και η ζωντανή FPGA κατάσταση βρίσκονται στο `experiments/operators/fpga_register_sweep_20261117/README.md` και `results/operators/fpga_register_sweep_20261117/LIVE.json`. Ένα source/Spike PASS δεν σημαίνει FPGA PASS.

| Kernel | Simple VLEN512, m1 | Unroll παράδειγμα |
|---|---|---|
| bn1_NCHW_training | [simple.c](bn1_NCHW_training/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_training/v512_m1/unroll_c4/kernel.c) |
| bn1_NCHW_inference | [simple.c](bn1_NCHW_inference/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_inference/v512_m1/unroll_c8/kernel.c) |
| bn1_NCHW_backward_full | [simple.c](bn1_NCHW_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_backward_full/v512_m1/unroll_c8/kernel.c) |
| bn1_NCHW_backward_input | [simple.c](bn1_NCHW_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn1_NHWC_training | [simple.c](bn1_NHWC_training/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_training/v512_m1/unroll_c4/kernel.c) |
| bn1_NHWC_inference | [simple.c](bn1_NHWC_inference/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_inference/v512_m1/unroll_c8/kernel.c) |
| bn1_NHWC_backward_full | [simple.c](bn1_NHWC_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_backward_full/v512_m1/unroll_c8/kernel.c) |
| bn1_NHWC_backward_input | [simple.c](bn1_NHWC_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn2_NCHW_training | [simple.c](bn2_NCHW_training/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_training/v512_m1/unroll_c4/kernel.c) |
| bn2_NCHW_inference | [simple.c](bn2_NCHW_inference/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_inference/v512_m1/unroll_c8/kernel.c) |
| bn2_NCHW_backward_full | [simple.c](bn2_NCHW_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_backward_full/v512_m1/unroll_c8/kernel.c) |
| bn2_NCHW_backward_input | [simple.c](bn2_NCHW_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn1_NCHW_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn2_NHWC_training | [simple.c](bn2_NHWC_training/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_training/v512_m1/unroll_c4/kernel.c) |
| bn2_NHWC_inference | [simple.c](bn2_NHWC_inference/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_inference/v512_m1/unroll_c8/kernel.c) |
| bn2_NHWC_backward_full | [simple.c](bn2_NHWC_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_backward_full/v512_m1/unroll_c8/kernel.c) |
| bn2_NHWC_backward_input | [simple.c](bn2_NHWC_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn1_NHWC_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn3_NCHW_training | [simple.c](bn3_NCHW_training/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_training/v512_m1/unroll_c4/kernel.c) |
| bn3_NCHW_inference | [simple.c](bn3_NCHW_inference/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_inference/v512_m1/unroll_c28/kernel.c) |
| bn3_NCHW_backward_full | [simple.c](bn3_NCHW_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_backward_full/v512_m1/unroll_c5/kernel.c) |
| bn3_NCHW_backward_input | [simple.c](bn3_NCHW_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn3_NHWC_training | [simple.c](bn3_NHWC_training/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_training/v512_m1/unroll_c4/kernel.c) |
| bn3_NHWC_inference | [simple.c](bn3_NHWC_inference/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_inference/v512_m1/unroll_c28/kernel.c) |
| bn3_NHWC_backward_full | [simple.c](bn3_NHWC_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_backward_full/v512_m1/unroll_c5/kernel.c) |
| bn3_NHWC_backward_input | [simple.c](bn3_NHWC_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn4_NCHW_training | [simple.c](bn4_NCHW_training/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_training/v512_m1/unroll_c4/kernel.c) |
| bn4_NCHW_inference | [simple.c](bn4_NCHW_inference/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_inference/v512_m1/unroll_c28/kernel.c) |
| bn4_NCHW_backward_full | [simple.c](bn4_NCHW_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_backward_full/v512_m1/unroll_c5/kernel.c) |
| bn4_NCHW_backward_input | [simple.c](bn4_NCHW_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn3_NCHW_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn4_NHWC_training | [simple.c](bn4_NHWC_training/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_training/v512_m1/unroll_c4/kernel.c) |
| bn4_NHWC_inference | [simple.c](bn4_NHWC_inference/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_inference/v512_m1/unroll_c28/kernel.c) |
| bn4_NHWC_backward_full | [simple.c](bn4_NHWC_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_backward_full/v512_m1/unroll_c5/kernel.c) |
| bn4_NHWC_backward_input | [simple.c](bn4_NHWC_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn3_NHWC_backward_input/v512_m1/unroll_c8/kernel.c) |
| bn5_NC_training | [simple.c](bn5_NC_training/v512_m1/simple/simple.c) | [kernel.c](bn5_NC_training/v512_m1/unroll_c14/kernel.c) |
| bn5_NC_inference | [simple.c](bn5_NC_inference/v512_m1/simple/simple.c) | [kernel.c](bn5_NC_inference/v512_m1/unroll_c28/kernel.c) |
| bn5_NC_backward_full | [simple.c](bn5_NC_backward_full/v512_m1/simple/simple.c) | [kernel.c](bn5_NC_backward_full/v512_m1/unroll_c5/kernel.c) |
| bn5_NC_backward_input | [simple.c](bn5_NC_backward_input/v512_m1/simple/simple.c) | [kernel.c](bn5_NC_backward_input/v512_m1/unroll_c9/kernel.c) |
| pool1_NCHW_forward | [simple.c](pool1_NCHW_forward/v512_m1/simple/simple.c) | [kernel.c](pool1_NCHW_forward/v512_m1/unroll_y16/kernel.c) |
| pool1_NCHW_backward | [simple.c](pool1_NCHW_backward/v512_m1/simple/simple.c) | [kernel.c](pool1_NCHW_backward/v512_m1/unroll_y3/kernel.c) |
| pool1_NHWC_forward | [simple.c](pool1_NHWC_forward/v512_m1/simple/simple.c) | [kernel.c](pool1_NHWC_forward/v512_m1/unroll_x16/kernel.c) |
| pool1_NHWC_backward | [simple.c](pool1_NHWC_backward/v512_m1/simple/simple.c) | [kernel.c](pool1_NHWC_backward/v512_m1/unroll_v2/kernel.c) |
| pool2_NCHW_forward | [simple.c](pool2_NCHW_forward/v512_m1/simple/simple.c) | [kernel.c](pool2_NCHW_forward/v512_m1/unroll_c3_y8/kernel.c) |
| pool2_NCHW_backward | [simple.c](pool2_NCHW_backward/v512_m1/simple/simple.c) | [kernel.c](pool2_NCHW_backward/v512_m1/unroll_y2/kernel.c) |
| pool2_NHWC_forward | [simple.c](pool2_NHWC_forward/v512_m1/simple/simple.c) | [kernel.c](pool2_NHWC_forward/v512_m1/unroll_v4_x7/kernel.c) |
| pool2_NHWC_backward | [simple.c](pool2_NHWC_backward/v512_m1/simple/simple.c) | [kernel.c](pool2_NHWC_backward/v512_m1/unroll_v2/kernel.c) |
