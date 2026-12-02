#!/usr/bin/env python3
"""Inspect LLVM scalar spill annotations and emit smaller-unroll retries.

No board access. The cache tiles, LMUL, VLEN and access mode stay fixed.
Loop annotations identify repeated machine-code regions, not a unique causal
C unroll axis. Largest numerical factor is the explicit retry heuristic.
"""
import argparse
import copy
import hashlib
import json
from pathlib import Path
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor

from blocking import usage
from unroll_rvv import generate


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def save(path,data):path.write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n')


def scan(text):
    blocks=[];current=dict(name='entry',depth=0,inner=False,lines=[])
    annotated=False
    for number,line in enumerate(text.splitlines(),1):
        label=re.match(r'^([.$\w]+):',line)
        bb=re.match(r'^# %bb\.(\d+):',line)
        if label or bb:
            blocks.append(current)
            current=dict(name=label[1] if label else 'bb.'+bb[1],depth=0,inner=False,lines=[])
        header=re.search(r'This (Inner )?Loop Header: Depth=(\d+)',line)
        member=re.search(r'in Loop: Header=([^ ]+) Depth=(\d+)',line)
        if header:
            annotated=True;current.update(depth=int(header[2]),inner=bool(header[1]))
        elif member:
            annotated=True;current.update(depth=int(member[2]))
        current['lines'].append((number,line))
    blocks.append(current);sites=[];loops=[]
    for block in blocks:
        mac=any(re.search(r'\bvfmacc\.',line) for _,line in block['lines'])
        local=[]
        for number,line in block['lines']:
            folded=re.search(r'Folded (Spill|Reload)',line)
            instruction=re.match(r'\s*(\w+)\s+',line)
            if not folded or not instruction or instruction[1].startswith('v'):continue
            site=dict(line=number,instruction=line.strip(),kind=folded[1],
                      register_class='fp' if instruction[1].startswith('f') else 'integer',
                      block=block['name'],loop_depth=block['depth'],
                      inner_mac=bool(block['inner'] and mac))
            sites.append(site);local.append(site)
        if local and block['depth']:
            loops.append(dict(block=block['name'],depth=block['depth'],inner_mac=bool(block['inner'] and mac),
                              scalar_spill_sites=len(local),lines=[s['line'] for s in local]))
    return dict(loop_annotations_present=annotated,scalar_spill_sites=len(sites),
                loop_scalar_spill_sites=sum(s['loop_depth']>0 for s in sites),
                inner_mac_scalar_spill_sites=sum(s['inner_mac'] for s in sites),
                fp_spill_sites=sum(s['register_class']=='fp' for s in sites),
                integer_spill_sites=sum(s['register_class']=='integer' for s in sites),
                affected_blocks=loops,sites=sites,
                counts_are_static=True,cycle_improvement_measured=False)


def reduce_largest(factors):
    # Stable tie break: retained factor order from the manifest. Never change
    # fixed filter-tap exposure or the fixed NHWC two-step operand pipeline.
    candidates=[axis for axis,value in factors.items() if value>1]
    if not candidates:return None
    axis=max(candidates,key=lambda a:factors[a])
    result=dict(factors);result[axis]-=1
    return axis,result


def measurement_queue(results):
    """Always compare the original with its retry; spills never rank speed."""
    queue=[]
    for r in results:
        if not r['needs_remeasure']:continue
        common=dict(case=r['case'],parent_variant=r['variant'],
                    comparison_group=r['case']+'/'+r['variant'],vlen=r['vlen'],lmul=r['lmul'],
                    tiles=r['tiles'],needs_remeasure=True,maximality_required=False,
                    selection_criterion='measured_fpga_total_cycles',same_bitstream_required=True)
        for role,row in [('original',dict(directory=str(Path(r['source']).parent),
                        factors=r['baseline_factors'],rvv_sha256=r['rvv_sha256'],
                        native_validated=r.get('baseline_native_validated',False),
                        spike_validated=r.get('baseline_spike_validated',False))),('reduced',r['retry'])]:
            queue.append(dict(common,role=role,directory=row['directory'],factors=row['factors'],
                              rvv_sha256=row['rvv_sha256'],needs_validation=not(
                                  row.get('native_validated') and row.get('spike_validated'))))
    return queue


