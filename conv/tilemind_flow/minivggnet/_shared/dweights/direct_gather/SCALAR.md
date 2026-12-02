# Generic scalar βάση για indexed dWeights

Τα [scalar.c](scalar.c) και [scalar.h](scalar.h) δεν περιέχουν RVV ή assembly.
Η γεωμετρία υποστηρίζει C, ανεξάρτητα input/output H/W, rectangular filters,
stride και dilation. Το input είναι ήδη padded NCHW, το dY dense NCHW και
η έξοδος KCRS. Δεν κατασκευάζονται packed activation ή gradient matrices.

Παράδειγμα conv2_1:

```c
dw_geometry geometry = {
  .channels=32, .input_h=18, .input_w=18,
  .output_h=16, .output_w=16, .filter_h=3, .filter_w=3,
  .stride_h=1, .stride_w=1, .dilation_h=1, .dilation_w=1
};
dw_layout layout;
/* Έλεγχος επιστρεφόμενων τιμών και allocation από τον caller. */
dw_scalar_layout(&geometry, &layout);
/* offsets: layout.offset_count uint32_t entries, μία φορά ανά geometry. */
dw_scalar_offsets(&geometry, offsets, layout.offset_count);

/* Κάθε training step: τρέχον padded Xp και dY. */
dw_scalar_indexed(&geometry, 32, 64, Xp, dY, offsets, dW);
```

Η κατασκευή των offsets και ο υπολογισμός dWeights επιστρέφουν 0 σε επιτυχία
και -1 για μη έγκυρες διαστάσεις, αριθμητική υπερχείλιση ή υπέρβαση του u32
byte-offset range. Οι callers πρέπει να ελέγχουν τις επιστροφές. Τα buffers
πρέπει να έχουν τις χωρητικότητες του header και να μην επικαλύπτονται.
Ο kernel μηδενίζει το dW εσωτερικά και ξαναϋπολογίζει ολόκληρο το gradient.
Δεν εφαρμόζεται averaging, bias, rotation, update ή threshold.

Το offsets table είναι `[output_h*output_w][C*R*S]`, CRS feature order.
Περιέχει byte displacements από την αρχή μίας padded εικόνας· επαναχρησιμοποιείται
σε κάθε batch image με αλλαγή της βάσης και σε κάθε step με νέες activations.

Οι δύο υπολογιστικές εκδοχές είναι:

- `dw_scalar_indexed`: βρόχοι `oc → batch → q → feature`, προσπέλαση X μέσω
  offsets. Αυτός είναι ο αλγόριθμος του μελλοντικού gather kernel.
- `dw_scalar_affine`: ίδια μαθηματική πράξη με βρόχους
  `oc → batch → h → w → c → r → s` και αναλυτικές source coordinates.
  Η εξειδίκευση αυτής της περιγραφής σε σταθερό shape/arrays θα δώσει το affine
  SCoP για Pluto. Το γενικό C με runtime struct δεν χαρακτηρίζεται ήδη Pluto input.

Το tiling πρέπει να κρατήσει το seed πριν από την πρώτη reduction tile και
να συσσωρεύει σωστά τα υπόλοιπα tiles. Το RVV lowering αντικαθιστά την
indexed φόρτωση με index-vector load και vluxei, με reuse σε output-row unrolls.
Το footprint αφορά πραγματικά X, dY, LUT και dW, και το register budget
περιλαμβάνει το index group. Δεν χρησιμοποιούνται τα παλιά packed-B footprints.

Το [check_scalar.py](check_scalar.py) συγκρίνει και τις δύο εκδοχές με
ανεξάρτητες FP64 NumPy contractions για δύο bounded-integer datasets:
όλα τα outputs των τεσσάρων πλήρων N32 layer shapes, rectangular stride/dilation
και 1×1 περίπτωση. Ελέγχει output/LUT guards, επαναχρησιμοποίηση LUT με νέα X/dY,
ανεπαρκή LUT capacity και απορρίψεις μη έγκυρης γεωμετρίας/u32 range.
Δεν αποτελεί γενική απόδειξη FP32 bitwise ισοδυναμίας μετά από αλλαγή reduction order.
