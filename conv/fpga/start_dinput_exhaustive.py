#!/usr/bin/env python3
"""Persistent deploy/run/report for the prepared whole-layer dInput suite."""
import argparse
from collections import Counter
import contextlib
import datetime
import fcntl
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import time

import dinput_exhaustive as ex
import dinput_exhaustive_plan as plan

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = ex.OUT


def save(path, value):
    tmp = path.with_suffix(path.suffix + '.tmp')
    tmp.write_text(json.dumps(value, indent=2) + '\n')
    tmp.replace(path)


def now():
    return datetime.datetime.now().astimezone().isoformat(timespec='seconds')


def check_owners():
    for proc in Path('/proc').iterdir():
        if not proc.name.isdigit() or int(proc.name) == os.getpid():
            continue
        try:
            args = (proc / 'cmdline').read_bytes().split(b'\0')
        except OSError:
            continue
        if not args or not Path(args[0].decode(errors='replace')).name.startswith('python'):
            continue
        names = [Path(a.decode(errors='replace')).name for a in args if a.endswith(b'.py')]
        active = any(n.startswith(('start_dinput', 'start_dweights')) for n in names) and b'--worker' in args
        active |= any(n.startswith(('dinput_', 'dweights_')) for n in names) and any(a in args for a in (b'run', b'--run', b'--run-prepared'))
        active |= 'deploy_dinput_single.py' in names
        assert not active, f'Another FPGA controller exists: PID {proc.name}, scripts={names}'


