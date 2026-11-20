# Spike trap: σφάλμα στον untile adapter, 18/11/2026

Το αποτυχημένο `conv1_2 NCHW dWeights untiled`, comparison 2007, έκανε **load access fault**, όχι illegal-vector-instruction trap.

- `mcause=5`
- `mepc=0x8001d31a`: `vle32.v v9, (a2)`
- `mtval=0x8800dd00`, έξω από την περιοχή RAM `0x80000000–0x87ffffff` της συγκεκριμένης εκτέλεσης Spike `-m128`.

Ο δικός μας adapter αφαίρεσε τον βρόχο cache panel `nb`, αλλά διόρθωσε μόνο τον πρώτο εσωτερικό βρόχο `n`. Ο cleanup βρόχος για τα τελευταία δύο output channels διατήρησε:

```c
for (n = 7 * nb; n <= min(31, 7 * nb + 6); n++)
```

Το `nb` ήταν πλέον μη αρχικοποιημένο. Πρόκειται για undefined behavior του παραγόμενου untiled κώδικα. Δεν αποτελεί τεκμήριο προβλήματος στον αρχικό tiled kernel, στον Spike ή στο FPGA. Το αποτυχημένο image δεν εκτελέστηκε στο FPGA, επειδή σταμάτησε στο validation.

Η διόρθωση εφαρμόζει `n=0..31` σε **όλους** τους main/cleanup βρόχους. Αφαιρεί τη δήλωση `nb` και αντικαθιστά τη μοναδική πλέον panel coordinate με μηδέν και στα first-panel seed guards του NHWC. Διατηρεί LMUL, unroll factors, register blocking και vector instruction packets. Προστέθηκε `-Werror=uninitialized` στα σχετικά builds.

Τα παλιά sources/plan κρατήθηκαν στο `history_before_nb_tail_fix/`. Η επαλήθευση του διορθωμένου πραγματικού RVV κώδικα γίνεται σε τρία datasets, hard-float ABI και actual FPGA soft-ABI object. Η τελική έκβαση καταγράφεται στο `SPIKE_TRAP_DIAGNOSIS.json`.

[Trap CSRs](legacy_trap_debug.log) · [Disassembly](legacy_trap_instruction.txt) · [Δομημένη διάγνωση](SPIKE_TRAP_DIAGNOSIS.json)

## Επαλήθευση της διόρθωσης

**PASS**: το διορθωμένο pilot πέρασε και τα τρία datasets στον Spike, επίσης με το πραγματικό FPGA lp64 object στο αντίστοιχο Spike runtime, και το single-call measurement check. Κανένα mismatch ή trap. Βλ. [manifest](BUILT_SPIKE_FIX_PILOT_PLAN.json) και [validation log](fixed_pilot_spike.log). Η ίδια διόρθωση επαληθεύεται συνολικά στις επιλεγμένες legacy παραλλαγές πριν το FPGA.