def assembly(source,target,context,memory_mib):
    target.parent.mkdir(parents=True,exist_ok=True)
    compiler=Path(context['compiler']);stat=compiler.stat()
    if stat.st_size!=context['compiler_size'] or stat.st_mtime_ns!=context['compiler_mtime_ns']:
        raise ValueError('Compiler changed since recorded production context')
    with target.with_suffix('.compile.log').open('w') as log:
        subprocess.run(['prlimit','--as='+str(memory_mib*1024**2),'--',str(compiler),
                        *context['flags'],'-S',str(source),'-o',str(target)],
                       stdout=log,stderr=subprocess.STDOUT,check=True,timeout=300)
    return scan(target.read_text())


def local_source(case_dir,old):
    parts=Path(old).parts
    return case_dir.joinpath(*parts[parts.index(case_dir.name)+1:])


def check_variant(job):
    directory,row,args=job
    case=json.loads((directory/'case.json').read_text())
    model=json.loads((directory/'flow/tilemind/model.json').read_text())
    context=json.loads((directory/'validation/compile_context.json').read_text())
    name=Path(row['directory']).name;source=directory/'unrolls'/name/'rvv.c'
    assert sha(source)==row['rvv_sha256']
    target=args.report_dir/directory.name/name;target.mkdir(parents=True,exist_ok=False)
    save(target/'compiler_context.json',context)
    baseline=assembly(source,target/'baseline.s',context,args.memory_mib)
    result=dict(case=directory.name,variant=name,source=str(source),rvv_sha256=sha(source),
                baseline=baseline,steps=[],heuristic='largest numerical factor, decrement by one',
                baseline_factors=dict(row['factors']),
                baseline_native_validated=row.get('native_validated',False),
                baseline_spike_validated=row.get('spike_validated',False),
                trigger=args.trigger,
                tie_break='manifest factor order',tiles=row['tiles'],lmul=row['lmul'],vlen=row['vlen'],
                board_run=False,needs_remeasure=False)
    factors=dict(row['factors']);current=baseline;final=None
    metric='inner_mac_scalar_spill_sites' if args.trigger=='inner-mac' else 'loop_scalar_spill_sites'
    for step in range(1,args.max_steps+1):
        if not args.repair or not current['loop_annotations_present'] or not current[metric]:break
        change=reduce_largest(factors)
        if change is None:break
        axis,factors=change
        # Preserve the semantic slide mode. At least two s outputs are needed
        # for the existing reduction slide schedule, so skip that boundary.
        if case['vector_kind']=='reduction' and row['mode']=='sl' and factors.get('s',1)<2:
            blocked=axis;other={a:v for a,v in factors.items() if a!=blocked and v>1}
            if not other:break
            factors[blocked]=2;axis=max(other,key=other.get);factors[axis]-=1
        suffix='_'.join('u'+a+str(v) for a,v in factors.items())
        folder=target/('step'+str(step)+'_'+suffix);folder.mkdir()
        scalar=local_source(directory,row['scalar_source']);assert sha(scalar)==row['scalar_sha256']
        rvv,info=generate(scalar,model,case,row['vlen'],row['lmul'],factors,row['mode'])
        host,_=generate(scalar,model,case,row['vlen'],row['lmul'],factors,row['mode'],True)
        (folder/'rvv.c').write_text(rvv);(folder/'host.c').write_text(host)
        info.update(case=case['name'],directory=str(folder),scalar_source=str(scalar),
                    scalar_sha256=row['scalar_sha256'],tiles=row['tiles'],dimensions=row['dimensions'],
                    main_usage=usage(case,factors,row['lmul'],row['mode']),
                    rvv_sha256=sha(folder/'rvv.c'),host_sha256=sha(folder/'host.c'),
                    rvv_compiled=False,assembly_compiled=True,native_validated=False,spike_validated=False,board_run=False,
                    maximal=False,maximality_required=False,needs_remeasure=False,
                    retry_parent=str(source),reduced_axis=axis,
                    generator_sha256=sha(Path(__file__).with_name('unroll_rvv.py')),
                    blocking_sha256=sha(Path(__file__).with_name('blocking.py')))
        current=assembly(folder/'rvv.c',folder/'kernel.s',context,args.memory_mib)
        info['spill_scan']=current;save(folder/'metadata.json',info)
        result['steps'].append(dict(axis=axis,factors=dict(factors),directory=str(folder),
                                    loop_spill_sites=current['loop_scalar_spill_sites'],
                                    inner_mac_spill_sites=current['inner_mac_scalar_spill_sites']))
        final=info
    clean=current['loop_annotations_present'] and current[metric]==0
    result.update(final_loop_spill_sites=current['loop_scalar_spill_sites'],
                  final_inner_mac_spill_sites=current['inner_mac_scalar_spill_sites'],
                  stopped='no_targeted_spills' if clean else 'scan_only_or_limit_or_no_eligible_axis',
                  needs_remeasure=bool(final and clean))
    if final:
        final.update(needs_remeasure=bool(clean),candidate_status='needs_validation_and_remeasurement' if clean else 'spills_remaining')
        save(Path(final['directory'])/'metadata.json',final)
        result['retry']=final
    save(target/'result.json',result)
    print(directory.name,name,metric,baseline[metric],'->',current[metric],flush=True)
    return result


