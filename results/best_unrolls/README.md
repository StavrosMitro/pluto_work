# Καλύτερα unrolls ανά layer, kernel, layout και flow

Το πιο γρήγορο μετρημένο RVV kernel (source) κάθε flow, ανά layer, πέρασμα (kernel) και layout, στα L2_V1024 και L4_V2048. Τα αρχεία βγαίνουν από το `collect_best_unrolls.py` (εκεί και οι κανόνες).

- **Δομή:** `<layer>/<kernel>/<layout>/<flow>/<bitstreams>__[<μορφή>__][NF__]<variant>.c`.
- **bitstreams:** `L2_V1024`, `L4_V2048`, ή `L2_V1024+L4_V2048` όταν το ίδιο variant είναι το καλύτερο και στα δύο.
- **μορφή:** στα Pluto flows το dWeights NCHW έχει δύο kernels: `output_lanes` (lanes στην έξοδο) και `horizontal` (lanes στην αναγωγή). Το dWeights FLAT τους είναι horizontal.
- **Καλύτερο:** οι λιγότεροι κύκλοι από τα PASS και NO_CHECK. NO_CHECK έχουν τα horizontal dW, που ελέγχονται στο Spike.
- **`NF__`:** όταν ένα NUMERICAL_FAIL είναι πιο γρήγορο από το καλύτερο PASS, μπαίνει δίπλα του. Ο έλεγχος στο board είναι bitwise.
- **Κύκλοι:** μετρική κάθε flow, στη στήλη `metric` του `index.csv`. pluto_flow και coalesced v1/v2: συνολικός χρόνος με packing. TileMind, batch tiling, pluto_unroll: η στήλη `cycles` του `measurements.csv` τους. Οι κύκλοι κατατάσσουν μέσα σε ένα flow· μεταξύ flows συγκρίνονται μόνο ίδιες μετρικές.
- **Batch:** όλα τα flows μετρήθηκαν με batch 32, εκτός από το pluto_unroll (batch 1, μόνο fwd στα conv1_2 και conv2_2). Οι κύκλοι του δεν συγκρίνονται με των άλλων (στήλη `batch` του `index.csv`).
- **Έλεγχος:** κάθε αρχείο ελέγχεται με το sha256 της μέτρησης όπου υπάρχει (coalesced v1/v2: `status.json` του run· TileMind: `rvv/SOURCES.csv`). Το pluto_flow, το batch tiling και το pluto_unroll δεν κρατούν sha256 source· τα αρχεία τους είναι τα τρέχοντα του flow.
- **Includes:** τα αρχεία είναι αντίγραφα, οπότε τα σχετικά `#include` (π.χ. `../../memcpy_vec.h`) δείχνουν στο αρχικό κελί· η στήλη `source` του `index.csv` λέει ποιο.
- **Δεδομένα:** coalesced v1 και v2 από τα `status.json` του coroni (`data/`). Τα υπόλοιπα από τα `measurements.csv` κάθε flow και το `results/pluto_flow/<layer>/fpga_measurements.csv`.

Στους πίνακες: εκατομμύρια κύκλοι, `L2_V1024 / L4_V2048`. Με `*` όπου υπάρχει πιο γρήγορο NUMERICAL_FAIL (το νούμερο είναι του καλύτερου PASS). Το variant κάθε τιμής είναι στο `index.csv`.

## conv1_1

| Kernel | Layout | Μορφή | pluto_flow | coalesced v1 | coalesced v2 | TileMind |
|---|---|---|---:|---:|---:|---:|
| dInput | FLAT |  |  |  |  | 21,0 / 12,6 |
| dInput | NCHW |  |  |  |  | 22,6 / 16,3 |
| dInput | NHWC |  |  |  |  | 98,7 / 92,0 |
| dWeights | FLAT |  |  |  |  | 24,9 / 14,4 |
| dWeights | FLAT | horizontal | 52,6 / 45,0 | 30,9 / 17,5 | 30,1 / 17,2 |  |
| dWeights | NCHW |  |  |  |  | 18,2 / 11,6 |
| dWeights | NCHW | horizontal | 108,6 / 106,9 | 21,8 / 15,9 | 21,5 / 14,7 |  |
| dWeights | NCHW | output lanes | 181,8 / 177,6 | 94,1 / 89,5 |  |  |
| dWeights | NHWC |  | 15,7 / 12,2 | 8,4 / 5,5 | 8,4 / 5,5 | 8,6 / 5,8 |
| fwd | FLAT |  | 22,1 / 12,8 | 22,1 / 12,8 |  | 18,1 / 10,8 |
| fwd | NCHW |  | 16,9 / 11,6 | 18,5 / 13,5 | 12,1 / 8,4 | 11,7 / 7,9 |
| fwd | NHWC |  | 32,2 / 25,5 | 17,3 / 11,8 | 10,9 / 7,8 | 12,9 / 11,2 |
| fwd_fused_conv_relu | NHWC |  |  | 44,6 / 35,5 |  |  |

## conv1_2

