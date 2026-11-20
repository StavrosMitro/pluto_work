# Επιλογή 200 kernels για τις επόμενες FPGA μετρήσεις

Ο χρήστης επέλεξε μείωση και των δύο dataflows. Οι επιλογές είναι σταθερές,
βασισμένες στις αποθηκευμένες FPGA μετρήσεις V2048 και, για flat, V512.

| Dataflow | Πριν | Τώρα | Pluto | Script | Εκτός |
|---|---:|---:|---:|---:|---:|
| flat | 468 | 200 | 169 | 31 | 268 |
| nchw | 918 | 200 | 98 | 102 | 718 |

Για flat και NCHW: **1386 → 400 παραλλαγές**, 71,14% λιγότερες.
Το NCHWc επεκτάθηκε ξεχωριστά σε LMUL 1/2/4/8 μετά από νέο αίτημα του χρήστη:
196 παραγόμενες παραλλαγές μετά την περικοπή χαμηλής χρήσης registers,
με SKIP όσων δεν αυξάνουν το χρήσιμο VL στο εκάστοτε
bitstream. Πλήθη και κανόνες: [NCHWc LMUL policy](../../../conv/minivggnet/_shared/fwd/NCHWc/LMUL_POLICY.md).
Η προηγούμενη εκτίμηση 414 ανά bitstream αφορούσε τα παλιά 14 NCHWc kernels.

## Κριτήρια επιλογής

- Όλοι οι top-20 ανά μετρημένο bitstream και dataset παραμένουν.
- Παραμένει ο καλύτερος κάθε origin × LMUL × loads/slides, ανά bitstream/dataset.
- Κρατούνται ολόκληρες οικογένειες διαθέσιμων LMUL/load/slide εκδόσεων για κάθε επιλεγμένο tile/unroll.
- Βασική κάλυψη unroll 1/2/3/4/8 και μέγιστου ορίου, με γρήγορες εξαιρέσεις.
- Το flat κρατά τα τέσσερα bias-regression cases και την οικογένεια του τρέχοντος trace.
- Το NCHW κρατά και τα 7 fixed-VL controls: αναμενόμενα 3 SKIP στο V256, 1 στο V512.
- Κρατούνται μικρά και μεγάλα όρια register pressure για τα VLEN που δεν μετρήθηκαν ακόμη.
- Η συμπλήρωση μέχρι τα 200 επιλέγει καλή επίδοση μέσα σε κάθε origin/LMUL/input κατηγορία,
  με συντηρητικό score από τα διαθέσιμα VLEN και τα δύο datasets. Δεν γίνεται machine-code dedup.

## Τι παραμένει από τα Pluto unrolls

| Dataflow | Unroll | Kernels που μένουν |
|---|---:|---:|
| flat | 1 | 7 |
| flat | 2 | 35 |
| flat | 3 | 49 |
| flat | 4 | 30 |
| flat | 6 | 5 |
| flat | 8 | 32 |
| flat | 10 | 4 |
| flat | 16 | 7 |
| nchw | fixed-VL | 7 |
| nchw | 1 | 4 |
| nchw | 2 | 6 |
| nchw | 3 | 23 |
| nchw | 4 | 34 |
| nchw | 6 | 5 |
| nchw | 8 | 16 |
| nchw | 15 | 3 |

Flat: αφαιρούνται πλήρως τα unroll 5/7/9/11/12/13/14/15.
NCHW: αφαιρούνται πλήρως τα unroll 5/7/12. Μέσα στα υπόλοιπα unrolls
κρατούνται συγκεκριμένες οικογένειες, όχι όλες οι αρχικές παραλλαγές.

## Λίστες και ακριβείς αιτίες

