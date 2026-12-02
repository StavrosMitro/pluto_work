> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Vectorization και unrolls για gather dWeights

Ο [unroll_gather.py](unroll_gather.py) προσαρμόζει την πολιτική του FC1
`fc/minivggnet/_shared/unroll.py`: output-stationary accumulators, όλοι οι
componentwise-maximal row×SIMD-strip συνδυασμοί, δύο shared operand buffers,
double-buffer reduction pipeline και ξεχωριστή element-tail φάση.
Ο FC1 κώδικας δεν τροποποιήθηκε. Το provenance hash του καταγράφεται στο manifest.

Η νέα εκδοχή φορτώνει u32 offsets και εκτελεί vluxei32.v από το τρέχον X.
Το ίδιο gathered vector χρησιμοποιείται από όλες τις unrolled output rows.
Το dY διαβάζεται σε native NCHW. Δεν κατασκευάζονται packed A ή im2col B.

## Σύνδεση με το πραγματικό Pluto C

Το script ελέγχει hashes scalar/contract, τις δηλωμένες διαστάσεις, το MAC
και το πραγματικό AST του `lut_flow/pluto/out.c`. Διατηρεί τα εξωτερικά cache
loops και τα πραγματικά k/n tile bounds. Ελέγχει ανεξάρτητα ότι τα cache
loops καλύπτουν κάθε (k,n) ακριβώς μία φορά.

Το υποστηριζόμενο point nest είναι k,n,h,w,c,r,s με ολόκληρα h,w,c,r,s.
Ενώνει c,r,s σε contiguous KCRS features D=C*9 και h,w σε spatial q.
Μετακινεί το feature strip έξω από τη reduction για register accumulators,
χωρίς να αλλάξει τις cache tile περιοχές ή τη σειρά n,h,w κάθε αθροίσματος.
Αν το scalar schedule δεν έχει αυτή τη μορφή, σταματά με σφάλμα.

## Registers και ουρές

```text
R*S accumulator groups
2 shared gathered-operand groups
1 shared u32-index group
(R*S + 3)*LMUL <= 32 physical vector registers
```

Το index group έχει ίδιο EMUL με το data group επειδή SEW=EEW=32.
Τα groups είναι aligned και disjoint. Δεν εφαρμόζονται φίλτρα 28 registers,
75% coverage ή ceil/pass-count. Το R περιορίζεται στο πραγματικό Tk tile,
το S στα full strips του πραγματικού feature width.

Το gather του επόμενου q εκδίδεται μετά το πρώτο MAC και πριν από τα
υπόλοιπα MACs του προηγούμενου operand, όπως στο FC double-buffer pattern.
Ο q pipeline×2 έχει cleanup για περιττό spatial length. Δεν διασχίζει image
boundaries με λάθος βάση X: κάθε n έχει τη δική του padded εικόνα.

Zero seed στην πρώτη n tile, reload output partials στις επόμενες,
stores μετά από όλη τη reduction του τρέχοντος cache tile. Υποστηρίζονται
row tails, full-strip cleanup και partial element tails.
Το vsetvli μένει έξω από τα cache/MAC loops, μία φορά για main και υπό
συνθήκη μία τελική φορά για element tail. Το strip×1 χρησιμοποιεί το
επιστρεφόμενο VL· τα multi-strip kernels ζητούν το συγκεκριμένο VLMAX τους.

Profiles μόνο VLEN512/1024/2048/4096 και LMUL1/2/4/8, με τον FC useful-LMUL
κανόνα: μεγαλύτερο LMUL παραλείπεται αν το μισό ήδη καλύπτει όλο το D.
Όλες οι directories έχουν προς το παρόν vLEN prefix. Δεν έχει γίνει
VLEN-agnostic ενοποίηση ή καθολική binary deduplication.

## Γιατί διαφέρει το πλήθος παραλλαγών

Όλα τα layers χρησιμοποιούν την ίδια μέθοδο και την ίδια πολιτική παραγωγής.
Το πλήθος προκύπτει από τα πραγματικά όρια, όχι από διαφορετική υλοποίηση:

| Layer | D=C*9 | Μέγιστες rows ανά cache tile Tk | Χρήσιμα VLEN/LMUL profiles | Maximal variants |
|---|---:|---:|---:|---:|
| conv1_1 | 27 | 8 | 5 | 5 |
| conv1_2 | 288 | 16 | 15 | 45 |
| conv2_1 | 288 | 64 | 15 | 45 |
| conv2_2 | 576 | 64 | 16 | 60 |

