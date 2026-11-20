#!/usr/bin/env python3
"""Persistent deploy/run/report for the prepared whole-layer dWeights suite."""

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

import argparse
from collections import Counter
import contextlib
import fcntl
import json
from workspace_paths import os
from pathlib import Path
from workspace_paths import subprocess
import sys
import time

import dweights_exhaustive as ex
from start_dinput_exhaustive import check_owners, now, save

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dweights_n32_exhaustive')
ORDER = ['L2_V1024', 'L4_V2048', 'L2_V4096', 'L4_V8192', 'L2_V256', 'L4_V512']


def refresh(selection, images, report_log):
    expected = {(t, r['group'], r['name']) for r in selection['rows'] for t in r['eligible_tags']}
    spec = {(r['group'], r['name']): r for r in selection['rows']}
    hashes = {(i['group'], i['name']): i['binary_md5'] for i in images}
    attempts = {}
    for path in sorted(_ws.glob_paths(_ws.resource(OUT/'runs'), '*/dose_*/metadata.json')):
        meta = json.loads(path.read_text())
        assert meta['protocol'] == ex.sweep.PROTOCOL and meta['timeout'] == 10 and len(meta['names']) == 1
        key = meta['tag'], meta['group'], meta['names'][0]
        assert key in expected and meta['binary_md5'] == hashes[key[1:]], path
        raw = _ws.resource(path.with_name('result.txt'))
        assert ex.sweep.sha(raw) == meta['result_sha256'], path
        if meta['status'] == 'complete':
            assert len(meta['results']) == 1
            result = meta['results'][0]
            assert ex.dt.WHOLE.findall(raw.read_text()) == [(key[2], str(result['cycles']))]
            row = spec[key[1:]]; shape = ex.sweep.base.LAYERS[row['layer']]
            assert result['name'] == key[2] and result['checked'] == shape['K']*shape['C']*9
            status = result['status']
        else:
            assert meta['status'] in ('timeout', 'trap')
            status = meta['status'].upper()
        attempts[key] = dict(status=status, metadata=str(_ws.relative(path, ROOT)))
    counts = Counter(v['status'] for v in attempts.values())
    by_tag = {}
    for tag in ORDER:
        c = Counter(v['status'] for k, v in attempts.items() if k[0] == tag)
        total = sum(k[0] == tag for k in expected)
        by_tag[tag] = dict(expected=total, passes=c['PASS'], numerical_failures=c['FAIL'],
                           timeouts=c['TIMEOUT'], traps=c['TRAP'], pending=total-sum(c.values()))
    receipt = json.loads((_ws.resource(OUT/'background_process.json')).read_text())
    latest = json.loads((_ws.resource(OUT/'latest.json')).read_text()) if (_ws.resource(OUT/'latest.json')).exists() else {}
    pending = sorted(expected-attempts.keys())
    policy = json.loads((_ws.resource(OUT/'programming_policy.json')).read_text())
    coverage = dict(updated=now(), timing=selection['timing'], expected_executions=len(expected),
        completed_attempts=len(attempts), passes=counts['PASS'], numerical_failures=counts['FAIL'],
        timeouts=counts['TIMEOUT'], traps=counts['TRAP'], pending=len(pending), all_attempted=not pending,
        all_pass=not pending and counts['PASS']==len(expected), by_tag=by_tag,
        execution_status=latest.get('status', receipt['phase']), worker_phase=receipt['phase'],
        latest_run=latest.get('run'), old_measurements_reused=False, binaries=len(images),
        execution_limit_seconds=10, kernels_per_run=1,
        reprogram_every_binaries=policy['reprogram_every_binaries'],
        missing_cases=[dict(tag=t, group=g, name=n) for t,g,n in pending],
        failed_attempts=[dict(tag=k[0], group=k[1], name=k[2], **v) for k,v in attempts.items() if v['status']!='PASS'])
    save(_ws.resource(OUT/'coverage.json'), coverage)
    with report_log.open('a') as log, contextlib.redirect_stdout(log):
        ex.summarize()
    lines = ['# dWeights whole-layer FPGA sweep', '', f'Updated: {coverage["updated"]}. Phase: {receipt["phase"]}.', '',
        f'**{len(attempts)}/{len(expected)} attempted; {counts["PASS"]} PASS; {counts["FAIL"]} numerical FAIL; '
        f'{counts["TIMEOUT"]} timeout; {counts["TRAP"]} trap; {len(pending)} pending.**', '',
        'FP32, batch 32, one dataset. One interval: padding + dweight(), including im2col/GEMM workspace work; no output compaction.',
        'One kernel per binary and per execution; reset and load each time. Reprogram at most every two binaries, '
        'always at architecture changes or after timeout/trap/numerical failure. Ten seconds from reset release.',
        'Every eligible case runs individually; no automatic LMUL/class exclusions. Prior dWeights suites are not imported.', '',
        '| Architecture | PASS | Numerical FAIL | Timeout | Trap | Pending | Total |', '|---|---:|---:|---:|---:|---:|---:|']
    for tag, v in by_tag.items():
        lines.append(f'| {tag} | {v["passes"]} | {v["numerical_failures"]} | {v["timeouts"]} | {v["traps"]} | {v["pending"]} | {v["expected"]} |')
    lines += ['', '[Results](TOTAL.md) · [Measurements CSV](measurements_total.csv) · [Coverage](coverage.json) · [Worker](background_process.json)', '']
    (_ws.resource(OUT/'RUNNING.md')).write_text('\n'.join(lines))
    active = dict(suite=OUT.name, batch=32, datasets=1, kernels=len(images), eligible_executions=len(expected),
        passes=counts['PASS'], numerical_failures=counts['FAIL'], timeouts=counts['TIMEOUT'], traps=counts['TRAP'],
        pending_executions=len(pending), execution_status=coverage['execution_status'],
        coverage=str(_ws.relative(_ws.resource(OUT/'coverage.json'), ROOT)), results=str(_ws.relative(_ws.resource(OUT/'TOTAL.md'), ROOT)),
        background_process=str(_ws.relative(_ws.resource(OUT/'background_process.json'), ROOT)))
    save(_ws.resource(_workspace_root / 'experiments/fpga/ACTIVE_DWEIGHTS_SUITE.json'), active)
    root_status = _ws.resource(_workspace_root / 'results/conv/BACKWARD_IMPLEMENTATION_STATUS.json')
    status = json.loads(root_status.read_text()); status['dweights_fpga_active_suite'] = active; save(root_status, status)
    print('DWEIGHTS_PROGRESS', json.dumps({k:coverage[k] for k in
        ('completed_attempts','passes','numerical_failures','timeouts','traps','pending')}), flush=True)


