# dInput: θεωρητικό κόστος weight rotation και packing

Καταγραφή: **27/10/2026**. Θεωρητική ανάλυση πριν προχωρήσουμε στο dW. Δεν έγινε νέο kernel run, benchmark ή FPGA μέτρηση. Τα αριθμητικά παραδείγματα χρόνου/κύκλων είναι υποθέσεις, όχι αποτελέσματα του board.

## 1. Τι σημαίνει «χρειάζεται rot»

Για τον forward cross-correlation που χρησιμοποιούμε, η gather μορφή του backward-data γράφεται:

```text
W_backward[c,k,r,s] = F[k,c,2-r,2-s]
dX[n,c,h,w] += padded_dY[n,k,h+r,w+s] * W_backward[c,k,r,s]
```

Πρόκειται για **spatial rotation180° κάθε3×3 kernel**, μαζί με την αντιστοίχιση των forward output/input channels στους backward reduction/output channels. Οι φυσικές διατάξεις των σημερινών kernels είναι:

```text
NCHW/Flat: W[c][k][r][s]
NHWC:      W[r][s][k][c]
```

Το rot δεν σημαίνει ότι πρέπει οπωσδήποτε να δημιουργήσουμε νέο αντίγραφο των weights. Είναι η απαιτούμενη σχέση των indices στη συγκεκριμένη gather διατύπωση. Μπορούμε είτε να προετοιμάσουμε W, είτε να διαβάζουμε το original F με αντίστροφους spatial indices. Το scatter dInput μπορεί επίσης να χρησιμοποιεί το original F χωρίς τέτοιο προετοιμασμένο buffer.

Εφόσον έχουμε πλήρες r/s unroll, οι δείκτες2-r και2-s είναι σταθερές στο παραγόμενο σώμα. Η αντιστροφή μπορεί τότε να ενσωματωθεί στα offsets χωρίς ξεχωριστή εντολή περιστροφής ανά MAC. Όμως η χρήση του original layout μπορεί να αλλάξει locality ή να απαιτήσει strided loads. Ιδίως στο NHWC, η σημερινή RVV υλοποίηση θέλει συνεχόμενα στοιχεία κατά c· δεν αρκεί γενικά να αλλάξουμε μόνο τα spatial offsets για να κρατήσουμε τα ίδια unit-stride weight loads.

Η χρήση original-F indexing είναι εναλλακτική υλοποίηση που δεν έχει εδώ παραχθεί ή μετρηθεί. Στην ανάλυση χρεώνουμε τη συντηρητική πρακτική επιλογή: **νέο backward-packed buffer, σε ένα fused pass rotation + channel/layout packing**. Δεν χρεώνουμε δύο ξεχωριστά περάσματα.

## 2. Πότε πληρώνεται το κόστος

Τα ίδια weights χρησιμοποιούνται από όλα τα batch samples. Συνεπώς το packing χρειάζεται **μία φορά για κάθε νέα έκδοση των weights**, και επαναχρησιμοποιείται σε όλο το batch.

Δεν χρειάζεται να επαναλαμβάνεται ανά sample, cache tile, vector strip ή reduction iteration. Αν διατηρούνται διαφορετικά packed layouts, χρειάζεται μία προετοιμασία ανά layout και weight version· τα NCHW/Flat εδώ μοιράζονται την ίδια φυσική διάταξη weights. Μπορεί να επαναχρησιμοποιηθεί και μεταξύ microbatches όσο δεν μεσολαβεί weight update. Το effective batch για την απόσβεση είναι τότε το συνολικό πλήθος samples που χρησιμοποίησαν το ίδιο prepared buffer.

Στα υπάρχοντα [host checks](check.c) και στο [Spike driver](spike_smoke.py), οι transformed τιμές δημιουργούνται απευθείας:

```c
WEIGHT(c,k,r,s) = original_weight(k,c,2-r,2-s);
```

