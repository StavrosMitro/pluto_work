# Υποχρεωτικό double buffering — 12 Νοεμβρίου 2026

Νέα χωριστή συλλογή conv1_1/conv2_1, forward/dInput/dWeights, NCHW/FLAT/NHWC,
N=32, FP32, VLEN512/1024/2048/4096. Τα stock Pluto/TileMind δεν άλλαξαν.
Οι παλιές συλλογές παραμένουν για σύγκριση.

## Scheduling

- Planar `sp`: δύο input buffers. Το τρέχον stream καταναλώνεται με MACs και
  in-place slides, ενώ ο άλλος buffer φορτώνει τη βάση του επόμενου stream.
  Δεν φορτώνουμε ολόκληρο vector για κάθε μετατόπιση όπου υπάρχει slide reuse.
- NHWC `db`: δύο buffers και η υπάρχουσα έκθεση δύο scalar reduction iterations.
- Planar dWeights: εκτίθενται δύο reduction iterations με jam στον ίδιο SIMD
  βρόχο: `uph2` για NCHW, `upn2` για FLAT. Οι dY buffers ανά output k
  επαναχρησιμοποιούνται στις εκτεθειμένες επαναλήψεις, με reload όταν αλλάζει η διεύθυνση.
- Το zero seed είναι το scalar0 για το vfredusum.vs. Μετά τις MACs, ένας
  input buffer γίνεται immutable zero seed και ο άλλος destination του sum.
  Τα input δεδομένα είναι πλέον νεκρά. Δεν δεσμεύεται πρόσθετο LMUL group κατά τις MACs.
- Συνεπώς το budget του planar dWeights είναι (accumulators + dY buffers +2)*LMUL.
  Το ελάχιστο m8 χωρά: (1+1+2)*8=32. Αν το s block είναι1, δεν υπάρχει
  οριζόντια shifted-output reuse για slides· παραμένει double buffered.
- Οι ουρές/cleanup χειρίζονται τα εναπομείναντα στοιχεία. Όταν υπάρχει μόνο
  ένα τελευταίο operand, δεν υπάρχει επόμενο για προφόρτωση. Οι πλήρεις περιοχές
  έχουν ελεγμένα prefetch sites· τα full/tail VL μένουν σε χωριστές φάσεις.

Η σειρά εντολών επιτρέπει overlap VLSU/FPU. Δεν αποδεικνύει ότι ο Ara πετυχαίνει
μέγιστη επικάλυψη ή ότι όλοι οι kernels γίνονται ταχύτεροι.

## Παραγωγή και έλεγχοι

- 3804 αρχιτεκτονικές καταχωρίσεις, 3702 source folders,
  3332 διαφορετικά RVV C sources. Δεν είναι αριθμός τελικών FPGA runs.
- Όλα τα διαφορετικά sources μεταγλωττίστηκαν στον coroni.
- 53 full-output native και 53 πραγματικοί RVV Spike checks PASS.
  Αριθμητικός έλεγχος δειγμάτων, όχι όλων των unrolls. Περιλαμβάνει dWeights m8 και tails.
- Πλήρης απαρίθμηση maximal blocks για αυτή τη συγκεκριμένη two-buffer πολιτική,
  με όλα τα input/gradient/accumulator groups μέσα στο όριο32.
- Ίδια scalar source hashes και cache tile sizes ανά VLEN/LMUL με την προηγούμενη συλλογή.
- Κανένα vsetvli μέσα στα SIMD-strip unrolled loops.
- 8 blocking και5 spill-retry regression tests PASS.

[Audit](double_buffer_audit.json) · [Σύνοψη checks](validation_summary.json) ·
[Snapshot scripts](generation_sources/).

## Τι παραμένει πριν από FPGA μετρήσεις

Κοινός timed driver που συμπεριλαμβάνει padding, dInput rotation/transpose,
computation και dense-output compaction στο total, σύμφωνα με την επιλογή του χρήστη.
Οι υπάρχοντες host/Spike checkers ελέγχουν το μαθηματικό contract με προετοιμασμένα
inputs/weights· δεν μετρούν συνολικό κόστος προετοιμασίας.

Επίσης απομένει επιλογή/dedup των runs ανά bitstream. Οι καταχωρίσεις που
έχουν strip factor μεγαλύτερο από τα πλήρη διαθέσιμα strips σημειώνονται στο audit.
Δεν άλλαξε εδώ η πολιτική διαχείρισής τους. Δεν έγιναν FPGA/Verilator runs.

Για scalar-spill retries κρατάμε και τον αρχικό και τον μειωμένο kernel:
επιλογή με πραγματικούς FPGA κύκλους, όχι με spill counts ή VRF utilization.
Το παλιό spill pilot παραμένει χωριστό· δεν έγινε καθολικό spill scan της νέας συλλογής.

## Αναπαραγωγή

Remote project `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project`.

`run.py --emit-only --double-buffer --vlens 512 1024 2048 4096 --jobs 18`
με out-dir `experiments/tilemind/minivgg_double_buffer_20261112` και ίδια scalar flows.
Το double buffering είναι πλέον default· το `--legacy-buffering` αναπαράγει
την ιστορική compact/automatic πολιτική. Τα modes sl/sc/ld μένουν για provenance.

Validation με --compile --native --spike --samples3 και συνολικό όριο30
παράλληλων child jobs. Δεν άλλαξαν compiler flags ή upstream εργαλεία.
