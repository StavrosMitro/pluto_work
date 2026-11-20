# Stride 2 NHWC — ResNet-18 layer4.0.conv1

Φάκελος: [conv/nhwc_s2/](../conv/resnet18/layer4_0_conv1/fwd/NHWC). **Έτοιμο για χειροκίνητο board check, 2026-11-05.**
Prompt συνέχισης: [nhwc_s2_prompt.md](nhwc_s2_prompt.md).

## Αποφάσεις που εφαρμόστηκαν

- NHWC, FP32, N=1, C256/K512, input14x14 -> output7x7, kernel3x3, stride2/pad1, vector στο k.
- Tiling μόνο από stock Pluto με `tile.sizes`: `TK 1 1 3 3 256`, για TK128/64/32 και baseline512.
- Πάντα `--nounrolljam`. Input με ένα statement και bias έξω από το SCoP, χωρίς χειροκίνητο kt loop.
- Register blocking και RVV από το νέο `conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto2rvv.py`, που διαβάζει/ελέγχει τα πραγματικά Pluto loops/bounds.
- Ο χρήστης επέλεξε **packed και RSCK για σύγκριση**. Ίδιο kernel body, WAT macro για το layout.
- Ο χρήστης επέλεξε **διαγραφή** των παλιών παραγόμενων αρχείων: 630 αρχεία, 58,260,695 bytes. Inventory στο `MANUAL_OUTPUT_CLEANUP.json`. Harness/reference/build scripts διατηρήθηκαν.

## Ολοκληρωμένα

- 4/4 Pluto/native runs: checksum97/reference97 και πλήρης σύγκριση στοιχείων. Out.c περίπου2.7KB, όχι code explosion.
- 112 RVV sources, 7 groups, 16 kernels/group. LMUL1/2/4/8, ld/db, pixel tails. Όλοι οι register budgets <=32.
- Spike VLEN256/1024/4096: **21/21 binary-VLEN runs, 204 επιλέξιμοι kernel-VLEN έλεγχοι PASS, 0 FAIL, δύο datasets**, reference σωστό παντού.
- 104 διαφορετικοί kernels ελέγχθηκαν αριθμητικά. Τα 8 TK32/m8 variants παραλείπονται σε όλα τα συγκεκριμένα VLEN επειδή το m4 καλύπτει ήδη το TK. Και οι112 πηγές μεταγλωττίστηκαν.
- FPGA build: 7 full binaries +7 σύντομα single-kernel binaries (`build/fpga/smoke/`, m1/ld/4x7). Χωρίς D εντολές ή whole-vector spills, stack0x5ff00000.
- Set-footprint από πραγματικές ELF διευθύνσεις, line64/128B: μέγιστο data lines/set packed TK128/64/32 =7/5/4, έναντι20 RSCK. Περιλαμβάνει padded I + ενεργό W/O/bias tile· όχι code/stack. Δεν είναι μέτρηση cache misses.

Αρχεία: [README](../conv/resnet18/layer4_0_conv1/fwd/NHWC/README.md), [οδηγίες πρώτων runs](../conv/resnet18/layer4_0_conv1/fwd/NHWC/BOARD_RUNS.md), [readiness](../artifacts/conv/nhwc_s2/build/READINESS.json), [Spike validation](../artifacts/conv/nhwc_s2/build/validation.json).
Πακέτο SD: `artifacts/conv/nhwc_s2/build/nhwc_s2_sd.tar.gz`, αποσυμπίεση στη ρίζα της SD -> `/conv/nhwc_s2/`.

## Επόμενα

1. Τα board runs τα κάνει ο χρήστης. Πρώτα τα single-kernel smoke images, reprogram πριν από κάθε αρχική σύγκριση, 10s execution limit με τα κοινά aligned-loader/poll/condump helpers. Δεν έγινε κανένα νέο FPGA run από τον agent.
2. Σύγκριση packed/RSCK/untiled και επιλογή unrolls από πραγματικούς FPGA κύκλους. Το Spike δίνει instruction indicators, όχι απόδοση LLC.
3. Αργότερα: πρόσθετο spatial tile στο oj (νέο schedule/lowering), C blocking για μεγάλα VLEN, κόστος packing σε training/inference, άλλα stride2 layers, NCHW, N>1.
