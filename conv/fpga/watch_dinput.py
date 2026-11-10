#!/usr/bin/env python3
"""Refresh local dInput reports while an already-running FPGA sweep executes.

This observer does not access the FPGA or restart/modify its runner.
"""
import contextlib
import io
import json
import os
from pathlib import Path
import time

import summarize_dinput

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
OUT = HERE / 'dinput_n32_single'


def save(path, value):
    temporary = path.with_suffix(path.suffix + '.tmp')
    temporary.write_text(json.dumps(value, indent=2) + '\n')
    temporary.replace(path)


def main():
    previous = None
    while True:
        latest = json.loads((OUT / 'latest.json').read_text())
        with contextlib.redirect_stdout(io.StringIO()):
            summarize_dinput.main()
        coverage = json.loads((OUT / 'coverage.json').read_text())
        active_path = HERE / 'ACTIVE_DINPUT_SUITE.json'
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
                      coverage=str((OUT / 'coverage.json').relative_to(ROOT)))
        save(active_path, active)
        status_path = ROOT / 'BACKWARD_IMPLEMENTATION_STATUS.json'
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
