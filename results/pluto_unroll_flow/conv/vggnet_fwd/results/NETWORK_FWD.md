# Forward kernels μέσα σε ολόκληρο MiniVGGNet: FPGA

MiniVGGNet full (C1=32, C2=64, FC1=512), fp32, training mode από He init, batch 2,
1 step, χωρίς eval. Ολόκληρο το step (forward → loss → backward → SGD) γίνεται compile.
Οι κύκλοι τυπώνονται αμέσως μετά το forward. Ο πυρήνας σταματά (reset) μόλις το report
είναι πλήρες, όσο τρέχει ακόμη το backward, που δεν μετριέται. Το conv2 είναι το conv1_2 και
το conv4 το conv2_2. Τα αντικαθιστά ο rank-1 kernel κάθε bitstream και layout από το
`fpga/results/top5_kernel_measurements.csv`. Ίδιος compiler, flags, runtime και linker
script με τις απομονωμένες μετρήσεις (`fpga/build_fpga.sh`). Τα kernel sources είναι
byte-identical αντίγραφα. Κάθε run γίνεται σε φρέσκο programming του bitstream.

Χρονομέτρηση ανά εικόνα με `fence; csrr cycle`:
**kernel** = μόνο η κλήση του kernel, δηλαδή το ίδιο παράθυρο με το απομονωμένο harness.
**σύνολο** = padding + kernel (+ compaction στο Flat).
Τα transposes NCHW↔NHWC, το packing βαρών και το αντίγραφο της εξόδου του NCHW
είναι εκτός χρόνου. Median = κάτω μεσαία τιμή των κλήσεων (μία ανά εικόνα του batch).

Μετρημένα runs: 12/12.

## Δίνει ο compiler διαφορετικό κώδικα μέσα στο δίκτυο;

**24/24** kernel functions έχουν ίδιες εντολές με το μετρημένο ELF. Στη σύγκριση οι διευθύνσεις γίνονται offsets και τα pc-relative γίνονται `σύμβολο+offset`. Αλλάζει μόνο η τοποθέτηση: διεύθυνση function και arrays mod 64. Λεπτομέρειες: `results/code_compare.json`.

## L2_V256

| layout | layer | kernel | απομονωμένο data0 | δίκτυο kernel median (min–max) | Δ median | pad | compaction | σύνολο median | VERIFY |
|---|---|---|---:|---:|---:|---:|---:|---:|---|
| Flat | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | 3,477,463 | 3,597,285 (3,597,285–3,628,888) | +3.45% | 128,834 | 152,395 | 3,884,339 | PASS |
| Flat | conv2_2 | `p_id_k1_c4_u4_m4_sl` | 3,921,598 | 4,063,953 (4,063,953–4,073,321) | +3.63% | 79,674 | 107,289 | 4,251,952 | PASS |
| NCHW | conv1_2 | `g_m4_k4_p1_c2_sl` | 3,183,273 | 3,301,712 (3,301,712–3,330,979) | +3.72% | 125,704 | — | 3,427,416 | PASS |
| NCHW | conv2_2 | `g_m2_k4_p3_c1_sl` | 4,163,310 | 4,273,229 (4,273,229–4,306,298) | +2.64% | 80,910 | — | 4,354,139 | FAIL |
| NHWC | conv1_2 | `p_conv1_2_B32_p2q2_m4_db` | 3,135,784 | 3,198,758 (3,198,758–3,266,500) | +2.01% | 118,235 | — | 3,316,993 | PASS |
| NHWC | conv2_2 | `p_conv2_2_B64_p2q2_m4_db` | 3,053,778 | 3,139,552 (3,139,552–3,164,853) | +2.81% | 61,436 | — | 3,200,988 | PASS |

Σύνολο conv1_2 + conv2_2 ανά εικόνα (median, με padding/compaction): NHWC 6,517,981, NCHW 7,781,555, Flat 8,136,291. Ταχύτερο: **NHWC**.

## L2_V1024

