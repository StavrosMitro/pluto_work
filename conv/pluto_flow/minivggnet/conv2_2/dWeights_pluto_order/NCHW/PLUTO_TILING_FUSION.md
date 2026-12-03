# Pluto tiling και fusion για conv2_2 dWeights NCHW

Ο Pluto `dc46216` βάζει το zero pass σε χωριστό band πριν από τον MAC. Η αυτόματη επιλογή μεγέθους χρησιμοποιεί cache 2 MiB και στοιχεία FP32. [Εντολή Pluto](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

| Statement | Συντεταγμένες του band | Tile sizes |
|---|---|---|
| Zero | `k, c, r, s` | `32, 32, 32, 512` |
| MAC | `k, c, r, s, n, 15n+h, 240n+15h+w` | `32, 8, 8, 512, 8, 8, 8` |

Στον MAC, τα `t2,t3` δίνουν 2 tiles του `k` και 8 tiles του `c`. Για κάθε ζεύγος, τα `t6,t7,t8` περνούν από 1.076 συνδυασμούς. Από αυτούς, 1.024 περιέχουν όρους και 52 έχουν κενό διάστημα του `n`. Το `simple.c` παραλείπει αυτά τα κενά tiles πριν φορτώσει τον accumulator. Οι μη κενοί συνδυασμοί καλύπτουν και τους 8.192 όρους στη σειρά `n,h,w`. [Tiled MAC](tiled.c#L33) · [simple.c](simple.c)

Η τελική σειρά point loops του MAC είναι `k,c,r,n,15n+h,240n+15h+w,s`. Ο Pluto σημειώνει τον συνεχόμενο άξονα `s = 0..2` ως `t9` στο zero pass και ως `t15` στον MAC. Κάθε lane ενημερώνει διαφορετικό στοιχείο του `dW`. [Zero pass](tiled.c#L16)
