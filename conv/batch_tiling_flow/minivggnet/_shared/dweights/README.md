> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# dWeights — χάρτης φακέλων

Νεότερη περίπτωση: [άμεσο gather από X χωρίς im2col packing](direct_gather/README.md).

Η τρέχουσα direct παραγωγή ακολουθεί:

```text
conv_nchw.c / conv_flat.c / conv_nhwc.c
                  ↓ Pluto + batch-only cache tiling
              batch_only/          scalar C
                  ↓ RVV lowering + επιλεγμένα unrolls
              rvv_batch_only/      RVV C με inline assembly
```

| Φάκελος | Τι περιέχει | Ρόλος |
|---|---|---|
| [batch_only/](batch_only/README.md) | 18 scalar kernels, `out.c`, `tile.sizes`, metadata/logs | Τρέχουσα scalar βάση. Μόνο το batch χωρίζεται σε cache tiles· οι άλλοι άξονες παραμένουν ολόκληροι. |
| [rvv_batch_only/](rvv_batch_only/README.md) | 39 direct RVV kernels NCHW/Flat, ανά layout/layer/batch/LMUL/unroll | Αρχική βάση αναφοράς. Τα παλιά NHWC (KRSC) αφαιρέθηκαν και δεν ξαναπαράχθηκαν εδώ. |
| [rvv_unrolled/](rvv_unrolled/README.md) | 3.276 direct RVV kernels με πραγματικά output blocks και Un1/2 (NHWC: k SIMD, dW σε RSCK) | Τρέχουσα συλλογή unrolls για μετρήσεις. Η συλλογή των60 παραμένει baseline. Τα `kernels.csv` και `high_occupancy.csv` δίνουν όλους τους παράγοντες. |
| [unroll_options/](unroll_options/README.md) | Κατάλογος των 1.092 υλοποιημένων συνδυασμών, κοινών στα batches16/32/64 | Ευρετήριο παραμέτρων προς το `rvv_unrolled/`. Δεν είναι δεύτερη παραγωγή κώδικα. |
| [im2col_gemm/](im2col_gemm/README.md) | 24 packing+GEMM wrappers (NCHW/Flat· το NHWC αφαιρέθηκε, στο suite μόνο NCHW) και οι αντιγραμμένοι FC GEMM kernels e32/e16 στο `kernel/` | Εναλλακτική υλοποίηση του ίδιου dW μέσω πολλαπλασιασμού πινάκων, με δικό της workspace-aware batch tile. |
| [dataflows_v2/](dataflows_v2/RESULTS.md) | 18 παλιότερα scalar kernels με αυτόματο tiling σε περισσότερους άξονες | Έγκυρη προηγούμενη βάση με το διορθωμένο μοντέλο, διατηρείται για σύγκριση. Δεν τροφοδοτεί τη νέα batch-only RVV συλλογή. |
| [NHWC_PLUTO.md](NHWC_PLUTO.md) | NHWC dW (RSCK) μέσω του αυθεντικού Pluto: [order_scalar/](../../../dweights/order_scalar) μόνο loop ordering, `batch_only/output_stationary/nhwc_*` batch-only tiling, [auto_tiled/](../../../dweights/auto_tiled) αυτόματο tiling (crash του μοντέλου) | Παράγεται από το `produce_nhwc.py`. Η παλιά KRSC σειρά αφαιρέθηκε: [CLEANUP_NHWC_KRSC.json](CLEANUP_NHWC_KRSC.json). |
| `__pycache__/` | Αυτόματα Python bytecode caches | Βοηθητικός φάκελος της Python. |

**Κανόνας προσπελάσεων:** όπου χωρά η spatial sliding εκδοχή, κρατάμε μόνο `s3_sl`: ένα input vector load και δύο slides με scalar fills για τα τρία γειτονικά taps. Οι ανταγωνιστικές spatial `ld` εκδόσεις αφαιρέθηκαν. `ld` παραμένει στο NHWC (k SIMD, η μόνη μορφή του) και στο Flat m8 ως fallback του σημερινού register budget.

Το **batch-only** δηλώνει πολιτική cache tiling, όχι διαφορετικό convolution/dataflow. Το **RVV** δηλώνει ότι έχει γίνει vectorization.

Τα spatial `s3_sl` της παλιάς συλλογής των60 κάνουν σειριακή επαναχρησιμοποίηση με slides. Στο νέο `rvv_unrolled/` υπάρχει early load του επόμενου stream όπου χωρά το pipeline με τέσσερα input buffers και όλα τα απαιτούμενα G vectors. Όπου δεν χωρά, διατηρούνται compact slides με σαφή ένδειξη `forward_pipeline=False`. Το υποχρεωτικό αρχικό load είναι χωριστό από τον επαναλαμβανόμενο ρυθμό δύο slides και ενός επόμενου load. Ο [κατάλογος unrolls](unroll_options/README.md) πλέον περιγράφει υλοποιημένους και παραγόμενους συνδυασμούς· αντικαθιστά την προηγούμενη εκτίμηση.

Στο `batch_only/`, οι υποφάκελοι `reduction/` και `output_stationary/` δηλώνουν την προοριζόμενη RVV κατηγορία. Τα `out.c` εκεί παραμένουν scalar. Ο τελικός direct RVV κώδικας βρίσκεται στο `rvv_batch_only/`.

Παραδείγματα για άνοιγμα:

- [Scalar Flat](../../conv1_2/dWeights/FLAT/implementations/batch_only/reduction/n64_fp32/out.c).
- [RVV Flat με s3 και slides](../../conv1_2/dWeights/FLAT/implementations/rvv_batch_only/n64_fp32/m4_s3_sl/rvv.c).
- [RVV NHWC, k SIMD, Uc3/Ur3/Us3](../../conv1_2/dWeights/NHWC/implementations/rvv_unrolled/n16_fp32/k1c3r3s3_n2_m1_ld/rvv.c).
- [FP32 im2col+GEMM wrapper](../../conv1_2/dWeights/NCHW/implementations/im2col_gemm/n16_fp32/e32/rvv.c) και [ο GEMM που καλεί](im2col_gemm/kernel/gemm32.c).

Στους φακέλους των RVV kernels:

- `rvv.c`: ο κώδικας με τις πραγματικές RVV εντολές.
- `host.c`: native μοντέλο για ελέγχους, όπου υπάρχει.
- `rvv.o` / `disassembly.txt`: compiled object και assembly για τα επιλεγμένα δείγματα.
- `result.json` / `metadata.json`: παράμετροι, προέλευση και κατάσταση ελέγχων.
- `generation_sources/`: αποθηκευμένα αντίγραφα των generators/πηγών για αναπαραγωγιμότητα.

Όλα καλύπτουν conv1_2/conv2_2, N16/32/64 και NCHW/Flat/NHWC, ανάλογα με τη συλλογή. Οι έλεγχοι ορθότητας/compiled code είναι δειγματοληπτικοί. Δεν υπάρχουν νέες FPGA μετρήσεις σε αυτούς τους φακέλους.

[Αναλυτική καταγραφή υλοποιήσεων](../../../../docs/conv/BATCH_ONLY_IMPLEMENTATIONS.md), [συνολική κατάσταση](../../../../results/conv/BACKWARD_IMPLEMENTATION_STATUS.json), [dW audit](../../../../results/conv/backward_validation/FINAL_AUDIT.json).
