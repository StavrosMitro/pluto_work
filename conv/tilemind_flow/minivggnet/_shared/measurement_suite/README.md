> **Παλιό κείμενο** (πριν την αναδιοργάνωση της 2026-12-02). Η ροή και οι διαδρομές που περιγράφει μπορεί να μην ισχύουν πια. Νέα δομή: [README](../../../../README.md) · χάρτης παλιών → νέων διαδρομών: `.restructure/moves_20261202.tsv`.

# Offline προετοιμασία κοινών μετρήσεων

Τα scripts δεν περιέχουν board deployment/run. Η βαριά μεταγλώττιση έγινε στον coroni, έως30 παράλληλα child commands.

| Αρχείο | Ρόλος |
|---|---|
| [driver.py](driver.py) | Παράγει κοινό total-layer C driver και contract· padding, dInput rotation/transpose και dense output μέσα στη μέτρηση |
| [prepare.py](prepare.py) | Independent references, host/Spike checks, FPGA compilation/linking, συμπίεση και manifests· επιλογή1–4 kernels |
| [baselines.py](baselines.py) | Επιλέγει72 παλιούς μετρημένους νικητές και δημιουργεί αντίγραφα/adapters με provenance |
| [materialize.py](materialize.py) | Αποσυμπιέζει μία έτοιμη εικόνα και ελέγχει hash/μήκος, χωρίς φόρτωση ή εκτέλεση |

Έτοιμα παραδοτέα:

- [conv1_1/conv2_1:3808 εγγραφές,982 binaries](../../../tilemind_prepared_20261113/README.md)
- [conv1_2/conv2_2:72 baseline εγγραφές/binaries](../../../tilemind_prepared_20261113_baselines/README.md)
- [Πρωτόκολλο μέτρησης και όρια των ελέγχων](../../../tilemind_prepared_20261113/MEASUREMENT_PROTOCOL.md)

Από το root του repo, αποσυμπίεση ήδη έτοιμης εικόνας:

```bash
python3 conv/minivggnet/_shared/measurement_suite/materialize.py --prepared conv/tilemind_prepared_20261113 --group p0000
```

Το `materialize.py` είναι αρκετό για τα παραδομένα binaries. Για rebuild χρειάζεται το πλήρες toolchain/runtime στον coroni. Server project: `/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project`.

Παράδειγμα offline επιλογής δύο IDs, από το server project:

```bash
/home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/venv/bin/python \
  conv/minivggnet/_shared/measurement_suite/prepare.py \
  --out-dir conv/tilemind_prepared_20261113 \
  --ara-root /home/smitropoulos/ara_alnet \
  --fpga-runtime conv/tilemind_prepared_20261113/runtime \
  --spike-runtime /home/smitropoulos/pluto_work_runs/minivgg_register_blocks_v2_20261111/runtime \
  --jobs 30 --stage images --ids 0 1
```

Τα IDs πρέπει να ανήκουν στην ίδια περίπτωση και στο ίδιο bitstream, χωρίς διπλότυπα, πλήθος1–4. Γράφει `images/custom_0_1/` και `selections/custom_0_1.json`, χωρίς να αντικαθιστά τη συνολική ουρά ή το `READY.json`. Τα ίδια IDs δεν πρέπει να εκτελεστούν επιπλέον και από την αρχική ομαδοποίηση. Το παράδειγμα χτίστηκε και αποσυμπιέστηκε με επαλήθευση hash, χωρίς board εκτέλεση.

Για πλήρες rebuild της νέας suite παραλείπονται τα `--ids` και χρησιμοποιείται `--stage all`. Για τα baselines προστίθεται `--source conv/tilemind_prepared_20261113_baseline_sources` και αλλάζει το output σε `conv/tilemind_prepared_20261113_baselines`. Τα στάδια `references`, `checks`, `objects`, `images` επιτρέπουν συνέχιση χωριστά. Τα αρχικά sources των παλιών μετρήσεων παραμένουν ανέπαφα.
