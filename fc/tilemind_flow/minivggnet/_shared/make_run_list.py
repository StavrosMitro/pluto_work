#!/usr/bin/env python3
"""The board runs of the FC register-blocked variants: every (bitstream, run,
variant) whose vector strips are all full (100% VL usage).

    make_run_list.py  -> run_list.csv (one row per variant to run), RUN_LIST.md

Rule (decision 2026-11-06): a variant runs on a bitstream only when
VLMAX = VLEN/32 * LMUL divides the length NV of the vector loop of its run
(fp32). All sizes are powers of 2, so this is VLMAX <= NV. Anything below
100% VL usage is left out.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'fc/tilemind_flow/minivggnet/_shared'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
from workspace_paths import os

HERE = str(_ws.resource(_workspace_root / 'fc/minivggnet/_shared'))
# The available bitstreams: 2 lanes with VLEN 256, 1024, 4096; 4 lanes with 512, 2048, 8192.
BITSTREAMS = [("L2_V256", 256), ("L2_V1024", 1024), ("L2_V4096", 4096),
              ("L4_V512", 512), ("L4_V2048", 2048), ("L4_V8192", 8192)]
# Forward RAR duplicates Forward PET and is excluded from board runs.
RUNS = [("fwd_auto_pet", 512), ("dw_auto_pet", 512), ("dw_auto_rar", 32), ("dwu_maxfuse", 512)]


def main():
    rows = []
    for run, nv in RUNS:
        variants = list(csv.DictReader(open(os.path.join(HERE, run, "unrolled", "variants.csv"))))
        for bs, vlen in BITSTREAMS:
            for v in variants:
                vlmax = vlen // 32 * int(v["LMUL"])
                if nv % vlmax == 0:
                    rows.append(dict(bitstream=bs, lanes=int(bs[1]), VLEN=vlen, run=run, NV=nv, variant=v["variant"],
                                     LMUL=v["LMUL"], U=v["U"], VLMAX=vlmax, strips=nv // vlmax))
    with open(os.path.join(HERE, "run_list.csv"), "w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)

    def urange(lmul_rows):
        us = sorted(int(r["U"]) for r in lmul_rows)
        return "U %d–%d" % (us[0], us[-1]) if len(us) > 1 else "U %d" % us[0]

    md = ["# FC1: τι τρέχει στο board",
          "",
          "Παράγεται από το [make_run_list.py](make_run_list.py). Κριτήριο: **100% χρήση του VL**, δηλαδή το",
          "VLMAX = VLEN/32 × LMUL διαιρεί το μήκος του vector loop: 512 για forward και dW pet, 32 για dW rar.",
          "Μόνο db variants (`<run>/unrolled/`). Αναλυτικά, μία γραμμή ανά variant: [run_list.csv](run_list.csv).",
          "",
          "| Lanes | Bitstream | Run | m1 | m2 | m4 | m8 | Variants |",
          "|---:|---|---|---|---|---|---|---:|"]
    total = 0
    for bs, vlen in BITSTREAMS:
        for run, nv in RUNS:
            sel = [r for r in rows if r["bitstream"] == bs and r["run"] == run]
            cells = []
            for lmul in ("1", "2", "4", "8"):
                lr = [r for r in sel if r["LMUL"] == lmul]
                cells.append("%s (VL %d)" % (urange(lr), lr[0]["VLMAX"]) if lr else "—")
            md.append("| %s | %s | %s | %s | %d |" % (bs[1], bs, run, " | ".join(cells), len(sel)))
            total += len(sel)
    binaries = len({(r["bitstream"], r["run"]) for r in rows})
    md += ["",
           "**Σύνολο: %d variants σε %d τρεξίματα του board** (ένα binary ανά run και bitstream). Το dW rar δεν τρέχει"
           " από V2048 και πάνω: ακόμα και με m1 το VLMAX ξεπερνά τα 32 στοιχεία του tile." % (total, binaries),
           "",
           "Τα fwd_auto_pet και fwd_auto_rar έχουν την ίδια nest (ίδια tiles και σειρά), άρα ίδιο κώδικα. Αρκεί να"
           " τρέξει μόνο το fwd_auto_pet· το fwd_auto_rar εξαιρείται από τη λίστα εκτέλεσης."]
    open(os.path.join(HERE, "RUN_LIST.md"), "w").write("\n".join(md) + "\n")
    print("%d variants, %d board runs -> run_list.csv, RUN_LIST.md" % (total, binaries))


if __name__ == "__main__":
    main()