def worker():
    path = _ws.resource(OUT/'background_process.json')
    for _ in range(40):
        receipt = json.loads(path.read_text()) if path.exists() else {}
        if receipt.get('pid') == os.getpid(): break
        time.sleep(.25)
    else: raise RuntimeError('Missing worker receipt')
    lock = (_ws.resource(_workspace_root / 'results/conv/fpga/logs/FPGA_CONTROLLER.lock')).open('a')
    fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    check_owners()
    selection = json.loads((_ws.resource(OUT/'selection.json')).read_text())
    images = json.loads((_ws.resource(OUT/'images.json')).read_text())['images']
    report_log = _ws.resource(_ws.resource(OUT/'logs')/('report_'+receipt['stamp']+'.log'))
    controller = None
    try:
        assert not (_ws.resource(OUT/'STOP_AFTER_DOSE')).exists()
        receipt.update(phase='preparing_servers'); save(path, receipt)
        refresh(selection, images, report_log)
        subprocess.run([sys.executable,'-u',str(_ws.resource(_workspace_root / 'tools/fpga/ensure_xilinx_servers.py'))], cwd=ROOT, check=True, timeout=90)
        if not receipt['reuse_verified_deployment']:
            receipt.update(phase='deploying'); save(path, receipt)
            subprocess.run([sys.executable,'-u',str(_ws.resource(_workspace_root / 'tools/fpga/deploy_dinput_single.py')),'--suite',OUT.name],
                           cwd=ROOT, check=True, timeout=1200)
        installed = json.loads((_ws.resource(OUT/'sd_deployment.json')).read_text())
        assert installed['all_board_md5_verified'] and installed['binaries']==len(images)
        receipt.update(phase='installing_loader'); save(path, receipt)
        subprocess.run([sys.executable,'-u',str(_ws.resource(_workspace_root / 'tools/fpga/install_dinput_aligned_loader.py')),'--suite',OUT.name],
                       cwd=ROOT, check=True, timeout=240)
        command = [sys.executable,'-u',str(_ws.resource(_workspace_root / 'tools/fpga/dweights_exhaustive.py')),'run','--tags',*ORDER]
        controller = subprocess.Popen(command, cwd=ROOT)
        receipt.update(phase='running', runner_pid=controller.pid, runner_command=command); save(path, receipt)
        previous = None
        while controller.poll() is None:
            current = (len(list(_ws.glob_paths(_ws.resource(OUT/'runs'), '*/dose_*/metadata.json'))), (_ws.resource(OUT/'latest.json')).exists())
            if current != previous:
                refresh(selection, images, report_log); previous = current
            time.sleep(10)
        latest = json.loads((_ws.resource(OUT/'latest.json')).read_text())
        stopped = latest.get('status')=='stopped'
        receipt.update(phase='finished' if controller.returncode==0 else 'stopped' if stopped else 'error', finished=now())
        save(path, receipt); refresh(selection, images, report_log)
        if not stopped: assert controller.returncode==0, f'Controller exited {controller.returncode}'
        print('DWEIGHTS_SWEEP_'+receipt['phase'].upper(), flush=True)
    except BaseException as exc:
        receipt.update(phase='error', error=repr(exc)); save(path, receipt)
        if controller is not None and controller.poll() is None:
            (_ws.resource(OUT/'STOP_AFTER_DOSE')).write_text('Report/infrastructure error: '+repr(exc)+'\n')
            controller.wait(timeout=180)
        raise


