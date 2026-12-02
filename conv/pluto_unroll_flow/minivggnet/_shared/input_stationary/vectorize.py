#!/usr/bin/env python3
"""Lower the recorded real Pluto outputs and record every exclusion/duplicate."""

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

import argparse,hashlib,json,re,time
from collections import Counter
from pilot import ROOT,ROOTS,LAYERS
import lower,ir
from budget import output_lower_bound,strip_empty_loops

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--pilot',action='store_true');args=ap.parse_args()
    entries=json.loads((_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')/('corrected_pilot.json' if args.pilot else 'pluto_grid.json'))).read_text())
    entries.sort(key=lambda e:(e['variant'],e['group'],e['schedule']!='preserved',{'full':0,'channel':1,'spatial':2,'probe':3}[e['profile']],e['ufactor']))
    rows=[];excluded=[];seen={};start=time.monotonic()
    for i,e in enumerate(entries,1):
        v=e['variant'];c,p,ref=LAYERS[e['layer']];b=e['block'];root=ROOTS[v]
        path=_ws.resource(_ws.resource(_ws.resource(root/'grid')/e['name'])/'out.c')
        if e['pluto_rc']!=0:
            excluded.append(dict(**e,reason='Pluto did not finish',status=e['pluto_rc']));continue
        cleaned,removed=strip_empty_loops(path.read_text())
        live_bytes=len(cleaned.encode())
        bound=output_lower_bound(cleaned,30 if v=='nchwc_input' else 31)
        monotone_nofit=None
        for m in (1,2,4,8):
            for mode in (('ld','sl') if v=='nchw' else ('ld','db')):
                name=f'is_{v}_{e["name"]}_m{m}_{mode}'
                identity=dict(variant=v,group=e['group'],layer=e['layer'],block=b,kernel=name,lmul=m,mode=mode,schedule=e['schedule'],profile=e['profile'],ufactor=e['ufactor'],pluto_source=str(_ws.relative(path, ROOT)),pluto_sha256=e['out_sha256'])
                identity.update(preparse_empty_loop_regions_removed=removed,pluto_source_bytes=e['out_bytes'],live_parse_source_bytes=live_bytes)
                if monotone_nofit is not None:
                    excluded.append(dict(**identity,status='NoFit',reason='derived from m1/ld: '+monotone_nofit,proof='unchanged input/output lifetimes; larger aligned groups and db cannot increase available groups'))
                    continue
                if bound:
                    excluded.append(dict(**identity,status='NoFit',reason=f'at least {bound} simultaneous distinct output accumulators in one MAC block; exceeds even m1/scalar budget'))
                    continue
                if live_bytes>1200000:
                    excluded.append(dict(**identity,status='SOURCE_BUDGET',reason='AST source resource budget >1.2 MB'))
                    continue
                try:
                    source,metrics=lower.emit(path,name,v,m,mode,c,b)
                    canonical=re.sub(r'void dse_\w+\(void\)', 'void KERNEL(void)','\n'.join(source.splitlines()[2:]))
                    digest=hashlib.sha256(canonical.encode()).hexdigest();key=(v,e['group'],digest)
                    if key in seen:
                        excluded.append(dict(**identity,status='DUPLICATE',reason='identical lowered source',same_as=seen[key]));continue
                    dest=_ws.resource(_ws.resource(_ws.resource(root/'kernels')/e['group'])/(name+'.c'));dest.parent.mkdir(parents=True,exist_ok=True)
                    temporary=_ws.resource(dest.with_suffix('.tmp'));temporary.write_text(source);temporary.replace(dest)
                    full_os=metrics.get('mac_statements_with_complete_output_retention',0)==metrics.get('mac_statements',0)
                    stationarity='output-stationary convergence' if full_os else 'contains input reuse across output loops' if metrics.get('input_hoists_across_output_loops') else 'contains output-stationary regions' if metrics.get('complete_output_stationary_regions') else 'partial-update schedule; no proven cross-loop input retention'
                    rows.append(dict(**identity,**metrics,stationarity=stationarity,source=str(_ws.relative(dest, ROOT)),source_sha256=hashlib.sha256(source.encode()).hexdigest(),canonical_sha256=digest))
                    seen[key]=name
                except (ir.NoFit,ir.Unsupported) as err:
                    excluded.append(dict(**identity,status=type(err).__name__,reason=str(err)))
                    if isinstance(err,ir.NoFit) and m==1 and mode=='ld':monotone_nofit=str(err)
        if i%10==0:print('LOWERED',i,len(entries),'unique',len(rows),'excluded',len(excluded),'seconds',round(time.monotonic()-start),flush=True)
    label='pilot_' if args.pilot else ''
    provenance={str(_ws.relative(p, ROOT)):hashlib.sha256(p.read_bytes()).hexdigest() for p in _ws.glob_paths(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary'), '*.py')}
    provenance.update({str(_ws.relative(_ws.resource(root/'conv.c'), ROOT)):hashlib.sha256((_ws.resource(root/'conv.c')).read_bytes()).hexdigest() for root in ROOTS.values()})
    (_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')/(label+'manifest.json'))).write_text(json.dumps(dict(fpga_run=False,requires_host_validation=True,provenance_sha256=provenance,kernels=rows,counts=dict(Counter(r['variant'] for r in rows))),indent=2)+'\n')
    (_ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/input_stationary')/(label+'exclusions.json'))).write_text(json.dumps(excluded,indent=2)+'\n')
    print('COMPLETE',len(rows),'unique',dict(Counter(e['status'] for e in excluded)),flush=True)
if __name__=='__main__':main()
