> **Σημείωση 2026-12-02:** το περιεχόμενο ισχύει, αλλά οι διαδρομές άλλαξαν με την αναδιοργάνωση (δες [README](../../README.md) και `.restructure/moves_20261202.tsv`).

# Δίκαιες μετρήσεις convolution kernels σε Ara / Cheshire / FPGA

Ημερομηνία: **2026-11-14**.

Αυτό το αρχείο περιγράφει το ισχύον πρωτόκολλο, τα πειράματα που οδήγησαν στην επιλογή του και τα όρια των συμπερασμάτων μας. Η σύνταξή του βασίστηκε σε ανάγνωση κώδικα, manifests και καταγεγραμμένων FPGA logs. **Δεν έγιναν νέες εκτελέσεις στο FPGA για τη σύνταξη της αναφοράς.**

Η βασική απόφαση είναι: **ένας υποψήφιος kernel ανά executable, με κανονικό reset/load πριν από κάθε εκτέλεση και διατήρηση του ίδιου PL μεταξύ επιτυχημένων runs του ίδιου bitstream**. Στο μετρούμενο total περιλαμβάνουμε την προετοιμασία που απαιτεί το layer και την παραγωγή της τελικής εξόδου. Τα παλιά αποτελέσματα διατηρούνται με το αρχικό τους πρωτόκολλο και προέλευση.

## 1. Τι εννοούμε «δίκαιη σύγκριση»

Για να συγκρίνουμε δύο υλοποιήσεις, πρέπει να υπολογίζουν την ίδια πράξη, με ίδιες διαστάσεις, ίδιο batch, ίδια δεδομένα, ίδια αριθμητική ακρίβεια και ίδια όρια χρόνου, στην ίδια αρχιτεκτονική. Οι διαφορές που απαιτεί η ίδια η υλοποίηση, όπως packing ή compaction, χρεώνονται στην υλοποίηση που τις χρειάζεται.

| Παράμετρος | Ισχύουσα πολιτική |
|---|---|
| Ομαδοποίηση | Ένας υποψήφιος kernel ανά executable, ένα total του logical batch ανά κανονικό single run |
| PL | Παραμένει ίδιο μεταξύ runs του ίδιου bitstream· programming όταν αλλάζει bitstream ή απαιτείται recovery |
| Reset/load | Πριν από κάθε executable, ακόμη και όταν δεν αλλάζει το PL |
| Runtime | Διατηρούνται τα υπάρχοντα startup/exit LLC flush και startup `fence.i` |
| Είσοδοι | Κοινό deterministic dataset για τους συγκρινόμενους kernels |
| Μετρούμενο κόστος | Padding + απαιτούμενο packing/rotation + kernel + παραγωγή dense/native output |
| Εκτός χρόνου | Dataset initialization, poison, reference validation, loading, logging, startup/exit του executable |
| Ορθότητα | Έλεγχος όλων των outputs της συγκεκριμένης εκτέλεσης |
| Timeout τρέχουσας single σάρωσης | 8 s για ολόκληρο executable· μετά από timeout fresh PL και ακριβώς ένα retry με το ίδιο όριο |
| Παλιές θέσεις 2–3–4 | Όλες επαναμετρώνται σε ξεχωριστά executables, σύμφωνα με τη νεότερη οδηγία του χρήστη |

Αυτές είναι οι απαιτήσεις του πρωτοκόλλου. Δεν σημαίνουν ότι έχει ήδη ολοκληρωθεί η μέτρηση όλων των layers, passes ή layouts με αυτό το πρωτόκολλο.

## 2. Μονάδα σύγκρισης και όρια του layer

Η ταυτότητα ενός run περιλαμβάνει τουλάχιστον:

```text
model / layer / pass / layout / shape / batch / dtype
+ bitstream / LMUL / tile sizes / unroll factors / pipeline variant
+ source hash / driver hash / runtime / compiler flags / binary hash
+ dataset / timing scope / PL-reset-load policy
```

Τα `conv1_1`, `conv1_2`, `conv2_1`, `conv2_2` έχουν διαφορετικό υπολογιστικό έργο:

| Layer | N | C | K | H = W | Kernel / stride / padding |
|---|---:|---:|---:|---:|---|
| conv1_1 | 32 | 3 | 32 | 32 | 3×3 / 1 / 1 |
| conv1_2 | 32 | 32 | 32 | 32 | 3×3 / 1 / 1 |
| conv2_1 | 32 | 32 | 64 | 16 | 3×3 / 1 / 1 |
| conv2_2 | 32 | 64 | 64 | 16 | 3×3 / 1 / 1 |

Οι σκέτοι κύκλοι διαφορετικών layers δεν απομονώνουν το όφελος του tiling ή του unroll. Για σχετικό speedup χρησιμοποιούμε baseline του ίδιου layer/pass/shape και το ίδιο timing scope. Αν παρουσιάζουμε και throughput, δηλώνουμε τον ορισμό του έργου, ιδιαίτερα όταν υπάρχει overcomputation ή padding.

Τα τέσσερα bitstreams της συγκεκριμένης μελέτης είναι **L4_V512, L2_V1024, L4_V2048, L2_V4096**. Δεν περιλαμβάνονται V256/V8192. Το ίδιο source σε δύο διαφορετικά bitstreams αντιστοιχεί σε δύο διαφορετικά πειράματα.

Καταγράφουμε την πραγματική αρχιτεκτονική και την προέλευση του φορτωμένου bitstream. Ένα label όπως `L4_V2048` δεν περιγράφει μόνο του όλες τις παραμέτρους hardware, ούτε αποδεικνύει την LLC capacity. Το cache budget του μοντέλου TileMind καταγράφεται ξεχωριστά από την πραγματική χωρητικότητα του bitstream. Οι εκτιμήσεις κίνησης DRAM του μοντέλου δεν είναι μετρήσεις hardware.

Η είσοδος κάθε layer θεωρείται ήδη στο layout που αξιολογούμε. **Δεν χρεώνουμε μετατροπή layout από προηγούμενο layer**. Επίσης δεν περιλαμβάνονται ReLU ή pooling. Επομένως τα αποτελέσματα είναι μετρήσεις των συγκεκριμένων ορίων layer, όχι συνολικού δικτύου.

## 3. Τι ακριβώς περιλαμβάνει το total

Το κοινό διάστημα του [driver generator](../../conv/minivggnet/_shared/measurement_suite/driver.py) είναι:

