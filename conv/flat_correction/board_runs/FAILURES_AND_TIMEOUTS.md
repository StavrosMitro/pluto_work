# Αναφορά Flat separate / split — FPGA, 2026-11-12

## Συνολικό αποτέλεσμα

32 runs, 16 ζεύγη separate/split, δύο datasets ανά run. Forward N=1, dInput N=32, FP32. V256/V8192 δεν περιλαμβάνονται.

| Μέθοδος | PASS runs | Αριθμητικά FAIL | Timeout |
|---|---:|---:|---:|
| Separate | 16 | 0 | 0 |
| Split | 0 | 11 | 5 |

54 ολοκληρωμένα dataset αποτελέσματα: 32 PASS και 22 FAIL. Τα πέντε timeouts δεν έδωσαν αποτέλεσμα dataset. Κανένα καταγεγραμμένο trap. Οι χρόνοι των FAIL δεν αποτελούν έγκυρη επίδοση.

## Πρωτόκολλο και περιορισμοί

Μέτρηση padding + compute + παραγωγή dense output σε ένα fenced interval. Initialization, poison και validation εκτός timing. Κάθε separate/split pair ξεκινά με fresh PL, reset/load σε κάθε binary και fresh PL μετά από αποτυχία. Δύο datasets ανά binary. Το watchdog είναι **20 s για ολόκληρο το executable**, μαζί με αρχικοποίηση/έλεγχο και τα δύο datasets· δεν είναι όριο ανά dataset ή μόνο στον kernel. Δεν έγιναν επαναλήψεις επιβεβαίωσης των timeouts.

Τα binaries ελέγχθηκαν έναντι των SHA256 του run_plan.json, η μεταφορά/SD με MD5 και τα ανακτημένα console logs με MD5. Η σειρά είναι αυτή του ordered_plan.json. Οι αρχικές διακοπές από paths μετά την αναδιοργάνωση και από τον έλεγχο VLEN=0 ήταν σφάλματα orchestration, όχι επιπλέον kernel failures. Το ήδη ολοκληρωμένο run 01 ανακτήθηκε, δεν ξαναμετρήθηκε.

Το header τυπώνει VLEN=0 από το CSR vlenb. Αυτό δεν ερμηνεύεται ως πραγματικό VLEN=0: η επιλογή αρχιτεκτονικής τεκμηριώνεται από τα Vivado programming logs, ενώ το runtime vlenb δεν αποτελεί εδώ έγκυρο έλεγχο διαμόρφωσης. Δεν αλλάξαμε τα binaries.

## Αριθμητικά FAIL — όλα split

| Run | Bitstream | Pass | Layer | Kernel | Bad data0 / data1 | Outputs ανά dataset |
|---:|---|---|---|---|---:|---:|
| 02 | L4_V512 | fwd | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | 1826 / 1832 | 32768 |
| 04 | L4_V512 | fwd | conv2_2 | `g_m4_k4_c2_r3_s3_sl` | 2043 / 2023 | 16384 |
| 06 | L4_V512 | dinput | conv1_2 | `c_n1c4k1_m4_sl` | 58930 / 58927 | 1048576 |
| 08 | L4_V512 | dinput | conv2_2 | `c_n1c4k1_m4_sl` | 65141 / 65132 | 524288 |
| 12 | L2_V1024 | fwd | conv2_2 | `g_m2_k8_c2_r3_s3_sl` | 2038 / 2038 | 16384 |
| 16 | L2_V1024 | dinput | conv2_2 | `c_n1c4k1_m4_sl` | 65141 / 65126 | 524288 |
| 18 | L4_V2048 | fwd | conv1_2 | `g_m2_k8_c2_r3_s3_sl` | 3907 / 3912 | 32768 |
| 20 | L4_V2048 | fwd | conv2_2 | `g_m2_k8_c2_r3_s3_sl` | 2043 / 2023 | 16384 |
| 22 | L4_V2048 | dinput | conv1_2 | `c_n1c4k1_m4_sl` | 130115 / 130116 | 1048576 |
| 24 | L4_V2048 | dinput | conv2_2 | `c_n3c4k1_m2_sl` | 65141 / 65132 | 524288 |
| 32 | L2_V4096 | dinput | conv2_2 | `c_n3c8k1_m1_sl` | 65141 / 65126 | 524288 |

Οι αποτυχίες είναι αναντιστοιχίες dense output σε πλήρη έλεγχο, όχι αποτυχία tolerance ή timeout. Δεν έχει γίνει ακόμη χωρική καταγραφή των λανθασμένων θέσεων, επομένως δεν συμπεραίνουμε αν πρόκειται για όρια γραμμής, συγκεκριμένα strips ή άλλο pattern.

## Timeouts — όλα split

| Run | Bitstream | Pass | Layer | Kernel | Console πριν το reset |
|---:|---|---|---|---|---|
| 10 | L2_V1024 | fwd | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | Κενή (0 bytes) |
| 14 | L2_V1024 | dinput | conv1_2 | `c_n1c4k1_m4_sl` | Μόνο header, χωρίς RESULT |
| 26 | L2_V4096 | fwd | conv1_2 | `g_m1_k16_c1_r3_s3_sl` | Κενή (0 bytes) |
| 28 | L2_V4096 | fwd | conv2_2 | `g_m4_k4_c2_r3_s3_sl` | Κενή (0 bytes) |
| 30 | L2_V4096 | dinput | conv1_2 | `c_n1c16k1_m1_sl` | Μόνο header, χωρίς RESULT |

Σε όλα: trap_flag=0, sentinel=0xDEADDEAD, watchdog «still running/hung after 20s». Οι τιμές mcause=0x1B80828B, mepc=0x24A106AA, mtval=0x22081688 είναι ίδιες και στα PASS και δεν αποτελούν νέο exception record. **Δεν καταγράφηκε trap· δεν αποδεικνύεται ότι αποκλείεται σιωπηρό hardware stall.**

