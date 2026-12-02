#!/usr/bin/env python3
"""Isolated code-generation controls; the accepted kernel pool is untouched."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/minivggnet/_shared/input_stationary'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import collections, concurrent.futures, json, re; from workspace_paths import subprocess
from pathlib import Path
import spike,spike_memory
from pilot import ROOT
OUT=_ws.resource(_workspace_root / 'experiments/input_stationary/spike/matched_controls')
rows=json.loads((_ws.resource(OUT/'manifest.json')).read_text())['kernels']
originals=json.loads((_ws.resource(OUT/'summary.json')).read_text())['results']

def readonly_inputs(text):
    lines=[];changed=0
    for line in text.splitlines():
        m=re.search(r'asm volatile\("vle32.v v\d+, \(%0\)" :: "r"\((.*)\) : "memory"\);',line)
        if m:
            ptr=m[1];assert ptr.startswith('&I[')
            line=line.split(' : "memory");')[0]+', "m"(*(const elem_t (*)[vl])('+ptr+')));'
            changed+=1
        lines.append(line)
    assert changed
    return '\n'.join(lines)+'\n',changed

def shared_scalar_weights(text):
    # W is immutable during this kernel. Capture each repeated scalar weight
    # once in a straight-line MAC block; preserve the order of all MACs.
    cache={};lines=[];uid=0;reused=0
    for line in text.splitlines():
        m=re.search(r'"vfmacc.vf v\d+, %0, v\d+" :: "f"\((W\[.*)\)\);',line)
        if m:
            ref=m[1]
            if ref not in cache:
                uid+=1;cache[ref]=f'control_weight_{uid}'
                lines.append(' '*len(line[:len(line)-len(line.lstrip())])+f'elem_t {cache[ref]} = {ref};')
            else:reused+=1
            line=line.replace('"f"('+ref+')','"f"('+cache[ref]+')')
        elif line.strip() and 'asm volatile' not in line and not line.lstrip().startswith('//'):
            cache={}
        lines.append(line)
    assert reused
    return '\n'.join(lines)+'\n',reused

def shared_weights(text):
    # Preserve the original order of MACs and distinct-weight prefetches. Two
    # original logical weight registers may alias one physical register when
    # their values are identical; an overwritten value cannot kill a live alias.
    logical={0:0,1:1};known={};defined=set();lines=[];removed=0
    for line in text.splitlines():
        m=re.search(r'"vle32.v v(\d+), \(%0\)" :: "r"\((&W\[.*)\) : "memory"\);',line)
        if m:
            reg=int(m[1]);ptr=m[2];assert reg in (0,1)
            logical.pop(reg,None)
            same=next((p for p,w in known.items() if w==ptr),None)
            if same is not None:logical[reg]=same;defined.add(reg);removed+=1;continue
            free=next(p for p in (0,1) if p not in logical.values())
            line=line.replace(f'"vle32.v v{reg},',f'"vle32.v v{free},')
            logical[reg]=free;known[free]=ptr;defined.add(reg)
        elif '"vfmacc.vf ' in line:
            m=re.search(r'(vfmacc.vf v\d+, %0, v)(\d+)',line);reg=int(m[2]);assert reg in defined
            line=line[:m.start(2)]+str(logical[reg])+line[m.end(2):]
        elif 'asm volatile' in line:
            if 'vsetvli' in line:logical={0:0,1:1};known={};defined=set()
            else:
                dest=re.search(r'"[a-z0-9.]+ v(\d+),',line)
                assert not dest or int(dest[1]) not in (0,1),('unexpected weight-register write',line)
        elif line.strip() and not line.lstrip().startswith(('//','elem_t is_input_')):
            logical={0:0,1:1};known={};defined=set()
        lines.append(line)
    assert removed
    return '\n'.join(lines)+'\n',removed

def shared_dot_weights(text):
    # Narrow control: one identical weight vector across the spatial MAC block.
    # Keep it in v0, use the already reserved v1 as the product/reduction source.
    # This needs no additional vector group and changes no reduction order.
    key=None;lines=[];removed=0
    for line in text.splitlines():
        if 'asm volatile' in line and '&W[' in line:
            m=re.search(r'"vlse32.v v([01]),',line);assert m
            signature=line.replace('v'+m[1]+',','vWEIGHT,',1)
            if key is None:
                assert m[1]=='0';key=signature
            else:
                assert signature==key,'control requires a homogeneous weight block'
                removed+=1;continue
        elif '"vfmul.vv ' in line:
            m=re.search(r'vfmul.vv v([01]), v([01]), v(\d+)',line)
            assert m and key is not None and m[1]==m[2] and int(m[3]) not in (0,1)
            line=line[:m.start()]+f'vfmul.vv v1, v0, v{m[3]}'+line[m.end():]
        elif '"vfredosum.vs ' in line:
            line=re.sub(r'(vfredosum.vs v31, )v[01](, v31)',r'\g<1>v1\2',line)
        elif '"vfmacc.vv ' in line:raise AssertionError('deferred product is not this control')
        elif 'vsetvli' in line:key=None
        elif line.strip() and 'asm volatile' not in line and not line.lstrip().startswith('//'):key=None
        lines.append(line)
    assert removed
    return '\n'.join(lines)+'\n',removed

controls=[]
for variant,transform,label in [('nchw',readonly_inputs,'readonly_inputs'),('nchwc_output',shared_weights,'shared_weights'),('nchw',shared_scalar_weights,'shared_scalar_weights'),('nchwc_input',shared_dot_weights,'shared_dot_weights')]:
    base=next(r for r in rows if r['variant']==variant and r['profile']=='spatial')
    assert base['stationarity']=='output-stationary convergence' and base['lmul']==1
    text,n=transform((_ws.resource(ROOT/base['source'])).read_text());name=base['kernel']+'_'+label
    text=text.replace('dse_'+base['kernel']+'(void)','dse_'+name+'(void)')
    dest=_ws.resource(_ws.resource(Path(_ws.resource(ROOT/base['source']))).with_name(name+'.c'));dest.write_text(text)
    row=dict(base,kernel=name,source=str(_ws.relative(dest, ROOT)),source_sha256=spike.digest(text.encode()),diagnostic_codegen_change=label,changed_or_removed_load_statements=n)
    controls.append(row)
(_ws.resource(OUT/'codegen_controls.json')).write_text(json.dumps(dict(diagnostic_only=True,changes_accepted_pool=False,kernels=controls),indent=2)+'\n')
rt=spike.runtime();records=[r for r in originals if r['kernels'][0]['profile']=='spatial']
with concurrent.futures.ThreadPoolExecutor(2) as pool:
    for r in pool.map(lambda job:spike.execute([job[0]],rt,job[1],180),[(r,v) for r in controls for v in (256,4096)]):
        assert r['complete'];records.append(r)
profiles=[]
with concurrent.futures.ThreadPoolExecutor(2) as pool:
    for rr in pool.map(spike_memory.profile,records):profiles+=rr
math_counts={}
for record in records:
    elf=_ws.resource(Path(record['command'][-1]));vl=record['vlen']
    log=_ws.resource(_ws.resource(spike_memory.OUT/'shortlist')/(elf.parent.name+f'_v{vl}.log'))
    hist={int(pc,16):int(n) for pc,n in re.findall(r'^([0-9a-f]+) (\d+)$',log.read_text(),re.M)}
    instructions=spike_memory.static_map(elf,record['kernels'])
    ops=collections.Counter()
    for pc,m in instructions.items():
        if m['opcode'] in ('vfmacc.vf','vfmacc.vv','vfmul.vv','vfredosum.vs'):ops[m['opcode']]+=hist.get(pc,0)
    math_counts[record['kernels'][0]['kernel'],vl]=dict(ops)
comparisons=[]
for after in controls:
    before=next(r for r in rows if r['variant']==after['variant'] and r['profile']=='spatial')
    for vl in (256,4096):
        a=next(r for r in profiles if r['kernel']==before['kernel'] and r['vlen']==vl)
        b=next(r for r in profiles if r['kernel']==after['kernel'] and r['vlen']==vl)
        assert math_counts[before['kernel'],vl]==math_counts[after['kernel'],vl]
        comparisons.append(dict(variant=after['variant'],vlen=vl,change=after['diagnostic_codegen_change'],before=a,after=b,kernel_instruction_ratio=b['kernel_instructions']/a['kernel_instructions'],load_byte_ratio=b['load_bytes']/a['load_bytes'],vector_math_instruction_counts_unchanged=True,vector_math_instruction_counts=math_counts[before['kernel'],vl]))
        print('CODEGEN',after['variant'],vl,after['diagnostic_codegen_change'],'instructions',a['kernel_instructions'],'->',b['kernel_instructions'],'load bytes',a['load_bytes'],'->',b['load_bytes'],flush=True)
(_ws.resource(OUT/'codegen_comparison.json')).write_text(json.dumps(dict(diagnostic_only=True,changes_accepted_pool=False,comparisons=comparisons),indent=2)+'\n')
print('COMPLETE',len(comparisons),'controlled memory comparisons',flush=True)
