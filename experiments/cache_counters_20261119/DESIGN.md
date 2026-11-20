# Σχεδιασμός: LLC (ILA) και L1 (HPM) counters στα 4 probe bitstreams

Κατάσταση: **Φάση 1**, χωρίς board, χωρίς build. Ό,τι δεν έχει ελεγχθεί σε FPGA σημειώνεται ως υπόθεση (H1–H7, §6).
Πηγές: `~/sshfs_dir/hw/cheshire_soc.sv`, `~/sshfs_dir/.bender/git/checkouts/axi_llc-5fb8850caad4fcfa/src/`,
`~/sshfs_dir/cva6_patched/core/`, `docs/conv/run_in_Fpga.md`, `fc/minivggnet/fpga_single_sweep/worker.py`.

## 1. LLC counters (ILA)

Οι 6 counters ορίζονται στο `cheshire_soc.sv` (`ifdef PROBE_LLC`, γραμμές ≈545–570): `always_ff` με reset `rst_ni`,
32 bit, `counter += llc_events.<event>.active`. Το `active` ορίζεται στο `axi_llc_pkg.sv` (`event_num_bytes`) ως
`valid & ready`, δηλαδή **1 ανά κύκλο στον οποίο γίνεται handshake ενός descriptor**. Δεν μετρά bytes ούτε AXI
εντολές. Ένα descriptor προκύπτει από το AR/AW splitter και δεν ξεπερνά μία γραμμή της LLC (η γραμμή είναι
`NumBlocks × AxiDataWidth / 8`: 64 B στα L2, 128 B στα L4, άρα **τα descriptor counts L2 και L4 δεν συγκρίνονται σε bytes**).
Τα events συνδέονται στο `axi_llc_top.sv` (≈ γραμμές 808–880) στο σημείο μετά το `hit_miss_unit`.

| Probe (ILA) | `events_t` | Τι μετρά |
|---|---|---|
| `dbg_llc_read_hit_path` | `hit_read_cache` | read descriptors της cache περιοχής που πήραν το hit bypass |
| `dbg_llc_read_miss_path` | `miss_read_cache` | read descriptors που πήραν το miss pipeline. Περιλαμβάνει και hits που προωθούνται από εκεί μόνο για διατήρηση ordering ανά AXI ID (σχόλιο στο `axi_llc_pkg.sv`) |
| `dbg_llc_read_refill` | `refill_read` | υποσύνολο του miss path: τα descriptors που προκαλούν **refill γραμμής** = πραγματικά read misses |
| `dbg_llc_write_hit_path` | `hit_write_cache` | write descriptors στο hit bypass |
| `dbg_llc_write_miss_path` | `miss_write_cache` | write descriptors στο miss pipeline (και εδώ μπορεί να έχει hits για ordering) |
| `dbg_llc_write_refill` | `refill_write` | write descriptors που προκαλούν refill (write-allocate) |

Παράγωγα μεγέθη: `read descriptors = read_hit_path + read_miss_path`, `read miss rate = read_refill / (read_hit_path +
read_miss_path)`, `read hits = read descriptors − read_refill`. Το ίδιο για writes.

Τι **δεν** φαίνεται: τα `evict_*` (write-back dirty γραμμών προς DRAM δεν έχουν counter), οι SPM και bypass
περιοχές (`*_spm`, `aw/ar_bypass_transfer`), το flush από το config. Η LLC βλέπει **όλους τους masters**: CVA6
(I$ refills, D$ read misses, **κάθε** scalar store, γιατί η L1-D είναι write-through) και Ara (όλες οι vector προσβάσεις).
Άρα τα LLC counts = CVA6 + Ara· τα HPM counts (§2) επιτρέπουν να ξεχωριστεί το μέρος του CVA6.

## 2. HPM counters (CVA6)

`cva6_patched` με `PerfCounterEn=1`, `MHPMCounterNum=6`: `mhpmcounter3..8` (CSR 0xB03–0xB08, 64 bit), `mhpmevent3..8`
(0x323–0x328), `mcountinhibit` (0x320). Επαληθεύτηκε στο RTL:
- `csr_regfile.sv:1518–1545`: write στο `mcountinhibit` (`mcountinhibit_d = {wdata[8:2], 1'b0, wdata[0]}`, bit i+2 ↔ hpm i)
  και στα `mhpmevent3..31` δεκτά σε M-mode, όπου τρέχουν τα bare-metal προγράμματα (crt0). Μηδενισμός bit = counter ενεργός.
