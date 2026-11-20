# Prompt: μέτρηση cache hits/misses (LLC μέσω ILA, L1-I/L1-D μέσω HPM) για τα καλύτερα kernels, tiled και untiled

Απάντα στα ελληνικά. Workspace: `~/pluto_work` (repo, ρίζα με `.workspace-root`). Το hardware tree είναι το
`~/sshfs_dir`, mount του `coroni:/home/smitropoulos/cheshire_soc`. Ο server `coroni` είναι προσβάσιμος με
`ssh -o BatchMode=yes coroni`.

## Στόχος

Ετοίμασε, **χωρίς να τρέξεις τίποτα στο FPGA** (το board δεν είναι διαθέσιμο), ό,τι χρειάζεται για να μετρηθούν
στο FPGA τα LLC hits/misses και τα L1-I/L1-D misses/accesses. Η μέτρηση αφορά την **καλύτερη υλοποίηση
(tiling+unroll) κάθε layer**, και την **untiled εκδοχή** της με το ίδιο unroll, σε 4 νέα bitstreams.
Για κάθε μέτρηση θέλουμε, μέσα στο ίδιο timed διάστημα:
- κύκλους,
- τους 6 LLC counters,
- τους 6 HPM counters του CVA6.

Παραδοτέα:
- έτοιμα, ελεγμένα sources και FPGA images
- ουρά εκτέλεσης
- host script που διαβάζει το ILA
- σχέδιο για την πρώτη συνεδρία στο board

## Πλαίσιο, επιβεβαιωμένο

**Bitstreams.** Όλα έχουν LLC 2 MiB, FPU FP32 και τα LLC probes. Βρίσκονται στο
`~/sshfs_dir/bitstream_archive/`, ως `.bit` + `.ltx`:
`cheshire_top_xilinx_{L2_V1024_LLC2M_FPUS_DMA1_AXI64, L4_V2048_LLC2M_FPUS_DMA1_AXI128, L4_V4096_LLC2M_FPUS_DMA1_AXI128, L2_V4096_LLC2M_FPUS_DMA1_AXI64}_noAtomics_noDbg_allfixes_probes-llc_20261118`.
Πέρασαν timing. Δεν έχουν ελεγχθεί σε FPGA. Σειρά προτεραιότητας: L2_V1024, L4_V2048, L4_V4096, **L2_V4096 τελευταίο**.
Το ρολόι είναι 50 MHz (cycles/ms στο `results/conv/fpga/dweights_n32_exhaustive/measurements_total.csv`).

**LLC counters (ILA).**
- Ορισμός στο `~/sshfs_dir/hw/cheshire_soc.sv`, μέσα στο `ifdef PROBE_LLC` (≈ γραμμή 545).
- Είναι 6 counters των **32 bit**, free-running, που μηδενίζονται με `rst_ni`:
  `dbg_llc_{read,write}_{hit_path,miss_path}`, `dbg_llc_{read,write}_refill`.
- Αυξάνονται κατά `axi_llc_events.*.active` ανά κύκλο. Μετρούν **descriptors** της LLC, όχι bytes ή εντολές.
- Το miss path μπορεί να μεταφέρει και hits, για λόγους ordering. Τα πραγματικά misses φαίνονται από τα refills.
  Τεκμηρίωσε τη σημασία κάθε event από το source του axi_llc (`~/sshfs_dir/.bender/git/checkouts/axi_llc-*/src/`:
  `axi_llc_pkg.sv` `events_t`, `axi_llc_top.sv`).
- ILA (`~/sshfs_dir/target/xilinx/scripts/common.tcl`): `C_DATA_DEPTH 4096`, `C_ADV_TRIGGER true`,
  `C_EN_STRG_QUAL true`. Probes υπάρχουν **μόνο** για τους 6 counters (`.ltx`: llc=6, total=6).
  **Δεν υπάρχει σήμα που να μπορεί να γράψει το software ως σημάδι αρχής ή τέλους.**

