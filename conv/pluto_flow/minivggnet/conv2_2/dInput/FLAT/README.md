# conv2_2 · dInput · FLAT

Πριν από τον Pluto, τα loops `h,w` συνενώνονται στο `t = 18*h + w`. Το `n`, το κανάλι εξόδου `c` του dInput και τα reduction loops `k,r,s` έχουν χωριστούς δείκτες. Το `pad_dO_FLAT()` μεταφέρει το dense `dO_raw[32][64][16][16]` σε planes των `18×18+2 = 326` floats. Τα βάρη είναι KCRS και ο MAC τα αντιστρέφει χωρικά με `2-r` και `2-s`. Το `dI[n][c]` έχει 288 θέσεις με stride 18 ανά γραμμή. [Σύμβαση TileMind](../../../../../tilemind_flow/minivggnet/_shared/tilemind_suite/kernels.py) · [scalar.c](scalar.c)

Το `simple.c` κρατά το ξεχωριστό zero pass του Pluto. Στον MAC, ο vector axis είναι το συνεχόμενο `t`. Κάθε `while (avl > 0)` ξεκινά από 288 και χρησιμοποιεί το `vl` που επιστρέφει το `vsetvli`. Το `dO[n][k][t+18*r+s]` φορτώνεται ως vector και το βάρος περνά ως scalar στο `vfmacc.vf`. Το partial `dI` γράφεται μία φορά ανά reduction tile και strip. [Εντολή Pluto](pluto_command.txt) · [simple.c](simple.c) · [Tiling και fusion](PLUTO_TILING_FUSION.md)

Ο χρόνος του harness καλύπτει το padding του `dO`, το `dInput_FLAT()` και το compaction. Μετά την ολοκλήρωση όλων των reduction tiles, το compaction αντιγράφει με RVV τις 16 χρήσιμες θέσεις από κάθε γραμμή stride 18 σε dense NCHW. Χρησιμοποιεί ένα `vsetvli` με `e32,m8` για πλάτος 16 και ένα vector load/store ανά γραμμή. Οι τρεις φάσεις καταγράφονται χωριστά στα πεδία `padding`, `kernel` και `compaction`. Τα `counter` και `total` καλύπτουν ολόκληρο το διάστημα. [TileMind driver](../../../../../tilemind_flow/minivggnet/conv2_1/dInput/FLAT/harness/driver.c) · [Harness](harness/check.c) · [Compaction](../../harness/flat_compact.h)

Το harness συγκρίνει bitwise τη dense έξοδο με scalar εξαγωγή των χρήσιμων θέσεων του stream. Η αναφορά χτίζεται με `-DdInput_FLAT=reference_mac -Dpad_dO_FLAT=reference_pad`, `-fcommon` και `-ffp-contract=fast`. Η dense έξοδος συμφώνησε bitwise σε τρία host datasets με `tiled.c` και σε ένα dataset στο Spike με `simple.c` και VLEN 2048. Το FPGA build πέρασε. [Κατάσταση FPGA](measurements.csv)

## Comparing preparation costs

The current harness reports `packing` separately from `padding`, `kernel`
and `compaction`. `total` is padding + kernel + compaction and matches the
prepacked-weight timing scope of batch_tiling. `total_with_packing` adds
rotation and packing for comparisons that charge preparation to both flows.
The timed padding uses FP32 RVV zero-fill and row copies. Legacy results
include packing in `padding` for packed variants and use the older copy path.

Packed variants expose `pad_dO_data()` and `prepare_dinput_weights()` for
callers that time the stages separately. The layout-specific `pad_dO_*()`
entry point still prepares both the padded gradient and the weights.
