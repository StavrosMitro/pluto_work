> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# FC με τα tiles του v3.1 και πίνακες `aligned(128)`

Γράφτηκε 2026-11-07. Τα images είναι έτοιμα. **Δεν έγινε deploy ούτε run στο board.** Τίποτα εδώ δεν λέει ότι θα τρέξουν
πιο γρήγορα: αυτό θα το δείξει μόνο η μέτρηση. Το `proven` του v3.1 αφορά την αναζήτηση μέσα στο μοντέλο, όχι την
απόδοση.

## Τρεις παραλλαγές για τη σύγκριση στο board

| Παραλλαγή | Φάκελος | Tiles | Πίνακες | Κοινό χειρότερο set, πραγματικές διευθύνσεις (budget 7, 8 ways) |
|---|---|---|---|---|
| Σημείο αναφοράς | `../fc_initial` | του stock | όπου τους έβαλε ο linker (offset 16 ή 48 B) | forward **11**, dW pet 4, dW rar **35** |
| Μόνο alignment | `../fc_aligned` | του stock (ίδια kernels, ίδιο sha256) | `aligned(128)` | forward **11**, dW pet 4, dW rar **35** |
| Alignment και tiles του v3.1 | εδώ | του v3.1 | `aligned(128)` | forward 7, dW pet 7, dW rar 7 |

Η πρώτη στήλη αριθμών μετρήθηκε με τον ανεξάρτητο έλεγχο σε όλα τα tiles
([tss/tools/check_lines.py](../../../tools/pluto_tss/tools/check_lines.py)), με το tiling κάθε binary και τις διευθύνσεις του ELF.
Είναι πρόβλεψη μοντέλου για την cache, όχι μέτρηση. Η διαφορά «μόνο alignment» − «αναφορά» δείχνει τι κάνει το
alignment. Η διαφορά «v3.1» − «μόνο alignment» δείχνει τι προσθέτουν τα tiles.

## Πώς φτιάχτηκαν

Για κάθε run (`fc/minivggnet/fc1/fwd/implementations/fwd_v31_pet`, `fc/minivggnet/fc1/dWeights/implementations/dw_v31_pet`, `fc/minivggnet/fc1/dWeights/implementations/dw_v31_rar`), από το αντίστοιχο `fc/*_auto_*`:

1. `input.c`: αντίγραφο του `input.c` του auto run.
2. `tile.sizes`: από το μοντέλο, `tss/tools/tile_sizes.py input.c <--pet|--rar> --noparallel --cache-size=2097152
   --data-element-size=4 -o tile.sizes`. Βγήκε `FIT` και στα τρία (log: `tile_sizes.log`).
3. Stock Pluto με αυτό το `tile.sizes`. Το `command.txt` είναι του auto run χωρίς το `--determine-tile-size`.
   - Το `out.c` είναι ίδιο byte προς byte με το `out.c` του v3.1 στο `tss/runs_v31/fc_*/v3/`.
   - Αριθμητικός έλεγχος του `out.c`: ίδιο checksum με το auto run και με το reference (436.0, 1920.0, 1920.0).
4. `fc/minivggnet/_shared/unroll.py`, χωρίς αλλαγή: 52 db variants ανά run (m1 30, m2 14, m4 6, m8 2), ίδιο σύνολο variants με τα auto
   runs.
5. Spike: `RUNS="fwd_v31_pet:fwd_v31_pet:0:512: dw_v31_pet:dw_v31_pet:1:512: dw_v31_rar:dw_v31_rar:1:512:"
   fc/unrolled_test/build_spike.sh 1024 4096`.
6. Board images: [build.py](build.py). Ίδια flags, runtime και linker script με το `fc_initial`, και `main.c` του
   `fc_initial` με `__attribute__((aligned(128)))` στις δηλώσεις των πινάκων.

## Όλες οι αλλαγές σε σχέση με το σημείο αναφοράς

| | `fc_initial` | `fc_v31` | Γιατί |
|---|---|---|---|
| Tiles forward `(i,p,j)` | 32, 512, 1024 | 32, 512, 512 | v3.1 |
| Tiles dW pet `(k,i,p)` | 32, 512, 960 | 512, 512, 32 | v3.1 |
| Tiles dW rar `(p,i,k)` | 32, 32, 15888 | 32, 512, 512 | v3.1 |
| Flags Pluto | με `--determine-tile-size` | ίδια, χωρίς αυτό, με `tile.sizes` | |
| dW rar: loop των tiles | στο `i` (κομμάτια των 32) | στο `k` (κομμάτια των 512) | συνέπεια του tiling |
| dW rar: `NV` (μήκος vector loop) | 32 | 512 | το vector loop `i` μένει ολόκληρο |
| dW pet: blocks του loop που ξεδιπλώνεται | 32/U | 512/U (άλλη ουρά για κάποια U) | το `k` μέσα στο tile έχει 512 επαναλήψεις |
| Variants στο board (L2_V1024 + L4_V2048) | 238 | 312 | το dW rar με `NV=32` τρέχει μόνο 30 m1 variants και μόνο στο L2_V1024. Με `NV=512` τρέχει 52 σε κάθε bitstream |
| `aligned(128)` στους πίνακες | όχι | ναι | |
| `unroll.py`, flags compiler, runtime, linker script, έλεγχος στο `main.c` | | ίδια | |

