# conv2_2 RVV schedules

Το `python3 generate_scheduled_unrolls.py` παράγει τα νέα αρχεία στα υπάρχοντα `rvv/`. Το `--cell fwd/NHWC` επιλέγει ένα κελί. Τα προηγούμενα πηγαία και οι εγγραφές τους στο `measurements.csv` παραμένουν διαθέσιμα για σύγκριση. Η στήλη `schedule` ταυτοποιεί τα νέα variants.

| Schedule | Εφαρμογή | Ζωντανά operand groups |
|---|---|---:|
| `sc` | `fwd` και `dInput` NCHW/FLAT, load και διαδοχικά in-place slides μέσα στο ίδιο span του `s` | 1 |
| `sp` | Ίδια planar kernels, με προφόρτωση της επόμενης γραμμής ή strip κατά τα FMA και slides του τρέχοντος | 2 |
| `db` | `fwd`, `dInput` και Pluto-order `dWeights` NHWC, με πρώιμο load του επόμενου όρου. Στο Pluto-order `dWeights` NCHW, ένα slide δημιουργεί το επόμενο operand στο δεύτερο group. | 2 |
| `grouped` | `dWeights` NCHW/FLAT με horizontal reduction, κοινά `I` vectors και slides μετά τα διαδοχικά loads των gradients | `uk + 1` |
| `grouped_sp` | Ίδιο reduction με προφόρτωση της επόμενης input γραμμής | `uk + 2` |

Κάθε code path παράγεται για όλα τα componentwise-maximal blocks του δικού του budget. Το LMUL και το `maximal_vlens` ακολουθούν τον ίδιο κανόνα χρήσιμου LMUL στα VLEN 512, 1024, 2048 και 4096. Στα output-stationary schedules το `uv` μετρά ταυτόχρονα πλήρη output strips. Τα υπόλοιπα πλήρη strips κρατούν μικρότερα register blocks. Το τελευταίο μερικό strip εκτελείται σε χωριστή φάση.

Σε power-of-two output spans, το `vsetvli` ρυθμίζει το πραγματικό VL στην είσοδο της συνάρτησης. Στα υπόλοιπα spans, η ρύθμιση αλλάζει μόνο όταν αλλάζει το ενεργό μήκος. Οι σταθερές του vector άξονα προέρχονται από το Pluto tile. Το VLMAX προέρχεται από το hardware. Η αρχικοποίηση bias ή zero μένει στο ξεχωριστό πέρασμα του Pluto.

Ο generator κρατά το πολύ οκτώ επαναχρησιμοποιούμενα scalar operands ανά block εντολών. Τα scalar fills των slides και τα paired loads περιορίζονται στα νόμιμα bounds του tile. Κάθε output lane στα `fwd`, `dInput` και Pluto-order `dWeights` κρατά την αρχική σειρά άθροισης.

Στα `dWeights` FLAT reduction, το `uv` μετρά ανεξάρτητους vector partial accumulators ανά βάρος. Το `tu` διατηρεί τα lanes όταν ένα strip είναι μικρότερο. Στο τέλος του tile, τα scalar αποτελέσματα των `vfredusum.vs` συνδυάζονται σε μία ενημέρωση του `dW`. Το `dWeights` NCHW χρησιμοποιεί έναν vector accumulator ανά βάρος στα VLEN στόχου.

Και οι 1.116 νέες παραλλαγές πέρασαν έλεγχο των maximal factors, compile, FPGA link και έλεγχο των vector groups στο disassembly. Στον Spike πέρασαν 16 αντιπροσωπευτικές εκτελέσεις που καλύπτουν τα δέκα κελιά και τα τέσσερα VLEN. Τα output-stationary αποτελέσματα ελέγχθηκαν bitwise και τα horizontal reductions με το όριο `4e-6 × Σ|I × dO|`. Οι μετρήσεις στο board εκκρεμούν.

[Generator](generate_scheduled_unrolls.py)
