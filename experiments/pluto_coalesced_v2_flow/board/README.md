# pluto_coalesced_v2_flow στο board

Σχέδιο και κανόνες επιλογής: [todo/coalesced_v2](../../../todo/coalesced_v2/README.md). Run root στο coroni: `~/pluto_work_runs/pluto_coalesced_v2_20261214` (χωριστό από το v1).

## Αρχεία

- **`build.py`, `run_baselines.py`, `run_unrolls.py`, `worker_coroni.py`:** αντίγραφα αυτών που έτρεξαν το v1 (ίδιο md5 με το coroni, 14/12). Η μόνη αλλαγή είναι στο `build.py`, που γράφει `flow='pluto_coalesced_v2_flow'` στα metadata του image. Το binary δεν επηρεάζεται.
- **`make_tasks.py`:** τρέχει στο workstation και γράφει τη λίστα runs `tasks_v2.json`.
- **`run_v2.py`:** τρέχει στο coroni. Χρησιμοποιεί τα ίδια build, Spike, worker και timed scope με το v1. Τρέχει τα stages με αυτή τη σειρά:

| Stage | Τι τρέχει | Timeout |
|---|---|---|
| `slide_test` | 3 kernels `grouped_alt` | 75 s |
| `main` | | 30 s |
| `flat` | | 45 s |
| `reduction` | | 35 s, και κάθε TIMEOUT μία ακόμη φορά με 75 s |

Αν κολλήσει κάποιο `slide_test`, γράφεται `runs/SLIDE_HANG` και στο stage `reduction` μένουν μόνο τα variants με `us=1`.

## Εκτέλεση

```bash
R=pluto_work_runs/pluto_coalesced_v2_20261214
python3 -B experiments/pluto_coalesced_v2_flow/board/make_tasks.py
rsync -a experiments/pluto_coalesced_v2_flow/board/{build.py,run_baselines.py,run_unrolls.py,worker_coroni.py,run_v2.py} coroni:$R/scripts/
rsync -a experiments/pluto_coalesced_v2_flow/board/tasks_v2.json coroni:$R/
for l in conv2_2 conv2_1 conv1_2 conv1_1; do
  rsync -a --delete --exclude __pycache__ conv/pluto_coalesced_v2_flow/minivggnet/$l/ coroni:$R/src/$l/
done
ssh coroni "cd ~/$R && /usr/bin/python3 -Bu scripts/run_v2.py --root \$PWD --session 36487.pts-2.coroni --tasks tasks_v2.json"   # έλεγχος
ssh coroni "cd ~/$R && setsid nohup /usr/bin/python3 -Bu scripts/run_v2.py --root \$PWD --session 36487.pts-2.coroni \
  --tasks tasks_v2.json --execute > runs/driver.log 2>&1 < /dev/null &"
```

- **Παύση:** `touch runs/<layer>/STOP`. Το τρέχον run τελειώνει πρώτα.
- **Συλλογή:** για κάθε layer τρέχει ο collector του v1 με τις διαδρομές του v2. Το packing και το `total_with_packing` έρχονται από τα `status.json`, γιατί το `results.csv` δεν τα έχει.

```bash
python3 experiments/pluto_coalesced_flow/conv2_2_board/collect.py --layer conv2_1 \
  --remote coroni:pluto_work_runs/pluto_coalesced_v2_20261214/runs/conv2_1/ \
  --out results/pluto_coalesced_v2_flow/conv2_1 --cells conv/pluto_coalesced_v2_flow/minivggnet/conv2_1 \
  --tags L2_V1024,L4_V2048 --spike-files ''
```

## Έλεγχος πριν από το board

- **Host:** `verify.py host`, scalar.c και tiled.c έναντι της reference του pluto_flow. 82/82 PASS.
- **Compile:** 3.108 variants με τα flags του board, χωρίς warnings.
- **Spike:**
  - `verify.py spike --coverage`, VLEN 1024 και 2048.
  - `investigation/scripts/nhwc_instret.py`, όλα τα db NHWC.
  - Τα NHWC με full taps (`_ur3_us3_`) αθροίζουν κάθε έξοδο με σειρά (c, r, s), όπως το TileMind, αντί για (r, s, c). Γι' αυτό το Spike τα ελέγχει με όριο στρογγυλέματος `|Δ| ≤ 2e-5 (1 + |ref|)`. Η μέγιστη απόκλιση είναι 5.7e-6.
  - Ο harness του board συγκρίνει bit προς bit, οπότε στο board αυτά τα variants βγαίνουν `NUMERICAL_FAIL` με σωστούς κύκλους.