Η προετοιμασία βρίσκεται έξω από την κλήση του kernel. Αυτό **δεν είναι πραγματική αντιγραφή F→W από αποθηκευμένο original tensor**, και δεν αποτελεί μέτρηση rotation/packing overhead. Ούτε πρέπει ο χρόνος της συνθετικής συνάρτησης original_weight να θεωρηθεί χρόνος packing πραγματικών παραμέτρων.

## 3. Ακριβή μεγέθη για τα layers μας

Για FP32 και3×3:

```text
E = C*K*9                         number of weights
S = 4*E bytes                    prepared weight buffer
Qprep = 8*E bytes                one read + one write per weight
M = N*H*W*E MAC                   dense padded dInput work
A = M/E = N*H*W                  weight reuse factor
```

Το H×W είναι το spatial μέγεθος του dX, ίδιο εδώ με του dY λόγω stride1/padding1. Το M μετρά τις MACs που εκτελούν τα σημερινά dense padded kernels, μαζί με τους όρους που πολλαπλασιάζουν padding zeros.

| Layer | Weights | One FP32 buffer | Logical read+write preparation traffic |
|---|---:|---:|---:|
| conv1_2: C=K=32, H=W=32 | 9.216 | 36 KiB | 72 KiB |
| conv2_2: C=K=64, H=W=16 | 36.864 | 144 KiB | 288 KiB |

| Layer | Batch N | Reuse A=N×H×W | Dense MACs |
|---|---:|---:|---:|
| conv1_2 | 16 | 16.384 | 150.994.944 |
| conv1_2 | 32 | 32.768 | 301.989.888 |
| conv1_2 | 64 | 65.536 | 603.979.776 |
| conv2_2 | 16 | 4.096 | 150.994.944 |
| conv2_2 | 32 | 8.192 | 301.989.888 |
| conv2_2 | 64 | 16.384 | 603.979.776 |

Τα δύο layers έχουν **ίδιο πλήθος MACs για ίδιο N**, αλλά το conv2_2 έχει τετραπλάσια weights. Άρα, αν οι ρυθμοί packing/kernel είναι ίδιοι, το σχετικό packing overhead του conv2_2 είναι τετραπλάσιο.

Τα C,K και το μέγεθος του spatial kernel ακυρώνονται στον ιδανικό λόγο προετοιμασίας/compute, επειδή πολλαπλασιάζουν και τα δύο κόστη. Δεν αρκεί επομένως μόνο η παρατήρηση ότι ένας πίνακας weights είναι μεγάλος· η απόσβεση καθορίζεται από το reuse και τους πραγματικούς ρυθμούς. Η ακύρωση δεν σημαίνει ότι οι ρυθμοί παραμένουν ίδιοι όταν αλλάζει το layer ή το layout.

## 4. Από τα bytes σε χρόνο ή κύκλους

Ο λόγος memory operations προς MACs **δεν είναι από μόνος του λόγος χρόνων**. Το packing μπορεί να είναι scalar και το convolution vectorized.

Έστω:

- B: effective **logical read+write packing bandwidth**, σε bytes/s. Περιλαμβάνει το αποτέλεσμα από indexing, transpose/locality και την υλοποίηση του copy· δεν είναι αυθαίρετα το peak DDR bandwidth.
- P: sustained kernel throughput, σε MAC/s, όχι FLOP/s.
- L: σταθερό κόστος setup/launch/synchronization που δεν περιλαμβάνεται στον όρο8E/B.

Τότε χρησιμοποιούμε το μοντέλο:

\[
T_{prep}\approx L+\frac{8E}{B},\qquad T_{kernel}=\frac{EA}{P}.
\]

Θέτοντας α=P/B, σε MAC/byte:

\[
r=\frac{T_{prep}}{T_{kernel}}\approx\frac{L}{T_{kernel}}+\frac{8\alpha}{N H W}.
\]

Υποθέτουμε διαδοχική προετοιμασία και εκτέλεση, χωρίς overlap. Το100r είναι το **πρόσθετο ποσοστό χρόνου σε σχέση με τον kernel μόνο**. Το ποσοστό του συνολικού χρόνου που καταλαμβάνει η προετοιμασία είναι r/(1+r), όχι r.

