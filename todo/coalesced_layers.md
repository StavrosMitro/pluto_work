# pluto_coalesced_flow: conv2_2, conv2_1, conv1_2, conv1_1 και board

## Τι υπάρχει (2026-12-10, μετά το audit)

- 4 layers / 41 κελιά. Ο `generate_unrolls.py` ελέγχει αυστηρά το schedule (και το `fwd/FLAT`) πριν γράψει οτιδήποτε·
  νέοι RVV emitters (hoisting, πραγματικό double buffering, horizontal χωρίς `vfslide1down`). Αναφορές:
  `conv/pluto_coalesced_flow/minivggnet/<layer>/COALESCING_AND_REDUCTION.md`, logs στο
  `conv/pluto_coalesced_flow/investigation/validation_audit/`.
- Builder (`experiments/pluto_coalesced_flow/conv2_2_board/build.py`) για όλα τα layers, cache των expected blobs με hashes,
  Spike verdicts με hashes πηγής/harness/expected· ο collector δέχεται verdict μόνο με ίδια hashes.
- coroni: `~/pluto_work_runs/pluto_coalesced_audit_20261210/out/<layer>` — 41 simple images, Spike 164/164 (4 VLEN),
  dry run 44+44+44+32 = 164 board tasks. Δεν έτρεξε τίποτα στην πλακέτα.
- Το παλιό `~/pluto_work_runs/pluto_coalesced_conv2_2_20261210/out_simple_v2` είναι πριν από το audit (άλλα hashes).

## Ανοιχτό: packing των dInput στις μετρήσεις του pluto_flow

Τα PASS dInput runs του `results/pluto_flow/{conv2_2,conv2_1,conv1_2}` έχουν `packing_cycles=0` με `timing_scope=prepacked`·
το packing είναι μέσα στο `padding` και στο total (weak αναφορές = 0 στο FPGA). Σημειώθηκε στα README, τα raw δεδομένα
μένουν. Μένει απόφαση: ξαναμέτρηση ή μόνο σημείωση.

## Μένει

1. Board runs (μόνο με ρητή εντολή χρήστη): `worker_coroni.py --build out/<layer> --runs <runs> --variants simple --execute`,
   μετά unrolls.
2. Επιβεβαίωση στην πλακέτα ότι τα νέα `grouped_sp` (χωρίς `vfslide1down`) δεν κολλάνε (βλ. dw-reduction hang).
3. `fwd/FLAT`: κρατά τους αρχικούς emitters του pluto_flow· το `sp` κάνει prefetch μόνο μέσα σε γραμμή.
4. Build των unrolls (όχι μόνο simple) για τα 4 layers όταν ζητηθούν board runs.
