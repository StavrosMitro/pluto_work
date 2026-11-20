#!/usr/bin/env python3
"""Stock vs v2 vs v3 automatic tile sizes on the FC/conv kernels.

One process at a time, 2 GiB address space, --nounrolljam everywhere.
Usage: run_cases.py OUTDIR [case ...] [--tools=stock,v2,v3] [--env=NAME=VALUE ...]

Per run (results.jsonl): Pluto's exit code, crash line if any, the v3 status of
every band (FIT / NO_FIT / NOT_EVALUATED / EVAL, with sizes and lines), and the
numerical check of the generated code. These are different questions: a
numerical PASS says nothing about the cache model, and a model FIT says
nothing about speed.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/pluto_tss/tools'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import json, re, resource, shutil, sys; from workspace_paths import os, subprocess
from pathlib import Path

W = _ws.resource(_workspace_root)
HERE = _ws.resource(_workspace_root / 'tools/pluto_tss/tools')
TOOLS = {
    'stock': str(_ws.resource(Path.home() / 'pluto/polycc')),
    'v2': str(_ws.resource(W / 'conv/dinput/toolchain/polycc')),
    'v3': str(_ws.resource(W / 'tss/bin/polycc')),
}
MODEL = ['--tile', '--determine-tile-size', '--cache-size=2097152', '--data-element-size=4',
         '--noparallel', '--nounrolljam']
DWCHK = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights/batch_only/generation_sources/dweights')
DICHK = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')


def fc(run, extra):
    return dict(src=_ws.resource(W / f'fc/{run}/input.c'), flags=extra + MODEL, check='fc')


def dw(name, layout, shape, extra=()):
    return dict(src=_ws.resource(W / f'conv/dweights/batch_only/reduction/{name}/input.c'),
                flags=['--pet', *MODEL, '--ufactor=1', *extra], check='dw', layout=layout, shape=shape)


def di(name, layout, shape, extra=()):
    return dict(src=_ws.resource(W / f'conv/dinput/scalar/{name}/input.c'),
                flags=['--pet', '--intratileopt', '--nodiamond-tile', *MODEL, '--ufactor=1', *extra],
                check='di', layout=layout, shape=shape)


S12 = dict(N=32, C=32, K=32, P=32, Q=32)
S22 = dict(N=32, C=64, K=64, P=16, Q=16)
CASES = {
    'fc_fwd_pet': fc('fwd_auto_pet', ['--pet']),
    'fc_fwd_rar': fc('fwd_auto_rar', ['--rar']),
    'fc_dw_pet': fc('dw_auto_pet', ['--pet']),
    'fc_dw_rar': fc('dw_auto_rar', ['--rar']),
    'fc_dwu_maxfuse': fc('dwu_maxfuse_auto', ['--pet', '--maxfuse']),
    'fc_dwu_smartfuse': fc('dwu_smartfuse', ['--pet']),
    'fc_fwd_parallel': dict(src=_ws.resource(W / 'fc/fwd_auto_pet/input.c'), check='fc',
                            flags=['--pet', '--parallel', *[f for f in MODEL if f != '--noparallel']]),
    'dw_nchw12': dw('nchw_conv1_2_n32', 0, S12),
    'dw_nchw12_id': dw('nchw_conv1_2_n32', 0, S12, ['--identity', '--nodiamond-tile']),
    'dw_nchw22': dw('nchw_conv2_2_n32', 0, S22),
    'dw_flat12_n64': dw('flat_conv1_2_n64', 2, dict(S12, N=64)),
    'di_flat12': di('flat_conv1_2_n32', 'flat', S12),
    'di_flat12_id': di('flat_conv1_2_n32', 'flat', S12, ['--identity']),
    'di_nchw12_id': di('nchw_conv1_2_n32', 'nchw', S12, ['--identity']),
    'nhwc_s2': dict(src=_ws.resource(W / 'conv/nhwc_s2/conv_nhwc_s2.c'), pre=True,
                    flags=['--pet', '--identity', *MODEL], check='fc'),
}


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def sh(cmd, cwd, timeout, env=None):
    if env is not None:
        env = {**os.environ, **env}
    try:
        r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=timeout,
                           preexec_fn=limit, env=env)
        return r.returncode, r.stdout + r.stderr
    except subprocess.TimeoutExpired:
        return 'timeout', ''


def check(case, d):
    kind = case['check']
    if (_ws.resource(d / 'out.c')).stat().st_size > (2 << 20):
        return 'SKIP (out.c > 2 MiB)'
    if kind == 'fc':
        rc, log = sh(['gcc', '-O2', '-w', '-ffp-contract=off', 'out.c', '-o', 'check', '-lm'], d, 300)
        if rc:
            return 'COMPILE_FAIL'
        rc, log = sh(['./check'], d, 600)
        (_ws.resource(d / 'check.log')).write_text(log)
        nums = re.findall(r'-?\d+\.\d+', log)
        half = len(nums) // 2
        ok = rc == 0 and half > 0 and nums[:half] == nums[half:]
        return 'PASS' if ok else 'FAIL ' + log.strip()[-200:]
    if kind == 'dw':
        defs = [f'-D{k}={v}' for k, v in case['shape'].items()] + [f"-DLAYOUT={case['layout']}"]
        rc, log = sh(['gcc', '-O2', '-std=c99', '-fno-fast-math', '-ffp-contract=off', '-Wno-unknown-pragmas',
                      *defs, f'-I{DWCHK}', 'out.c', str(_ws.resource(DWCHK / 'check.c')), '-o', 'check', '-lm'], d, 300)
        if rc:
            return 'COMPILE_FAIL ' + log[-300:]
        rc, log = sh(['./check'], d, 600, env={'OMP_NUM_THREADS': '1'})
    else:
        chk = _ws.resource(DICHK / ('scalar/flat/check_flat.c' if case['layout'] == 'flat' else 'validation/check.c'))
        defs = [f'-D{k}={v}' for k, v in dict(**case['shape'], NHWC=int(case['layout'] == 'nhwc')).items()]
        rc, log = sh(['gcc', '-O1', '-std=c99', '-fno-fast-math', '-ffp-contract=off', '-Wno-unknown-pragmas',
                      *defs, f'-I{chk.parent}', 'out.c', str(chk), '-o', 'check', '-lm'], d, 300)
        if rc:
            return 'COMPILE_FAIL ' + log[-300:]
        rc, log = sh(['./check'], d, 600)
    (_ws.resource(d / 'check.log')).write_text(log)
    return 'PASS' if rc == 0 and 'RESULT PASS' in log else 'FAIL ' + log.strip()[-200:]


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    tools = ['stock', 'v2', 'v3']
    extra_env = {}
    for a in sys.argv[1:]:
        if a.startswith('--tools='):
            tools = a.split('=', 1)[1].split(',')
        if a.startswith('--env='):
            k, v = a.split('=', 2)[1:]
            extra_env[k] = v
    out = _ws.resource(Path(args[0]))
    names = args[1:] or list(CASES)
    rows = []
    for name in names:
        case = CASES[name]
        for tool in tools:
            d = _ws.resource(_ws.resource(out / name) / tool)
            shutil.rmtree(d, ignore_errors=True)
            d.mkdir(parents=True)
            if case.get('pre'):
                subprocess.run(['gcc', '-E', '-P', str(case['src']), '-o', 'input.c'], cwd=d, check=True)
            else:
                shutil.copy(case['src'], _ws.resource(d / 'input.c'))
            cmd = [TOOLS[tool], 'input.c', *case['flags'], '--debug', '-o', 'out.c']
            (_ws.resource(d / 'command.txt')).write_text(' '.join(cmd) + '\n')
            rc, log = sh(cmd, d, 900, env=extra_env or None)
            (_ws.resource(d / 'pluto.log')).write_text(log)
            row = dict(case=name, tool=tool, rc=rc)
            crash = next((l for l in log.splitlines() if re.search(
                r'free\(\)|corruption|Assertion|Segmentation|Aborted|ERROR', l)), None)
            if crash:
                row['crash'] = crash.strip()[:160]
            sched = re.findall(r'^T\(S1\): (.*)$', log, re.M)
            row['schedule'] = sched[-1] if sched else None
            row['sizes'] = [int(x) for x in re.findall(r'^TileSize for dimension \d+: (\d+)$', log, re.M)]
            if extra_env:
                row['env'] = extra_env
            st = re.findall(r'^\[tss-v3\] status=(\w+)(?: sizes=([\d,]+) lines=(\d+)/(\d+))?(.*)$', log, re.M)
            if st:
                row['v3_status'] = [dict(status=a, sizes=[int(x) for x in b.split(',')] if b else None,
                                         lines=int(c) if c else None, budget=int(d_) if d_ else None,
                                         detail=e.strip()) for a, b, c, d_, e in st]
                row['v3_legacy'] = re.findall(r'^\[tss-v3\] legacy .*$', log, re.M)
            acc = re.findall(r'^\[cache-footprint\] accepted.*$', log, re.M)
            if acc:
                row['v2_accepted'] = acc
            if rc == 0 and (_ws.resource(d / 'out.c')).exists():
                row['check'] = check(case, d)
                for f in ['check']:
                    (_ws.resource(d / f)).unlink(missing_ok=True)
            rows.append(row)
            print(json.dumps(row), flush=True)
    with open(_ws.resource(out / 'results.jsonl'), 'a') as f:
        for r in rows:
            f.write(json.dumps(r) + '\n')


if __name__ == '__main__':
    main()
