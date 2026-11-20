#!/usr/bin/env python3
"""Writes fpga/dinput_n32_exhaustive/RULES_AND_REMAINING.md from selection.json and the runs so far."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import collections
import json

import dinput_exhaustive as ex

ORDER = ['L2_V1024', 'L4_V2048', 'L2_V4096', 'L4_V8192', 'L2_V256', 'L4_V512']
GROUPS = ['flat_conv1_2_n32', 'flat_conv2_2_n32', 'nchw_conv1_2_n32', 'nchw_conv2_2_n32', 'nhwc_conv1_2_n32', 'nhwc_conv2_2_n32']
SECONDS = 41


def short(group):
    layout, conv, layer, _ = group.split('_')
    return {'flat': 'Flat', 'nchw': 'NCHW', 'nhwc': 'NHWC'}[layout] + f' {conv}_{layer}'


def risky(row, tag):
    # m1, <= 4 active elements per lane, >= 24 accumulators: 22 of 23 such old L4_V512 runs and the
    # 14 NCHW conv2_2 L4_V2048 runs (vl 16 on 4 lanes) timed out.
    lanes, vlen = ex.lanes_vlen(tag)
    return row['lmul'] == 1 and min(row['max_avl'], vlen // 32) / lanes <= 4 and row['accumulator_vectors'] >= 24


def main():
    selection = json.loads((_ws.resource(ex.OUT / 'selection.json')).read_text())
    policy_path = _ws.resource(ex.OUT / 'programming_policy.json')
    policy = json.loads(policy_path.read_text()) if policy_path.exists() else {}
    every = policy.get('reprogram_every_binaries', 1)
    seconds = policy.get('estimated_wall_seconds_per_binary', SECONDS)
    rows = selection['rows']
    done = set()
    for path in _ws.glob_paths(_ws.resource(ex.OUT / 'runs'), '*/dose_*/metadata.json'):
        record = json.loads(path.read_text())
        if record.get('status') in ('complete', 'timeout', 'trap'):
            done.add((record['tag'], record['group'], record['names'][0]))
    left = collections.defaultdict(collections.Counter)
    risk = collections.Counter()
    for r in rows:
        for t in r['eligible_tags']:
            if (t, r['group'], r['name']) not in done:
                left[t][r['group']] += 1
                risk[t] += risky(r, t)
    total = sum(sum(c.values()) for c in left.values())
    L = ['# dInput batch 32: κανόνες και τι μένει να τρέξει', '',
         f'Παράγεται από το `fpga/dinput_exhaustive_plan.py`. Runs που έχουν ήδη γίνει: {len(done)} από {selection["executions"]}.', '',
         '## Στόχος', '',
         'Εξαντλητική αναζήτηση του register blocking για το dInput (batch 32, conv1_2 και conv2_2, 6 bitstreams).',
         'Μετράμε μόνο ό,τι μπορεί να αλλάξει το συμπέρασμα.', '',
         '## Μέτρηση', '',
         '- **Ένας αριθμός για όλο το layer:** padding (πυκνό dO → padded είσοδος) + kernel + compaction',
         '  (μόνο στο Flat: stream → πυκνό dI), με μία ανάγνωση κύκλων στην αρχή και μία στο τέλος. Ανάμεσα δεν υπάρχει',
         '  `fence; csrr cycle`: το `fence` αδειάζει το pipeline και θα αλλοίωνε τη μέτρηση.',
         '- Το padding και το compaction είναι ο κώδικας του glue του δικτύου: `memset_vectorized_zero_f32` και ένα',
         '  `memcpy_vectorized_f32` ανά γραμμή.',
         f'- **Πρωτόκολλο:** ένας kernel ανά binary και ανά run, PL programming ανά {every} binaries το πολύ, '
         'πάντα σε αλλαγή bitstream ή μετά από timeout/trap/FAIL. Reset και νέα φόρτωση σε κάθε run, 10 s από το reset release.',
         '- **Έλεγχος:** όλο το πυκνό dI. Πριν από κάθε run είσοδος και έξοδοι γεμίζουν με λάθος τιμή, οπότε ένα run',
         '  χωρίς padding ή compaction δεν περνά.',
         '- **Τι δεν επαναχρησιμοποιείται:** οι παλιές μετρήσεις, γιατί ήταν μόνο kernel. Όλα μετριούνται από την αρχή.', '',
         '## Κανόνες', '',
         '### Α. Τι θεωρείται unroll', '',
         '1. **Μόνο unrolls που αλλάζουν τους vector registers**, δηλαδή οι άξονες εξόδου. Κάθε τιμή τους είναι ξεχωριστός accumulator:', '',
         '   | Layout | Άξονες unroll | Vector άξονας | Access |', '   |---|---|---|---|',
         '   | Flat | n, c | stream P·(Q+2) | slides (sl) |',
         '   | NCHW | n, c, h | w | slides (sl) |',
         '   | NHWC | n, h, w | c | double buffer (db) |', '',
         '2. **Uk = 1.** Τα βάρη είναι scalars, οπότε το Uk δεν αλλάζει τους vector registers (ο `c4k2` έχει 32 registers όσο και ο `c4k1`).',
         '3. **Taps r3s3 παντού.** Στο NHWC τα r,s δεν αλλάζουν τους registers σε κανένα από τα 72 blocks που ελέγχθηκαν.',
         '4. **Το n φτάνει μέχρι όλο το batch tile:** 7 στο conv1_2, 12 (Flat) ή 13 (NCHW/NHWC) στο conv2_2.',
         '5. **Μόνο sl και db, χωρίς `ld`.** Γι\' αυτό το Flat δεν έχει m8: τα slides θέλουν 4·8 = 32 registers.',
         '6. **Χωρίς κάτω όριο registers.** Ο παλιός κανόνας «28–32 registers» δεν ισχύει. Ένα block που δεν γεμίζει τους',
         f'   registers του LMUL του μένει, αρκεί να ισχύει ο κανόνας Β3. Σήμερα {sum(r["registers"] < 28 for r in rows)} kernels έχουν < 28 registers'
         f' (ελάχιστο {min(r["registers"] for r in rows)}).', '',
         '### Β. Τι δεν μετριέται, γιατί δεν μπορεί να δώσει πληροφορία', '',
         '| # | Κανόνας | Αιτιολόγηση |', '|---|---|---|',
         '| 1 | **Χρήσιμο LMUL:** το m τρέχει σε ένα bitstream μόνο αν το m/2 δεν καλύπτει ήδη τον vector άξονα | '
         'Αν το m πέφτει ήδη κάτω από 100% VL, το 2m δεν δίνει μεγαλύτερο vl |',
         '| 2 | **Ένας factor ανά αριθμό περασμάτων:** για 32 μόνο {1,2,3,4,5,6,7,8,11,16,32}, για 64 {…,13,16,22,32,64} | '
         'Ο c28 κάνει 2 περάσματα όπως ο c16: κατά μέσο όρο ίδιοι 16 accumulators ανά πέρασμα, συν cleanup. '
         'Στο board ο `c16 m1` ήταν 10% ταχύτερος από τον `c28 m1` |',
         '| 3 | **Μέγιστο block ανά LMUL:** ένα block φεύγει αν χωρά στους 32 registers ένα μεγαλύτερο block του ίδιου '
         'LMUL που το περιέχει | Το μεγαλύτερο κάνει λιγότερα περάσματα με τα ίδια FMAs. Σε 59 μετρημένα ζεύγη το μικρότερο '
         'δεν κέρδισε ποτέ. Μένουν και μη γεμάτα blocks (π.χ. `n1c16 m1`, 20 registers) όταν κανένα unroll δεν προσθέτει '
         'registers μειώνοντας τα περάσματα |', '',
         'Ο κανόνας 3 δεν συγκρίνει διαφορετικά LMUL: κάθε χρήσιμο LMUL κρατά τα δικά του μέγιστα blocks,',
         'οπότε το trade-off μεταξύ μεγάλου LMUL και μεγάλου unroll μετριέται ολόκληρο.', '',
         'Κάθε kernel τρέχει σε **κάθε** bitstream που επιτρέπει ο κανόνας 1. Ακόμα κι αν δύο bitstreams δίνουν στον kernel',
         'το ίδιο vl, το padding και το compaction τρέχουν με το m8 vl του καθενός, οπότε η συνολική πράξη διαφέρει.', '',
         '## Τι μένει να τρέξει', '',
         f'**{total} runs, περίπου {total * seconds / 3600:.1f} ώρες** ({seconds} s ανά run, ενδεικτική εκτίμηση). '
         f'Από τους {len(rows)} kernels, οι {sum(not r["identical_to_measured"] for r in rows)} δεν έχουν τρέξει ποτέ στο board.', '',
         '| Bitstream | ' + ' | '.join(short(g) for g in GROUPS) + ' | Σύνολο | Ώρες | κίνδυνος timeout |',
         '|---|' + '---:|' * (len(GROUPS) + 3)]
    for t in ORDER:
        c = left[t]
        n = sum(c.values())
        L.append(f'| {t} | ' + ' | '.join(str(c[g]) if c[g] else '–' for g in GROUPS)
                 + f' | **{n}** | {n * seconds / 3600:.1f} | {risk[t] or "–"} |')
    L.append('| **Σύνολο** | ' + ' | '.join(str(sum(left[t][g] for t in ORDER)) for g in GROUPS)
             + f' | **{total}** | {total * seconds / 3600:.1f} | {sum(risk.values())} |')
    L += ['', 'Η σειρά του πίνακα είναι η σειρά εκτέλεσης που προτείνεται. Μια παύλα σημαίνει ότι εκεί δεν υπάρχει χρήσιμο LMUL',
          'ή ότι όλα τα runs του κελιού έχουν ήδη γίνει.', '',
          '### Κίνδυνος timeouts', '',
          f'Τα {sum(risk.values())} runs της τελευταίας στήλης είναι m1 με ≤ 4 ενεργά στοιχεία',
          'ανά lane και ≥ 24 accumulators. Στις παλιές μετρήσεις, τέτοια runs έκαναν σχεδόν πάντα timeout: 22 από 23 στο L4_V512,',
          'και 14 από 14 στο NCHW conv2_2 στο L4_V2048 (vl 16 σε 4 lanes). Στο L2_V256 δεν έχουν τρέξει ποτέ.',
          'Γι\' αυτό τα L2_V256 και L4_V512 μπαίνουν τελευταία. Όλα τα επιλέξιμα runs εκτελούνται ένα-ένα,',
          'χωρίς αυτόματο skip κλάσης ή LMUL. Τα timeouts απαιτούν νέο programming πριν από το επόμενο run.', '',
          '## Kernels ανά group', '',
          'Η στήλη «bitstreams» δείχνει πού τρέχει ο kernel. Η ένδειξη «νέος» σημαίνει ότι ο kernel δεν έχει τρέξει ποτέ στο board.',
          'Η ένδειξη «μόνο kernel» σημαίνει ότι υπάρχει παλιά μέτρηση μόνο του kernel. Και αυτός όμως ξαναμετριέται εδώ.', '']
    for g in GROUPS:
        rs = sorted((r for r in rows if r['group'] == g), key=lambda r: (r['lmul'], -r['accumulator_vectors'], r['name']))
        L += [f'<details><summary><b>{short(g)}</b>: {len(rs)} kernels, {sum(len(r["eligible_tags"]) for r in rs)} runs</summary>', '',
              '| Kernel | LMUL | accumulators | registers | bitstreams | |', '|---|---:|---:|---:|---|---|']
        for r in rs:
            tags = ', '.join(t for t in ORDER if t in r['eligible_tags'])
            L.append(f'| `{r["name"]}` | m{r["lmul"]} | {r["accumulator_vectors"]} | {r["registers"]} | {tags} | '
                     f'{"μόνο kernel" if r["identical_to_measured"] else "νέος"} |')
        L += ['', '</details>', '']
    L += ['## Εντολές', '', '```sh',
          'python3 fpga/deploy_dinput_single.py --suite dinput_n32_exhaustive',
          'python3 fpga/install_dinput_aligned_loader.py  # loading-only alignment; binaries unchanged',
          'PYTHONDONTWRITEBYTECODE=1 python3 -u fpga/dinput_exhaustive.py run --tags ' + ' '.join(ORDER),
          'python3 fpga/dinput_exhaustive.py summarize        # measurements_total.csv, TOTAL.md',
          'python3 fpga/dinput_exhaustive_plan.py             # ενημερώνει αυτό το αρχείο',
          '```', '', 'Το `run` συνεχίζει από όπου σταμάτησε. Σταματά καθαρά μετά το τρέχον run με',
          '`touch fpga/dinput_n32_exhaustive/STOP_AFTER_DOSE`.', '']
    (_ws.resource(ex.OUT / 'RULES_AND_REMAINING.md')).write_text('\n'.join(L))
    print(f'{total} runs left, {total * seconds / 3600:.1f} h')


if __name__ == '__main__':
    main()
