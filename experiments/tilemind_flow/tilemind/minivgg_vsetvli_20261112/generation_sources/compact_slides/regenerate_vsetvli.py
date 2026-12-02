#!/usr/bin/env python3
"""Re-emit retained factors/Pluto tiles with the current VL-phase lowering.

Run --seed locally, then --generate/--index on coroni. Existing production
sources remain untouched. This is a source/check set, not an FPGA run plan.
"""
import argparse
import copy
import hashlib
import json
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
import shutil
import sys

HERE=Path(__file__).resolve().parent
ROOT=next(p for p in HERE.parents if (p/'.workspace-root').exists() or (p/'.git').is_dir())
sys.path.insert(0,str(ROOT/'lib'))
import workspace_paths as ws
from organize import organize_case
from unroll_rvv import generate

VLENS=(512,1024,2048,4096)
PASSES={'fwd':'fwd','dinput':'dInput','dweights':'dWeights'}


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def save(path,data):path.write_text(json.dumps(data,indent=2,ensure_ascii=False)+'\n')


def seed(root):
    root.mkdir(parents=True,exist_ok=False)
    totals=[]
    for layer in ('conv1_1','conv2_1'):
        for operation,passdir in PASSES.items():
            for layout in ('nchw','flat','nhwc'):
                old=ROOT/'conv/tilemind_flow/minivggnet'/layer/passdir/layout.upper()/'implementations/tilemind/n32_fp32'
                case=json.loads((old/'case.json').read_text());dest=root/case['name'];dest.mkdir()
                for name in ('case.json','input.c'):shutil.copy2(old/name,dest/name)
                manifest=json.loads((old/'unrolls/manifest.json').read_text())
                rows=[copy.deepcopy(r) for r in manifest['variants'] if r['vlen'] in VLENS]
                assert rows
                for row in rows:
                    parts=Path(row['scalar_source']).parts
                    relative=Path(*parts[parts.index(case['name'])+1:])
                    original=old/relative
                    assert sha(original)==row['scalar_sha256']
                    target=dest/relative;target.parent.mkdir(parents=True,exist_ok=True)
                    for file in original.parent.iterdir():
                        if file.is_file():shutil.copy2(file,target.parent/file.name)
                    log=ws.resource(original.with_name('pluto.log'))
                    assert log.is_file(),log
                    shutil.copy2(log,target.parent/'pluto.log')
                for name in ('flow/result.json','flow/tilemind/model.json'):
                    target=dest/name;target.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(old/name,target)
                save(dest/'previous_manifest.json',dict(case=case['name'],variants=rows))
                totals.append(dict(case=case['name'],architecture_entries=len(rows),tiles=sorted({tuple(r['tiles']) for r in rows})))
    save(root/'seed_summary.json',dict(vlens=VLENS,cases=totals,policy='Same retained factors and Pluto tiles; regenerate VL placement only',board_run=False))
    print('Seeded',len(totals),'cases,',sum(r['architecture_entries'] for r in totals),'architecture entries',flush=True)


