# conv2_2 backward register blocking

Οι αριθμοί εδώ αφορούν τη baseline συλλογή. Τα pipelined variants καταγράφονται στα [RVV schedules](SCHEDULED_UNROLLS.md).

| Kernel | Layout | Variants | Vector άξονας | Blocks |
|---|---|---:|---|---|
| dInput | NCHW | 37 | Output `w` | `n,c,h,uv` |
| dInput | FLAT | 70 | Output `t` | `n,c,uv` |
| dInput | NHWC | 113 | Output `c` | `n,h,w,uv` |
| dWeights Pluto order | NCHW | 18 | Output `s` | `k,c,r,uv` |
| dWeights Pluto order | NHWC | 52 | Output `k` | `r,s,c,uv` |
| dWeights reduction | NCHW | 44 | Reduction `w` | `k,c,r,s` |
| dWeights reduction | FLAT | 89 | Reduction `t` | `k,c,r,s` |

Το `uv` μετρά ταυτόχρονα strips της εξόδου. Το budget είναι ένα vector group ανά accumulator και ένα κοινό group για το operand. Οι χωρικοί άξονες του dInput NCHW και FLAT χρησιμοποιούν `load → slide → load` ανά input γραμμή ή stream μέσα στο reduction tile.

Στα τρία layouts του dInput, το harness μετρά το `pad_dO_data()` και αναφέρει χωριστά την περιστροφή και το packing της `prepare_dinput_weights()`. Η υπάρχουσα είσοδος `pad_dO_*()` καλεί και τις δύο συναρτήσεις για συμβατότητα. Στο NHWC χρησιμοποιεί `W_RSKC[r][s][k][c] = W[2-r][2-s][c][k]` για unit-stride loads στον `c`. Στα NCHW και FLAT χρησιμοποιεί `W_KRSC[k][r][s][c] = W[k][c][2-r][2-s]`. Ο NHWC MAC διατηρεί τη σειρά `r,s,k` ανά έξοδο.

Στις δύο παραλλαγές dWeights με horizontal reduction, κάθε βάρος κρατά έναν accumulator σε όλα τα strips του tile. Δύο vector groups χρησιμοποιούνται για το `I` και το `dO`. Μετά τον MAC, τα ίδια groups δίνουν τα scalar registers για το seed και το αποτέλεσμα της `vfredusum.vs`. Το harness ελέγχει το μέγιστο επιτρεπτό σφάλμα ανά βάρος με όριο `4e-6 × Σ|I × dO|`. Τα output-stationary κελιά χρησιμοποιούν bitwise έλεγχο.

Από αυτόν τον φάκελο, το `python3 generate_backward_unrolls.py` παράγει τα επτά σύνολα. Το `--cell dInput/NHWC` περιορίζει την παραγωγή στο αντίστοιχο κελί. Τα `measurements.csv` καταγράφουν τους factors, τους φυσικούς vector registers και τα `maximal_vlens` από τα 512, 1024, 2048 και 4096 bit.

Για το FPGA harness των horizontal reductions, η scalar αναφορά χτίζεται με `-fcommon -ffp-contract=fast`. Στο NCHW χρησιμοποίησε `-DdWeights_NCHW=reference_mac`. Στο FLAT χρησιμοποίησε `-DdWeights_FLAT=reference_mac -Dpad_dWeights_FLAT=reference_pad`.

Και οι 423 παραλλαγές πέρασαν έλεγχο των vector groups στο disassembly, μεταγλώττιση και FPGA link. Αντιπροσωπευτικές παραλλαγές και από τα επτά κελιά πέρασαν στον Spike. Τα dInput και τα dWeights Pluto order συμφώνησαν bitwise με τη scalar αναφορά. Τα dWeights με horizontal reduction πέρασαν εντός ανοχής. Οι μετρήσεις στο board εκκρεμούν.

[Generator](generate_backward_unrolls.py)