- `perf_counters.sv:106–135`: event mux, 5 bit. Ο counter αυξάνεται όταν `events[i] && !mcountinhibit[i+2] && !debug_mode && !we_i`.
- Η L1-D είναι write-through (`wt_dcache`). `miss_o` της (`wt_dcache_missunit.sv:223`) είναι παλμός ανά **MSHR allocate**
  χωρίς non-cacheable (`~miss_nc`), δηλαδή ένα ανά miss γραμμής.
- **Ara δεν περνά από την L1-D**: ο `acc_dispatcher.sv:444` δένει `acc_dcache_req_ports_o = '0` και το Ara έχει δικό
  του AXI master (`cheshire_soc.sv:855–966`: `i_ara` → `axi_inval_filter` → `axi_dw_converter` → xbar → LLC). Επομένως τα
  L1-D counters μετρούν **μόνο τις scalar προσβάσεις του CVA6**. Ο `axi_inval_filter` ακυρώνει γραμμές της L1-D όταν το Ara
  γράφει (`acc_cons_en`): αυτό δεν μετράται ως miss, αλλά κάνει το επόμενο scalar read της γραμμής miss.

Επιλογή 6 events (όπως προτείνεται· μένει, με τις επιφυλάξεις):

| HPM | event | Σημασία στο RTL | Επιφύλαξη |
|---|---|---|---|
| `mhpmcounter3` | 1 | L1-I miss (`icache_miss_o`, `cva6_icache.sv:316`) | αφορά cacheable fetch |
| `mhpmcounter4` | 16 | L1-I access = `l1_icache_access_i.req` | **κύκλοι με αίτημα fetch**, όχι εντολές |
| `mhpmcounter5` | 2 | L1-D miss (MSHR allocate, όλες οι θύρες) | |
| `mhpmcounter6` | 17 | L1-D access = `data_req` των θυρών 0..2 | **κύκλοι με αίτημα**· υπερμετρά όταν η cache καθυστερεί να δώσει grant. Δεν περιλαμβάνει τη θύρα του accelerator |
| `mhpmcounter7` | 18 | L1-D eviction = miss σε set με όλα τα 8 ways valid | WT: δεν υπάρχει write-back, είναι μέτρο αντικατάστασης |
| `mhpmcounter8` | 6 | committed scalar stores (`fu == STORE`) | τα vector stores είναι `fu` accelerator, δεν μετρώνται |

Το store count είναι χρήσιμο γιατί κάθε scalar store γίνεται LLC write descriptor. Εναλλακτική αντί του 6: event 5 (loads).
Παραμένει το {1,16,2,17,18,6} εκτός αν ζητηθεί αλλιώς.

## 3. Μηχανισμός συγχρονισμού ILA ↔ kernel

### 3.1 Τι έχει το flow (επαληθευμένο από τα scripts, όχι από board)
- Το πρόγραμμα είναι bare-metal στον CVA6. Το PS (Linux στο ZCU102) φορτώνει το binary στη DDR, κρατά το reset
  (`gpio412=1`), κάνει `devmem 0x50000050 32 0` και αφήνει τον πυρήνα ελεύθερο στην αρχή του `k4_app_poll.sh` (`gpio412=0`), όπου **μόνο διαβάζει το sentinel page** (0x5FFFF010) με
  `k4_app_poll.sh <sec>`. Το console είναι DDR mailbox, όχι UART. Το PS διαβάζει DDR απευθείας· τα αποτελέσματα φαίνονται
  μόνο αν το πρόγραμμα κάνει flush της write-back LLC στο τέλος (`_eoc` του crt0).
- Το υπάρχον timeout είναι **8 s** (`timeout_seconds=8`) και η κατάταξη `TIMEOUT` προκύπτει από το `still running/hung`.
- Μνήμη από παλιά ανάλυση: ανάγνωση του console buffer όσο τρέχει ο πυρήνας συνέπεσε με hang. Μόνο sentinel polling.

### 3.2 Πρόταση χρήστη, με βελτιώσεις
Αλληλουχία στο `measurement.c` (compile-time `Q_PRE`, `Q_POST` σε κύκλους):

```
initialize_data(0); setup HPM (mcountinhibit=-1, mhpmevent3..8, mhpmcounter=0, mcountinhibit=0)
fence; quiet(Q_PRE)                          # spin μόνο σε registers
t0 = cycles(); h0[6] = HPM();  kernel();  h1[6] = HPM(); t1 = cycles()
fence; quiet(Q_POST)
check; print RESULT cycles + 6 HPM deltas
```

