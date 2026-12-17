# Έξι TileMind μεγέθη: stock Pluto έναντι χειροκίνητου C

Case: ResNet-18 layer4.0.conv1 forward, NHWC, stride 2, N=1, C=256, K=512,
output 7×7. Είσοδος: το διατηρούμενο C από το full-extent probe, με σειρά
`oj,oi,r,s,c,k`. Το `compare.py` είναι πείραμα, όχι νέος production adapter.

## Κοινές ρυθμίσεις

- Δηλώθηκαν στον upstream solver **και οι έξι** διαστάσεις. Δεν ισχυριζόμαστε
  ότι αποτελούν μία νόμιμη κοινή Pluto band.
- Αμετάβλητος upstream solver στο pinned commit· όλα τα arrays στο κοινό
  `read_only_constraint`, χωρίς array-role declarations.
- LLC budget 2.097.152 bytes, χωρίς reserve.
- Υποψήφιοι upstream διαιρέτες και objective ελάχιστου πλήθους tiles.
- Vector policy `none`: δεν προστίθεται VLMAX προτίμηση.
- Footprints: (α) `kernel.byte_boxes`, (β) αυθεντική upstream
  `analyze_array_dimensions`, με όλα τα αναγκαία loop factors παρόντα.
- Η τυχόν διατήρηση ολόκληρων reductions επιβάλλεται ως constraint στο config.
  Δεν αλλάζει κανένα upstream script.

## Πραγματικές επιλύσεις

Σειρά των έξι μεγεθών: **oj, oi, r, s, c, k**.

| Περιορισμοί | Footprint | Solver tiles | Πλήθος tiles | Εκτίμηση bytes |
|---|---|---|---:|---:|
| Όλοι οι άξονες ελεύθεροι | script bounding boxes | 7,7,1,3,256,512 | 3 | 1.872.896 |
| Όλοι οι άξονες ελεύθεροι | upstream TileMind | 7,7,1,3,256,512 | 3 | 1.823.744 |
| r,s,c ολόκληρα | script bounding boxes | 7,7,3,3,256,128 | 4 | 1.435.136 |
| r,s,c ολόκληρα | upstream TileMind | 7,7,3,3,256,128 | 4 | 1.656.320 |

Και οι τέσσερις επιλύσεις είναι Optimal και συμφωνούν με την απαρίθμηση.
Στην ελεύθερη περίπτωση υπάρχει και ισοδύναμο optimum `7,7,3,1,256,512`.
Επομένως δεν αποδίδουμε διαφορετική επιλογή μεταξύ ισοδύναμων λύσεων σε καλύτερο
footprint. Εδώ και τα δύο μοντέλα επέλεξαν το ίδιο συγκεκριμένο optimum.

Το σενάριο ολόκληρων reductions αντιστοιχεί στη σημερινή δυνατότητα του
`conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto2rvv.py` και επιτρέπει στο χειροκίνητο baseline μία αρχική
ανάγνωση/τελική εγγραφή ανά scalar output για όλο το reduction. Δεν αποτελεί
ισχυρισμό ότι κάθε δυνατός output-stationary αλγόριθμος απαγορεύει reduction tiles.

## Τι έκανε το stock Pluto στο αναδιατεταγμένο C

Δόθηκαν αυτούσια και τα έξι μεγέθη. Ο tiler επέλεξε την εξωτερική band
`oj,oi,r`, όπως καταγράφεται στα logs.

- Ελεύθερη περίπτωση: μόνο το r κόβεται, άρα οι πραγματικές διαστάσεις του
  παραγόμενου C συμφωνούν με τις επιλεγμένες. Τα s,c,k ήδη ήταν ολόκληρα.
- Ολόκληρα reductions: το Pluto δεν εφαρμόζει το `Tk=128`. Το k παραμένει 512
  και η έξοδος είναι ουσιαστικά untiled. Το bounding-box footprint της πραγματικής
  εκδοχής είναι 5.049.344 bytes, αντί για 1.435.136 του ζητούμενου tile.

Το πεδίο `all_six_tiles_applied` στα αρχικά JSON ελέγχει ισότητα της τελικής
εξάδας effective sizes. Δεν σημαίνει ότι ο Pluto parser κατανάλωσε έξι first-level
μεγέθη: στην ελεύθερη περίπτωση τα τρία εκτός band συμπίπτουν με τα πλήρη extents.

Αρχεία για την upstream-footprint εκδοχή με ολόκληρα reductions:

- `whole_reductions/tilemind/tile.sizes`: η πραγματική έξοδος του TileMind.
- `whole_reductions/tilemind/pluto/out.c`: stock Pluto πάνω στο αναδιατεταγμένο C.
- `whole_reductions/tilemind/manual/manual.c`: χειροκίνητη εφαρμογή και των έξι
  μεγεθών, με εξωτερικό `kT += 128` και scalar partial accumulator.

## Έλεγχος με το αρχικό loop order — χωρίς manual tiling στην παραγωγή

Χρησιμοποιήθηκαν τα ίδια επιλεγμένα μεγέθη σε αρχικό C με σειρά `k,oj,oi,r,s,c`.
Το `tile.sizes` αναδιατάχθηκε αντίστοιχα σε **128,7,7,3,3,256**.

Το stock Pluto εφάρμοσε το k tile 128 και το intratile optimization μετέφερε
τον εσωτερικό k για vectorization. Η νέα έξοδος βρίσκεται στο
`whole_reductions/tilemind/pluto_original_order/out.c`.
Πέρασε native έλεγχο και έγινε δεκτή από τον υπάρχοντα reader
`conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto2rvv.py:parse(...,128)`, χωρίς εκτέλεση του generator main.
Δεν παράχθηκαν ή ελέγχθηκαν νέα RVV binaries.

## Επίπεδο επαλήθευσης

Τα τέσσερα Pluto/manual ζεύγη και ο επιπλέον original-order έλεγχος πέρασαν τον
υπάρχοντα checker: 25.088 outputs, μηδέν λάθη, `checksum 97.0 reference 97.0`.
Τα δεδομένα είναι οι υπάρχοντες μικροί ακέραιοι FP32 του harness.
Η ελεύθερη αναδιάταξη reduction tiles μπορεί να αλλάζει τη σειρά αθροίσματος
για γενικά FP δεδομένα. Δεν μετρήθηκαν χρόνοι/cycles, Spike ή board.

Το ενεργό frontend δεν άλλαξε από αυτό το πείραμα. Στο συγκεκριμένο case
η upstream footprint έκφραση αρκεί για τα ίδια tile sizes, αλλά αυτό δεν είναι
καθολική επικύρωση για όλα τα convolution/fused kernels.

Πλήρη στοιχεία: `results.json`, `provenance.json`, ανά-case `model.json`,
`ilp_params.py`, `tilemind.log`, `comparison.json`, Pluto commands/logs και
native build/check logs. Όλος ο πρόσθετος κώδικας της σύγκρισης βρίσκεται εδώ
στο `runs/`· δεν προστέθηκε νέο production code ή patch στα εργαλεία.
