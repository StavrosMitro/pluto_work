# Packed και direct gather: μνήμη, επαναχρησιμοποίηση και χρόνος

Υπολογισμός από τα πραγματικά FP32 N32 buffers των τεσσάρων layers και τα επιλεγμένα Pluto/TileMind tiles. Τα bytes επαληθεύτηκαν με τα final ELF audits. Τα ποσά αφορούν data buffers: δεν περιλαμβάνουν executable/code, stack ή γενική χρήση RAM του PS Linux.

## Η σύντομη απάντηση

Το packed προσθέτει υλικά panels για dY και im2col(X), μαζί με προσωρινό αποτέλεσμα. Το direct gather αποφεύγει αυτά τα panels αλλά κρατά LUT από uint32 byte offsets. Για τα συγκεκριμένα tiles, τα packed panels είναι μεγαλύτερα από το LUT και στα τέσσερα layers.

**Χρειάζονται δύο διαφορετικές συγκρίσεις:** στην καθαρή υλοποίηση το packed δεν χρειάζεται LUT, ενώ το σημερινό κοινό benchmark driver το κρατά και στις δύο μεθόδους για ίδιο setup. Δεν αφαιρούμε σιωπηρά αυτό το buffer από τα πραγματικά executables.

## 1. Απαραίτητα προσωρινά buffers κάθε αλγορίθμου

Οι dense X/dY, padded X και τελικό dWeights είναι κοινά και δεν διπλομετρώνται ως διαφορά. Το padded X είναι εικόνα με μηδενικό περίγραμμα, όχι πίνακας im2col.

| Layer | Gather LUT | Packed A (dY) | Packed B + guard | Partial output | Packed σύνολο | Packed − gather |
|---|---:|---:|---:|---:|---:|---:|
| conv1_1 | 110,592 | 524,288 | 442,476 | 3,456 | 970,220 | 859,628 |
| conv1_2 | 1,179,648 | 262,144 | 1,180,224 | 18,432 | 1,460,800 | 281,152 |
| conv2_1 | 294,912 | 262,144 | 1,180,800 | 73,728 | 1,516,672 | 1,221,760 |
| conv2_2 | 589,824 | 131,072 | 1,181,952 | 147,456 | 1,460,480 | 870,656 |

Όλα τα ποσά του παραπάνω πίνακα είναι bytes. Το τελευταίο πεδίο είναι το επιπλέον buffer payload του packed **εάν αφαιρεθεί από αυτό το αχρησιμοποίητο LUT**· αυτό δεν έχει γίνει στο σημερινό benchmark. Δεν περιλαμβάνει τα 32 bytes των packed profiling counters ή alignment padding.

| Layer | Καθαρή διαφορά buffers χωρίς LUT στο packed | Πραγματική διαφορά του σημερινού benchmark |
|---|---:|---:|
| conv1_1 | +0.820 MiB | +0.925 MiB |
| conv1_2 | +0.268 MiB | +1.393 MiB |
| conv2_1 | +1.165 MiB | +1.447 MiB |
| conv2_2 | +0.830 MiB | +1.393 MiB |

**Παράδειγμα conv1_2:** gather LUT 1,179,648 bytes (1.125 MiB), packed scratch 1,460,800 bytes (1.393 MiB). Η καθαρή διαφορά είναι 281,152 bytes (0.268 MiB), όχι 1.393 MiB. Στο σημερινό benchmark όμως το packed κρατά επιπλέον και το ίδιο LUT: η ελεγμένη πραγματική διαφορά είναι 1,460,992 bytes (1.393 MiB), μαζί με counters/alignment.

Οι scratch διαστάσεις είναι: `MP=16*ceil(Tk/16)`, `LP=2*ceil(TL/2)`, `A=4*MP*LP`, `B=4*(LP+1)*TD`, `partial=4*MP*TD`. Το B περιλαμβάνει τον guard row του copied microkernel. Το gather LUT είναι `4*H*W*C*9`. Δεν υπάρχει batch factor N στο LUT: μοιράζεται μεταξύ εικόνων και output channels.

## 2. Τι δεσμεύουν τα executables που μετρήθηκαν

Και οι δύο drivers δεσμεύουν dense X, dense dY, padded X, gather_offsets και τελικό dweights. Το packed προσθέτει τα τρία scratch arrays και τέσσερις 64-bit counters. Το expected gradient είναι κοινό read-only oracle.

Ο παρακάτω πίνακας χρησιμοποιεί ακριβώς το ελεγμένο διάστημα `__bss_start → timer` των ELF audits. Καλύπτει τα παραπάνω global buffers και το alignment τους· δεν ισχυρίζεται ότι είναι όλη η RAM ή κάθε runtime σύμβολο μετά το timer. Το μήκος του διαστήματος είναι ίδιο σε όλα τα υπάρχοντα VLEN/candidates κάθε layer.

| Layer | Gather BSS span | Packed BSS span | Επιπλέον bytes |
|---|---:|---:|---:|
| conv1_1 | 5,145,472 | 6,115,840 | +970,368 |
| conv1_2 | 14,340,096 | 15,801,088 | +1,460,992 |
| conv2_1 | 4,841,472 | 6,358,272 | +1,516,800 |
| conv2_2 | 7,585,792 | 9,046,400 | +1,460,608 |

