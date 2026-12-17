# MiniVGGNet FLAT dInput: αρχεία της τρέχουσας ροής

2026-11-10. Case: conv1_2, batch N=32, C=K=32, P=Q=32, FLAT t=1088.
Χρησιμοποιήθηκε η ενεργή ροή χωρίς αλλαγή: πρώτη φάση με intratileopt για
vectorization, τελική εφαρμογή tiles με identity/nointratileopt.
Δεν παράχθηκε RVV κώδικας και δεν εκτελέστηκε Spike ή board.

## Αρχεία με τη σειρά του flow

| Στάδιο | Αρχείο για άνοιγμα | Τι θα δεις |
|---|---|---|
| Αρχική είσοδος | [input.c](input.c) | Αρχική σειρά n,c,t,k,r,s και εκφράσεις bounds όπως 32*(32+2) |
| Κανονικοποίηση αρχικής εισόδου | [probe/input.c](flow/probe/input.c) | Ίδια σειρά, σταθερά bounds 1088/1158 |
| Πρώτη έξοδος Pluto | [scheduled.c](flow/probe/scheduled.c) | Ουσιαστικά untiled C με σειρά n,c,k,r,s,t και vector pragma στο t |
| Διατηρούμενο C για το επόμενο pass | [normalized_input.c](flow/probe/normalized_input.c) | Η ίδια νέα σειρά, επιλυμένα lbv/ubv, SCoP και διατηρημένο pragma |
| Band του διατηρούμενου C | [band_probe/pluto.log](../../tss/tilemind/runs/minivgg_dinput_flat_n32_2026-11-10/flow/probe/band_probe/pluto.log) | Outermost band t9,t11,t14 = n,c,k |
| Αντιστοίχιση ονομάτων | [probe.json](flow/probe/probe.json) | Generated → original axes, ranges, flags, hashes |
| Μοντέλο χωρητικότητας | [model.json](flow/tilemind/model.json) | Band, πλήρη untiled extents, footprints και budget |
| Config προς TileMind | [ilp_params.py](flow/tilemind/ilp_params.py) | Τρεις μεταβλητές, κοινό LLC constraint και objective |
| Εκτέλεση upstream solver | [tilemind.log](../../tss/tilemind/runs/minivgg_dinput_flat_n32_2026-11-10/flow/tilemind/tilemind.log) | Optimal και η μία λύση του CBC |
| Όλοι οι εφικτοί υποψήφιοι | [candidates.json](flow/tilemind/candidates.json) | 182 εφικτοί από 216 συνδυασμούς διαιρετών |
| Επιλεγμένα μεγέθη προς το τελικό Pluto | [tile.sizes](flow/scalar/tiles_8_32_16/tile.sizes) | 8,32,16 για n,c,k |
| Αυθεντική τελική έξοδος Pluto | [out.c](flow/scalar/tiles_8_32_16/out.c) | n tile, k tile, point n,c,k,r,s και εσωτερικό vector t |
| Τελικό Pluto log | [pluto.log](../../tss/tilemind/runs/minivgg_dinput_flat_n32_2026-11-10/flow/scalar/tiles_8_32_16/pluto.log) | Εφαρμοσμένο schedule και vector marking |
| Αποφάσεις ανά VLEN/LMUL | [result.json](flow/result.json) | Και τα 24 ζεύγη, scalar paths και μετρικές επιλογής |

Το `flow/tilemind/tile.sizes` είναι η μία λύση CBC. Στο matrix mode τα sizes
που πραγματικά χρησιμοποιούνται βρίσκονται στα `flow/variants/*/tile.sizes`
και στους αντίστοιχους canonical scalar φακέλους.

## Αποτέλεσμα

| Μέγεθος | Τιμή |
|---|---|
| Πράξη | O[n][c][t] += I[n][k][t+34*r+s] * W[c][k][r][s] |
| Band που κάνει tile το τελικό pass | n,c,k |
| Επιλεγμένα tiles | **Tn=8, Tc=32, Tk=16** |
| Πλήρη untiled extents | r=3, s=3, **t=1088** |
| Cache tiles | 4 n tiles × 1 c tile × 2 k tiles = **8** |
| I footprint | 8×16×1158×4 = 592.896 bytes |
| W footprint | 32×16×3×3×4 = 18.432 bytes |
| O footprint | 8×32×1088×4 = 1.114.112 bytes |
| Συνολικό εκτιμώμενο footprint | **1.725.440 / 2.097.152 bytes** |
| Εφικτοί συνδυασμοί | 182 από 216 |
| Ζεύγη VLEN/LMUL | **24 selected, 0 skipped** |
| Μοναδικά scalar C | **1**, αντιγραμμένο αμετάβλητο σε κάθε variant |

Το τελικό C, με επεξηγηματικά ονόματα, έχει αυτή τη δομή:

```text
για n_tile = 0,8,16,24
  για k_tile = 0,16
    για n στο τρέχον n tile
      για c = 0..31
        για k στο τρέχον k tile
          για r = 0..2
            για s = 0..2
              vector point t = 0..1087
```

