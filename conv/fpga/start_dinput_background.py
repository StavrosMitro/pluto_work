#!/usr/bin/env python3
"""Start an idle FPGA sweep with persistent logs, independent of chat output."""
import datetime
import json
import os
from pathlib import Path
import subprocess
import sys
import time

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = HERE / 'dinput_n32_single'


def main():
    # Never start a second board controller on top of a running measurement.
    for path in Path('/proc').iterdir():
        if not path.name.isdigit():
            continue
        try:
            args = (path / 'cmdline').read_bytes().split(b'\0')
        except OSError:
            continue
        if args and Path(args[0].decode(errors='replace')).name.startswith('python'):
            assert not any(a.endswith(b'/dinput_sweep.py') or a == b'fpga/dinput_sweep.py' for a in args), f'Existing runner PID {path.name}'
    assert not (OUT / 'STOP_AFTER_DOSE').exists(), 'A stop request is active'
    deployment = json.loads((OUT / 'sd_deployment.json').read_text())
    assert deployment['all_board_md5_verified'] and deployment['binaries'] == 138
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    directory = OUT / 'logs'
    directory.mkdir(exist_ok=True)
    logfile = directory / f'sweep_{stamp}.log'
    latest_path = OUT / 'latest.json'
    old_run = json.loads(latest_path.read_text())['run'] if latest_path.exists() else None
    environment = dict(os.environ, PYTHONDONTWRITEBYTECODE='1')
    cmd = [sys.executable, '-u', str(HERE / 'dinput_sweep.py'), '--run-prepared']
    with logfile.open('x') as log:
        worker = subprocess.Popen(cmd, cwd=ROOT, env=environment, stdin=subprocess.DEVNULL,
                                  stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    receipt = dict(started=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
                   pid=worker.pid, command=cmd, logfile=str(logfile.relative_to(ROOT)),
                   independent_session=True, stdout_redirected_to_file=True)
    (OUT / 'background_process.json').write_text(json.dumps(receipt, indent=2) + '\n')
    print('BACKGROUND_RUNNER_STARTED', json.dumps(receipt), flush=True)
    deadline = time.monotonic() + 120
    while time.monotonic() < deadline:
        assert worker.poll() is None, f'Runner exited before startup; see {logfile}'
        if latest_path.exists():
            state = json.loads(latest_path.read_text())
            if state['run'] != old_run:
                assert state['status'] == 'running', state
                break
        time.sleep(.25)
    else:
        raise RuntimeError(f'Runner PID {worker.pid} remains active, but startup was not confirmed; inspect {logfile}')
    monitor_log = directory / f'monitor_{stamp}.log'
    with monitor_log.open('x') as log:
        monitor = subprocess.Popen([sys.executable, '-u', str(HERE / 'watch_dinput.py')],
                                   cwd=ROOT, env=environment, stdin=subprocess.DEVNULL,
                                   stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    receipt.update(run=state['run'], monitor_pid=monitor.pid, monitor_log=str(monitor_log.relative_to(ROOT)))
    (OUT / 'background_process.json').write_text(json.dumps(receipt, indent=2) + '\n')
    print('BACKGROUND_MONITOR_STARTED', monitor.pid, flush=True)


if __name__ == '__main__':
    main()
