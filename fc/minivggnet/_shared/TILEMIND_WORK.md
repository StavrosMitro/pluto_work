# FC1/FC2 measurement binaries και worker — READY 2026-11-14

Ο χρήστης ανέθεσε την πλήρη προετοιμασία σε εμάς· άλλος agent θα εκτελέσει μόνο τη σάρωση. Ολοκληρώθηκαν drivers, native reference matching, 191 task slots / 142 unique linked FPGA images, τελικά ELF/memory-map/timer-call audits, 191/191 Spike checks με τους τελικούς measurement sources, startup/exit flush contract audit 142/142, και 11 offline worker tests. Κανένα FPGA run δεν έγινε.

Κεντρικός φάκελος: `fc/minivggnet/fpga_single_sweep/`. Έτοιμα `README.md`, `READINESS.md`, `READY.json`, `binaries.csv`, `worker.py`. Default worker είναι dry-run· πραγματική εκτέλεση μόνο με `--execute`. Κοινό global controller lock, reset/load και πλήρες binary DDR verification ανά run, ίδιο PL μεταξύ επιτυχημένων runs ανά bitstream, 8s/whole executable και ακριβώς ένα fresh-PL retry μετά από timeout. Persistent timeout/FAIL/TRAP καταγράφονται, INCOMPLETE/infra errors σταματούν. Resume δεν επαναλαμβάνει ολοκληρωμένα tasks και προϋποθέτει ίδιους source/binary hashes. STOP file υποστηρίζεται μεταξύ tasks.

191 = FC1 132 + FC2 38 + update policies 21, χωρίς fused scalar dW+update. Ανά bitstream 72 L4_V512, 59 L2_V1024, 39 L4_V2048, 21 L2_V4096. Τα global task IDs είναι positions 0..190 του immutable task_plan, όχι τα παλιά local IDs ανά source plan.

Οι drivers μετρούν dataset0 μία φορά· update μόνο step0, runtime LR0.01 και μη μηδενικό velocity. Initialization/poison/validation/logging εκτός timer· kernel seeding/loads/stores/tails μέσα. Native expected bytes ακριβώς ίσα με prefix των παλιών validated references. Update oracle explicit fmaf. Expected blobs περιορίστηκαν σε dataset0/step0, όχι ολόκληρα multidataset blobs.

Μεγάλα artifacts ΜΟΝΟ στον coroni: `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fpga_single_sweep_20261114` (~2.9 GiB). `tasks/fcNNNN/{study.elf,study.bin.gz,manifest.json}` hard-linked όπου επιτρέπεται από VLEN-agnostic code. Τα κύρια raw images στο `images/<key>/study.bin`. Τοπικά μόνο metadata/logs/disassembly (~15 MiB) στο `results/fc/fpga_single_sweep_20261114`, όχι ELF/raw/expected blobs. Το local READY προσθέτει pinned bitstream inventory (SHA256, υπάρχοντα MD5 matched) και worker/helper hashes. Τα final binaries ελέγχθηκαν ως προς actual ELF/gzip hashes και hard links όλων των slots.

Προσοχή στη διατύπωση: πραγματικά FPGA ABI executables χτίστηκαν και audited, αλλά το functional run έγινε με ίδιους measurement sources και Spike ABI/runtime. Δεν ισχυριζόμαστε FPGA hardware PASS ή χρόνους. Το board-transfer μέρος του worker δεν εκτελέστηκε σε αυτή την προετοιμασία· tests χρησιμοποιούν mocked Board και προσωρινό controller lock, χωρίς board I/O.

Ακριβή generation snapshots στο `fpga_single_sweep/provenance`. Το `prepare.py` μετά το build απέκτησε μόνο πρόσθετη guard για compiler-flag equality πριν από cache reuse· generation-builder hash εξακολουθεί να αντιστοιχεί στο provenance/prepare.py. Το τρέχον worker είναι pinned στο READY και στα snapshots. Ο operator δεν χρειάζεται άλλη υλοποίηση/build, μόνο την εντολή που δίνεται στο READINESS.md.

# FC1 standalone update — δύο tiling policies, 2026-11-14

Νεότερη εντολή: μία εκδοχή που κόβει το vector axis και μία που μεγιστοποιεί το ενεργό vector length ανά VLEN/LMUL. Το προηγούμενο `update/rvv/rvv.c` αντικαταστάθηκε από `cache_first/rvv.c` και `vector_aware/rvv.c`, με κοινό `common.h` και χωρίς unrolling. Παλιά υλοποίηση μόνο στο προηγούμενο provenance snapshot, παλιά reports 15 profiles ιστορικά.