**HPM (L1).**
- Ο CVA6 είναι το `~/sshfs_dir/cva6_patched` (path dependency στο `Bender.lock`), με `PerfCounterEn=1` και
  `MHPMCounterNum=6` (`mhpmcounter3..8`).
- Events στο `core/perf_counters.sv`: 1 = L1-I miss, 2 = L1-D miss, 16 = L1-I access, 17 = L1-D access,
  18 = L1-D eviction, 5 = load, 6 = store.
- Η L1-D είναι write-through (`gen_cache_wt`).
- Επιβεβαίωσε από το RTL ότι τα vector loads/stores του Ara **δεν** περνούν από την L1-D, άρα τα L1-D counters
  δείχνουν μόνο τις scalar προσβάσεις του CVA6. Επιβεβαίωσε επίσης από το `csr_regfile.sv` ότι γράφονται
  mhpmevent/mcountinhibit σε M-mode.

**Kernels και μετρήσεις.** Η βάση είναι το `experiments/untiled_comparison_20261118/` (`RESULTS.md`):
- `COMPARISONS.json`: 190 ζεύγη tiled/untiled με ίδιο unroll, ακριβώς για τα 4 αυτά bitstreams, με κύκλους.
  Καλύπτουν conv1_1–conv2_2 fwd/dIn/dW (καλύτερο planar NCHW-ή-FLAT και NHWC), BN, pool (και με αλλαγή layout),
  fc1/fc2 fwd/dW.
- `SELECTION.json` και το `inventory.py` που το παρήγαγε.
- Τα harness ανά μέτρηση: `dense_sources/<id>/{kernel.c, source.c, source.h, measurement.c, expected.S, oracle.c}`
  και `sources/<case>/<arch>/`.
- Τα build/queue scripts: `build_dense.py`, `operators.py`, `legacy.py`, `updates.py`, `make_ready.py`,
  `run_stages.py`, που καλεί το `experiments/operators/fpga_register_sweep_20261117/worker.py`.
- Board helper: `conv/flat_correction/board_helper.sh`. Κοινό lock: `results/conv/fpga/logs/FPGA_CONTROLLER.lock`.
- Πρωτόκολλο: `docs/conv/FAIR_MEASUREMENTS.md`, ένα kernel ανά executable.
- Το `measurement.c` είναι απλό: `initialize_data(0); t=cycles(); kernel(); t=cycles()-t; check; print`.

**Κανόνας «καλύτερο»** (ίδιος με το end-to-end δίκτυο):
- Επιλέξιμο είναι μόνο ό,τι ολοκληρώθηκε στο board **αυτού του bitstream** (όχι TIMEOUT/TRAP).
- Τα numerical fails επιτρέπονται.
- Το untiled μετρά ως «καλύτερο» μόνο αν είναι >1% ταχύτερο. Εδώ όμως μετράμε έτσι κι αλλιώς και τα δύο.
- Read-only αναφορά: `networks/minivggnet_e2e/select_draft.py` και `selection_draft.csv` (μόνο L2_V1024/L4_V2048)
  και το `todo/e2e_minivggnet.md` §3–§4.

## Περιορισμοί

- **Άλλος agent δουλεύει παράλληλα το end-to-end δίκτυο.** Μην αγγίξεις:
  - `networks/minivggnet_e2e/**`
  - `todo/e2e_minivggnet.md`
  - κανένα kernel source
  - τα υπάρχοντα experiments (μόνο ανάγνωση, αντέγραψε ό,τι χρειάζεσαι)
  Όλη η δουλειά σου πάει στο `experiments/cache_counters_20261119/`.
- Μηδέν αλλαγές σε RTL ή bitstreams και κανένα νέο bitstream. Μηδέν patches σε Pluto/TileMind/`~/ara`.
- Ο κώδικας μηχανής μέσα στο timed διάστημα μένει **ίδιος** με το image του untiled_comparison. Προστίθενται
  μόνο οι αναγνώσεις HPM CSR δίπλα στα δύο `csrr cycle` και τα quiet windows έξω από το διάστημα.
  Απόδειξέ το με σύγκριση disassembly της συνάρτησης του kernel (normalize, όπως στο `networks/minivggnet/compare_code.py`).
