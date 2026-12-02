# dInput FPGA — τελικά αποτελέσματα N=32, 30/10/2026

## Συμπέρασμα

Ολοκληρώθηκε το ενεργό, φιλτραρισμένο πλάνο και στα έξι bitstreams του forward:
**171/171 εκτελέσεις δοκιμάστηκαν, 169 PASS, 0 αριθμητικά FAIL, 2 timeouts,
0 εκκρεμότητες**. Τα δύο timeouts αφορούν το ίδιο Flat conv1_2 m8/loads kernel
στα L2/V4096 και L4/V8192. Δεν καταγράφηκε trap flag.

Η ολοκλήρωση αφορά τον επιλεγμένο χώρο αναζήτησης με **m1 εκτός** και το
υπάρχον φίλτρο χρήσιμου VL. Η κάλυψη NCHW/NHWC στα μεγάλα VLEN παραμένει
περιορισμένη, όπως εξηγείται παρακάτω. Δεν έχει εφαρμοστεί m2 fallback.

## Τι μετρήσαμε

- Operation: convolution backward-data, **dInput**.
- Layers: **conv1_2** και **conv2_2**, batch **N=32**.
- conv1_2: C=K=32, H=W=32. conv2_2: C=K=64, H=W=16.
- Φίλτρο 3×3, stride=1, padding=1. Layouts: **Flat, NCHW, NHWC**.
- **FP32**, clock **50 MHz**, LLC **2 MiB**, ένα deterministic dataset.
- Batch-only scalar tiling και dynamic RVV strip mining στον πλήρη vector άξονα.
- Maximal εφικτό output register blocking. Το reduction unroll **Uk=1** σε όλες
  τις ενεργές περιπτώσεις: δεν σαρώθηκαν unrolls χωρίς πρόσθετα live vector groups.
- Μετά την εξαίρεση m1: **73 ενεργά kernels**, δηλαδή 70 κύρια maximal blocks
  και 3 controls batch blocking. Ενεργά LMUL: **2, 4, 8**, όπου επιτρέπει το VL filter.

Υπάρχουν 138 αποθηκευμένα single-kernel binaries. Η εξαίρεση m1 εφαρμόστηκε
στον προγραμματισμό εκτέλεσης, χωρίς διαγραφή πηγών ή binaries.

## Πρωτόκολλο εκτέλεσης και ορθότητας

Κάθε binary περιέχει **ακριβώς μία linked συνάρτηση RVV kernel**. Εκτελείται
ένας kernel κάθε φορά και γίνεται reprogram του PL πριν από κάθε δοκιμή,
ακολουθώντας το υπάρχον πρωτόκολλο αποφυγής stale cache state.

Το όριο είναι **10 δευτερόλεπτα από το release του GPIO reset**, αφού έχουν
ολοκληρωθεί reprogram, φόρτωση και έλεγχος ταυτότητας. Περιλαμβάνει startup,
αρχικοποίηση δεδομένων, kernel, checking και runtime exit/flush. Μετά το polling
γίνεται assert reset πριν από το console dump. Δεν υπάρχουν εξαιρέσεις 30/60/120s,
ομαδικές δόσεις, αυτόματη διάσπαση ομάδων ή επαναλήψεις λόγω timeout.

Οι **μετρημένοι κύκλοι καλύπτουν μόνο την κλήση του kernel**. Προετοιμασία input,
rotation/διάταξη βαρών, poisoning outputs και έλεγχος αποτελεσμάτων είναι εκτός
του timed section. Η μετατροπή χρόνου είναι:

`kernel_seconds = cycles / 50,000,000`

Η αναφορά προέρχεται από ανεξάρτητο integer scatter υπολογισμό στον host και
ελέγχεται απέναντι στον tiled scalar κώδικα. Στο FPGA συγκρίνονται όλα τα χρήσιμα
N×C×H×W outputs κάθε kernel. Οι πρόσθετες padded στήλες του Flat δεν ανήκουν
στον έλεγχο των χρήσιμων outputs. Ένα PASS τεκμηριώνει αυτή τη δοκιμή στο
συγκεκριμένο dataset· δεν αποτελεί εξαντλητική απόδειξη για κάθε πιθανό input.

Οι 138 kernel object files είναι byte-identical με εκείνα της προηγούμενης
συλλογής. Άλλαξε η οργάνωση των binaries/harness και η εκτέλεση. Τα build audits
δεν εντόπισαν double-precision instructions ή whole-vector spills. Τα hashes των
binaries επαληθεύτηκαν πριν από την εγκατάσταση και την εκτέλεση.

## Τελική κάλυψη ανά architecture

| Architecture | Προγραμματισμένες | PASS | Numeric FAIL | Timeout | Εκκρεμείς |
|---|---:|---:|---:|---:|---:|
| L4_V512 | 48 | 48 | 0 | 0 | 0 |
| L2_V256 | 73 | 73 | 0 | 0 | 0 |
| L2_V1024 | 22 | 22 | 0 | 0 | 0 |
| L4_V2048 | 11 | 11 | 0 | 0 | 0 |
| L2_V4096 | 10 | 9 | 0 | 1 | 0 |
| L4_V8192 | 7 | 6 | 0 | 1 | 0 |
| **Σύνολο** | **171** | **169** | **0** | **2** | **0** |

