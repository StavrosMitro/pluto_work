# MiniVGGNet Momentum SGD ανά layer

Κάθε update cell έχει entry point `update_<layer>` και δικά του `scalar.c`, `tiled.c`, `schedule.json`, `simple.c` και harness. Τα BN1/BN2 και BN3/BN4 μοιράζονται ένα entry point ανά ζευγάρι. Κάθε layer το καλεί με τους δικούς του πίνακες παραμέτρων, velocities και gradients και με το learning rate της τρέχουσας επανάληψης.

| Layer | Πρώτη παράμετρος | Δεύτερη παράμετρος | RVV |
| --- | ---: | ---: | --- |
| conv1_1 | 864 βάρη | 32 bias | [update_conv1_1](../../../conv/pluto_coalesced_flow/minivggnet/conv1_1/update/FLAT/simple.c) |
| conv1_2 | 9.216 βάρη | 32 bias | [update_conv1_2](../../../conv/pluto_coalesced_flow/minivggnet/conv1_2/update/FLAT/simple.c) |
| conv2_1 | 18.432 βάρη | 64 bias | [update_conv2_1](../../../conv/pluto_coalesced_flow/minivggnet/conv2_1/update/FLAT/simple.c) |
| conv2_2 | 36.864 βάρη | 64 bias | [update_conv2_2](../../../conv/pluto_coalesced_flow/minivggnet/conv2_2/update/FLAT/simple.c) |
| fc1 | 2.097.152 βάρη | 512 bias | [update_fc1](../../../fc/pluto_coalesced_flow/minivggnet/fc1/update/NC/simple.c) |
| fc2 | 51.200 βάρη | 100 bias | [update_fc2](../../../fc/pluto_coalesced_flow/minivggnet/fc2/update/NC/simple.c) |
| bn1, bn2 | 32 gamma | 32 beta | [update_bn1_bn2](../../../operators/pluto_coalesced_flow/minivggnet/bn1_bn2/update/FLAT/simple.c) |
| bn3, bn4 | 64 gamma | 64 beta | [update_bn3_bn4](../../../operators/pluto_coalesced_flow/minivggnet/bn3_bn4/update/FLAT/simple.c) |
| bn5 | 512 gamma | 512 beta | [update_bn5](../../../operators/pluto_coalesced_flow/minivggnet/bn5/update/FLAT/simple.c) |

Το update χρησιμοποιεί momentum 0,9, clamp του velocity στο `[-1, 1]` και weight decay `5e-4` στα βάρη. Το bias, το gamma και το beta έχουν μηδενικό decay. Το clamp χρησιμοποιεί συγκρίσεις ώστε να διατηρεί τη συμπεριφορά των scalar συγκρίσεων και για NaN. Οι διαστάσεις αντιστοιχούν στα kernels του coalesced flow. Τα running statistics παραμένουν στο BatchNorm forward. ReLU και MaxPool δεν έχουν trainable παραμέτρους. [SGD του training code](../../../networks/minivggnet_e2e/src/kernel/train.c)

Η συνένωση των διαστάσεων παρέχει έναν συνεχόμενο δείκτη ανά παράμετρο. Parameter, gradient και velocity πρέπει να έχουν την ίδια φυσική σειρά. Το update είναι κοινό για NCHW και NHWC και αφορά το κύριο αντίγραφο των παραμέτρων. Η ανανέωση τυχόν packed αντιγράφων γίνεται από τον caller μετά το update.

Ο Pluto επιλέγει `p/32` μέσω `--determine-tile-size` και βάζει το velocity, το clamp και το update του parameter στο ίδιο band. Το RVV baseline κρατά τις ενδιάμεσες τιμές σε registers, με **ένα strip ανά βήμα** και σταθερό `e32,m2`. Διατηρεί τα όρια των tiles και ρυθμίζει ξανά το VL για το tail. Το FC2 bias των 100 στοιχείων ασκεί tail τεσσάρων στοιχείων.

```bash
python3 -B experiments/pluto_coalesced_flow/nonconv/generate_updates.py --retile
python3 -B experiments/pluto_coalesced_flow/nonconv/verify.py --updates all
```

Ο έλεγχος εκτελεί δύο διαδοχικά updates με διαφορετικά learning rates σε κάθε dataset και χρονομετρά το δεύτερο. Ελέγχει τις παραμέτρους, τα velocities, τη διατήρηση των gradients και τα όρια των πινάκων.

## Λίστα FPGA

Το coroni έχει 36 εκκρεμή tasks στο `~/pluto_work_runs/pluto_coalesced_audit_20261210/out/updates/tasks.json`. Κάθε `simple.c` έχει μία εκτέλεση στα `L2_V1024`, `L4_V2048`, `L2_V2048` και `L4_V4096`. Ο έλεγχος προετοιμασίας επιβεβαίωσε τα bitstreams, τα 9 FPGA images και τα μεγέθη των πακέτων μεταφοράς. Ο worker επιβεβαίωσε τη λίστα με dry run. [Αντίγραφο της λίστας](../conv2_2_board/update_tasks.json) · [Runner](../conv2_2_board/run_updates.py)

Η ουρά ξεκινά από τον παρακάτω κατάλογο στο coroni όταν ζητηθεί εκτέλεση. Ο runner χρησιμοποιεί το lock της ενεργής διαδικασίας, χτίζει προσωρινά ένα image ανά task και το αποδεσμεύει μετά τη χρήση.

```bash
cd ~/pluto_work_runs/pluto_coalesced_audit_20261210
python3 -Bu scripts/run_updates.py --root "$PWD" --session 36487.pts-2.coroni --execute
```
