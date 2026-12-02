> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# NCHW ως αφετηρία: max, typed, hybrid και smart fusion

2026-11-15. MiniVGGNet conv1_2/conv2_2, FP32 batch 32, forward → ReLU → training spatial BN. Δεν υπάρχει FLAT stream, overcomputation guard ή compaction σε αυτά τα παραδείγματα. Δεν έγινε FPGA run, RVV generation, πραγματική επιλογή LLC tiles ή patch στα εργαλεία.

## Αφετηρία και στόχος

Το υπάρχον NCHW forward+ReLU είχε αποκτήσει σωστό innermost width x με το πρόσθετο stock vector-order πέρασμα. Με την προσθήκη spatial BN, το maxfuse baseline δεν έδωσε τη ζητούμενη vectorization του MAC/ReLU.

Ξεκινάμε συνεπώς από NCHW, ώστε να μελετήσουμε πρώτα το scheduling χωρίς το ξεχωριστό πρόβλημα FLAT compaction. Αυτό είναι απλούστερο ως χειρισμός προσβάσεων/ορίων· δεν ισχυριζόμαστε ότι έχει αριθμητικά λιγότερους for axes από το FLAT.

Κάθε input είναι byte-identical με το ήδη ελεγμένο `fwd_relu_bn/NCHW/pluto_fusion_20261115/from_vector_relu/input.c` του ίδιου layer. Έχει 14 extracted statements και περιλαμβάνει το πραγματικό ήδη αναδιατεταγμένο forward+ReLU output και το BN.

## Typed/hybrid με GLPK

Χρησιμοποιήθηκε το υπάρχον `/home/stavros/pluto_glpk/polycc`, με explicit `--glpk`, `--typedfuse` ή `--hybridfuse`, PET/lastwriter, notile, prevector και nounrolljam.

| Layer | Typed | Hybrid |
|---|---|---|
| conv1_2 | Assertion DFP, χωρίς out.c | Ίδιο assertion, χωρίς out.c |
| conv2_2 | Παράγει C με width MAC/ReLU pragmas, native PASS | Παράγει C με width MAC/ReLU pragmas και splitting, native PASS |

Τα conv1_2 logs δείχνουν `framework-dfp.c:2792: find_permutable_dimensions_scc_based: Assertion '0' failed`. Ο αντίστοιχος πηγαίος κώδικας εκτελεί το assert όταν το `scale_shift_permutations` επιστρέψει μηδέν colored dimensions· περιγράφει την κατάσταση ως πιθανό bug του FCG auto-transformation. Δεν διορθώθηκε ούτε απομονώθηκε βαθύτερα η αιτία.

Στο conv2_2 τα δύο πρώτα outputs έχουν ήδη MAC/ReLU pragmas πριν από οποιοδήποτε επιπλέον tiling pass:

- [Typed conv2_2 C](conv2_2/typedfuse/out.c): 7 pragmas, μία marked MAC περιοχή και μία marked ReLU περιοχή.
- [Hybrid conv2_2 C](conv2_2/hybridfuse/out.c): 8 pragmas, τέσσερις marked MAC περιοχές λόγω splitting και μία ReLU περιοχή.

Η διανομή φάσεων διαφέρει από το κοινό channel pipeline του maxfuse baseline. Δεν αποδείχθηκε καλύτερη locality ή απόδοση. Mean/variance εξακολουθούν να έχουν reductions χωρίς pragma.

Το πρόσθετο identity/full-envelope vector-order πέρασμα απέτυχε και στις δύο conv2_2 εξόδους με exit 1, χωρίς τελικό vectorization/out.c. Ο χρόνος ήταν περίπου 2–4 s και RSS κάτω από 90 MiB, όχι εξάντληση των ορίων. Τα logs σταματούν μετά την ανάγνωση tile sizes σε πολλαπλές bands. **Η συγκεκριμένη αιτία αυτού του nonzero exit δεν έχει απομονωθεί**· δεν τη χαρακτηρίζουμε ως το ίδιο DFP assertion. Τα πρώτα out.c παραμένουν ανεξάρτητα αριθμητικά ελεγμένα αποτελέσματα.

**2/2 native programs PASS στον coroni**, ένα πρώτο output ανά policy για conv2_2, 3 datasets με bounds sanitizer. [CHECKS](../../../results/fusion/nchw_policy_20261115/CHECKS.json).

## Smartfuse ως πρόσθετο σημείο σύγκρισης

Δοκιμάστηκε στο `/home/stavros/pluto/polycc`, στις ίδιες byte-identical NCHW inputs, με αλλαγή μόνο της fusion πολιτικής από max σε smart. Ολοκληρώθηκε και στα δύο layers, όπως και το πρόσθετο identity/vector-order πέρασμα.

