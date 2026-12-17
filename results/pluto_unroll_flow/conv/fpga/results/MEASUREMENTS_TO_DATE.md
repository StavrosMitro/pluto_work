# Μετρήσεις FPGA μέχρι στιγμής

Ενημέρωση: 2026-10-16T15:13:00+03:00. Μόνο fp32, 50 MHz.

- [Όλες οι καταγεγραμμένες έξοδοι/runs](all_run_measurements.csv).
- [Όλες οι μετρήσεις kernels, μαζί με παλιές εκδόσεις και διαγνωστικά](all_kernel_measurements.csv).
- [Τελευταίες ολοκληρωμένες μετρήσεις ανά παραλλαγή](latest_kernel_measurements.csv).
- [Κάλυψη της τρέχουσας επιλογής ανά bitstream/binary](dose_coverage.csv).
- [Επιβεβαιωμένα μεμονωμένα timeout, με όριο και αρχική έξοδο](kernel_timeouts.csv).

Κάθε γραμμή περιέχει datasets=1 ή2, PASS/FAIL/SKIP, προέλευση και MD5. cycles_data1=-1 σημαίνει ότι το δεύτερο dataset δεν μετρήθηκε.
Τα αντίγραφα του ίδιου ονομασμένου αρχείου με ίδιο MD5 εμφανίζονται μία φορά, με όλες τις διαδρομές τους.
Το CSV των τελευταίων μετρήσεων περιλαμβάνει 4338 γραμμές kernels.
Όπου υπάρχει πλήρες run επιλογής _100/_200, αυτό αντικαθιστά την παλιότερη πλήρη επιλογή στη λίστα τελευταίων μετρήσεων.
Οι διαγνωστικές ομάδες επισημαίνονται ως subset. Οι νέες μετρήσεις σε δόσεις ως dose και τα πλήρη συλλεγμένα σύνολά τους ως dose_aggregate.
Τα dose_aggregate συνδυάζουν όλες τις ζητούμενες παραλλαγές από ξεχωριστές εκτελέσεις και δεν είναι ενιαία αδιάκοπα runs.
Το dose_partial περιέχει επαληθευμένες πραγματικές μετρήσεις από σύνολο που δεν ολοκληρώθηκε. Δεν προστίθενται κύκλοι για kernels σε timeout ή σκόπιμα παραλειπόμενες ld.
Οι κύκλοι των trace runs περιλαμβάνουν καταγραφή/flush και αποκλείονται από συγκρίσεις benchmark.
Το kernel timing εξαιρεί flat compaction και NCHWc pack/unpack. Τα milliseconds προκύπτουν από κύκλους/50 MHz.
Κενό MD5 binary ή χρόνος σημαίνει ότι δεν τεκμηριώνεται σε συσχετισμένο metadata/log.

## Τελευταία ολοκληρωμένα σύνολα μετρήσεων

| Bitstream | Binary | PASS | FAIL | SKIP | Άθροισμα χρόνων εφαρμογής (s) | Εκτέλεση |
|---|---|---:|---:|---:|---:|---|
| L2_V1024 | `flat_conv1_2_200` | 200 | 0 | 0 | 83 | δόσεις |
| L2_V1024 | `flat_conv2_2_100` | 100 | 0 | 0 | 20 | δόσεις |
| L2_V1024 | `nchw_conv1_2_200` | 200 | 0 | 0 | 79 | δόσεις |
| L2_V1024 | `nchw_conv2_2_100` | 100 | 0 | 0 | 21 | δόσεις |
| L2_V256 | `flat_conv1_2_200` | 200 | 0 | 0 | 129 | δόσεις |
| L2_V256 | `flat_conv2_2_100` | 100 | 0 | 0 | 30 | δόσεις |
| L2_V256 | `nchw_conv1_2_200` | 197 | 0 | 3 | 108 | δόσεις |
| L2_V256 | `nchw_conv2_2_100` | 100 | 0 | 0 | 25 | δόσεις |
| L2_V4096 | `flat_conv2_2_100` | 100 | 0 | 0 | 21 | δόσεις |
| L2_V4096 | `nchw_conv1_2_200` | 200 | 0 | 0 | 79 | δόσεις |
| L2_V4096 | `nchw_conv2_2_100` | 100 | 0 | 0 | 21 | δόσεις |
| L4_V2048 | `flat_conv1_2_200` | 200 | 0 | 0 | 64 | δόσεις |
| L4_V2048 | `flat_conv2_2_100` | 100 | 0 | 0 | 26 | δόσεις |
| L4_V2048 | `nchw_conv1_2_200` | 200 | 0 | 0 | 69 | δόσεις |
| L4_V2048 | `nchw_conv2_2_100` | 100 | 0 | 0 | 36 | δόσεις |
| L4_V2048 | `nchwc_conv1_2_B16` | 10 | 0 | 18 | 10 | δόσεις |
| L4_V2048 | `nchwc_conv1_2_B32` | 10 | 0 | 18 | 9 | δόσεις |
| L4_V2048 | `nchwc_conv1_2_B8` | 10 | 0 | 18 | 11 | δόσεις |
| L4_V2048 | `nchwc_conv2_2_B16` | 10 | 0 | 18 | 8 | δόσεις |
| L4_V2048 | `nchwc_conv2_2_B32` | 10 | 0 | 18 | 8 | δόσεις |
| L4_V2048 | `nchwc_conv2_2_B64` | 10 | 0 | 18 | 8 | δόσεις |
| L4_V2048 | `nchwc_conv2_2_B8` | 10 | 0 | 18 | 10 | δόσεις |
| L4_V512 | `flat_conv1_2_200` | 200 | 0 | 0 | 85 | δόσεις |
| L4_V512 | `flat_conv2_2_100` | 100 | 0 | 0 | 21 | δόσεις |
| L4_V512 | `nchw_conv1_2_200` | 199 | 0 | 1 | 77 | δόσεις |
| L4_V512 | `nchw_conv2_2_100` | 100 | 0 | 0 | 21 | δόσεις |
| L4_V512 | `nchwc_conv1_2_B16` | 10 | 0 | 18 | 10 | δόσεις |
| L4_V512 | `nchwc_conv1_2_B32` | 18 | 0 | 10 | 11 | δόσεις |
| L4_V512 | `nchwc_conv1_2_B8` | 10 | 0 | 18 | 11 | δόσεις |
| L4_V512 | `nchwc_conv2_2_B16` | 10 | 0 | 18 | 8 | δόσεις |
| L4_V512 | `nchwc_conv2_2_B32` | 18 | 0 | 10 | 9 | δόσεις |
| L4_V512 | `nchwc_conv2_2_B8` | 10 | 0 | 18 | 10 | δόσεις |
| L4_V8192 | `flat_conv2_2_100` | 100 | 0 | 0 | 18 | δόσεις |
| L4_V8192 | `nchw_conv1_2_200` | 200 | 0 | 0 | 69 | δόσεις |
| L4_V8192 | `nchw_conv2_2_100` | 100 | 0 | 0 | 21 | δόσεις |

