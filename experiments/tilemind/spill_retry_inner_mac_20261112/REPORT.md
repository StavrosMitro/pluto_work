# Scalar spilling: διάγνωση και μικρότερο unroll

Πιλοτικός έλεγχος τριών kernels στον coroni, όχι σάρωση ολόκληρης της συλλογής.
Στο conv1_1 NHWC dInput το Un3/Uh3/Uw3 είχε 150 στατικά scalar spill/reload
sites στα innermost MAC blocks. Μείωση του μεγαλύτερου αριθμητικού factor
(σε ισοπαλία ο πρώτος στη σειρά του manifest) δίνει Un2/Uh3/Uw3:
0 sites στα innermost MAC blocks, αλλά 2030 συνολικά sites μέσα σε loop blocks.
Δεν εξαφανίστηκαν όλα τα spills και δεν μετρήθηκε επιτάχυνση.

Οι accumulators μειώθηκαν από27 σε18, το peak VRF από29 σε20 registers.
Ίδια cache tiles, LMUL, VLEN και db schedule. Το νέο block δεν απαιτείται να
είναι maximal ως προς το vector register budget. Δεν αντικαταστάθηκε ο αρχικός
kernel: κρατάμε νέο υποψήφιο και τον σημειώνουμε για επαναμέτρηση.

Ο νέος kernel πέρασε full-output native και Spike στο VLEN512:98304outputs,
bad=0. Τα δύο FLAT controls είχαν0 inner-MAC spill sites και δεν τροποποιήθηκαν.
Δεν έγιναν FPGA εκτελέσεις ούτε νέα padding/rotation/compaction measurements.

Ο scanner χρησιμοποιεί τα LLVM FoldedSpill/Reload και loop-depth annotations,
όχι μετρήσεις εκτέλεσης. Αν δεν υπάρχουν loop annotations, δεν δηλώνει επιτυχία
της αυτόματης μείωσης. Δεν αποδίδει αιτία σε συγκεκριμένο source loop: η επιλογή
του μεγαλύτερου factor είναι ρητά ευρετική. Δεν εφαρμόστηκε scalar hoisting.

[Νέος RVV κώδικας](conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/step1_un2_uh3_uw3_uv1/rvv.c) ·
[Έλεγχοι](conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/result.json) ·
[Λίστα επαναμέτρησης](needs_remeasure.json).

Script: conv/minivggnet/_shared/tilemind_suite/spill_retry.py.
Παράμετροι του pilot: --repair --trigger inner-mac --max-steps12 --jobs3.
Το --trigger all-loops είναι αυστηρότερη εναλλακτική· δεν προτείνεται τυφλή
μείωση μέχρι να εξαφανιστεί κάθε επαναλαμβανόμενο stack access. Στην αρχική
διερευνητική αλυσίδα η περαιτέρω μείωση δεν βελτίωνε μονοτονικά τα inner spills.

**Πολιτική FPGA:** μετράμε και τον αρχικό με spills και τον μειωμένο.
Η λίστα περιλαμβάνει και τους δύο στο ίδιο comparison_group.
Η τελική επιλογή γίνεται αποκλειστικά από μετρημένους κύκλους με ίδια δεδομένα,
bitstream και timing scope· δεν υποθέτουμε ότι λιγότερα spills σημαίνουν ταχύτερο kernel.
