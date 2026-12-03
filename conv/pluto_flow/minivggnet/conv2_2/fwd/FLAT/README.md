# conv2_2 · forward · FLAT

Πριν από τον Pluto, τα loops `h,w` συνενώνονται στο `t = 18*h + w`. Το `n`, το κανάλι εξόδου `k` και τα reduction loops `c,r,s` έχουν χωριστούς δείκτες. Το `I[n][c]` έχει `18×18+2 = 326` floats και το `O[n][k]` έχει `16×18 = 288` θέσεις. Ο MAC αξιολογεί και τις δύο επιπλέον θέσεις ανά γραμμή με τη stream εξίσωση `I[n][c][t + 18*r + s]`. Τα βάρη είναι KCRS. [Σύμβαση TileMind](../../../../../tilemind_flow/minivggnet/_shared/tilemind_suite/kernels.py) · [scalar.c](scalar.c)

Ο Pluto έβγαλε ξεχωριστό bias pass και tiled MAC στον άξονα `t`. Το `simple.c` κάνει broadcast το `bias[k]` στο bias pass και χρησιμοποιεί το `vsetvli` με `e32,m4` μέσα στο `while (avl > 0)` για κάθε span 288 στοιχείων. Στον MAC, κρατά τον accumulator σε register για όλο το reduction tile, με vector input και scalar βάρος ανά όρο. [Εντολή Pluto](pluto_command.txt) · [Tiling και fusion](PLUTO_TILING_FUSION.md) · [simple.c](simple.c)

Το harness ακολουθεί τη σειρά `padding → FLAT kernel → separate compaction`. Το padding μηδενίζει όλο το input plane μαζί με τα δύο τελευταία στοιχεία. Το compaction διαβάζει τις 16 χρήσιμες θέσεις από κάθε γραμμή stride 18 και τις γράφει σε dense NCHW. Στο RVV χρησιμοποιεί ένα `vsetvli` με `e32,m8` για πλάτος 16 και ένα vector load/store ανά γραμμή. Οι τρεις φάσεις καταγράφονται χωριστά στα πεδία `padding`, `kernel` και `compaction`. Τα `counter` και `total` καλύπτουν ολόκληρο το διάστημα. [TileMind driver](../../../../../tilemind_flow/minivggnet/conv2_1/fwd/FLAT/harness/driver.c) · [Harness](harness/check.c) · [Compaction](../../harness/flat_compact.h)

Το harness συγκρίνει bitwise τη dense έξοδο με scalar εξαγωγή των χρήσιμων θέσεων του stream. Η αναφορά χτίζεται με `-Dfwd_FLAT=reference_mac`, `-fcommon` και `-ffp-contract=fast`. Η dense έξοδος συμφώνησε bitwise σε τρία host datasets με `tiled.c` και σε ένα dataset στο Spike με `simple.c` και VLEN 2048. Το FPGA build πέρασε. [Κατάσταση FPGA](measurements.csv)

## Vector register blocking

Η ενότητα περιγράφει τη baseline συλλογή. Τα hoisted και pipelined variants παράγονται χωριστά και περιγράφονται στα [RVV schedules](../../SCHEDULED_UNROLLS.md).

Το `rvv/` περιέχει 70 VLEN-agnostic blocks των `n,k` και των strips του `t`. Το `uv` μετρά τα strips που κρατούν ταυτόχρονα accumulators. Το budget είναι `LMUL × (un × uk × uv + 1)`, με ένα κοινό input group. Τα διαδοχικά taps του `s` χρησιμοποιούν `load → slide → load` μέσα στα όρια του reduction tile. Όταν το τελευταίο strip ενός block έχει μικρότερο `vl`, εκτελείται σε χωριστή φάση, με τους accumulators του block στους registers.

Τα `m1,m2,m4,m8` είναι χρήσιμα στα 512, 1024 και 2048 bit, ενώ στα 4096 bit αρκούν τα `m1,m2,m4`. Η στήλη `maximal_vlens` δίνει τα VLEN όπου κάθε block είναι μέγιστο. Από αυτόν τον φάκελο η εντολή `python3 ../generate_unrolls.py --layout FLAT` ξαναπαράγει τις παραλλαγές. [Generator](../generate_unrolls.py) · [Παραλλαγές](measurements.csv)

Και οι 70 παραλλαγές μεταγλωττίστηκαν και έγιναν link με το FPGA harness. Αντιπροσωπευτικές παραλλαγές συμφώνησαν bitwise με τη scalar αναφορά για ολόκληρη την packed έξοδο στον Spike σε VLEN 512, 1024, 2048 και 4096. Στα 512 bit το `m8_un1_uk1_uv3` κάλυψε το block των 288 στοιχείων με strips 128, 128 και 32. Οι μετρήσεις στο board εκκρεμούν.
