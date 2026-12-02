#!/usr/bin/env python3
"""English preparation tables; semantic traffic is never presented as FPGA timing."""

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

from collections import Counter,defaultdict
from pathlib import Path
import csv,hashlib,json
import re
from pilot import ROOT,ROOTS
HERE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')

def main():
    mf=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/manifest.json')).read_text());rows=mf['kernels'];checked=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/host_validation.json')).read_text());checks=checked['kernels'];vlens=checked['vlens'];exclusions=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/exclusions.json')).read_text());catalog=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/catalog.json')).read_text());audit=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/binary_audit.json')).read_text());grid=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/pluto_grid.json')).read_text())
    lookup={(r['variant'],r['kernel'],r['vlen']):r for r in checks};aa={(r['variant'],r['kernel']):r for r in audit}
    if all(r['pluto_rc']==0 for r in grid):assert len(rows)+len(exclusions)==len(grid)*8
    assert len(checks)==len(rows)*len(vlens) and all(r['result']=='PASS' and r['datasets']==2 and r['first_output_read_initialized'] and r['every_output_written'] for r in checks)
    assert sum(i['count'] for i in catalog['images'])==catalog['compiled_kernels']
    excluded_fpga=json.loads((_ws.resource(_workspace_root / 'experiments/input_stationary/fpga_exclusions.json')).read_text())
    assert {r['kernel'] for r in rows}=={k for i in catalog['images'] for k in i['kernels']}|{r['kernel'] for r in excluded_fpga}
    assert len(rows)==catalog['compiled_kernels']+len(excluded_fpga)
    for r in excluded_fpga:assert r['lmul']>1 and all(v//32*(r['lmul']//2)>=r['max_avl'] for v in catalog['target_vlens'].values())
    for row in rows:
        assert hashlib.sha256((_ws.resource(ROOT/row['source'])).read_bytes()).hexdigest()==row['source_sha256']
        assert row['source_sha256']==lookup[row['variant'],row['kernel'],128]['source_sha256']
    for image in catalog['images']:assert hashlib.sha256((_ws.resource(ROOT/image['path'])).read_bytes()).hexdigest()==image['sha256']
    with (_ws.resource(_workspace_root / 'results/conv/input_stationary/kernels.csv')).open('w') as f:
        keys=['variant','group','kernel','lmul','mode','schedule','profile','ufactor','registers_reserved','max_avl','stationarity','fpga_built','scalar_fp_stack_instructions','input_simd_axis','arithmetic','source','source_sha256']+[f'actual_unroll_{x}' for x in ('k','kb','kk','p','q','c','cb','cc','r','s')]
        writer=csv.DictWriter(f,fieldnames=keys,extrasaction='ignore');writer.writeheader()
        for r in rows:
            audit_row=aa.get((r['variant'],r['kernel']))
            writer.writerow(dict(r,fpga_built=audit_row is not None,scalar_fp_stack_instructions=audit_row['scalar_fp_stack_instructions'] if audit_row else ''))
    traffic=[]
    for row in rows:
        for vl in vlens:
            r=lookup[row['variant'],row['kernel'],vl];c=32 if row['layer']=='conv1_2' else 64;p=32 if c==32 else 16
            t=r['semantic_traffic'];min_i=c*9*p*p;min_o=c*p*p
            actual=('full channel input reuse' if t['input_elements']==min_i else 'partial channel input reuse' if t['input_elements']<t['mac_elements'] else 'no scalar-element input reuse')
            if t['output_read_elements']==0 and t['output_write_elements']==min_o:actual+='; complete output retention'
            traffic.append(dict(variant=row['variant'],group=row['group'],kernel=row['kernel'],vlen=vl,lmul=row['lmul'],mode=row['mode'],**t,actual_traffic_class=actual))
    with (_ws.resource(_workspace_root / 'results/conv/input_stationary/semantic_traffic.csv')).open('w') as f:
        w=csv.DictWriter(f,fieldnames=list(traffic[0]));w.writeheader();w.writerows(traffic)
    fields=('variant','group','vlen','lmul','input_elements','weight_elements','bias_elements','output_read_elements','output_write_elements','mac_elements','ordered_reductions')
    signatures=defaultdict(list)
    for t in traffic:signatures[tuple(t[k] for k in fields)].append(t['kernel'])
    (_ws.resource(_workspace_root / 'experiments/input_stationary/traffic_signatures.json')).write_text(json.dumps([dict(signature=dict(zip(fields,k)),kernels=v) for k,v in signatures.items()],indent=2)+'\n')
    hardware=[]
    byname={r['kernel']:r for r in rows}
    for bitfile in sorted(_ws.glob_paths(_ws.resource(_workspace_root / 'experiments/fpga/bitstreams'), '*.bit')):
        tag=re.search(r'L(\d+)_V(\d+)',bitfile.name)
        if not tag:continue
        vlen=int(tag[2]);tagname=tag[0];doses=[]
        for image in catalog['images']:
            selected=[k for k in image['kernels'] if (image['variant']=='nchw' or byname[k]['mode']=='db') and (byname[k]['lmul']==1 or vlen//32*(byname[k]['lmul']//2)<byname[k]['max_avl'])]
            for i in range(0,len(selected),50):doses.append(dict(image=image['name'],binary_path=image['path'],binary_md5=image['md5'],kernels=selected[i:i+50]))
        hardware.append(dict(tag=tagname,bitstream=str(_ws.relative(bitfile, ROOT)),planned_kernels=sum(len(d['kernels']) for d in doses),planned_doses=len(doses),doses=doses))
    (_ws.resource(_workspace_root / 'experiments/input_stationary/measurement_plan.json')).write_text(json.dumps(dict(executed=False,datasets=1,nchwc_mode='db',maximum_dose_kernels=50,ordinary_dose_timeout_seconds=60,note='Offline inventory only; no board action. Later execution requires an IS-aware dose runner and SD deployment.',architectures=hardware),indent=2)+'\n')
    groups=defaultdict(list)
    for r in rows:groups[r['variant'],r['group']].append(r)
    summary=dict(kernels=len(rows),host_checks=len(checks),host_datasets=2,fpga_datasets=1,fpga_run=False,fpga_compiled_kernels=catalog['compiled_kernels'],always_skip_not_built=len(excluded_fpga),binaries=len(catalog['images']),pluto_jobs=len(grid),pluto_statuses=dict(Counter(str(r['pluto_rc']) for r in grid)),variants=dict(Counter(r['variant'] for r in rows)),planned_kernels_by_architecture={h['tag']:h['planned_kernels'] for h in hardware},planned_doses_by_architecture={h['tag']:h['planned_doses'] for h in hardware},stationarity=dict(Counter(r['stationarity'] for r in rows)),exclusions=dict(Counter(e['status'] for e in exclusions)),kernels_with_scalar_fp_stack_operations=sum(r['scalar_fp_stack_instructions']>0 for r in audit))
    (_ws.resource(_workspace_root / 'experiments/input_stationary/summary.json')).write_text(json.dumps(summary,indent=2)+'\n')
    lines=['# Prepared input-stationary variants','','These are preparation and correctness results. No FPGA timing has been collected.','', '| Path | Layer / channel block | Kernels | IS loop-reuse proof | Complete OS convergence |','|---|---|---:|---:|---:|']
    for (v,g),rr in sorted(groups.items()):lines.append(f'| {v} | {g} | {len(rr)} | {sum(bool(r.get("input_hoists_across_output_loops")) for r in rr)} | {sum(r["stationarity"]=="output-stationary convergence" for r in rr)} |')
    lines+=['',f'All {len(rows)} source hashes passed VLEN models {vlens}, two integer datasets, exact elementwise comparison, exact MAC count, and initialized-output assertions.',f'{catalog["compiled_kernels"]} eligible kernels were built in {len(catalog["images"])} isolated FPGA images with one dataset, no double instructions, and stack 0x5FF00000. They have not been deployed.',f'{len(excluded_fpga)} fully validated sources are retained but omitted from FPGA images because their LMUL never increases VL on any of the six available bitstreams; see fpga_exclusions.json.', '', 'See `kernels.csv` for real unroll offsets and register budgets; `semantic_traffic.csv` for scalar/vector memory operations in the generated schedule.', 'Equal traffic signatures do not prove equal code or equal FPGA cycles. Exact-source duplicates are listed separately in `exclusions.json`.', '', 'Scalar FP stack operations are audited in `binary_audit.json`; these are compiler-generated loads/stores and can negate input retention. No performance claim follows from a source-level reuse proof.','']
    (_ws.resource(_workspace_root / 'experiments/input_stationary/RESULTS.md')).write_text('\n'.join(lines))
    print(json.dumps(summary,indent=2))
if __name__=='__main__':main()
