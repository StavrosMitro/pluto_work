# Κελιά χωρίς αλλαγή στο v2

| Κελί | Γιατί δεν αλλάζει | Runs |
|---|---|---:|
| dW NHWC (`dWeights_pluto_order/NHWC`), 4 layers | Η αλλαγή 1 δεν φέρνει κάτι, γιατί η έξοδος του dW είναι μικρή. Ο κώδικας μένει ίδιος με του v1. | top-1: 8 · top-3: 24 |
| `dWeights_pluto_order/NCHW` | Χάνει παντού από το horizontal NCHW: 1.2–2.4 G κύκλοι έναντι 0.2–0.6 G στα conv1_2 και conv2_x, και 89–94 M έναντι 16–22 M στο conv1_1. | 0 |
| `fwd_fused_conv_relu/NHWC` | Εκτός σύγκρισης, ακόμη ανοιχτό. | 0 |
| conv1_1 `fwd/FLAT` | Κάνει ήδη ένα πέρασμα (C=3). | 0 |

Τα dW NHWC ξανατρέχουν στο ίδιο session με τα v2. Έτσι η τιμή τους μετριέται με τον harness του v2, που δίνει το packing χωριστά. Λίστα: [runs/top3_dinput_flat_dw_nhwc.tsv](runs/top3_dinput_flat_dw_nhwc.tsv). Στο conv1_1 πέρασαν μόνο 3 variants, άρα στο top-3 μπαίνει και το `simple`.

Για τα κελιά με 0 runs ισχύουν οι αριθμοί του v1.

**Σύγκριση dW NHWC (v1):**

| Baseline | Κάλυψη | Λόγος |
|---|---|---|
| pluto_flow | όλα τα κελιά | 1.5–2.1× |
| TileMind | conv2_1 | ~1.0 |
| batch tiling | conv1_2, conv2_2 | |
