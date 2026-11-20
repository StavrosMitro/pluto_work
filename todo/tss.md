# Αυτόματο tiling με το μοντέλο v3.1

Φάκελος: [tss/](../tools/pluto_tss/README.md) (ανάλυση, διόρθωση, αποδείξεις, αποτελέσματα). Γράφτηκε 2026-11-07.

## Τι έχει γίνει

- Ακριβής αιτία του crash και όλα τα bugs του stock μοντέλου, με αποδείξεις (gdb, `--moredebug`, brute force).
- v3.1 (`artifacts/tss/bin/polycc`):
  - bounding box ανά πίνακα με ISL;
  - ακριβή offsets αρχής των tiles (διόρθωση του bug της κριτικής: `A[i+1]` έδινε 7/7 αντί για 8);
  - lines ανά set, συντηρητικό όριο για άγνωστο layout, `PLUTO_TSS_ALIGN`;
  - αναζήτηση με απόδειξη μέσα στην οικογένεια, statuses FIT / NO_FIT / NOT_EVALUATED.
- Δεύτερη κριτική: η μέτρηση lines μετρούσε μια line μία φορά ανά σειρά του box. Δεν υποεκτιμούσε, αλλά έσπαγε τη
  μονοτονία και έδινε λάθος `proven`. Διορθώθηκε στο `src/tss_lines.h`, με unit test απέναντι σε brute force
  (`tools/test_lines.cpp`).
- 15 cases: ίδιες επιλογές με το v3, μοντέλο = πραγματικό σε κάθε πίνακα (ανεξάρτητη μέτρηση σε όλα τα tiles).
- Τα FC binaries του board έχουν τα tiles του **stock**: forward 11 και dW rar 35 lines/set, με ή χωρίς alignment.
- `experiments/fpga/fc_aligned`: τα ίδια FC images με `aligned(128)`. Ελέγχθηκε στο ELF ότι κάθε διεύθυνση δίνει
  `% 128 == 0`. Δεν έγινε deploy.
- Συνθετικά tests (μοντέλο ≥ πραγματικό) και αναζήτηση έναντι εξαντλητικής: `tools/pluto_tss/tests`.
- Board: bare-metal M-mode (χωρίς μετάφραση), γεωμετρία LLC ανά bitstream, ψευδοτυχαία αντικατάσταση. Οι πίνακες
  στα FC ELF **δεν** είναι σε αρχή line (offset 16/48/20 B).

## Τι μένει, με αυτή τη σειρά

1. **Μέτρηση στο board** (χρήστης) των τριών παραλλαγών:
   - `experiments/fpga/fc_initial`, το σημείο αναφοράς;
   - `experiments/fpga/fc_aligned`, μόνο alignment;
   - `experiments/fpga/fc_v31`, alignment και tiles του v3.1. Χτισμένα 2026-11-07, Spike 312/312, ELF `% 128 == 0`, 7
     lines/set.

   Λίστα runs: `fc_v31/run_list.csv`. Χρειάζεται runner για τα νέα images: το `fc_initial/run.py` χτίζει και
   τρέχει μόνο τα δικά του. Maxfuse με tiles του v3.1: θέλει αλλαγή στο `unroll_fused.py`.
2. Στα L4 (AXI128) bitstreams η line είναι 128 B: `PLUTO_TSS_LINE=128` (βλ. `results/pluto_tss/runs_v31_l4`).
3. Τα tiles του v3.1 στα scripts που κάνουν vectorization/unroll: FC (`fc/minivggnet/_shared/unroll.py` με `k/512`, ή `p/32, i/512,
   k/512` στο rar), conv dW (`4,4,3,3,8`), dInput identity (`t` ολόκληρο). Spike, και μετά board από τον χρήστη:
   v3.1 έναντι των σημερινών χειροκίνητων tiles. Καμία υπόσχεση ταχύτητας πριν από αυτό.
4. `PLUTO_TSS_VLMAX` ανά διαμόρφωση (LMUL·VLEN/32) όπου το vector loop είναι μακρύτερο από 512 (Flat dInput `t`).
5. Αν το script κάνει vector άλλο loop από αυτό του Pluto (π.χ. k-SIMD σε RSCK), το v3.1 πρέπει να ξέρει ποιο loop
   να προστατέψει: σήμερα προστατεύει μόνο το vector loop του Pluto.
6. nhwc_s2: `NO_FIT` μέσα στην οικογένεια με budget 7. Επιλογές που δεν αξιολογήθηκαν:
   - `PLUTO_TSS_RESERVE=0` (8/8);
   - tiling του `c` (θέλει το `c` μέσα στην band);
   - layout ή padding του `W`;
   - packing (όπως ήδη).

   Να κριθούν στο board.
7. Προαιρετικά: ο κώδικας εξαγωγής του index (tag store/splitter) του `axi_llc`, στην έκδοση του bitstream, και
   build logs των 2 MiB bitstreams, για να επαληθευτεί η γεωμετρία (σήμερα είναι παράγωγο του κανόνα).
