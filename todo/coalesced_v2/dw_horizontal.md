# Horizontal dWeights (`dWeights_reduction_NCHW`, `dWeights_reduction_flat`)

Κελιά: 4 layers × 2 = 8.

## Αλλαγές

- **4, `uk>1`:**
  - **Σήμερα:** στα conv1_2, conv2_1 και conv2_2 το `k` είναι ο πιο αργός άξονας του `p`, οπότε όλα τα variants έχουν `uk=1`. Στο conv2_1 είναι `I[n][p % 32]` και `dO[n][p / 32]`. Στο conv1_2 το `p` περιέχει και το `r`: `p = (k·C + c)·3 + r`.
  - **Στο v2:** νέα `scalar.c` με το `k` ως πιο γρήγορο άξονα και νέο Pluto run με την ίδια εντολή. Μπαίνει μόνο αν ο Pluto δώσει ξανά ένα πέρασμα και ≤ 2 MiB.
  - **conv1_1:** έχει ήδη `uk` από 1 έως 10, οπότε δεν αλλάζει.
- **6, `vfslide1down` υπό `tu`:** νέο mode, μόνο αν περάσει πρώτα απομονωμένο τεστ στο board. Τα παλιά grouped με `us` ≥ 2 κόλλαγαν στο board.
- **Τι δεν μπαίνει:**
  - Η αλλαγή 2, γιατί τα spills κοστίζουν 2–3% και δεν τα μελετάμε.
  - Η αλλαγή 1, γιατί η έξοδος του dW είναι μικρή.

## Runs: όλα

Τρέχουν όλα τα `grouped_sp` που ισχύουν σε κάθε VLEN, σε κάθε κελί και bitstream. Είναι NO_CHECK όπως στο v1: κύκλοι από το board, έλεγχος αποτελέσματος στο Spike.

| | Ανά bitstream | Σύνολο runs | Χρόνος |
|---|---:|---:|---:|
| v1, μετρημένο | 343 (L2_V1024), 338 (L4_V2048) | 681 | |
| v2 με `uk>1` (εκτίμηση) | | ~900 (700–1.100) | ~9 h |
| v2 και με την αλλαγή 6 (εκτίμηση) | | περίπου διπλάσια | |

Η εκτίμηση για το v2 υποθέτει ότι ο χώρος των conv1_2, conv2_1 και conv2_2 μεγαλώνει περίπου όσο του conv1_1, που έχει ήδη `uk>1`: 21 NCHW και 88 flat ανά bitstream. Τον ακριβή αριθμό τον δίνει ο generator, και τότε μπαίνει στο `runs/`.

## Τι περιμένουμε

Στο conv1_1 το `uk` μετρήθηκε μέσα στο ίδιο κελί, `uk` 2–4 έναντι `uk=1`:

| Κελί | Κέρδος |
|---|---|
| NCHW | ×1.32–1.61 |
| FLAT | ×1.06–1.09 |

Ακόμη και έτσι, στα conv2_x το horizontal dW θα μείνει περίπου στο 0.35–0.75 του TileMind και του batch tiling (εκτίμηση).

## Σύγκριση (v1)

| Baseline | dW NCHW | dW FLAT |
|---|---|---|
| pluto_flow | 3.1–6.0× | conv2_1, και conv2_2 μόνο στο L4_V2048 |
| TileMind | 0.24–0.76 (conv1_1, conv1_2, conv2_1, conv2_2) | 0.65–0.69 (conv2_1) |
| batch tiling | 0.23–0.61 (conv1_2, conv2_2) | 0.71–0.83 (conv1_2, conv2_2) |

## Ανοιχτό: conv1_2, `uk=1` λόγω της σειράς του coalescing (15/12)

**Γιατί κάναμε coalescing στο dW.** Ο στόχος ήταν ένα reduction πέρασμα με αποτύπωμα ≤ 2 MiB. Χωρίς coalescing, ο Pluto κόβει την αναγωγή `n,h,w` σε πολλά skewed tiles. Παράδειγμα από το pluto_flow στο conv2_2 (`conv/pluto_flow/minivggnet/conv2_2/dWeights_reduction_*/tiled.c`, και ο πίνακας στο `conv/pluto_coalesced_flow/minivggnet/conv2_2/COALESCING_AND_REDUCTION.md`):

| Κελί | Output tile | Reduction περάσματα ανά output tile |
|---|---|---:|
| horizontal NCHW | box 32k × 16c × 9 taps (`uk` έως 10) | έως 342 |
| horizontal FLAT | box 32k × 40c | 115 |
| dW NHWC | | 512 |

Κάθε πέρασμα τελειώνει με `vfredusum` και store στο dW, και το επόμενο πέρασμα το ξαναφορτώνει.

Το coalescing συνενώνει τις διαστάσεις εξόδου:
- **conv2_2:** `p = 64k+c` και `x = 3r+s`.
- **conv1_2:** `p = 96k+3c+r`.

