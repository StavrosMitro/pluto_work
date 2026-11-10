#!/usr/bin/env python3
"""Persistent deployment, run and file-only reporting for the NHWC tap study."""
import argparse
import datetime
import json
import os
from pathlib import Path
import subprocess
import sys
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = HERE / 'dinput_nhwc_taps'


def save(path, value):
    tmp = path.with_suffix('.tmp')
    tmp.write_text(json.dumps(value, indent=2) + '\n')
    tmp.replace(path)


def worker():
    receipt_path = OUT / 'background_process.json'
    for _ in range(40):
        if receipt_path.exists():
            receipt = json.loads(receipt_path.read_text())
            if receipt['pid'] == os.getpid():
                break
        time.sleep(.25)
    else:
        raise RuntimeError('Background receipt missing')
    report_log = OUT / 'logs' / ('report_' + receipt['stamp'] + '.log')
    try:
        receipt.update(phase='deploying')
        save(receipt_path, receipt)
        subprocess.run([sys.executable, '-u', str(HERE / 'deploy_dinput_single.py'), '--suite', OUT.name],
                       cwd=ROOT, check=True, timeout=900)
        run = subprocess.Popen([sys.executable, '-u', str(HERE / 'dinput_nhwc_tap_sweep.py'), 'run'], cwd=ROOT)
        receipt.update(phase='running', runner_pid=run.pid)
        save(receipt_path, receipt)
        def report():
            if (OUT / 'latest.json').exists():
                with report_log.open('a') as log:
                    result = subprocess.run([sys.executable, str(HERE / 'dinput_nhwc_tap_sweep.py'), 'summarize'],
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
    assert json.loads((OUT / 'validation.json').read_text())['complete']
    assert json.loads((OUT / 'package_audit.json').read_text())['complete']
    assert not (OUT / 'STOP_AFTER_DOSE').exists()
    # Deployment and measurement share the UART: never launch a second owner.
    for path in Path('/proc').iterdir():
        if not path.name.isdigit():
            continue
        try:
            args = (path / 'cmdline').read_bytes().split(b'\0')
        except OSError:
            continue
        if not args or not Path(args[0].decode(errors='replace')).name.startswith('python'):
            continue
        assert not any(a.endswith(b'/dinput_sweep.py') or a == b'fpga/dinput_sweep.py' for a in args), f'Other controller PID {path.name}'
        assert not (any(a.endswith(b'/start_dinput_nhwc_taps.py') for a in args) and b'--worker' in args), f'Existing pipeline PID {path.name}'
        assert not (any(a.endswith(b'/dinput_nhwc_tap_sweep.py') for a in args) and b'run' in args), f'Existing controller PID {path.name}'
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    (OUT / 'logs').mkdir(exist_ok=True)
    logfile = OUT / 'logs' / ('sweep_' + stamp + '.log')
    with logfile.open('x') as log:
        process = subprocess.Popen([sys.executable, '-u', str(Path(__file__).resolve()), '--worker'], cwd=ROOT,
                    stdin=subprocess.DEVNULL, stdout=log, stderr=subprocess.STDOUT,
                    start_new_session=True, env=dict(os.environ, PYTHONDONTWRITEBYTECODE='1'))
    receipt = dict(started=datetime.datetime.now().astimezone().isoformat(timespec='seconds'), stamp=stamp,
                   pid=process.pid, phase='starting', independent_session=True,
                   logfile=str(logfile.relative_to(ROOT)), binaries=26, expected_executions=53)
    save(OUT / 'background_process.json', receipt)
    print('NHWC_PIPELINE_STARTED', json.dumps(receipt), flush=True)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--worker', action='store_true')
    worker() if parser.parse_args().worker else start()