- [Flat: επιλεγμένα 200](flat_200/selected.txt), [εκτός 268](flat_200/excluded.txt), [ανάλυση όλων](../../../results/conv/fpga/selections/flat_200/selection.csv).
- [NCHW: επιλεγμένα 200](nchw_200/selected.txt), [εκτός 718](nchw_200/excluded.txt), [ανάλυση όλων](../../../results/conv/fpga/selections/nchw_200/selection.csv).
- Τα manifest.json καταγράφουν τις οικογένειες, τις αιτίες και SHA256 των kernel sources.
- Η είσοδος επιλογής διατηρείται στο `input_fpga_20261016.csv`: νέες μετρήσεις δεν αλλάζουν αυτόματα την επιλογή.

## Εκτίμηση καθαρού χρόνου kernels από υπάρχοντες κύκλους

Άθροισμα των ήδη μετρημένων κύκλων στα δύο datasets, στα 50 MHz.
Αφορά τα ίδια kernels στις παλιές μετρήσεις, όχι μετρημένο wall time των νέων binaries.

| Dataflow | Bitstream | Πλήρες σύνολο (s) | Επιλεγμένα 200 (s) | Μείωση κύκλων |
|---|---|---:|---:|---:|
| flat | L4_V2048 | 54.06 | 20.37 | 62.31% |
| flat | L4_V512 | 118.03 | 41.96 | 64.45% |
| nchw | L4_V2048 | 202.41 | 29.57 | 85.39% |

Δεν περιλαμβάνονται reprogramming, scalar references, console και αντιγραφή αποτελεσμάτων.
Η περικοπή δεν αποδεικνύει διόρθωση του ενιαίου run που κόλλησε.

## Έτοιμα binaries και χρήση

```sh
bash fpga/build_fpga.sh flat_conv1_2_200 nchw_conv1_2_200
python3 fpga/run_doses.py --tags L4_V512 --timeout 60
```

Η προεπιλογή build/batch χρησιμοποιεί πλέον τα _200. Τα πλήρη σύνολα
παραμένουν διαθέσιμα με ρητά ονόματα `flat_conv1_2` και `nchw_conv1_2`.
Η επιλογή των 200 δεν αλλάζει τους flat/NCHW kernel sources ή τους πλήρεις πίνακές τους.
Η τρέχουσα συλλογή γίνεται [σε δόσεις](../../../tools/fpga/DOSE_RUNS.md), τέσσερις των 50 για κάθε _200 binary.

| Binary | Bytes | MD5 |
|---|---:|---|
| `flat_conv1_2_200.fpga.bin` | 1,177,080 | `be13d89f578102e035002d14aeebb18a` |
| `nchw_conv1_2_200.fpga.bin` | 1,093,976 | `84223bfbe34a7fd7aa3b32270489a7e2` |

Χρειάζεται μεταφορά των δύο νέων .fpga.bin, των επτά ανανεωμένων NCHWc binaries
και του νέου `fpga/bin/md5sums.txt` στο `/mnt/sd/conv/` πριν από run.
Τα πλήρη flat/NCHW binaries διατηρήθηκαν με τα ίδια MD5.
**Δεν έγινε νέο FPGA run ούτε μεταφορά στην SD.**

## Έλεγχοι

- Ακριβώς 200 μοναδικά ονόματα και πλήρεις οικογένειες ανά dataflow.
- Όλοι οι επιλεγμένοι kernel sources έχουν αμετάβλητο SHA256.
- Οι .text sections και των 400 kernel objects συγκρίθηκαν με τα αρχικά full-build objects: byte-identical.
- Τα ELF περιέχουν ακριβώς τους 200 αναμενόμενους kernel symbols και σωστούς πίνακες/counts.
- Δεν υπάρχουν double-precision instructions σε κανένα binary.
- Η ανάγνωση αποτελεσμάτων υποστηρίζει ονόματα _200 και ελέγχει το πλήθος kernels.
- Όπου υπάρχει ολοκληρωμένο _200 run, οι τρέχουσες κατατάξεις χρησιμοποιούν αυτό,
  διατηρώντας τις πλήρεις/παλιές μετρήσεις στο ιστορικό.
- Το build χρησιμοποίησε το πολύ 2 compiles και όριο 2 GB ανά process.
- Log: `fpga/build_selections_200.log`.
