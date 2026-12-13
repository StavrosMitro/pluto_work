# Sweep μεγέθους γραμμής LLC (L2_V2048, L4_V4096)

2026-12-10 (user): μένουμε σε L2_V2048 με γραμμές 32 / 64 / 128 B και L4_V4096 με 64 / 128 / 256 B.
Τα 64 B (L2) και 128 B (L4) υπάρχουν ήδη (`*_noprobes_20261202`). Νέα builds: 4.

| Bitstream | Γραμμή | LlcNumBlocks | Sets (2 MiB, 8 ways) | Κατάσταση |
|---|---|---|---|---|
| L2_V2048 | 32 B | 4 | 8192 | build |
| L2_V2048 | 64 B | 8 | 4096 | υπάρχει (20261202) |
| L2_V2048 | 128 B | 16 | 2048 | build |
| L4_V4096 | 64 B | 4 | 4096 | build |
| L4_V4096 | 128 B | 8 | 2048 | υπάρχει (20261202) |
| L4_V4096 | 256 B | 16 | 1024 | build |

## Τι δίνει
- Γραμμή = LlcNumBlocks × πλάτος AXI (L2: 8 B, L4: 16 B).
- Κοινές γραμμές 64 B και 128 B και στα δύο: χωρίζει τα lanes (+AXI) από τη γραμμή, σε δύο σημεία.
- Έλεγχος της υπόθεσης για το hang του pool1 fwd NCHW (κολλάει μόνο στα L4): L2@128 B και L4@64 B.

## Βήματα
- [ ] RTL: define `LLC_BLOCKS` στο `target/xilinx/src/cheshire_top_xilinx.sv`. Ορίζει `ret.LlcNumBlocks` πριν
      τον υπολογισμό του `LlcNumLines` (γρ. 226), που ήδη διαιρεί με NumBlocks, άρα η LLC μένει 2 MiB. Default 8
      (`hw/cheshire_pkg.sv:637`). axi_llc: NumBlocks δύναμη του 2, ≥ 2.
- [ ] Makefile: `llc_blocks ?= 8` και `--define LLC_BLOCKS=$(llc_blocks)` στο `deps/ara/cheshire/Makefile:101`.
- [ ] 4 builds στο coroni, ίδια flags με τα noprobes_20261202 (LLC2M, FPUS, χωρίς probes, 50 MHz), γραμμή στο
      όνομα. Έλεγχος timing, RAMB36 (τα tags διπλασιάζονται στα 32 B· σήμερα ~610 / 912).
- [ ] Software: τα ίδια ELF byte προς byte (ο Pluto `--determine-tile-size` δεν ξέρει γραμμή, μόνο cache_size).
      Spike δείγμα ανά VLEN ισχύει. Νέα tags σε worker / collect.py. Να ελεγχθεί ότι το flush της LLC στο
      harness δεν υποθέτει 64 B.
- [ ] Σύνολο kernels: καλύτερο ανά op (27) + μικρό top-N + simple ανά cell, όχι πλήρες sweep.
- [ ] Αργότερα, χωριστά: tiles / aligned ανά γραμμή (`PLUTO_TSS_LINE`), τα σημερινά ELF δεν είναι line aligned.

Κάθε build και board run θέλει έγκριση του χρήστη.