`quiet(n)`: `.balign 16`, βρόχος `csrr t1,cycle; sub t1,t1,t0; bltu t1,n,1b` (3 εντολές, 12 B, ολόκληρος σε μία γραμμή L1-I,
χωρίς load/store). Η πρώτη επανάληψη μπορεί να κάνει I$ miss· οι snapshots λαμβάνονται στο εσωτερικό του παραθύρου.

Αλλαγές/διορθώσεις σε σχέση με την πρόταση:
1. **Τα Q δεν είναι σταθερά 2 s/4 s.** Ένα snapshot απαιτεί `run_hw_ila` + `upload_hw_ila_data` + εξαγωγή από Tcl, που
   μπορεί να κάνει ≈0,3–2 s (άγνωστο, H3). Θέλουμε ≥3 snapshots μέσα στο μικρότερο παράθυρο. Προσωρινά
   **Q_PRE = 4 s, Q_POST = 8 s** (200 M / 400 M κύκλοι στα 50 MHz). Αν το pilot δείξει T_snap ≤ 0,5 s, πέφτουμε στα
   2 s/4 s. Το ILA depth μπορεί να μειωθεί (`CONTROL.DATA_DEPTH` 512) ώστε το upload να είναι πιο γρήγορο.
2. **Παγωμένο παράθυρο = τουλάχιστον 3 διαδοχικά snapshots με όλα τα δείγματα (και των 6 probes) ίσα**, με χρονικό
   εύρος από το wall clock του host ≥ 0,8·Q. Δύο ίσα snapshots δεν αρκούν: μέσα στο kernel μπορεί να υπάρχει σύντομη
   σιωπή του LLC (compute-bound τμήματα του Ara).
3. **Αρχική σιωπή:** όσο ο CVA6 είναι σε reset (το PS φορτώνει/επαληθεύει ≈10–15 s) οι counters είναι επίσης παγωμένοι.
   Ο host ξεκινά αναζήτηση για το PRE μόνο **μετά την πρώτη μεταβολή** μετά το release του reset (ο host ξέρει τη στιγμή του release
   από το wall clock του worker). Μηχανή καταστάσεων:
   `IDLE_FROZEN → STARTUP_CHANGING (bss clear + init) → PRE_FROZEN → KERNEL_CHANGING → POST_FROZEN → TAIL (print, flush)`.
4. **Εκτύπωση:** το console είναι DDR mailbox και γράφεται από τον CVA6. Δεν υπάρχει printf πριν από το `t0` και
   όλα τα `printf` γίνονται μετά το `Q_POST`.
5. **Wraparound:** `Δ = (S_post − S_pre) mod 2^32`. Ένα kernel ≤ 6 s παράγει ≤ 3·10^8 descriptors, άρα ≪ 2^32. Έλεγχος
   συνέπειας: Δ_descriptors ≤ κύκλοι του kernel (ο LLC δέχεται ≤ 1 handshake/κύκλο ανά counter) ± τα κοινά overheads.
6. **Calibration:** ανά bitstream ένα **null-kernel image** (ίδιο harness, κενό σώμα `kernel()` που κάνει `ret`):
   `LLC_net = (S_post − S_pre)_image − (S_post − S_pre)_null`, ομοίως για τα HPM και τους κύκλους.
   Σφάλμα: το L1-I περιεχόμενο μετά το kernel διαφέρει από το null (λίγα I$ refills του harness, ≲ δεκάδες descriptors)
   σε σχέση με εκατομμύρια.
7. **Timeout ανά image** = 8 s (παλιό) + Q_PRE + Q_POST + 2 s περιθώριο = **22 s** προσωρινά, ως όρισμα στο
   `k4_app_poll.sh` (το νέο worker δεν αλλάζει το παλιό, §Φάση 4).

### 3.3 Storage qualification / advanced trigger: απορρίπτονται για τα totals
- Το SQ του ILA συγκρίνει με **σταθερές**, όχι με το προηγούμενο δείγμα, άρα δεν μπορεί να αποθηκεύει «μόνο όταν αλλάζει
  ο counter». Αν χρησιμοποιηθεί με `B` (οποιαδήποτε ακμή) σε bit 0 ενός counter, αποθηκεύεται δείγμα ανά αλλαγή: το depth 4096
  γεμίζει σε µs μέσα στο kernel και χάνεται το σύνολο.
- Ο advanced trigger (state machine με counters 16 bit) θα μπορούσε να ενεργοποιηθεί μετά από 65535 κύκλους χωρίς
  μεταβολή (`N` σε όλα τα bits). Δεν λύνει το πρόβλημα της cadence, γιατί η σύλληψη ισχύει μία φορά ανά arm και η
  επανεγγραφή/upload κοστίζει όσο ένα snapshot. Δεν κρατιέται.
