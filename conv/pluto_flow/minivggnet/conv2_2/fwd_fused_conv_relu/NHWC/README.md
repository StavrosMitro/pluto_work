# conv2_2 · forward + ReLU · NHWC

FP32, batch 32, convolution 3×3/1/1. Το [scalar.c](scalar.c) χρησιμοποιεί pre-padded input NHWC, βάρη RSCK και bias ανά κανάλι εξόδου. Διατηρεί το raw `O` και γράφει τη ReLU στο `R`.

Το [tiled.c](tiled.c) είναι το αυτούσιο output του Pluto (`dc46216`) από την έκδοση του `scalar.c` με ξεχωριστό loop για το bias. Η εντολή του run είναι στο [pluto_command.txt](pluto_command.txt).

Για το MAC, οι συντεταγμένες του band είναι `n, h, w, k, r, 2r+s, 189r+63s+c` και τα μεγέθη που διάλεξε ο Pluto είναι `32, 8, 8, 512, 8, 8, 8`. Το `k` έχει πραγματικό μήκος 64 και είναι ο prevector άξονας του MAC. Η ReLU εκτελείται για ολόκληρο το χωρικό tile 8×8 μετά τα 71 reduction tiles. [Tiling και fusion του Pluto](PLUTO_TILING_FUSION.md)

Το [simple.c](simple.c) γράφτηκε στο χέρι με inline RVV. Το strip-mining ξεκινά με `avl = 64` για κάθε pixel. Μέσα στο `while (avl > 0)`, το `vsetvli` με `e32,m4` δίνει το ενεργό `vl` και στο τέλος του strip αφαιρείται `vl` από το `avl`. Για κάθε strip του `k`, φορτώνει bias στο πρώτο reduction tile ή το partial `O` στα επόμενα. Ο accumulator μένει σε register για όλα τα `vfmacc.vf` του tile, με το load του βάρους μέσα στην άθροιση και το store του `O` μετά από αυτή.

Η ReLU εκτελείται ανά χωρική γραμμή του tile. Για κάθε `n,h`, τα `w,k` δίνουν ένα συνεχόμενο span 512 floats που καλύπτεται με το ίδιο δυναμικό strip-mining. Κάθε strip κάνει `vle32.v`, `vfmax.vf` και `vse32.v` προς το `R`.

Ο [έλεγχος](harness/check.c) συγκρίνει bitwise τα `O` και `R` σε τρία datasets. Για σύγκριση με το `vfmacc.vf`, οι scalar αναφορές χτίζονται με `-ffp-contract=fast` σε στόχο που υποστηρίζει FMA. Το harness συνδέει τη συνάρτηση `reference` από το `scalar.c` (με `-Dforward_relu=reference`) με το kernel υπό έλεγχο. Το `-fcommon` επιτρέπει στα δύο αντικείμενα να μοιραστούν τους πίνακες.

Το `simple.c` χτίζεται με Clang για `rv64imafc_zve64f`, ABI `lp64`, και flags `-fno-vectorize -fno-slp-vectorize -fno-unroll-loops`. Το harness χρονομετρά χωριστά το padding από dense input και τον fused kernel. Το `counter` κρατά τον χρόνο του kernel και το `total` καλύπτει και τις δύο φάσεις. [Harness](harness/check.c) · [Κατάσταση FPGA](measurements.csv)
