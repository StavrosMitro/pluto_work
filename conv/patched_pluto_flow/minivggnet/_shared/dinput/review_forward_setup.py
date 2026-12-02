#!/usr/bin/env python3
"""Inspect four existing dInput specimens against forward placement rules.

Read-only with respect to kernels; no new numerical runs or regeneration.
Checks source control scopes and captures the corresponding compiled evidence.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib
import json
from pathlib import Path
import re
from workspace_paths import subprocess
from pycparser import c_ast as ca, c_parser

ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/validation/setup_review')

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def walk(n):
    yield n
    for _,c in n.children():yield from walk(c)

def main():
    OUT.mkdir(exist_ok=True)
    samples=json.loads((_ws.resource(_workspace_root / 'results/conv/dinput/validation/specimens.json')).read_text())
    results=[]
    for sample in samples:
        source=_ws.resource(ROOT/sample['production_source'])
        assert sha(source)==sample['artifacts']['rvv.c']
        text=source.read_text();asms=[]
        def replace(m):
            i=len(asms);asms.append(dict(op=m[1],statement=m[0],line=text.count('\n',0,m.start())+1))
            return f'DI_ASM_{i}();'
        clean=re.sub(r'asm volatile\("([^"\n]*)"[^;]*\);',replace,text)
        clean='typedef unsigned long size_t;\n'+'\n'.join(l for l in clean.splitlines() if not l.lstrip().startswith('#'))
        clean=re.sub(r'/\*.*?\*/|//[^\n]*','',clean,flags=re.S)
        tree=c_parser.CParser().parse(clean)
        def assembly(n):
            if isinstance(n,ca.FuncCall) and isinstance(n.name,ca.ID) and n.name.name.startswith('DI_ASM_'):
                return asms[int(n.name.name[7:])]
        strips=[n for n in walk(tree) if isinstance(n,ca.For) and isinstance(n.init,ca.Assignment) and isinstance(n.init.lvalue,ca.ID) and n.init.lvalue.name=='di_x']
        assert len(strips)==sample['lowering']['retained_output_regions']
        regions=[]
        invariant=sample['lowering'].get('invariant_vl',False)
        all_configs=[assembly(n) for n in walk(tree) if assembly(n) and assembly(n)['op'].startswith('vsetvli')]
        if invariant:assert len(all_configs)==1
        for strip in strips:
            direct=list(strip.stmt.block_items);setup=[(i,assembly(n)) for i,n in enumerate(direct) if assembly(n)]
            config=[(i,a) for i,a in setup if a['op'].startswith('vsetvli')]
            zero=[(i,a) for i,a in setup if a['op'].startswith('vmv.v.i')]
            stores=[(i,a) for i,a in setup if a['op'].startswith('vse32.v')]
            reductions=[i for i,n in enumerate(direct) if isinstance(n,ca.For)]
            assert len(config)==(0 if invariant else 1) and zero and len(zero)==len(stores) and reductions
            if not invariant:assert config[0][0]<min(i for i,_ in zero)
            assert max(i for i,_ in zero)<min(reductions)<=max(reductions)<min(i for i,_ in stores)
            nested=[assembly(n) for n in walk(strip.stmt) if assembly(n)]
            assert sum(a['op'].startswith('vsetvli') for a in nested)==(0 if invariant else 1)
            assert not any(isinstance(n,ca.If) for n in walk(strip.stmt))
            assert not any('dw_tail' in a['statement'] for a in nested)
            assert not any(a['op'].startswith('vle32.v') and '"r"(&O[' in a['statement'] for a in nested)
            regions.append(dict(vsetvli_line=(all_configs[0]['line'] if invariant else config[0][1]['line']),configuration_scope='function' if invariant else 'strip',zero_lines=[a['line'] for _,a in zero],store_lines=[a['line'] for _,a in stores]))
        pipeline=[]
        for compound in (n for n in walk(tree) if isinstance(n,ca.Compound)):
            sequence=[assembly(n) for n in compound.block_items or [] if assembly(n)]
            for a,b,c in zip(sequence,sequence[1:],sequence[2:]):
                if a['op'].startswith('vfslide1down') and b['op'].startswith('vfslide1down') and c['op'].startswith('vle32.v') and '"r"(&I[' in c['statement']:
                    pipeline.append(dict(slide_lines=[a['line'],b['line']],next_stream_load_line=c['line']))
        if sample['mode']=='sl':assert pipeline
        obj=_ws.resource(Path(sample['object_path']));objdump=_ws.resource(Path('/home/stavros/ara/install/riscv-llvm/bin/llvm-objdump'))
        evidence=None
        if obj.exists():
            dis=subprocess.run([str(objdump),'--no-show-raw-insn','--mattr=+v,+f','-d',str(obj)],capture_output=True,text=True,check=True).stdout
            evidence=_ws.resource(OUT/(sample['group']+'__'+sample['name']+'.asm.txt'));evidence.write_text(dis)
            assert 'vsetvli' in dis and 'vmv.v.i' in dis
        results.append(dict(group=sample['group'],name=sample['name'],source=str(_ws.relative(source, ROOT)),
            source_sha256=sha(source),object_sha256=sha(obj) if obj.exists() else None,regions=regions,
            early_load_examples=pipeline[:3],early_load_sites=len(pipeline),
            assembly=str(_ws.relative(evidence, ROOT)) if evidence else None,result='PASS'))
    report=dict(complete=True,specimens=len(results),results=results,kernels_changed=False,
        new_spike_runs=0,scope='Sampled source-scope checks and retained object disassembly; not exhaustive assembly scheduling proof',
        forward_references=['dse/gen_kernels.py:141','dse/rvv_emit.py:90','nchw/rvv_emit.py:90'])
    (_ws.resource(OUT/'summary.json')).write_text(json.dumps(report,indent=2)+'\n')
    print('FORWARD SETUP REVIEW',len(results),'PASS; kernels unchanged; no new Spike runs')

if __name__=='__main__':main()
