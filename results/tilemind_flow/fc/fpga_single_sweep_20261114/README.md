# FC1/FC2 final measurement binaries — offline verification

[Αναφορά ετοιμότητας και οδηγίες operator](../../../fc/minivggnet/fpga_single_sweep/READINESS.md) · [191 binaries/hashes](../../../fc/minivggnet/fpga_single_sweep/binaries.csv)

- [Remote build READY](READY.json): 191 run slots / 142 unique linked FPGA images.
- `images/<key>/manifest.json`: final ELF symbol/memory/timer audit, exact flags, source/driver/reference/runtime/binary hashes.
- `checks/fcNNNN/CHECK.json` και `result.log`: 191/191 PASS με τους τελικούς measurement sources στον Spike, ένα dataset/μία κλήση.
- [RUNTIME_AUDIT.json](RUNTIME_AUDIT.json): 142/142 startup/exit flush instruction blocks matched.
- [READY_FILES_AUDIT.json](READY_FILES_AUDIT.json): actual hashes 284 unique ELF/gzip files και hard-link ταύτιση όλων των slots.
- [Worker tests](worker_tests.log): 11 offline tests, χωρίς πραγματικό board.

Το remote build READY παραμένει το αρχικό generation report. Το [local worker READY](../../../fc/minivggnet/fpga_single_sweep/READY.json) προσθέτει pinned bitstream inventory και worker/helper hashes. Τα μεγάλα ELF/raw/expected δεδομένα παρέμειναν στον coroni. Δεν έγινε FPGA εκτέλεση ή μέτρηση επιδόσεων.