Το μικρό D27 επιτρέπει μόνο ένα full strip στα ενεργά profiles, με
element cleanup όπου χρειάζεται. Σε VLEN512 είναι χρήσιμα m1 και m2·
στα μεγαλύτερα VLEN μόνο m1. Έτσι προκύπτουν πέντε profiles, με έναν
maximal row συνδυασμό το καθένα.
Τα D288/D576 επιτρέπουν περισσότερα SIMD strips και διαφορετικούς maximal
συνδυασμούς row×strip. Στο D576 είναι χρήσιμο και m8@VLEN4096, ενώ στο D288
το m4 ήδη καλύπτει όλο τον feature άξονα. Τα διαφορετικά Tk μπορούν επίσης
να αλλάξουν τα row factors, ακόμη κι όταν τα τελικά counts συμπίπτουν:
conv1_2 και conv2_1 έχουν 45 variants αλλά όχι πάντα τα ίδια factors.
Το TN επιλέχθηκε στο cache flow· δεν αποτελεί επιπλέον unroll sweep.
Παράγονται όλοι οι componentwise-maximal εφικτοί συνδυασμοί, όπως στο FC flow,
όχι όλοι οι μικρότεροι συνδυασμοί που χωρούν.

## Παραγωγή και χρήση

Από `/home/stavros/pluto_work/conv`:

```sh
/home/stavros/.venvs/tilemind/bin/python -B \
  minivggnet/_shared/dweights/direct_gather/unroll_gather.py \
  --reference minivggnet/conv1_2/dWeights/NCHW/implementations/direct_gather/n32_fp32/reference \
  --flow minivggnet/conv1_2/dWeights/NCHW/implementations/direct_gather/n32_fp32/lut_flow \
  --out-dir minivggnet/conv1_2/dWeights/NCHW/implementations/direct_gather/n32_fp32/unrolls
```

Ανά kernel υπάρχουν `rvv.c`, `host.c` και `metadata.json` (μετά το audit).
Κάθε πραγματικός RVV kernel περιέχει C βρόχους και inline RVV blocks:

```c
void <entry>(const float *padded_X, const float *dense_dY,
             const uint32_t *precomputed_offsets, float *dWeights);
```

Ο caller κάνει padding και προϋπολογίζει offsets με `dw_vector_offsets`.
Ο generated kernel κάνει το output seed· δεν χρειάζεται προηγούμενο zeroing.
Η εκτέλεση πρέπει να χρησιμοποιεί το συμβατό VLEN/LMUL του manifest.

## Έλεγχοι

| Layer | Tk | TN | Variants | FPGA+Spike ABI compiled | Native πλήρες | Spike πλήρες |
|---|---:|---:|---:|---:|---:|---:|
| conv1_1 | 8 | 32 | 5 | 5 | 5 | 5 |
| conv1_2 | 16 | 4 | 45 | 45 | 45 | 4 δείγματα |
| conv2_1 | 64 | 16 | 45 | 45 | 45 | 4 δείγματα |
| conv2_2 | 64 | 8 | 60 | 60 | 60 | 4 δείγματα |

Σύνολο 155 variants, όλες native full-output PASS, 17 πραγματικά Spike PASS.
Κάθε αριθμητικό check χρησιμοποιεί δύο διαφορετικά bounded-integer datasets,
poison output, guards και έλεγχο αμετάβλητων X/dY. Ο ανεξάρτητος FP64 oracle
υπολογίζεται από dense activations με NumPy contractions. Ο ίδιος driver
καλεί τον πραγματικό generated kernel στον Spike και τον host emulator native.
Αυτό δεν αποτελεί γενικό FP32 bitwise ισχυρισμό για κάθε δεδομένο/σειρά FMA.

Το [test_unroll_gather.py](test_unroll_gather.py) ελέγχει exhaustive maximality
σε μικρά grids και numerical fixtures που συνδυάζουν row/strip/element tails,
πολλαπλά reduction tiles, odd-q cleanup και νόμιμο balanced returned VL.

Το [validate_unrolls.py](validate_unrolls.py) κάνει τις μεταγλωττίσεις και τους
ελέγχους (`--compile --native`, προαιρετικό `--spike <kernel names>`).
Τα objects/ELF/logs γράφονται στο `--work-dir`, ενώ τα μικρά evidence reports
μένουν στο `unrolls/validation*.json`.
Το [audit_unrolls.py](audit_unrolls.py) επαληθεύει hashes και ενημερώνει
manifest, per-kernel metadata και run_plan JSON/CSV.

Μεταγενέστερο στάδιο: [155 τελικά measurement images και πλήρης Spike έλεγχος](fpga_single_sweep/READINESS.md).
Η πραγματική FPGA σάρωση καταγράφεται στο [board_runs/RESULTS.md](fpga_single_sweep/board_runs/RESULTS.md).
Δεν έχει γίνει καθολικό assembly spill audit. Οι τυχόν hardware minima είναι
single-run αποτελέσματα, όχι repeated statistical estimates.
