# vggnet_fwd: τα μετρημένα forward kernels μέσα σε ολόκληρο MiniVGGNet

Ερώτημα: δίνουν ο compiler και το hardware άλλα αποτελέσματα όταν οι καλύτεροι forward
kernels των conv1_2/conv2_2 γίνονται compile και τρέχουν μέσα σε πλήρες δίκτυο, αντί για
το απομονωμένο harness του `fpga/`;

[Απλό plot: standalone vs μέσα στο training](../../results/conv/vggnet_fwd/results/plots/TRAINING_VS_STANDALONE.md)
([PNG](../../results/conv/vggnet_fwd/results/plots/FORWARD_TRAINING_VS_STANDALONE.png), [PDF](../../results/conv/vggnet_fwd/results/plots/FORWARD_TRAINING_VS_STANDALONE.pdf)).

- **Δίκτυο:** αντίγραφο του `~/ara/apps/vggnet` (fp32) στο `src/`, variant full
  (C1=32, C2=64, FC1=512), training από He init, batch 2, 1 step, χωρίς eval. Γίνεται compile
  ολόκληρο το step. Οι κύκλοι τυπώνονται μετά το forward και ο πυρήνας σταματά (reset) εκεί,
  ενώ τρέχει το backward (`board.py run`: polling στο flag 0x5FFFF020, όχι στο console).
  Το conv2 είναι το conv1_2 (32→32, 32×32) και το conv4 το conv2_2 (64→64, 16×16).
- **12 δίκτυα** = 4 bitstreams (L2_V256, L2_V1024, L4_V512, L4_V2048) × 3 layouts
  (Flat, NCHW, NHWC = NCHWc με B=C=K). Σε καθένα μπαίνει ο rank-1 kernel του bitstream από
  το `fpga/results/top5_kernel_measurements.csv` (`selection.json`).
- **Χρονομέτρηση ανά εικόνα** (`fence; csrr cycle`, όπως στο harness): padding → kernel →
  compaction (μόνο Flat). Καταγράφονται χωριστά pad, kernel, compaction και σύνολο. Οι αλλαγές
  layout NCHW↔NHWC, το packing βαρών και το αντίγραφο εξόδου του NCHW είναι εκτός χρόνου.

## Ροή

```sh
python3 make_nets.py            # nets/<layout>_<tag>/fwd/<layer>/{dse.h,glue.c,kernels/…}, selection.json
./build.sh                      # bin/vgg_<net>.{elf,fpga.bin,spike} + static έλεγχοι
python3 compare_code.py         # κώδικας μηχανής kernel: δίκτυο vs μετρημένο ELF
./run_spike.sh                  # Spike στο VLEN κάθε bitstream (VERIFY, loss)
../fpga/run_board.sh check      # console + mount SD
./run_nets.sh                   # deploy (16 MB chunks) → program → run → fetch, ανά bitstream
python3 board.py park           # core σε reset, sync, umount
python3 report.py               # results/NETWORK_FWD.md, network_fwd.csv, network_fwd_calls.csv
python3 dump_layer.py <net>     # μετά από ένα run: JTAG dump + έλεγχος θέσεων λάθους σε float64
```

## Αρχεία

| αρχείο | ρόλος |
|---|---|
| `src/` | αντίγραφο του vggnet. Αλλαγές: `weights.c` (μεγέθη full), save/load no-op υπό FPGA, `SKIP_EVAL`, scratch im2col του conv2 και `FC_MAX_IN_UNITS` 4096 (vector FC) για full, μηδενισμός `.bss` στο `main()`, report μετά το forward στο `train.c`, `conv_op_forward_pluto` + έλεγχος έναντι fconv3d (`kernel/convolution_layer.c`), `kernel/pluto_fwd.{c,h}` |
| `glue/glue_{flat,nchw,nhwc}.h` | buffers του kernel, padding/compaction, layout change NCHW↔NHWC, timed κλήση |
| `nets/` | ανά δίκτυο: per-layer `dse.h` (το μετρημένο + renames), `glue.c`, byte-identical kernel |
| `board.py` | deploy μέσω 0x4E000000 (xsdb) → SD, run (polling στο flag 0x5FFFF020 και στον sentinel, reset), fetch, park |
| `dump_layer.py` | JTAG dump εισόδου/εξόδου/βαρών ενός layer και των πινάκων του kernel, αναφορά float64, χάρτης λαθών |
| `results/` | consoles του FPGA (`round1/`, `rerun*/`), κύκλοι σε `forward_cycles.csv` και `network_fwd_calls.csv`, `network_fwd.csv`, `NETWORK_FWD.md`, `diagnosis/`, `code_compare.json` |
| `VERIFY_FAILURES.md` | τα λάθη VERIFY στο board: ποιες περιπτώσεις, μοτίβο, τι αποκλείστηκε, πώς αναπαράγονται, επόμενα βήματα |

Ο linker script είναι ο ίδιος με το harness (`fpga/link.fpga.ld`). Εκεί το `.l2` PROGBITS μπαίνει
μετά το `.bss` και το crt0 δεν μηδενίζει το `.bss`, οπότε το πλήρες image θα είχε ~130 MB μηδενικά.
Το `build.sh` βγάζει το `.l2` από το `.bin` (~1.3 MB) και το `main()` μηδενίζει το `.bss`. Οι
διευθύνσεις του ELF δεν αλλάζουν.
