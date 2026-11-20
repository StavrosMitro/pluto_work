# FLAT correction: επιλεγμένοι κώδικες

Νικητές από τους τελευταίους πίνακες forward/dInput, χωρίς V256/V8192.
Forward N=1, dInput N=32, FP32. Κάθε κώδικας αποθηκεύεται μία φορά.
Το κανονικό `split.c` χρησιμοποιεί μόνο power-of-two slides. Εκκρεμεί FPGA επιβεβαίωση.

| Pass | Layer | Unroll | Bitstreams | Αρχικός | Χωριστό compaction | Σπαστά stores |
|---|---|---|---|---|---|---|
| dinput | conv1_2 | c_n1c16k1_m1_sl | L2_V4096 | [original.c](cases/dinput/conv1_2/c_n1c16k1_m1_sl/original.c) | [separate.c](cases/dinput/conv1_2/c_n1c16k1_m1_sl/separate.c) | [split.c](cases/dinput/conv1_2/c_n1c16k1_m1_sl/split.c) |
| dinput | conv1_2 | c_n1c4k1_m4_sl | L4_V512, L2_V1024, L4_V2048 | [original.c](cases/dinput/conv1_2/c_n1c4k1_m4_sl/original.c) | [separate.c](cases/dinput/conv1_2/c_n1c4k1_m4_sl/separate.c) | [split.c](cases/dinput/conv1_2/c_n1c4k1_m4_sl/split.c) |
| dinput | conv2_2 | c_n1c4k1_m4_sl | L4_V512, L2_V1024 | [original.c](cases/dinput/conv2_2/c_n1c4k1_m4_sl/original.c) | [separate.c](cases/dinput/conv2_2/c_n1c4k1_m4_sl/separate.c) | [split.c](cases/dinput/conv2_2/c_n1c4k1_m4_sl/split.c) |
| dinput | conv2_2 | c_n3c4k1_m2_sl | L4_V2048 | [original.c](cases/dinput/conv2_2/c_n3c4k1_m2_sl/original.c) | [separate.c](cases/dinput/conv2_2/c_n3c4k1_m2_sl/separate.c) | [split.c](cases/dinput/conv2_2/c_n3c4k1_m2_sl/split.c) |
| dinput | conv2_2 | c_n3c8k1_m1_sl | L2_V4096 | [original.c](cases/dinput/conv2_2/c_n3c8k1_m1_sl/original.c) | [separate.c](cases/dinput/conv2_2/c_n3c8k1_m1_sl/separate.c) | [split.c](cases/dinput/conv2_2/c_n3c8k1_m1_sl/split.c) |
| fwd | conv1_2 | g_m1_k16_c1_r3_s3_sl | L2_V4096 | [original.c](cases/fwd/conv1_2/g_m1_k16_c1_r3_s3_sl/original.c) | [separate.c](cases/fwd/conv1_2/g_m1_k16_c1_r3_s3_sl/separate.c) | [split.c](cases/fwd/conv1_2/g_m1_k16_c1_r3_s3_sl/split.c) |
| fwd | conv1_2 | g_m2_k8_c2_r3_s3_sl | L4_V2048 | [original.c](cases/fwd/conv1_2/g_m2_k8_c2_r3_s3_sl/original.c) | [separate.c](cases/fwd/conv1_2/g_m2_k8_c2_r3_s3_sl/separate.c) | [split.c](cases/fwd/conv1_2/g_m2_k8_c2_r3_s3_sl/split.c) |
| fwd | conv1_2 | g_m4_k4_c2_r3_s3_sl | L2_V1024, L4_V512 | [original.c](cases/fwd/conv1_2/g_m4_k4_c2_r3_s3_sl/original.c) | [separate.c](cases/fwd/conv1_2/g_m4_k4_c2_r3_s3_sl/separate.c) | [split.c](cases/fwd/conv1_2/g_m4_k4_c2_r3_s3_sl/split.c) |
| fwd | conv2_2 | g_m2_k8_c2_r3_s3_sl | L2_V1024, L4_V2048 | [original.c](cases/fwd/conv2_2/g_m2_k8_c2_r3_s3_sl/original.c) | [separate.c](cases/fwd/conv2_2/g_m2_k8_c2_r3_s3_sl/separate.c) | [split.c](cases/fwd/conv2_2/g_m2_k8_c2_r3_s3_sl/split.c) |
| fwd | conv2_2 | g_m4_k4_c2_r3_s3_sl | L2_V4096, L4_V512 | [original.c](cases/fwd/conv2_2/g_m4_k4_c2_r3_s3_sl/original.c) | [separate.c](cases/fwd/conv2_2/g_m4_k4_c2_r3_s3_sl/separate.c) | [split.c](cases/fwd/conv2_2/g_m4_k4_c2_r3_s3_sl/split.c) |
