# conv2_2 · dInput · NCHW

FP32, batch 32, input gradient NCHW και βάρη KCRS. Ο caller γεμίζει το `dO_raw[32][64][16][16]` και καλεί `pad_dO_NCHW()` πριν από το `dInput_NCHW()`. Το padding αντιγράφει το gradient στο εσωτερικό του `dO[32][64][18][18]` και μηδενίζει το περίγραμμα. Ο MAC αντιστρέφει χωρικά τα βάρη μέσω των δεικτών `2-r` και `2-s`. [scalar.c](scalar.c) · [tiled.c](tiled.c) · [Εντολή Pluto](pluto_command.txt)

Το `simple.c` ακολουθεί το ξεχωριστό zero pass και το tiled MAC του Pluto. Ο συνεχόμενος άξονας είναι το `w`, με `avl = 16` και `vsetvli` μέσα στο `while (avl > 0)`. Για κάθε strip, το partial `dI` παραμένει στο `v0` για όλο το reduction tile. Κάθε `vfmacc.vf` παίρνει vector `dO` και scalar βάρος. [simple.c](simple.c) · [Tiling και fusion](PLUTO_TILING_FUSION.md)

Το harness μετρά το padding του `dO` και το `dInput_NCHW()` χωριστά. Το `counter` κρατά τον χρόνο του kernel. Το padding της αναφοράς γίνεται στην προετοιμασία του ελέγχου. Η αναφορά χτίζεται με `-DdInput_NCHW=reference_mac -Dpad_dO_NCHW=reference_pad`, `-fcommon` και `-ffp-contract=fast`. [Harness](harness/check.c) · [Κατάσταση FPGA](measurements.csv)

Τα `scalar.c` και `tiled.c` συμφώνησαν bitwise σε τρία host datasets. Το `simple.c` συμφώνησε bitwise με τη scalar αναφορά στο πρώτο dataset στο Spike με VLEN 256. Το link με το FPGA harness πέρασε.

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