```c
uint64_t begin = cycles();
prepare();
run_case();
dense_output();
uint64_t elapsed = cycles() - begin;
```

Η `cycles()` χρησιμοποιεί `fence` πριν από το `csrr cycle`, με compiler memory clobber. Η τελική ανάγνωση γίνεται μετά το fence. Η διαδικασία δεν είναι cache flush και δεν προσπαθεί να παράγει cold-cache κατάσταση. Χρησιμοποιούμε την ίδια μέθοδο χρονισμού και στις δύο πλευρές κάθε σύγκρισης.

Στον επαληθευμένο FLAT forward wrapper το `compact_output()` καλείται μέσα στο `run_case()`. Στον κοινό driver καλείται μέσω `dense_output()`. **Και στις δύο περιπτώσεις το compaction βρίσκεται μέσα στο total**· δεν αρκεί να κοιτάμε μόνο το όνομα της συνάρτησης που καλείται ανάμεσα στους timers.

| Pass | Είσοδοι πριν από το timed interval | Εργασία μέσα στο total | Τελική έξοδος |
|---|---|---|---|
| Forward | Dense activations, native forward weights, bias | Zero/padding, convolution, FLAT compaction όπου απαιτείται | Dense Y |
| dInput | Dense dO και αρχικά forward weights | Zero/padding, rotation 180° και transpose καναλιών μία φορά ανά batch, convolution, FLAT compaction όπου απαιτείται | Dense dX |
| dWeights | Dense activations και dO | Zero/padding, απαιτούμενο packing/guard zeroing, kernel και τυχόν combine | Native-layout dW |

Το zero/seed των accumulators ή της εξόδου που χρειάζεται ο αλγόριθμος πρέπει να εκτελείται μέσα στο timed interval, συνήθως μέσα στον kernel. Το poison που χρησιμοποιεί το validation δεν υποκαθιστά την απαιτούμενη αρχικοποίηση του αλγορίθμου.

### 3.1 Padding

Η δημιουργία του padded input χρεώνεται: περιλαμβάνει μηδενισμό της padded αποθήκευσης και αντιγραφή των dense δεδομένων στη σωστή θέση. Δεν συγκρίνουμε έναν kernel που λαμβάνει δωρεάν ήδη padded δεδομένα με άλλον που χρεώνεται την παραγωγή τους.

Οι διαφορετικές διατάξεις επιτρέπεται να απαιτούν διαφορετικές αντιγραφές και διαφορετικό αριθμό κλήσεων helper. Αυτό είναι μέρος του κόστους της διαθέσιμης υλοποίησης. Κοινό πρωτόκολλο δεν σημαίνει ότι προσθέτουμε τεχνητές αντιγραφές στο layout που δεν τις χρειάζεται.

### 3.2 dInput: rotation και transpose

Αφετηρία είναι τα **αρχικά forward weights**. Η προετοιμασία των backward weights γίνεται μέσα στο total, μία φορά για ολόκληρο το logical batch32. Δεν τη χρεώνουμε ανά εικόνα και δεν τη μεταφέρουμε δωρεάν πριν από το χρονόμετρο.

Ο κοινός driver συγχωνεύει rotation και αλλαγή της θέσης των καναλιών στην ίδια αντιγραφή. Δεν προσθέτουμε δεύτερο transpose όταν η πρώτη αντιγραφή έχει ήδη παράγει τη διάταξη που απαιτεί ο kernel.

**Ιστορική διαφορά που χρειάζεται προσοχή:** ο παλιός [flat_correction/driver.c](../../conv/flat_correction/driver.c) μπορεί να αρχικοποιεί ήδη rotated/backward weights μέσα στο `initialize()`, εκτός του timer. Η ύπαρξη rotation στη μαθηματική αναφορά δεν αποδεικνύει ότι χρεώθηκε στο total. Ένα τέτοιο παλιό dInput timing δεν παρουσιάζεται ως total με rotation μέσα χωρίς νέο έλεγχο του driver ή επαναμέτρηση. Ο [νέος κοινός generator](../../conv/minivggnet/_shared/measurement_suite/driver.py) βάζει ρητά αυτή την προετοιμασία μέσα στο `prepare()`.

### 3.3 FLAT forward/dInput: τελική dense έξοδος

Ο FLAT υπολογισμός παράγει stream με κενά μεταξύ των χρήσιμων σειρών. Η παραγωγή της τελικής dense εξόδου είναι απαραίτητο μέρος του layer και χρεώνεται. Η τρέχουσα διαδρομή χρησιμοποιεί **separate vectorized compaction**, με vector row loads/stores προς ξεχωριστό dense buffer.

Η πρόσθετη μνήμη του stream και του dense output ανήκει στην απαίτηση μνήμης αυτής της υλοποίησης και καταγράφεται. Δεν εξαφανίζεται επειδή το compaction είναι γρήγορο. Αντίστοιχα, το overcomputation του FLAT παραμένει μέσα στον χρόνο του kernel.

Τα NCHW/NHWC παράγουν απευθείας dense έξοδο στα αντίστοιχα native layouts και δεν χρεώνονται FLAT compaction. Εξακολουθούν να χρεώνονται το δικό τους απαιτούμενο padding. Το επιπλέον αντίγραφο εξόδου του ιστορικού N1 adapter είναι ξεχωριστή περίπτωση και περιλαμβάνεται στο δικό του total.

Οι πειραματικές split-store εκδοχές έχουν ξεχωριστό ιστορικό αριθμητικών προβλημάτων/timeouts. Δεν αναμειγνύονται με τη διαδρομή separate ούτε παρουσιάζονται ως ισοδύναμη αντικατάσταση χωρίς δικό τους PASS. Δείτε και την [αναφορά του FLAT split bug](FLAT_SPLIT_NP2_BUG.md).

### 3.4 dWeights

Στο FLAT απαιτείται packing του dense dO σε stream με μηδενικές guard στήλες. Αυτό χρεώνεται μέσα στο total. Στα NCHW/NHWC ο κοινός driver χρησιμοποιεί απευθείας το αντίστοιχο native dO buffer και δεν προσθέτει περιττό αντίγραφο. Η τελική dW έχει native weight layout· δεν χρειάζεται FLAT output compaction.

Για im2col/GEMM υλοποίηση χρεώνονται im2col/packing, GEMM και combine, εφόσον απαιτούνται. Δεν συγκρίνουμε μόνο το GEMM με ολόκληρο direct dWeights.