- **Βέλτιστη λύση = σήμα-σημάδι** (π.χ. ένα bit που γράφεται από CSR/διεύθυνση και πάει ως ILA trigger). Απαιτεί νέα
  bitstreams, άρα **εκτός πλαισίου**· αναφέρεται μόνο ως επιλογή αν το pilot αποτύχει.

## 4. Σύνολο μέτρησης

Βλ. `MEASUREMENT_SET.json/.csv` (παράγεται από `build_measurement_set.py`). Κανόνας = αυτός του e2e (αντίγραφο στο
`_candidates_body.py` από `networks/minivggnet_e2e/select_kernels.py`, δεν εισάγεται και δεν αλλάζει): ό,τι ολοκληρώθηκε στο
board του ίδιου bitstream (PASS ή numerical FAIL, όχι TIMEOUT/TRAP).

- **Α. COMPARISONS**: 190 εγγραφές. 6 αποκλείονται (`fc1_update_untiled`, `fc1_dweights_update_untiled`: TIMEOUT σε tiled και untiled).
  Μένουν 184 ζεύγη, 24 `ALREADY_UNTILED` (1 image, όχι 2) → 344 images.
- **Β. Προσθήκες (16 images):**
  - 4 numerical-FAIL dW νικητές ταχύτεροι από το tiled του COMPARISONS (conv1_2 L2_V1024 NCHW `k4c2r1s3_n1_m1_sl` 178,3 M έναντι 223,3 M·
    L2_V4096 FLAT `k2c4r1s3` 178,0 M έναντι 199,9 M· L4_V2048 conv1_2 και conv2_2 FLAT `k4c2r1s3` 103,4 M/111,6 M έναντι 110,8 M/129,9 M).
    Untiled δίδυμο με το **ίδιο script** (`legacy.untile` του untiled_comparison, αφαίρεση του `nb` loop): παράχθηκε στο `additions/`.
  - 3 packed dW kernels (`packed_tiled`), PASS και >1 % ταχύτερα: L2_V4096 conv2_1 (65,05 M έναντι 76,02 M), L4_V4096 conv1_1 (27,3 M έναντι 38,5 M),
    L4_V4096 conv2_1 (48,1 M έναντι 68,5 M). **Untiled: δεν υπάρχει** — τα `packed_tiled` δεν έχουν `nb`/`DW_TN`, και
    δεν υπάρχει `packed_full_batch` για conv1_1/conv2_1.
  - fc1 dInput non-transposed: L2_V1024, L4_V2048, L2_V4096. **Untiled: δεν υπάρχει** (το `jt` tile loop θα απαιτούσε script που δεν
    υπάρχει, το `fcgen` καλύπτει μόνο fwd/dW).
  - softmax+CE (`simple.c`): L2_V1024, L4_V2048 (δεν έχει μετρηθεί στα άλλα δύο). Μία εκδοχή.
- **Γ. Προαιρετικά (8 images, χρειάζεται απόφαση):** BN NHWC forward `simple` (2 kernels × 4 bitstreams). Υπάρχουν στο e2e αλλά δεν ζητήθηκαν.
- Οι διαφορές <1 % ανάμεσα στους «νικητές» των exhaustive suites (dIn/dW) και στο COMPARISONS αφορούν το ίδιο kernel σε άλλη εκτέλεση· δεν προστέθηκαν.

### Κενά (ανά bitstream)
- L2_V1024 και L4_V2048: κανένα, εκτός από BN NHWC backward (TIMEOUT στο board, δεν είναι επιλέξιμο).
- L2_V4096: δεν υπάρχει μέτρηση softmax.
- **L4_V4096: 11 slots χωρίς καμία μέτρηση στο board αυτού του bitstream**: conv1_1 fwd (planar, NHWC), conv2_1 fwd (planar, NHWC),
  conv2_1 dIn (planar, NHWC), conv2_1 dW (NHWC), conv1_1 dW (NHWC), fc1 fwd, fc2 fwd, fc1 dW, fc2 dW, fc1 dIn, softmax.
  Κατά τον κανόνα δεν είναι επιλέξιμα. Επιλογή (χρειάζεται έγκριση): να μετρηθεί ο νικητής του L2_V4096 (ίδιο VLEN 4096, ίδιος κώδικας)
  ως proxy, όπως έκανε το untiled_comparison για τα legacy. Κόστος ≈ +26 images.

