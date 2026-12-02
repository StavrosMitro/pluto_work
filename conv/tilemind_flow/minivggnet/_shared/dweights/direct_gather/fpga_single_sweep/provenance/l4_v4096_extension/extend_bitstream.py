#!/usr/bin/env python3
"""Append lane-only hardware profiles reusing exact compatible VLEN images.

Run only with the sweep gracefully stopped. Old task IDs, image hashes and
results are preserved. No recompilation or duplicate measurements on old tags.
"""
import argparse
import copy
import hashlib
import json
from pathlib import Path
import shutil

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[5]
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--bitstream',type=Path,required=True)
    args=p.parse_args();bit=args.bitstream.resolve()
    tag='L4_V4096';reference_tag='L2_V4096'
    state=json.loads((HERE/'board_runs/status.json').read_text())
    assert state['phase'] in ('stopped','finished','error'),'Stop worker before changing plan'
    ready_path=HERE/'READY.json';plan_path=HERE/'task_plan.json'
    ready=json.loads(ready_path.read_text());plan=json.loads(plan_path.read_text())
    assert tag not in ready['bitstream_inventory'],'Already extended'
    assert 'L4_V4096_LLC2M_FPUS' in bit.name
    expected=bit.with_suffix('.md5').read_text().split()[0]
    assert hashlib.md5(bit.read_bytes()).hexdigest()==expected
    base_tasks=copy.deepcopy(ready['tasks']);base_rows=copy.deepcopy(plan['runs'])
    assert len(base_tasks)==len(base_rows)==155
    for name,path in [('READY_4bitstreams.json',ready_path),('task_plan_4bitstreams.json',plan_path)]:
        target=HERE/name
        assert not target.exists(),'Existing extension provenance'
        shutil.copyfile(path,target)
    originals=[t for t in base_tasks if t['row']['bitstream']==reference_tag]
    assert len(originals)==17 and all(t['row']['vlen']==4096 for t in originals)
    for original in originals:
        task=copy.deepcopy(original);ident=len(ready['tasks'])
        task['task_id']=ident;task['row']['task_id']=ident;task['row']['bitstream']=tag
        task['reused_image_from_task_id']=original['task_id']
        task['readiness_note']='Exact same VLEN4096 FPGA/Spike image; additional four-lane hardware execution'
        assert task['binary_sha256']==original['binary_sha256'] and task['gzip_sha256']==original['gzip_sha256']
        assert sha(ROOT/task['row']['source'])==task['row']['rvv_sha256']
        ready['tasks'].append(task);plan['runs'].append(task['row'])
    assert ready['tasks'][:155]==base_tasks and plan['runs'][:155]==base_rows
    ready['runs']=len(ready['tasks']);ready['base_runs']=155
    ready['bitstream_inventory'][tag]=dict(path=str(bit),sha256=sha(bit),md5=expected,
        checked_against_existing_md5=True,lanes=4,vlen=4096,llc_bytes=2097152,fpu_bits=32,axi_bits=128,
        archive='/home/smitropoulos/cheshire_soc/bitstream_archive',build_status='OK',wns_ns=2.374)
    ready['extension_provenance']=dict(base_ready_sha256=sha(HERE/'READY_4bitstreams.json'),
        base_task_plan_sha256=sha(HERE/'task_plan_4bitstreams.json'),added_runs=17,
        source_tag=reference_tag,added_tag=tag,unchanged_unique_images=155)
    plan_path.write_text(json.dumps(plan,indent=2)+'\n')
    ready['task_plan_sha256']=sha(plan_path);ready['worker_sha256']=sha(HERE/'worker.py')
    ready_path.write_text(json.dumps(ready,indent=2)+'\n')
    print('Extended to',ready['runs'],'runs; appended 17',tag,'tasks; original 155 entries unchanged')

if __name__=='__main__':main()