Τότε ο Pluto βγάζει tiles `p/32` και βάζει όλη την αναγωγή σε ένα tile, δηλαδή ένα πέρασμα. Στο board το v1 είναι ταχύτερο από το pluto_flow κατά 2.9–6.0× στο NCHW και 1.9–4.9× στο FLAT (`results/pluto_coalesced_flow/speedup_snapshot_20261213.csv`).

**Το τίμημα.** Ένα tile είναι 32 διαδοχικά `p`. Όταν το `k` είναι αργό, και τα 32 πέφτουν σε ένα `k`, άρα `uk=1`. Τα άλλα flows:
- **pluto_flow:** box με 32 k, αλλά εκατοντάδες περάσματα.
- **TileMind και batch tiling:** έχουν και τα δύο, `uk` 4–7 και ένα πέρασμα.

Η ίδια αιτία κάνει το `dWeights_pluto_order/NCHW` του v1 να χάνει από το pluto_flow (0.74–0.82×, `uk1` έναντι `uk5`). Αυτό το κελί δεν τρέχει στο v2 ([unchanged.md](unchanged.md)).

**Κατάσταση:**
- **conv2_1, conv2_2:** λύθηκε με την αλλαγή 4. Με `p = K·c+k`, το tile είναι 32 k ενός c, με ένα πέρασμα και 1.04–1.17 MiB.
- **conv1_2:** το k-fast δίνει κι εδώ ένα πέρασμα, αλλά 4.14 MiB στο NCHW και 4.39 MiB στο FLAT, πάνω από τα 2 MiB. Μένει `uk=1` (`conv/pluto_coalesced_v2_flow/investigation/kfast_dweights.tsv`· τα trials υπάρχουν στο `investigation/trials/conv1_2_kfast`).
  - Η αιτία είναι το dO: 32·32·32·4 B = 128 KiB ανά `k`, άρα 4 MiB για 32 k. Στο conv2_1 είναι 32 KiB ανά `k`, άρα 1 MiB.
- **Για `uk>1` με ≤ 2 MiB στο conv1_2** θα έπρεπε να κοπεί το `n`. Αυτό σημαίνει reduction tiles και πολλά περάσματα, όπως στο fwd/FLAT του v1, και ο Pluto δεν το διαλέγει.
- **Ασυνέπεια:** στην αλλαγή 5 (fwd/FLAT) δεχτήκαμε το schedule του Pluto με MAC tile πάνω από 2 MiB: 4.94 MiB στο conv2_2, 3.59 MiB στο conv2_1, 4.31 MiB στο conv1_2 (`investigation/schedule_changes.tsv`). Στην αλλαγή 4 όμως το όριο εφαρμόστηκε.

**Απόσταση στο conv1_2.** Kernel κύκλοι σε M. v2 lean από τα lean top (15/12), που το lean rest μπορεί ακόμη να αλλάξει. NF = NUMERICAL_FAIL.

| Κελί | v2 lean | batch tiling, PASS | batch tiling, με NF |
|---|---:|---:|---:|
| NCHW L2_V1024 | 327.4 | 222.8 (`k3c1r3s3`) | 178.3 (`k4c2r1s3`) |
| NCHW L4_V2048 | 264.6 | — | 110.0 (`k4c2r1s3`) |
| FLAT L2_V1024 | 254.2 | 232.3 (`k3c1r1s3_m2`) | 196.6 (`k4c2r1s3`) |
| FLAT L4_V2048 | 136.3 | 110.7 (`k4c1r2s3`) | 103.4 (`k4c2r1s3`) |

Έναντι του TileMind στο NCHW (total), ο λόγος TileMind/v2 είναι 0.831 στο L2_V1024 και 0.675 στο L4_V2048. Στο L4 το καλύτερο του TileMind είναι GEMM, όχι horizontal.

**Επιλογές** (αποφασίζει ο χρήστης):
1. **Μένει `uk=1` με ≤ 2 MiB.** Είναι η σημερινή κατάσταση.
2. **k-fast με 4.1–4.4 MiB.** Tiles του ίδιου του Pluto, ένα πέρασμα, `uk>1`. Είναι εξαίρεση στο όριο των 2 MiB, όπως στην αλλαγή 5, και γράφεται στο `schedule_changes.tsv`. **Πρόταση.** Αυτό κάνουν ουσιαστικά και το batch tiling και η πρόταση `(uk,uc,ur,us,un) = (4,2,1,3,1)` που είδαμε στις 15/12. Κανένα από τα δύο δεν έχει όριο footprint.
3. **`uk>1` με κομμένο `n`.** Θέλει tile που δεν διαλέγει ο Pluto, άρα αντίκειται στον κανόνα «tiling από τον Pluto», και φέρνει πολλά περάσματα.

**Αν εγκριθεί το 2:**
1. `investigation/scripts/kfast_dweights.py --apply` για το conv1_2, με εξαίρεση από το όριο.
2. Generator: lean variants με `uk>1`.
3. Host και Spike.
4. Board στα L2_V1024 και L4_V2048, NCHW και FLAT.
