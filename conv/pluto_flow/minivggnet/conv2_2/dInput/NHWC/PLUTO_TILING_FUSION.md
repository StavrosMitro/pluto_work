# Pluto tiling και fusion για conv2_2 dInput NHWC

Ο Pluto `dc46216` βάζει το zero pass σε χωριστό band πριν από τον MAC. Το padding είναι έξω από το SCoP. Τα μεγέθη προκύπτουν από την αυτόματη επιλογή για 2 MiB και FP32. [Εντολή Pluto](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

| Statement | Συντεταγμένες του band | Tile sizes |
|---|---|---|
| Zero | `n,h,w,c` | `32,32,32,512` |
| MAC | `n,h,w,c,r,2r+s,189r+63s+k` | `32,80,80,80,160,160,512` |

Οι διαστάσεις `n,h,w,c,r,2r+s` χωρούν από ένα tile η καθεμία. Το `t8 = floor((189r+63s+k)/512)` δίνει δύο reduction tiles ανά output με 520 και 56 όρους αντίστοιχα. Ο MAC διατηρεί τη σειρά `n,h,w,c,r,2r+s,189r+63s+k` στα point loops. Οι 576 όροι για κάθε output επισκέπτονται στη σειρά `r,s,k`. [MAC](tiled.c#L42)

Το `--prevector` σημειώνει τον `c = 0..63` ως `t9` στο zero pass. Ο MAC παραμένει scalar με τον reduction άξονα `k` εσωτερικά. Η δοκιμή με `--maxfuse` έδωσε κοινή φάση zero και MAC με scalar άθροιση. Για το κελί κρατήθηκε το `--nofuse` όπως στα υπόλοιπα απλά kernels της ροής. [Zero pass](tiled.c#L29) · [simple.c](simple.c)