Cache-first: raw upstream Optimal tiles `(4096,32)`, row segment 32, 5 επιλέξιμα profiles (m1 πάντα, m2 μόνο V512). Vector-aware: δικός μας `select_update_policies.py` επιλέγει από το ίδιο upstream εφικτό pool, με effective contiguous width TK*TI όταν TI=512 και width TI αλλιώς. Όλα τα profiles κατέληξαν `(256,512)` και το RVV διατρέχει τα 131072 στοιχεία του tile συνεχόμενα, με νόμιμο πέρασμα ανάμεσα σε rows. 16 profiles, περιλαμβάνει πλέον V4096/m8 με VL1024. Αυτό δεν εφαρμόζεται στα GEMM forward/dWeights. Και οι δύο policies: footprint 1572864 bytes, budget 2097152, 16 tiles. Δεν ισχυριζόμαστε performance optimum ή διαφορά cache budget.

Το νέο cache-first scalar C εφαρμόστηκε από stock Pluto στο update/flow/scalar/tiles_4096_32. Το προηγούμενο tiles_256_512 επαναχρησιμοποιείται. Root FC1/FC2 forward/dWeights run plans και source hashes παραμένουν ίδια. Τρέχον μοναδικό update run plan: `update/rvv/run_plan.json`, 21 entries / 6 compiled policy-LMUL variants. Νέο checker βασίζεται σε αυτό το plan.

Επαλήθευση: 21/21 Spike profiles PASS, δύο datasets × δύο steps, ίδια fused FP32 oracle, όλα τα W/V/G checked. 6 FPGA ABI + 6 Spike ABI objects compiled, δύο static vset sites ανά FPGA assembly. Native 9/9 προγράμματα PASS, συμπεριλαμβανομένων και των δύο scalar tilings. Reports: `results/fc/fc1_update_policies_20261114` και `results/fc/fc1_update_policies_native_20261114`. Snapshots `fc1/provenance/update_policies_20261114`, περιλαμβάνουν το generation plan με το ακριβές hash που ελέγχθηκε. Μεγάλα artifacts μόνο στον coroni. Δεν έγιναν FPGA runs ή FPGA measurement binaries.

Η παρακάτω ενότητα περιγράφει το προηγούμενο, πλέον superseded row-limited standalone update.

# FC1 standalone update — απλό RVV, 2026-11-14

Νέα εντολή χρήστη: vectorization μόνο του standalone update σύμφωνα με `~/ara/apps/fc_layer32`. Προστέθηκε `fc1/update/rvv/rvv.c`, χωρίς unrolling και χωρίς αλλαγή cache tiles (256,512). VLEN-agnostic, default FC_UPDATE_LMUL=8, compile-time επιλογή 1/2/4/8. Groups v8/V, v16/gradient, v24/weights, πλήρη register και memory clobbers. Pattern vfmul/vfnmsac/clip/vfadd από momentum_sgd_vec, συν vfmacc για MiniVGGNet WD=5e-4 και runtime learning_rate. Ένα αρχικό vsetvli έξω από όλα τα loops και υπό συνθήκη τελικό tail vset επίσης έξω· στα υποστηριζόμενα profiles δεν χρειάζεται tail. Δεν ισχυριζόμαστε non-fused scalar bitwise equivalence.

Offline: 15/15 eligible Spike profiles PASS, δύο finite datasets × δύο steps, πλήρης bitwise έλεγχος W/V και αμετάβλητου gradient. Oracle native explicit fmaf, momentum multiply χωριστό FP32. Και τα τέσσερα LMUL compiled με FPGA ABI και Spike ABI. FPGA assembly ελέγχθηκε: δύο static vset sites. Checker `check_update_rvv.py`, driver `update_rvv_check_driver.c`, reports `results/fc/fc1_update_rvv_20261114`, snapshots `fc1/provenance/update_rvv_20261114`. 64 MiB expected bytes/objects/ELF μόνο στον coroni. Ξεχωριστό run plan στο update/rvv, root FC1/FC2 run plans και όλοι οι παλιοί source hashes αμετάβλητοι. Δεν χτίστηκε FPGA measurement executable και δεν έγινε board run. Το fused dWeights/update παραμένει scalar-only. Η παρακάτω ενότητα καταγράφει το προγενέστερο scalar στάδιο.

# FC1 standalone update και fused dWeights + update — 2026-11-14

Ο χρήστης ζήτησε και τα δύο, scalar flow μόνο, χωρίς RVV unrolls. Υλοποιήθηκαν `fc1/update` και `fc1/dweights_update`, βάρη `[4096][512]`, batch 32 για fused. Πράξη από `train.c` scalar SGD: momentum 0.9, WD 5e-4, runtime LR, velocity clipping [-1,1], weights += velocity. Δεν περιλαμβάνονται dBias/bias update ή gradient threshold. Ο caller μηδενίζει το gradient ανά step και διατηρεί velocity. Αναφορά: `fc/minivggnet/fc1/UPDATE_FLOW.md`.