## Οι δύο περιπτώσεις timeout

Και οι δύο αφορούν:

- Layout/layer: **Flat conv1_2**, batch=32.
- Kernel: `c_n1c3k1_m8_ld`.
- Factors: Un=1, Uc=3, Uk=1, **LMUL=8**, πρόσβαση με vector loads.
- Architectures: **L2/V4096** και **L4/V8192**.
- Program limit: **10s**. Δεν καταγράφηκε trap flag· δεν υπάρχει ολοκληρωμένη
  μέτρηση κύκλων γι’ αυτές τις περιπτώσεις.

Το timeout δεν καταχωρείται ως αριθμητικό FAIL ή ως μηδενική επίδοση. Δεν έχει
αποδειχθεί η ακριβής αιτία, ούτε αν η έλλειψη ολοκλήρωσης συμβαίνει μέσα στον
kernel, σε μεταγενέστερο έλεγχο ή στο runtime/LLC exit flush. Η παρατήρηση
χρονικού ορίου από μόνη της δεν αποδεικνύει deadlock.

Στο forward είχαν επίσης παραμείνει μεμονωμένα Flat m8/loads timeouts στα ίδια
δύο bitstreams. Πρόκειται για κοινό παρατηρούμενο μοτίβο, όχι για απόδειξη ίδιας
ρίζας προβλήματος. Βλ. [καταγραφή forward](../../../../../tools/fpga/DOSE_RUNS.md).

Αποδεικτικά των δύο σημερινών περιπτώσεων:

- [L2_V4096 — raw output](../../../../../experiments/fpga/dinput_n32_single/runs/20261030_121347_793521/dose_0137_L2_V4096_flat_conv1_2_n32/result.txt), [metadata](../../../../../experiments/fpga/dinput_n32_single/runs/20261030_121347_793521/dose_0137_L2_V4096_flat_conv1_2_n32/metadata.json).
- [L4_V8192 — raw output](../../../../../experiments/fpga/dinput_n32_single/runs/20261030_121347_793521/dose_0147_L4_V8192_flat_conv1_2_n32/result.txt), [metadata](../../../../../experiments/fpga/dinput_n32_single/runs/20261030_121347_793521/dose_0147_L4_V8192_flat_conv1_2_n32/metadata.json).

## Τι ισχύει για τα m1

Τα m1 εξαιρέθηκαν με απόφαση του χρήστη στις 30/10/2026 λόγω των επαναλαμβανόμενων
timeouts. Πριν από την εξαίρεση, στο σημερινό single-kernel πρωτόκολλο είχαν
καταγραφεί **5 PASS και 21 timeouts m1**. Αυτά διατηρούνται ως ιστορικά/excluded
και **δεν προστίθενται** στα παραπάνω 169 PASS / 2 timeouts του ενεργού πλάνου.

Συνολικά εξαιρέθηκαν από τον ενεργό χώρο 390 kernel/architecture περιπτώσεις m1:
26 είχαν ήδη αποτέλεσμα και 364 δεν εκτελέστηκαν. Οι μη εκτελεσμένες περιπτώσεις
είναι policy skips, όχι FAIL. Το CSV διατηρεί 174 ολοκληρωμένες μετρήσεις:
169 ενεργές και 5 προηγούμενες επιτυχημένες m1. Τα timeout records είναι χωριστά.
Οι δοκιμές της 29/10 παραμένουν σε άλλο suite και δεν αναμειγνύονται εδώ.

## Γιατί λείπουν layouts στα μεγάλα VLEN

Το υπάρχον VL filter διατηρεί μεγαλύτερο LMUL όταν αυτό μπορεί να αυξήσει το
πραγματικό VL σε σχέση με το αμέσως μικρότερο LMUL. Οι vector άξονες είναι:

| Layout | conv1_2 | conv2_2 |
|---|---:|---:|
| NCHW — width | 32 | 16 |
| NHWC — output channels | 32 | 64 |
| Flat — padded spatial stream | 1088 | 288 |

Με VLEN=2048 και FP32, το m1 χωρά 64 στοιχεία. Συνεπώς ολόκληρος ο άξονας
NCHW/NHWC χωρά ήδη σε m1 και τα μεγαλύτερα LMUL αποκλείονται από το VL filter.
Με το πρόσθετο skip των m1, δεν απομένουν ενεργές περιπτώσεις αυτών των layouts
στα VLEN=2048/4096/8192. Εκεί η παρούσα συλλογή καλύπτει μόνο Flat.

