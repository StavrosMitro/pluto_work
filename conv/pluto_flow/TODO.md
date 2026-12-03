# Pluto flow TODO

- [ ] Στο `conv2_2 forward NCHW`, σύγκρινε στο board `load-only` και `load → slide → load`. Χρησιμοποίησε ίδιους factors `n,k,h`, ίδιο LMUL και ίδιο bitstream. Κατέγραψε τους κύκλους του kernel στα VLEN 512, 1024, 2048 και 4096. Το `python3 generate_unrolls.py --loads-only` παράγει τις παραλλαγές σύγκρισης από τον φάκελο του κελιού.
