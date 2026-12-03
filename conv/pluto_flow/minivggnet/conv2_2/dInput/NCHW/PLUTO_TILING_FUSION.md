# Pluto tiling και fusion για conv2_2 dInput NCHW

Ο Pluto `dc46216` βάζει το zero pass σε χωριστό band πριν από τον MAC. Το padding είναι έξω από το SCoP. Τα μεγέθη προκύπτουν από την αυτόματη επιλογή για 2 MiB και FP32. [Εντολή Pluto](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

| Statement | Συντεταγμένες του band | Tile sizes |
|---|---|---|
| Zero | `n,c,h,w` | `32,32,32,512` |
| MAC | `n,c,h,w,k,2k+r,6k+2r+s` | `32,16,16,512,24,24,24` |

Στο zero pass, το `t3` περνά από δύο tiles των 32 καναλιών του `dI`. Στον MAC, το `t3` δίνει τέσσερα tiles των 16 καναλιών και τα `t6,t7,t8` δίνουν 24 reduction tiles ανά output. Οι 576 όροι επισκέπτονται στη σειρά `k,r,s`. [Zero pass](tiled.c#L29) · [MAC](tiled.c#L44)

Η τελική σειρά point loops του MAC είναι `n,c,h,k,2k+r,6k+2r+s,w`. Ο Pluto σημειώνει το συνεχόμενο `w = 0..15` ως `t9` στο zero pass και ως `t15` στον MAC.