Standalone tiles `(k,i)=(256,512)`, footprint 1572864 bytes. Fused `(k,i,p)=(256,512,32)`, footprint 1671168 bytes. Budget 2097152 bytes, 16 cache tiles. Raw upstream tiles διαφέρουν αλλά έχουν ίδιο ελάχιστο tile count· ο υπάρχων matrix selector επιλέγει vector tile 512. 15 selected profiles και m8@V4096 skipped· ένα scalar source ανά case.

Προστέθηκε δικό μας `flow.py --vector-axis i` για το fused: διατηρεί point order με nointratileopt, δηλώνει `declared_parallel` axis μέσω ιδιωτικού parser pragma. Δεν αποδίδεται σε Pluto vectorization proof. Non-common band axis επιτρέπεται μόνο με zero-padded schedule στα epilogue statements και μπαίνει αυτόματα στο keep_whole, άρα όλο το batch πριν από update. Τελικός tiling checker αναγνωρίζει scalar 0/default και zT placeholders. Default flow και upstream εργαλεία παραμένουν χωρίς patches.

28 tool tests PASS, περιλαμβανομένου πραγματικού μικρού fused flow και native numeric check. Coroni: 8/8 native programs PASS (input/probe/normalized/final × δύο cases), 4 datasets × 2 steps, bitwise FP32 έλεγχος όλων των W/V/dW. Native checker `check_update.py`, strict O2/no-fast-math/no-contract. Reports `results/fc/fc1_update_20261114`, snapshots `fc1/provenance/update_flow_20261114`. Παλιές FC1/FC2 RVV source hashes αμετάβλητες. Δεν δημιουργήθηκαν RVV, Spike ή FPGA executables και δεν έγιναν board runs. Δεν ισχυριζόμαστε bitwise ισοδυναμία με RVV fused arithmetic ή βελτίωση επιδόσεων.

# Οργάνωση ενεργών FC αρχείων — 2026-11-14

Κατόπιν ρητής εντολής χρήστη διαγράφηκαν οι παλιές FC1 `fwd/implementations`, `dWeights/implementations` και `dWeights_update`, χωρίς archive. Η νέα παραγωγή μεταφέρθηκε απευθείας στα `fc/minivggnet/fc{1,2}/{fwd,dweights}`: `reference`, `flow`, `unrolls`. Στο root κάθε layer βρίσκονται run plans, provenance και αναφορά. Το `dWeights` μετονομάστηκε σε `dweights` και διορθώθηκε το FC2 reference include. Τα παλιά `experiments/tilemind/fc{1,2}_20261114` είναι μόνο compatibility symlinks προς τους layer φακέλους, χωρίς δεύτερα αντίγραφα.

Έλεγχοι μετά τη μεταφορά: 407 Markdown links χωρίς broken targets, hashes όλων των generated RVV/host sources στις 170 architecture entries αμετάβλητα, preprocessing και των τεσσάρων reference inputs byte-identical με τα validated inputs. Δεν απαιτήθηκε νέα numerical validation ούτε έγινε FPGA run. Οι παρακάτω ημερολογιακές αναφορές στα αρχικά experiment paths παραμένουν προσβάσιμες μέσω των symlinks.

# FC2 Pluto/TileMind — ολοκληρωμένη εργασία 2026-11-14

Ολοκληρώθηκε και το forward/dWeights του FC2, full CIFAR-100: batch 32, 512 inputs, 100 outputs.

- Αναφορά: `fc/minivggnet/fc2/TILEMIND.md`. Παραγόμενα: `experiments/tilemind/fc2_20261114/{fwd,dweights}`. Reports: `results/fc/fc2_tilemind_20261114`.
- Ίδιο stock Pluto → αμετάβλητο TileMind → stock Pluto flow. Forward sizes `(i,j,p)=(32,512,100)`, dWeights `(k,p,i)=(512,32,100)`. Footprint 283136 bytes σε budget 2097152 bytes. Ολόκληρη η πράξη χωρά, άρα ένα cache tile και απλοποιημένα εξωτερικά tile loops.
- Κοινό unroll script: `--layer fc2`, διατηρεί default FC1 και legacy CLI. Προστέθηκε τελική φάση για μερικό element strip, με αρχικό και υπό συνθήκη τελικό vsetvli έξω από MAC/strip loops. Double buffering, maximal row×full-strip blocks, ίδιο όριο 32 vector registers. Δεν αλλάζει cache tiling.
- 13 physical RVV sources / 19 architecture entries ανά pass: συνολικά 26 / 38. Τέσσερα bitstreams V512/V1024/V2048/V4096. 4 agnostic και 9 dependent sources ανά pass, χωρίς διπλό function text ανά pass/bitstream.
- Offline PASS: 9 generator tests, 2 scalar cases, 38 host και 38 Spike entries, δύο datasets και όλα τα outputs (3200 forward, 51200 dWeights). Και τα 26 sources compiled με FPGA ABI. Δεν χτίστηκαν FPGA measurement images και δεν έγινε FPGA run.
- FC1 regression: και τα 264 παλιά generated RVV/host C outputs αναπαράγονται byte προς byte ίδια· τα native reference byte streams και των δύο passes επίσης ίδια. Δεν ξαναγράφτηκαν τα ιστορικά FC1 validation reports. Το παλιό snapshot παραμένει διαθέσιμο.
- Snapshots κατά το FC2 validation: `experiments/tilemind/fc2_20261114/provenance/`. Όλα τα μεγάλα artifacts παρέμειναν στον coroni: `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fc2_tilemind_20261114`.

