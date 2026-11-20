# Cache hits/misses: LLC (ILA) και L1 (HPM), tiled και untiled

Κατάσταση 2026-11-19: **Φάση 1 έτοιμη, περιμένει έγκριση.** Φάκελος εργασίας: [experiments/cache_counters_20261119](../experiments/cache_counters_20261119/README.md).
Prompt: [cache_counters_prompt.md](cache_counters_prompt.md). Κανένα build, κανένα board access μέχρι τώρα.

## Αποφάσεις που περιμένουν τον χρήστη (μετά τη Φάση 1)
1. Πλήθος images: 360 υποχρεωτικά (L2_V1024 98, L4_V2048 100, L4_V4096 64, L2_V4096 98). Να μπουν και τα 8 προαιρετικά BN NHWC forward `simple`;
2. L4_V4096 έχει 11 slots χωρίς μέτρηση στο board αυτού του bitstream. Proxy με τον νικητή του L2_V4096 (≈ +26 images) ή παραλείπονται;
3. Μηχανισμός συγχρονισμού: quiet windows με προσωρινά Q_PRE=4 s, Q_POST=8 s (οριστικοποίηση μετά το pilot, όταν μετρηθεί ο χρόνος ενός ILA snapshot).
   Εναλλακτική μόνο αν αποτύχει: νέα bitstreams με σήμα-σημάδι.
4. Untiled δίδυμα που δεν υπάρχουν με τα υπάρχοντα scripts: 3 packed dW, fc1 dInput. Μένουν μόνο tiled;
5. Tiled harness για conv (36 ζεύγη) και fc (12): untiled harness + tiled kernel (`DERIVED`), με έλεγχο κύκλων ±3 %.

## Επόμενα βήματα
Φάση 2 harness → Φάση 3 build/Spike στον coroni (≤ 3 GB, 30 jobs) → Φάση 4 host/ILA script + tests → Φάση 5 `RUN_PLAN.md`, `READY.json`.
Πρώτη συνεδρία board: pilot + null-kernel ανά bitstream, έλεγχοι H1–H7 του DESIGN.md §6, εκτίμηση 25–35 min.
Πλήρης ουρά ≈ 3–4 ώρες (L2_V1024, L4_V2048, L4_V4096, L2_V4096).
