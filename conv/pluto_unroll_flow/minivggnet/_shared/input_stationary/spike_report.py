#!/usr/bin/env python3
"""Auditable partial/final tables for the isolated Spike study."""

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

import collections,csv,hashlib,json,re,struct
from pathlib import Path
from pilot import ROOT
OUT=_ws.resource(_workspace_root / 'experiments/input_stationary/spike')

def write_csv(path,rows):
    if not rows:
        path.write_text('')
        return
    keys=list(dict.fromkeys(k for r in rows for k in r))
    with path.open('w',newline='') as f:
        writer=csv.DictWriter(f,keys);writer.writeheader();writer.writerows(rows)

def function_fingerprint(path,kernel):
    """Exact function bytes AND symbolic relocations; no opcode-only matching.

    Keep register allocation, branch offsets, instruction immediates and external
    data symbol/addend pairs. Only ELF-local label spelling and function name
    are discarded. A match is strictly stronger than equal instruction counts.
    """
    raw=path.read_bytes()
    assert raw[:6]==b'\x7fELF\x02\x01'
    off=struct.unpack_from('<Q',raw,40)[0];size,n,strings=struct.unpack_from('<HHH',raw,58)
    sections=[struct.unpack_from('<IIQQQQIIQQ',raw,off+i*size) for i in range(n)]
    shstr=sections[strings];names=raw[shstr[4]:shstr[4]+shstr[5]]
    def string(data,pos):return data[pos:data.index(b'\0',pos)].decode()
    secnames=[string(names,s[0]) for s in sections]
    name='.text.dse_'+kernel
    if name not in secnames:return None
    index=secnames.index(name);section=sections[index];code=raw[section[4]:section[4]+section[5]]
    relocs=[]
    for s in sections:
        if s[1]!=4 or s[7]!=index:continue
        symtab=sections[s[6]];st=sections[symtab[6]];strtab=raw[st[4]:st[4]+st[5]]
        for i in range(s[5]//s[9]):
            address,info,addend=struct.unpack_from('<QQq',raw,s[4]+i*s[9]);sym=info>>32;rtype=info&0xffffffff
            nm,_,_,shndx,value,_=struct.unpack_from('<IBBHQQ',raw,symtab[4]+sym*symtab[9]);nm=string(strtab,nm)
            if shndx==0:identity=['external',nm]
            elif shndx==index:identity=['this_function',value]
            else:
                target=sections[shndx]
                contents=raw[target[4]:target[4]+target[5]] if target[1]!=8 else b''
                identity=['section',secnames[shndx],value,target[5],hashlib.sha256(contents).hexdigest()]
            relocs.append([address,rtype,identity,addend])
    return hashlib.sha256(code+json.dumps(relocs,sort_keys=True).encode()).hexdigest()

def main():
    inventory=json.loads((_ws.resource(OUT/'inventory.json')).read_text())
    wanted={(r['variant'],r['group'],r['kernel']):r for r in inventory}
    # Keep the completed primary study independent of diagnostic/subset ELFs.
    primary_groups=collections.defaultdict(list)
    for r in inventory:primary_groups[r['variant'],r['group']].append(r)
    primary_batches=set()
    for (variant,group),rr in primary_groups.items():
        for start in range(0,len(rr),24):
            names=[r['kernel'] for r in rr[start:start+24]]
            primary_batches.add(variant+'_'+group+'_'+hashlib.sha256(json.dumps(names).encode()).hexdigest()[:12])
    checks={};run_count=0;failures=[];seconds=0;wrapper_variations=[]
    for path in sorted(_ws.glob_paths(_ws.resource(OUT/'runs'), '*.json')):
        try:record=json.loads(path.read_text())
        except json.JSONDecodeError:continue # writer may still be finishing a batch
        if _ws.resource(Path(record['command'][-1])).parent.name not in primary_batches:continue
        vlen=record['vlen'];run_count+=1;seconds+=record['seconds']
        for r in record['kernels']:
            ident=(r['variant'],r['group'],r['kernel'])
            if ident not in wanted:continue
            if r['source_sha256']!=wanted[ident]['source_sha256']:continue
            row=dict(variant=r['variant'],group=r['group'],layer=r['layer'],block=r['block'],kernel=r['kernel'],vlen=vlen,lmul=r['lmul'],mode=r['mode'],result=r['result'],instructions=r.get('instructions',''),mismatches=r.get('mismatches',''),datasets=1,stationarity=r['stationarity'],source=r['source'],source_sha256=r['source_sha256'],log=record['log'])
            row.update(batch_kernels=len(record['kernels']),elf_sha256=record['elf_sha256'])
            row.update({k:value for k,value in wanted[ident].items() if k in ('ufactor','schedule','profile','input_simd_axis') or k.startswith('actual_unroll_')})
            key=ident+(vlen,)
            if key in checks and checks[key]['result']=='PASS' and row['result']=='PASS':
                if checks[key]['elf_sha256']==row['elf_sha256']:
                    assert checks[key]['instructions']==row['instructions'],('nonrepeatable instruction count',key)
                elif checks[key]['instructions']!=row['instructions']:
                    wrapper_variations.append(dict(kernel=r['kernel'],variant=r['variant'],group=r['group'],vlen=vlen,first=checks[key]['instructions'],second=row['instructions']))
                if checks[key]['batch_kernels']>row['batch_kernels']:continue
            checks[key]=row
        if not record['complete']:failures.append(str(_ws.relative(path, ROOT)))
    rows=sorted(checks.values(),key=lambda r:(r['vlen'],r['variant'],r['group'],r['instructions'] or 0))
    write_csv(_ws.resource(OUT/'measurements.csv'),rows)
    write_csv(_ws.resource(OUT/'wrapper_variations.csv'),wrapper_variations)
    ranks=[];by=collections.defaultdict(list)
    for r in rows:
        if r['result']!='PASS':continue
        if r['variant'].startswith('nchwc_') and r['mode']!='db':continue
        # Shortlist higher LMUL only where it increases active VL; all still
        # remain in the correctness inventory and raw measurements.
        source=wanted[r['variant'],r['group'],r['kernel']]
        maxavl=source.get('max_avl',source['block'] or (32 if source['layer']=='conv1_2' else 16))
        if r['lmul']>1 and r['vlen']//32*(r['lmul']//2)>=maxavl:continue
        by[r['variant'],r['layer'],r['vlen']].append(r)
    for key,group in sorted(by.items()):
        for rank,r in enumerate(sorted(group,key=lambda r:r['instructions'])[:6],1):ranks.append(dict(rank=rank,**r))
    write_csv(_ws.resource(OUT/'top6.csv'),ranks)
    classes=[]
    for key,group in sorted(by.items()):
        for kind in sorted({r['stationarity'] for r in group}):
            for rank,r in enumerate(sorted((r for r in group if r['stationarity']==kind),key=lambda r:r['instructions'])[:6],1):classes.append(dict(rank=rank,**r))
    write_csv(_ws.resource(OUT/'top6_by_stationarity.csv'),classes)
    comparisons=[]
    for v in ('nchw','nchwc_output','nchwc_input'):
        for layer in ('conv1_2','conv2_2'):
            for vl in (256,4096):
                new=by.get((v,layer,vl),[])
                olds=('os_nchw',) if v=='nchw' else ('os_nchwc_scheduled','os_nchwc_rb')
                if not new:continue
                for scope in ('all_new','input_reuse_proven','os_converged'):
                    subset=new if scope=='all_new' else [r for r in new if r['stationarity']==('contains input reuse across output loops' if scope=='input_reuse_proven' else 'output-stationary convergence')]
                    if not subset:continue
                    best=min(subset,key=lambda r:r['instructions'])
                    for old in olds:
                        candidates=by.get((old,layer,vl),[])
                        if not candidates:continue
                        before=min(candidates,key=lambda r:r['instructions'])
                        comparisons.append(dict(variant=v,layer=layer,vlen=vl,scope=scope,new_kernel=best['kernel'],new_stationarity=best['stationarity'],new_instructions=best['instructions'],baseline=old,old_kernel=before['kernel'],old_instructions=before['instructions'],old_over_new_instruction_ratio=before['instructions']/best['instructions']))
    write_csv(_ws.resource(OUT/'comparisons.csv'),comparisons)
    # Distinguish proven OS schedule convergence from machine-code identity.
    converged=[r for r in inventory if r['variant'] in ('nchw','nchwc_output','nchwc_input') and r['stationarity']=='output-stationary convergence']
    write_csv(_ws.resource(OUT/'os_convergence.csv'),[{k:r.get(k,'') for k in ('variant','group','kernel','lmul','mode','ufactor','actual_unroll_k','actual_unroll_p','actual_unroll_q','actual_unroll_kk','complete_output_stationary_regions','source','source_sha256')} for r in converged])
    objects={}
    for path in _ws.glob_paths(_ws.resource(OUT/'build'), '*/*.o'):
        match=re.fullmatch(r'(.*?)_(conv[12]_2(?:_B\d+)?)_[0-9a-f]{12}',path.parent.name)
        if match and path.stem!='main':objects[match[1],match[2],path.stem]=path
    # Index the reusable original IS objects as well.
    from pilot import ROOTS
    for variant,root in ROOTS.items():
        for path in _ws.glob_paths(_ws.resource(root/'obj'), '*/*.o'):
            if path.stem.startswith('is_'):objects[variant,path.parent.name,path.stem]=path
    hashes={};matches=[]
    for r in inventory:
        path=objects.get((r['variant'],r['group'],r['kernel']))
        if path is None:continue
        fingerprint=function_fingerprint(path,r['kernel'])
        if fingerprint:hashes.setdefault((r['layer'],r['block'],r['lmul'],fingerprint),[]).append(r)
    for fingerprint_key,rr in hashes.items():
        for a in rr:
            if a['variant'].startswith('os_'):continue
            for b in rr:
                if not b['variant'].startswith('os_'):continue
                matches.append(dict(variant=a['variant'],group=a['group'],kernel=a['kernel'],baseline=b['variant'],old_kernel=b['kernel'],fingerprint=fingerprint_key[3]))
    write_csv(_ws.resource(OUT/'identical_machine_code.csv'),matches)
    status=dict(complete=all((r['variant'],r['group'],r['kernel'],vl) in checks and checks[r['variant'],r['group'],r['kernel'],vl]['result'] in ('PASS','SKIP') for r in inventory for vl in (256,4096)),inventory_kernels=len(inventory),expected_checks=len(inventory)*2,checks=len(rows),status_counts=dict(collections.Counter(r['result'] for r in rows)),by_variant={v:dict(collections.Counter(r['result'] for r in rows if r['variant']==v)) for v in sorted({r['variant'] for r in rows})},incomplete_batches=failures,os_convergence_sources=len(converged),os_convergence_by_variant=dict(collections.Counter(r['variant'] for r in converged)),exact_machine_code_pairs=len(matches),objects_fingerprinted=sum(len(x) for x in hashes.values()),metric='retired_instructions; NOT FPGA cycles',datasets=1,vlens=[256,4096],spike_max_vlen=4096,fpga_run=False)
    (_ws.resource(OUT/'status.json')).write_text(json.dumps(status,indent=2)+'\n')
    lines=['# Spike correctness and instruction-cost results','',
           '**'+('COMPLETE' if status['complete'] else 'IN PROGRESS: rankings are provisional')+'**','',
           f"Inventory: {len(inventory):,} kernels, {len(inventory)*2:,} requested kernel/VLEN checks. Accepted records: {len(rows):,}. Results: "+', '.join(f'{n:,} {s}' for s,n in status['status_counts'].items())+'.','',
           'One integer dataset, full layers, exact independent elementwise reference and poisoned output. New IS correctness includes all accepted LMUL/mode sources. Three previous fixed-VL NCHW kernels are expected to SKIP at VLEN256; SKIP is not PASS.','',
           'The metric is retired instructions around the kernel call, **not Ara/FPGA cycles or host simulation time**. The installed Spike supports VLEN up to4096 and does not model lane count, memory latency or pipeline overlap.','',
           '## Best instruction costs','',
           'NCHWc candidates use double buffering; LMULs that do not increase active VL are omitted from rankings but remain in correctness results.','',
           '| Path | Layer | VLEN | Retired instructions | Kernel | Classification |',
           '|---|---|---:|---:|---|---|']
    for r in ranks:
        if r['rank']!=1:continue
        lines.append(f"| {r['variant']} | {r['layer']} | {r['vlen']} | {r['instructions']:,} | `{r['kernel']}` | {r['stationarity']} |")
    lines+=['','## Convergence and shortlist','',
            f"There are {len(converged)} new sources with proven complete output-stationary retention (8 NCHW,104 kk-SIMD NCHWc,56 cc-SIMD NCHWc), all Pluto ufactor1. This statement is separately supported by zero output-read events and one final write per output element in the previously accepted host semantic model. It is not a Spike load/store trace.",'',
            f"Exact function-byte plus symbolic-relocation matches with prior implementations: {len(matches)} pairs among {status['objects_fingerprinted']} fingerprinted objects. This strict check does not identify equivalence under register renaming or independent-loop permutation. Input-channel SIMD/reduction can converge to OS retention without becoming the same vector algorithm as output-channel SIMD/FMA.",'',
            '- `top6.csv`: six lowest instruction counts per path/layer/VLEN.',
            '- `top6_by_stationarity.csv`: separate candidates for proven input reuse, partial schedules and complete OS convergence.',
            '- `comparisons.csv`: best new versus old; separate all-new, input-reuse-proven and OS-converged scopes.',
            '- `os_convergence.csv` and `convergence_examples.md`: concrete scope and source references.',
            '- `measurements.csv`: all correctness/instruction records with source hashes and raw log paths.','',
            ('Best-case loads/stores are complete:32 selected kernel/VLEN profiles at the same VLEN256/4096. See [best-case comparison and memory counts](best_cases/RESULTS.md). The user narrowed memory profiling to the best cases; the previously prepared top-six selection was not executed.' if (_ws.resource(OUT/'best_cases/summary.json')).exists() else 'Best-case loads/stores are the next requested measurement stage.'),
            'See also [matched scheduling and code-generation controls](matched_controls/RESULTS.md). No new FPGA run or SD deployment has occurred.','']
    (_ws.resource(OUT/'RESULTS.md')).write_text('\n'.join(lines))
    print(json.dumps({k:v for k,v in status.items() if k not in ('incomplete_batches','by_variant')},indent=2))
if __name__=='__main__':main()