### Παραδοχές
- Tiled harness: για `conv` (36 ζεύγη) και `fc` (12) το tiled image θα φτιαχτεί ως **untiled harness + tiled kernel** (`DERIVED`
  στο `harness_status`). Επαλήθευση: Spike + κύκλοι pilot ±3 % από `COMPARISONS.json`. Για operators, legacy, gather τα δύο
  images υπάρχουν ήδη από την ίδια ροή.
- Για τις προσθήκες το harness της αρχικής μέτρησης (exhaustive suites, fc, softmax) εντοπίζεται στη Φάση 2 (`TO_LOCATE_IN_PHASE_2`).
- Η ταύτιση των πηγών των exhaustive dW με το μετρημένο `kernel.o` γίνεται με rebuild-compare στον coroni (Φάση 3). Τοπικά
  αποδεικνύεται μόνο μοναδικότητα στον φάκελο `n32_fp32`.

## 5. Εκτιμήσεις

| | images (υποχρεωτικά / +προαιρετικά) | Σημείωση |
|---|---|---|
| L2_V1024 | 98 / 100 | |
| L4_V2048 | 100 / 102 | |
| L4_V4096 | 64 / 66 | + ≈26 αν εγκριθεί proxy |
| L2_V4096 | 98 / 100 | τελευταίο |
| **Σύνολο** | **360 / 368** | + 4 null-kernel. Το pilot είναι κανονικό image |

**Χρόνος board.** Ιστορικό untiled_comparison: ≈19–21 s ανά image (stage + load + verify + run, 8 s timeout), 37 s στο update
(timeouts). Νέος χρόνος ανά image ≈ 18 s + kernel + Q_PRE + Q_POST + 2 s. Άθροισμα kernel στο σύνολο (50 MHz, από τους κύκλους αναφοράς) ≈ 5,6 min.
Ανά bitstream +≈70 s (program + άνοιγμα ILA session).

| Q_PRE+Q_POST | συνολικά (368 images + 4 null) |
|---|---|
| 6 s (2+4) | ≈ 2,8 ώρες |
| 12 s (4+8) | ≈ 3,5 ώρες |
| 18 s (6+12) | ≈ 4,1 ώρες |

Πρώτη συνεδρία (pilot + null ανά bitstream, 8 images + βαθμονόμηση snapshot): ≈ 25–35 min.

**Δίσκος.** Τα binaries ζυγίζουν κατά μέσο όρο 14 MB (max 101 MB, περιέχουν expected data), αλλά συμπιέζονται ≈ 40:1
(μετρήθηκαν 40 τυχαία: 0,35 MB gz). Persistent ≈ 0,15 GB gz. Στον coroni (`/home` 15 GB ελεύθερα, 100 % γεμάτο) το build θέλει
transient ≲ 1,5 GB (30 jobs × ELF/objects 14 MB· διαγραφή μετά από κάθε image), άρα εντός του 3 GB. Τοπικά μόνο μικρά αρχεία (<1 MB).

## 6. Υποθέσεις προς έλεγχο στην πρώτη συνεδρία board
- **H1** Οι quiet windows δίνουν παγωμένους LLC counters (το PS sentinel polling και ο ILA δεν προκαλούν LLC traffic).
- **H2** Το `gpio412`/reset μηδενίζει ή όχι τους LLC counters (επηρεάζει μόνο την αρχική τιμή).
- **H3** Χρόνος ενός ILA snapshot μέσω Vivado Lab Tcl: καθορίζει τα Q_PRE/Q_POST.
- **H4** Το instrumented harness αναπαράγει τους κύκλους αναφοράς ±3 % (τα probes δεν άλλαξαν συμπεριφορά).
- **H5** Το null-kernel overhead είναι μικρό και επαναλήψιμο (2 εκτελέσεις).
- **H6** Ο xsdb `mwr` (stage) λειτουργεί όσο υπάρχει ανοιχτή η Vivado Lab ILA session στον ίδιο hw_server· αλλιώς κλείνουμε την session ανά image.
- **H7** Η ILA clock είναι το ρολόι του SoC (50 MHz). Από το `.ltx` δεν επιβεβαιώθηκε.

Bitstreams (sha256 των `.bit`, `~/sshfs_dir/bitstream_archive/`, αρχεία `*_probes-llc_20261118.{bit,ltx}`): L2_V1024 `5f794f18…`,
L4_V2048 `d97818cb…`, L4_V4096 `58965fc8…`, L2_V4096 `5f607120…`.
