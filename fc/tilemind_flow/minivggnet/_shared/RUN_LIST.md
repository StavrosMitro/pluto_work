# FC1: τι τρέχει στο board

Παράγεται από το [make_run_list.py](make_run_list.py). Κριτήριο: **100% χρήση του VL**, δηλαδή το
VLMAX = VLEN/32 × LMUL διαιρεί το μήκος του vector loop: 512 για forward και dW pet, 32 για dW rar.
Μόνο db variants (`<run>/unrolled/`). Αναλυτικά, μία γραμμή ανά variant: [run_list.csv](../../../results/fc/run_list.csv).

| Lanes | Bitstream | Run | m1 | m2 | m4 | m8 | Variants |
|---:|---|---|---|---|---|---|---:|
| 2 | L2_V256 | fwd_auto_pet | U 1–30 (VL 8) | U 1–14 (VL 16) | U 1–6 (VL 32) | U 1–2 (VL 64) | 52 |
| 2 | L2_V256 | dw_auto_pet | U 1–30 (VL 8) | U 1–14 (VL 16) | U 1–6 (VL 32) | U 1–2 (VL 64) | 52 |
| 2 | L2_V256 | dw_auto_rar | U 1–30 (VL 8) | U 1–14 (VL 16) | U 1–6 (VL 32) | — | 50 |
| 2 | L2_V256 | dwu_maxfuse | U 1–30 (VL 8) | U 1–14 (VL 16) | U 1–6 (VL 32) | U 1–2 (VL 64) | 52 |
| 2 | L2_V1024 | fwd_auto_pet | U 1–30 (VL 32) | U 1–14 (VL 64) | U 1–6 (VL 128) | U 1–2 (VL 256) | 52 |
| 2 | L2_V1024 | dw_auto_pet | U 1–30 (VL 32) | U 1–14 (VL 64) | U 1–6 (VL 128) | U 1–2 (VL 256) | 52 |
| 2 | L2_V1024 | dw_auto_rar | U 1–30 (VL 32) | — | — | — | 30 |
| 2 | L2_V1024 | dwu_maxfuse | U 1–30 (VL 32) | U 1–14 (VL 64) | U 1–6 (VL 128) | U 1–2 (VL 256) | 52 |
| 2 | L2_V4096 | fwd_auto_pet | U 1–30 (VL 128) | U 1–14 (VL 256) | U 1–6 (VL 512) | — | 50 |
| 2 | L2_V4096 | dw_auto_pet | U 1–30 (VL 128) | U 1–14 (VL 256) | U 1–6 (VL 512) | — | 50 |
| 2 | L2_V4096 | dw_auto_rar | — | — | — | — | 0 |
| 2 | L2_V4096 | dwu_maxfuse | U 1–30 (VL 128) | U 1–14 (VL 256) | U 1–6 (VL 512) | — | 50 |
| 4 | L4_V512 | fwd_auto_pet | U 1–30 (VL 16) | U 1–14 (VL 32) | U 1–6 (VL 64) | U 1–2 (VL 128) | 52 |
| 4 | L4_V512 | dw_auto_pet | U 1–30 (VL 16) | U 1–14 (VL 32) | U 1–6 (VL 64) | U 1–2 (VL 128) | 52 |
| 4 | L4_V512 | dw_auto_rar | U 1–30 (VL 16) | U 1–14 (VL 32) | — | — | 44 |
| 4 | L4_V512 | dwu_maxfuse | U 1–30 (VL 16) | U 1–14 (VL 32) | U 1–6 (VL 64) | U 1–2 (VL 128) | 52 |
| 4 | L4_V2048 | fwd_auto_pet | U 1–30 (VL 64) | U 1–14 (VL 128) | U 1–6 (VL 256) | U 1–2 (VL 512) | 52 |
| 4 | L4_V2048 | dw_auto_pet | U 1–30 (VL 64) | U 1–14 (VL 128) | U 1–6 (VL 256) | U 1–2 (VL 512) | 52 |
| 4 | L4_V2048 | dw_auto_rar | — | — | — | — | 0 |
| 4 | L4_V2048 | dwu_maxfuse | U 1–30 (VL 64) | U 1–14 (VL 128) | U 1–6 (VL 256) | U 1–2 (VL 512) | 52 |
| 4 | L4_V8192 | fwd_auto_pet | U 1–30 (VL 256) | U 1–14 (VL 512) | — | — | 44 |
| 4 | L4_V8192 | dw_auto_pet | U 1–30 (VL 256) | U 1–14 (VL 512) | — | — | 44 |
| 4 | L4_V8192 | dw_auto_rar | — | — | — | — | 0 |
| 4 | L4_V8192 | dwu_maxfuse | U 1–30 (VL 256) | U 1–14 (VL 512) | — | — | 44 |

**Σύνολο: 1030 variants σε 21 τρεξίματα του board** (ένα binary ανά run και bitstream). Το dW rar δεν τρέχει από V2048 και πάνω: ακόμα και με m1 το VLMAX ξεπερνά τα 32 στοιχεία του tile.

Τα fwd_auto_pet και fwd_auto_rar έχουν την ίδια nest (ίδια tiles και σειρά), άρα ίδιο κώδικα. Αρκεί να τρέξει μόνο το fwd_auto_pet· το fwd_auto_rar εξαιρείται από τη λίστα εκτέλεσης.