def emit_case(directory,compact_slides=False):
    case=json.loads((directory/'case.json').read_text());model=json.loads((directory/'flow/tilemind/model.json').read_text())
    previous=json.loads((directory/'previous_manifest.json').read_text())['variants']
    folder=directory/'unrolls';folder.mkdir(exist_ok=True);rows=[]
    for old in previous:
        parts=Path(old['scalar_source']).parts
        source=directory.joinpath(*parts[parts.index(case['name'])+1:])
        assert sha(source)==old['scalar_sha256']
        assert list(map(int,(source.parent/'tile.sizes').read_text().split()))==old['tiles']
        name=old.get('original_variant',Path(old['directory']).name)
        if not name.startswith('v'):name='v'+str(old['vlen'])+'_'+name
        mode=old['mode']
        if compact_slides and mode=='ld' and case['vector_kind']=='output' and case['layout']!='nhwc':
            mode='sc';name=name.rsplit('_',1)[0]+'_sc'
        target=folder/name;target.mkdir(exist_ok=True)
        rvv,info=generate(source,model,case,old['vlen'],old['lmul'],old['factors'],mode)
        host,_=generate(source,model,case,old['vlen'],old['lmul'],old['factors'],mode,True)
        (target/'rvv.c').write_text(rvv);(target/'host.c').write_text(host)
        row=copy.deepcopy(old)
        for key in ('original_variant','vlen_agnostic','compatible_vlens','useful_lmul_vlens','source_vlen','architecture_entries','historical_host_sha256'):
            row.pop(key,None)
        row.update(info,case=case['name'],directory=str(target),scalar_source=str(source),
                   rvv_sha256=sha(target/'rvv.c'),host_sha256=sha(target/'host.c'),
                   generator_sha256=sha(HERE/'unroll_rvv.py'),blocking_sha256=sha(HERE/'blocking.py'),
                   previous_rvv_sha256=old['rvv_sha256'],previous_host_sha256=old['host_sha256'],
                   previous_generator_sha256=old['generator_sha256'],
                   previous_mode=old['mode'],compact_slide_correction=mode=='sc',
                   rvv_compiled=False,native_validated=False,spike_validated=False,board_run=False,
                   vl_phase_correction=True)
        span=case['ranges'][case['vector_axis']];vlmax=old['vlen']*old['lmul']//32
        row['full_strip_groups']=(span//vlmax)//old['strip_unroll']
        row['partial_tail_elements']=span%vlmax
        save(target/'metadata.json',row);rows.append(row)
    save(folder/'manifest.json',dict(case=case['name'],count=len(rows),pilot=False,variants=rows,
         policy='Retained exact factors/cache tiles; current full/tail VL phases; no execution selection applied',
         all_numerically_validated=False,board_run=False))
    organize_case(directory)
    data=json.loads((folder/'manifest.json').read_text())
    print(case['name'],len(rows),'entries,',data['physical_kernels'],'folders',flush=True)
    return dict(case=case['name'],entries=len(rows),physical_kernels=data['physical_kernels'])


def index(root):
    lines=['# Conv1_1 / Conv2_1 — διορθωμένη παραγωγή vsetvli','',
           '[Έλεγχος πριν τις μετρήσεις](PREMEASUREMENT_REVIEW.md) · [Αναλυτικό audit](source_audit.json)', '',
           'N=32, FP32, NCHW/FLAT/NHWC, forward/dInput/dWeights. VLEN512/1024/2048/4096.',
           'Ίδια Pluto tiles και unroll factors. Νέα χωριστή παραγωγή, χωρίς αλλαγή των παλιών αρχείων.',
           'Τα timing drivers με padding/rotation/compaction και το τελικό execution filtering παραμένουν χωριστό βήμα.', '',
           '| Case | Kernels | Παράδειγμα | Όλα τα παραγόμενα | Έλεγχοι |','|---|---:|---|---|---|']
    summary=[]
    for d in sorted(root.iterdir()):
        if not (d/'case.json').exists():continue
        manifest=json.loads((d/'unrolls/manifest.json').read_text());rows=manifest['variants'];listed={}
        listing=['# '+d.name,'','Κάθε source μία φορά· οι συμβατότητες VLEN βρίσκονται στο metadata.','',
                 '| Kernel | VLEN | LMUL | Factors | Κύριοι/peak registers | RVV | Host |','|---|---|---:|---|---|---|---|']
        for r in rows:
            name=Path(r['directory']).name
            if name in listed:continue
            listed[name]=r
            factors=', '.join(a+'='+str(v) for a,v in r['factors'].items())
            listing.append(f'| {name} | {"agnostic" if r.get("vlen_agnostic") else r["vlen"]} | {r["lmul"]} | {factors} | {r["main_usage"]["registers"]}/{r["registers_reserved"]} | [rvv.c]({name}/rvv.c) | [host.c]({name}/host.c) |')
        (d/'unrolls/INDEX.md').write_text('\n'.join(listing)+'\n')
        sample=max(rows,key=lambda r:(r.get('spike_validated',False),r['partial_tail_elements']>0,r['strip_unroll']>1))
        example=Path(sample['directory']).name
        report_path=d/'validation/result.json'
        report=json.loads(report_path.read_text()) if report_path.exists() else {}
        checks=report.get('checks',{})
        summary.append(dict(case=d.name,entries=len(rows),physical_kernels=len(listed),
                            all_compiled=report.get('compile',{}).get('all_compiled',False),sample_checks=len(checks),
                            unchanged_sources=sum(r['rvv_sha256']==r['previous_rvv_sha256'] for r in rows),
                            changed_sources=sum(r['rvv_sha256']!=r['previous_rvv_sha256'] for r in rows),
                            no_full_strip_group=sum(r['full_strip_groups']==0 and r['strip_unroll']>1 for r in rows)))
        check=f'[validation]({d.name}/validation/result.json)' if report_path.exists() else 'pending'
        lines.append(f'| {d.name} | {len(listed)} | [RVV]({d.name}/unrolls/{example}/rvv.c) | [index]({d.name}/unrolls/INDEX.md) | {check} |')
    (root/'INDEX.md').write_text('\n'.join(lines)+'\n')
    save(root/'regeneration_summary.json',dict(cases=summary,board_run=False,execution_selection_applied=False,
         timing_scope_requested='padding + rotation/transpose dInput weights + kernel + dense output; initialization/check outside',
         bitstreams=['L4_V512','L2_V1024','L4_V2048','L2_V4096']))


def main():
    ap=argparse.ArgumentParser(description=__doc__);ap.add_argument('--out-dir',type=Path,required=True)
    ap.add_argument('--seed',action='store_true');ap.add_argument('--generate',action='store_true');ap.add_argument('--index',action='store_true')
    ap.add_argument('--compact-slides',action='store_true',help='Replace planar output loads-only schedules with one-group in-place slides')
    ap.add_argument('--jobs',type=int,default=18);args=ap.parse_args();root=args.out_dir.resolve()
    if args.seed:seed(root)
    if args.generate:
        dirs=sorted(d for d in root.iterdir() if (d/'case.json').exists())
        with ProcessPoolExecutor(max_workers=args.jobs) as pool:list(pool.map(emit_case,dirs,[args.compact_slides]*len(dirs)))
    if args.index:index(root)


if __name__=='__main__':main()