Ισοδύναμα σε κοινή μονάδα κύκλων, αν το μεταβλητό preparation κόστος, εκτός του L, είναι c κύκλοι/weight και ο kernel αποδίδει ρ MAC/cycle:

\[
r\approx\frac{L_{cycles}}{T_{kernel,cycles}}+\frac{c\rho}{N H W}.
\]

Αν packing και kernel εκτελούνται σε διαφορετικούς επεξεργαστές/ρολόγια, χρησιμοποιούμε χρόνους ή μετατρέπουμε πρώτα σε κοινό reference clock. Δεν συγκρίνουμε αυτούσιους κύκλους διαφορετικών clocks.

### Ενδεικτικός χρόνος για δεδομένο effective bandwidth

Με B=1GB/s, όπου GB=10^9 bytes:

- conv1_2: **73,728 μs** για τα72 KiB logical traffic.
- conv2_2: **294,912 μs** για τα288 KiB.

Με B=0,1GB/s οι χρόνοι είναι δεκαπλάσιοι· με B=10GB/s δεκαπλάσια μικρότεροι. Το L δεν περιλαμβάνεται. Αυτοί είναι υποθετικοί υπολογισμοί, όχι μετρημένοι χρόνοι στο σύστημά μας.

### Ευαισθησία στο P/B

| Layer | N | Added time at α=1 | At α=4 | At α=16 |
|---|---:|---:|---:|---:|
| conv1_2 | 16 | 0,0488% | 0,1953% | 0,7813% |
| conv1_2 | 32 | 0,0244% | 0,0977% | 0,3906% |
| conv1_2 | 64 | 0,0122% | 0,0488% | 0,1953% |
| conv2_2 | 16 | 0,1953% | 0,7813% | 3,1250% |
| conv2_2 | 32 | 0,0977% | 0,3906% | 1,5625% |
| conv2_2 | 64 | 0,0488% | 0,1953% | 0,7813% |

Όλες οι στήλες υποθέτουν L=0 και υποθετικούς sustained ρυθμούς. Παράδειγμα α=4 είναι, σε κοινό clock, packing8 cycles/weight και kernel4 MAC/cycle. **Δεν ισχυριζόμαστε ότι αυτοί είναι οι ρυθμοί του FPGA.**

Για overhead<1%, χωρίς L:

- conv1_2/N16 χρειάζεται α<20,48 MAC/byte.
- conv2_2/N16 χρειάζεται α<5,12 MAC/byte.

Άρα στο conv2_2 απαιτείται αποτελεσματικότερο packing για να μείνει κάτω από το ίδιο όριο. Δεν μπορούμε ακόμη να δώσουμε πραγματικό ποσοστό, αφού δεν έχουμε ούτε measured packing rate ούτε dInput FPGA throughput.

## 5. Πότε θα μας ενοχλούσε

### Μικρό batch και μικρό spatial map

Για fixed α, το overhead αυξάνεται ως1/(N×H×W). Με το υποθετικό α=4:

| Scenario | Reuse A | Added time relative to kernel |
|---|---:|---:|
| N=1, 32×32 | 1.024 | 3,125% |
| N=1, 16×16 | 256 | 12,5% |
| N=1, 7×7 | 49 | 65,31% |
| N=16, 7×7 | 784 | 4,08% |

Οι γενικές συνθήκες, χωρίς L, είναι:

```text
r >= 1%  when A <= 800*alpha
r >= 5%  when A <= 160*alpha
r >= 10% when A <= 80*alpha
```

Αυτές οι μικρές spatial περιπτώσεις είναι εύλογο σημείο όπου χρειάζεται σοβαρά η αποφυγή standalone packing, ακόμη και αν ο πίνακας weights δεν φαίνεται πολύ μεγάλος.

### Επανάληψη packing ανά sample

