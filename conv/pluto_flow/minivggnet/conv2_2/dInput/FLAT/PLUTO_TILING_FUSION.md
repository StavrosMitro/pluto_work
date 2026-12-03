# Pluto tiling και fusion για conv2_2 dInput FLAT

Ο Pluto `dc46216` βάζει το zero pass σε χωριστό band πριν από τον MAC. Το padding και η μετατροπή του dense gradient σε stream είναι έξω από το SCoP. Τα μεγέθη προκύπτουν από την αυτόματη επιλογή για 2 MiB και FP32. [Εντολή Pluto](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

| Statement | Συντεταγμένες του band | Tile sizes |
|---|---|---|
| Zero | `n,c,t` | `32,32,512` |
| MAC | `n,c,t,k,2k+r,6k+2r+s` | `32,16,512,24,24,24` |

Στο zero pass, το `t3` περνά από δύο tiles των 32 καναλιών του `dI`. Στον MAC, το `t3` δίνει τέσσερα tiles των 16 καναλιών και τα `t5,t6,t7` δίνουν 24 reduction tiles ανά output. Οι 576 όροι επισκέπτονται στη σειρά `k,r,s`. [Zero pass](tiled.c#L29) · [MAC](tiled.c#L42)

Η τελική σειρά point loops του MAC είναι `n,c,k,2k+r,6k+2r+s,t`. Ο Pluto σημειώνει το συνεχόμενο `t = 0..287` ως `t7` στο zero pass και ως `t13` στον MAC.
