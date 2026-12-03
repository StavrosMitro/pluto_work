# Pluto tiling και fusion για conv2_2 forward NCHW

Ο Pluto `dc46216` χωρίζει την αρχικοποίηση bias από τον MAC. Τα schedules ξεκινούν με `0` για το bias και `1` για τον MAC. Οι διαστάσεις και τα μεγέθη προκύπτουν από την αυτόματη επιλογή για 2 MiB και FP32. [Εντολή Pluto](pluto_command.txt) · [CLooG](tiled.pluto.cloog)

| Statement | Συντεταγμένες του band | Tile sizes |
|---|---|---|
| Bias | `n, k, h, w` | `32, 8, 32, 512` |
| MAC | `n, k, h, w, c, 2c+r, 6c+2r+s` | `32, 16, 16, 512, 32, 32, 32` |

Στο bias pass, το `t3` περνά από οκτώ tiles των 8 καναλιών εξόδου. Στον MAC, το `t3` περνά από τέσσερα tiles των 16 καναλιών. Κάθε tile καλύπτει όλα τα `n,h,w` και έχει 18 reduction tiles από τα `t6,t7,t8`. Οι τρεις reduction συντεταγμένες καλύπτουν τους 576 όρους στη σειρά `c,r,s`. [Παραγόμενα loops](tiled.c#L18)

Με το `--intratileopt` ο MAC έχει σειρά point loops `n,k,h,c,2c+r,6c+2r+s,w`. Το `--prevector` σημειώνει το συνεχόμενο `w = 0..15`, ως `t9` στο bias και `t15` στον MAC. [Bias](tiled.c#L18) · [MAC](tiled.c#L31)
