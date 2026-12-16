# Σύγκριση με τα baselines

## Κανόνες για να είναι συγκρίσιμα τα runs του v2

**Με το v1** αλλάζει μόνο ο kernel:
- **Ίδια βάση:** ίδιος harness (byte-identical) και ίδιες συναρτήσεις padding, περιστροφής και compaction.
- **Ίδιο build:** ίδια flags (`build.py` του v1), ίδια bitstreams (ίδιο sha), `DATASETS=1`, `HOST_EXPECTED`, και NO_CHECK στα ίδια κελιά.
- **Ονόματα:** ίδια ονόματα variants.
- **Μετρική:** `total_with_packing` και στα δύο. Το v1 το παίρνει από τα `status.json`, όχι από το `results.csv`.
- **Έλεγχος drift:** τα dW NHWC ξανατρέχουν με το ίδιο binary (ίδιο md5). Αν αποκλίνουν > 0.5% από το v1, σταματάμε.

**Με το TileMind:**
- **Ίδιο εύρος χρόνου:** ο driver του TileMind μετράει `prepare()` (padding, και στο dInput περιστροφή βαρών) + kernel + `dense_output()` (compaction του FLAT). Αυτό είναι το ίδιο εύρος με το `total_with_packing` του coalesced.
- **Γνωστές ασυμμετρίες:**
  - Στο dInput/NHWC η περιστροφή γίνεται με vector εντολές στο coalesced και με scalar στο TileMind. Στο conv2_1 αυτό δίνει περίπου 0.5% υπέρ του coalesced.
  - Το padding είναι διανυσματικό και στα δύο, αλλά με διαφορετικό κώδικα (TileMind m8).
  - Τα δεδομένα του TileMind είναι μικροί ακέραιοι. Αυτό δεν επηρεάζει τον χρόνο.
- **Κανόνας ανάγνωσης:** λόγος = TileMind `total` / v2 `total_with_packing`.

  | Λόγος | Σημαίνει |
  |---|---|
  | > 1.02 | το v2 είναι πιο γρήγορο |
  | < 0.98 | το v2 είναι πιο αργό |
  | 0.98–1.02 | ίδιο |

- **Πού γίνεται η απευθείας σύγκριση:** όπου υπάρχει TileMind (πίνακας κάλυψης πιο κάτω):
  - conv2_1, όλα τα κελιά (fwd/NCHW και dInput/NCHW μόνο στο L2_V1024),
  - conv1_1, fwd και dW,
  - dW NCHW στα conv1_2 και conv2_2.

  Στα υπόλοιπα κελιά δεν υπάρχει μέτρηση TileMind.

## Bitstreams

Μόνο τα L2_V1024 και L4_V2048, γιατί είναι τα μόνα που έχουν όλα τα flows.

## Τι περιλαμβάνει ο χρόνος

| Flow | Τι μετριέται |
|---|---|
| coalesced v1, v2 | padding + kernel + compaction, και packing χωριστά (`total_with_packing`) |
| pluto_flow | padding + kernel + compaction, με το packing μέσα στο padding |
| batch tiling | μόνο ο kernel |

- **coalesced v1 και v2:** ίδιος harness (byte-identical). Το packing των βαρών του dInput μετριέται χωριστά και δεν περιέχεται στο `total`. Συγκρίνουμε το `total_with_packing`.
- **Πού βρίσκεται το packing:** το `results.csv` του coroni **δεν έχει στήλη packing**. Η 11η στήλη είναι το `bad`. Το packing υπάρχει μόνο στο `status.json` κάθε run. Το packing του v1 είναι 49–493 K κύκλοι, δηλαδή 0.1–0.6% του total.
- **pluto_flow:** packing=0 λόγω του bug του `.got`, και η περιστροφή είναι μέσα στο padding. Το `total` του είναι ήδη «με packing».
- **Snapshot της 13/12:** χρησιμοποιεί σωστά το `total_with_packing` του coalesced.
- **dInput/NHWC:** το coalesced κάνει την περιστροφή με vector εντολές, το pluto_flow με scalar. Η scalar περιστροφή κοστίζει 4.7–6 φορές περισσότερο. Αυτό δίνει στο coalesced πλεονέκτημα 0.1–1.7% του total έναντι του pluto_flow.
- **batch tiling:** padding, περιστροφή και compaction γίνονται εκτός χρόνου (`_shared/dinput/notes/FPGA_N32_RESULTS_2026-10-30.md`).

Έτσι βγαίνουν δύο πίνακες:

1. `total_with_packing` του v2 έναντι v1, pluto_flow και TileMind.
2. Kernel με kernel έναντι του batch tiling.

Το scope αλλάζει τον λόγο αισθητά. Το padding είναι 2–10% των totals και το compaction του FLAT 3–7%. Παραδείγματα στο L4_V2048, πρώτα με totals και μετά kernel με kernel:

| Κελί | Totals | Kernel με kernel |
|---|---:|---:|
| conv1_2 dInput/FLAT | 0.89 | 1.06 |
| conv2_2 dInput/NHWC | 0.995 | 1.02 |
| conv1_2 dInput/NCHW | 0.74 | 0.79 |

## Κάλυψη

P = pluto_flow, T = TileMind, B = batch tiling. Σε παρένθεση το μόνο bitstream, όπου λείπει το άλλο. Η πηγή είναι το `results/pluto_coalesced_flow/speedup_snapshot_20261213.csv`. Το conv1_1 δεν είναι στο snapshot και η στήλη του προέρχεται από την ανάλυση της 14/12.

| Kernel | conv1_1 | conv1_2 | conv2_1 | conv2_2 |
|---|---|---|---|---|
| fwd/NCHW | P T | P | P T(L2) | P |
| fwd/NHWC | P T | P | P T | P |
| fwd/FLAT | P T | P | P T | P |
| dInput/NCHW | — | P B | P T(L2) | P B(L2) |
| dInput/NHWC | — | P B | P T | P B |
| dInput/FLAT | — | P B | P T | P B |
| dW/NCHW | P T | P T B | P T | P T B |
| dW/NHWC | P T | P B | P T | P B |
| dW/FLAT | P T | B | P T | P(L4) B |

## Runs των baselines

| Επιλογή | pluto_flow | TileMind | batch tiling | Σύνολο |
|---|---:|---:|---:|---:|
| top-1 | 66 | 32 | 23 | 121 |
| top-3 | 182 | 92 | 65 | 339 |

Ανοιχτό: top-1 ή top-3. Οι αριθμοί μετράνε σημεία × bitstream.

Στο pluto_flow, τα 8 κελιά `dWeights_reduction_NCHW/_flat` τρέχουν με `--nointratileopt`. Αυτό ευνοεί το baseline και μένει όπως είναι.