Τα πραγματικά ονόματα είναι στο `out.c`: t1/t3 οι tile counters,
t4 το n, t5 το c, t6 το k, t7/t8 τα r/s και t9 ο vector t.
Δεν έγινε cache tiling στο t. Το μελλοντικό RVV strip-mining θα γίνει μέσα
στο πλήρες εύρος του t. Επειδή κόβεται το reduction k, το RVV στάδιο πρέπει
να διαχειριστεί σωστά τα partial sums ανά k tile· εδώ ελέγχθηκε το scalar C.

## Scalar C ανά VLEN/LMUL

Κάθε link παρακάτω ανοίγει το αντίστοιχο `out.c`. Όλα είναι byte-identical,
επειδή το vector t είναι εκτός band και η πολιτική επέλεξε τα ίδια cache tiles.
Στον ίδιο φάκελο υπάρχουν `variant.json` και `tile.sizes`.

| VLEN σε bits | LMUL 1 | LMUL 2 | LMUL 4 | LMUL 8 |
|---:|---|---|---|---|
| 256 | [C](flow/variants/v256_m1/out.c) | [C](flow/variants/v256_m2/out.c) | [C](flow/variants/v256_m4/out.c) | [C](flow/variants/v256_m8/out.c) |
| 512 | [C](flow/variants/v512_m1/out.c) | [C](flow/variants/v512_m2/out.c) | [C](flow/variants/v512_m4/out.c) | [C](flow/variants/v512_m8/out.c) |
| 1024 | [C](flow/variants/v1024_m1/out.c) | [C](flow/variants/v1024_m2/out.c) | [C](flow/variants/v1024_m4/out.c) | [C](flow/variants/v1024_m8/out.c) |
| 2048 | [C](flow/variants/v2048_m1/out.c) | [C](flow/variants/v2048_m2/out.c) | [C](flow/variants/v2048_m4/out.c) | [C](flow/variants/v2048_m8/out.c) |
| 4096 | [C](flow/variants/v4096_m1/out.c) | [C](flow/variants/v4096_m2/out.c) | [C](flow/variants/v4096_m4/out.c) | [C](flow/variants/v4096_m8/out.c) |
| 8192 | [C](flow/variants/v8192_m1/out.c) | [C](flow/variants/v8192_m2/out.c) | [C](flow/variants/v8192_m4/out.c) | [C](flow/variants/v8192_m8/out.c) |

Δεν απορρίφθηκε μεγαλύτερο LMUL: σε κάθε βήμα αυξάνει το μέσο ενεργό μήκος
για το t=1088. Αυτό δεν σημαίνει ότι γεμίζει πάντα ολόκληρο το group ή ότι
είναι ταχύτερο. Π.χ. στο VLEN1024/m8, VLMAX=256 και 1088 στοιχεία χρειάζονται
5 strips, μέσο ενεργό μήκος 217,6 και μέση χρήση group 85%.

## Έλεγχος και αναπαραγωγή

Έγινε μία μεταγλώττιση και ένας host-only checker στο μοναδικό scalar C,
με μικρούς ακέραιους FP32 και double reference για κάθε output:

```text
outputs 1114112 mismatches 0 max_error 0.0
exit code: 0
```

- [Host checker](flow/scalar/tiles_8_32_16/host_check.c).
- [Εντολές host](flow/scalar/tiles_8_32_16/host_commands.json),
  [build log](../../tss/tilemind/runs/minivgg_dinput_flat_n32_2026-11-10/flow/scalar/tiles_8_32_16/build.log), [check log](../../tss/tilemind/runs/minivgg_dinput_flat_n32_2026-11-10/flow/scalar/tiles_8_32_16/check.log).
- [Validation και hashes](validation.json): επιβεβαιώθηκε ίδια SHA256 και στις 24 copies.
- [Ακριβής εντολή flow και provenance εισόδου](command.json), [flow log](../../tss/tilemind/runs/minivgg_dinput_flat_n32_2026-11-10/flow.log).
- [Flags τελικού Pluto](flow/scalar/tiles_8_32_16/command.json): περιλαμβάνουν
  `--identity --nointratileopt --nounrolljam`.

Η είσοδος αντιγράφηκε μόνιμα ως `input.c` από το ιστορικό FLAT N32 demo.
Χρησιμοποιήθηκε μόνο εκείνο το C, όχι ο παλιός adapter, patched solver ή venv.
Η σημερινή εκτέλεση χρησιμοποιεί αποκλειστικά την αμετάβλητη εγκατάσταση TileMind.
Όλα τα links αυτού του δείκτη αφορούν μόνιμα αρχεία του project, όχι `/tmp`.

Δεν έγινε αλλαγή του ενεργού flow, RVV generation, Spike, board execution ή
performance measurement. Το αριθμητικό αποτέλεσμα αφορά τα συγκεκριμένα
δεδομένα του host checker, όχι γενική απόδειξη για αυθαίρετα floating-point δεδομένα.