- **Δίσκος:**
  - Τοπικά το `/` έχει ~300 MB ελεύθερα: **κανένα build τοπικά**, μόνο μικρά αρχεία και μικρά tests.
  - Τα builds γίνονται στον coroni, όπως τα προηγούμενα (`/home/smitropoulos/pluto_work_runs/<όνομα>`, έως 30 jobs).
    Εκεί το `/home` έχει ~15 GB: προϋπολογισμός ≤ 3 GB, συμπιεσμένα images, διαγραφή intermediates,
    `df -h` πριν και μετά από κάθε στάδιο.
- Κανένα git commit. Κανένα board access.

## Φάσεις

**Φάση 1: σύνολο μέτρησης και σχέδιο. Μετά σταματάς και αναφέρεις.**

1. `MEASUREMENT_SET.json` και `.csv`. Για κάθε (case, arch) των 4 bitstreams:
   - τα ζεύγη tiled/untiled του `COMPARISONS.json` (όπου tiled = untiled ή `ALREADY_UNTILED`, ένα image)
   - **συν** τις επιλογές του κανόνα που λείπουν από εκεί:
     - νικητές με numerical FAIL ταχύτεροι από τον tiled του `COMPARISONS`, π.χ. τα sl_pipe dW `k4c2r1s3_n1_m1_sl`
       του `dweights_n32_exhaustive`
     - το fc1 dIn non-transposed (`results/fc/fc1_dinput_relu_fpga`)
     - το softmax+CE (`operators/minivggnet/softmax/simple.c`, μόνο μία εκδοχή)
   Για τις προσθήκες φτιάξε untiled δίδυμο **μόνο** με τους ίδιους κανόνες/scripts του untiled_comparison. Αν δεν
   γίνεται χωρίς νέο εργαλείο, γράψε «untiled: δεν υπάρχει» και τον λόγο. Κάθε γραμμή έχει:
   - source και sha256
   - harness
   - κύκλους αναφοράς από την προηγούμενη μέτρηση
   - ελεγμένο ότι δεν έκανε TIMEOUT
2. `DESIGN.md`: σημασία των 6 LLC events από το axi_llc source, HPM mapping, και ο **μηχανισμός συγχρονισμού**
   του ILA με το kernel. Πρόταση, που πρέπει να ελέγξεις ή να βελτιώσεις:
   - Πριν από το `t0`: `fence`, μετά **quiet window** `Q_PRE` (π.χ. 2 s = 100 M κύκλοι). Είναι spin μόνο σε
     registers πάνω στο `csrr cycle`, χωρίς loads/stores, με τον βρόχο ήδη στην L1-I. Έτσι οι LLC counters μένουν
     **παγωμένοι**. Ύστερα HPM read, `t0`, kernel, `t1`, HPM read, `fence`, quiet window `Q_POST` (π.χ. 4 s),
     και μετά check και print.
   - Ο host παίρνει διαρκώς snapshots με `run_hw_ila -trigger_now` και `upload_hw_ila_data`. Αναγνωρίζει τα
     παγωμένα διαστήματα (δύο διαδοχικά snapshots ίσα και τα 4096 samples ίσα). LLC του kernel = snapshot(Q_POST) −
     snapshot(Q_PRE), modulo 2^32.
   - Τα διαφορετικά μήκη Q_PRE/Q_POST ξεχωρίζουν τα παράθυρα. Πριν από το Q_PRE δεν επιτρέπεται άλλο παγωμένο
     διάστημα ≥ 1 s. Προσοχή: η εκτύπωση πάει στο UART (περιφερειακό, όχι LLC), άρα φαίνεται κι αυτή «παγωμένη».
     Λίγο print πριν από το kernel.
   - Τα Q_* είναι compile-time defines: πραγματικές τιμές για το FPGA, μικρές για τον Spike.
   - Εξέτασε αν το storage qualification/advanced trigger του ILA δίνει κάτι καλύτερο χωρίς σήμα-σημάδι, και γράψε
     γιατί κρατάς ή απορρίπτεις τη λύση.