Κενή κονσόλα δεν εντοπίζει τη στάση μέσα στο split-store body: δεν έχει επιβεβαιωθεί ούτε ότι έφτασε στο main. Στα dInput έχουμε μόνο το header, άρα δεν γνωρίζουμε αν η στάση έγινε σε initialize/poison/padding/compute/validation. Χρειάζονται checkpoints ή hardware trace για διάγνωση.

## Σύγκριση με παλιές μετρήσεις και ερώτημα scalar

Ταυτοποιήθηκε το ίδιο όνομα kernel, pass, layer και bitstream στα παλιά RVV αποτελέσματα. Αυτά **δεν είναι αμιγώς scalar kernels**.

| Νέο timeout run | Παλιό RVV αποτέλεσμα | Παλιότεροι κύκλοι data0 / data1 | Νέα separate |
|---:|---|---:|---|
| 10 | PASS | 2777752 / 2777588 | PASS και στα δύο datasets |
| 14 | PASS | 105456084 / δεν υπάρχει δεύτερο dataset | PASS και στα δύο datasets |
| 26 | PASS | 2616052 / 2615467 | PASS και στα δύο datasets |
| 28 | PASS | 2832557 / δεν υπάρχει δεύτερο dataset | PASS και στα δύο datasets |
| 30 | PASS | 99829872 / δεν υπάρχει δεύτερο dataset | PASS και στα δύο datasets |

**Απάντηση για την αμιγώς scalar έκδοση:** δεν εντοπίστηκαν ισοδύναμα scalar FPGA runs για αυτές τις πέντε περιπτώσεις στα εξετασμένα αρχεία. Δεν μπορούμε να πούμε ότι έκαναν ή δεν έκαναν timeout. Οι scalar native/Spike correctness checks δεν είναι FPGA μετρήσεις. Η παλιά σύγκριση scalar compaction στο docs/conv/RESULTS.md αφορά εντολές Spike, όχι FPGA latency/timeouts.

Αν με «scalar» εννοείται η προηγούμενη μη-split εκδοχή του ίδιου RVV kernel, τότε **και οι πέντε είχαν παλιότερα PASS**· επίσης όλες πέρασαν με το καινούριο separate harness. Δεν τεκμηριώνεται προϋπάρχον timeout των ίδιων RVV kernels.

Περιορισμός σύγκρισης: το παλιό forward CSV περιέχει kernel timings και όχι το νέο end-to-end padding+dense-output interval. Το παλιό dInput exhaustive CSV μετρά whole layer, αλλά με διαφορετικό harness και ένα dataset. Συγκρίνουμε το status ολοκλήρωσης, όχι απευθείας speedup ή ίσα timeout budgets. Διπλές ιστορικές forward γραμμές που δείχνουν το ίδιο capture δεν θεωρούνται νέες ανεξάρτητες επαναλήψεις.

## Συμπέρασμα και επόμενη διάγνωση

Η αποτυχία συσχετίζεται με την split εκδοχή σε αυτό το πείραμα: 16/16 separate PASS, κανένα split PASS. Αυτό περιορίζει την περιοχή έρευνας, αλλά δεν διαχωρίζει ακόμη λάθος lowering/ASM/compiler, πρόβλημα hardware στην ακολουθία split stores/slides, ή διαφορά layout/φόρτωσης/εκκίνησης. Το Spike είχε περάσει, συνεπώς η ορθότητα στον simulator δεν αρκεί ως απόδειξη σωστής εκτέλεσης στο board.

Πριν από νέα timings: (1) bounded επανάληψη αντιπροσωπευτικού FAIL και timeout με checkpoints εκτός μετρούμενου διαστήματος, (2) καταγραφή πρώτων λανθασμένων dense indices και actual/expected, (3) DDR readback και disassembly της ακριβούς failing ακολουθίας, (4) μικρό απομονωμένο probe για vslidedown, dynamic VL και stores. Δεν έγιναν νέα board runs για αυτή την αναφορά.

## Τεκμήρια

- [Μετρήσεις ανά dataset](measurements.csv) και [status με τα 32 attempts](status.json).
- [Ακριβής σειρά εκτέλεσης](ordered_plan.json).
- Τα NN_result.txt και NN_board.log κρατούν raw console και watchdog αποτέλεσμα ανά run.
- [Machine-readable σύγκριση παλιών runs](historical_timeout_comparison.json).
- [Hashes των console logs](failure_report_evidence.json).

### Ιστορικά αρχεία αναφοράς

- Run 10: `fpga/results/L2_V1024_flat_conv1_2_200.txt`.
- Run 14: `fpga/dinput_n32_exhaustive/runs/20261102_163357_ef99cf/dose_0010_L2_V1024_flat_conv1_2_n32/metadata.json`.
- Run 26: `fpga/results/doses/20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_120_050_031_20261016_122701_73cb98/L2_V4096_flat_conv1_2_200_dose_120_050_031_20261016_122701_73cb98.txt`.
- Run 28: `fpga/results/L2_V4096_flat_conv2_2_100.txt`.
- Run 30: `fpga/dinput_n32_exhaustive/runs/20261103_103315_39b883/dose_0012_L2_V4096_flat_conv1_2_n32/metadata.json`.

Πίνακες που ελέγχθηκαν: results/conv/fpga/results/all_kernel_measurements.csv και results/conv/fpga/dinput_n32_exhaustive/measurements_total.csv. Επιπλέον εξετάστηκαν τα scalar-related validation αρχεία και το docs/conv/RESULTS.md για την προέλευση της scalar compaction σύγκρισης.
