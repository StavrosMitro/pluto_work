# Pluto tiling και fusion για conv2_2 dWeights NHWC

Ο Pluto `dc46216` βάζει το zero pass σε χωριστό band πριν από τον MAC. Η αυτόματη επιλογή μεγέθους χρησιμοποιεί cache 2 MiB και στοιχεία FP32. [Εντολή Pluto](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

| Statement | Συντεταγμένες του band | Tile sizes |
|---|---|---|
| Zero | `r, s, c, k` | `32, 32, 32, 512` |
| MAC | `r, s, c, k, n, 15n+h, 240n+15h+w` | `32, 8, 8, 512, 16, 16, 16` |

Στο zero pass, το `t4` περνά από δύο tiles των 32 input channels. Στον MAC, το `t4` περνά από οκτώ tiles των 8 input channels. Για κάθε τέτοιο tile, τα `t6,t7,t8` δίνουν 512 reduction tiles που καλύπτουν και τους 8.192 όρους στη σειρά `n,h,w`. [Zero pass](tiled.c#L16) · [Tiled MAC](tiled.c#L31)

Η τελική σειρά point loops του MAC είναι `r,s,c,n,15n+h,240n+15h+w,k`. Ο Pluto σημειώνει το συνεχόμενο `k = 0..63` ως `t9` στο zero pass και ως `t15` στον MAC. Κάθε lane ενημερώνει διαφορετικό στοιχείο του `dW`.