| layout | layer | kernel | απομονωμένο data0 | δίκτυο kernel median (min–max) | Δ median | pad | compaction | σύνολο median | VERIFY |
|---|---|---|---:|---:|---:|---:|---:|---:|---|
| Flat | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | 2,777,752 | 2,838,015 (2,838,015–2,869,082) | +2.17% | 128,597 | 157,178 | 3,128,125 | PASS |
| Flat | conv2_2 | `g_m2_k8_c2_r3_s3_sl` | 3,006,164 | 3,041,545 (3,041,545–3,048,715) | +1.18% | 79,761 | 111,279 | 3,233,398 | PASS |
| NCHW | conv1_2 | `g_m1_k8_p2_c1_sl` | 2,762,721 | 2,827,713 (2,827,713–2,867,690) | +2.35% | 125,896 | — | 2,953,609 | PASS |
| NCHW | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,753,807 | 3,822,370 (3,822,370–3,861,196) | +1.83% | 78,941 | — | 3,901,311 | PASS |
| NHWC | conv1_2 | `p_conv1_2_B32_p2q8_m1_db` | 2,668,556 | 2,675,257 (2,675,257–2,756,468) | +0.25% | 103,462 | — | 2,778,719 | FAIL |
| NHWC | conv2_2 | `p_conv2_2_B64_p4q2_m2_db` | 2,480,898 | 2,531,182 (2,531,182–2,554,829) | +2.03% | 54,054 | — | 2,585,236 | PASS |

Σύνολο conv1_2 + conv2_2 ανά εικόνα (median, με padding/compaction): NHWC 5,363,955, Flat 6,361,523, NCHW 6,854,920. Ταχύτερο: **NHWC**.

## L4_V512

| layout | layer | kernel | απομονωμένο data0 | δίκτυο kernel median (min–max) | Δ median | pad | compaction | σύνολο median | VERIFY |
|---|---|---|---:|---:|---:|---:|---:|---:|---|
| Flat | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | 1,761,198 | 1,832,488 (1,832,488–1,839,826) | +4.05% | 108,375 | 113,910 | 2,058,517 | PASS |
| Flat | conv2_2 | `g_m4_k4_c2_r3_s3_sl` | 2,061,318 | 2,127,419 (2,127,419–2,130,068) | +3.21% | 68,876 | 70,501 | 2,266,796 | PASS |
| NCHW | conv1_2 | `g_m2_k4_p3_c1_sl` | 1,951,488 | 2,025,961 (2,025,961–2,047,158) | +3.82% | 105,487 | — | 2,131,448 | PASS |
| NCHW | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,441,391 | 3,515,679 (3,515,679–3,537,218) | +2.16% | 69,123 | — | 3,584,802 | PASS |
| NHWC | conv1_2 | `p_conv1_2_B32_p4q2_m2_db` | 1,792,206 | 1,883,116 (1,883,116–1,922,656) | +5.07% | 92,673 | — | 1,975,789 | PASS |
| NHWC | conv2_2 | `p_conv2_2_B64_p4q1_m4_db` | 1,554,737 | 1,612,777 (1,612,777–1,623,125) | +3.73% | 48,775 | — | 1,661,552 | PASS |

Σύνολο conv1_2 + conv2_2 ανά εικόνα (median, με padding/compaction): NHWC 3,637,341, Flat 4,325,313, NCHW 5,716,250. Ταχύτερο: **NHWC**.

## L4_V2048

| layout | layer | kernel | απομονωμένο data0 | δίκτυο kernel median (min–max) | Δ median | pad | compaction | σύνολο median | VERIFY |
|---|---|---|---:|---:|---:|---:|---:|---:|---|
| Flat | conv1_2 | `g_m2_k8_c2_r3_s3_sl` | 1,404,149 | 1,432,495 (1,432,495–1,434,932) | +2.02% | 105,324 | 106,784 | 1,647,040 | PASS |
| Flat | conv2_2 | `g_m2_k8_c2_r3_s3_sl` | 1,590,967 | 1,614,273 (1,614,273–1,614,555) | +1.46% | 68,201 | 70,421 | 1,753,177 | PASS |
| NCHW | conv1_2 | `g_m1_k8_p2_c1_sl` | 1,847,986 | 1,916,571 (1,916,571–1,930,641) | +3.71% | 104,756 | — | 2,021,327 | FAIL |
| NCHW | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,438,167 | 3,515,493 (3,515,493–3,537,329) | +2.25% | 68,386 | — | 3,583,879 | PASS |
| NHWC | conv1_2 | `p_conv1_2_B32_p2q8_m1_db` | 1,846,100 | 1,943,646 (1,943,646–1,981,886) | +5.28% | 86,047 | — | 2,029,693 | PASS |
| NHWC | conv2_2 | `p_conv2_2_B64_p2q8_m1_db` | 1,325,821 | 1,326,234 (1,326,234–1,337,902) | +0.03% | 45,137 | — | 1,371,371 | PASS |