## Μερική κάλυψη από έγκυρες δόσεις

Τα παρακάτω δεν είναι πλήρη σύνολα. Οι παραλλαγές σε timeout, οι εκκρεμείς και οι ld που παραλείπονται κατόπιν επιλογής χρήστη δεν έχουν νέες μετρήσεις κύκλων.

| Bitstream | Binary | PASS | FAIL | SKIP |
|---|---|---:|---:|---:|
| L2_V1024 | `nchwc_conv1_2_B16` | 5 | 0 | 9 |
| L2_V1024 | `nchwc_conv1_2_B32` | 5 | 0 | 9 |
| L2_V1024 | `nchwc_conv1_2_B8` | 5 | 0 | 9 |
| L2_V1024 | `nchwc_conv2_2_B16` | 5 | 0 | 9 |
| L2_V1024 | `nchwc_conv2_2_B32` | 5 | 0 | 9 |
| L2_V1024 | `nchwc_conv2_2_B64` | 9 | 0 | 5 |
| L2_V1024 | `nchwc_conv2_2_B8` | 5 | 0 | 9 |
| L2_V256 | `nchwc_conv1_2_B16` | 9 | 0 | 5 |
| L2_V256 | `nchwc_conv1_2_B32` | 12 | 0 | 2 |
| L2_V256 | `nchwc_conv1_2_B8` | 5 | 0 | 9 |
| L2_V256 | `nchwc_conv2_2_B16` | 9 | 0 | 5 |
| L2_V256 | `nchwc_conv2_2_B32` | 12 | 0 | 2 |
| L2_V256 | `nchwc_conv2_2_B64` | 14 | 0 | 0 |
| L2_V256 | `nchwc_conv2_2_B8` | 5 | 0 | 9 |
| L2_V4096 | `flat_conv1_2_200` | 184 | 0 | 0 |
| L2_V4096 | `nchwc_conv1_2_B16` | 5 | 0 | 9 |
| L2_V4096 | `nchwc_conv1_2_B32` | 5 | 0 | 9 |
| L2_V4096 | `nchwc_conv1_2_B8` | 5 | 0 | 9 |
| L2_V4096 | `nchwc_conv2_2_B16` | 5 | 0 | 9 |
| L2_V4096 | `nchwc_conv2_2_B32` | 5 | 0 | 9 |
| L2_V4096 | `nchwc_conv2_2_B64` | 5 | 0 | 9 |
| L2_V4096 | `nchwc_conv2_2_B8` | 5 | 0 | 9 |
| L4_V512 | `nchwc_conv2_2_B64` | 12 | 0 | 2 |
| L4_V8192 | `flat_conv1_2_200` | 184 | 0 | 0 |
| L4_V8192 | `nchwc_conv1_2_B16` | 5 | 0 | 9 |
| L4_V8192 | `nchwc_conv1_2_B32` | 5 | 0 | 9 |
| L4_V8192 | `nchwc_conv1_2_B8` | 5 | 0 | 9 |
| L4_V8192 | `nchwc_conv2_2_B16` | 5 | 0 | 9 |
| L4_V8192 | `nchwc_conv2_2_B32` | 5 | 0 | 9 |
| L4_V8192 | `nchwc_conv2_2_B64` | 5 | 0 | 9 |
| L4_V8192 | `nchwc_conv2_2_B8` | 5 | 0 | 9 |

Η ταυτότητα κάθε binary και οι αρχικές έξοδοι κάθε δόσης διατηρούνται στα metadata και στα source paths.

## Καλύτεροι κύκλοι ανά dataflow/layer

Κατάταξη με dataset 0· εμφανίζονται και τα δύο datasets. Ο τρόπος συλλογής (ενιαίο run/δόσεις/παλιές διαγνωστικές ομάδες) καταγράφεται στο CSV.

| Bitstream | Dataflow | Layer | Kernel | Κύκλοι data0 | Κύκλοι data1 |
|---|---|---|---|---:|---:|
| L2_V1024 | flat | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | 2,777,752 | 2,777,588 |
| L2_V1024 | flat | conv2_2 | `g_m2_k8_c2_r3_s3_sl` | 3,006,164 | -1 |
| L2_V1024 | nchw | conv1_2 | `g_m1_k8_p2_c1_sl` | 2,762,721 | 2,761,076 |
| L2_V1024 | nchw | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,753,807 | -1 |
| L2_V1024 | nchwc | conv1_2 | `p_conv1_2_B32_p2q8_m1_db` | 2,668,556 | 2,668,232 |
| L2_V1024 | nchwc | conv2_2 | `p_conv2_2_B64_p4q2_m2_db` | 2,480,898 | 2,480,572 |
| L2_V256 | flat | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | 3,477,463 | 3,477,399 |
| L2_V256 | flat | conv2_2 | `p_id_k1_c4_u4_m4_sl` | 3,921,598 | -1 |
| L2_V256 | nchw | conv1_2 | `g_m4_k4_p1_c2_sl` | 3,183,273 | 3,182,795 |
| L2_V256 | nchw | conv2_2 | `g_m2_k4_p3_c1_sl` | 4,163,310 | -1 |
| L2_V256 | nchwc | conv1_2 | `p_conv1_2_B32_p2q2_m4_db` | 3,135,784 | 3,136,303 |
| L2_V256 | nchwc | conv2_2 | `p_conv2_2_B64_p2q2_m4_db` | 3,053,778 | 3,053,411 |
| L2_V4096 | flat | conv1_2 | `g_m1_k16_c1_r3_s3_sl` | 2,616,052 | 2,615,467 |
| L2_V4096 | flat | conv2_2 | `g_m4_k4_c2_r3_s3_sl` | 2,832,557 | -1 |
| L2_V4096 | nchw | conv1_2 | `g_m1_k8_p2_c1_sl` | 2,762,702 | 2,761,082 |
| L2_V4096 | nchw | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,753,743 | -1 |
| L2_V4096 | nchwc | conv1_2 | `p_conv1_2_B32_p2q8_m1_db` | 2,668,550 | 2,668,230 |
| L2_V4096 | nchwc | conv2_2 | `p_conv2_2_B64_p2q8_m1_db` | 2,429,511 | 2,429,224 |
| L4_V2048 | flat | conv1_2 | `g_m2_k8_c2_r3_s3_sl` | 1,404,149 | 1,404,058 |
| L4_V2048 | flat | conv2_2 | `g_m2_k8_c2_r3_s3_sl` | 1,590,967 | 1,590,829 |
| L4_V2048 | nchw | conv1_2 | `g_m1_k8_p2_c1_sl` | 1,847,986 | 1,846,972 |
| L4_V2048 | nchw | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,438,167 | 3,437,309 |
| L4_V2048 | nchwc | conv1_2 | `p_conv1_2_B32_p2q8_m1_db` | 1,846,100 | 1,847,239 |
| L4_V2048 | nchwc | conv2_2 | `p_conv2_2_B64_p2q8_m1_db` | 1,325,821 | 1,325,649 |
| L4_V512 | flat | conv1_2 | `g_m4_k4_c2_r3_s3_sl` | 1,761,198 | 1,760,996 |
| L4_V512 | flat | conv2_2 | `g_m4_k4_c2_r3_s3_sl` | 2,061,318 | -1 |
| L4_V512 | nchw | conv1_2 | `g_m2_k4_p3_c1_sl` | 1,951,488 | 1,950,976 |
| L4_V512 | nchw | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,441,391 | -1 |
| L4_V512 | nchwc | conv1_2 | `p_conv1_2_B32_p4q2_m2_db` | 1,792,206 | 1,791,923 |
| L4_V512 | nchwc | conv2_2 | `p_conv2_2_B64_p4q1_m4_db` | 1,554,737 | 1,554,486 |
| L4_V8192 | flat | conv1_2 | `g_m1_k16_c1_r3_s3_sl` | 1,328,449 | 1,327,901 |
| L4_V8192 | flat | conv2_2 | `g_m2_k8_c2_r3_s3_sl` | 1,402,426 | -1 |
| L4_V8192 | nchw | conv1_2 | `g_m1_k8_p2_c1_sl` | 1,847,986 | 1,846,973 |
| L4_V8192 | nchw | conv2_2 | `g_m1_k7_p4_c1_sl` | 3,441,639 | -1 |
| L4_V8192 | nchwc | conv1_2 | `p_conv1_2_B32_p2q8_m1_db` | 1,847,043 | 1,845,842 |
| L4_V8192 | nchwc | conv2_2 | `p_conv2_2_B64_p4q4_m1_db` | 1,325,513 | 1,325,889 |

