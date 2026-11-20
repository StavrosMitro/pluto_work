# FC1 update: δύο πολιτικές tiling και vectorization

**Νεότερη κατάσταση:** [τα τελικά measurement binaries και ο worker είναι έτοιμα](../../../fpga_single_sweep/READINESS.md). Τα παρακάτω policy checks περιγράφουν το προηγούμενο kernel-validation στάδιο. Δεν έγινε FPGA run.

| Πολιτική | Scalar Pluto C | RVV C | Tiles `(k,i)` | Συνεχόμενο vector window |
|---|---|---|---|---:|
| Cache-first, χωρίς κριτήριο VL | [out.c](../flow/scalar/tiles_4096_32/out.c) | [rvv.c](cache_first/rvv.c) | `(4096,32)` | 32 στοιχεία ανά row segment |
| Vector-aware ανά VLEN/LMUL | [out.c](../flow/scalar/tiles_256_512/out.c) | [rvv.c](vector_aware/rvv.c) | `(256,512)` | 131.072 στοιχεία, ολόκληρο το tile |

[Run plan JSON](run_plan.json) · [CSV](run_plan.csv) · [metadata](metadata.json) · [κοινό instruction body](common.h)

**Και οι δύο έχουν budget 2 MiB, footprint 1,5 MiB και 16 cache tiles. Δεν έχουν unrolling.** Δεν ισχυριζόμαστε ότι κάποιο είναι ταχύτερο χωρίς FPGA μέτρηση.

## Τι παρέχει το TileMind και τι επιλέγουμε εμείς

Η πρώτη πολιτική κρατά την raw Optimal λύση `(4096,32)` του αμετάβλητου TileMind για minimum tile count, χωρίς VLEN/LMUL objective. Είναι μία από πολλές ισόβαθμες λύσεις, όχι απόδειξη βέλτιστης cache απόδοσης. Το stock Pluto εφάρμοσε τα sizes και παρήγαγε νέο scalar C.

Η δεύτερη πολιτική χρησιμοποιεί το **ίδιο** εφικτό pool από τους upstream divisor domains. Ο δικός μας [selector](../../../_shared/select_update_policies.py) προτιμά μεγαλύτερο μέσο ενεργό vector μήκος, μετά λιγότερα cache tiles, μετά μεγαλύτερο column tile. Δεν εφαρμόζεται patch ούτε νέα objective μέσα στο upstream TileMind.

Στο συγκεκριμένο pool όλα τα vector-aware profiles επιλέγουν `(256,512)`. Αυτό δεν επιβάλλεται με χειροκίνητο περιορισμό `TI=512`: προκύπτει από την κατάταξη. Το scalar tiling εξακολουθεί να εφαρμόζεται από το stock Pluto, όχι από το RVV script.

## Γιατί μπορούμε να περάσουμε ανάμεσα σε rows

Το update είναι ανεξάρτητο ανά στοιχείο. Αν `TI=512`, το tile περιλαμβάνει ολόκληρες συνεχόμενες rows. Στο RVV περνάμε τα `TK×512` στοιχεία του tile σαν ένα συνεχόμενο stream, χωρίς να βγούμε από τα επιλεγμένα cache bounds. Οι αρχικές διευθύνσεις υπολογίζονται με `q/512,q%512`· οι hardware vector accesses επιτρέπεται να συνεχίζουν στην επόμενη row του ίδιου πίνακα.

Αν `TI<512`, τα segments διαδοχικών rows δεν είναι συνεχόμενα: ανάμεσά τους υπάρχουν στοιχεία άλλων column tiles. Το cache-first κρατά τα πραγματικά column-tile loops και δεν τα προσπερνά. Κάθε strip περιορίζεται στα 32 στοιχεία του segment.

Η επέκταση του ενεργού vector window ισχύει **μόνο για αυτό το elementwise update**. Δεν εφαρμόστηκε στα FC forward/dWeights, όπου η υπάρχουσα vectorized πράξη έχει διαφορετική επαναχρησιμοποίηση operands.

## VL, LMUL και εκτελέσεις

