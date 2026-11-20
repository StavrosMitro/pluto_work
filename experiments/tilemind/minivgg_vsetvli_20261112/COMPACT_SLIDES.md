# Compact slides — 12 Νοεμβρίου 2026

Αντικαταστάθηκαν στις ενεργές manifests και στους καταλόγους 40 FLAT forward/dInput
παραλλαγές m8: `_ld` → `_sc`. Τα παλιά files διατηρούνται μόνο στο history/loads_before_compact_slides.
Ίδια cache tiles, scalar source hashes και multidimensional/strip unroll factors.

Το sc χρησιμοποιεί ένα προσωρινό vector group και in-place vfslide1down.vf.
Ανά οριζόντια τριάδα φίλτρου: ένα πλήρες vector load, δύο slides και δύο scalar
loads για τα εισερχόμενα στοιχεία, αντί τριών πλήρων vector loads.
Δεν αλλάζει η θέση των output loads/stores ούτε η διαχείριση full/tail VL.

Έλεγχοι στον coroni: 6 regression tests PASS, και οι 40 sources compiled,
12 νέα full-output native checks και 12 νέα Spike checks PASS. Δεν έγινε board run.
Στο ενεργό σύνολο διατηρούνται συνολικά 58 valid native και 58 valid Spike checks:
από τα προηγούμενα 50, τέσσερα ανά κατηγορία αντικαταστάθηκαν και προστέθηκαν 12.
Τα παλιά checks διατηρούνται χωριστά ως superseded, χωρίς να μετρούν ως νέα.

Αυτή η διόρθωση αφορά το slide fallback, όχι scalar reuse, scalar spilling ή
ανεξάρτητη απαρίθμηση compact/pipeline schedules.

[Αλλαγές και hashes](compact_slides_changes.json) · [Ενεργός κατάλογος](INDEX.md).