Δεν έγινε αλλαγή στους drivers ή στα προηγούμενα αποτελέσματα για αυτή την καταγραφή.

## 3. Cache working set και δεσμευμένη RAM είναι διαφορετικά μεγέθη

Το TileMind μοντελοποιεί τα δεδομένα που αναφέρονται μέσα σε ένα tile, όχι όλη τη στατικά δεσμευμένη μνήμη. Το packed μοντέλο περιλαμβάνει source X/dY slabs, A/B panels, partial/final output και guard/padding. Το gather μοντέλο περιλαμβάνει X/dY/output και το σχετικό LUT footprint. Δεν πρόκειται για hardware μέτρηση cache residency ή misses.

| Layer | Gather μοντέλο bytes/tile | Packed μοντέλο bytes/tile | Budget |
|---|---:|---:|---:|
| conv1_1 | 1,603,936 | 1,553,452 | 2,097,152 |
| conv1_2 | 2,052,096 | 2,037,312 | 2,097,152 |
| conv2_1 | 2,080,768 | 2,018,432 | 2,097,152 |
| conv2_2 | 1,925,120 | 1,904,896 | 2,097,152 |

Άρα το packed μπορεί να δεσμεύει περισσότερη συνολική RAM αλλά να έχει παρόμοιο ή μικρότερο μοντελοποιημένο working set, επειδή χρησιμοποιεί διαφορετικά tiles. Το full unused LUT που κρατά ο κοινός packed driver δεν προσπελαύνεται από το packed kernel και δεν προστίθεται ως ενεργό kernel footprint. Το setup του μπορεί παρ’ όλα αυτά να επηρεάσει την αρχική cache κατάσταση· δεν υποθέτουμε cold caches.

## 4. Γιατί περισσότερη μνήμη μπορεί να δίνει μικρότερο χρόνο

Το packed δεν εκτελεί το ίδιο indexed gather πριν το GEMM. Στο NCHW packing χρησιμοποιεί συνεχόμενα X loads και strided stores προς B. Το dY πακετάρεται με unit-stride loads/stores. Έπειτα το GEMM χρησιμοποιεί unit-stride loads από τα panels. **Και τα δύο value packings χρεώνονται μέσα στο total**, μαζί με padding, GEMM και combine. Οι offsets-only υπολογισμοί είναι εκτός total, χωρίς packing τιμών πριν το timer.

Το direct gather φορτώνει offsets και X μέσα στο GEMM, ξανά για κάθε output-row block. Στο συγκεκριμένο conv1_2/V1024 candidate, τα K32 χωρίζονται σε δύο cache tiles K16 και το καθένα σε register blocks 13+3. Έτσι τα ίδια λογικά X features γίνονται gather σε τέσσερα row groups. Το ιστορικό packed materializes B μία φορά ανά panel και το διαβάζει σε δύο microkernel row groups των16. Πρόκειται για λογικές επαναλήψεις προσπελάσεων, όχι για μετρημένα DDR bytes.

Το νέο tiled packed conv1_2 επιλέγει TD144 αντί για full D288. Με m1/VLEN1024 χρειάζεται 2*ceil(144/32)=10 vector segments αντί για ceil(288/32)=9. Με m1/VLEN4096 χρειάζεται 2*ceil(144/128)=4 αντί για ceil(288/128)=3. Αυτό τεκμηριώνει επιπλέον vector iterations/tails, αλλά δεν απομονώνει όλο το κόστος και δεν εξηγεί από μόνο του τα timeouts των60s.

Το TileMind ελαχιστοποιεί tile count υπό capacity constraints, όχι μετρημένο execution time. Τα scalar cache tiles μοιράζονται από όλες τις VLEN αρχιτεκτονικές. Για βελτιστοποίηση χρόνου χρειάζεται συνδυασμός cache tiles, SIMD width, LMUL, register-row reuse και tails. Δεν έχει αποδειχθεί ότι η vluxei είναι η αιτία κάθε timeout.

## 5. Παλιό packed και νέο tiled packed

| Layer | Παλιό packed scratch | Νέο tiled packed scratch | Διαφορά |
|---|---:|---:|---:|
| conv1_2 | 1,348,736 | 1,460,800 | +112,064 |
| conv2_2 | 1,460,480 | 1,460,480 | +0 |

Τα παλιά TN1/TN2 ήταν ήδη batch blocking. Ο παραπάνω πίνακας συγκρίνει μόνο A/B/partial scratch, χωρίς driver globals/profiling/alignment.

Πηγές: [machine-readable accounting](memory_accounting.json), [panel kernel](panel_kernel.h), [flow μοντέλο](flow.py), [timing contract](README.md), [actual timing comparison](fpga_single_sweep/board_runs/COMPARISON.md). Οι πλήρεις διαδρομές/hashes των READY και τα ακριβή επιμέρους bytes διατηρούνται στο accounting JSON.

Νέα χωριστή περίπτωση χωρίς το παλιό batch blocking: [packed_full_batch](../packed_full_batch/README.md), με DW_TN32 και κοινό driver.
