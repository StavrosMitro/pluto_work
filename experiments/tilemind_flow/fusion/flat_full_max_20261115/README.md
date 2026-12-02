# FLAT: maxfuse με forward, ReLU, compaction και training BN

Μία stock Pluto εκτέλεση ανά layer, FP32 batch32, χωρίς δεύτερο tiling/vector-order probe, tool patches ή FPGA run. Τα input.c περιέχουν στο ίδιο SCoP το ελεγμένο forward+ReLU και affine compaction σε dense D, ακολουθούμενο από BN πάνω στο D. Guards εξαιρούνται από τα στατιστικά.

## conv1_2

[Output C](conv1_2/out.c), [input](conv1_2/input.c), [command](conv1_2/command.json), [audit](conv1_2/AUDIT.json).

Παράγεται κοινός εξωτερικός channel k. Ανά batch sample εκτελούνται bias, convolution, ReLU και μετά fused compaction+BN mean sum. Το compaction έχει έγκυρους y,x bounds και δεν εμφανίζεται η απώλεια guard της παλιότερης επανεισαγωγής generated C. Υπάρχουν 4 pragmas: bias, ReLU και δύο normalization περιοχές. Ο MAC δεν έχει pragma και το spatial t βρίσκεται εσωτερικά του c/r αλλά εξωτερικά της τελευταίας reduction s: απαιτεί στοχευμένο interchange προς innermost t. Compaction+mean παραμένει reduction και ο vector χειρισμός μεταφέρεται στο μελλοντικό RVV στάδιο, χωρίς υποχρεωτικό scalar fission. Δεν έχει ακόμη γραφτεί αυτή η χειροκίνητη προσαρμογή.

## conv2_2

[Input](conv2_2/input.c), [log](conv2_2/pluto.log), [resources](conv2_2/resources.log). Η μετατροπή δεν ολοκληρώθηκε: ο child τερματίστηκε περίπου στα 60 CPU seconds, RSS περίπου 90 MiB, χωρίς out.c, με όριο 1 GiB. Δεν αποτελεί numerical FAIL ούτε απόδειξη ότι η δομή είναι αδύνατη. Δεν αυξήθηκαν τα όρια.

## Verification

3/3 native programs PASS στον coroni, 3 datasets και bounds sanitizer: τα δύο inputs και το παραγόμενο conv1_2 output. Ελέγχθηκαν raw O, ReLU R, dense D, Xnorm/Y, mean/variance/EMA και ευαισθησία των tests σε λανθασμένη ένταξη guards. [Reports](../../../results/fusion/flat_full_max_20261115/CHECKS.json).

Η δοκιμή δεν επιλέγει LLC tiles και δεν παράγει RVV unrolls. Το [run.py](run.py) και το [cases.json](cases.json) καταγράφουν την ακριβή προέλευση και τις εκτελέσεις.