Στα [παλιά baselines](../../conv/tilemind_prepared_20261113_baselines/README.md), τρία profiles χρησιμοποιούν προηγούμενο PASS `im2col_gemm_e32`, επειδή δεν βρέθηκε direct PASS: conv1_2/NCHW/L4_V2048, conv2_2/NCHW/L2_V1024 και conv2_2/NCHW/L2_V4096. Διατηρούν διακριτή ένδειξη implementation και το κόστος packing/combine περιλαμβάνεται στο total.

### 3.5 Παλιοί forward kernels N1 και logical batch32

Ο παλιός N1 kernel καλείται **32 πραγματικές φορές**. Το staging, padding και η εξαγωγή της εξόδου κάθε εικόνας χρεώνονται μέσα στο ένα total του batch32. Δεν υπολογίζουμε το total ως 32 επί έναν ιστορικό N1 χρόνο.

Αυτό επιτρέπει σύγκριση του συνολικού κόστους των διαθέσιμων υλοποιήσεων. Δεν απομονώνει το όφελος του cache tiling, επειδή αλλάζουν και η οργάνωση του batch, οι μεταφορές και οι δυνατότητες επαναχρησιμοποίησης.

## 4. Layouts και πραγματικά buffers

| Layout | Dense activations/output | Forward weights και dW | Prepared dInput weights, με αρχικούς δείκτες C/K |
|---|---|---|---|
| NCHW | NCHW | KCRS | CKRS, με rotation 180° |
| FLAT | Dense NCHW στα όρια του layer· flattened padded stream εσωτερικά | KCRS | CKRS, με rotation 180° |
| NHWC | NHWC | RSCK | RSKC, με rotation 180° |

Στο NHWC συγκεκριμένα:

```text
Wback[r][s][k_orig][c_orig] = Wfwd[2-r][2-s][c_orig][k_orig]
```

Οι παλιοί NHWC forward winners που προέρχονται από full-block NCHWc, με block=C=K, έχουν φυσική διάταξη συμβατή μετά την αφαίρεση των singleton διαστάσεων. Αυτό δεν ισχύει αυτόματα για κάθε NCHWc blocking.

Για κάθε executable ελέγχουμε τις πραγματικές δηλώσεις buffers, το μέγεθός τους, το output alias και τα memory symbols του ELF. Ενδεικτικά, FLAT forward/dInput γράφουν στο stream `B` πριν από compaction, ενώ dWeights γράφει στη native έξοδο `D` στον κοινό driver. Λανθασμένο alias δεν διορθώνεται από ένα σωστό όνομα φακέλου.

## 5. Dataset initialization και cache κατάσταση

Το τρέχον dataset χρησιμοποιεί:

```text
activations / dO = (n*3 + c*5 + y*7 + x*2 + dataset*3) % 11 - 5
forward weights = (k*3 + c*5 + r*7 + s*11 + dataset) % 13 - 6
forward bias    = k % 3 - 1
```

Στις συγκεκριμένες κανονικές μετρήσεις χρησιμοποιείται dataset0. Οι ακριβείς τύποι και η σειρά δεικτών ελέγχονται στον driver του κάθε contract. Ιστορικά tests με δύο datasets διατηρούν την ένδειξη αυτή και δεν μετονομάζονται σε single-dataset tests.

Πριν από τη μετρούμενη κλήση ξαναρχικοποιούνται τα αρχικά δεδομένα και γίνεται poison στους buffers που ελέγχονται για πλήρη εγγραφή. Αυτές οι ενέργειες βρίσκονται εκτός total, αλλά **επηρεάζουν την αρχική cache κατάσταση**. Το γεγονός ότι δεν χρεώνονται δεν σημαίνει ότι είναι αόρατες στο hardware.

Στο παλιό repeat4 executable επαναχρησιμοποιούνταν οι ίδιες διευθύνσεις και τιμές σε κάθε θέση. Η επανεγγραφή ενός buffer δεν είναι cache invalidation. Ακόμη και διαφορετικές τιμές στις ίδιες διευθύνσεις δεν θα εγγυώνταν διαφορετική ή άδεια cache.

Ορίζουμε συνεπώς την αρχική κατάσταση μέσω του **συγκεκριμένου reset/load/runtime/initialization pipeline**. Δεν ισχυριζόμαστε ότι ο μετρούμενος kernel ξεκινά με απολύτως cold LLC ή ότι γνωρίζουμε ποια cache lines είναι resident όταν αρχίζει ο timer.

## 6. Fresh PL, reset/load και runtime flush είναι διαφορετικές ενέργειες

| Ενέργεια | Ρόλος στο πρωτόκολλο |
|---|---|
| Fresh PL / FPGA programming | Φόρτωση bitstream και επανεκκίνηση της PL διαμόρφωσης |
| Κανονικό reset/load | Εκκίνηση νέου bare-metal executable από την τυπική διαδρομή, με επαληθευμένη φόρτωση |
| Startup runtime | Περιλαμβάνει `fence.i` και LLC flush πριν από το main στο συγκεκριμένο runtime |
| Exit runtime | Περιλαμβάνει LLC flush ώστε αποτελέσματα/console/return code να φτάσουν στη DDR |
| `fence` στους timers | Μέρος της κοινής μεθόδου χρονισμού· δεν αδειάζει την cache |

Τα startup/exit flush έχουν επαληθευτεί στην [assembly του single-call FPGA executable](../../conv/cache_order_probe_20261113/dweights/separate_binaries/build/fpga/startup_and_exit.disasm.txt). Η αλλαγή σε ένα kernel ανά executable διατηρεί αυτό το runtime.

Η φράση **«ίδιο PL χωρίς reprogram» δεν σημαίνει «χωρίς reset ή χωρίς LLC flush»**. Τα flush εκτελούνται ανά executable. Δεν εκτελούνταν ανά kernel μεταξύ των τεσσάρων κλήσεων του παλιού repeat4 binary. Αυτή είναι πραγματική διαφορά των δύο pipelines, χωρίς να έχουμε απομονώσει ότι εξηγεί από μόνη της τη διαφορά χρόνου.

Δεν έχουμε υιοθετήσει αμέτρητη κλήση convolution ως warm-up. Είχε προταθεί ως εναλλακτικό πείραμα, αλλά η απόφαση ήταν ξεχωριστά executables. Η προσθήκη warm-up θα όριζε διαφορετικό πρωτόκολλο και θα έπρεπε να δηλωθεί.