Αυτό είναι περιορισμός του πλάνου επιλογής, όχι αδυναμία εκτέλεσης RVV m2.
Για πλήρη layout coverage σε όλα τα bitstreams χρειάζεται απόφαση να επιτραπεί
m2 ως fallback ακόμη και χωρίς επιπλέον VL gain. **Αυτό δεν έχει γίνει ακόμη.**

## Καλύτερη παρατηρημένη επίδοση ανά architecture / layout / layer

Οι παρακάτω νικητές αφορούν μόνο τις επιτυχημένες περιπτώσεις του επιλεγμένου
χώρου. Διαφορετικά layouts δεν καλύπτονται σε όλα τα bitstreams, επομένως ο
πίνακας δεν αρκεί για καθολικό συμπέρασμα υπεροχής ενός layout.

| Architecture | Layout / layer | Kernel | Cycles | Kernel seconds |
|---|---|---|---:|---:|
| L4_V512 | flat / conv1_2 | `c_n1c4k1_m4_sl` | 57,841,812 | 1.156836 |
| L4_V512 | flat / conv2_2 | `c_n1c4k1_m4_sl` | 67,568,259 | 1.351365 |
| L4_V512 | nchw / conv1_2 | `c_n1c4h3k1_m2_sl` | 60,564,705 | 1.211294 |
| L4_V512 | nhwc / conv1_2 | `c_n1h4w3k1_m2_db` | 60,513,230 | 1.210265 |
| L4_V512 | nhwc / conv2_2 | `c_n1h3w2k1_m4_db` | 51,517,764 | 1.030355 |
| L2_V256 | flat / conv1_2 | `c_n1c4k1_m4_sl` | 113,459,688 | 2.269194 |
| L2_V256 | flat / conv2_2 | `c_n1c4k1_m4_sl` | 127,851,884 | 2.557038 |
| L2_V256 | nchw / conv1_2 | `c_n1c4h1k1_m4_sl` | 105,250,804 | 2.105016 |
| L2_V256 | nchw / conv2_2 | `c_n1c4h3k1_m2_sl` | 128,963,113 | 2.579262 |
| L2_V256 | nhwc / conv1_2 | `c_n1h3w2k1_m4_db` | 105,882,812 | 2.117656 |
| L2_V256 | nhwc / conv2_2 | `c_n1h3w2k1_m4_db` | 102,600,707 | 2.052014 |
| L2_V1024 | flat / conv1_2 | `c_n1c4k1_m4_sl` | 90,660,492 | 1.813210 |
| L2_V1024 | flat / conv2_2 | `c_n1c4k1_m4_sl` | 98,754,072 | 1.975081 |
| L2_V1024 | nhwc / conv2_2 | `c_n1h3w4k1_m2_db` | 81,172,343 | 1.623447 |
| L4_V2048 | flat / conv1_2 | `c_n1c4k1_m4_sl` | 46,610,019 | 0.932200 |
| L4_V2048 | flat / conv2_2 | `c_n1c4k1_m4_sl` | 54,039,579 | 1.080792 |
| L2_V4096 | flat / conv1_2 | `c_n1c4k1_m4_sl` | 87,355,446 | 1.747109 |
| L2_V4096 | flat / conv2_2 | `c_n1c4k1_m4_sl` | 91,997,315 | 1.839946 |
| L4_V8192 | flat / conv1_2 | `c_n1c4k1_m4_sl` | 44,772,751 | 0.895455 |
| L4_V8192 | flat / conv2_2 | `c_n1c12k1_m2_sl` | 47,431,033 | 0.948621 |

## Αρχεία και αναπαραγωγιμότητα

- [Αναλυτική αναφορά](../../../../../experiments/fpga/dinput_n32_single/RESULTS.md).
- [Όλες οι ολοκληρωμένες μετρήσεις, CSV](../../../../../results/conv/fpga/dinput_n32_single/measurements.csv).
- [Τελική κάλυψη και timeout records](../../../../../experiments/fpga/dinput_n32_single/coverage.json).
- [Πλήρης αρχική επιλογή kernels](../../../../../experiments/fpga/dinput_n32_single/selection.json).
- [Execution policy — skip m1](../../../../../experiments/fpga/dinput_n32_single/execution_policy.json).
- [Έλεγχος binaries / ταυτότητας object files](../../../../../experiments/fpga/dinput_n32_single/package_audit.json).
- [Έλεγχος scheduling χωρίς m1](../../../../../experiments/fpga/dinput_n32_single/skip_m1_checks.json).
- [Τρέχουσα μεθοδολογία unroll search](UNROLL_SEARCH_POLICY.md).

Η τελική συνέχεια ολοκληρώθηκε στις **30/10/2026, 13:39:17 ώρα Ελλάδας**.
Η συνέχιση 12:13:47–13:39:17 επαναχρησιμοποίησε τις 21 ήδη επιτυχημένες non-m1
μετρήσεις· δεν είναι ο συνολικός χρόνος όλων των 171 δοκιμών. Τα raw outputs και
metadata διατηρούνται στους φακέλους `fpga/dinput_n32_single/runs/`.
