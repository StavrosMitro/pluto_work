#!/usr/bin/env python3
"""Persistent deployment, run and file-only reporting for the NHWC tap study."""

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
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_nhwc_taps')


def save(path, value):
    tmp = _ws.resource(path.with_suffix('.tmp'))
    tmp.write_text(json.dumps(value, indent=2) + '\n')
    tmp.replace(path)


def worker():
    receipt_path = _ws.resource(OUT / 'background_process.json')
    for _ in range(40):
        if receipt_path.exists():
            receipt = json.loads(receipt_path.read_text())
            if receipt['pid'] == os.getpid():
                break
        time.sleep(.25)
    else:
        raise RuntimeError('Background receipt missing')
    report_log = _ws.resource(_ws.resource(OUT / 'logs') / ('report_' + receipt['stamp'] + '.log'))
    try:
        receipt.update(phase='deploying')
        save(receipt_path, receipt)
        subprocess.run([sys.executable, '-u', str(_ws.resource(_workspace_root / 'tools/fpga/deploy_dinput_single.py')), '--suite', OUT.name],
                       cwd=ROOT, check=True, timeout=900)
        run = subprocess.Popen([sys.executable, '-u', str(_ws.resource(_workspace_root / 'tools/fpga/dinput_nhwc_tap_sweep.py')), 'run'], cwd=ROOT)
        receipt.update(phase='running', runner_pid=run.pid)
        save(receipt_path, receipt)
        def report():
            if (_ws.resource(OUT / 'latest.json')).exists():
                with report_log.open('a') as log:
                    result = subprocess.run([sys.executable, str(_ws.resource(_workspace_root / 'tools/fpga/dinput_nhwc_tap_sweep.py')), 'summarize'],
                                            cwd=ROOT, stdout=log, stderr=subprocess.STDOUT, timeout=90)
                if result.returncode:
                    print('REPORT_ERROR', result.returncode, report_log, flush=True)
        while run.poll() is None:
            report()
            time.sleep(10)
        report()
        assert run.returncode == 0, f'FPGA controller exit={run.returncode}'
        receipt.update(phase='finished', finished=datetime.datetime.now().astimezone().isoformat(timespec='seconds'))
        save(receipt_path, receipt)
        print('NHWC_TAP_SWEEP_FINISHED', flush=True)
    except BaseException as exc:
        receipt.update(phase='error', error=repr(exc))
        save(receipt_path, receipt)
        raise


def start():
    assert json.loads((_ws.resource(OUT / 'validation.json')).read_text())['complete']
    assert json.loads((_ws.resource(OUT / 'package_audit.json')).read_text())['complete']
    assert not (_ws.resource(OUT / 'STOP_AFTER_DOSE')).exists()
    # Deployment and measurement share the UART: never launch a second owner.
    for path in _ws.iterdir(_ws.resource(Path('/proc'))):
        if not path.name.isdigit():
            continue
        try:
            args = (_ws.resource(path / 'cmdline')).read_bytes().split(b'\0')
        except OSError:
            continue
        if not args or not _ws.resource(Path(args[0].decode(errors='replace'))).name.startswith('python'):
            continue
        assert not any(a.endswith(b'/dinput_sweep.py') or a == b'fpga/dinput_sweep.py' for a in args), f'Other controller PID {path.name}'
        assert not (any(a.endswith(b'/start_dinput_nhwc_taps.py') for a in args) and b'--worker' in args), f'Existing pipeline PID {path.name}'
        assert not (any(a.endswith(b'/dinput_nhwc_tap_sweep.py') for a in args) and b'run' in args), f'Existing controller PID {path.name}'
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    (_ws.resource(OUT / 'logs')).mkdir(exist_ok=True)
    logfile = _ws.resource(_ws.resource(OUT / 'logs') / ('sweep_' + stamp + '.log'))
    with logfile.open('x') as log:
        process = subprocess.Popen([sys.executable, '-u', str(_ws.resource(_ws.resource(Path(__file__)).resolve())), '--worker'], cwd=ROOT,
                    stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT,
                    start_new_session=True, env=dict(os.environ, PYTHONDONTWRITEBYTECODE='1'))
    receipt = dict(started=datetime.datetime.now().astimezone().isoformat(timespec='seconds'), stamp=stamp,
                   pid=process.pid, phase='starting', independent_session=True,
                   logfile=str(_ws.relative(logfile, ROOT)), binaries=26, expected_executions=53)
    save(_ws.resource(OUT / 'background_process.json'), receipt)
    print('NHWC_PIPELINE_STARTED', json.dumps(receipt), flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--worker', action='store_true')
    worker() if parser.parse_args().worker else start()