3. **Σταμάτα και ανάφερε** στον χρήστη:
   - πλήθος images ανά bitstream
   - προσθήκες και κενά
   - τον μηχανισμό συγχρονισμού
   - εκτίμηση χρόνου board (≈ χρόνος kernel + quiet windows + sampling + load ανά image)
   - εκτίμηση δίσκου
   Συνέχισε μόνο μετά από έγκριση.

**Φάση 2: harness.** Αντίγραφο του `measurement.c` κάθε μέτρησης με:
- HPM setup έξω από το διάστημα: `mcountinhibit`, `mhpmevent3..8` = {1, 16, 2, 17, 18, 6} ή ό,τι αποφασίσεις στο DESIGN
- αναγνώσεις HPM αμέσως μετά το `t0` και αμέσως πριν το `t1`
- τα quiet windows
- γραμμή `RESULT` με κύκλους και 6 HPM deltas
Ένα kernel ανά executable. Ίδιο startup/exit LLC flush με πριν.

**Φάση 3: build και έλεγχοι στον coroni.** Για κάθε image:
- FPGA build με τα ίδια flags/runtime/linker όπως πριν
- Spike στο VLEN του bitstream, με το υπάρχον check, μικρά Q_* (ο Spike επιστρέφει 0 στα HPM, αυτό είναι αποδεκτό)
- στατικός έλεγχος:
  - ίδια εντολές kernel με το προηγούμενο image
  - quiet loop χωρίς load/store
  - σωστοί αριθμοί CSR
  - όχι D εντολές
Παραδοτέα: `BUILT.json`, `SPIKE.json`. Επιπλέον ένα **null-kernel** image ανά bitstream για calibration, ώστε να
φανεί το overhead των αναγνώσεων μέσα στο διάστημα.

**Φάση 4: host side.**
- `host/ila_sample.tcl`: Vivado hw_manager με `PROBES.FILE` = `.ltx`, snapshot των 6 probes.
- `host/ila_windows.py`: polling, ανίχνευση παραθύρων, deltas.
- Unit tests με συνθετικά traces: wraparound, σύντομες παύσεις, kernel που δεν τελείωσε ακόμα.
- Ενσωμάτωση στον υπάρχοντα worker **χωρίς** αλλαγή του: wrapper ή νέο worker στο φάκελό σου, με το ίδιο lock.
  Νέα bitstream tags, π.χ. `L2_V1024_PLLC`, χωρίς να πειράξεις τα υπάρχοντα. Timeout ανά image = παλιό +
  Q_PRE + Q_POST + περιθώριο.

**Φάση 5: σχέδιο board** (`RUN_PLAN.md`, `READY.json`).
1. Πρώτη συνεδρία: ανά bitstream ένα pilot και το null-kernel image. Έλεγχοι:
   - κύκλοι ±3% από το `COMPARISONS.json` (δείχνει ότι τα probes δεν άλλαξαν συμπεριφορά)
   - ανίχνευση των παραθύρων
   - μέτρηση του χρόνου ενός ILA snapshot
2. Μετά ολόκληρη η ουρά: L2_V1024, L4_V2048, L4_V4096, L2_V4096. Tiled και untiled του ίδιου case διαδοχικά.

## Παραδοτέα

- `experiments/cache_counters_20261119/`: README.md (ελληνικά), DESIGN.md, MEASUREMENT_SET.*, harness/, scripts,
  BUILT.json, SPIKE.json, host/, RUN_PLAN.md, READY.json.
- `todo/cache_counters.md` και **μία** νέα γραμμή στο `todo/README.md`. Κάνε μικρό edit, γιατί το αρχείο το
  αγγίζει και ο άλλος agent.
- Τελική αναφορά:
  - τι έγινε
  - τι δεν ελέγχθηκε (όλο το κομμάτι του ILA μέχρι να υπάρξει board)
  - πλήθη images
  - προϋποθέσεις για την πρώτη συνεδρία στο board
