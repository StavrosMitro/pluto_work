#!/usr/bin/env python3
"""dInput suite kernels with strip-invariant base pointers (hoist_addresses.py), measured kernels untouched.

For every kernel of fpga/dinput_n32_exhaustive the measured rvv.c and its rewritten form are compiled
with the board flags; the rewritten form is kept only if the main innermost FMA loop loses at least
1% of its instructions. Output: dinput/n32_exhaustive_v2/<group>/<name>/rvv.c (+ metadata.json),
summary.json. Optional Spike check (`spike`): two rewritten kernels per group, whole-layer harness,
full dI compared with the reference, cycle counter compared with the measured source.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import concurrent.futures, hashlib, json, sys; from workspace_paths import subprocess
from pathlib import Path

HERE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/n32_exhaustive_v2')
SUITE = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_exhaustive')
THRESHOLD = 0.99
sys.path[:0] = [str(HERE), str(_ws.resource(_workspace_root / 'tools/fpga'))]
import audit_placement as audit
import dinput_sweep as sweep
import hoist_addresses as hoist


def sha(text): return hashlib.sha256(text.encode()).hexdigest()


def compile_and_measure(source, obj):
    subprocess.run([str(sweep.CC), *sweep.FLAGS, '-c', str(source), '-o', str(obj)], check=True, capture_output=True)
    return audit.analyze(obj)


def produce(row):
    measured = (_ws.resource(ROOT / row['production_source'])).read_text()
    rewritten = hoist.rewrite(measured)
    d = _ws.resource(_ws.resource(OUT / row['group']) / row['name']); d.mkdir(parents=True, exist_ok=True)
    (_ws.resource(d / 'rewritten.c')).write_text(rewritten)
    old = audit.analyze(_ws.resource(_ws.resource(_ws.resource(_ws.resource(SUITE / 'build') / row['group']) / row['name']) / f"{row['name']}.o"))
    new = compile_and_measure(_ws.resource(d / 'rewritten.c'), _ws.resource(d / 'rewritten.o'))
    chosen = new['instructions'] <= THRESHOLD * old['instructions']
    (_ws.resource(d / 'rvv.c')).write_text(rewritten if chosen else measured)
    (_ws.resource(d / 'rewritten.c')).unlink(); (_ws.resource(d / 'rewritten.o')).unlink()
    result = dict(group=row['group'], name=row['name'], layout=row['layout'], layer=row['layer'], lmul=row['lmul'],
                  function=row['function'], measured_source=row['production_source'], measured_sha256=sha(measured),
                  hoisted=chosen, rvv_sha256=sha(rewritten if chosen else measured), main_loop_measured=old,
                  main_loop_rewritten=new, rule=f'rewritten kept if main-loop instructions <= {THRESHOLD} x measured')
    (_ws.resource(d / 'metadata.json')).write_text(json.dumps(result, indent=1) + '\n')
    return result


def spike(results):
    import dinput_exhaustive as ex
    import dinput_total as dt
    import spike_smoke
    ex.configure()
    scratch = _ws.resource(OUT / 'spike'); scratch.mkdir(exist_ok=True)
    sweep.OUT = scratch                      # references regenerated here, never in the suite folder
    rows = {(r['group'], r['name']): r for r in json.loads((_ws.resource(SUITE / 'selection.json')).read_text())['rows']}
    chosen = []
    for group in sorted({r['group'] for r in results}):
        cands = [r for r in results if r['group'] == group and r['hoisted']]
        if not cands: continue
        gain = lambda r: r['main_loop_rewritten']['instructions'] / r['main_loop_measured']['instructions']
        picks = {min(cands, key=gain)['name'], max(cands, key=lambda r: rows[(group, r['name'])]['registers'])['name']}
        chosen += [rows[(group, n)] for n in sorted(picks)]
    spike_smoke.OUT = scratch
    rt = spike_smoke.runtime()
    def check(row):
        new = dict(row, production_source=str(_ws.relative(_ws.resource(_ws.resource(_ws.resource(OUT / row['group']) / row['name']) / 'rvv.c'), ROOT)))
        a = dt.spike_check(new, _ws.resource(scratch / 'v2'), rt, whole=True)
        b = dt.spike_check(row, _ws.resource(scratch / 'measured'), rt, whole=True)
        return dict(group=row['group'], name=row['name'], vlen=a['vlen'], passed=a['passed'] and b['passed'],
                    spike_cycles_measured=b['timing'] and b['timing']['whole'], spike_cycles_v2=a['timing'] and a['timing']['whole'])
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        checks = list(pool.map(check, chosen))
    (_ws.resource(OUT / 'spike.json')).write_text(json.dumps(checks, indent=1) + '\n')
    for c in checks:
        ratio = c['spike_cycles_v2'] / c['spike_cycles_measured'] if c['spike_cycles_measured'] else float('nan')
        print('SPIKE', c['group'], c['name'], 'PASS' if c['passed'] else 'FAIL', f'v{c["vlen"]}', f'cycles v2/measured {ratio:.3f}', flush=True)
    assert all(c['passed'] for c in checks)


def main():
    rows = json.loads((_ws.resource(SUITE / 'selection.json')).read_text())['rows']
    OUT.mkdir(exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        results = list(pool.map(produce, rows))
    (_ws.resource(OUT / 'summary.json')).write_text(json.dumps(dict(complete=True, kernels=len(results), hoisted=sum(r['hoisted'] for r in results),
        threshold=THRESHOLD, generator_sha256=hashlib.sha256((_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/hoist_addresses.py')).read_bytes()).hexdigest(),
        results=results), indent=1) + '\n')
    print('PRODUCED', len(results), 'kernels;', sum(r['hoisted'] for r in results), 'rewritten', flush=True)
    if 'spike' in sys.argv[1:]:
        spike(results)


if __name__ == '__main__':
    main()