- **Πριν από κάθε run του board:** κάθε horizontal dW (NO_CHECK στο board) περνά πρώτα Spike στο coroni, με την ίδια πηγή και το ίδιο VLEN, όπως στο v1.

## Αλλαγή 7: lean horizontal dW (15/12)

Τα `*_grouped_alt_lean` είναι τα ίδια register blocks με λιγότερες scalar εντολές ανά strip ([README του v2](../../../conv/pluto_coalesced_v2_flow/README.md), αλλαγή 7). Τρέχουν στο ίδιο run root, αφού τελειώσουν οι προηγούμενοι drivers, με δύο λίστες:

- **`tasks_v2_lean_top.json`:** τα lean αντίστοιχα των 5 καλύτερων `grouped_alt` του v2 ανά (layer, κελί, bitstream). Δίνει γρήγορα την απάντηση A/B.
- **`tasks_v2_lean_rest.json`:** όλα τα υπόλοιπα lean variants, εξαντλητικά όπως το αρχικό sweep.

```bash
R=pluto_work_runs/pluto_coalesced_v2_20261214
ssh coroni "cd ~/$R/runs && /usr/bin/python3 -c \"
import json, glob
for f in glob.glob('conv*/L*/*/status.json'):
    s = json.load(open(f)); t = s['task']
    print(','.join(str(x) for x in (f.split('/')[0], t['bitstream'], t['cell'], t['variant'], s['result'], s.get('kernel',''), s.get('total',''), s.get('packing',''), s.get('total_with_packing',''))))
\"" > /tmp/v2_status.csv
python3 -B experiments/pluto_coalesced_v2_flow/board/make_tasks.py --lean /tmp/v2_status.csv --out experiments/pluto_coalesced_v2_flow/board/tasks_v2_lean.json
rsync -a experiments/pluto_coalesced_v2_flow/board/{run_v2.py,tasks_v2_lean_top.json,tasks_v2_lean_rest.json} coroni:$R/scripts/
for l in conv2_2 conv2_1 conv1_2 conv1_1; do
  rsync -a --delete --exclude __pycache__ conv/pluto_coalesced_v2_flow/minivggnet/$l/ coroni:$R/src/$l/
done
# ο δεύτερος driver περιμένει το lock του πρώτου
for part in top rest; do
  ssh coroni "cd ~/$R && setsid nohup /usr/bin/python3 -Bu scripts/run_v2.py --root \$PWD --session 36487.pts-2.coroni \
    --tasks scripts/tasks_v2_lean_$part.json --execute > runs/driver_lean_$part.log 2>&1 < /dev/null &"
done
```

## Διακοπές JTAG (15/12)

Στις 13:36 και στις 13:47 το xsdb δεν βρήκε το PSU target (`no targets found ... available targets: none`), με φορτίο coroni ~38. Λίγα δευτερόλεπτα μετά το `targets` έδειχνε κανονικά το board. Ο driver σταμάτησε με `xsdb transfer failed`, και ο επόμενος στην ουρά με `BlockingIOError` στο `FPGA_CONTROLLER.lock`, γιατί ο πρώτος δεν είχε κλείσει ακόμα. Διορθώσεις στα δικά μας scripts (worker και driver· οι kernels δεν αλλάζουν):

- **`worker_coroni.py` `stage()`:** περιμένει έως 30 s να φανεί το PSU και κάνει τη μεταφορά έως 3 φορές (20 s ανάμεσα). Το md5 μετά τη μεταφορά μένει όπως ήταν.
- **`worker_coroni.py` `main()`:** περιμένει έως 60 s το `FPGA_CONTROLLER.lock` αντί να αποτυγχάνει αμέσως.
- **`run_v2.py` `retry_timeouts()`:** ξανατρέχει και όσα tasks έχουν ήδη αρχειοθετηθεί στο `runs/<layer>/<label>_first_timeout/` χωρίς νέο αποτέλεσμα (τα 5 conv2_1 L4 NCHW, `tasks_v2_retry_conv2_1.json`).

Κάθε driver συνεχίζει από όπου σταμάτησε: τα tasks με `status.json` παραλείπονται. Logs: `runs/driver_second_{b,c}.log`, `runs/driver_retry_{b,c}.log`.
