# Gather dWeights — offline readiness

Νεότερη επέκταση: **172 hardware runs / 155 unique images**, με 17 επιπλέον
slots για το νέο L4_V4096 (4 lanes, VLEN4096, LLC2MiB, FP32, AXI128).
Ίδια VLEN4096 binaries και ήδη ολοκληρωμένα offline checks, διαφορετικό
pinned hardware bitstream. Τα αρχικά 155 entries δεν άλλαξαν.

Η προετοιμασία ολοκληρώθηκε για 155 single-candidate images, ένα ανά entry
του [task_plan.json](task_plan.json). Η πραγματική FPGA σάρωση έχει ξεκινήσει.
Τα live αποτελέσματα είναι στο [board_runs/RESULTS.md](board_runs/RESULTS.md),
όχι σε αυτό το readiness snapshot.

- 4 independent native direct-dWeights references συμφώνησαν byte-for-byte
με τον προηγούμενο ανεξάρτητο NumPy oracle (dataset0).
- 155 τελικά FPGA ABI ELF πέρασαν single-kernel, timer/call-order,
buffer-size/alignment/BSS/DDR/stack και startup/exit runtime-contract audits.
- 155 τελικοί measurement drivers με τους πραγματικούς kernels πέρασαν
στον Spike, με όλα τα dWeights checked. Αυτό δεν είναι FPGA hardware PASS.
- 4 offline worker tests πέρασαν, χωρίς board πρόσβαση.
- Το [READY.json](READY.json) περιέχει source/driver/helper/bitstream hashes
και remote paths των compressed images.

Μετριέται padding dense X + generated gather dWeights για ένα batch32,
με geometry-offset setup εκτός total. Η πλήρης πολιτική είναι στο
[README.md](README.md). Τα logs και τα actual result records της σάρωσης
καταγράφουν PASS/NUMERICAL_FAIL/TIMEOUT/TRAP χωριστά.

Τα πρώτα local setup errors διορθώθηκαν πριν από οποιοδήποτε board run:
ο default Python3.6 αντικαταστάθηκε από το προβλεπόμενο Python3.8 venv και
το Spike bin προστέθηκε στο PATH για το dtc. Το τελικό build ολοκληρώθηκε
στον coroni και καταγράφεται στο [build.log](build.log).