## 7. Πειραματική τεκμηρίωση της αλλαγής πρωτοκόλλου

### 7.1 Ίδιος kernel τέσσερις φορές στο ίδιο executable

Τα probes έγιναν για conv1_1 FLAT, N32, L4_V2048. Κάθε probe είχε μία kernel definition, ίδια διεύθυνση κώδικα και κοινούς buffers. Μεταξύ κλήσεων επαναλαμβάνονταν initialization, poison και η ίδια timed προετοιμασία. Έγινε fresh PL πριν από κάθε πλήρες repeat4 executable.

| Θέση | Forward cycles | dInput cycles | dWeights cycles, αρχικό run |
|---:|---:|---:|---:|
| 1 | 12.881.222 | 19.239.691 | 15.876.102 |
| 2 | 12.879.319 | 19.230.468 | 16.023.617 |
| 3 | 12.874.057 | 19.222.679 | 16.018.269 |
| 4 | 12.893.942 | 19.216.761 | 16.020.704 |

Forward: spread 0,154%, μέσος θέσεων 2–4 κατά 0,009% μεγαλύτερος από την πρώτη. dInput: spread 0,119%, μέσος επόμενων κατά 0,085% μικρότερος. dWeights: μέσος επόμενων κατά 0,912% μεγαλύτερος.

Στο dWeights η πρώτη κλήση ήταν ξανά ταχύτερη σε τρεις πρόσθετες εκτελέσεις:

| Πλήρες repeat4 run | Μέσος θέσεων 2–4 έναντι πρώτης |
|---|---:|
| Αρχικό | +0,912% |
| Επανάληψη 1 | +0,951% |
| Επανάληψη 2 | +0,885% |
| Επανάληψη 3 | +0,881% |

Πηγές: [forward log](../../conv/cache_order_probe_20261113/board_run/result.txt), [dInput log](../../conv/cache_order_probe_20261113/dinput/board_run/result.txt), [dWeights αναφορά με όλους τους κύκλους](../../conv/cache_order_probe_20261113/dweights/FPGA_RESULTS.md).

Αυτό στηρίζει επαναλήψιμη επίδραση της θέσης/ιστορίας στη συγκεκριμένη dWeights ακολουθία. Δεν αποδεικνύει αιτία αποκλειστικά στην LLC, ούτε σταθερή διόρθωση 0,9% για κάθε kernel. Η μικρή διαφορά στα άλλα δύο probes δεν εγγυάται απουσία αντίστοιχου φαινομένου σε κάθε άλλο unroll/layout/bitstream.

### 7.2 Τέσσερα ξεχωριστά single-call binaries στο ίδιο PL

Για ισχυρότερο έλεγχο κρατήθηκε το ίδιο executable και άλλαξε μόνο η λέξη δεδομένων `kernel_count` από 4 σε 1: ένα byte στη διεύθυνση `0x40004ec0`, χωρίς compilation ή relinking. Όλες οι άλλες εντολές, διευθύνσεις και δεδομένα του raw image παρέμειναν ίδια. Δημιουργήθηκαν τέσσερα byte-identical αντίγραφα.

Κοινό SHA256:

```text
b87d14aa8bb858f923ddbcef1f504ea20d802bb3fcdbfa44190468f5566eba17
```

| Ξεχωριστό executable | Cycles | Αποτέλεσμα |
|---:|---:|---|
| 01 | 15.881.400 | PASS |
| 02 | 15.863.713 | PASS |
| 03 | 15.879.129 | PASS |
| 04 | 15.878.366 | PASS |

Δεν έγινε reprogram πριν ή μεταξύ αυτών των τεσσάρων runs. Έγιναν κανονικό reset/load, verification και startup/exit του runtime. Κάθε run έλεγξε και τα 864 dW outputs, με `bad=0`, χωρίς καταγεγραμμένο timeout ή trap. Οι χρόνοι παρέμειναν κοντά στην ταχύτερη πρώτη κλήση του repeat4.

Πηγές: [FPGA αποτελέσματα](../../conv/cache_order_probe_20261113/dweights/separate_binaries/FPGA_RESULTS.md), [byte-change manifest](../../conv/cache_order_probe_20261113/dweights/separate_binaries/manifest.json), [offline preparer](../../conv/cache_order_probe_20261113/dweights/separate_binaries/prepare.py).

Η αλλαγή της λέξης δεδομένων έγινε μόνο για το συγκεκριμένο ελεγχόμενο πείραμα. Η γενική παραγωγή single-kernel binaries μπορεί να γίνει κανονικά από το wrapper με `kernel_count=1`. Δεν υποσχόμαστε ότι ένα καινούργιο link κρατά όλες τις διευθύνσεις του παλιού group binary· καταγράφουμε νέο binary hash και memory map.

### 7.3 Επαναλήψεις χωρίς fresh PL

Το τοπικό [stress status](../../conv/cache_order_probe_20261113/dweights/separate_binaries/stress_100/status.json) καταγράφει **28 ολοκληρωμένα runs, 28 PASS**, με το ίδιο binary hash, χωρίς fresh PL. Ελέγχθηκαν και τα 28 αντίστοιχα raw logs: ένα πλήρες αριθμητικό PASS864 outputs ανά run και trap flag0.

Το εύρος ήταν **15.857.348–15.885.075 κύκλοι**, δηλαδή `(max−min)/min = 0,174853%`. Το directory ονομάζεται `stress_100`, αλλά η τελική φάση είναι `stopped_by_request`: **δεν έχουν καταγραφεί 100 ολοκληρωμένες επαναλήψεις**.

Αυτό τεκμηριώνει σταθερότητα του συγκεκριμένου dWeights probe στην εξετασμένη κατάσταση. Δεν είναι καθολική απόδειξη ότι όλοι οι kernels ή όλα τα bitstreams δεν θα εμφανίσουν timeout.

### 7.4 Τι αποφασίστηκε

Επιλέχθηκε ένας kernel ανά executable. Δεν εφαρμόζεται εκ των υστέρων αφαίρεση/πρόσθεση 0,9% στους παλιούς χρόνους. Δεν ταυτοποιούμε το εύρος 0,175% ως «cache noise»: η αιτία της μικρής διακύμανσης δεν απομονώθηκε.

## 8. Διαδικασία ενός κανονικού run

