#!/usr/bin/env python3
"""Audit C loop placement and actual compiler-emitted vector instructions."""
import json
from pathlib import Path
import re
import sys

HERE=Path(__file__).resolve().parent
sys.path.insert(0,str(HERE.parent))
import run
import rvv_code
import vectorize as v

def source_audit(source,layout):
    tree,sites=rvv_code.extract(source)
    loops=[];cfg_sites=[]
    def ids(n):
        out=[]
        def visit(x):
            i=rvv_code.opaque(x)
            if i is not None:out.append(i);return
            for _,c in x.children():visit(c)
        visit(n);return out
    def visit(n,stack):
        if isinstance(n,(v.ca.For,v.ca.While)):
            var=n.cond.left.name if isinstance(n.cond.left,v.ca.ID) else v.GEN.visit(n.cond.left)
            stack=stack+[var]
            ii=ids(n.stmt);channel_deps=set()
            for i in ii:
                for match in re.finditer(r'\bW(?:\[[^\]]+\]){4}',sites[i]['raw']):
                    expr=run.parse('void f(){int x;x='+match[0]+';}')
                    dims=v.ref(run.function(expr).body.block_items[-1].rvalue)[1]
                    channel_deps.update(run.names(dims[2] if layout=='NHWC' else dims[1]))
            if var in channel_deps and any(sites[i]['ins'].startswith(('vfmacc','vfredosum')) for i in ii):
                row=dict(iterator=var,loop_stack=stack,configuration_sites=sum(sites[i]['cfg']is not None or sites[i]['avl']is not None for i in ii),
                    output_or_relu_memory_sites=sum(bool(re.search(r'\b[OR]\[',sites[i]['raw'])) for i in ii),
                    relu_sites=sum(sites[i]['ins'].startswith('vfmax') for i in ii))
                assert row['configuration_sites']==row['output_or_relu_memory_sites']==row['relu_sites']==0,row
                loops.append(row)
        i=rvv_code.opaque(n)
        if i is not None:
            if sites[i]['cfg']is not None or sites[i]['avl']is not None:
                cfg_sites.append(dict(loop_stack=stack,configuration=sites[i]['cfg'],dynamic_avl=sites[i]['avl']))
            return
        for _,child in n.children():visit(child,stack)
    visit(run.function(tree).body,[])
    assert loops,'No Conv reduction loop found for placement audit'
    # C functions are scalar calls; the CFG pass treats each as a configuration barrier.
    return dict(conv_reduction_loops=loops,config_sites=cfg_sites,
                vector_c_wrappers=False,source_configuration_sites=len(cfg_sites))

def machine_audit(text):
    inline=False;outside=[];counts={};inline_instructions=0
    for line in text.splitlines():
        if '#APP'in line:inline=True;continue
        if '#NO_APP'in line:inline=False;continue
        m=re.match(r'\s*(v[a-z][a-z0-9]*(?:\.[a-z0-9]+)*)\s+',line)
        if not m:continue
        op=m[1]
        counts[op]=counts.get(op,0)+1
        if not inline:outside.append(line.strip())
        else:inline_instructions+=1
    assert not outside,('Compiler introduced vector operations outside inline assembly',outside[:8])
    assert counts.get('vsetvli',0)+counts.get('vsetivli',0)>0
    return dict(static_vector_instructions=counts,compiler_vector_instructions_outside_inline_asm=outside,
                inline_vector_instruction_sites=inline_instructions)

def main():
    results=run.ROOT/'results/tilemind_flow/fusion/four_variants_20261116/simple_placement'
    rows=json.loads((HERE.parent/'ASM_SIMPLE.json').read_text());out=[]
    for r in rows:
        source=run.ROOT/r['source'];assert run.sha(source)==r['source_sha256']
        case=results/(r['layout']+'_'+r['variant']+'_simple')
        machine={mode:machine_audit((case/(mode+'.s')).read_text()) for mode in ['spike','fpga']}
        out.append(dict(layout=r['layout'],variant=r['variant'],source=r['source'],source_sha256=r['source_sha256'],
            source_placement=source_audit(source.read_text(),r['layout']),machine=machine))
        print(r['layout'],r['variant'],'placement and machine audit PASS',flush=True)
    run.write(results/'PLACEMENT_AUDIT.json',dict(checks=out,total=len(out),passed=len(out),
        scope='No config changes/O/R memory traffic/ReLU inside Conv channel reduction loops; no compiler vector operations outside explicit assembly'))

if __name__=='__main__':main()
