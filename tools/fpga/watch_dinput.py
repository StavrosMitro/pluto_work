#!/usr/bin/env python3
"""Refresh local dInput reports while an already-running FPGA sweep executes.

This observer does not access the FPGA or restart/modify its runner.
"""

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

import contextlib
import io
import json
from workspace_paths import os
from pathlib import Path
import time

import summarize_dinput

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')


def save(path, value):
    temporary = _ws.resource(path.with_suffix(path.suffix + '.tmp'))
    temporary.write_text(json.dumps(value, indent=2) + '\n')
    temporary.replace(path)


def main():
    previous = None
    while True:
        latest = json.loads((_ws.resource(OUT / 'latest.json')).read_text())
        with contextlib.redirect_stdout(io.StringIO()):
            summarize_dinput.main()
        coverage = json.loads((_ws.resource(OUT / 'coverage.json')).read_text())
        active_path = _ws.resource(_workspace_root / 'experiments/fpga/ACTIVE_DINPUT_SUITE.json')
        active = json.loads(active_path.read_text())
        active.update(execution_status=latest['status'], monitor_pid=os.getpid(),
                      fpga_executed=coverage['measured'] > 0,
                      execution_excluded_lmuls=coverage['execution_excluded_lmuls'],
                      allowed_lmul_tags=coverage['allowed_lmul_tags'],
                      kernels=coverage['active_unique_kernels'],
                      stored_unique_kernels=coverage['stored_unique_kernels'],
                      eligible_executions=coverage['expected_executions'],
                      original_eligible_executions=coverage['original_expected_executions'],
                      skipped_unattempted_executions=coverage['policy_skipped_unattempted'],
                      retained_excluded_passes=coverage['retained_excluded_passes'],
                      retained_excluded_timeouts_or_traps=len(coverage['retained_excluded_timeouts_or_traps']),
                      measured_executions=coverage['measured'],
                      passes=coverage['passes'], numerical_failures=coverage['failures'],
                      isolated_timeouts_or_traps=len(coverage['isolated_timeouts_or_traps']),
                      pending_executions=coverage['pending'], latest_run=latest['run'],
                      coverage=str(_ws.relative(_ws.resource(OUT / 'coverage.json'), ROOT)))
        save(active_path, active)
        status_path = _ws.resource(_workspace_root / 'results/conv/BACKWARD_IMPLEMENTATION_STATUS.json')
        status = json.loads(status_path.read_text())
        status['dinput_fpga_active_suite'] = active
        save(status_path, status)
        progress = (latest['status'], coverage['measured'],
                    coverage['failures'], len(coverage['isolated_timeouts_or_traps']))
        if progress != previous:
            print('DINPUT_PROGRESS', json.dumps(dict(status=latest['status'],
                  measured=coverage['measured'], expected=coverage['expected_executions'],
                  passes=coverage['passes'], failures=coverage['failures'],
                  isolated_timeouts_or_traps=len(coverage['isolated_timeouts_or_traps']),
                  pending=coverage['pending'])), flush=True)
            previous = progress
        if latest['status'] != 'running':
            break
        time.sleep(10)


if __name__ == '__main__':
    main()
