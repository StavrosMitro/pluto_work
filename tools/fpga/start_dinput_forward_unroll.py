#!/usr/bin/env python3
"""Queue forward-unroll transfer after the NHWC tap controller releases the FPGA."""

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
import datetime
import json
from workspace_paths import os
from pathlib import Path
from workspace_paths import subprocess
import sys
import time

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_forward_unroll')
PRIOR = _ws.resource(_workspace_root / 'experiments/fpga/dinput_nhwc_taps/background_process.json')


def save(path, value):
    temp = _ws.resource(path.with_suffix('.tmp')); temp.write_text(json.dumps(value, indent=2) + '\n'); temp.replace(path)


def alive(pid):
    path = _ws.resource(Path('/proc', str(pid), 'cmdline'))
    return path.exists() and bool(path.read_bytes().strip(b'\0'))


def worker():
    path = _ws.resource(OUT / 'background_process.json')
    for _ in range(40):
        if path.exists():
            receipt = json.loads(path.read_text())
            if receipt['pid'] == os.getpid(): break
        time.sleep(.25)
    else: raise RuntimeError('Missing worker receipt')
    try:
        receipt.update(phase='queued_after_nhwc_taps'); save(path, receipt)
        print('WAITING_FOR_NHWC_TAP_SWEEP', flush=True)
        while True:
            prior = json.loads(PRIOR.read_text())
            if prior['phase'] == 'error':
                raise RuntimeError('Prior NHWC pipeline errored; no FPGA deployment attempted')
            if prior['phase'] == 'finished' and not alive(prior['pid']) and not alive(prior.get('runner_pid', prior['pid'])):
                break
            time.sleep(10)
        # At handoff there must be no other measurement owner, including a
        # separately resumed controller not represented by the prior receipt.
        for proc in _ws.iterdir(_ws.resource(Path('/proc'))):
            if not proc.name.isdigit(): continue
            try: args = (_ws.resource(proc / 'cmdline')).read_bytes().split(b'\0')
            except OSError: continue
            if not args or not _ws.resource(Path(args[0].decode(errors='replace'))).name.startswith('python'): continue
            assert not any(a.endswith(b'/dinput_sweep.py') for a in args), f'Other FPGA runner {proc.name}'
            assert not (any(a.endswith(b'/dinput_nhwc_tap_sweep.py') for a in args) and b'run' in args), f'Other NHWC runner {proc.name}'
        receipt.update(phase='deploying'); save(path, receipt)
        subprocess.run([sys.executable, '-u', str(_ws.resource(_workspace_root / 'tools/fpga/deploy_dinput_single.py')), '--suite', OUT.name],
                       cwd=ROOT, check=True, timeout=900)
        controller = subprocess.Popen([sys.executable, '-u', str(_ws.resource(_workspace_root / 'tools/fpga/dinput_forward_unroll.py')), 'run'], cwd=ROOT)
        receipt.update(phase='running', runner_pid=controller.pid); save(path, receipt)
        report_log = _ws.resource(_ws.resource(OUT / 'logs') / ('report_' + receipt['stamp'] + '.log'))
        def report():
            if not (_ws.resource(OUT / 'latest.json')).exists(): return
            with report_log.open('a') as log:
                result = subprocess.run([sys.executable, str(_ws.resource(_workspace_root / 'tools/fpga/dinput_forward_unroll.py')), 'summarize'],
                               cwd=ROOT, stdout=log, stderr=subprocess.STDOUT, timeout=90)
            if result.returncode: print('REPORT_ERROR', result.returncode, report_log, flush=True)
        while controller.poll() is None:
            report(); time.sleep(10)
        report()
        assert controller.returncode == 0, f'Controller exit={controller.returncode}'
        receipt.update(phase='finished', finished=datetime.datetime.now().astimezone().isoformat(timespec='seconds')); save(path, receipt)
        print('FORWARD_UNROLL_TRANSFER_FINISHED', flush=True)
    except BaseException as exc:
        receipt.update(phase='error', error=repr(exc)); save(path, receipt)
        raise


def start():
    assert json.loads((_ws.resource(OUT / 'validation.json')).read_text())['complete']
    assert json.loads((_ws.resource(OUT / 'package_audit.json')).read_text())['complete']
    for proc in _ws.iterdir(_ws.resource(Path('/proc'))):
        if not proc.name.isdigit(): continue
        try: args = (_ws.resource(proc / 'cmdline')).read_bytes().split(b'\0')
        except OSError: continue
        if args and _ws.resource(Path(args[0].decode(errors='replace'))).name.startswith('python'):
            assert not (any(a.endswith(b'/start_dinput_forward_unroll.py') for a in args) and b'--worker' in args), f'Already queued: PID {proc.name}'
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    (_ws.resource(OUT / 'logs')).mkdir(exist_ok=True); logfile = _ws.resource(_ws.resource(OUT / 'logs') / ('sweep_' + stamp + '.log'))
    with logfile.open('x') as log:
        process = subprocess.Popen([sys.executable, '-u', str(_ws.resource(_ws.resource(Path(__file__)).resolve())), '--worker'], cwd=ROOT,
                    stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT, start_new_session=True,
                    env=dict(os.environ, PYTHONDONTWRITEBYTECODE='1'))
    receipt = dict(started=datetime.datetime.now().astimezone().isoformat(timespec='seconds'), stamp=stamp,
                   pid=process.pid, phase='starting', independent_session=True,
                   logfile=str(_ws.relative(logfile, ROOT)), expected_new_executions=31, forward_winner_cases=36,
                   waits_for=str(_ws.relative(PRIOR, ROOT)))
    save(_ws.resource(OUT / 'background_process.json'), receipt)
    print('FORWARD_TRANSFER_QUEUED', json.dumps(receipt), flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__); parser.add_argument('--worker', action='store_true')
    worker() if parser.parse_args().worker else start()