1. Επιλογή συγκεκριμένου kernel/bitstream από το αμετάβλητο plan και έλεγχος source hash.
2. Παραγωγή executable με έναν kernel και το σωστό driver/memory contract. Καταγραφή compiler, flags, runtime, linker, binary hash και μεγέθους.
3. Επιβεβαίωση της φορτωμένης αρχιτεκτονικής. Programming όταν αλλάζει bitstream ή απαιτείται recovery· χωρίς προληπτικό reprogram σε κάθε επιτυχημένο run του ίδιου bitstream.
4. Κανονικό reset και φόρτωση στο προβλεπόμενο DDR window. Verification της μεταφοράς και ολόκληρης της φορτωμένης εικόνας πριν από release του reset.
5. Καθαρισμός mailbox/sentinel/trap flag σύμφωνα με το υπάρχον prep, ώστε να μη διαβάζονται παλιά αποτελέσματα.
6. Εκκίνηση executable. Runtime startup/flush, αρχικοποίηση dataset και poison πριν από το timed interval.
7. Μία μετρούμενη εκτέλεση με το συμφωνημένο total.
8. Validation όλων των outputs και καταγραφή `RESULT`, `CHECK`, exit status και trap flag.
9. Διατήρηση raw log και metadata, ανεξάρτητα από το αν το αποτέλεσμα ήταν καλό ή κακό.

Οι υφιστάμενοι runners χρησιμοποιούν κοινό [FPGA_CONTROLLER.lock](../../results/conv/fpga/logs/FPGA_CONTROLLER.lock). Οι board ενέργειες γίνονται σειριακά με έναν χειριστή/controller. Η παράλληλη μεταγλώττιση στον coroni δεν σημαίνει παράλληλα resets ή loads στο ίδιο board.

Δεν αρκεί ο έλεγχος πρώτης/τελευταίας λέξης του image για το συγκεκριμένο αυστηρό πρωτόκολλο: οι πρόσφατοι runners κάνουν πλήρες DDR image MD5 verification. Το binary SHA256 του host χρησιμοποιείται για ταυτοποίηση του artifact. Αν αποτύχει η μεταφορά/επαλήθευση, δεν καταγράφεται χρόνος kernel ως έγκυρη μέτρηση.

Σε κάποια runs το `vlenb` δεν είναι αξιόπιστη πηγή ταυτοποίησης. Η προέλευση της αρχιτεκτονικής στηρίζεται και στο programming log/bitstream hash και στην ακολουθία διατήρησης του ίδιου PL, όχι μόνο σε μία ένδειξη του banner.

## 9. Compiler, runtime και αριθμητικός έλεγχος

Για συγκρίσιμα FPGA builds διατηρούμε την ίδια οικογένεια flags:

```text
-O3 -fno-fast-math -ffp-contract=off
-march=rv64imafc_zve64f -mabi=lp64
-fno-vectorize -fno-slp-vectorize
```

Τα πλήρη flags βρίσκονται στους builders/manifests, μαζί με τα υπόλοιπα ISA, linker και resource options. Η απενεργοποίηση του compiler auto-vectorization δεν αφαιρεί τις ρητές RVV εντολές των kernels/helpers. Ο κώδικας παραμένει vectorized μέσω αυτών.

Στην αρχική offline προετοιμασία ο compiler είχε SHA256:

```text
f17666f0af4503d08c1426bf2f368b3f53a696d04e2524f1792f102fc91b5e03
```

Αυτός ο αριθμός περιγράφει το συγκεκριμένο build snapshot. Δεν υποθέτουμε ότι κάθε μελλοντικό τοπικό/compiler build είναι το ίδιο χωρίς έλεγχο.

Υπάρχουν τρία διαφορετικά επίπεδα τεκμηρίωσης:

| Επίπεδο | Τι αποδεικνύει | Τι δεν αποδεικνύει |
|---|---|---|
| Native reference / host check | Έλεγχο scalar μαθηματικής πράξης και, όπου εφαρμόζεται, της host προσομοίωσης του generated kernel | Δεν εκτελεί τις πραγματικές RVV εντολές στο FPGA |
| Spike check | Αριθμητική λειτουργία των RVV εντολών στο συγκεκριμένο simulator executable/VLEN | Δεν αποδεικνύει λειτουργία ή χρόνο στο Ara FPGA |
| FPGA PASS | Ολοκλήρωση και αριθμητική ορθότητα του συγκεκριμένου loaded binary στο συγκεκριμένο run | Δεν αποδεικνύει καθολική ορθότητα όλων των kernels ή εξάλειψη διακύμανσης |

Τα host/Spike checks δεν αποδεικνύουν FPGA ορθότητα ή χρόνο. Τα Spike binaries χρησιμοποιούν διαφορετικό ABI/runtime (`lp64d`, άλλο ISA profile) από τα FPGA binaries. Οι κύκλοι Spike δεν χρησιμοποιούνται ως μέτρηση απόδοσης του Ara στο FPGA.

Ο πίνακας δεν υποκαθιστά τα όρια κάθε ελέγχου: δεν ελέγχθηκε αριθμητικά κάθε generated kernel εκτός FPGA. Η αρχική νέα suite είχε 18 ανεξάρτητα references,72 host και 72 Spike δειγματοληπτικές εκτελέσεις· τα παλιά baselines είχαν 72 Spike εκτελέσεις. Το ότι έγιναν compile/link όλα τα artifacts δεν μετατρέπεται σε καθολικό numerical PASS.

Η τρέχουσα ακριβής σύγκριση outputs είναι κατάλληλη για το συγκεκριμένο ακέραιο dataset και τις πράξεις του. Δεν αποτελεί γενικό ισχυρισμό bitwise ισοδυναμίας για κάθε floating-point dataset, αλλαγή reduction order ή compiler. Αν αλλάξουν δεδομένα/αριθμητική πολιτική, ορίζουμε αντίστοιχο reference και κοινή tolerance όπου χρειάζεται.

## 10. Επιλογή kernels, LMUL και διπλότυπα

Ακολουθούμε τους καταγεγραμμένους [κανόνες εκτέλεσης του pool](../../experiments/tilemind/minivgg_double_buffer_20261112/RUN_RULES.md):