def refresh(selection, images, report_log):
    expected = {(t, r['group'], r['name']) for r in selection['rows'] for t in r['eligible_tags']}
    spec = {(r['group'], r['name']): r for r in selection['rows']}
    md5s = {(i['group'], i['name']): i['binary_md5'] for i in images}
    attempts = {}
    for path in sorted((OUT / 'runs').glob('*/dose_*/metadata.json')):
        meta = json.loads(path.read_text())
        assert meta['protocol'] == ex.sweep.PROTOCOL and meta['timeout'] == 10 and len(meta['names']) == 1
        key = meta['tag'], meta['group'], meta['names'][0]
        assert key in expected and meta['binary_md5'] == md5s[key[1:]], path
        raw = path.with_name('result.txt')
        assert ex.sweep.sha(raw) == meta['result_sha256'], path
        if meta['status'] == 'complete':
            assert len(meta['results']) == 1
            result = meta['results'][0]
            whole = ex.dt.WHOLE.findall(raw.read_text())
            assert whole == [(key[2], str(result['cycles']))], 'Missing/mismatched WHOLE timing'
            assert result['name'] == key[2]
            row = spec[key[1:]]; shape = ex.sweep.base.LAYERS[row['layer']]
            assert result['checked'] == 32 * shape['C'] * shape['P'] * shape['Q']
            status = result['status']
        else:
            assert meta['status'] in ('timeout', 'trap')
            status = meta['status'].upper()
        attempts[key] = dict(status=status, metadata=str(path.relative_to(ROOT)))
    counts = Counter(r['status'] for r in attempts.values())
    by_tag = {}
    for tag in plan.ORDER:
        tag_counts = Counter(r['status'] for key, r in attempts.items() if key[0] == tag)
        total = sum(key[0] == tag for key in expected)
        by_tag[tag] = dict(expected=total, passes=tag_counts['PASS'], numerical_failures=tag_counts['FAIL'],
                           timeouts=tag_counts['TIMEOUT'], traps=tag_counts['TRAP'], pending=total-sum(tag_counts.values()))
    latest = json.loads((OUT / 'latest.json').read_text()) if (OUT / 'latest.json').exists() else {}
    pending = sorted(expected-attempts.keys())
    receipt = json.loads((OUT / 'background_process.json').read_text())
    programming = OUT / 'programming_policy.json'
    program_every = json.loads(programming.read_text())['reprogram_every_binaries'] if programming.exists() else 1
    cov = dict(updated=now(), timing='padding + kernel + Flat compaction, one interval',
               expected_executions=len(expected), completed_attempts=len(attempts), passes=counts['PASS'],
               numerical_failures=counts['FAIL'], timeouts=counts['TIMEOUT'], traps=counts['TRAP'],
               pending=len(pending), all_attempted=not pending,
               all_pass=not pending and counts['PASS']==len(expected),
               by_tag=by_tag, execution_status=latest.get('status', receipt['phase']),
               latest_run=latest.get('run'), old_measurements_reused=False,
               binaries=len(images), execution_limit_seconds=10, kernels_per_run=1,
               reprogram_every_binaries=program_every,
               timeout_policy='Record isolated timeout/trap and continue; no automatic class/LMUL skip or retry',
               missing_cases=[dict(tag=t,group=g,name=n) for t,g,n in pending],
               failed_attempts=[dict(tag=k[0],group=k[1],name=k[2],**v) for k,v in attempts.items() if v['status']!='PASS'])
    save(OUT / 'coverage.json', cov)
    with report_log.open('a') as log, contextlib.redirect_stdout(log):
        ex.summarize()
        plan.main()
    lines = ['# dInput whole-layer FPGA sweep: live progress', '',
        f'Updated: {cov["updated"]}. Phase: {receipt["phase"]}.', '',
        f'**{len(attempts)}/{len(expected)} attempted; {counts["PASS"]} PASS; {counts["FAIL"]} numerical FAIL; '
        f'{counts["TIMEOUT"]} timeout; {counts["TRAP"]} trap; {len(pending)} pending.**', '',
        'Metric: padding + kernel + compaction (Flat only), one interval, two boundary fences. FP32, batch 32, one dataset.',
        'Old kernel-only measurements are never reused. Every selected useful architecture is executed, including equal kernel-VL cases.',
        f'One kernel per run; reprogram at most every {program_every} binaries, always on architecture change or after failure; '
        'core reset and new load before each binary; ten seconds from reset release, including startup/checking/exit.',
        'Timeouts/traps are recorded individually and the sweep continues. No automatic m1 or risk-class exclusion.', '',
        '| Architecture | PASS | Numerical FAIL | Timeout | Trap | Pending | Total |', '|---|---:|---:|---:|---:|---:|---:|']
    for t,v in by_tag.items():
        lines.append(f'| {t} | {v["passes"]} | {v["numerical_failures"]} | {v["timeouts"]} | {v["traps"]} | {v["pending"]} | {v["expected"]} |')
    lines += ['', '[Whole-layer results](TOTAL.md) · [Measurements CSV](measurements_total.csv) · '
              '[Remaining plan](RULES_AND_REMAINING.md) · [Worker/log](background_process.json)', '']
    (OUT / 'RUNNING.md').write_text('\n'.join(lines))
    active_path = HERE / 'ACTIVE_DINPUT_SUITE.json'
    active = dict(suite=OUT.name, metric=cov['timing'], batch=32, datasets=1,
        kernels=len(images), eligible_executions=len(expected), old_measurements_reused=False,
        passes=counts['PASS'], numerical_failures=counts['FAIL'], timeouts=counts['TIMEOUT'], traps=counts['TRAP'],
        pending_executions=len(pending), execution_status=cov['execution_status'],
        background_process=str((OUT/'background_process.json').relative_to(ROOT)),
        coverage=str((OUT/'coverage.json').relative_to(ROOT)), results=str((OUT/'TOTAL.md').relative_to(ROOT)))
    save(active_path, active)
    root_status = ROOT / 'BACKWARD_IMPLEMENTATION_STATUS.json'
    if root_status.exists():
        status = json.loads(root_status.read_text()); status['dinput_fpga_active_suite'] = active; save(root_status,status)
    print('DINPUT_WHOLE_PROGRESS',json.dumps({k:cov[k] for k in ('completed_attempts','passes','numerical_failures','timeouts','traps','pending')}),flush=True)