Αν εσφαλμένα προετοιμάζουμε τα ίδια weights N φορές, χάνουμε όλο το batch amortization. Ο λόγος γίνεται8α/(H×W), αντί8α/(N×H×W). Για H=W=16 και α=4 σημαίνει12,5% ακόμη και με batch16/32/64. Η προετοιμασία πρέπει να μοιράζεται σε όλο το batch.

### Πολύ γρήγορος kernel ή αργό packing

Όσο αυξάνεται το sustained compute throughput χωρίς ανάλογη βελτίωση του packing, τόσο αυξάνεται το α. Ένα scalar/transposition-heavy preparation σε αργό processor ή memory path μπορεί να γίνει σημαντικό δίπλα σε γρήγορο vector kernel. Εδώ χρειάζεται κοινή χρονική βάση και συνυπολογισμός τυχόν μεταφορών μεταξύ processors.

### Μεγαλύτερα weights και αλλαγή cache συμπεριφοράς

Τα δικά μας weights είναι36/144 KiB. Η ταυτόχρονη διατήρηση original και prepared weights απαιτεί72/288 KiB, επιπλέον των activations και λοιπών buffers. Αυτό δεν αποδεικνύει ότι μένουν resident στην cache2 MiB.

Για σύγκριση, ένα3×3 C=K=256 έχει ένα weight tensor2,25 MiB και δύο εκδόσεις4,5 MiB. Το working set μπορεί πλέον να αλλάξει επίπεδο μνήμης και να μειώσει το effective B. Παρότι το CK ακυρώνεται στον ιδανικό τύπο, οι πραγματικοί ρυθμοί/locality μπορούν να αλλάξουν σημαντικά.

### Σταθερό κόστος setup, μεταφοράς ή synchronization

Σε σύντομους kernels το L μπορεί να κυριαρχήσει ακόμη και όταν τα bytes είναι λίγα. Αν απαιτούνται ξεχωριστό launch, μεταφορά packed weights ή cache maintenance, αυτά πρέπει να προστεθούν όπου πράγματι υπάρχουν. Δεν αρκεί η διαίρεση των bytes με peak bandwidth.

## 6. Τι μπορεί να περιορίσει ή να καταργήσει το standalone κόστος

1. **Fuse rotation και layout packing** σε ένα πέρασμα, όπως υποθέτει το μοντέλο. Δύο ανεξάρτητες πλήρεις αντιγραφές θα διπλασίαζαν το logical traffic από8E σε16E.
2. **Reuse ανά weight version**, σε όλο το batch και σε microbatches χωρίς update.
3. **Αντίστροφοι δείκτες στο original F**, όταν το layout/η στρατηγική loads το επιτρέπει. Με unrolled r/s η αντιστροφή είναι compile-time offsets. Δεν εγγυάται όμως την ίδια locality ή τα σημερινά NHWC unit-stride loads.
4. **Fused ενημέρωση και των δύο αναπαραστάσεων** όταν παράγεται νέα weight version, εφόσον ταιριάζει στην training pipeline. Μπορεί να αποφευχθεί ξεχωριστό read/copy pass, αλλά παραμένουν πρόσθετα writes και απαιτείται σωστή αντιστοίχιση weight versions.

Το κριτήριο για να συμφέρει ένα packed layout είναι `Tprep + Tkernel_packed < Tkernel_unpacked`. Αν, για παράδειγμα, το preparation προσθέτει0,8% ως προς τον packed kernel, αρκεί ο unpacked kernel να είναι περισσότερο από0,8% αργότερος στην ίδια χρονική βάση. Δεν έχουμε μετρήσει αυτήν τη σύγκριση. Επίσης, preparation που επικαλύπτεται με άλλη εργασία μπορεί να προσθέτει μικρότερη critical-path καθυστέρηση, χωρίς να μηδενίζεται το traffic.

