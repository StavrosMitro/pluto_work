#!/usr/bin/env python3
"""Run the established ABI/Spike validator on this independent collection."""
import argparse
import importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
path = HERE.parent / 'vggnet_20261116/rvv_check.py'
spec = importlib.util.spec_from_file_location('established_operator_rvv_check', str(path))
engine = importlib.util.module_from_spec(spec)
spec.loader.exec_module(engine)
engine.HERE = HERE

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--jobs', type=int, default=4)
    args = parser.parse_args()
    engine.execute(args.jobs, None)