def worker():
    path = OUT / 'background_process.json'
    for _ in range(40):
        if path.exists():
            receipt = json.loads(path.read_text())
            if receipt['pid']==os.getpid(): break
        time.sleep(.25)
    else: raise RuntimeError('Missing worker receipt')
    lock = (HERE/'logs/FPGA_CONTROLLER.lock').open('a')
    fcntl.flock(lock,fcntl.LOCK_EX|fcntl.LOCK_NB)
    check_owners()
    selection = json.loads((OUT/'selection.json').read_text())
    images = json.loads((OUT/'images.json').read_text())['images']
    report_log = OUT/'logs'/('report_'+receipt['stamp']+'.log')
    controller = None
    try:
        assert not (OUT/'STOP_AFTER_DOSE').exists()
        receipt.update(phase='deploying' if not receipt.get('reuse_verified_deployment') else 'resuming_verified_deployment'); save(path,receipt)
        refresh(selection,images,report_log)
        if receipt.get('reuse_verified_deployment'):
            installed = json.loads((OUT/'sd_deployment.json').read_text())
            assert installed['all_board_md5_verified'] and installed['binaries']==231
        else:
            subprocess.run([sys.executable,'-u',str(HERE/'deploy_dinput_single.py'),'--suite',OUT.name],cwd=ROOT,check=True,timeout=1200)
        subprocess.run([sys.executable,'-u',str(HERE/'ensure_xilinx_servers.py')],cwd=ROOT,check=True,timeout=90)
        subprocess.run([sys.executable,'-u',str(HERE/'install_dinput_aligned_loader.py')],cwd=ROOT,check=True,timeout=240)
        receipt.update(phase='starting_measurements'); save(path,receipt)
        command = [sys.executable,'-u',str(HERE/'dinput_exhaustive.py'),'run','--tags',*plan.ORDER]
        controller = subprocess.Popen(command,cwd=ROOT)
        receipt.update(phase='running',runner_pid=controller.pid,runner_command=command); save(path,receipt)
        previous = None
        while controller.poll() is None:
            paths = list((OUT/'runs').glob('*/dose_*/metadata.json'))
            current = (len(paths), (OUT/'latest.json').exists())
            if current!=previous:
                refresh(selection,images,report_log); previous=current
            time.sleep(10)
        latest = json.loads((OUT/'latest.json').read_text())
        stopped = latest.get('status')=='stopped'
        receipt.update(phase='finished' if controller.returncode==0 else 'stopped' if stopped else 'error',finished=now()); save(path,receipt)
        refresh(selection,images,report_log)
        if stopped:
            print('DINPUT_WHOLE_SWEEP_STOPPED: completed results preserved',flush=True)
            return
        assert controller.returncode==0, f'Controller exited {controller.returncode}'
        print('DINPUT_WHOLE_SWEEP_FINISHED',flush=True)
    except BaseException as exc:
        receipt.update(phase='error',error=repr(exc)); save(path,receipt)
        if controller is not None and controller.poll() is None:
            (OUT/'STOP_AFTER_DOSE').write_text('Report/infrastructure error: '+repr(exc)+'\n')
            controller.wait(timeout=180)
        raise


def start(resume_deployed=False):
    check_owners()
    assert json.loads((OUT/'board_preflight.json').read_text())['all_binary_hashes_verified']
    assert json.loads((OUT/'validation.json').read_text())['complete']
    assert json.loads((OUT/'package_audit.json').read_text())['complete']
    assert not (OUT/'STOP_AFTER_DOSE').exists()
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    (OUT/'logs').mkdir(exist_ok=True)
    receipt_path = OUT/'background_process.json'
    if receipt_path.exists():
        old_receipt = json.loads(receipt_path.read_text())
        (OUT/'logs'/('previous_worker_'+old_receipt['stamp']+'.json')).write_bytes(receipt_path.read_bytes())
    previous = HERE/'ACTIVE_DINPUT_SUITE.json'
    snapshot = OUT/'logs/previous_active_suite.json'
    if previous.exists() and not snapshot.exists(): snapshot.write_bytes(previous.read_bytes())
    logfile = OUT/'logs'/('sweep_'+stamp+'.log')
    with logfile.open('x') as log:
        process = subprocess.Popen([sys.executable,'-u',str(Path(__file__).resolve()),'--worker'],cwd=ROOT,
            stdin=subprocess.DEVNULL,stdout=log,stderr=subprocess.STDOUT,start_new_session=True,
            env=dict(os.environ,PYTHONDONTWRITEBYTECODE='1'))
    receipt = dict(started=now(),stamp=stamp,pid=process.pid,phase='starting',independent_session=True,
        logfile=str(logfile.relative_to(ROOT)),binaries=231,expected_executions=981,tags=plan.ORDER,
        old_measurements_reused=False,metric='whole layer: padding + kernel + Flat compaction, one interval',
        reuse_verified_deployment=resume_deployed,
        timeout_policy='10 seconds, isolated attempts; continue after timeout/trap; no automatic skips')
    save(OUT/'background_process.json',receipt)
    print('DINPUT_EXHAUSTIVE_BACKGROUND_STARTED',json.dumps(receipt),flush=True)


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__); parser.add_argument('--worker',action='store_true')
    parser.add_argument('--resume-deployed',action='store_true',help='reuse verified SD files; does not import previous measurements')
    args=parser.parse_args()
    worker() if args.worker else start(args.resume_deployed)