Η παρακάτω ενότητα καταγράφει την προηγούμενη ολοκλήρωση FC1. Η απόρριψη element tails και η αποκλειστικά help/docstring μεταγενέστερη αλλαγή αναφέρονται σε εκείνο το ιστορικό στάδιο, πριν από την παραπάνω επέκταση FC2.

# FC1 Pluto/TileMind — ολοκληρωμένη εργασία2026-11-14

Ο χρήστης ζήτησε forward και dWeights FC1 από το stock Pluto→unchanged TileMind→stock Pluto flow, επέκταση του υπάρχοντος unroll.py και προσοχή στο vector cache tile ανάVLEN/LMUL. Παραδόθηκαν κώδικες και offline checks. Δεν έγινε FPGA run ή νέο FPGA measurement executable.

- Κεντρική αναφορά: `fc/minivggnet/fc1/TILEMIND.md`.
- Output root: `experiments/tilemind/fc1_20261114/{fwd,dweights}`.
- Forward tiles(i,j,p)=(32,512,512), dW(k,p,i)=(512,32,512). Vector tile512 και footprint1179648/2097152 bytes.744 feasible candidates,15 selected profiles και m8@V4096 skipped ανάpass. Μόνο512/1024/2048/4096 στα τέσσερα καθιερωμένα bitstreams.
- Own flow/matrix απέκτησε προαιρετικό --vlens για matrix subset, διατηρώντας τα παλιά defaults. Upstream source hashes checked unchanged· κανένα upstream patch.
- Υπάρχον `fc/minivggnet/_shared/unroll.py`: νέο --flow mode και legacy positional CLI. Διαβάζει πραγματικό tiled C μέσω παλιού parser, output-stationary row×SIMD-strip maximal blocks, δύο shared operand buffers, (R*S+2)*LMUL<=32. Forward bias μόνοστο πρώτο reduction tile και partial reload έπειτα· dW zero seed. Ένα vsetvli έξω από loops. Row/strip cleanup, full SIMD strips· unsupported element tails reject.
-55 physical sources/pass (4agnostic,51dependent),66 architecture entries/pass.110 unique RVV sources και132 συνολικά entries. Run planJSON/CSV, indexes και metadata έτοιμα.
- Numerical full-output checks:2 scalar cases,132 host entries,132 Spike entries,2 nondegenerate integer datasets/check.16384 fwd και2097152 dW outputs ανάdataset. ΌλαPASS.110 sources compiled γιαFPGA ABI και110 γιαSpike ABI. Actual.text hashes checked:no duplicates percase/bitstream.
- Unit tests:3matrix και5FC generator, όλαPASS. Current generator reproduces every validated C byte-for-byte. Snapshot της έκδοσης κατά validation στο `experiments/tilemind/fc1_20261114/provenance/unroll_at_validation.py`· μετά προστέθηκαν μόνοhelp/docstring.
- Local reports: `results/fc/tilemind_20261114` (JSON/logs μόνο). ΜεγάλαELF/objects/reference δεδομένα παραμένουνστονcoroni, `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/artifacts/fc/fc1_tilemind_20261114`.
- Checker: `check_tilemind.py`,driver:`check_driver.c`,tests:`test_unroll_flow.py` στονFCshared φάκελο. Strict O3/no-fast-math/no-contract. FPGA rv64imafc_zve64f/lp64,Spike άλλοruntime/lp64d.
- Inputs references δεν τροποποιήθηκαν. dWeights παραμένει plain dense gradient χωρίςthreshold,dBias,SGDupdate. Fwdbias seed απότηνπαλιά απόφαση·real floating point rounding δενισχυρίζεται bitwise ισοδυναμία μεbias-after-GEMM.

Δεν απομένει αναγκαία υλοποίηση για το συγκεκριμένο αίτημα. Μελλοντική FPGA μέτρηση απαιτεί το κοινό single-kernel executable πρωτόκολλο και χωριστή εντολή χρήστη· δεν επιλέχθηκε νικητής ούτε έγινε καθολικό spill performance audit.
