#!/usr/bin/env python3
"""Verify writes/clobbers in every actual handwritten/generated asm block."""
import hashlib
import json
from pathlib import Path
import re

HERE=Path(__file__).resolve().parent;ROOT=HERE.parents[3]


def main():
    records=[]
    for row in json.loads((HERE/'UNROLL_CATALOGUE.json').read_text()):
        source=ROOT/row['source'];text=source.read_text()
        assert hashlib.sha256(source.read_bytes()).hexdigest()==row['source_sha256']
        count=0;all_writes=set()
        for block in re.findall(r'asm volatile\((.*?)\);',text,re.S):
            template=block.split(':',1)[0]
            instructions=''.join(json.loads(s) for s in re.findall(r'"(?:[^"\\]|\\.)*"',template))
            writes=set()
            allowed={'vsetvli','vle32.v','vlse32.v','vse32.v','vmv.v.i','vmflt.vv','vmerge.vim','vmerge.vvm'}
            for line in instructions.splitlines():
                if not line.strip():continue
                op=line.split()[0];assert op in allowed,(source,line)
                if op in ('vsetvli','vse32.v'):continue
                match=re.match(r'\s*\S+\s+v(\d+)',line);assert match,line
                first=int(match[1]);width=1 if op=='vmflt.vv' else row['lmul']
                assert op=='vmflt.vv' or first%row['lmul']==0,(source,line)
                writes.update('v'+str(r) for r in range(first,first+width))
            clobbers=set(re.findall(r'"(v\d+|memory)"',block.split(':')[-1]))
            assert 'memory' in clobbers,(source,block)
            assert writes<=clobbers,(source,writes-clobbers)
            all_writes.update(writes)
            if writes:
                count+=1
                assert len(writes)<=32
        peak=len(all_writes)
        assert count>0 and peak==row['actual_vector_writes'] and peak<=row['peak_registers'],(source,peak,row['peak_registers'])
        records.append(dict(source=row['source'],source_sha256=row['source_sha256'],
                            asm_blocks=count,physical_vector_writes=peak,reserved_registers=row['peak_registers'],status='PASS'))
    report=dict(status='PASS',sources=len(records),all_vector_writes_declared=True,
                memory_clobbers=True,scalar_assembly=False,checks=records)
    (HERE/'CLOBBER_AUDIT.json').write_text(json.dumps(report,indent=2)+'\n')
    print('CLOBBERS',len(records),'sources PASS')


if __name__=='__main__':main()
