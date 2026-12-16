#!/usr/bin/env python3
"""Board run of the BN vfredusum-cost tasks (out/nonconv/vfredusum/tasks.json), with run_nonconv's reference
handling and run_updates' worker (images built on demand, dataset-0 reference compared on the board: the twins give
NUMERICAL_FAIL by design, cycles are still recorded). Default dry run; --execute runs on the board."""
import argparse
from pathlib import Path

import build
import run_nonconv as nonconv
import run_unrolls as unrolls
import run_updates as update_driver


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root', required=True, type=Path)
    ap.add_argument('--session', required=True)
    ap.add_argument('--execute', action='store_true')
    ap.add_argument('--timeout', type=int, default=90)
    a = ap.parse_args()
    root = a.root.resolve()
    src, out, runs = (root / part / 'nonconv' for part in ('src', 'out', 'runs'))
    unrolls.file_limit()

    def expected_for(task):
        path = nonconv.reference_path(out, task)
        if build.sha(path) != task['expected_sha256']:
            raise RuntimeError('reference changed for ' + task['cell'])
        return path

    update_driver.run_worker(root, src, out / 'vfredusum', runs, a.session, a.timeout, a.execute, expected_for)


if __name__ == '__main__':
    main()