Σύνολο conv1_2 + conv2_2 ανά εικόνα (median, με padding/compaction): Flat 3,400,217, NHWC 3,401,064, NCHW 5,605,206. Ταχύτερο: **Flat**.

## Ορθότητα

- flat_L2_V256: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 256, conv1_2 PASS (max |Δ| 3.34e-06), conv2_2 PASS (max |Δ| 6.20e-06), loss None.
- nchw_L2_V256: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 256, conv1_2 PASS (max |Δ| 3.34e-06), conv2_2 FAIL (max |Δ| 1.84e-01), loss None.
- nhwc_L2_V256: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 256, conv1_2 PASS (max |Δ| 4.77e-06), conv2_2 PASS (max |Δ| 5.24e-06), loss None.
- flat_L2_V1024: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 1024, conv1_2 PASS (max |Δ| 3.58e-06), conv2_2 PASS (max |Δ| 6.68e-06), loss None.
- nchw_L2_V1024: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 1024, conv1_2 PASS (max |Δ| 3.58e-06), conv2_2 PASS (max |Δ| 5.48e-06), loss None.
- nhwc_L2_V1024: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 1024, conv1_2 FAIL (max |Δ| 3.75e-02), conv2_2 PASS (max |Δ| 5.48e-06), loss None.
- flat_L4_V512: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 512, conv1_2 PASS (max |Δ| 3.58e-06), conv2_2 PASS (max |Δ| 7.15e-06), loss None.
- nchw_L4_V512: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 512, conv1_2 PASS (max |Δ| 3.58e-06), conv2_2 PASS (max |Δ| 7.15e-06), loss None.
- nhwc_L4_V512: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 512, conv1_2 PASS (max |Δ| 4.77e-06), conv2_2 PASS (max |Δ| 5.72e-06), loss None.
- flat_L4_V2048: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 2048, conv1_2 PASS (max |Δ| 3.34e-06), conv2_2 PASS (max |Δ| 5.72e-06), loss None.
- nchw_L4_V2048: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 2048, conv1_2 FAIL (max |Δ| 1.96e-01), conv2_2 PASS (max |Δ| 5.96e-06), loss None.
- nhwc_L4_V2048: sentinel 0xDEADDEAD, trap flag 0x59C0500B, VLEN 2048, conv1_2 PASS (max |Δ| 6.20e-06), conv2_2 PASS (max |Δ| 6.20e-06), loss None.

Ο έλεγχος τρέχει το αρχικό `fconv3d_CHx3x3_f32` του δικτύου στις ίδιες εικόνες, μετά τις timed κλήσεις, με όριο max |Δ| ≤ 1e-3. Ίδια αποτελέσματα και στο Spike, στο VLEN κάθε bitstream (`build/spike_logs/`).

## Αποτυχίες VERIFY: reruns και διάγνωση

| δίκτυο | layer | round1 | rerun1 | rerun2 |
|---|---|---|---|---|
| nchw_L2_V256 | conv2_2 | FAIL (max \|Δ\| 0.184), kernel 4,273,229 | FAIL (max \|Δ\| 0.184), kernel 4,273,472 | FAIL (max \|Δ\| 0.184), kernel 4,272,761 |
| nhwc_L2_V1024 | conv1_2 | FAIL (max \|Δ\| 0.0375), kernel 2,675,257 | PASS (max \|Δ\| 4.77e-06), kernel 2,674,327 | — |
| nchw_L4_V2048 | conv1_2 | FAIL (max \|Δ\| 0.196), kernel 1,916,571 | FAIL (max \|Δ\| 0.196), kernel 1,915,932 | — |

`results/diagnosis/nchw_L2_V256_rerun2_dump.txt`:

```
nchw_L2_V256 conv1_2 g_m4_k4_p1_c2_sl
  SGD velocities nonzero: 0 (0 = weights not yet updated)
  network output vs float64 reference (both images): max |d| 3.75107e-06, wrong 0/65536
  kernel input == network input of image 1: True, kernel weights == network weights: True
  kernel's own output vs float64 reference from its own I/W/bias (image 1): max |d| 3.04941e-06, wrong 0/32768
nchw_L2_V256 conv2_2 g_m2_k4_p3_c1_sl
  SGD velocities nonzero: 0 (0 = weights not yet updated)
  network output vs float64 reference (both images): max |d| 0.183699, wrong 36/32768
    by image: 0:36
    by k: 0:9 1:9 2:9 3:9
    by y: 0:12 1:12 2:12
    by x: 12:12 13:12 14:12
  kernel input == network input of image 1: True, kernel weights == network weights: True
  kernel's own output vs float64 reference from its own I/W/bias (image 1): max |d| 4.91962e-06, wrong 0/16384
```

