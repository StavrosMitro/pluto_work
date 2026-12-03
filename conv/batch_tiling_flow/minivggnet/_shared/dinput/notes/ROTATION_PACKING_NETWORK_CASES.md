# Direct weights ή packing: ResNet-18 και MobileNet

Καταγραφή: **27/10/2026**. Ανάλυση για dInput/training, όχι inference benchmark. Δεν υλοποιήθηκαν νέα network kernels και δεν μετρήθηκαν cache misses ή FPGA cycles. Οι αριθμοί παρασκευής είναι θεωρητικοί· δεν είναι επιδόσεις των μοντέλων στο FPGA μας.

## 1. Το πραγματικό κριτήριο

Συγκρίνουμε:

```text
Direct:  Tdirect_kernel
Packed:  Tprepare + Tpacked_kernel
```

Το direct indexing συμφέρει όταν:

```text
Tdirect_kernel - Tpacked_kernel < Tprepare
```

Δηλαδή μπορούμε να ανεχθούμε κάποιο πρόσθετο κόστος στον direct kernel, εφόσον είναι μικρότερο από την προετοιμασία που αποφεύγουμε. Η διαφορά περιλαμβάνει locality, scalar loads, διευθύνσεις, vector loads και όποια άλλη αλλαγή της υλοποίησης· δεν είναι μόνο το πλήθος cache misses.

Το **spatial rotation** μπορεί να ενσωματωθεί στο indexing. Με unrolled3×3 taps, το `F[k,c,2-r,2-s]` έχει σταθερά spatial offsets. Το **packing** δικαιολογείται αν το νέο layout βελτιώνει ουσιαστικά την εκτέλεση: π.χ. unit-stride vectors, cache-line utilization ή reuse. Αυτή η διάκριση ισχύει πέρα από το MiniVGGNet.

## 2. Τι μας δίνει και τι δεν εξασφαλίζει το broadcast

Στο spatial-SIMD NCHW/Flat, μία scalar FP τιμή weight χρησιμοποιείται από όλα τα ενεργά lanes του `vfmacc.vf`. Μπορεί επίσης να επαναχρησιμοποιηθεί σε διαφορετικούς unrolled outputs. Το direct kernel πρέπει να εκμεταλλεύεται αυτήν τη διάρκεια ζωής, αντί να διαβάζει ξανά το ίδιο weight για κάθε output στοιχείο.

Το broadcast αποσβένει το scalar load, αλλά δεν εξαλείφει μια καθυστέρηση που περιμένει αυτό το load. Αν η έκδοση vector FMA περιμένει το scalar weight, μπορεί να καθυστερεί ολόκληρη η πράξη των lanes. Άλλες ήδη εκδομένες εντολές ενδέχεται να κρύβουν μέρος της καθυστέρησης· γι' αυτό δεν χρησιμοποιούμε αβασάνιστα `misses × πλήρες latency` ως χρόνο.

Χρήσιμο προσεγγιστικό κριτήριο, αν οι υπόλοιπες διαφορές είναι μικρές:

```text
extra_nonoverlapped_miss_cycles + extra_address_cycles < packing_cycles
```

**Υποθετικό παράδειγμα:** packing8 cycles/weight και80 effective πρόσθετοι κύκλοι ανά extra miss:

| Extra misses του direct path | Πρόσθετο κόστος ανά weight |
|---|---:|
| Ένα ανά16 weights | 5 cycles/weight |
| Ένα ανά8 weights | 10 cycles/weight |

Στην πρώτη περίπτωση το direct μπορεί να συμφέρει, στη δεύτερη το κόστος misses μόνο του ξεπερνά το packing. Οι τιμές8/80 είναι παραδείγματα, όχι μετρημένα χαρακτηριστικά του processor. Το κόστος packing περιλαμβάνει και τις δικές του προσπελάσεις μνήμης.

Ένα L1 miss που εξυπηρετείται από κοντινή cache δεν ισοδυναμεί με LLC miss προς DDR. Μετρά επίσης πόσα χρήσιμα weights διαβάζουμε ανά cache line, αν ξαναχρησιμοποιούμε το line και αν το miss βρίσκεται στο critical path. Στα πλήρως unrolled3×3 χρησιμοποιούνται και τα εννέα γειτονικά taps κάθε filter pair· το «scalar» δεν σημαίνει αυτόματα ένα άχρηστα μεταφερόμενο cache line ανά weight.

## 3. ResNet-18: σημαντική διαφορά early/late layers

