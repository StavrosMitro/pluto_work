#!/usr/bin/env python3
"""Verify writes/clobbers in every actual handwritten/generated asm block."""
import hashlib
import json
from pathlib import Path
import re

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[2]


def main():
    records=[]
    for row in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text()):
        source=ROOT/row['source'];text=source.read_text()
        assert hashlib.sha256(source.read_bytes()).hexdigest()==row['source_sha256']
        count=0;peak=0
        for block in re.findall(r'asm volatile\((.*?)\);',text,re.S):
            template=block.split(':',1)[0]
            writes=set(re.findall(r'\bv[a-z][a-z0-9]*(?:\.[a-z0-9]+)*\s+(v\d+)\b',template))
            clobbers=set(re.findall(r'"(v\d+|memory)"',block.split(':')[-1]))
            assert 'memory' in clobbers,(source,block)
            assert writes<=clobbers,(source,writes-clobbers)
            if writes:
                count+=1;peak=max(peak,len(writes))
                if row['kind']=='unroll':
                    assert '[address] "=&r"(address)' in block
                    assert '[offset] "=&r"(offset)' in block
                    assert 'v31' in writes and 'v0' in writes
                assert len(writes)<=32
        assert count>0 and peak==row['peak_registers'],(source,peak,row['peak_registers'])
        records.append(dict(source=row['source'],source_sha256=row['source_sha256'],
                            asm_blocks=count,peak_vector_clobbers=peak,status='PASS'))
    report=dict(status='PASS',sources=len(records),all_vector_writes_declared=True,
                memory_clobbers=True,scalar_address_early_clobbers=True,checks=records)
    (HERE/'CLOBBER_AUDIT.json').write_text(json.dumps(report,indent=2)+'\n')
    print('CLOBBERS',len(records),'sources PASS')


if __name__=='__main__':main()
