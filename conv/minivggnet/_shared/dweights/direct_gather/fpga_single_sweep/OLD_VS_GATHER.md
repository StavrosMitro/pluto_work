# Παλιό packed im2col και νέο άμεσο gather: έλεγχος σύγκρισης

Τα πολλά TIMEOUT του νέου sweep δεν αποδεικνύουν ότι ευθύνεται το tiling.
Έχουν αλλάξει ταυτόχρονα η υλοποίηση των loads, το register blocking και
το whole-executable timeout. Δεν υπάρχει ακόμη απομονωμένη μέτρηση αιτίας.

## Τεκμηριωμένες διαφορές

Ο παλιός `im2col_gemm_e32` έκανε packing του im2col μία φορά ανά batch panel,
με unit/strided RVV accesses, και μετά GEMM με contiguous vle32 loads.
Δεν χρησιμοποιούσε indexed gather στο GEMM. Το copied microkernel είχε
σταθερό row block16 και scalar-operand prefetch/interleaving.
Δεν είχε το νέο Pluto/TileMind cache flow, αλλά είχε ήδη batch blocking:
TN1 στο conv1_2, TN2 στο conv2_2 για την παλιά FP32 N32 συλλογή.

Ο νέος kernel χρησιμοποιεί offsets και vluxei32 απευθείας από το X μέσα
στη reduction. Αποφεύγει το packed B, αλλά επαναλαμβάνει τα index loads και
gathers για κάθε output-row block. Το gathered vector επαναχρησιμοποιείται
στις R rows του συγκεκριμένου block. Επιπλέον δεσμεύεται index register group.
Π.χ. στο conv1_2, R1 σημαίνει32 row groups, ενώ R16 σημαίνει2. Αυτές είναι
λογικές επαναλήψεις φόρτωσης, όχι μέτρηση πραγματικών DDR bytes.

## Πραγματικά ιστορικά αποτελέσματα

Από `experiments/fpga/dweights_n32_exhaustive/runs/20261104_165736_8988b5/`,
metadata των `im2col_gemm_e32`, N32/NCHW/FP32:

| Layer | Bitstream | Παλιό PASS cycles | Whole-executable timeout |
|---|---|---:|---:|
| conv1_2 | L2_V1024 | 248441889 | 10s |
| conv2_2 | L2_V1024 | 233329710 | 10s |
| conv1_2 | L4_V2048 | 142136019 | 10s |
| conv2_2 | L4_V2048 | 118132681 | 10s |
| conv1_2 | L2_V4096 | 140092530 | 10s |
| conv2_2 | L2_V4096 | 114533316 | 10s |

Τα παλιά metadata ορίζουν `protocol=single_kernel_10s`, με timeout από
GPIO reset release μετά το programming/loading. Η τρέχουσα σάρωση ακολουθεί
τη νεότερη FC πολιτική8s για ολόκληρο executable. Το νέο timed total είναι
padding+generated gather dWeights, ενώ το όριο εκτέλεσης περιλαμβάνει επίσης
BSS initialization, dataset generation, offsets setup, validation και printing.
Τα ιστορικά compute cycles δεν συγκρίνονται απευθείας με αυτό το wall limit.

Τα παλιά αποτελέσματα είναι ιστορικά records διαφορετικού driver/protocol,
όχι νέα matched baseline στο σημερινό harness. Τα current timeout logs δεν
έχουν RESULT, άρα δεν ξέρουμε σε ποια φάση βρισκόταν ο κώδικας όταν κόπηκε.
Δεν χαρακτηρίζονται numerical failures ή αποδεδειγμένα gather hangs.

Για διάκριση αιτιών χρειάζεται χωριστό matched diagnostic: ίδιο harness,
δεδομένα, bitstream και timeout για παλιό packed GEMM και νέο gather,
με stage/timing evidence και συγκεκριμένα ίδια row factors όπου είναι εφικτό.
Το current plan/results δεν αλλάζει σιωπηρά κατά τη σύγκριση.

## Πλήρης έλεγχος ιστορικών TIMEOUT (2026-11-15)

Ελέγχθηκαν και τα 618 metadata του ιστορικού dweights_n32_exhaustive.
Βρέθηκαν 12 records για im2col_gemm_e32, όλα N32/NCHW/FP32, για conv1_2 και conv2_2.
Δεν υπήρχαν im2col records στα metadata των dweights_n32_total ή layers.
Τα πλήρη paths και αποτελέσματα αποθηκεύονται στο [historical_im2col_records.json](historical_im2col_records.json).

| Bitstream | Παλιό conv1_2 | Παλιό conv2_2 | Νέο conv1_2 PASS / TIMEOUT | Νέο conv2_2 PASS / TIMEOUT |
|---|---|---|---:|---:|
| L4_V512 | TIMEOUT | TIMEOUT | 0 / 19 | 3 / 16 |
| L2_V1024 | PASS | PASS | 0 / 14 | 8 / 11 |
| L4_V2048 | PASS | PASS | 3 / 5 | 10 / 4 |
| L2_V4096 | PASS | PASS | 3 / 1 | 7 / 1 |
| L4_V4096 (νέο) | Χωρίς ιστορικό record | Χωρίς ιστορικό record | 3 / 1 | 7 / 1 |

Εκτός του τωρινού sweep: τα παλιά L2_V256 είχαν και τα δύο TIMEOUT,
ενώ τα L4_V8192 είχαν και τα δύο PASS. Δεν βρέθηκε αντίστοιχο παλιό
im2col record για conv1_1 ή conv2_1 σε αυτή τη συλλογή.

Κάθε παλιό κελί αφορά ένα run μιας υλοποίησης. Τα νέα counts αφορούν
πολλαπλές παραλλαγές unroll/LMUL, επομένως δεν είναι άμεσα συγκρίσιμα ποσοστά.
Όλα τα παλιά 12 records είχαν όριο 10s· τα νέα έχουν 8s.
Συνεπώς τα TIMEOUT στο V512 προϋπήρχαν, ενώ στα V1024/V2048/V4096
το παλιό packed im2col ολοκληρωνόταν. Αυτό τεκμηριώνει διαφορά συμπεριφοράς,
αλλά δεν απομονώνει την επίδραση gather, register blocking, driver και ορίου.

Η κοινή σύγκριση με ίδιο driver/δεδομένα, 60s και τρεις επαναλήψεις ανά περίπτωση βρίσκεται στο [matched/README.md](matched/README.md), με [live report](matched/board_runs/COMPARISON.md).