## Όλες οι καταγεγραμμένες έξοδοι

| Bitstream | Παραλλαγή | Είδος | Κατάσταση | PASS/FAIL/SKIP | Cases / wrong | Χρόνος (s) | MD5 εξόδου |
|---|---|---|---|---|---|---:|---|
| L2_V1024 | `flat_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 83 | `86ef3c3938` |
| L2_V1024 | `flat_conv1_2_200_dose_000_050_044_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 21 | `04979e4df9` |
| L2_V1024 | `flat_conv1_2_200_dose_050_050_045_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 19 | `880437797e` |
| L2_V1024 | `flat_conv1_2_200_dose_100_050_046_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 22 | `7311940ab6` |
| L2_V1024 | `flat_conv1_2_200_dose_150_050_047_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 21 | `b1dba4702a` |
| L2_V1024 | `flat_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 20 | `785a17a3c2` |
| L2_V1024 | `flat_conv2_2_100_dose_000_050_008_20261016_145642_578265` | dose | complete | 50/0/0 |  | 10 | `51ced5d3be` |
| L2_V1024 | `flat_conv2_2_100_dose_050_050_009_20261016_145642_578265` | dose | complete | 50/0/0 |  | 10 | `b252a583cf` |
| L2_V1024 | `nchw_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 79 | `0c1b0c1eea` |
| L2_V1024 | `nchw_conv1_2_200_dose_000_050_048_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 19 | `f139dc24b5` |
| L2_V1024 | `nchw_conv1_2_200_dose_050_050_049_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 24 | `d2439fe85a` |
| L2_V1024 | `nchw_conv1_2_200_dose_100_050_050_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 19 | `a46ba6e0c9` |
| L2_V1024 | `nchw_conv1_2_200_dose_150_050_051_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 17 | `4bb6a3a698` |
| L2_V1024 | `nchw_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 21 | `e59b0eed3e` |
| L2_V1024 | `nchw_conv2_2_100_dose_000_050_010_20261016_145642_578265` | dose | complete | 50/0/0 |  | 11 | `cdb73cf3aa` |
| L2_V1024 | `nchw_conv2_2_100_dose_050_050_011_20261016_145642_578265` | dose | complete | 50/0/0 |  | 10 | `d064fc2978` |
| L2_V1024 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 10/0/18 |  | 10 | `d46885cdc1` |
| L2_V1024 | `nchwc_conv1_2_B16_dose_000_028_053_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `a6b84dbc38` |
| L2_V1024 | `nchwc_conv1_2_B16_dose_001_014_009_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 9 | `77381fc202` |
| L2_V1024 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 10/0/18 |  | 10 | `6698152989` |
| L2_V1024 | `nchwc_conv1_2_B32_dose_000_028_054_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `db37d6a318` |
| L2_V1024 | `nchwc_conv1_2_B32_dose_001_014_010_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 8 | `dd9bc6c910` |
| L2_V1024 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 12 | `fadbfff5f2` |
| L2_V1024 | `nchwc_conv1_2_B8_dose_000_028_052_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 12 | `4f8f722d66` |
| L2_V1024 | `nchwc_conv1_2_B8_dose_001_014_008_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 9 | `592013b3af` |
| L2_V1024 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 10/0/18 |  | 9 | `1e3b9b8928` |
| L2_V1024 | `nchwc_conv2_2_B16_dose_000_028_056_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 9 | `483ff259cd` |
| L2_V1024 | `nchwc_conv2_2_B16_dose_001_014_012_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `09dab42385` |
| L2_V1024 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 10/0/18 |  | 8 | `eff3e32c96` |
| L2_V1024 | `nchwc_conv2_2_B32_dose_000_028_057_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 8 | `d28ce8dbb7` |
| L2_V1024 | `nchwc_conv2_2_B32_dose_001_014_013_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `9a7f088e13` |
| L2_V1024 | `nchwc_conv2_2_B64` | dose_aggregate | complete | 18/0/10 |  | 10 | `14fc80c061` |
| L2_V1024 | `nchwc_conv2_2_B64_dose_000_028_058_20261016_110110_6ceef5` | dose | complete | 18/0/10 |  | 10 | `a98b180ac7` |
| L2_V1024 | `nchwc_conv2_2_B64_dose_001_014_014_20261016_142533_0f54b7` | dose | complete | 9/0/5 |  | 7 | `fc8cadb5a7` |
| L2_V1024 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `546a05427e` |
| L2_V1024 | `nchwc_conv2_2_B8_dose_000_028_055_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `f34e421acb` |
| L2_V1024 | `nchwc_conv2_2_B8_dose_001_014_011_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 8 | `5972edc994` |
| L2_V256 | `flat_conv1_2` | benchmark | timeout_or_unfinished |  |  | 120 | `057bfd6999` |
| L2_V256 | `flat_conv1_2` | benchmark | interrupted |  |  |  | `ce28c47b12` |
| L2_V256 | `flat_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 129 | `3fa47a481d` |
| L2_V256 | `flat_conv1_2_200_dose_000_050_029_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 32 | `898952bbd4` |
| L2_V256 | `flat_conv1_2_200_dose_050_050_030_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 28 | `d802d761ba` |
| L2_V256 | `flat_conv1_2_200_dose_100_050_031_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 37 | `1229c004f7` |
| L2_V256 | `flat_conv1_2_200_dose_150_050_032_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 32 | `ae68aa1b84` |
| L2_V256 | `flat_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 30 | `2f023d8ab9` |
| L2_V256 | `flat_conv2_2_100_dose_000_050_004_20261016_145642_578265` | dose | complete | 50/0/0 |  | 14 | `0113f6bdd8` |
| L2_V256 | `flat_conv2_2_100_dose_050_050_005_20261016_145642_578265` | dose | complete | 50/0/0 |  | 16 | `965142f4a4` |
| L2_V256 | `nchw_conv1_2_200` | dose_aggregate | complete | 197/0/3 |  | 108 | `980e803474` |
| L2_V256 | `nchw_conv1_2_200_dose_000_050_033_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 27 | `8778b71f72` |
| L2_V256 | `nchw_conv1_2_200_dose_050_050_034_20261016_110110_6ceef5` | dose | complete | 47/0/3 |  | 29 | `df55bc8245` |
| L2_V256 | `nchw_conv1_2_200_dose_100_050_035_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 28 | `48bc811813` |
| L2_V256 | `nchw_conv1_2_200_dose_150_050_036_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 24 | `48e8f8f59e` |
| L2_V256 | `nchw_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 25 | `12439fd68f` |
| L2_V256 | `nchw_conv2_2_100_dose_000_050_006_20261016_145642_578265` | dose | complete | 50/0/0 |  | 13 | `e7d20a7ad0` |
| L2_V256 | `nchw_conv2_2_100_dose_050_050_007_20261016_145642_578265` | dose | complete | 50/0/0 |  | 12 | `f9dbfcabe1` |
| L2_V256 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 18/0/10 |  | 14 | `6dbfe8ebbb` |
| L2_V256 | `nchwc_conv1_2_B16_dose_000_028_038_20261016_110110_6ceef5` | dose | complete | 18/0/10 |  | 14 | `d7d7327af1` |
| L2_V256 | `nchwc_conv1_2_B16_dose_001_014_002_20261016_142533_0f54b7` | dose | complete | 9/0/5 |  | 10 | `c32016db75` |
| L2_V256 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 24/0/4 |  | 15 | `e4956dc2d2` |
| L2_V256 | `nchwc_conv1_2_B32_dose_000_028_039_20261016_110110_6ceef5` | dose | complete | 24/0/4 |  | 15 | `cbd8af4822` |
| L2_V256 | `nchwc_conv1_2_B32_dose_001_014_003_20261016_142533_0f54b7` | dose | complete | 12/0/2 |  | 11 | `b585f047f6` |
| L2_V256 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 12 | `c845a168ee` |
| L2_V256 | `nchwc_conv1_2_B8_dose_000_028_037_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 12 | `e25c675e7d` |
| L2_V256 | `nchwc_conv1_2_B8_dose_001_014_001_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 9 | `8d351e7eeb` |
| L2_V256 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 18/0/10 |  | 12 | `b19ad618f0` |
| L2_V256 | `nchwc_conv2_2_B16_dose_000_028_041_20261016_110110_6ceef5` | dose | complete | 18/0/10 |  | 12 | `2a646c1db8` |
| L2_V256 | `nchwc_conv2_2_B16_dose_001_014_005_20261016_142533_0f54b7` | dose | complete | 9/0/5 |  | 8 | `6195d2be92` |
| L2_V256 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 24/0/4 |  | 13 | `701fa89fc9` |
| L2_V256 | `nchwc_conv2_2_B32_dose_000_028_042_20261016_110110_6ceef5` | dose | complete | 24/0/4 |  | 13 | `5d7f298f98` |
| L2_V256 | `nchwc_conv2_2_B32_dose_001_014_006_20261016_142533_0f54b7` | dose | complete | 12/0/2 |  | 9 | `18b1699a43` |
| L2_V256 | `nchwc_conv2_2_B64` | dose_aggregate | complete | 28/0/0 |  | 14 | `7d99907994` |
| L2_V256 | `nchwc_conv2_2_B64_dose_000_028_043_20261016_110110_6ceef5` | dose | complete | 28/0/0 |  | 14 | `e76797a8fb` |
| L2_V256 | `nchwc_conv2_2_B64_dose_001_014_007_20261016_142533_0f54b7` | dose | complete | 14/0/0 |  | 9 | `c5e64cc199` |
| L2_V256 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `0a3d473129` |
| L2_V256 | `nchwc_conv2_2_B8_dose_000_028_040_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `29ac0dffd5` |
| L2_V256 | `nchwc_conv2_2_B8_dose_001_014_004_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 8 | `daf124da94` |
| L2_V4096 | `flat_conv1_2_200_dose_000_003_063_20261016_110110_6ceef5` | dose | complete | 3/0/0 |  | 7 | `573fd1cc21` |
| L2_V4096 | `flat_conv1_2_200_dose_000_006_062_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_000_012_061_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_000_025_060_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_000_050_059_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_003_001_065_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_003_003_064_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_004_002_066_20261016_110110_6ceef5` | dose | complete | 2/0/0 |  | 7 | `5e8539e56a` |
| L2_V4096 | `flat_conv1_2_200_dose_006_003_068_20261016_110110_6ceef5` | dose | complete | 3/0/0 |  | 7 | `20acefa9a2` |
| L2_V4096 | `flat_conv1_2_200_dose_006_006_067_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_009_001_070_20261016_110110_6ceef5` | dose | complete | 1/0/0 |  | 7 | `85a9d70ffd` |
| L2_V4096 | `flat_conv1_2_200_dose_009_003_069_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_010_001_072_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_010_002_071_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_011_001_073_20261016_110110_6ceef5` | dose | complete | 1/0/0 |  | 7 | `c1bed738ad` |
| L2_V4096 | `flat_conv1_2_200_dose_012_006_075_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_012_013_074_20261016_110110_6ceef5` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_012_050_029_20261016_122701_73cb98` | dose | complete | 50/0/0 |  | 18 | `489b9f7dd0` |
| L2_V4096 | `flat_conv1_2_200_dose_017_001_033_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_024_001_034_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_031_001_035_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_038_001_036_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_045_001_037_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_052_001_038_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_068_050_030_20261016_122701_73cb98` | dose | complete | 50/0/0 |  | 19 | `23a236586a` |
| L2_V4096 | `flat_conv1_2_200_dose_110_001_039_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_117_001_040_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_120_050_031_20261016_122701_73cb98` | dose | complete | 50/0/0 |  | 18 | `aa456c10c9` |
| L2_V4096 | `flat_conv1_2_200_dose_136_001_041_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_143_001_042_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_150_001_043_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_157_001_044_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_174_024_032_20261016_122701_73cb98` | dose | complete | 24/0/0 |  | 12 | `2df861efcc` |
| L2_V4096 | `flat_conv1_2_200_dose_175_001_045_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv1_2_200_dose_189_001_046_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L2_V4096 | `flat_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 21 | `8138fc6268` |
| L2_V4096 | `flat_conv2_2_100_dose_000_050_013_20261016_145642_578265` | dose | complete | 50/0/0 |  | 9 | `9d0f46b8df` |
| L2_V4096 | `flat_conv2_2_100_dose_036_001_012_20261016_145642_578265` | dose | complete | 1/0/0 |  | 3 | `7d01595237` |
| L2_V4096 | `flat_conv2_2_100_dose_051_049_014_20261016_145642_578265` | dose | complete | 49/0/0 |  | 9 | `aaa13ed8e7` |
| L2_V4096 | `nchw_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 79 | `f79eb8fe81` |
| L2_V4096 | `nchw_conv1_2_200_dose_000_050_000_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 19 | `02b88887fe` |
| L2_V4096 | `nchw_conv1_2_200_dose_050_050_001_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 24 | `7aa1c40f70` |
| L2_V4096 | `nchw_conv1_2_200_dose_100_050_002_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 19 | `8d16bce91c` |
| L2_V4096 | `nchw_conv1_2_200_dose_150_050_003_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 17 | `8f742a3e8f` |
| L2_V4096 | `nchw_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 21 | `4a5328e90e` |
| L2_V4096 | `nchw_conv2_2_100_dose_000_050_015_20261016_145642_578265` | dose | complete | 50/0/0 |  | 11 | `0a7aed161e` |
| L2_V4096 | `nchw_conv2_2_100_dose_050_050_016_20261016_145642_578265` | dose | complete | 50/0/0 |  | 10 | `9c54397543` |
| L2_V4096 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 10/0/18 |  | 10 | `7f57e20780` |
| L2_V4096 | `nchwc_conv1_2_B16_dose_000_028_005_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 10 | `2c4b6fd584` |
| L2_V4096 | `nchwc_conv1_2_B16_dose_001_014_016_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 9 | `d07699000f` |
| L2_V4096 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 10/0/18 |  | 10 | `c671208b68` |
| L2_V4096 | `nchwc_conv1_2_B32_dose_000_028_006_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 10 | `5cd4d76bea` |
| L2_V4096 | `nchwc_conv1_2_B32_dose_001_014_017_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 8 | `69e69cffaf` |
| L2_V4096 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 12 | `3cb7c6db48` |
| L2_V4096 | `nchwc_conv1_2_B8_dose_000_028_004_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 12 | `1c2700d2f4` |
| L2_V4096 | `nchwc_conv1_2_B8_dose_001_014_015_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 9 | `95d015a13d` |
| L2_V4096 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 10/0/18 |  | 9 | `f258b18c5a` |
| L2_V4096 | `nchwc_conv2_2_B16_dose_000_028_008_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 9 | `053298ceec` |
| L2_V4096 | `nchwc_conv2_2_B16_dose_001_014_019_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `9fa4a9c051` |
| L2_V4096 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 10/0/18 |  | 8 | `9fd78b1541` |
| L2_V4096 | `nchwc_conv2_2_B32_dose_000_028_009_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 8 | `f09c32cf73` |
| L2_V4096 | `nchwc_conv2_2_B32_dose_001_014_020_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `45c7d10bd1` |
| L2_V4096 | `nchwc_conv2_2_B64` | dose_aggregate | complete | 10/0/18 |  | 8 | `4da770422f` |
| L2_V4096 | `nchwc_conv2_2_B64_dose_000_028_010_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 8 | `9a8219bd11` |
| L2_V4096 | `nchwc_conv2_2_B64_dose_001_014_021_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `447f6df1fc` |
| L2_V4096 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `097ea597ec` |
| L2_V4096 | `nchwc_conv2_2_B8_dose_000_028_007_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 10 | `b8fd927359` |
| L2_V4096 | `nchwc_conv2_2_B8_dose_001_014_018_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 8 | `361bc3d90e` |
| L4_V2048 | `flat_conv1_2` | benchmark | complete | 468/0/0 |  | 102 | `9e2b5057f7` |
| L4_V2048 | `flat_conv1_2` | benchmark | complete | 464/4/0 |  |  | `c2f7ae7c0d` |
| L4_V2048 | `flat_conv1_2` | benchmark | incomplete |  |  |  | `e7d086bf0e` |
| L4_V2048 | `flat_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 64 | `2f7448eba9` |
| L4_V2048 | `flat_conv1_2_200_dose_000_050_000_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 16 | `13e071c7b7` |
| L4_V2048 | `flat_conv1_2_200_dose_050_050_001_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 15 | `a776a12e80` |
| L4_V2048 | `flat_conv1_2_200_dose_100_050_002_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 17 | `25ec77c96e` |
| L4_V2048 | `flat_conv1_2_200_dose_150_050_003_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 16 | `acf58d8aeb` |
| L4_V2048 | `flat_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 26 | `c064dd5469` |
| L4_V2048 | `flat_conv2_2_100_dose_000_050_000_20261016_144740_c164b9` | dose | complete | 50/0/0 |  | 13 | `ac3ff6993b` |
| L4_V2048 | `flat_conv2_2_100_dose_050_050_001_20261016_144740_c164b9` | dose | complete | 50/0/0 |  | 13 | `6b7b2711f0` |
| L4_V2048 | `nchw_conv1_2` | benchmark | complete | 741/177/0 |  |  | `00fb720dbe` |
| L4_V2048 | `nchw_conv1_2` | benchmark | complete | 918/0/0 |  | 277 | `39c8d28b9f` |
| L4_V2048 | `nchw_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 69 | `68faedf19d` |
| L4_V2048 | `nchw_conv1_2_200_dose_000_050_004_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 17 | `df043b3d81` |
| L4_V2048 | `nchw_conv1_2_200_dose_050_050_005_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 21 | `3481370fdb` |
| L4_V2048 | `nchw_conv1_2_200_dose_100_050_006_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 16 | `59e1503e34` |
| L4_V2048 | `nchw_conv1_2_200_dose_150_050_007_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 15 | `03cb264500` |
| L4_V2048 | `nchw_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 36 | `6366a4e826` |
| L4_V2048 | `nchw_conv2_2_100_dose_000_050_002_20261016_144740_c164b9` | dose | complete | 50/0/0 |  | 19 | `5b58d117a9` |
| L4_V2048 | `nchw_conv2_2_100_dose_050_050_003_20261016_144740_c164b9` | dose | complete | 50/0/0 |  | 17 | `6585e5648a` |
| L4_V2048 | `nchwc_conv1_2_B16` | benchmark | complete | 2/0/0 |  | 7 | `19b53be226` |
| L4_V2048 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 10/0/18 |  | 10 | `30b5d112d1` |
| L4_V2048 | `nchwc_conv1_2_B16` | benchmark | complete | 0/2/0 |  |  | `338455adf6` |
| L4_V2048 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 10/0/18 |  | 10 | `68d84c622f` |
| L4_V2048 | `nchwc_conv1_2_B16` | benchmark | complete | 0/2/0 |  |  | `890f6eb77b` |
| L4_V2048 | `nchwc_conv1_2_B16_dose_000_028_001_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 10 | `f59bb88b71` |
| L4_V2048 | `nchwc_conv1_2_B16_dose_000_028_009_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `23ec23cfc6` |
| L4_V2048 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 10/0/18 |  | 9 | `87c57824ee` |
| L4_V2048 | `nchwc_conv1_2_B32` | benchmark | complete | 2/0/0 |  |  | `9fd69b1f2a` |
| L4_V2048 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 10/0/18 |  | 9 | `ec3180a0c4` |
| L4_V2048 | `nchwc_conv1_2_B32_dose_000_028_000_20261016_105838_8f3e25` | dose | complete | 10/0/18 |  | 9 | `9b92bc4cde` |
| L4_V2048 | `nchwc_conv1_2_B32_dose_000_028_002_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 9 | `a9cdab58bb` |
| L4_V2048 | `nchwc_conv1_2_B8` | benchmark | complete | 2/0/0 |  |  | `570c9294df` |
| L4_V2048 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 11 | `d3870565a0` |
| L4_V2048 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 11 | `f8c6a6e1be` |
| L4_V2048 | `nchwc_conv1_2_B8_dose_000_028_000_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 11 | `b380929f28` |
| L4_V2048 | `nchwc_conv1_2_B8_dose_000_028_008_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 11 | `de4797cbf4` |
| L4_V2048 | `nchwc_conv2_2_B16` | benchmark | complete | 0/2/0 |  |  | `74bb2af2ca` |
| L4_V2048 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 10/0/18 |  | 8 | `7ef0ee9502` |
| L4_V2048 | `nchwc_conv2_2_B16` | benchmark | complete | 2/0/0 |  | 6 | `c14effbaca` |
| L4_V2048 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 10/0/18 |  | 8 | `e5b1ca98f2` |
| L4_V2048 | `nchwc_conv2_2_B16_dose_000_028_004_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 8 | `6a1762925b` |
| L4_V2048 | `nchwc_conv2_2_B16_dose_000_028_011_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 8 | `452eef40a4` |
| L4_V2048 | `nchwc_conv2_2_B32` | benchmark | complete | 2/0/0 |  |  | `3e5084cc1a` |
| L4_V2048 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 10/0/18 |  | 8 | `a26bf21a12` |
| L4_V2048 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 10/0/18 |  | 8 | `b523675115` |
| L4_V2048 | `nchwc_conv2_2_B32_dose_000_028_005_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 8 | `e6aba1f53d` |
| L4_V2048 | `nchwc_conv2_2_B32_dose_000_028_012_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 8 | `d8748115d4` |
| L4_V2048 | `nchwc_conv2_2_B64` | dose_aggregate | complete | 10/0/18 |  | 8 | `271e98e665` |
| L4_V2048 | `nchwc_conv2_2_B64` | dose_aggregate | complete | 10/0/18 |  | 8 | `2816116afe` |
| L4_V2048 | `nchwc_conv2_2_B64` | benchmark | complete | 2/0/0 |  |  | `460c8897fc` |
| L4_V2048 | `nchwc_conv2_2_B64_dose_000_028_006_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 8 | `9b0764c5be` |
| L4_V2048 | `nchwc_conv2_2_B64_dose_000_028_013_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 8 | `dc38b3fcac` |
| L4_V2048 | `nchwc_conv2_2_B8` | benchmark | complete | 2/0/0 |  |  | `5a2ada6542` |
| L4_V2048 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `9312774fb7` |
| L4_V2048 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `e21de48c17` |
| L4_V2048 | `nchwc_conv2_2_B8_dose_000_028_003_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 10 | `a1145c48ce` |
| L4_V2048 | `nchwc_conv2_2_B8_dose_000_028_010_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `87f6b07535` |
| L4_V2048 | `nchwc_diag` | diagnostic | diagnostic_complete |  | 144 / 0 | 8 | `8c3b370711` |
| L4_V2048 | `nchwc_diag` | diagnostic | diagnostic_complete |  | 80 / 0 |  | `9e029cd295` |
| L4_V512 | `flat_conv1_2` | benchmark | interrupted |  |  | 601 | `9216727def` |
| L4_V512 | `flat_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 85 | `1664a8cd74` |
| L4_V512 | `flat_conv1_2_200_dose_000_050_014_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 21 | `70254a8ee0` |
| L4_V512 | `flat_conv1_2_200_dose_050_050_015_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 19 | `c3894b5e69` |
| L4_V512 | `flat_conv1_2_200_dose_100_050_016_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 24 | `874b68162a` |
| L4_V512 | `flat_conv1_2_200_dose_150_050_017_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 21 | `cc10e931af` |
| L4_V512 | `flat_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 21 | `257e66d305` |
| L4_V512 | `flat_conv2_2_100_dose_000_050_000_20261016_145642_578265` | dose | complete | 50/0/0 |  | 10 | `97362512be` |
| L4_V512 | `flat_conv2_2_100_dose_000_050_004_20261016_144740_c164b9` | dose | complete | 50/0/0 |  | 16 | `efc38a793a` |
| L4_V512 | `flat_conv2_2_100_dose_050_050_001_20261016_145642_578265` | dose | complete | 50/0/0 |  | 11 | `a2c2e3ed77` |
| L4_V512 | `flat_probe_p0_g0` | subset | complete | 0/0/0 |  | 6 | `6e1f5d068d` |
| L4_V512 | `flat_probe_p0_g71` | subset | complete | 71/0/0 |  | 33 | `cf5e4df30e` |
| L4_V512 | `flat_probe_p128_g0` | subset | complete | 128/0/0 |  | 43 | `4d98aabc2a` |
| L4_V512 | `flat_probe_p128_g0_s128_0` | subset | complete | 128/0/0 |  | 48 | `06eb0c353e` |
| L4_V512 | `flat_probe_p141_g0_s256_0` | subset | timeout_or_unfinished |  |  |  | `057bfd6999` |
| L4_V512 | `flat_probe_p1_g0` | subset | complete | 1/0/0 |  | 7 | `06eacb91a5` |
| L4_V512 | `flat_probe_p32_g0` | subset | complete | 32/0/0 |  | 17 | `cc1edc9fba` |
| L4_V512 | `flat_probe_p70_g0_s256_0` | subset | complete | 70/0/0 |  | 33 | `f9995112c5` |
| L4_V512 | `flat_probe_p71_g0_s326_0` | subset | complete | 71/0/0 |  | 34 | `9969095447` |
| L4_V512 | `flat_trace` | trace | interrupted |  |  | 56 | `6de239bbb1` |
| L4_V512 | `flat_trace_first` | trace | complete | 1/0/0 |  | 7 | `6b0623c4a1` |
| L4_V512 | `nchw_conv1_2_200` | dose_aggregate | complete | 199/0/1 |  | 77 | `2489f64671` |
| L4_V512 | `nchw_conv1_2_200_dose_000_050_018_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 19 | `fdec413d86` |
| L4_V512 | `nchw_conv1_2_200_dose_050_050_019_20261016_110110_6ceef5` | dose | complete | 49/0/1 |  | 22 | `5c6eb46020` |
| L4_V512 | `nchw_conv1_2_200_dose_100_050_020_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 19 | `e22b605bd6` |
| L4_V512 | `nchw_conv1_2_200_dose_150_050_021_20261016_110110_6ceef5` | dose | complete | 50/0/0 |  | 17 | `60474f29ae` |
| L4_V512 | `nchw_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 21 | `d249d68832` |
| L4_V512 | `nchw_conv2_2_100_dose_000_050_002_20261016_145642_578265` | dose | complete | 50/0/0 |  | 11 | `ba214a591c` |
| L4_V512 | `nchw_conv2_2_100_dose_050_050_003_20261016_145642_578265` | dose | complete | 50/0/0 |  | 10 | `277dda256d` |
| L4_V512 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 10/0/18 |  | 10 | `5b647bfefa` |
| L4_V512 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 10/0/18 |  | 10 | `a4e0bf50dd` |
| L4_V512 | `nchwc_conv1_2_B16_dose_000_028_008_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 10 | `4fba23c0c6` |
| L4_V512 | `nchwc_conv1_2_B16_dose_000_028_023_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `3ea1a11360` |
| L4_V512 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 18/0/10 |  | 11 | `225b0097e5` |
| L4_V512 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 18/0/10 |  | 11 | `c49eeb607d` |
| L4_V512 | `nchwc_conv1_2_B32_dose_000_028_009_20261016_141438_dc1114` | dose | complete | 18/0/10 |  | 11 | `01e68dced2` |
| L4_V512 | `nchwc_conv1_2_B32_dose_000_028_024_20261016_110110_6ceef5` | dose | complete | 18/0/10 |  | 11 | `c45b5ee1ad` |
| L4_V512 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 11 | `3fd40f08d9` |
| L4_V512 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 11 | `5acfb0d2d7` |
| L4_V512 | `nchwc_conv1_2_B8_dose_000_028_007_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 11 | `d4544f3aeb` |
| L4_V512 | `nchwc_conv1_2_B8_dose_000_028_022_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 11 | `d0dda671d7` |
| L4_V512 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 10/0/18 |  | 8 | `9bab0e3f80` |
| L4_V512 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 10/0/18 |  | 8 | `ecc03336b1` |
| L4_V512 | `nchwc_conv2_2_B16_dose_000_028_011_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 8 | `9c346e9f60` |
| L4_V512 | `nchwc_conv2_2_B16_dose_000_028_026_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 8 | `bcd7ddcd4d` |
| L4_V512 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 18/0/10 |  | 9 | `647f797973` |
| L4_V512 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 18/0/10 |  | 9 | `c61b9271cc` |
| L4_V512 | `nchwc_conv2_2_B32_dose_000_028_012_20261016_141438_dc1114` | dose | complete | 18/0/10 |  | 9 | `1008e8fec2` |
| L4_V512 | `nchwc_conv2_2_B32_dose_000_028_027_20261016_110110_6ceef5` | dose | complete | 18/0/10 |  | 9 | `597db44cf5` |
| L4_V512 | `nchwc_conv2_2_B64` | dose_aggregate | complete | 24/0/4 |  | 10 | `481266d473` |
| L4_V512 | `nchwc_conv2_2_B64_dose_000_028_028_20261016_110110_6ceef5` | dose | complete | 24/0/4 |  | 10 | `4dccb7237c` |
| L4_V512 | `nchwc_conv2_2_B64_dose_001_014_000_20261016_142533_0f54b7` | dose | complete | 12/0/2 |  | 8 | `d22d50be82` |
| L4_V512 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `2485422e57` |
| L4_V512 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `29b3ae69d2` |
| L4_V512 | `nchwc_conv2_2_B8_dose_000_028_010_20261016_141438_dc1114` | dose | complete | 10/0/18 |  | 10 | `419f06b5f1` |
| L4_V512 | `nchwc_conv2_2_B8_dose_000_028_025_20261016_110110_6ceef5` | dose | complete | 10/0/18 |  | 10 | `303c6c6506` |
| L4_V512 | `nchwc_diag` | diagnostic | diagnostic_complete |  | 117 / 0 | 7 | `90370600c8` |
| L4_V8192 | `flat_conv1_2_200_dose_000_003_004_20261016_122701_73cb98` | dose | complete | 3/0/0 |  | 7 | `a590f71b61` |
| L4_V8192 | `flat_conv1_2_200_dose_000_006_003_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_000_012_002_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_000_025_001_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_000_050_000_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_003_001_006_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_003_003_005_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_004_002_007_20261016_122701_73cb98` | dose | complete | 2/0/0 |  | 7 | `028cf927db` |
| L4_V8192 | `flat_conv1_2_200_dose_006_005_008_20261016_122701_73cb98` | dose | complete | 5/0/0 |  | 7 | `98d4f8505c` |
| L4_V8192 | `flat_conv1_2_200_dose_010_001_009_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_012_011_010_20261016_122701_73cb98` | dose | complete | 11/0/0 |  | 8 | `38614bcbdc` |
| L4_V8192 | `flat_conv1_2_200_dose_017_001_011_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_024_001_012_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_025_022_013_20261016_122701_73cb98` | dose | complete | 22/0/0 |  | 10 | `57a547939f` |
| L4_V8192 | `flat_conv1_2_200_dose_031_001_014_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_038_001_015_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_045_001_016_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_050_050_017_20261016_122701_73cb98` | dose | complete | 50/0/0 |  | 14 | `b1fa79ade0` |
| L4_V8192 | `flat_conv1_2_200_dose_052_001_020_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_101_050_018_20261016_122701_73cb98` | dose | complete | 50/0/0 |  | 15 | `0e69997d94` |
| L4_V8192 | `flat_conv1_2_200_dose_110_001_021_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_117_001_022_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_136_001_023_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_143_001_024_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_150_001_025_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_156_041_019_20261016_122701_73cb98` | dose | complete | 41/0/0 |  | 13 | `c81d1e2686` |
| L4_V8192 | `flat_conv1_2_200_dose_157_001_026_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_175_001_027_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv1_2_200_dose_189_001_028_20261016_122701_73cb98` | dose | timeout_or_unfinished |  |  |  | `9a1cdcdb88` |
| L4_V8192 | `flat_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 18 | `e6ce6872f5` |
| L4_V8192 | `flat_conv2_2_100_dose_000_050_018_20261016_145642_578265` | dose | complete | 50/0/0 |  | 7 | `189cf5f0f6` |
| L4_V8192 | `flat_conv2_2_100_dose_036_001_017_20261016_145642_578265` | dose | complete | 1/0/0 |  | 3 | `e4f64362e0` |
| L4_V8192 | `flat_conv2_2_100_dose_051_049_019_20261016_145642_578265` | dose | complete | 49/0/0 |  | 8 | `1da01c51f4` |
| L4_V8192 | `nchw_conv1_2_200` | dose_aggregate | complete | 200/0/0 |  | 69 | `e76c4fb953` |
| L4_V8192 | `nchw_conv1_2_200_dose_000_050_011_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 17 | `ec5582d99e` |
| L4_V8192 | `nchw_conv1_2_200_dose_050_050_012_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 21 | `467d52f5d1` |
| L4_V8192 | `nchw_conv1_2_200_dose_100_050_013_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 16 | `8775ecb618` |
| L4_V8192 | `nchw_conv1_2_200_dose_150_050_014_20261016_120313_a78f9e` | dose | complete | 50/0/0 |  | 15 | `4cf150e53a` |
| L4_V8192 | `nchw_conv2_2_100` | dose_aggregate | complete | 100/0/0 |  | 21 | `29a1d370b3` |
| L4_V8192 | `nchw_conv2_2_100_dose_000_050_020_20261016_145642_578265` | dose | complete | 50/0/0 |  | 11 | `876efdd911` |
| L4_V8192 | `nchw_conv2_2_100_dose_050_050_021_20261016_145642_578265` | dose | complete | 50/0/0 |  | 10 | `fec831550f` |
| L4_V8192 | `nchwc_conv1_2_B16` | dose_aggregate | complete | 10/0/18 |  | 10 | `40a1f420a1` |
| L4_V8192 | `nchwc_conv1_2_B16_dose_000_028_016_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 10 | `5d4ab2411d` |
| L4_V8192 | `nchwc_conv1_2_B16_dose_001_014_023_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 8 | `8894f6b0c0` |
| L4_V8192 | `nchwc_conv1_2_B32` | dose_aggregate | complete | 10/0/18 |  | 9 | `19add44c0c` |
| L4_V8192 | `nchwc_conv1_2_B32_dose_000_028_017_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 9 | `4efee13c34` |
| L4_V8192 | `nchwc_conv1_2_B32_dose_001_014_024_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 8 | `574ad682c0` |
| L4_V8192 | `nchwc_conv1_2_B8` | dose_aggregate | complete | 10/0/18 |  | 11 | `d66eab7811` |
| L4_V8192 | `nchwc_conv1_2_B8_dose_000_028_015_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 11 | `770834043b` |
| L4_V8192 | `nchwc_conv1_2_B8_dose_001_014_022_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 9 | `ed85f31937` |
| L4_V8192 | `nchwc_conv2_2_B16` | dose_aggregate | complete | 10/0/18 |  | 8 | `95b479f836` |
| L4_V8192 | `nchwc_conv2_2_B16_dose_000_028_019_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 8 | `ce7a1a9beb` |
| L4_V8192 | `nchwc_conv2_2_B16_dose_001_014_026_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `a4d84c0a1a` |
| L4_V8192 | `nchwc_conv2_2_B32` | dose_aggregate | complete | 10/0/18 |  | 8 | `022f262b53` |
| L4_V8192 | `nchwc_conv2_2_B32_dose_000_028_020_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 8 | `59cbf6fbf9` |
| L4_V8192 | `nchwc_conv2_2_B32_dose_001_014_027_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `3a2f023723` |
| L4_V8192 | `nchwc_conv2_2_B64` | dose_aggregate | complete | 10/0/18 |  | 8 | `3282694906` |
| L4_V8192 | `nchwc_conv2_2_B64_dose_000_028_021_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 8 | `92928caeb8` |
| L4_V8192 | `nchwc_conv2_2_B64_dose_001_014_028_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 6 | `9977f7dd60` |
| L4_V8192 | `nchwc_conv2_2_B8` | dose_aggregate | complete | 10/0/18 |  | 10 | `0d873e96fa` |
| L4_V8192 | `nchwc_conv2_2_B8_dose_000_028_018_20261016_120313_a78f9e` | dose | complete | 10/0/18 |  | 10 | `af0464549c` |
| L4_V8192 | `nchwc_conv2_2_B8_dose_001_014_025_20261016_142533_0f54b7` | dose | complete | 5/0/9 |  | 7 | `a6735ea428` |

Τα interrupted/timeout/incomplete δεν έχουν έγκυρη μέτρηση ολοκληρωμένου kernel suite.
Οι κωδικοί 0xAB0A0001/2/3 είναι δικοί μας δείκτες διακοπής, όχι αριθμοί αποτυχημένων kernels.

Σύνολο εξαγωγής: 324 μοναδικές ονομασμένες έξοδοι, 13598 γραμμές μετρήσεων kernels,
4338 γραμμές τελευταίων μετρήσεων. Οι ιστορικές μετρήσεις Spike παραμένουν χωριστά στο
[RESULTS.md](../../../../docs/conv/RESULTS.md) και δεν είναι κύκλοι FPGA.
