# Vectorized bases

24 τρέχουσες RVV βάσεις: <group>/<kernel>/rvv.c.
Οι παράγοντες output blocking και reduction-channel unroll είναι1.
Στα spatial kernels εκτίθενται τα3×3 taps για slides. Το NHWC διατηρεί τους
δύο βασικούς τρόπους προσπέλασης ως controls. Το scalar.c δείχνει τη μορφή
πριν από το RVV lowering.
