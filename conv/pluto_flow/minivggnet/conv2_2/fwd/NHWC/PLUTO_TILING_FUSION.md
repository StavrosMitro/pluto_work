# Tiling και fusion του Pluto για conv2_2 forward NHWC

Ο Pluto `dc46216` έτρεξε με PET, `--coeff-bound=2048`, `--nofuse`, `--intratileopt` και `--prevector`. Διάλεξε τα tile sizes με `--determine-tile-size`, cache 2 MiB και στοιχεία FP32. Η εντολή με `--nofuse` αναπαρήγαγε το C και το CLooG του κελιού byte προς byte. Ο έλεγχος με `--smartfuse` έδωσε τα ίδια αρχεία. [Πλήρης εντολή](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

## Bands και tile sizes

Τα δύο statements έχουν διαφορετική πρώτη συντεταγμένη στο schedule. Η `0` βάζει όλο το bias initialization πριν από τη φάση MAC με συντεταγμένη `1`.

```text
S1  bias  (0, n, h, w, k, 0, 0,    0)
S2  MAC   (1, n, h, w, k, r, 2r+s, 189r+63s+c)
```

| Statement | Συντεταγμένες του band | Tile sizes | Ενεργά tile loops στο C |
|---|---|---|---|
| Bias | `n, h, w, k` | `32, 32, 32, 512` | Ένα tile για όλο το `O` |
| MAC | `n, h, w, k, r, 2r+s, 189r+63s+c` | `32, 8, 8, 512, 8, 8, 8` | `t3 = 0..1`, `t4 = 0..1`, `t8 = 0..70` |

Το MAC καλύπτει όλα τα `n` και `k` σε κάθε χωρικό tile 8×8. Το `t8` είναι το `floor((189r+63s+c)/8)`. Από τα 71 reduction tiles, 63 έχουν οκτώ όρους και οκτώ έχουν εννέα, για 576 όρους ανά output. [Tiled MAC](tiled.c#L31)

Μετά το `--intratileopt`, ο MAC έχει σειρά point loops `n, h, w, r, 2r+s, 189r+63s+c, k`. Τα `t12,t13,t14` υλοποιούν τις τρεις reduction συντεταγμένες. Το `--prevector` σημειώνει το συνεχόμενο `k = 0..63` και στις δύο φάσεις, ως `t9` στο bias και `t15` στον MAC. [Bias και prevector](tiled.c#L18) · [MAC και prevector](tiled.c#L37)

## Εκτέλεση των δύο φάσεων

```text
Για κάθε output (n,h,w,k):
    O[n][h][w][k] = bias[k]

Για κάθε χωρικό tile (t3,t4):
    Για κάθε reduction tile t8 = 0..70:
        O += MAC των όρων του t8
```

Το bias και ο MAC εκτελούνται σε χωριστά loops. Το `simple.c` ακολουθεί αυτή τη διάταξη, οπότε ο πρώτος MAC φορτώνει το `O` που περιέχει ήδη το bias και οι επόμενοι φορτώνουν τα partial sums. [simple.c](simple.c)