def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--root',type=Path,required=True);ap.add_argument('--report-dir',type=Path,required=True)
    ap.add_argument('--only',nargs='*');ap.add_argument('--variants',nargs='*')
    ap.add_argument('--repair',action='store_true');ap.add_argument('--max-steps',type=int,default=12)
    ap.add_argument('--trigger',choices=['inner-mac','all-loops'],default='inner-mac',
                    help='Default: retry only for scalar spill annotations in innermost MAC blocks')
    ap.add_argument('--jobs',type=int,default=1);ap.add_argument('--memory-mib',type=int,default=2048)
    args=ap.parse_args();args.root=args.root.resolve();args.report_dir=args.report_dir.resolve()
    if not 1<=args.jobs<=30 or args.max_steps<0:ap.error('jobs must be 1..30 and max-steps nonnegative')
    jobs=[]
    for directory in sorted(args.root.iterdir()):
        manifest=directory/'unrolls/manifest.json'
        if not manifest.exists() or (args.only and directory.name not in args.only):continue
        seen=set()
        for row in json.loads(manifest.read_text())['variants']:
            name=Path(row['directory']).name
            if name in seen or (args.variants and name not in args.variants):continue
            seen.add(name);jobs.append((directory,copy.deepcopy(row),args))
    if not jobs:ap.error('No matching variants')
    args.report_dir.mkdir(parents=True,exist_ok=False)
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:results=list(pool.map(check_variant,jobs))
    save(args.report_dir/'summary.json',dict(variants=len(results),results=results,board_run=False,
                                           needs_remeasure=sum(r['needs_remeasure'] for r in results)))
    save(args.report_dir/'needs_remeasure.json',measurement_queue(results))
    lines=['# Scalar spill scan και unroll retries','',
           'Στατικά sites, όχι κύκλοι. Τα νέα retries χρειάζονται αριθμητικό έλεγχο και FPGA επαναμέτρηση.', '',
           '| Case / variant | Inner MAC spills πριν → μετά | Όλα τα loop spills πριν → μετά | Βήματα | Επαναμέτρηση | Αναφορά |',
           '|---|---:|---:|---:|---|---|']
    examples=[]
    for r in results:
        rel=r['case']+'/'+r['variant'];lines.append(f'| {rel} | {r["baseline"]["inner_mac_scalar_spill_sites"]} → {r["final_inner_mac_spill_sites"]} | {r["baseline"]["loop_scalar_spill_sites"]} → {r["final_loop_spill_sites"]} | {len(r["steps"])} | {r["needs_remeasure"]} | [JSON]({rel}/result.json) |')
        if r.get('retry'):
            name=Path(r['retry']['directory']).name;examples.append(f'[Νέος RVV κώδικας {r["case"]}]({rel}/{name}/rvv.c)')
    lines+=['', '[Λίστα για επαναμέτρηση](needs_remeasure.json)', '', *examples]
    (args.report_dir/'INDEX.md').write_text('\n'.join(lines)+'\n')


if __name__=='__main__':main()
