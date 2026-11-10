# Skewed scalar (stock Pluto)

Αυτόματο tiling του **αμετάβλητου** Pluto (`~/pluto`) για LLC 2 MiB, με ελεύθερο scheduling (skewing).
Χωρίς `--identity`, χωρίς χειροκίνητα `tile.sizes`, χωρίς το ιδιωτικό patch, χωρίς unroll.
Παράγεται από το [produce_skewed.py](../produce_skewed.py). Είσοδοι: [scalar/](../scalar/README.md).

Flags: `--pet` `--noparallel` `--intratileopt` `--nodiamond-tile` `--tile` `--determine-tile-size` `--cache-size=2097152` `--data-element-size=4` `--ufactor=1` `--nounrolljam`.

| Kernel | Τελικό schedule | Tiles: μέγεθος → πλήθος | Εσωτερικό loop | Έλεγχος |
|---|---|---|---|---|
| nchw_conv1_2_n32 | `(n/32, c/16, h/16, w/512, k/32, (2k+r)/32, (6k+2r+s)/32, n, c, h, k, 2k+r, 6k+2r+s, w)` | n/32→1, c/16→2, h/16→2, w/512→1, k/32→1, 2k+r/32→3, 6k+2r+s/32→7 | w | PASS |
| nchw_conv2_2_n32 | `(n/32, c/16, h/16, w/512, k/32, (2k+r)/32, (6k+2r+s)/32, n, c, h, k, 2k+r, 6k+2r+s, w)` | n/32→1, c/16→4, h/16→1, w/512→1, k/32→2, 2k+r/32→5, 6k+2r+s/32→13 | w | PASS |
| nhwc_conv1_2_n32 | `(n/32, h/5, w/5, c/512, k/10, (2k+r)/10, (6k+2r+s)/10, n, h, w, k, 2k+r, 6k+2r+s, c)` | n/32→1, h/5→7, w/5→7, c/512→1, k/10→4, 2k+r/10→7, 6k+2r+s/10→20 | c | PASS |
| nhwc_conv2_2_n32 | `(n/32, h/5, w/5, c/512, k/10, (2k+r)/10, (6k+2r+s)/10, n, h, w, k, 2k+r, 6k+2r+s, c)` | n/32→1, h/5→4, w/5→4, c/512→1, k/10→7, 2k+r/10→13, 6k+2r+s/10→39 | c | PASS |
| flat_conv1_2_n32 | `(n/32, c/16, t/512, k/32, (2k+r)/32, (6k+2r+s)/32, n, c, k, 2k+r, 6k+2r+s, t)` | n/32→1, c/16→2, t/512→3, k/32→1, 2k+r/32→3, 6k+2r+s/32→7 | t | PASS |
| flat_conv2_2_n32 | `(n/32, c/16, t/512, k/32, (2k+r)/32, (6k+2r+s)/32, n, c, k, 2k+r, 6k+2r+s, t)` | n/32→1, c/16→4, t/512→1, k/32→2, 2k+r/32→5, 6k+2r+s/32→13 | t | PASS |

Το πλήθος είναι οι τιμές του δείκτη tile στο εύρος της συντεταγμένης. Για τις skewed
συντεταγμένες (π.χ. 2k+r) δεν είναι όλοι οι συνδυασμοί με τους άλλους δείκτες μη κενοί.
Ο έλεγχος είναι ο ανεξάρτητος checker του dInput (scatter reference). Δεν έγινε πρόσβαση στο FPGA.
