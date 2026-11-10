#!/usr/bin/env python3
"""Audit generated sources and representative linked dW specimens."""
import csv
import json
from pathlib import Path
import re
import subprocess
import sys
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT));import batch_tiling as batch
OUT=ROOT/'dweights/rvv_unrolled'

def linked_review(sample):
    row=sample['row'];folder=ROOT/'backward_validation/direct'/row['directory'].replace('/','__')
    for name,digest in sample['artifacts'].items():assert batch.sha(folder/name)==digest
    assert sample['key']['source']==batch.sha(ROOT/row['directory']/'rvv.c')
    tool=Path('/home/stavros/ara/install/riscv-llvm/bin/llvm-objdump')
    dis=subprocess.run([str(tool),'--no-show-raw-insn','--mattr=+v,+f','--disassemble-symbols=dweight',str(folder/'sample.elf')],capture_output=True,text=True,check=True).stdout
    review=OUT/'assembly_review';review.mkdir(exist_ok=True)
    target=review/(row['group']+'__'+row['name']+'.txt');target.write_text(dis)
    entries=[]
    for line in dis.splitlines():
        m=re.match(r'^\s*([0-9a-f]+):\s+(\S+)\s*(.*)',line)
        if m:entries.append((int(m[1],16),m[2],m[3]))
    loops=[]
    for address,op,args in entries:
        match=re.search(r'0x([0-9a-f]+)',args)
        if not op.startswith(('b','j')) or not match or int(match[1],16)>=address:continue
        start=int(match[1],16);body=[x for x in entries if start<=x[0]<=address]
        fmas=sum(o.startswith('vfmacc') for _,o,_ in body)
        if fmas:loops.append((start,address,body,fmas))
    inner=[p for p in loops if not any(p[0]<=q[0] and q[1]<p[1] for q in loops)]
    main=max(inner,key=lambda p:p[3]);body=main[2]
    stack=[f'{a:x}: {op} {args}' for a,op,args in body if '(sp)' in args and op in ('ld','sd','lw','sw')]
    return dict(group=row['group'],name=row['name'],main_inner_fmas=main[3],
        main_inner_instructions=len(body),main_inner_integer_stack_accesses=len(stack),stack_examples=stack[:8],
        assembly=str(target.relative_to(ROOT)),method='Innermost backward branch interval with largest static vector-FMA body; sampled review, not full CFG/spill proof')

def main():
    selection=json.loads((OUT/'selection.json').read_text());summary=json.loads((OUT/'summary.json').read_text())
    numeric=json.loads((OUT/'spike_summary.json').read_text())
    assert summary['complete'] and not summary['pilot'] and numeric['complete']
    assert len(selection['rows'])==len(summary['results'])==summary['expected']
    selected={(r['group'],r['name']):r for r in selection['rows']};catalogue=[];source_hashes={};counts={}
    for row in summary['results']:
        parent=selected[(row['group'],row['name'])];info=row['lowering'];d=ROOT/row['directory']
        assert row['complete'] and info['registers_reserved']==parent['registers']<=32
        scalar=ROOT/row['source'];source_hashes.setdefault(str(scalar),batch.sha(scalar))
        assert source_hashes[str(scalar)]==row['source_sha256']==info['source_sha256']
        for name,digest in row['artifacts'].items():assert batch.sha(d/name)==digest,(d,name)
        text=(d/'rvv.c').read_text();assert 'dw_tail' not in text and 'dw_full_end' not in text
        assert info['reduction_unroll_n'] in (1,2)
        if row['layout']!='nhwc':
            assert info['horizontal_reduction'] and 'vfredusum.vs' in text
            if row['factors']['s']==3:assert info['metrics']['slides']==2*info['metrics']['I_loads']
            else:assert row['lmul']==8 and info['mode']=='ld'
            if row['forward_pipeline']:assert any(r['forward_pipeline'] for r in info['regions']) and info['metrics']['early_loads']>0
        else:
            assert row['factors'][info['vector_axis']]==1 and not info['horizontal_reduction'] and 'vfredusum.vs' not in text
            if info['mode']=='db':assert info['metrics']['early_loads']>0
        if row['sampled']:assert row['host_check']==row['object_audit']=='PASS' and row['audit']['passed']
        catalogue.append(dict(group=row['group'],name=row['name'],layout=row['layout'],layer=row['layer'],N=row['shape']['N'],
            LMUL=row['lmul'],**{'U'+a:row['factors'][a] for a in ('k','c','r','s')},Un=row['reduction_unroll_n'],
            accumulators=row['output_accumulators'],G_vectors=row['G_vectors'],input_buffers=row['input_buffers'],
            registers=row['registers'],forward_pipeline=row['forward_pipeline'],main_coverage=row['main_coverage'],
            high_occupancy=row['high_occupancy'],coverage_at_least_75_percent=row['coverage_at_least_75_percent'],
            eligible_tags=','.join(row['eligible_tags']),source=str((d/'rvv.c').relative_to(ROOT)),object_check=row['object_audit']))
        counts[row['layout']]=counts.get(row['layout'],0)+1
    assert len(source_hashes)==18
    def write(name,rows):
        with (OUT/name).open('w',newline='') as f:
            w=csv.DictWriter(f,list(rows[0]));w.writeheader();w.writerows(rows)
    write('kernels.csv',catalogue)
    high=[r for r in catalogue if r['high_occupancy'] and r['coverage_at_least_75_percent']]
    write('high_occupancy.csv',high)
    reviews=[linked_review(r) for r in numeric['results']]
    gemm=json.loads((ROOT/'dweights/im2col_gemm/summary.json').read_text())
    for row in gemm['results']:assert batch.sha(ROOT/row['source'])==row['source_sha256']
    for bits in (16,32):
        directory=ROOT/'dweights/im2col_gemm/kernel';meta=json.loads((directory/f'gemm{bits}.json').read_text())
        assert batch.sha(directory/f'gemm{bits}.c')==meta['local_sha256']
    proof=dict(complete=True,sources=len(catalogue),counts=counts,high_occupancy_and_coverage=len(high),
        high_occupancy_Un1=sum(r['Un']==1 for r in high),sampled_host_checks=summary['host_checks'],
        sampled_object_audits=summary['compiled_audits'],spike_checks=numeric['spike_checks'],linked_reviews=reviews,
        compiler_sha256=summary['generated_by']['compiler_sha256'],fpga_run=False,im2col_gemm_changed=False,
        unchanged_gemm_wrappers_verified=len(gemm['results']),unchanged_copied_gemm_kernels_verified=2,
        all_sources_numerically_tested=False,all_sources_compiled=False,
        scalar_spill_scope='Six retained linked specimens; prologue/outer-loop stack use not rejected as an inner-loop spill',
        summary_sha256=batch.sha(OUT/'summary.json'),spike_summary_sha256=batch.sha(OUT/'spike_summary.json'))
    batch.save(OUT/'FINAL_AUDIT.json',proof)
    print(json.dumps({k:v for k,v in proof.items() if k!='linked_reviews'},indent=2))

if __name__=='__main__':main()
