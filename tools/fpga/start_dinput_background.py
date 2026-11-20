#!/usr/bin/env python3
"""Start an idle FPGA sweep with persistent logs, independent of chat output."""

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

import datetime
import json
from workspace_paths import os
from pathlib import Path
from workspace_paths import subprocess
import sys
import time

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')


def main():
    # Never start a second board controller on top of a running measurement.
    for path in _ws.iterdir(_ws.resource(Path('/proc'))):
        if not path.name.isdigit():
            continue
        try:
            args = (_ws.resource(path / 'cmdline')).read_bytes().split(b'\0')
        except OSError:
            continue
        if args and _ws.resource(Path(args[0].decode(errors='replace'))).name.startswith('python'):
            assert not any(a.endswith(b'/dinput_sweep.py') or a == b'fpga/dinput_sweep.py' for a in args), f'Existing runner PID {path.name}'
    assert not (_ws.resource(OUT / 'STOP_AFTER_DOSE')).exists(), 'A stop request is active'
    deployment = json.loads((_ws.resource(OUT / 'sd_deployment.json')).read_text())
    assert deployment['all_board_md5_verified'] and deployment['binaries'] == 138
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    directory = _ws.resource(OUT / 'logs')
    directory.mkdir(exist_ok=True)
    logfile = _ws.resource(directory / f'sweep_{stamp}.log')
    latest_path = _ws.resource(OUT / 'latest.json')
    old_run = json.loads(latest_path.read_text())['run'] if latest_path.exists() else None
    environment = dict(os.environ, PYTHONDONTWRITEBYTECODE='1')
    cmd = [sys.executable, '-u', str(_ws.resource(_workspace_root / 'tools/fpga/dinput_sweep.py')), '--run-prepared']
    with logfile.open('x') as log:
        worker = subprocess.Popen(cmd, cwd=ROOT, env=environment, stdin=subprocess.DEVNULL,
                                  stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    receipt = dict(started=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
                   pid=worker.pid, command=cmd, logfile=str(_ws.relative(logfile, ROOT)),
                   independent_session=True, stdout_redirected_to_file=True)
    (_ws.resource(OUT / 'background_process.json')).write_text(json.dumps(receipt, indent=2) + '\n')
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
    monitor_log = _ws.resource(directory / f'monitor_{stamp}.log')
    with monitor_log.open('x') as log:
        monitor = subprocess.Popen([sys.executable, '-u', str(_ws.resource(_workspace_root / 'tools/fpga/watch_dinput.py'))],
                                   cwd=ROOT, env=environment, stdin=subprocess.DEVNULL,
                                   stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
    receipt.update(run=state['run'], monitor_pid=monitor.pid, monitor_log=str(_ws.relative(monitor_log, ROOT)))
    (_ws.resource(OUT / 'background_process.json')).write_text(json.dumps(receipt, indent=2) + '\n')
    print('BACKGROUND_MONITOR_STARTED', monitor.pid, flush=True)


if __name__ == '__main__':
    main()
