#!/usr/bin/env python3
"""Read-only evidence audit plus refreshed per-entry manifests/run plans."""
import argparse
import csv
import hashlib
import json
from pathlib import Path

def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()

def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--case',type=Path,required=True)
    a=p.parse_args();case=a.case.resolve();directory=case/'unrolls'
    manifest=json.loads((directory/'manifest.json').read_text())
    reports=sorted(directory.glob('validation*.json'))
    merged={r['name']:{'compiled':{},'native':False,'spike':False,'evidence':[]} for r in manifest['variants']}
    rows={r['name']:r for r in manifest['variants']}
    for path in reports:
        report=json.loads(path.read_text())
        for result in report['results']:
            if result.get('skipped'):continue
            name=result['name'];row=rows[name]
            for field in ('rvv_sha256','host_sha256'):
                if row[field]!=result[field]:raise ValueError('Stale validation '+str(path))
            if result['shared']['driver']!=sha(Path(__file__).parent/'check_unrolled_driver.c'):
                raise ValueError('Driver changed after validation')
            for mode,info in result['compiled'].items():
                obj=Path(report['report_directory'])/name/(mode+'.o')
                if sha(obj)!=info['sha256']:raise ValueError('Changed object '+str(obj))
                merged[name]['compiled'][mode]=True
            merged[name]['native'] |= result['native']
            merged[name]['spike'] |= result['spike']
            merged[name]['evidence'].append({'report':path.name,'sha256':sha(path)})
    for row in manifest['variants']:
        folder=directory/row['name']
        if sha(folder/'rvv.c')!=row['rvv_sha256'] or sha(folder/'host.c')!=row['host_sha256']:
            raise ValueError('Changed generated source')
        result=merged[row['name']]
        row['compiled']=all(result['compiled'].get(x) for x in ('fpga','spike'))
        row['native_validated']=result['native'];row['spike_validated']=result['spike']
        row['numerically_validated']=result['native'] and result['spike']
        row['evidence']=result['evidence']
        row['source']=row['name']+'/rvv.c'
        row['bitstream']=('L4_' if row['vlen'] in (512,2048) else 'L2_')+f'V{row["vlen"]}'
        (folder/'metadata.json').write_text(json.dumps(row,indent=2)+'\n')
    summary={'entries':len(rows),'both_abi_compiled':sum(r['compiled'] for r in rows.values()),
             'native_pass':sum(r['native_validated'] for r in rows.values()),
             'spike_pass':sum(r['spike_validated'] for r in rows.values()),'fpga_run':False}
    manifest['validation_summary']=summary
    manifest['all_numerically_validated']=all(r['numerically_validated'] for r in rows.values())
    (directory/'manifest.json').write_text(json.dumps(manifest,indent=2)+'\n')
    (directory/'run_plan.json').write_text(json.dumps({'runs':list(rows.values()),'fpga_run':False},indent=2)+'\n')
    with (directory/'run_plan.csv').open('w',newline='') as f:
        columns=['name','entry','bitstream','vlen','lmul','rows','strips','registers','compiled','native_validated','spike_validated','source']
        writer=csv.DictWriter(f,fieldnames=columns,extrasaction='ignore');writer.writeheader();writer.writerows(rows.values())
    print(json.dumps(summary))

if __name__=='__main__':main()
