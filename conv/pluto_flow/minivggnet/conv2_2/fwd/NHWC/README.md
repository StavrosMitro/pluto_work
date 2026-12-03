# conv2_2 · forward · NHWC

FP32, batch 32, convolution 3×3/1/1 με pre-padded input NHWC, βάρη RSCK και bias ανά κανάλι εξόδου. Το αποτέλεσμα του κελιού είναι το `O[32][16][16][64]`. Το harness χρησιμοποιεί το `fwd_NHWC` του `simple.c`. Για έλεγχο με το `tiled.c`, το harness χτίζεται με `-DCHECK_KERNEL=forward_relu`, το σύμβολο που έχουν τα scalar και tiled αρχεία. [scalar.c](scalar.c) · [tiled.c](tiled.c)

Ο Pluto εκτελεί πρώτα το bias initialization για όλο το `O` και μετά τον tiled MAC. Το MAC έχει τέσσερα χωρικά tiles 8×8 και 71 reduction tiles ανά χωρικό tile. Η αποθηκευμένη εντολή με `--nofuse` αναπαρήγαγε το `tiled.c` και το CLooG byte προς byte. [Εντολή Pluto](pluto_command.txt) · [Tiling και fusion](PLUTO_TILING_FUSION.md)

Το `simple.c` χρησιμοποιεί χειρόγραφη inline RVV με `e32,m4` και δυναμικό strip-mining του `k` και στις δύο φάσεις. Κάθε `while (avl > 0)` ξεκινά με `avl = 64` και καταναλώνει το `vl` που επιστρέφει το `vsetvli`. Στον MAC, κάθε strip φορτώνει το `O` πριν από την άθροιση του reduction tile, κρατά τον accumulator στο `v0` και γράφει μία φορά το partial `O` μετά την άθροιση. [simple.c](simple.c)

Ο έλεγχος συγκρίνει bitwise και τα 524.288 στοιχεία του `O` σε τρία datasets. Το harness συνδέει το `scalar.c` με `-Dforward_relu=reference` και μοιράζεται τους πίνακες με τον kernel μέσω `-fcommon`. Η αναφορά χτίζεται με `-ffp-contract=fast` σε στόχο που υποστηρίζει FMA, για σύγκριση με `vfmacc.vf`. Ο έλεγχος `scalar.c = tiled.c` πέρασε στον host και το `simple.c` με το harness έγιναν επιτυχώς link για FPGA. [harness/check.c](harness/check.c)

Το `simple.c` χτίζεται με Clang για `rv64imafc_zve64f`, ABI `lp64`, και flags `-fno-vectorize -fno-slp-vectorize -fno-unroll-loops`. Το harness χρονομετρά χωριστά το padding από dense input και τον kernel. Το `counter` κρατά τον χρόνο του kernel και το `total` καλύπτει και τις δύο φάσεις. [Harness](harness/check.c) · [Κατάσταση FPGA](measurements.csv)

## Vector register blocking

Η ενότητα περιγράφει τη baseline συλλογή. Τα hoisted και pipelined variants παράγονται χωριστά και περιγράφονται στα [RVV schedules](../../SCHEDULED_UNROLLS.md).

Το `rvv/` περιέχει 107 VLEN-agnostic blocks των `n,h,w` και των strips του `k`. Το budget είναι `LMUL × (un × uh × uw × uv + 1)`. Κάθε strip βαρών φορτώνεται μία φορά ανά όρο του reduction και τροφοδοτεί όλα τα outputs του block. Τα inputs περνούν ως scalar operands στο `vfmacc.vf`.

Στα 512 bit είναι χρήσιμα τα `m1,m2,m4`, στα 1024 τα `m1,m2` και στα 2048 και 4096 το `m1`. Η στήλη `maximal_vlens` δίνει τα VLEN όπου κάθε block είναι μέγιστο. Από αυτόν τον φάκελο η εντολή `python3 ../generate_unrolls.py --layout NHWC` ξαναπαράγει τις παραλλαγές. [Generator](../generate_unrolls.py) · [Παραλλαγές](measurements.csv)

Και οι 107 παραλλαγές μεταγλωττίστηκαν και έγιναν link με το FPGA harness. Αντιπροσωπευτικές παραλλαγές συμφώνησαν bitwise με τη scalar αναφορά στον Spike σε VLEN 512, 1024, 2048 και 4096. Οι μετρήσεις στο board εκκρεμούν.