`results/diagnosis/nchw_L4_V2048_rerun1_dump.txt`:

```
nchw_L4_V2048 conv1_2 g_m1_k8_p2_c1_sl
  SGD velocities nonzero: 0 (0 = weights not yet updated)
  network output vs float64 reference (both images): max |d| 0.195731, wrong 112/65536
    by image: 0:112
    by k: 0:14 1:14 2:14 3:14 4:14 5:14 6:14 7:14
    by y: 0:56 1:56
    by x: 24:16 25:16 26:16 27:16 28:16 29:16 30:16
  kernel input == network input of image 1: True, kernel weights == network weights: True
  kernel's own output vs float64 reference from its own I/W/bias (image 1): max |d| 2.86737e-06, wrong 0/32768
nchw_L4_V2048 conv2_2 g_m1_k7_p4_c1_sl
  SGD velocities nonzero: 0 (0 = weights not yet updated)
  network output vs float64 reference (both images): max |d| 5.35085e-06, wrong 0/32768
  kernel input == network input of image 1: True, kernel weights == network weights: True
  kernel's own output vs float64 reference from its own I/W/bias (image 1): max |d| 4.69488e-06, wrong 0/16384
```

Μοτίβο και στα δύο ντετερμινιστικά FAIL: λάθος μόνο στην **εικόνα 0** (πρώτη κλήση του kernel), μόνο στο **πρώτο output tile** (πρώτο block Uk καναλιών × πρώτο block P γραμμών) και μόνο σε **λίγα διαδοχικά στοιχεία** του vector (x 24–30 από vl 32 στο L4_V2048, x 12–14 από vl 16 στο L2_V256). Η έξοδος της δεύτερης κλήσης, που υπολογίζεται από τους ίδιους πίνακες I/W/bias του kernel, είναι σωστή, και το glue πακετάρει ακριβώς τα δεδομένα του δικτύου. Ίδιο binary με ίδια δεδομένα δίνει bit-for-bit το ίδιο λάθος. Το `nchw_L4_V2048` είναι byte-identical με το `nchw_L2_V1024`, που περνά στο L2_V1024.

Spike με την ίδια ακολουθία `rand` του newlib, δηλαδή με ίδια δεδομένα μέχρι το rounding των reductions (`results/diagnosis/spike_same_data.txt`, Σ|x| της εισόδου κατά 5·10⁻⁷ από το JTAG dump), περνά και στα δύο layers και στις δύο εικόνες, και για τα τρία δίκτυα. Τα σφάλματα είναι λοιπόν συμπεριφορά του hardware στην πρώτη κλήση, όχι του κώδικα. Το NHWC L2_V1024 conv1_2 είναι διαλείπον (FAIL στο round1, PASS στο rerun1). Οι κύκλοι των runs με FAIL συμπίπτουν με τα reruns (≤0.1%), γι' αυτό διατηρούνται στους πίνακες, σημειωμένοι.

## Αρχεία

- `results/forward_cycles.csv`: μία γραμμή ανά run × bitstream × layout × layer, κύκλοι kernel/pad/compaction/σύνολο της κάθε εικόνας, απομονωμένη τιμή, Δ%, VERIFY.
- `results/network_fwd_calls.csv`: κάθε timed κλήση κάθε run σε κύκλους (round1, rerun*, και το πρώτο test run με batch 16 / He-normal, από JTAG readout).
- `VERIFY_FAILURES.md`: τα λάθη του VERIFY, τι ελέγχθηκε, τι μένει ανοιχτό.
- `results/network_fwd.csv`: μία γραμμή ανά bitstream × layout × layer (round1), median/min/max.
- `results/round1/`, `results/rerun*/`: τα consoles του FPGA (md5-verified).
- `results/diagnosis/`: JTAG dumps των FAIL (`dump_layer.py`) και Spike με ίδια δεδομένα.
- `results/code_compare.json`: σύγκριση κώδικα μηχανής ανά kernel.