def start(resume_deployed=False):
    check_owners()
    assert not (_ws.resource(OUT/'STOP_AFTER_DOSE')).exists()
    ready = json.loads((_ws.resource(OUT/'READINESS.json')).read_text())
    validation = json.loads((_ws.resource(OUT/'validation.json')).read_text())
    assert ready['complete'] and validation['complete']
    assert ready['selection_sha256'] == validation['selection_sha256'] == ex.sweep.sha(_ws.resource(OUT/'selection.json'))
    assert validation['layout_header_sha256'] == ex.sweep.sha(_ws.resource(ex.dw.DW/'dweights.h'))
    images = json.loads((_ws.resource(OUT/'images.json')).read_text())['images']
    for image in images:
        assert image['binary_sha256'] == ex.sweep.sha(_ws.resource(ROOT/image['binary_path']))
        for row in image['rows']:
            assert row['source_sha256'] == ex.sweep.sha(_ws.resource(ROOT/row['production_source']))
            for source, digest in row.get('extra_sha256', {}).items():
                assert digest == ex.sweep.sha(_ws.resource(ROOT/source))
    stamp = now().replace(':','').replace('-','').replace('+','_')
    (_ws.resource(OUT/'logs')).mkdir(exist_ok=True)
    old = _ws.resource(OUT/'background_process.json')
    if old.exists():
        (_ws.resource(_ws.resource(OUT/'logs')/('previous_worker_'+stamp+'.json'))).write_bytes(old.read_bytes())
    logfile = _ws.resource(_ws.resource(OUT/'logs')/('sweep_'+stamp+'.log'))
    with logfile.open('x') as log:
        process = subprocess.Popen([sys.executable,'-u',str(_ws.resource(_ws.resource(Path(__file__)).resolve())),'--worker'], cwd=ROOT,
            stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT, start_new_session=True,
            env=dict(os.environ, PYTHONDONTWRITEBYTECODE='1'))
    receipt = dict(started=now(), stamp=stamp, pid=process.pid, phase='starting', independent_session=True,
        logfile=str(_ws.relative(logfile, ROOT)), binaries=139, expected_executions=618, tags=ORDER,
        reuse_verified_deployment=resume_deployed, old_measurements_reused=False,
        reprogram_every_binaries=2, execution_limit_seconds=10, metric='whole layer: padding + dweight()')
    save(_ws.resource(OUT/'background_process.json'), receipt)
    print('DWEIGHTS_BACKGROUND_STARTED', json.dumps(receipt), flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--worker', action='store_true')
    parser.add_argument('--resume-deployed', action='store_true')
    args = parser.parse_args()
    worker() if args.worker else start(args.resume_deployed)
