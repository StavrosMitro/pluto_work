# Pluto tiling και fusion για conv2_2 forward FLAT

Ο Pluto `dc46216` δίνει ξεχωριστό bias pass πριν από τον MAC. Ο άξονας `t = 0..287` είναι το padded spatial stream της TileMind με stride 18 ανά γραμμή. Η αυτόματη επιλογή μεγέθους χρησιμοποιεί cache 2 MiB και στοιχεία FP32. [Εντολή Pluto](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

| Statement | Συντεταγμένες του band | Tile sizes |
|---|---|---|
| Bias | `n, k, t` | `32, 8, 512` |
| MAC | `n, k, t, c, 2c+r, 6c+2r+s` | `32, 16, 512, 32, 32, 32` |

Στο bias pass, το `t3` περνά από οκτώ tiles των 8 καναλιών εξόδου. Στον MAC, το `t3` περνά από τέσσερα tiles των 16 καναλιών. Κάθε tile καλύπτει όλα τα `n,t`. Τα `t5,t6,t7` δίνουν 18 reduction tiles που καλύπτουν όλους τους 576 όρους στη σειρά `c,r,s`. [Bias](tiled.c#L17) · [MAC](tiled.c#L30)

Η τελική σειρά point loops του MAC είναι `n,k,c,2c+r,6c+2r+s,t`. Ο Pluto σημειώνει για vectorization το `t7` του bias pass και το `t13` του MAC. Και τα δύο αντιστοιχούν σε όλο το συνεχόμενο span των 288 στοιχείων.
