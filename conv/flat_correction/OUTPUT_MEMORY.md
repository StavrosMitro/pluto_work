# Μνήμη output: separate και split stores

Ο πίνακας αφορά αποκλειστικά τους buffers του output, για FP32.
Το `separate` κρατά ταυτόχρονα το FLAT stream και το τελικό dense output.
Το `split` γράφει απευθείας στο dense output και δεν δεσμεύει FLAT output buffer.

| Layer / pass | Batch | `split`: output buffers | `separate`: output buffers |
|---|---:|---:|---:|
| conv1_2 forward | 1 | 128 KiB | 264 KiB |
| conv2_2 forward | 1 | 64 KiB | 136 KiB |
| conv1_2 dInput | 32 | 4 MiB | 8,25 MiB |
| conv2_2 dInput | 32 | 2 MiB | 4,25 MiB |

Υπολογισμός, με H=Q=32 για conv1_2 και H=Q=16 για conv2_2:

- Dense output: `N × channels × H × Q × 4` bytes.
- FLAT output: `N × channels × H × (Q+2) × 4` bytes.
- `split`: μόνο dense output.
- `separate`: dense + FLAT output, δηλαδή 2,0625 φορές το dense για πλάτος 32
  και 2,125 φορές για πλάτος 16.

Τα output channels είναι 32 για conv1_2 και 64 για conv2_2, και στα δύο passes.
Χρησιμοποιούνται δυαδικές μονάδες: 1 KiB = 1.024 bytes, 1 MiB = 1.048.576 bytes.

Η συνολική απαίτηση μνήμης του προγράμματος αυξάνεται λιγότερο αναλογικά,
επειδή input, padded input, βάρη και τα κοινά δεδομένα του benchmark υπάρχουν
και στις δύο εκδοχές. Ο πίνακας δεν περιλαμβάνει αυτά τα δεδομένα, stack ή runtime.

Το `separate` προσθέτει ανάγνωση των χρήσιμων στοιχείων από το FLAT stream
και εγγραφή τους στο dense output. Το `split` αποφεύγει αυτή την αντιγραφή,
αλλά προσθέτει slides, μικρότερα stores και αλλαγές VL. Η χωρητικότητα των
buffers δεν αποτελεί μέτρηση κίνησης DRAM ή απόδειξη επιτάχυνσης· η μέτρηση κίνησης DRAM δεν έγινε εδώ.

Η σύγκριση συνολικού χρόνου και απομονωμένων διαδρομών ολοκληρώθηκε για τα PASS
ζεύγη: [αναφορά tradeoff](split_p2_measurements/COMPACTION_TRADEOFF_REPORT.md).
