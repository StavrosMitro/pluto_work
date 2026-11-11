# TODO

Ένα αρχείο ανά θέμα. Κάθε αρχείο λέει τι υπάρχει, τι μένει και με ποια σειρά.
Όταν κλείνει ένα θέμα, σημειώνεται εδώ ως «κλειστό» με ημερομηνία.

| Θέμα | Αρχείο | Κατάσταση |
|---|---|---|
| Fusion conv → ReLU → BN → MaxPool → Dropout (training forward) | [fusion.md](fusion.md) | Σε παύση από 2026-11-05 |
| FC1 του MiniVGGNet (4096 → 512, batch 32): forward και dW, flags του Pluto | [fc.md](fc.md) | Σε εξέλιξη: απλό RVV PASS, μένουν τα flags (second-level-tile, dfp, rar+lastwriter, cache-size) και το script με unrolls |
| Stride 2 NHWC με tiling στο k, ResNet-18 layer4.0.conv1 | [nhwc_s2.md](nhwc_s2.md), prompt: [nhwc_s2_prompt.md](nhwc_s2_prompt.md) | Έτοιμο για board (2026-11-05): Pluto tile.sizes, 204 Spike PASS, packed/RSCK, full + short binaries |
| Tile sizes με TileMind χωρίς patches | [tilemind.md](tilemind.md) | 2026-11-11:18 cases,128 κοινά kernels χωρίς vXXX +4.446 dependent folders,69 native/Spike samples και20 portability checks έωςVLEN4096· [report](../tss/tilemind/minivgg/README.md)· μένουν execution selection/LMUL policy και board measurements |
| Αυτόματο tiling με το μοντέλο v3.1 (crash + sets/ways + vector) | [tss.md](tss.md) | v3.1 (2026-11-07): bug διορθώθηκε, αποδείξεις και tests· μένουν aligned(128) στα builds, LINE=128 για L4, scripts και board |
| FLAT fwd / dInput: επαναμέτρηση μόνο των unrolls που εμφανίζονται στα plots | [flat_remeasurement.md](flat_remeasurement.md), [κατάλογος](flat_remeasurement.csv) | Εκκρεμεί (2026-11-11): δύο εκδοχές compaction (χωριστό vector copy / απευθείας σπαστά stores), σύγκριση στα επιλεγμένα kernels/bitstreams με ίδιο συνολικό timing scope |
