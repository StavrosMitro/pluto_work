> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# NHWC conv1_2/conv2_2: smartfuse, typedfuse και hybridfuse

2026-11-15. MiniVGGNet, FP32 batch32, forward → ReLU → training spatial BN. **Πρώτο fusion output μόνο, χωρίς δεύτερο Pluto πέρασμα**, χωρίς tiling, TileMind, RVV generation ή FPGA run.

Κάθε policy χρησιμοποιεί byte-identical την ήδη ελεγμένη `fwd_relu_bn/NHWC/pluto_fusion_20261115/from_vector_relu/input.c` του αντίστοιχου layer. Η είσοδος έχει τις σωστές NHWC προσβάσεις και channel-contiguous traversal για τα αρχικά BN statements. Ο scheduler μπορεί να αλλάξει τη σειρά τους.

## Αποτελέσματα

| Layer | Smartfuse | Typedfuse | Hybridfuse |
|---|---|---|---|
| conv1_2 | Παράγει σωστό C, χωρίς MAC ή ReLU pragma | DFP assertion, χωρίς C | DFP assertion, χωρίς C |
| conv2_2 | Παράγει σωστό C, χωρίς MAC ή ReLU pragma | Παράγει σωστό C, ReLU στο k με pragma, MAC χωρίς pragma | DFP assertion, χωρίς C |

Τα assertions είναι `framework-dfp.c:2792: find_permutable_dimensions_scc_based: Assertion '0' failed`. Είναι αποτυχίες μετατροπής, όχι numerical FAILs ή timeouts. Δεν εφαρμόστηκε patch ούτε διερευνήθηκε βαθύτερα η κοινή DFP διαδρομή.

## Smartfuse: ίδια βασική εικόνα και στα δύο layers

Χρησιμοποιήθηκε `/home/stavros/pluto/polycc` με PET, lastwriter, smartfuse, notile, prevector και nounrolljam.

- Ο MAC έχει σχηματικά σειρά **n,y,x,r,k,affine_s,c**, με k ανάμεσα σε reductions. Δεν είναι innermost channel-vectorized MAC και δεν έχει pragma.
- Η ReLU είναι fused με το mean sum μέσα σε channel-outer spatial loops. Δεν έχει vector pragma. Τα διαφορετικά κανάλια θα επέτρεπαν ανεξάρτητη vector accumulation, αλλά η παρούσα σειρά δεν τα τοποθέτησε εσωτερικά.
- Mean/variance reductions δεν έχουν pragma.
- Το normalization έχει **k innermost**, contiguous NHWC accesses και pragma.
- Υπάρχουν συνολικά 7 pragmas, κυρίως σε initialization/scaling/EMA/invstd/normalization. Ο αριθμός αυτός δεν σημαίνει επιτυχή vectorization της convolution.
- Οι φάσεις είναι πιο διανεμημένες από το maxfuse channel pipeline. Δεν διατηρείται όλο το forward+BN σε κοινό εξωτερικό k.

[conv1_2 smart C](conv1_2/smartfuse/out.c) · [conv2_2 smart C](conv2_2/smartfuse/out.c).

## Typed conv2_2

Χρησιμοποιήθηκε `/home/stavros/pluto_glpk/polycc` με explicit `--glpk --typedfuse`, οπότε ενεργοποιείται το DFP. Οι αλλαγές framework/solver είναι μέρος αυτής της επιλογής· δεν συγκρίνουμε μόνο ένα ανεξάρτητο switch μέσα στον ίδιο scheduler.

- MAC: **k έξω από r/s/c**, χωρίς MAC pragma.
- ReLU: ανεξάρτητο **k innermost** loop με contiguous accesses και pragma.
- Mean/variance: σε χωριστά channel-outer BN περάσματα, χωρίς pragma.
- Normalization: έχει pragma στο **image width x**, με σταθερό k, π.χ. `Xnorm[n][y][x][k]`. Στο NHWC αυτό είναι **strided κατά K floats**, όχι το επιθυμητό contiguous channel vectorization.
- Συνολικά 6 pragmas. Η παρουσία του normalization pragma δεν αποδεικνύει ότι επιλέχθηκε ο επιθυμητός άξονας.

[Typed conv2_2 C](conv2_2/typedfuse/out.c).

## Numerical validation

**3/3 native programs PASS**, τα δύο smart outputs και το typed conv2_2, με **3 datasets και bounds sanitizer**. Ελέγχθηκαν όλα τα O/R/Xnorm/Y, mean/variance και EMA, bitwise στα συγκεκριμένα datasets, με τον ίδιο ανεξάρτητο forward/FP32 BN oracle. Τα output hashes επαληθεύτηκαν.

[CHECKS.json](../../../results/fusion/nhwc_policy_20261115/CHECKS.json).

Ο coroni δεν ήταν προσβάσιμος (SSH connect timeout). Οι τρεις native έλεγχοι έγιναν **τοπικά, έως δύο ταυτόχρονα**, με όριο address space 768 MiB, CPU 120 s ανά process και core size 0. Δεν υπήρξε numerical/bounds failure. Δεν πρόκειται για γενική απόδειξη για αυθαίρετα floating-point δεδομένα/NaN/Inf ούτε για έλεγχο πραγματικών RVV εντολών.

Τα inputs δεν ξαναελέγχθηκαν: αντιγράφηκαν αυτούσια από τις προηγούμενες επιτυχώς ελεγμένες δοκιμές και τα input hashes καταγράφονται στο provenance.

## Συμπέρασμα και scope

**Καμία από αυτές τις πρώτες NHWC εξόδους δεν δίνει ταυτόχρονα το επιθυμητό fusion και contiguous channel vectorization όλων των φάσεων.** Δεν είναι ίδια εικόνα με την προηγούμενη FLAT smartfuse δοκιμή, όπου ο MAC απέκτησε pragma.

Στο NHWC χρειάζεται ακόμη στοχευμένη αναδιάταξη του k στις κατάλληλες φάσεις, με σεβασμό στις BN εξαρτήσεις. Δεν υλοποιήθηκε εδώ τέτοια χειροκίνητη προσαρμογή, .fst ή .precut. Δεν έγινε δεύτερο tiling/vector-order probe και δεν πρέπει να συγχέονται τα παρόντα αποτελέσματα με τα παλιότερα NHWC outputs που είχαν περάσει από τέτοιο πρόσθετο στάδιο.

## Αρχεία

- [run.py](run.py): έξι πρώτες μετατροπές, τρεις policies επί δύο layers, με κοινό invocation/audit helper.
- [cases.json](cases.json): status, input SHA256 και baseline ανά περίπτωση.
- Ανά directory: input.c, command.json, provenance.json, pluto.log, resources.log, και out.c/AUDIT.json όπου παράχθηκαν ή FAILURE.json όπου απέτυχε η μετατροπή.

```sh
python3 experiments/fusion/nhwc_policy_20261115/run.py
prlimit --as=805306368 --cpu=120 --core=0 -- python3 experiments/fusion/minivggnet_forward_relu_bn_20261115/check.py --cases experiments/fusion/nhwc_policy_20261115/cases.json --sources out.c --bounds --out-dir results/fusion/nhwc_policy_20261115 --jobs 2
```

[Συγκεντρωτική αναφορά forward fusion](../../../docs/FORWARD_FUSION.md).
