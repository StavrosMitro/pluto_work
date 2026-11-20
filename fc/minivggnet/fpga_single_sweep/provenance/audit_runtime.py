#!/usr/bin/env python3
"""Read-only final-image audit of the agreed startup/exit flush instruction blocks."""
import argparse
import hashlib
import json
from pathlib import Path


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out-dir',required=True,type=Path)
    args=ap.parse_args()
    contract=Path(__file__).with_name('runtime_contract.json')
    regions=json.loads(contract.read_text())['regions']
    rows=[]
    for path in sorted((args.out_dir/'images').glob('*/study.bin')):
        with path.open('rb') as f:
            for region in regions:
                f.seek(region['address']-0x40000000)
                expected=bytes.fromhex(region['bytes_hex'])
                assert f.read(len(expected))==expected,(path,region['name'])
        rows.append(dict(image_key=path.parent.name,reset_and_exit_flush_match_agreed_baseline=True))
    assert len(rows)==142
    report=dict(images_checked=len(rows),contract_sha256=hashlib.sha256(contract.read_bytes()).hexdigest(),
                checks=rows,board_access=False)
    (args.out_dir/'RUNTIME_AUDIT.json').write_text(json.dumps(report,indent=2)+'\n')
    print('RUNTIME_AUDIT_PASS',len(rows))


if __name__=='__main__':main()
