# conv2_2, pluto_flow: μετρήσεις στο board

Από το `experiments/pluto_flow/conv2_2_board/collect.py`, που ξανατρέχει όσο προχωρά το sweep στον coroni (κανόνες:
[README του board](../../../experiments/pluto_flow/conv2_2_board/README.md)).

- `fpga_measurements.csv`: μία γραμμή ανά εκτέλεση. `cycles` = total του harness (padding + kernel + compaction),
  dataset 0, N=32. Χωριστά `kernel_cycles`, `padding_cycles`, `compaction_cycles`, `bad`, `seconds` (μέχρι το τέλος, ανάλυση 1 s),
  `timeout_s`. Το NUMERICAL_FAIL κρατά τους κύκλους του.
- Τα `measurements.csv` των κελιών (`conv/pluto_flow/minivggnet/conv2_2/<cell>/`) παίρνουν `fpga_status`/`arch`/`cycles`,
  μία γραμμή ανά παραλλαγή και bitstream.
- `fpga/runs/<bitstream>/<cell__variant>/`: `status.json` και `result.txt` κάθε εκτέλεσης (αποδεικτικά). `fpga/runs/results.csv`: το log του worker.
- Bitstreams: L2_V1024, L4_V2048, L2_V4096. Το L4_V512 δεν μετρήθηκε (απόφαση χρήστη, 2026-12-03).
- `legacy_scalar_padding_20261203/`: το πρώτο sweep (873 runs, scalar padding, προετοιμασία βαρών μέσα στη μέτρηση),
  πριν από το νέο build της 2026-12-03. Δεν συγκρίνεται με τα νέα. Τα CSV στη ρίζα έχουν μόνο το νέο sweep.
- **Reduction cells (`dWeights_reduction_NCHW`, `dWeights_reduction_flat`), από 2026-12-04 22:08 UTC (απόφαση χρήστη):** τρέχουν
  μόνο οι `*_grouped_sp` παραλλαγές (358 tasks στα 3 bitstreams), με timeout 75 s και από τις 22:23 UTC 35 s. Ένα TIMEOUT με us=1
  ξανατρέχει μία φορά με 75 s, και το παλιό run μένει στο `fpga/runs` του coroni κάτω από `timeout35s_20261204/`.
  - Είναι το καλύτερο είδος στη θεωρία και στα 201 πρώτα runs του L2_V1024. Το καλύτερο grouped_sp ήταν 1183 M (NCHW) και 537 M
    (FLAT) κύκλοι kernel, έναντι 1887 M / 885 M του καλύτερου plain. Κατά διάμεσο ήταν 0,92× το grouped με το ίδιο block.
  - Οι plain και grouped έχουν μετρηθεί μόνο στο L2_V1024, όσες είχαν τρέξει μέχρι τότε. Οι υπόλοιπες μένουν `NOT_RUN`.
  - Οι grouped/grouped_sp με us≥2 (με `vfslide1down` υπό `tu`) κολλάνε στο board και γράφονται TIMEOUT. Είναι 181 από τα 358.
  - Το `simple` μετρήθηκε σε όλα τα bitstreams, με έλεγχο.

## dInput: packing_cycles=0 (2026-12-10)

**Διόρθωση ερμηνείας (2026-12-10).** Σε όλα τα board runs dInput του `pluto_flow` με `timing_scope=prepacked` το `packing_cycles` είναι 0: conv2_2 1.276, conv2_1 1.195 και conv1_2 1.301 γραμμές, όλες PASS. Το harness καλούσε τα `prepare_dinput_weights`/`pad_dO_data` μέσω weak αναφορών που διαβάζονται από το `.got`. Στο FPGA το `.got` βρίσκεται μετά το `.bss` και μηδενίζεται από τη `main()`, οπότε ο έλεγχος για 0 έπεφτε στο fallback. Το packing των βαρών έτρεξε επομένως **μέσα στο `padding`** και άρα μέσα στο `cycles`/total, όχι πριν από το χρονομετρημένο διάστημα. Η ετικέτα `prepacked` σε αυτές τις γραμμές δεν σημαίνει ότι το packing έμεινε εκτός χρόνου. Οι πρωτογενείς μετρήσεις μένουν όπως είναι. Ο collector του `pluto_coalesced_flow` βάζει `timing_note` σε τέτοιες γραμμές. Το harness του `pluto_coalesced_flow` χρησιμοποιεί weak ορισμούς και άμεσες κλήσεις, και στον Spike μετρά ξανά χωριστό packing.