| Layer | Fusion-only output | Μετά το vector-order pass |
|---|---|---|
| conv1_2 | MAC innermost x με pragma· fused ReLU+mean χωρίς pragma | MAC παραμένει x· ReLU+mean γίνονται vector στο **k**, με strided NCHW accesses |
| conv2_2 | MAC innermost x με pragma· fused ReLU+mean χωρίς pragma | Ίδια διάκριση: MAC στο x, ReLU+mean στο **k** |

Συνολικά υπάρχουν 8 pragmas πριν και 10 μετά το πρόσθετο πέρασμα, αλλά ο αριθμός αυτός **δεν σημαίνει ότι όλα vectorize στο επιθυμητό πλάτος**.

Το κρίσιμο παράδειγμα στην τελική conv1_2 έξοδο είναι:

```c
#pragma vector always
for (t11=lbv;t11<=ubv;t11++) {
  R[t6][t11][t8][t10] = O[t6][t11][t8][t10] > 0 ? O[t6][t11][t8][t10] : 0;
  bn_sum[t11] += R[t6][t11][t8][t10];
}
```

Ο t11 είναι channel k, όχι x. Οι διαφορετικοί BN accumulators είναι ανεξάρτητοι, αλλά οι προσβάσεις R/O έχουν channel stride H×W. Δεν είναι η ζητούμενη contiguous width-vectorized ReLU και δεν παρουσιάζεται ως ίδιο αποτέλεσμα με NHWC.

- conv1_2: [fusion C](conv1_2/smartfuse/out.c), [μετά το vector pass](conv1_2/smartfuse/vectorization/out.c).
- conv2_2: [fusion C](conv2_2/smartfuse/out.c), [μετά το vector pass](conv2_2/smartfuse/vectorization/out.c).

**4/4 native programs PASS στον coroni**, δύο outputs ανά layer, 3 datasets με bounds sanitizer. [CHECKS](../../../results/fusion/nchw_smart_20261115/CHECKS.json).

## Επαλήθευση και συμπέρασμα για το επόμενο βήμα

Ελέγχθηκαν όλα τα raw O/ReLU R και όλα τα Xnorm/Y, mean/variance και EMA, bitwise για τα τρία datasets του υπάρχοντος ανεξάρτητου forward/BN oracle. Τα input hashes και τα έξι επιτυχώς ελεγμένα output hashes επαληθεύτηκαν. Δεν επαναλήφθηκαν tests των ίδιων inputs. Δεν έγιναν Spike/FPGA tests ή μετρήσεις επιδόσεων.

Δεν έχουμε μία policy που να δίνει ήδη το επιθυμητό πλήρες NCHW flow και στα δύο layers: maxfuse δεν δίνει τη σωστή MAC/ReLU σειρά, typed/hybrid αποτυγχάνουν στο conv1_2 και στο επόμενο tiling pass του conv2_2, ενώ smartfuse διορθώνει τον MAC αλλά η fused ReLU+mean διαλέγει strided channel vectorization.

Η επόμενη στοχευμένη διερεύνηση μπορεί να μείνει στο NCHW conv1_2: είτε χωρισμός ReLU από mean με επιλεκτικό grouping ώστε να παραμείνει width axis, είτε partial schedule για τον MAC διατηρώντας το επιθυμητό εξωτερικό max fusion. Τα `.fst`/`.precut` **δεν δοκιμάστηκαν ακόμη εδώ**. Η απαίτηση BN reductions παραμένει και μετά από οποιαδήποτε διόρθωση του MAC order.

## Αναπαραγωγή

Ο [run.py](run.py) χρησιμοποιεί τον κοινό invocation/audit helper. Τα defaults παράγουν τα typed/hybrid cases στο [cases.json](cases.json). Η επιλογή `--policies smartfuse` γράφει ξεχωριστό [cases_smart.json](cases_smart.json).

```sh
python3 experiments/fusion/nchw_policy_20261115/run.py
python3 experiments/fusion/nchw_policy_20261115/run.py --policies smartfuse
# Native checks στον coroni, μετά τη μεταφορά των sources:
python experiments/fusion/minivggnet_forward_relu_bn_20261115/check.py --cases experiments/fusion/nchw_policy_20261115/cases.json --sources out.c --bounds --out-dir artifacts/fusion/nchw_policy_20261115 --jobs 2
python experiments/fusion/minivggnet_forward_relu_bn_20261115/check.py --cases experiments/fusion/nchw_policy_20261115/cases_smart.json --sources out.c vectorization/out.c --bounds --out-dir artifacts/fusion/nchw_smart_20261115 --jobs 4
```

Όλα τα commands, logs, resource limits και provenance διατηρούνται ανά directory. Δεν τροποποιήθηκαν οι αρχικές NCHW είσοδοι ή τα υπάρχοντα FPGA kernels/plans.

[Ενιαία αναφορά forward fusion](../../../docs/FORWARD_FUSION.md).