Το μοντέλο δεν είναι μαθηματικό ελάχιστο για κάθε δυνατό algorithm. Μόνο το in-place spatial rotation ενός3×3 μπορεί να γίνει με4 swaps ανά channel pair, αφήνοντας το κέντρο ανέπαφο. Αυτό δεν ταυτίζεται με την ανάγκη διατήρησης original weights και παραγωγής διαφορετικού backward layout.

Για1×1 kernels δεν υπάρχει spatial rotation. Μπορεί ακόμη να χρειάζεται channel/layout packing, αλλά δεν πρέπει να το αποκαλούμε κόστος rot.

## 7. Όρια της ανάλυσης και συμπέρασμα για τη δική μας περίπτωση

- Το traffic8E είναι **logical read+write bytes**. Το πραγματικό DDR traffic μπορεί να διαφέρει λόγω cache hits, write allocation, writebacks και reuse μεταξύ preparation και compute.
- Το B πρέπει να αφορά το fused packing, όχι απλό memcpy με διαφορετική locality. Δεν αποδεικνύεται χρόνος από τα bytes χωρίς sustained rate και setup κόστος.
- Για kernel που παραλείπει padding-zero MACs, το έργο στα συγκεκριμένα layers είναι `N*C*K*(3H-2)*(3W-2)`. Το σχετικό preparation overhead τότε είναι λίγο μεγαλύτερο από τον dense υπολογισμό. Οι σημερινοί kernels μετρούν το dense έργο.
- Το Flat κάνει επιπλέον spatial arithmetic, με ίδιο πλήθος weights. Το preparation ως ποσοστό του kernel μπορεί επομένως να φαίνεται μικρότερο λόγω μεγαλύτερου denominator· αυτό δεν αποτελεί αυτοτελές πλεονέκτημα επίδοσης.
- Δεν περιλαμβάνονται εδώ padding/layout conversion των activations ή output compaction. Δεν ισχυριζόμαστε ότι όλο το preprocessing είναι εξίσου μικρό.

**Στη δική μας περίπτωση η προσδοκία μικρού overhead δικαιολογείται από τα πολλά reuses ανά weight:4.096 έως65.536.** Το conv2_2/N16 είναι το λιγότερο ευνοϊκό από τα έξι. Με το υποθετικό α=4 όλα βρίσκονται κάτω από1%, αλλά χωρίς μετρημένους ρυθμούς δεν παρουσιάζουμε αυτό ως πειραματικό αποτέλεσμα. Μικρά batch/spatial sizes, επαναλαμβανόμενο packing ή χαμηλό effective bandwidth είναι οι κύριες περιπτώσεις όπου η προετοιμασία μπορεί να γίνει σημαντική.

## Αρχεία

- [Theoretical figure PNG](../../../../../results/conv/dinput/notes/weight_preparation_analysis/weight_preparation_overhead.png), [SVG](../../../../../results/conv/dinput/notes/weight_preparation_analysis/weight_preparation_overhead.svg), [PDF](../../../../../results/conv/dinput/notes/weight_preparation_analysis/weight_preparation_overhead.pdf).
- [Αναλυτικά δεδομένα/υποθέσεις](weight_preparation_analysis/analysis.json), [αριθμητικός πίνακας CSV](../../../../../results/conv/dinput/notes/weight_preparation_analysis/cases.csv).
- [Script υπολογισμού](analyze_weight_preparation.py): αναπαραγωγή με `python3 dinput/analyze_weight_preparation.py`. Δεν εκτελεί convolution ή FPGA εργασία.
- [Γενική μεθοδολογία dInput](METHODOLOGY_AND_CORRECTNESS.md).

## Επέκταση σε άλλα δίκτυα και direct scalar weights

Βλ. [ResNet-18 / MobileNet cases και cache-miss break-even](ROTATION_PACKING_NETWORK_CASES.md). Περιλαμβάνει late-layer footprints, διάκριση pointwise/depthwise και την ειδική1×1 περίπτωση όπου το standard F[K][C][1][1] ήδη εξυπηρετεί unit-stride channel vectors στο NHWC dInput.