- m1 παραμένει επιλέξιμο. Μεγαλύτερο LMUL παραλείπεται αν το μισό του καλύπτει ήδη ολόκληρο τον σχετικό vector άξονα. Η τελευταία μερική ουρά δεν χρησιμοποιείται ως λόγος αποκλεισμού.
- VLEN-dependent kernel εκτελείται μόνο στο συμβατό VLEN. Ένας αποδεδειγμένα agnostic kernel μπορεί να εκτελεστεί στα αντίστοιχα bitstreams χωρίς αντίγραφα του ίδιου source για το καθένα.
- Δεν εφαρμόζεται κανόνας παράλειψης μεγαλύτερου VLEN επειδή ένα μικρότερο VLEN στα ίδια lanes είχε χαμηλή χρήση. Η σχετική οδηγία αφορούσε LMUL.
- Δεν απαιτούνται 75% κάλυψη ή 28–32 χρησιμοποιούμενοι vector registers. Το όριο 32 physical vector registers παραμένει όριο ορθότητας.
- Δεν αλλάζουμε cache tiles για να διευκολύνουμε unroll. Στην τρέχουσα σάρωση τρέχουμε τους υπάρχοντες επιλέξιμους υποψηφίους, χωρίς νέο πρόσθετο ceil/pass-count φίλτρο.
- Scalar spills δεν αποκλείουν αυτόματα kernel. Αρχικός και spill-reduced υποψήφιος συγκρίνονται στο FPGA, ακόμη και αν ο δεύτερος δεν είναι maximal block.

Κανονική ταυτότητα για αποφυγή διπλομετρήσεων: ίδιο case, bitstream, υλοποίηση και source/object fingerprint. Ίδιος κώδικας σε διαφορετική αρχιτεκτονική είναι άλλο run. Οι σκόπιμες επαναλήψεις των diagnostic probes ή η επαναμέτρηση παλιάς θέσης δεν προσμετρώνται ως νέες διαφορετικές υλοποιήσεις.

Οι κανόνες παραγωγής των unrolls και η αξιολόγηση απόδοσης είναι διαφορετικά στάδια. Ένα μεγαλύτερο register block ή λιγότερα static spills δεν αποδεικνύουν χαμηλότερο total. Η τελική επιλογή βασίζεται σε έγκυρους, συγκρίσιμους FPGA χρόνους.

## 11. Timeout, trap, numerical FAIL και retries

Η τρέχουσα [single-sweep timeout policy](../../conv/flat_correction/single_sweep/TIMEOUT_POLICY.md) ορίζει **8 s ανά ολόκληρο executable attempt**. Μετά από timeout γίνεται fresh PL και **ακριβώς ένα retry**, πάλι με 8 s. Επίμονη αποτυχία καταγράφεται και η σάρωση συνεχίζει. Runs που ήταν ήδη σε polling όταν άλλαξε η πολιτική μπορεί να έχουν τελειώσει με το προηγούμενο όριο· κρατάμε το πραγματικό όριο του κάθε attempt.

Τα παλιά probes είχαν 20 s και άλλες παλιές διαγνωστικές εκτελέσεις 40 s. Δεν αλλάζουμε εκ των υστέρων τη σημασία των παλιών logs ούτε συγκρίνουμε ποσοστά timeout χωρίς να αναφέρουμε τα όρια.

| Κατάσταση | Ερμηνεία |
|---|---|
| PASS | Ολοκληρωμένο αποτέλεσμα, σωστό πλήθος outputs, `bad=0`, έγκυρη ολοκλήρωση του συγκεκριμένου run |
| NUMERICAL_FAIL | Υπάρχει ολοκληρωμένος αριθμητικός έλεγχος με λάθη |
| TIMEOUT | Το whole executable δεν ολοκλήρωσε εντός του πραγματικού ορίου |
| TRAP | Υπάρχει έγκυρο trap flag/record, όχι μόνο τυχαίες τιμές στα υπόλοιπα registers |
| LOAD/VERIFY/INFRA_ERROR | Δεν ολοκληρώθηκε αξιόπιστα η μεταφορά ή το orchestration· δεν είναι μέτρηση kernel |
| NOT_REACHED | Σε παλιό group δεν υπάρχει ένδειξη έναρξης του συγκεκριμένου kernel |
| STARTED_NO_RESULT | Υπάρχει `BEGIN` χωρίς αντίστοιχο ολοκληρωμένο `RESULT` |

Τα 8 s περιλαμβάνουν startup, dataset initialization, poison, timed computation και validation. Δεν είναι όριο 8 s μόνο για convolution. Χωρίς PC ή άλλη κατάλληλη ένδειξη, timeout δεν αποδίδεται σε συγκεκριμένη vector εντολή, register group ή cache μηχανισμό.

Τα `mcause/mepc/mtval` δεν αρκούν χωρίς έγκυρο trap flag. Για την υπάρχουσα διαδρομή το αναγνωριστικό trap είναι `0x7A7A7A7A` στο `0x50000050`. Οι παλιές, μη αρχικοποιημένες τιμές στα υπόλοιπα registers δεν βαφτίζονται trap.

Ορισμένοι υφιστάμενοι runners καταγράφουν το συνδυασμένο label `FAIL_OR_INCOMPLETE`. Στην αναφορά αποτελεσμάτων διαχωρίζουμε αριθμητικό FAIL από ελλιπές log μέσω των raw στοιχείων· δεν τα μετράμε όλα ως αριθμητικά λάθη.

Αν το retry περάσει, κρατάμε **και** το αρχικό timeout και το PASS μετά από recovery. Το PASS δεν διαγράφει την αστάθεια. Το retry μετά από fresh PL επισημαίνεται ως διαφορετική αρχική συνθήκη και δεν αναμειγνύεται σιωπηλά με κανονικά same-PL repeats.

Σε παλιό group timeout δεν θεωρούμε ότι απέτυχαν και οι τέσσερις kernels. Οι ολοκληρωμένοι πρώτοι kernels μπορεί να έχουν πλήρη `RESULT`; οι επόμενοι μπορεί να μην εκτελέστηκαν. Η [υπάρχουσα αναφορά timeout configurations](../../conv/flat_correction/group_sweep/TIMEOUT_CONFIGURATIONS.md) διαχωρίζει τις περιπτώσεις.

## 12. Μεταφορά των παλιών αποτελεσμάτων στο νέο πρωτόκολλο

Η νεότερη οδηγία του χρήστη είναι να επαναμετρηθούν **όλοι** οι kernels που είχαν μετρηθεί στις θέσεις 2–3–4. Δεν ισχύει πλέον η παλιότερη πρόταση για επανάληψη μόνο κοντινών υποψηφίων νικητών.

