**FPGA result (2026-11-12): baseline 2/2 PASS, relocated 2/2 TIMEOUT, no recorded traps. [Controlled results](RESULTS.md). The preparation notes below predate these runs.**

# Ελεγχόμενο πείραμα θέσης scratch registers

**Έτοιμο ζεύγος binaries· δεν εκτελέστηκε νέο board run.** Η δημιουργία και
οι έλεγχοι είναι τοπικοί, χωρίς επαναμεταγλώττιση ή επανασύνδεση του kernel.

Περίπτωση: **L4_V512, store-only dInput conv2_2, N=32,
`c_n1c4k1_m4_sl`, LMUL=4, VLMAX=64**. Το αρχικό run 08 έχει τελικό status
TIMEOUT. Το baseline εδώ είναι ακριβές αντίγραφο εκείνου του binary, με
διασταυρωμένο SHA256· δεν αποτελεί νέα εκτέλεση επιβεβαίωσης.

| Εκδοχή | Πρώτο scratch group | Δεύτερο scratch group | Binary |
|---|---|---|---|
| Baseline | v28–v31 | v24–v27 | [check.fpga.bin](baseline/check.fpga.bin) |
| Relocated | v20–v23 | v16–v19 | [check.fpga.bin](relocated/check.fpga.bin) |

Οι accumulators παραμένουν στα v0–v15. Τα v16–v23 δεν χρησιμοποιούνταν στην
αρχική `compute`, η οποία δεν κάνει κλήσεις σε άλλες συναρτήσεις. Η αντιστοίχιση
κρατά το ίδιο LMUL και το ίδιο πλήθος registers. Δεν προστίθενται instructions.

## Τι ακριβώς άλλαξε

Ο [generator](make_pair.py) αλλάζει **23 υπάρχουσες 32-bit instructions**,
μόνο εντός της `compute`:

- Στα `vslidedown.vx`, μόνο τα πεδία vector προορισμού/πηγής που αναφέρονται
  στα scratch groups.
- Στα `vse32.v`, μόνο το πεδίο του vector source όταν είναι scratch group.

Δεν αλλάζουν scalar register operands, shifts, κλάδοι, unrolls, vsetvli,
μήκη VL, masks, μέγεθος κώδικα, PCs, addresses ή περιεχόμενα data sections.
Το τροποποιημένο ELF μετατρέπεται σε `.bin` με objcopy, χωρίς linker.

Επαληθεύτηκαν:

- Το αρχικό `.bin` αναπαράγεται ακριβώς από το πραγματικό αρχικό ELF.
- Όλα τα σύμβολα και τα section layouts παραμένουν ίδια.
- Το μόνο byte diff των binaries είναι στα επιτρεπόμενα register fields.
- Η αντίστροφη αντικατάσταση ανακτά ακριβώς όλο το αρχικό ELF.
- Το buffer `D` παραμένει στη **0x400034c0**, μέγεθος 2 MiB.
- Το `FC_STREAM` παραμένει στη **0x402034c0**, μέγεθος 2,25 MiB.
- Η `compute` παραμένει στη **0x40001cde**, μέγεθος **0x3a4** bytes.

[Manifest και hashes](manifest.json) · [Baseline disassembly](baseline/disassembly.txt)
· [Relocated disassembly](relocated/disassembly.txt) · [Ζεύγος runs](run_plan.json).

## Πώς συγκρίνονται

Τα δύο binaries χρειάζονται ίδιες συνθήκες reset/PL/load, το ίδιο bitstream
και το ίδιο watchdog. Είναι store-only, ένα dataset, ίδιο validation.
Να χρησιμοποιηθούν νέα ονόματα αποτελεσμάτων· κανένα παλιό cached capture δεν
αποτελεί αποτέλεσμα αυτού του πειράματος. Αν τα δύο statuses διαφέρουν,
χρειάζεται επανάληψη του ζεύγους με ίδιες αρχικές συνθήκες.

- Baseline TIMEOUT / relocated PASS: ισχυρή ένδειξη εξάρτησης από τη θέση
  των scratch groups στη συγκεκριμένη ακολουθία. Δεν αποδεικνύει γενικό bug
  όλων των χρήσεων των παλιών registers ή συγκεκριμένη βλάβη VRF bank.
- Και τα δύο TIMEOUT: η συγκεκριμένη μεταφορά δεν αρκεί· χρειάζονται
  checkpoints για τη φάση διακοπής. Δεν αποκλείονται όλες οι άλλες εξαρτήσεις
  από register placement.
- Και τα δύο PASS: το προηγούμενο timeout δεν αναπαράχθηκε στο νέο ζεύγος.
  Δεν αποδίδουμε την αλλαγή στον αναριθμημένο κώδικα χωρίς failing control.
- Baseline PASS / relocated TIMEOUT: επίσης χρειάζεται επανάληψη και
  εντοπισμός φάσης· δεν πρόκειται για επιβεβαιωμένη διόρθωση.

Το όριο των 20 s εξακολουθεί να αφορά όλο το executable. Ο αριθμός register
group αλλάζει, αλλά δεν υπάρχει ακόμη PC trace που να εντοπίζει το timeout
στα vector instructions. Αυτό είναι διαγνωστικό πείραμα, όχι νέα κανονική
έκδοση του split. Τα κανονικά sources/binaries παρέμειναν αμετάβλητα.

Δεν εκτελέστηκαν νέοι έλεγχοι Spike, Verilator ή FPGA σε αυτή τη φάση· οι
έλεγχοι αφορούν την ακριβή και περιορισμένη αλλαγή του binary.