Το maxfuse **δεν** χτίστηκε. Ο generator του fused (`fc/minivggnet/_shared/unroll_fused.py`) δέχεται μόνο τη μορφή χωρίς tiling, και το
σημερινό maxfuse του board είναι κι αυτό χωρίς tiling. Θα χρειαζόταν αλλαγή generator, κάτι έξω από το «ίδιες
ρυθμίσεις».

## Έλεγχοι

**Spike:** 312/312 PASS (3 runs × 52 variants × VLEN 1024 και 4096). Logs στο
`artifacts/fc/unrolled_test/build/logs*_v31_*`, και αποτελέσματα στο `artifacts/fc/unrolled_test/build/results.tsv`.

**Διευθύνσεις στο τελικό ELF** (`llvm-nm`, [ALIGNMENT.txt](ALIGNMENT.txt)): κάθε πίνακας έχει `address % 128 == 0`.

| Image | Πίνακες |
|---|---|
| `fwd_v31_pet` | a 0x40012600, b 0x40092600, bias 0x40892600, c 0x40892e00, ref 0x408a2e00 |
| `dw_v31_pet` | input 0x40011300, d_output 0x40091300, d_weights 0x400a1300, ref 0x408a1300 |
| `dw_v31_rar` | input 0x4000f880, d_output 0x4008f880, d_weights 0x4009f880, ref 0x4089f880 |

**Προσβάσεις και sets, με αυτές τις διευθύνσεις:** ανεξάρτητη μέτρηση σε όλα τα tiles του `out.c`. Τα generated
kernels κρατούν τα tile loops του `out.c`, οπότε αλλάζει μόνο η σειρά μέσα στο tile.

| Image | 64 B lines (L2) | 128 B lines (L4) | Ανά πίνακα, πραγματικό/μοντέλο |
|---|---|---|---|
| `fwd_v31_pet` | 7 | 7 | a 2/2, b 4/4, c 1/1 |
| `dw_v31_pet` | 7 | 7 | d_output 1/1, d_weights 4/4, input 2/2 |
| `dw_v31_rar` | 7 | 7 | d_output 1/1, d_weights 4/4, input 2/2 |

Αρχεία: `check_*_L2.txt`, `check_*_L4.txt`.

## Για το board

- Λίστα runs με τον κανόνα του `fc/minivggnet/_shared/make_run_list.py` (100% VL), από το [make_run_list.py](make_run_list.py):
  - [run_list.csv](../../../results/conv/fpga/fc_v31/run_list.csv): 906 γραμμές σε όλα τα bitstreams, 312 στα L2_V1024 και L4_V2048;
  - [run_list_reference.csv](../../../results/conv/fpga/fc_v31/run_list_reference.csv): το ίδιο για τα σημερινά runs, 238 στα δύο bitstreams.

  Το κοινό `results/fc/run_list.csv` δεν άλλαξε.
- Οι μετρήσεις αναφοράς είναι στο `../fc_initial/measurements.csv`.
- Το `../fc_initial/run.py` χτίζει και τρέχει μόνο τα δικά του images. Για αυτά εδώ χρειάζεται runner που να
  διαβάζει το `images.json` και το `run_list.csv` αυτού του φακέλου. Δεν γράφτηκε.

## Τι παραμένει υπόθεση

- Η γεωμετρία της LLC ανά bitstream (64 B / 4096 sets στο L2, 128 B / 2048 sets στο L4) βγαίνει από τον κανόνα του
  build. Δεν είναι επαληθευμένη σε build log των 2 MiB bitstreams.
- Ο κώδικας που εξάγει το index στην `axi_llc` δεν διαβάστηκε.
- Η αντικατάσταση είναι ψευδοτυχαία. «Χωράει» σημαίνει ότι οι lines ενός tile μπορούν να συνυπάρξουν, όχι ότι δεν
  θα βγουν.
- Η κίνηση ανάμεσα σε tiles δεν μοντελοποιείται.
