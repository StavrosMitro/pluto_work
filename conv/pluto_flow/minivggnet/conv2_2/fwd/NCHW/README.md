# conv2_2 · forward · NCHW

FP32, batch 32, convolution 3×3/1/1 με pre-padded input NCHW, βάρη KCRS και bias ανά κανάλι εξόδου. Το αποτέλεσμα είναι το `O[32][64][16][16]`. Η αποθηκευμένη εντολή Pluto με `--nofuse` αναπαρήγαγε το δοσμένο `tiled.c` και το CLooG byte προς byte. [scalar.c](scalar.c) · [tiled.c](tiled.c) · [Εντολή Pluto](pluto_command.txt) · [Tiling και fusion](PLUTO_TILING_FUSION.md)

Το `simple.c` κάνει broadcast το `bias[k]` με `vfmv.v.f` στο ξεχωριστό initialization pass. Στον MAC, οι lanes αντιστοιχούν σε συνεχόμενα `w`. Κάθε `while (avl > 0)` ξεκινά με `avl = 16` και προχωρά κατά το `vl` που επιστρέφει το `vsetvli` με `e32,m4`. Ο accumulator του `O` φορτώνεται πριν από τη skewed άθροιση του tile και γράφεται στο τέλος. Το input φορτώνεται ως vector και το βάρος περνά ως scalar στο `vfmacc.vf`. [simple.c](simple.c)

Ο έλεγχος συγκρίνει bitwise όλα τα στοιχεία του `O`. Η scalar αναφορά χτίζεται με `-Dfwd_NCHW=reference`, `-fcommon` και `-ffp-contract=fast`. Τα `scalar.c` και `tiled.c` συμφώνησαν στον host σε τρία datasets. Το `simple.c` συμφώνησε bitwise με τη scalar αναφορά στο πρώτο dataset στο Spike με VLEN 256. Το link με το FPGA harness πέρασε. Το harness χρονομετρά την αντιγραφή του dense input στο padded `I` χωριστά από τον kernel. Το `counter` κρατά τον χρόνο του kernel και το `total` καλύπτει και τις δύο φάσεις. [Harness](harness/check.c) · [Κατάσταση FPGA](measurements.csv)

## Vector register blocking

Η ενότητα περιγράφει τη baseline συλλογή. Τα hoisted και pipelined variants παράγονται χωριστά και περιγράφονται στα [RVV schedules](../../SCHEDULED_UNROLLS.md).

Το `rvv/` περιέχει 37 μέγιστα blocks των point loops `n,k,h`. Το budget είναι `LMUL × (un × uk × uh + 1)` φυσικοί vector registers. Κάθε θέση του block έχει έναν accumulator και ένα κοινό input group τροφοδοτεί όλα τα `k` για κάθε ζεύγος `n,h`. Ένα block παραμένει στη λίστα όταν καμία αύξηση ενός factor δεν χωρά ταυτόχρονα στο αντίστοιχο Pluto tile και στους 32 vector registers. Οι ουρές των `n,k,h` καλύπτονται από μικρότερα blocks μέσα στα ίδια όρια.

Για VLEN 512, 1024, 2048 και 4096, το `m1` καλύπτει τα 16 στοιχεία του `w`. Κάθε source χρησιμοποιεί δυναμικό strip-mining με `vsetvli` και μπορεί να χτιστεί για οποιοδήποτε από τα τέσσερα VLEN. Τα όρια των reduction tiles και η σειρά `c,r,s` ανά output προέρχονται από το `simple.c`. [Generator](generate_unrolls.py) · [Παραλλαγές και register counts](measurements.csv)

Το προεπιλεγμένο pattern είναι `load → slide → load` ανά input γραμμή και reduction tile. Κάθε `vfslide1down.vf` μετατοπίζει το προηγούμενο strip στο ίδιο input register και εισάγει το FP32 στοιχείο στη θέση `w + s + vl`. Τα όρια του `s` παραμένουν εκείνα του Pluto.

Αναπαραγωγή από αυτόν τον φάκελο με `python3 generate_unrolls.py`. Η επιλογή `--loads-only` παράγει ξεχωριστά kernels σύγκρισης με κατάληξη `_loads_only`. [TODO μέτρησης](../../../../TODO.md)

Και οι 37 παραλλαγές μεταγλωττίστηκαν και έγιναν link με το FPGA harness. Το disassembly επιβεβαίωσε τους δηλωμένους vector registers. Το ίδιο ELF του `m1_un3_uk3_uh3` συμφώνησε bitwise με τη scalar αναφορά στον Spike σε VLEN 512, 1024, 2048 και 4096. Στα 256 bit πέρασε και με δύο strips ανά γραμμή. Οι μετρήσεις στο board εκκρεμούν.
