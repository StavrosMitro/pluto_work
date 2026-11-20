#!/usr/bin/env python3
"""Keep the Xilinx servers available across successive Vivado batch calls."""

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
from pathlib import Path
import socket
from workspace_paths import subprocess
import time

HERE = _ws.resource(_workspace_root / 'tools/fpga')
BIN = _ws.resource(Path('/tools/Xilinx/Vivado_Lab/2021.1/bin'))


def listening(port):
    try:
        with socket.create_connection(('127.0.0.1', port), timeout=1):
            return True
    except OSError:
        return False


def main():
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    records = []
    for name, port, address in [('hw_server', 3121, 'tcp:127.0.0.1:3121'),
                                ('cs_server', 3042, 'TCP:127.0.0.1:3042')]:
        if listening(port):
            records.append(dict(server=name, port=port, reused_listener=True))
            continue
        logfile = _ws.resource(_ws.resource(_workspace_root / 'results/conv/fpga/logs') / f'{name}_persistent_{stamp}.log')
        args = [str(_ws.resource(BIN / name)), '-s', address]
        with logfile.open('x') as log:
            process = subprocess.Popen(args, stdin=subprocess.DEVNULL, stdout=log,
                                       stderr=subprocess.STDOUT, start_new_session=True)
        deadline = time.monotonic() + 30
        while not listening(port):
            if process.poll() is not None or time.monotonic() >= deadline:
                raise RuntimeError(f'{name} did not start; inspect {logfile}')
            time.sleep(.5)
        records.append(dict(server=name, port=port, pid=process.pid, command=args,
                            logfile=str(logfile), independent_session=True))
    receipt = dict(checked=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
                   servers=records)
    (_ws.resource(_workspace_root / 'results/conv/fpga/logs/xilinx_servers.json')).write_text(json.dumps(receipt, indent=2)+'\n')
    print('XILINX_SERVERS_READY', json.dumps(receipt), flush=True)


if __name__ == '__main__':
    main()
