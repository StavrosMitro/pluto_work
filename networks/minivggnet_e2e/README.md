> **Σημείωση 2026-12-02:** το περιεχόμενο ισχύει, αλλά οι διαδρομές άλλαξαν με την αναδιοργάνωση (δες [README](../../README.md) και `.restructure/moves_20261202.tsv`).

# minivggnet_e2e: ολόκληρο το MiniVGGNet (batch 32, ένα forward + ένα backward) με τα μετρημένα kernels

Σχέδιο και αποφάσεις: [todo/e2e_minivggnet.md](../../todo/e2e_minivggnet.md). Αποτελέσματα: [RESULTS.md](RESULTS.md), `results.csv`.
6 δίκτυα = {nchw, nhwc, mix} × {L2_V1024, L4_V2048}. Τρέχουν στον Spike (VLEN 1024 / 2048). Δεν έχει τρέξει τίποτα στο board.

## Ροή

```sh
python3 select_kernels.py            # selection.json (+ selection.csv): κάθε slot -> πραγματικό .c, sha256, απόδειξη
./ref/build_ref.sh                   # host reference: ref.bin (fp32, για το verdict), ref_double.bin, ref_stats.bin
python3 make_nets.py <net...>        # nets/<net>/slots/<slot>/{kernel.c byte-identical, glue.c, manifest.json}, e2e_slots.h
./build.sh <net>                     # build/bin/e2e_<net>_spike.spike   (EXTRA_DEFS=-DE2E_CHECK_ALL, -DE2E_STOP_FWD)
./run_spike.sh <net>                 # build/logs/<net>.log
./run_all.sh <net...>                # όλα τα παραπάνω ανά δίκτυο, σβήνει το binary (95 MB) και τα objects μετά
python3 report.py                    # RESULTS.md, results.csv
```

## Πώς είναι φτιαγμένο

- `e2e/e2e_main_{nchw,nhwc,mix}.c` + `e2e_backward*.inc`: η λίστα των ops του `backward_alexnet`/`main.c` με **ένα** χρονικό
  διάστημα ανά op (`fence; csrr cycle`, `common/e2e_timing.*`). Op slot = ακριβώς το timed scope του measurement harness του
  kernel. Glue op (ReLU, dropout, bias gradients, αντιγραφές στα globals του kernel, `.in/.out` του BN NHWC) = χωριστό
  διάστημα, μέσα στα σύνολα. `prep` (πακετάρισμα βαρών) = phase 2, εκτός συνόλων. SGD δεν τρέχει (Α4). conv1_1 dIn παραλείπεται (Α1).
- `families.py`: ένας generator glue ανά οικογένεια kernel. Το glue είναι ο κώδικας του harness που μέτρησε το kernel
  (`dense_sources/*/source.c`, `tilemind_prepared_20261113/cases/*/driver.c`, `tools/fpga/{dinput,dweights}_total.py`,
  `gather_comparison/.../measurement_driver.c`, `fc/.../fpga_driver.c`), με μόνη αλλαγή ότι οι dense πίνακες του harness
  γίνονται pointers στους tensors του δικτύου. Οι globals του ίδιου του kernel μένουν πίνακες (ίδιος κώδικας μηχανής).
- `build_slots.py`: κάθε slot γίνεται compile χωριστά και όλα τα global σύμβολά του μετονομάζονται με `objcopy
  --redefine-syms` (`<slot>__<όνομα>`), άρα δεν αλλάζει ούτε byte του κώδικα του kernel και τα slots δεν συγκρούονται.
- `common/e2e_init.h`: init (He-uniform) και μάσκες dropout ως hash του **λογικού** (NCHW) δείκτη: ίδια τιμές σε κάθε layout και στο reference.
- Reference: `ref/ref_step.c` (native, canonical NCHW). Το verdict είναι έναντι του **fp32** reference. Έναντι του double το
  BN backward (κακή κατάσταση) δίνει rel-L2 έως 2.8 % στα πρώτα layers ακόμη και για fp32 κώδικα (fp32 ref vs double ref
  = τα ίδια νούμερα με το δίκτυο).
- `E2E_CHECK_ALL`: και σύγκριση norm + 256 samples κάθε ενδιάμεσου tensor με το `ref_stats.bin` (βρίσκει το πρώτο λάθος op).

## Stand-ins και περιορισμοί

- **fc2 dIn**: δεν υπάρχει kernel. Stand-in = απλό RVV loop (non-transposed, e32) `e2e_fc_dinput_standin` στο `common/e2e_helpers.h`,
  όχι το vggnet `fc_op_backward` και όχι μετρημένο kernel. Δεν έχει μέτρηση board: πρώτα μόνο του.
- **BN NHWC backward**: το simple του register_sweep (TIMEOUT στο board). **Μόνο Spike.** Το BN NHWC forward είναι το
  μετρημένο simple (PASS στο board, αργό).
- Τα flags του Spike build είναι του `dse/build_spike.sh`. Για το FPGA θα χρειαστούν τα flags που μέτρησε κάθε suite
  (π.χ. `-fno-unroll-loops` στα dense_sources, `-ffp-contract=off`) και `compare_code.py` έναντι του μετρημένου ELF.
- Ο Spike "κύκλος" είναι εντολές, όχι εκτίμηση για τον Ara.

## FPGA flavor (μόνο build, τίποτα δεν έχει τρέξει στο board)

```sh
FLAVORS=fpga ./build.sh <net>        # build/bin/e2e_<net>_fpga.{elf,fpga.bin}, έλεγχοι image στο τέλος, build/bin/fpga_images.txt
python3 compare_code.py <net> --fetch   # normalized σύγκριση κάθε kernel με το μετρημένο ELF (τοπικά ή coroni, read-only scp)
python3 fpga_report.py               # FPGA_BUILD.md: images, σύγκριση κώδικα, εκτίμηση timeout, ποια δίκτυα μπορούν να πάνε στο board
```
Glue (dropout/bias) και stand-in: βλ. `RESULTS.md` (πίνακας glue πριν/μετά).