| Παλιό αποτέλεσμα | Χειρισμός |
|---|---|
| Ήδη ένας kernel ανά executable, με συμβατό timing scope | Διατηρείται |
| Πρώτη θέση group, με επαληθευμένο πλήρες numerical αποτέλεσμα του kernel | Διατηρείται με προέλευση και θέση 0 |
| Θέση 2–3–4 group, ακόμη και αν ήταν PASS | Επαναμετράται ως ξεχωριστό executable |
| Timeout group χωρίς RESULT του kernel | Παραμένει pending/uncertain και εκτελείται μόνο του |
| Kernel που δεν είχε φτάσει να εκτελεστεί | Νέο κανονικό single run |
| Άλλο timing scope, dataset, batch ή λάθος προετοιμασία | Ξεχωριστή κατηγορία· απαιτείται εναρμόνιση/επαναμέτρηση για σύγκριση με το νέο total |

Η διατήρηση της πρώτης θέσης είναι η συμφωνημένη πρακτική επιλογή, υποστηριζόμενη από τα probes. Δεν αποδεικνύει ότι κάθε διαφορετικό link, memory placement ή kernel είναι απολύτως ανεπηρέαστο. Απαιτείται πάντα σωστή ταυτοποίηση πηγής, contract και αποτελέσματος.

Στο [καταγεγραμμένο task plan](../../conv/flat_correction/single_sweep/task_plan.json) κατά τη σύνταξη:

| Κατηγορία | Εγγραφές |
|---|---:|
| Διατηρημένες πρώτες θέσεις | 89 |
| Προς single εκτέλεση/επαναμέτρηση | 3719 |
| Σύνολο του αρχικού pool | 3808 |

Από τις 3719, οι 261 προέρχονταν από groups με προηγούμενο PASS, οι 78 από groups με TIMEOUT και οι 3380 ήταν NOT_RUN. Το group status δεν αποτελεί ατομικό status κάθε kernel.

Ειδική λεπτομέρεια του plan: από τις 89 διατηρημένες πρώτες θέσεις, οι 88 προέρχονται από whole-group PASS και μία από το `g0840`, του οποίου το group έκανε timeout **αφού** καταγράφηκε πλήρες πρώτο `RESULT` με 1048576 outputs και `bad=0`. Αυτό περιγράφεται ως επαληθευμένο αποτέλεσμα kernel μέσα σε μη ολοκληρωμένο group, όχι ως whole-binary PASS. Οι επόμενες θέσεις του ίδιου group παραμένουν στην ουρά.

Το [prepare_single_plan.py](../../conv/flat_correction/prepare_single_plan.py) υλοποιεί την επιλογή πρώτης θέσης με RESULT/bad=0. Δεν πρέπει να παρουσιάζεται ως έλεγχος πλήρους PASS κάθε παλιού group. Για τελική συγκέντρωση κρατάμε το raw log και ελέγχουμε το σωστό output count/contract.

**Περιορισμός της τρέχουσας υλοποίησης:** το [start_singles.py](../../conv/flat_correction/start_singles.py) επαναχρησιμοποιεί μόνο το επαληθευμένο FLAT forward memory contract και αφήνει άλλα contracts pending. Τα 18 prepared cases και τα 3808 entries δεν αποδεικνύουν ότι έχουν ήδη μετρηθεί όλα τα NCHW/NHWC/dInput/dWeights. Τα status files είναι ζωντανή πρόοδος, όχι σταθερά ολοκληρωμένα αποτελέσματα της παρούσας αναφοράς.

## 13. Στατιστική παρουσίαση και επιλογή νικητών

Για μια τετράδα ή τέσσερα separate runs με χρόνους `T1..T4` χρησιμοποιήσαμε:

```text
μεταβολή θέσης i από πρώτη = 100 × (Ti / T1 − 1)
spread                     = 100 × (max(T) − min(T)) / min(T)
μεταβολή μέσου επόμενων     = 100 × (mean(T2,T3,T4) / T1 − 1)
```

Το 0,175% του stress test είναι peak-to-peak εύρος με αυτόν τον ορισμό, όχι τυπική απόκλιση ή confidence interval. Δεν αποτελεί γενικό error bar ή ανώτατο όριο διακύμανσης για κάθε kernel.

Η βασική σάρωση καταγράφει μία μετρούμενη κλήση ανά single executable. Δεν ισχυριζόμαστε ότι έχει υπολογιστεί median πολλών runs για κάθε υποψήφιο. Όταν γίνονται επαναλήψεις για αξιολόγηση κοντινών νικητών ή αστάθειας, διατηρούνται όλες οι τιμές, ο αριθμός δειγμάτων και οι αρχικές συνθήκες. Μπορούμε να αναφέρουμε median και min/max, χωρίς επιλογή μόνο του καλύτερου χρόνου.

Για speedup ορίζουμε ρητά numerator/denominator, π.χ. `T_baseline / T_candidate`, στο ίδιο scope. Δεν συγκρίνουμε kernel-only χρόνο με total, ούτε προηγούμενο N1 timing με νέο N32 total. Δεν προκύπτει νικητής από μικρή διαφορά σε ασύμβατα πρωτόκολλα.

## 14. Τι αποθηκεύεται μαζί με κάθε μέτρηση

| Ομάδα | Απαιτούμενα στοιχεία |
|---|---|
| Ταυτότητα | Suite, case, kernel ID/name, pass, layout, shape, batch, dtype |
| Hardware | Bitstream label και hash/προέλευση programming, lanes, VLEN, LLC configuration |
| Παραγωγή | Source hash, tile sizes και σειρά αξόνων, LMUL, unroll factors, strip unroll, pipeline/slide variant |
| Build | Compiler hash/version, flags, driver/reference hashes, runtime/linker hashes, binary SHA256/MD5, μέγεθος |
| Εκτέλεση | Σειρά, timestamp, reset/load policy, PL epoch/program event, timeout limit, retry/recovery σχέση |
| Αποτέλεσμα | Cycles total, dataset, output count, bad count, CHECK/exit/trap status, πλήρες raw log |
| Ιστορικό | Παλιό group/θέση, προηγούμενος χρόνος/status και σύνδεση με τη νέα επαναμέτρηση |

Το `kernel=0` είναι η θέση μέσα στο executable, όχι μοναδικό ID σε όλο το project. Στα singles όλοι μπορεί να τυπώνουν 0. Η αντιστοίχιση στον πραγματικό kernel γίνεται μέσω manifest/source rows και binary hash.