Κάθε policy έχει ένα VLEN-agnostic source. Επιλογή με `-DFC_UPDATE_LMUL=1/2/4/8`: το cache-first έχει default m1, το vector-aware default m8. Το κοινό body χρησιμοποιεί τρία aligned groups: v8/velocity, v16/gradient, v24/weights. Διατηρούνται runtime learning rate, momentum 0.9, weight decay 0.0005 και clipping [-1,1], με fused arithmetic όπως το [momentum_sgd_vec](/home/stavros/ara/apps/fc_layer32/kernel/train.c:290), συν τον όρο weight decay του MiniVGGNet.

Υπάρχει ένα αρχικό `vsetvli` και ένα υπό συνθήκη τελικό tail `vsetvli`, και τα δύο έξω από tile/strip loops. Στα συγκεκριμένα supported profiles δεν υπάρχει element tail. Δεν γίνεται unroll πολλών strips ή rows.

| Bitstream | Cache-first επιλέξιμα LMUL | Vector-aware επιλέξιμα LMUL |
|---|---|---|
| L4_V512 | m1,m2 | m1,m2,m4,m8 |
| L2_V1024 | m1 | m1,m2,m4,m8 |
| L4_V2048 | m1 | m1,m2,m4,m8 |
| L2_V4096 | m1 | m1,m2,m4,m8 |

Σύνολο **5 cache-first + 16 vector-aware = 21 profiles**, με 6 compiled policy/LMUL variants. Το m1 παραμένει πάντα επιλέξιμο· τα μεγαλύτερα LMUL παραλείπονται όταν δεν αυξάνουν το ενεργό vector μήκος.

**Διόρθωση του προηγούμενου update plan:** το vector-aware V4096/m8 είναι πλέον χρήσιμο. Έχει VLMAX=1024 και μπορεί να καλύπτει δύο rows με μία vector πράξη. Το προηγούμενο row-limited update το περιόριζε στα 512 και το παρέλειπε. Δεν άλλαξαν οι αντίστοιχοι κανόνες ή κώδικες FC1/FC2 GEMM.

## Έλεγχοι και όρια

- **21/21 Spike profiles PASS**, δύο finite datasets × δύο διαδοχικά steps με διατήρηση velocity.
- Bitwise έλεγχος όλων των weights/velocities έναντι native oracle με explicit `fmaf`, και όλων των gradients ως αμετάβλητα. Η ίδια αριθμητική χρησιμοποιείται και στις δύο πολιτικές.
- **6 FPGA ABI και 6 Spike ABI objects compiled**. Δύο static vsetvli sites ανά FPGA assembly, έξω από τα loops.
- Και τα δύο scalar Pluto tilings πέρασαν native checks. Το νέο native report περιέχει 9 προγράμματα συνολικά, μαζί με τα υπόλοιπα αμετάβλητα update/fused στάδια.
- Όλοι οι παλιοί forward/dWeights RVV source hashes FC1/FC2 παραμένουν ίδιοι.

[RVV checks](../../../../../results/fc/fc1_update_policies_20261114/CHECKS.json) · [objects/flags](../../../../../results/fc/fc1_update_policies_20261114/objects.json) · [native scalar checks](../../../../../results/fc/fc1_update_policies_native_20261114/CHECKS.json) · [snapshots](../../provenance/update_policies_20261114/)

Το [κοινό driver](../../../_shared/update_rvv_check_driver.c) καλύπτει μη μηδενικό αρχικό velocity, runtime LR και τις δύο πλευρές του clipping. Δεν επιβάλλεται bitwise ισοδυναμία με non-fused scalar SGD, ούτε δηλώνεται κάλυψη NaN/Inf ή διαφορετικών rounding modes.

Τα μεγάλα ELF/objects/64 MiB expected data έμειναν στον coroni, στο `project/artifacts/fc/fc1_update_policies_20261114`. Δεν παράχθηκαν FPGA measurement binaries και δεν έγινε FPGA εκτέλεση. Το fused dWeights/update παραμένει scalar-only.

Η προηγούμενη row-limited standalone RVV υλοποίηση αντικαταστάθηκε από αυτές τις δύο εκδοχές· το ιστορικό source παραμένει μόνο στο προηγούμενο provenance snapshot. Για τρέξιμο χρησιμοποιούμε αποκλειστικά το τωρινό run plan.
