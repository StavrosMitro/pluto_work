#!/usr/bin/env python3
"""Bounded/resumable RVV source production, object audits and binary dedup.

No FPGA or UART access. Original scalar schedules and checked emitters are read
only. Sources with failed audits remain available but never enter selected.json.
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

import argparse, concurrent.futures, gzip, hashlib, json, re, struct, time; from workspace_paths import os
from collections import Counter
from pathlib import Path
import prepare as base
import pool_emit
import spike_smoke as toolchain
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/catalogue')
FLAGS=[x for x in toolchain.FLAGS if x!='-g']+['-g0']

def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(path,data):
    tmp=_ws.resource(path.with_suffix(path.suffix+'.tmp'));tmp.write_text(json.dumps(data,indent=2)+'\n');tmp.replace(path)

def signature(path,function):
    """Hash all allocated section bytes and their semantic ELF64 relocations.

    Ignore debug/FILE/function naming; retain section-local symbol offsets,
    external I/W/O symbol identities, relocation types and addends, and constants.
    Objects are deduplicated only within the same layout/layer/batch group.
    """
    data=path.read_bytes();assert data[:6]==b'\x7fELF\x02\x01'
    h=struct.unpack_from('<16sHHIQQQIHHHHHH',data)
    off,entry,count,names=h[6],h[11],h[12],h[13]
    sections=[struct.unpack_from('<IIQQQQIIQQ',data,off+i*entry) for i in range(count)]
    def content(s):return data[s[4]:s[4]+s[5]]
    def string(buf,start):return buf[start:buf.find(b'\0',start)].decode()
    strings=content(sections[names])
    def name(i):return string(strings,sections[i][0]).replace(function,'KERNEL')
    alloc=[i for i,s in enumerate(sections) if s[2]&2]
    result=[(name(i),sections[i][1],sections[i][2],sections[i][5],content(sections[i]).hex() if sections[i][1]!=8 else '') for i in alloc]
    reloc=[]
    for s in sections:
        if s[1]!=4 or s[7] not in alloc:continue
        syms=sections[s[6]];symstrings=content(sections[syms[6]])
        for at in range(s[4],s[4]+s[5],s[9]):
            where,info,addend=struct.unpack_from('<QQq',data,at)
            sn,si,so,ndx,value,size=struct.unpack_from('<IBBHQQ',data,syms[4]+(info>>32)*syms[9])
            symbol=('section',name(ndx),value,si) if ndx in alloc else ('external',string(symstrings,sn).replace(function,'KERNEL'),ndx,value,si)
            reloc.append((name(s[7]),where,info&0xffffffff,symbol,addend))
    return hashlib.sha256(json.dumps((sorted(result),sorted(reloc)),sort_keys=True).encode()).hexdigest()

def audit(text,row,info):
    # LLVM emits direct sp-relative spills. Also track address derivations from
    # sp/s0 conservatively so indirect stack accesses cannot pass the filter.
    fp_stack=[];stack={'sp':0};stack_slots={};vector_regs=set();ops=[]
    for line in text.splitlines():
        m=re.match(r'^\s*[0-9a-f]+:\s+([a-z0-9_.]+)\s*(.*)$',line)
        if not m:continue
        op,args=m.groups();ops.append(op)
        vector_regs.update(int(v) for v in re.findall(r'\bv(\d+)\b',args))
        parts=[p.strip() for p in args.split(',')]
        if op in ('flw','fsw','fld','fsd'):
            address=re.search(r'\((\w+)\)',args)
            if address and address[1] in stack:fp_stack.append(line.strip())
        # An integer LOAD from a stack slot does not itself yield a stack
        # address: most such loads restore tensor pointers or loop counters.
        address=re.search(r'(-?(?:0x[0-9a-f]+|\d+))\((\w+)\)',args)
        offset=(stack[address[2]]+int(address[1],0) if address and address[2] in stack and stack[address[2]] is not None else None)
        if op in ('sd','sw','sh','sb'):
            if offset is not None:
                if parts[0] in stack:stack_slots[offset]=stack[parts[0]]
                else:stack_slots.pop(offset,None)
        elif op in ('ld','lw','lwu','lh','lhu','lb','lbu'):
            if offset in stack_slots:stack[parts[0]]=stack_slots[offset]
            else:stack.pop(parts[0],None)
        elif op in ('addi','addiw') and len(parts)==3:
            if parts[1] in stack:stack[parts[0]]=None if stack[parts[1]] is None else stack[parts[1]]+int(parts[2],0)
            else:stack.pop(parts[0],None)
        elif op=='mv' and len(parts)==2:
            if parts[1] in stack:stack[parts[0]]=stack[parts[1]]
            else:stack.pop(parts[0],None)
        elif op in ('add','addw','sub','subw'):
            if sum(p in stack for p in parts[1:])==1:stack[parts[0]]=None
            else:stack.pop(parts[0],None)
        elif op in ('li','lui','auipc','andi','ori','xori','and','or','xor','slli','slliw','srli','srliw','srai','sraiw','sll','srl','sra','sext.w','zext.w','mul','mulw','mulh','mulhu','div','divw','divu','divuw','rem','remw','remu','remuw','neg','negw','not','seqz','snez','slt','sltu','slti','sltiu'):
            stack.pop(parts[0],None)
    double=bool(re.search(r'\s(?:fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+)\s',text))
    whole=bool(re.search(r'\s(?:vl[1248]re\d+\.v|vs[1248]r\.v)\s',text))
    reasons=[]
    if double:reasons.append('double_instruction')
    if whole:reasons.append('whole_vector_spill')
    if fp_stack:reasons.append('fp_stack_access')
    if row['mode']=='sl' and ('vfslide1down.vf' not in ops or not info['metrics'].get('slide_statements')):reasons.append('missing_executed_slide_pattern')
    if row['mode']=='db' and not info['metrics'].get('prefetch_statements'):reasons.append('missing_weight_prefetch')
    physical=sorted({r+j for r in vector_regs for j in range(row['lmul'])})
    if any(r%row['lmul'] for r in vector_regs) or any(r>=32 for r in physical):reasons.append('illegal_vector_group')
    if len(physical)>row['registers']:reasons.append('compiled_vector_budget_exceeded')
    return dict(passed=not reasons,rejection_reasons=reasons,no_double=not double,no_whole_vector_spills=not whole,
                no_fp_stack_accesses=not fp_stack,fp_stack_access_count=len(fp_stack),fp_stack_examples=fp_stack[:8],
                physical_registers=physical,instruction_count=len(ops),slide_instructions=ops.count('vfslide1down.vf'))


def produce(job):
    row,key,resume,compile_sample,legacy_keys=job;d=base.case_dir(row);d.mkdir(parents=True,exist_ok=True)
    result_path=_ws.resource(d/'result.json')
    if resume and result_path.exists():
        previous=json.loads(result_path.read_text())
        if (previous.get('key')==key or previous.get('key') in legacy_keys) and previous.get('processed') and (not compile_sample or previous.get('compiled')) and all((d/p).exists() and sha(d/p)==v for p,v in previous.get('artifacts',{}).items()):
            if previous['key']!=key:
                previous['reused_from_key']=previous['key'];previous['key']=key
                previous['cache_provenance']=legacy_keys[previous['reused_from_key']]
                save(result_path,previous)
            return previous
    start=time.monotonic();result=dict(group=row['group'],name=row['name'],key=key,processed=False,sources_generated=False,compiled=False,control=row['control'],control_reason=row['control_reason'],fpga_run=False)
    try:
        source=_ws.resource(base.ROOT/row['source']);assert sha(source)==row['source_sha256']
        meta=json.loads((_ws.resource(base.ROOT/row['baseline_metadata'])).read_text())
        rvv,scalar,info=pool_emit.generate(source,meta,row['lmul'],row['lowering_factors'],row['mode'])
        assert info['registers_reserved']==row['registers'],(info['registers_reserved'],row['registers'])
        if not row['control']:
            assert info['tap_loop_changes']>0
            assert info['mode']=='ld' or info['metrics'].get('slide_statements' if row['mode']=='sl' else 'prefetch_statements',0)>0
        function='dp_'+row['name'];rvv=pool_emit.linked_source(rvv,function)
        (_ws.resource(d/'rvv.c')).write_text(rvv);(_ws.resource(d/'scalar.c')).write_text(scalar)
        result.update(sources_generated=True,function=function,lowering=info,source_bytes=len(rvv.encode()),scalar_bytes=len(scalar.encode()),directory=str(_ws.relative(d, base.ROOT)))
        if not compile_sample:
            result.update(processed=True,audit_status='not_sampled',seconds=round(time.monotonic()-start,3),
                          artifacts={p:sha(d/p) for p in ('rvv.c','scalar.c')})
            save(result_path,result)
            return result
        cmd=[str(toolchain.CC),*FLAGS,'-c',str(_ws.resource(d/'rvv.c')),'-o',str(_ws.resource(d/'rvv.o'))]
        result['compile_command']=cmd
        rc=base.operation(cmd,d,_ws.resource(d/'compile.log'),180);result['compile_returncode']=rc
        if rc!=0:raise RuntimeError(f'compiler exit {rc}')
        result['compiled']=True
        dis=base.run([str(_ws.resource(toolchain.CC.with_name('llvm-objdump'))),'--no-show-raw-insn','--mattr=+v,+d','-d',str(_ws.resource(d/'rvv.o'))],capture_output=True,text=True,preexec_fn=base.limit,timeout=60)
        assert dis.returncode==0,dis.stderr
        (_ws.resource(d/'disassembly.txt.gz')).write_bytes(gzip.compress(dis.stdout.encode(),mtime=0))
        result['audit']=audit(dis.stdout,row,info)
        result['binary_signature']=signature(_ws.resource(d/'rvv.o'),function)
        result['processed']=True
    except Exception as exc:result['error']=repr(exc)
    result['seconds']=round(time.monotonic()-start,3)
    result['artifacts']={p:sha(d/p) for p in ('rvv.c','scalar.c','rvv.o','disassembly.txt.gz') if (d/p).exists()}
    save(result_path,result);return result


def report(pool,results,complete):
    lookup={(r['group'],r['name']):r for r in pool['rows']};seen={};selected=[];dedup=0
    rejects=Counter();groups={}
    for r in sorted(results,key=lambda r:(r['control'],r['group'],r['name'])):
        g=groups.setdefault(r['group'],Counter())
        g['parameters']+=1;g['sources']+=r['sources_generated'];g['compiled']+=r['compiled']
        if not r['processed'] or not r['sources_generated'] or ('audit' in r and not r['audit']['passed']):
            rejects.update(r.get('audit',{}).get('rejection_reasons',['processing_error']));g['rejected']+=1;continue
        if 'binary_signature' in r:
            k=(r['group'],r['binary_signature'])
            if k in seen:r['duplicate_of']=seen[k];dedup+=1;g['duplicates']+=1;continue
            seen[k]=r['name']
        g['selected']+=1
        selected.append(dict(lookup[(r['group'],r['name'])],directory=r['directory'],function=r['function'],artifacts=r['artifacts'],binary_signature=r.get('binary_signature'),audit_status='passed' if r.get('audit',{}).get('passed') else 'not_sampled'))
    summary=dict(complete=complete,expected_parameters=pool['kernels'],parameters=len(results),sources_generated=sum(r['sources_generated'] for r in results),compiled=sum(r['compiled'] for r in results),processed=sum(r['processed'] for r in results),audit_pass=sum(r.get('audit',{}).get('passed',False) for r in results),audit_rejection_reasons=dict(rejects),binary_duplicates=dedup,binary_dedup_complete=all(r['compiled'] for r in results),selected_parameters=len(selected),selected_main=sum(not r['control'] for r in selected),selected_controls=sum(r['control'] for r in selected),groups={k:dict(v) for k,v in groups.items()},datasets=1,fpga_run=False,all_numerically_validated=False,validation_policy='sample only; reuse completed full-audit artifacts',policy_sha256=pool['policy_sha256'])
    save(_ws.resource(OUT/'manifest.json'),dict(summary=summary,results=results));save(_ws.resource(OUT/'summary.json'),summary)
    save(_ws.resource(OUT/'selected.json'),dict(summary=summary,rows=selected))
    lines=['# Current dInput catalogue','',f"Generated {summary['sources_generated']}/{pool['kernels']} sources; compiled {summary['compiled']}; selected parameters {len(selected)}.",'',
           'Sources: `../vectorized/<group>/<kernel>/` and `../unrolled/<group>/<kernel>/`. Each has readable scalar.c and rvv.c. '
           'Policy: [SWEEP_RULES.md](SWEEP_RULES.md). Sampled correctness evidence is in ../validation/. '
           'Compiled artifacts can be rebuilt explicitly; source-only cleanup does not imply a compiled PASS. No FPGA runs.','',
           '| Group | Sources | Compiled | Rejected | Compiled duplicates | Selected |','|---|---:|---:|---:|---:|---:|']
    for k,g in sorted(groups.items()):lines.append('| '+k+' | '+' | '.join(str(g[x]) for x in ('sources','compiled','rejected','duplicates','selected'))+' |')
    (_ws.resource(OUT/'README.md')).write_text('\n'.join(lines)+'\n');return summary