| Kernel | Layout | Μορφή | pluto_flow | coalesced v1 | coalesced v2 | TileMind | batch tiling | pluto_unroll (batch 1) |
|---|---|---|---:|---:|---:|---:|---:|---:|
| dInput | FLAT |  | 159,6 / 87,6 | 120,3 / 64,3 | 117,1 / 62,7 |  | 105,5 / 57,3 |  |
| dInput | NCHW |  | 184,9 / 143,0 | 112,9 / 85,0 | 106,5 / 80,1 |  | 95,9 / 62,6 |  |
| dInput | NHWC |  | 99,9 / 69,2 | 106,6 / 69,1 | 97,1 / 61,4 |  | 95,0 / 61,7 |  |
| dWeights | FLAT |  |  |  |  |  | 232,3* / 110,7* |  |
| dWeights | FLAT | horizontal | 487,6 / 429,8 | 281,5 / 155,1 | 271,0 / 147,9 |  |  |  |
| dWeights | NCHW |  |  |  |  | 279,1 / 182,6 | 222,8* / 142,1* |  |
| dWeights | NCHW | horizontal | 1176,5 / 1159,1 | 367,2 / 304,2 | 336,0 / 270,7 |  |  |  |
| dWeights | NCHW | output lanes | 1876,9 / 1831,8 | 2299,2 / 2264,4 |  |  |  |  |
| dWeights | NHWC |  | 169,2 / 136,6 | 92,6 / 64,3 | 92,6 / 64,3 |  | 101,8 / 63,0 |  |
| fwd | FLAT |  | 152,7 / 83,2 | 152,7 / 83,1 | 122,5 / 65,1 |  |  | 2,8 / 1,4 |
| fwd | NCHW |  | 181,4 / 147,5 | 122,2 / 89,2 | 116,7 / 85,3 |  |  | 2,8 / 1,8 |
| fwd | NCHWc |  |  |  |  |  |  | 3,9 / 3,2 |
| fwd | NHWC |  | 338,5 / 272,0 | 107,4 / 69,7 | 97,0 / 61,3 |  |  | 2,7 / 1,8 |
| fwd_fused_conv_relu | NHWC |  |  | 418,8 / 338,6 |  |  |  |  |

## conv2_1

| Kernel | Layout | Μορφή | pluto_flow | coalesced v1 | coalesced v2 | TileMind |
|---|---|---|---:|---:|---:|---:|
| dInput | FLAT |  | 86,4 / 50,1 | 63,1 / 34,5 | 62,1 / 34,0 | 65,8 / 36,5 |
| dInput | NCHW |  | 124,0 / 103,2 | 83,9 / 76,0 | 81,7 / — | 81,0 / — |
| dInput | NHWC |  | 60,1 / 47,2 | 51,9 / 34,2 | 49,5 / 33,2 | 47,0 / 32,3 |
| dWeights | FLAT |  |  |  |  | 98,7 / 53,4 |
| dWeights | FLAT | horizontal | 255,3 / 225,0 | 142,7 / 82,0 | 113,8 / 60,5 |  |
| dWeights | NCHW |  |  |  |  | 105,7 / 67,2 |
| dWeights | NCHW | horizontal | 592,8 / 578,7 | 260,5 / 238,1 | 113,8 / 82,0 |  |
| dWeights | NCHW | output lanes | 887,0 / 870,5 | 1167,4 / 1163,6 |  |  |
| dWeights | NHWC |  | 65,0 / 41,9 | 42,8 / 22,2 | 42,8 / 22,2 | 42,6 / 22,3 |
| fwd | FLAT |  | 83,7 / 47,9 | 83,7 / 47,9 | 65,1 / 35,3 | 64,9 / 36,0 |
| fwd | NCHW |  | 135,5 / 112,9 | 86,1 / 70,5 | 82,6 / — | 73,4 / — |
| fwd | NHWC |  | 107,9 / 69,4 | 47,3 / 25,4 | 44,4 / 23,0 | 42,0 / 22,2 |
| fwd_fused_conv_relu | NHWC |  |  | 142,8 / 103,7 |  |  |

## conv2_2

| Kernel | Layout | Μορφή | pluto_flow | coalesced v1 | coalesced v2 | TileMind | batch tiling | pluto_unroll (batch 1) |
|---|---|---|---:|---:|---:|---:|---:|---:|
| dInput | FLAT |  | 167,8 / 97,1 | 120,2 / 65,4 | 118,2 / 64,4 |  | 109,3 / 59,6 |  |
| dInput | NCHW |  | 255,1 / 217,4 | 160,5 / 147,7 | 156,4 / — |  | 120,2 / — |  |
| dInput | NHWC |  | 92,2 / 57,7 | 91,3 / 49,3 | 88,6 / 47,0 |  | 83,8 / 49,1 |  |
| dWeights | FLAT |  |  |  |  |  | 219,4* / 129,8* |  |
| dWeights | FLAT | horizontal | 508,9 / 451,0 | 294,2 / 167,5 | 222,2 / 118,5 |  |  |  |
| dWeights | NCHW |  |  |  |  | 200,4 / 123,3 | 233,3* / 118,1 |  |
| dWeights | NCHW | horizontal | 1189,1 / 1160,7 | 573,2 / 513,4 | 228,2 / 164,6 |  |  |  |
| dWeights | NCHW | output lanes | 1777,3 / 1744,0 | 2360,7 / 2341,5 |  |  |  |  |
| dWeights | NHWC |  | 130,1 / 83,6 | 86,7 / 44,9 | 86,7 / 44,9 |  | 98,9 / 50,5 |  |
| fwd | FLAT |  | 168,4 / 92,8 | 168,4 / 92,8 | 125,8 / 68,3 |  |  | 3,0 / 1,6 |
| fwd | NCHW |  | 289,3 / 245,1 | 169,7 / 140,8 | 167,3 / — |  |  | 3,8 / 3,4 |
| fwd | NCHWc |  |  |  |  |  |  | 2,7 / 1,9 |
| fwd | NHWC |  | 222,4 / 153,5 | 91,5 / 49,4 | 88,3 / 46,8 |  |  | 2,5 / 1,3 |
| fwd_fused_conv_relu | NHWC |  | 506,9 / 401,3 | 283,9 / 206,2 |  |  |  |  |
