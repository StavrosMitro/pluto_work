# Διάταξη ενεργών αρχείων

`fwd/` και `dweights/`: `reference/` (είσοδος), `flow/` (Pluto/TileMind και logs), `unrolls/` (RVV/host C και metadata).

`run_plan.csv/json`: αντιστοίχιση kernels στα bitstreams. `provenance/`: snapshots κατά validation. Τα ιστορικά logs μπορεί να περιέχουν το αρχικό experiment path· αυτό παραμένει compatibility symlink προς αυτόν τον φάκελο. Δεν υπάρχουν δεύτερα αντίγραφα kernels.

`update/` και `dweights_update/`: standalone update και fused dWeights + update flows· [αναφορά](UPDATE_FLOW.md). Το `update/rvv/` έχει δύο VLEN-agnostic policies, `cache_first/` και `vector_aware/`, κοινό `common.h`, χωρίς unrolling, και δικό του 21-entry run plan. Το fused παραμένει scalar-only. Δεν προστέθηκαν entries στο root forward/dWeights run plan.

Οι προηγούμενες implementations και το FC1 dWeights_update διαγράφηκαν κατόπιν ρητού αιτήματος. Οι κώδικες αναφοράς που χρησιμοποιούνται από τη νέα παραγωγή διατηρήθηκαν.
