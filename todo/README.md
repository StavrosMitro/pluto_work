# TODO

Ένα αρχείο ανά θέμα. Κάθε αρχείο λέει τι υπάρχει, τι μένει και με ποια σειρά.
Όταν κλείνει ένα θέμα, σημειώνεται εδώ ως «κλειστό» με ημερομηνία.

| Θέμα | Αρχείο | Κατάσταση |
|---|---|---|
| pluto_coalesced_flow σε conv2_1/conv1_2/conv1_1, board, packing dInput του pluto_flow | [coalesced_layers.md](coalesced_layers.md) | 2026-12-10: 4 layers χωρίς πλακέτα· ανοιχτό: packing=0 στις dInput μετρήσεις του pluto_flow |
| pluto_coalesced_v2_flow: αλλαγές ανά kernel, επιλογή runs, σύγκριση με baselines | [coalesced_v2/README.md](coalesced_v2/README.md) | 2026-12-15: υλοποιήθηκε, sweep στο board 885/885, τρέχει το lean (αλλαγή 7)· ανοιχτά: conv1_2 dW `uk=1` (k-fast > 2 MiB), μετρική, top-1/top-3 |
| Fusion conv → ReLU → BN → MaxPool → Dropout (training forward) | [fusion.md](fusion.md) | Σε παύση από 2026-11-05 |
| FC1 του MiniVGGNet (4096 → 512, batch 32): forward και dW, flags του Pluto | [fc.md](fc.md) | 2026-12-07: pluto_flow batch 32, fc1/fc2 σε όλα τα bitstreams (L2_V1024, L4_V2048, L2_V4096, L2_V2048, L4_V4096), 2026-12-09: 966/966 PASS, συλλέχθηκαν (`results/pluto_flow/fc`)· Σε εξέλιξη: απλό RVV PASS, μένουν τα flags (second-level-tile, dfp, rar+lastwriter, cache-size) και το script με unrolls |
| Stride 2 NHWC με tiling στο k, ResNet-18 layer4.0.conv1 | [nhwc_s2.md](nhwc_s2.md), prompt: [nhwc_s2_prompt.md](nhwc_s2_prompt.md) | Έτοιμο για board (2026-11-05): Pluto tile.sizes, 204 Spike PASS, packed/RSCK, full + short binaries |
| Tile sizes με TileMind χωρίς patches | [tilemind.md](tilemind.md) | 2026-11-11:18 cases,128 κοινά kernels χωρίς vXXX +4.446 dependent folders,69 native/Spike samples και20 portability checks έωςVLEN4096· [report](../conv/minivggnet/_shared/tilemind_suite/README.md)· μένουν execution selection/LMUL policy και board measurements |
| Αυτόματο tiling με το μοντέλο v3.1 (crash + sets/ways + vector) | [tss.md](tss.md) | v3.1 (2026-11-07): bug διορθώθηκε, αποδείξεις και tests· μένουν aligned(128) στα builds, LINE=128 για L4, scripts και board |
| End-to-end MiniVGGNet batch 32 (fwd+bwd), NCHW / NHWC / MIX × L2_V1024 / L4_V2048, Spike | [e2e_minivggnet.md](e2e_minivggnet.md), draft επιλογή: [selection_draft.csv](../networks/minivggnet_e2e/selection_draft.csv) | 2026-11-18: σχέδιο + πρόχειρη επιλογή από board μετρήσεις· κενά: BN NHWC (G1), fc2 dIn (G2), db (G3)· αποφάσεις Α1–Α6 |
| Cache hits/misses (LLC μέσω ILA, L1 μέσω HPM) για καλύτερα tiled + untiled kernels, 4 probe bitstreams | [cache_counters.md](cache_counters.md), prompt: [cache_counters_prompt.md](cache_counters_prompt.md) | 2026-11-19: Φάση 1 έτοιμη (360 images, DESIGN), περιμένει έγκριση· bitstreams `*_probes-llc_20261118` έτοιμα (timing OK, όχι board) |
| Sweep γραμμής LLC: L2_V2048 32/64/128 B, L4_V4096 64/128/256 B | [cache_line_sweep.md](cache_line_sweep.md) | 2026-12-10: σχέδιο· 4 νέα builds, ίδια ELF· δεν έχει ξεκινήσει |
| FLAT fwd / dInput: διόρθωση compaction και επαναμέτρηση | [flat_remeasurement.md](flat_remeasurement.md), [διάγνωση](../docs/conv/FLAT_SPLIT_NP2_BUG.md) | 2026-11-12: ανοιχτό για μελλοντική διερεύνηση· ίδιο P2 baseline TIMEOUT→PASS παρότι fresh PL και στις δύο φάσεις· ελεγχόμενο placement baseline 2 PASS / relocated 2 TIMEOUT· να ελεγχθούν DDR readback και φάση διακοπής |