Για τη συνήθη ImageNet γεωμετρία με input224, τα stages έχουν spatial sizes56,28,14,7 και channels64,128,256,512 αντίστοιχα. Εδώ επιλέγουμε **stride1, C=K,3×3 convolutions μέσα στα stages**, όχι τα stride2 transition layers. Πηγή γεωμετρίας: [ResNet paper, Table1](https://www.cv-foundation.org/openaccess/content_cvpr_2016/papers/He_Deep_Residual_Learning_CVPR_2016_paper.pdf).

Τα παρακάτω μεγέθη FP32 είναι δικοί μας υπολογισμοί `4*9*C*K` και `8*9*C*K`:

| Representative stage | Weight tensor | Optional full preparation traffic |
|---|---:|---:|
| 56×56, C=K=64 | 144 KiB | 288 KiB |
| 28×28, C=K=128 | 576 KiB | 1,125 MiB |
| 14×14, C=K=256 | 2,25 MiB | 4,5 MiB |
| 7×7, C=K=512 | 9 MiB | 18 MiB |

Με τον προηγούμενο θεωρητικό λόγο α=4 MAC/byte, μηδενικό setup και μία πλήρη αντιγραφή/packing ανά batch:

| Stage | Packing / kernel, N=1 | N=16 | N=64 |
|---|---:|---:|---:|
| 56×56 | 1,020% | 0,064% | 0,016% |
| 28×28 | 4,082% | 0,255% | 0,064% |
| 14×14 | 16,327% | 1,020% | 0,255% |
| 7×7 | 65,306% | 4,082% | 1,020% |

Αυτά είναι **απόσβεση υποθετικού packing**, όχι σύγκριση των actual direct/packed kernels. Το ίδιο α δεν είναι δεδομένο σε όλα τα stages ή layouts.

Η ερευνητική πρόβλεψη είναι ότι late/small-map layers με μικρό batch είναι ουσιαστικές περιπτώσεις για direct scalar weights. Με μεγάλο batch η προετοιμασία αποσβένεται καλύτερα. Το W9 MiB δεν χωρά ολόκληρο στη δική μας cache2 MiB, αλλά αυτό **δεν αποδεικνύει** ότι direct ή packed κερδίζει: το σωστό cache tiling μπορεί να κρατά μόνο ένα μικρό ενεργό panel και να το επαναχρησιμοποιεί.

Οι τύποι `N*H*W` εδώ αντιστοιχούν σε dense stride1 dInput. Για stride2 πρέπει να υπολογίζουμε το πραγματικό `A=executed_MACs/weight_count` της υλοποίησης, αντί να μεταφέρουμε τον ίδιο τύπο χρησιμοποιώντας αυθαίρετα το dX ή dY spatial μέγεθος.

## 4. MobileNet: pointwise και depthwise είναι διαφορετικές περιπτώσεις

Η MobileNetV1 εναλλάσσει depthwise3×3 και pointwise1×1. Στην τυπική width1.0/input224 έκδοση, το τελευταίο depthwise έχει1024 channels σε7×7 και ακολουθεί pointwise1024→1024. Πηγή: [επίσημη TensorFlow υλοποίηση](https://github.com/tensorflow/models/blob/master/research/slim/nets/mobilenet_v1.py), `MOBILENETV1_CONV_DEFS` και ο πίνακας layer parameters. Η MobileNetV2 επίσης διαχωρίζει channel-mixing pointwise layers από depthwise filtering: [αρχικό paper](https://arxiv.org/abs/1801.04381).

### Pointwise1×1

Δεν υπάρχει spatial rotation. Το πιθανό κόστος είναι matrix/channel packing. Το late MobileNetV1 pointwise1024→1024 έχει1.048.576 weights:4 MiB FP32, ή8 MiB logical traffic αν επιλέξουμε πλήρη πρόσθετη προετοιμασία.

Σημαντική ειδική περίπτωση: αν τα original weights είναι standard `F[K][C][1][1]`, τότε το memory offset είναι `k*C+c`. Το NHWC dInput weight vector κατά c μπορεί να διαβάζει ήδη:

```text
F[k, c:c+vl, 0, 0]
```

με unit stride. Το backward physical `[1][1][K][C]` έχει το ίδιο linear order. **Επομένως μπορεί να μη χρειάζεται ούτε rotation ούτε packing**, χωρίς scalar-weight broadcast. Αν όμως τα original weights διατηρούνται σε forward-packed `[C][K]` ή άλλο blocked format, η συμβατότητα αλλάζει.

Αυτό διορθώνει την υπερβολικά γενική εντύπωση ότι «NHWC σημαίνει πάντα packing weights για dInput». Το ακριβές physical layout και το1×1 έχουν σημασία.

### Depthwise3×3, multiplier1

Κάθε channel έχει το δικό του spatial filter, χωρίς dense reduction μεταξύ διαφορετικών channels. Για1024 channels υπάρχουν μόνο9.216 weights,36 KiB FP32. Δεν χρειάζεται dense C/K matrix transpose.

Στο NCHW spatial SIMD, τα εννέα scalar weights μπορούν να χρησιμοποιούνται με reversed tap offsets και broadcast. Αυτό είναι ισχυρή direct baseline, με δυνατότητα reuse των weights σε πολλές spatial θέσεις.

Στο NHWC channel SIMD, τα lanes ανήκουν σε διαφορετικά channels και χρειάζονται διαφορετικά weights: ένα scalar broadcast δεν αρκεί. Μπορούμε όμως να κρατάμε ένα native weight layout `[r][s][channel]` που δίνει channel-contiguous vectors και στο forward και στο dInput, αλλάζοντας μόνο το tap indexing. Η απουσία channel mixing επιτρέπει αυτήν τη συμβατότητα. Αν το original layout είναι channel-major, μπορεί να χρειάζεται άλλη load στρατηγική ή μετατροπή.

Άρα στο depthwise η αποφυγή ενός standalone rotated buffer είναι συχνά φυσική επιλογή σχεδίασης, αλλά δεν συνεπάγεται ότι το scalar/spatial SIMD είναι πάντα ταχύτερο από channel SIMD.

## 5. Πότε δίνουμε προτεραιότητα σε direct ή packed δοκιμή

| Συνθήκη | Τι δικαιολογεί να εξεταστεί |
|---|---|
| Scalar-weight SIMD, compile-time tap offsets, λίγες επαναλήψεις του layer πριν αλλάξουν τα weights | Direct access χωρίς rotated buffer |
| Μικρό batch και7×7/14×14 spatial maps | Προσεκτική αποφυγή ή απόσβεση του standalone preparation |
| Depthwise multiplier1 | Reversed tap indexing σε συμβατό native layout |
| Pointwise1×1 | Έλεγχος αν το original matrix order ήδη εξυπηρετεί dInput· rotation κόστος0 |
| Channel SIMD με ασύμβατο original weight layout | Σύγκριση strided/direct loads με packed unit-stride loads |
| Μεγάλο batch ή πολλά microbatches με ίδια weight version | Περισσότερη δυνατότητα απόσβεσης packing |
| Direct path με επαναλαμβανόμενα ακριβά misses ή κακή cache-line αξιοποίηση | Πιθανό όφελος από packed/blocked panel |

Το panel packing είναι και τρίτη επιλογή: μικρό προσωρινό panel με reuse, αντί για ολόκληρο δεύτερο weight tensor. Δεν έχει υλοποιηθεί/μετρηθεί εδώ.

## 6. Τι σημαίνει αυτό για τη δική μας μελέτη

Η υπόθεση του χρήστη —ότι scalar broadcast μπορεί να δικαιολογεί direct weights ακόμη με ορισμένα cache misses— είναι **εύλογη και ελέγξιμη**, όχι γενικό συμπέρασμα υπεροχής. Η σωστή σύγκριση κρατά το ίδιο πρόβλημα και μετρά χωριστά:

```text
direct kernel cycles
packed kernel cycles
packing cycles, amortized per weight version / effective batch
```

Δεν αρκεί να συγκρίνουμε μόνο kernels με ήδη έτοιμα weights, ούτε μόνο miss counts. Επίσης το NHWC μπορεί να κερδίζει από channel SIMD σε μικρά spatial maps ή stride2, οπότε η αλλαγή layout/vector axis πρέπει να περιλαμβάνεται στη συνολική διαφορά χρόνου. Τα σημερινά MiniVGGNet kernels δεν αποτελούν ήδη υλοποιήσεις ολόκληρων ResNet/MobileNet, depthwise ή stride2 layers.

Στο inference δεν υπολογίζεται dInput. Το generic forward packing μπορεί να αποσβένεται σε πολλά requests με σταθερά weights· δεν μεταφέρουμε αυτούσια αυτό το συμπέρασμα στην training περίπτωση όπου τα weights ενημερώνονται.

Δεδομένα: [network_cases.csv](../../../../../results/conv/dinput/notes/weight_preparation_analysis/network_cases.csv), [JSON assumptions](weight_preparation_analysis/network_cases.json). Αναπαραγωγή μόνο των υπολογισμών: `python3 dinput/analyze_network_weight_preparation.py`. Δεν εκτελεί kernels ή benchmarks.
