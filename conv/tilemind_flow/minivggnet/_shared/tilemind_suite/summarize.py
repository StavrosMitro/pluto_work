#!/usr/bin/env python3
"""Audit production completeness/provenance and write a clickable source index."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/tilemind_flow/minivggnet/_shared/tilemind_suite'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import hashlib
import json
from pathlib import Path
from blocking import enumerate_blocks,useful_lmul
from organize import aliases


def sha(path):return hashlib.sha256(path.read_bytes()).hexdigest()


def summarize(root,double_buffer=False,vlens=(256,512,1024,2048,4096,8192)):
    details=[];sources=set();native_count=0;spike_count=0;variants=0
    physical_count=0;agnostic_count=0;dependent_count=0
    lines=['# MiniVGGNet — multidimensional register blocks','',
           'Conv1_1/conv2_1, NCHW/FLAT/NHWC, N=32.',
           '', 'Όλοι οι maximal συνδυασμοί output blocking και SIMD-strip blocking, χωρίς αλλαγή cache tiles. '
           'Τα παραδείγματα δεν έχουν επιλεγεί με μετρήσεις ταχύτητας. Τα native/Spike checks είναι δειγματοληπτικά.',
           '', '| Περίπτωση | Kernel folders | Scalar tiling | Παράδειγμα RVV | Όλες οι παραλλαγές | Έλεγχοι |',
           '|---|---:|---|---|---|---|']
    here=_ws.resource(_ws.resource(Path(__file__)).resolve()).parent
    for d in sorted(_ws.iterdir(root)):
        if not (_ws.resource(d/'case.json')).exists():continue
        case=json.loads((_ws.resource(d/'case.json')).read_text())
        manifest=json.loads((_ws.resource(d/'unrolls/manifest.json')).read_text());rows=manifest['variants']
        report=json.loads((_ws.resource(d/'validation/result.json')).read_text())
        compiled={r['variant']:r['rvv_sha256'] for r in json.loads((_ws.resource(d/'validation/compiled.json')).read_text())}
        assert not manifest.get('pilot',False),d
        assert report['compile']['all_compiled'] and report['compile']['variants']==len(rows)
        profiles={(r['vlen'],r['lmul']) for r in rows}
        expected={(v,m) for v in vlens for m in (1,2,4,8)
                  if useful_lmul(case['ranges'][case['vector_axis']],v,m)}
        assert profiles==expected,(d,profiles,expected)
        for profile in profiles:
            group=[r for r in rows if (r['vlen'],r['lmul'])==profile]
            blocks=enumerate_blocks(case,group[0]['dimensions'],profile[1],double_buffer)
            def identity(r):return r['mode'],tuple(sorted(r['factors'].items()))
            assert {identity(r) for r in group}=={identity(b) for b in blocks},(d,profile)
        stored={r['directory'] for r in rows}
        agnostic={r['directory'] for r in rows if r.get('vlen_agnostic')}
        physical_count+=len(stored);agnostic_count+=len(agnostic);dependent_count+=len(stored-agnostic)
        listed=set()
        listing=['# '+d.name+' — όλα τα maximal blocks','',
                 'Το `v` στους factors μετρά SIMD strips. Το κύριο budget και το peak περιλαμβάνουν τους προσωρινούς registers.',
                 'Οι φάκελοι χωρίς vXXX είναι συμβατοί με όλα τα VLEN256–8192. Το useful-LMUL eligibility καταγράφεται χωριστά στο metadata.',
                 '', '| Συμβατά VLEN | LMUL | Factors | Κύριο / peak registers | Κώδικας | Έλεγχος |',
                 '|---:|---:|---|---|---|---|']
        for row in rows:
            target=_ws.resource(_ws.resource(d/'unrolls')/_ws.resource(Path(row['directory'])).name)
            recorded=row['generator_sha256']
            if recorded!=sha(_ws.resource(here/'unroll_rvv.py')):
                assert sha(_ws.resource(_ws.resource(_ws.resource(root/'generation_sources')/recorded)/'unroll_rvv.py'))==recorded
            assert row['blocking_sha256']==sha(_ws.resource(here/'blocking.py'))
            assert sha(_ws.resource(target/'rvv.c'))==row['rvv_sha256']
            assert any(compiled.get(name)==row['rvv_sha256'] for name in aliases(row))
            assert sha(_ws.resource(target/'host.c'))==row['host_sha256']
            assert row['registers_reserved']<=32 and row['maximal']
            if double_buffer:
                assert row['mode'] in ('sp','db') and row['double_buffered']
                assert row['main_usage']['input_groups']==2 and row['metrics']['early_load_sites']>0
            src=_ws.resource(Path(row['scalar_source']));parts=src.parts
            src=_ws.resource(d.joinpath(*parts[parts.index(d.name)+1:]))
            assert sha(src)==row['scalar_sha256'],src
            assert list(map(int,_ws.resource(src.with_name('tile.sizes')).read_text().split()))==row['tiles'],src
            sources.add(row['rvv_sha256'])
            factors=', '.join(a+'='+str(u) for a,u in row['factors'].items())
            checked='host/Spike' if row.get('spike_validated') and row.get('native_validated') else 'compile'
            if row['directory'] not in listed:
                compatible_label='όλα256–8192' if row.get('vlen_agnostic') else str(row['vlen'])
                listing.append(f'| {compatible_label} | {row["lmul"]} | {factors} | {row["main_usage"]["registers"]} / {row["registers_reserved"]} | '
                               f'[RVV]({target.name}/rvv.c) · [host]({target.name}/host.c) · [metadata]({target.name}/metadata.json) | {checked} |')
                listed.add(row['directory'])
        (_ws.resource(d/'unrolls/INDEX.md')).write_text('\n'.join(listing)+'\n')
        checks=report['checks']
        assert checks,d
        for name,check in checks.items():
            row=next(r for r in rows if name in aliases(r))
            for kind,key in [('native','host_sha256'),('spike','rvv_sha256')]:
                expected={row[key]}
                if kind=='native':expected.add(row.get('historical_host_sha256'))
                assert 'bad=0' in check[kind]['result'] and check[kind][key] in expected,(d,name,kind)
            native_count+=1;spike_count+=1
        candidates=[r for r in rows if aliases(r)&set(checks)]
        example=max(candidates,key=lambda r:(r['strip_unroll']==2,sum(u>1 for u in r['factors'].values())))
        scalar=sorted(_ws.glob_paths(_ws.resource(d/'flow/scalar'), '*/out.c'))[0]
        def link(label,path):return '['+label+']('+str(_ws.relative(path, root))+')'
        ex=_ws.resource(_ws.resource(d/'unrolls')/_ws.resource(Path(example['directory'])).name)
        lines.append('| '+d.name+' | '+str(len(stored))+' | '+link('Pluto C',scalar)+' | '+link(ex.name,_ws.resource(ex/'rvv.c'))+' | '+link('όλα με links',_ws.resource(d/'unrolls/INDEX.md'))+' · '+link('kernels',_ws.resource(d/'unrolls/kernels.json'))+' | '+link(str(len(checks))+' host/Spike',_ws.resource(d/'validation/result.json'))+' |')
        details.append(dict(case=d.name,variants=len(rows),profiles=len(profiles),checks=len(checks),
                            compiled_distinct=report['compile']['unique_sources'],example=str(_ws.relative(ex, root)),
                            minimum_main_registers=min(r['main_usage']['registers'] for r in rows),
                            maximum_peak_registers=max(r['registers_reserved'] for r in rows)))
        variants+=len(rows)
    assert len(details)==18,len(details)
    summary=dict(cases=18,variants=variants,physical_kernels=physical_count,
                 agnostic_kernels=agnostic_count,dependent_kernels=dependent_count,
                 distinct_rvv_sources=len(sources),all_compiled=True,
                 native_checks=native_count,spike_checks=spike_count,all_numerically_validated=False,
                 source_hashes_verified=True,full_maximal_enumeration_verified=True,
                 cache_tile_hashes_verified=True,execution_selection_applied=False,
                 board_run=False,cycle_measurements=False,details=details)
    summary.update(double_buffer_required=double_buffer,vlens=list(vlens))
    (_ws.resource(root/'validation_summary.json')).write_text(json.dumps(summary,indent=2)+'\n')
    lines[2:2]=['',f'{physical_count} kernel folders: {agnostic_count} χωρίς vXXX, {dependent_count} VLEN-dependent. '
                f'{variants} αρχιτεκτονικές καταχωρίσεις / {len(sources)} διαφορετικά RVV C sources. Όλα έγιναν compile στον coroni. '
                f'{native_count} native και {spike_count} Spike full-output checks σε δείγματα από τις18 περιπτώσεις. '
                'Δεν έγινε board run ή μέτρηση κύκλων.','']
    (_ws.resource(root/'INDEX.md')).write_text('\n'.join(lines)+'\n\n[Αριθμητική σύνοψη](validation_summary.json).\n')
    return {k:v for k,v in summary.items() if k!='details'}


if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--out-dir',type=Path,required=True)
    p.add_argument('--double-buffer',action='store_true')
    p.add_argument('--vlens',type=int,nargs='+',default=[256,512,1024,2048,4096,8192])
    args=p.parse_args()
    print(json.dumps(summarize(_ws.resource(args.out_dir.resolve()),args.double_buffer,args.vlens),indent=2))