Παλιές περιγραφές όπως «four kernels» ή labels από template μπορεί να παραμένουν σε strings του runner. Ελέγχουμε το πραγματικό `kernel_count`, το wrapper/table, τα source rows και τα BEGIN/RESULT. Δεν τεκμηριώνουμε αριθμό kernels μόνο από το όνομα φακέλου ή ένα παλιό banner.

Τα παλιά raw αποτελέσματα δεν αντικαθίστανται. Η νέα μέτρηση συνδέεται με την παλιά και η προέλευση παραμένει ορατή, ακόμη και όταν μια συγκεντρωτική κατάταξη επιλέγει το νέο πρωτόκολλο ως κύριο.

## 15. Διαχείριση artifacts και χώρου

Η αλλαγή σε χιλιάδες single executables αυξάνει τα επαναλαμβανόμενα raw binaries, ELF και reference objects. Τα μεγάλα builds γίνονται στον coroni, έως 30 παράλληλα child commands σύμφωνα με τη συμφωνημένη πολιτική. Η αναφορά αυτή δεν άλλαξε τον τρέχοντα runner ή το πού τρέχει μια ήδη ενεργή σάρωση.

Τα κοινά references/runtime/compiler objects μπορούν να επαναχρησιμοποιούνται όταν αντιστοιχούν σε ίδιο contract και επαληθευμένα inputs. Δεν επαναχρησιμοποιούμε reference άλλου shape/layout επειδή έχει ίδιο όνομα layer ή ίδιο μέγεθος αρχείου.

Τοπικά κρατάμε sources, logs, manifests, plans και μικρά reports. Τα μεγάλα ολοκληρωμένα artifacts αρχειοθετούνται στον coroni ή συμπιέζονται. Η συμπίεση δεν αλλάζει την ταυτότητα του εκτελέσιμου: καταγράφουμε και επαληθεύουμε το hash του αποσυμπιεσμένου raw binary.

Τοπικό artifact αφαιρείται μετά από επαλήθευση της απομακρυσμένης αντιγραφής και έλεγχο ότι δεν ανήκει σε ενεργό run. Η [καταγεγραμμένη αρχειοθέτηση της 14/11](../../conv/flat_correction/completed_archive_20261114/TRANSFERRED_TO_CORONI.md) δίνει remote path και manifests επαλήθευσης. Το ότι ένα παλιό ELF/raw binary δεν βρίσκεται πλέον τοπικά δεν σημαίνει ότι δεν υπήρξε ή ότι χάθηκε η μέτρηση.

## 16. Τι έχει επαληθευτεί και τι παραμένει ανοιχτό

| Ισχυρισμός | Κατάσταση τεκμηρίωσης |
|---|---|
| Επαναλαμβανόμενη ταχύτερη πρώτη θέση στο συγκεκριμένο repeat4 dWeights | FPGA logs τεσσάρων fresh-PL repeat4 εκτελέσεων |
| Γρήγορα single-call runs χωρίς fresh PL ανά run | Τέσσερα separate runs και 28 stress PASS του ίδιου dWeights binary |
| Απουσία timeout/trap στα συγκεκριμένα 28 stress runs | Ελέγχθηκαν τα αντίστοιχα raw logs και τα 864 outputs ανά run |
| Startup/exit LLC flush του runtime που χρησιμοποιήθηκε στο probe | Assembly του πραγματικού linked executable |
| Κοινό total contract για 18 prepared cases | Υπάρχει στον κοινό driver, με ανεξάρτητα references και δειγματοληπτικούς checks |
| Όλοι οι νέοι kernels έχουν FPGA PASS με όλα τα contracts | Δεν τεκμηριώνεται· η ενεργή single σάρωση αφήνει άλλα contracts pending |
| Η LLC είναι η μοναδική αιτία του 0,9% | Δεν έχει αποδειχθεί |
| Κάθε νέο single binary θα είναι σταθερό χωρίς fresh PL | Δεν έχει αποδειχθεί· καταγράφουμε μελλοντικές αποτυχίες και recovery |
| Τα παλιά totals είχαν όλα τα ίδια preprocessing βήματα | Δεν υποτίθεται· ελέγχονται ανά driver και scope |
| Το αρχείο αυτό περιγράφει νέα board πειράματα που εκτέλεσε ο συντάκτης | Όχι· είναι τεκμηρίωση από υπάρχοντα αρχεία/logs |

Το ισχύον πρωτόκολλο μειώνει μια παρατηρημένη μεροληψία θέσης, καθιστά σαφή τα όρια κόστους και διατηρεί την προέλευση των αποτελεσμάτων. Η εγκυρότητα κάθε νέου χρόνου εξακολουθεί να απαιτεί σωστή φόρτωση, σωστό contract, αριθμητικό PASS και καταγραφή των πραγματικών συνθηκών του run.

## 17. Κύριες πηγές στο repo

- [Κοινός total-layer driver και contracts](../../conv/minivggnet/_shared/measurement_suite/driver.py)
- [Offline preparation, flags και checks](../../conv/minivggnet/_shared/measurement_suite/prepare.py)
- [Επαληθευμένος FLAT forward driver που χρησιμοποιήθηκε στις τετράδες](../../conv/flat_correction/four_v2048/driver_four.c)
- [Single-sweep plan και keep/rerun provenance](../../conv/flat_correction/single_sweep/task_plan.json)
- [Single runner generator](../../conv/flat_correction/start_singles.py)
- [Ισχύουσα timeout policy](../../conv/flat_correction/single_sweep/TIMEOUT_POLICY.md)
- [dWeights repeat4 αποτελέσματα](../../conv/cache_order_probe_20261113/dweights/FPGA_RESULTS.md)
- [Separate-binary αποτελέσματα](../../conv/cache_order_probe_20261113/dweights/separate_binaries/FPGA_RESULTS.md)
- [28 stress runs, stopped by request](../../conv/cache_order_probe_20261113/dweights/separate_binaries/stress_100/status.json)
- [Αρχικό πρωτόκολλο προετοιμασίας 13/11, πριν από την απόφαση για singles](../../conv/tilemind_prepared_20261113/MEASUREMENT_PROTOCOL.md)
- [Παλιοί νικητές και adapters N1→logical N32](../../conv/tilemind_prepared_20261113_baselines/README.md)
- [Αρχειοθέτηση ολοκληρωμένων build artifacts](../../conv/flat_correction/completed_archive_20261114/TRANSFERRED_TO_CORONI.md)
