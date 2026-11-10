#!/usr/bin/env python3
"""dInput suite kernels with strip-invariant base pointers (hoist_addresses.py), measured kernels untouched.

For every kernel of fpga/dinput_n32_exhaustive the measured rvv.c and its rewritten form are compiled
with the board flags; the rewritten form is kept only if the main innermost FMA loop loses at least
1% of its instructions. Output: dinput/n32_exhaustive_v2/<group>/<name>/rvv.c (+ metadata.json),
summary.json. Optional Spike check (`spike`): two rewritten kernels per group, whole-layer harness,
full dI compared with the reference, cycle counter compared with the measured source.
"""
import concurrent.futures, hashlib, json, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = HERE / 'n32_exhaustive_v2'
SUITE = ROOT / 'fpga/dinput_n32_exhaustive'
THRESHOLD = 0.99
sys.path[:0] = [str(HERE), str(ROOT / 'fpga')]
import audit_placement as audit
import dinput_sweep as sweep
import hoist_addresses as hoist


def sha(text): return hashlib.sha256(text.encode()).hexdigest()


def compile_and_measure(source, obj):
    subprocess.run([str(sweep.CC), *sweep.FLAGS, '-c', str(source), '-o', str(obj)], check=True, capture_output=True)
    return audit.analyze(obj)


def produce(row):
    measured = (ROOT / row['production_source']).read_text()
    rewritten = hoist.rewrite(measured)
    d = OUT / row['group'] / row['name']; d.mkdir(parents=True, exist_ok=True)
    (d / 'rewritten.c').write_text(rewritten)
    old = audit.analyze(SUITE / 'build' / row['group'] / row['name'] / f"{row['name']}.o")
    new = compile_and_measure(d / 'rewritten.c', d / 'rewritten.o')
    chosen = new['instructions'] <= THRESHOLD * old['instructions']
    (d / 'rvv.c').write_text(rewritten if chosen else measured)
    (d / 'rewritten.c').unlink(); (d / 'rewritten.o').unlink()
    result = dict(group=row['group'], name=row['name'], layout=row['layout'], layer=row['layer'], lmul=row['lmul'],
                  function=row['function'], measured_source=row['production_source'], measured_sha256=sha(measured),
                  hoisted=chosen, rvv_sha256=sha(rewritten if chosen else measured), main_loop_measured=old,
                  main_loop_rewritten=new, rule=f'rewritten kept if main-loop instructions <= {THRESHOLD} x measured')
    (d / 'metadata.json').write_text(json.dumps(result, indent=1) + '\n')
    return result


def spike(results):
    import dinput_exhaustive as ex
    import dinput_total as dt
    import spike_smoke
    ex.configure()
    scratch = OUT / 'spike'; scratch.mkdir(exist_ok=True)
    sweep.OUT = scratch                      # references regenerated here, never in the suite folder
    rows = {(r['group'], r['name']): r for r in json.loads((SUITE / 'selection.json').read_text())['rows']}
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
        new = dict(row, production_source=str((OUT / row['group'] / row['name'] / 'rvv.c').relative_to(ROOT)))
        a = dt.spike_check(new, scratch / 'v2', rt, whole=True)
        b = dt.spike_check(row, scratch / 'measured', rt, whole=True)
        return dict(group=row['group'], name=row['name'], vlen=a['vlen'], passed=a['passed'] and b['passed'],
                    spike_cycles_measured=b['timing'] and b['timing']['whole'], spike_cycles_v2=a['timing'] and a['timing']['whole'])
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        checks = list(pool.map(check, chosen))
    (OUT / 'spike.json').write_text(json.dumps(checks, indent=1) + '\n')
    for c in checks:
        ratio = c['spike_cycles_v2'] / c['spike_cycles_measured'] if c['spike_cycles_measured'] else float('nan')
        print('SPIKE', c['group'], c['name'], 'PASS' if c['passed'] else 'FAIL', f'v{c["vlen"]}', f'cycles v2/measured {ratio:.3f}', flush=True)
    assert all(c['passed'] for c in checks)


def main():
    rows = json.loads((SUITE / 'selection.json').read_text())['rows']
    OUT.mkdir(exist_ok=True)
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        results = list(pool.map(produce, rows))
    (OUT / 'summary.json').write_text(json.dumps(dict(complete=True, kernels=len(results), hoisted=sum(r['hoisted'] for r in results),
        threshold=THRESHOLD, generator_sha256=hashlib.sha256((HERE / 'hoist_addresses.py').read_bytes()).hexdigest(),
        results=results), indent=1) + '\n')
    print('PRODUCED', len(results), 'kernels;', sum(r['hoisted'] for r in results), 'rewritten', flush=True)
    if 'spike' in sys.argv[1:]:
        spike(results)


if __name__ == '__main__':
    main()
