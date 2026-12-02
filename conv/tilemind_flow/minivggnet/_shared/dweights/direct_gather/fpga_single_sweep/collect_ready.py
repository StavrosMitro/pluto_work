#!/usr/bin/env python3
"""Pin local sources/helpers/bitstreams after fetching remote build metadata."""
import hashlib
import json
from pathlib import Path

HERE=Path(__file__).resolve().parent
ROOT=HERE.parents[6]
def sha(p):return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def main():
    ready=json.loads((HERE/'metadata/READY.json').read_text())
    plan=json.loads((HERE/'task_plan.json').read_text())['runs']
    assert ready['status']=='READY' and ready['runs']==len(plan)==155
    assert ready['task_plan_sha256']==sha(HERE/'task_plan.json')
    assert ready['driver_sha256']==sha(HERE/'measurement_driver.c')
    assert ready['runtime_contract_sha256']==sha(HERE/'runtime_contract.json')
    for task,row in zip(ready['tasks'],plan):
        assert task['row']==row and task['task_id']==row['task_id']
        assert sha(ROOT/row['source'])==row['rvv_sha256']
        assert task['spike_measurement_pass'] and task['elf_audit']['runtime_contract_pass']
        copy=json.loads((HERE/'metadata/tasks'/f'g{task["task_id"]:04d}'/'manifest.json').read_text())
        assert copy==task
        assert task['inputs']['scalar']==sha(HERE.parent/'scalar.c')
        assert task['inputs']['scalar_header']==sha(HERE.parent/'scalar.h')
        assert task['inputs']['offset_builder']==sha(HERE.parent/'offsets_rvv.c')
    fc_ready=json.loads((ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/READY.json').read_text())
    inventory=fc_ready['bitstream_inventory']
    for info in inventory.values():assert sha(info['path'])==info['sha256']
    dependencies=[HERE.parent/'scalar.c',HERE.parent/'scalar.h',HERE.parent/'offsets_rvv.c',
                  ROOT/'conv/flat_compaction_exploration/ensure_xilinx_servers.py',ROOT/'conv/flat_compaction_exploration/board_helper.sh',
                  ROOT/'tools/fpga/probe_flat.py',ROOT/'lib/workspace_paths.py',ROOT/'lib/workspace_resources.json.gz',
                  ROOT/'experiments/fpga/memread']
    ready.update(worker_sha256=sha(HERE/'worker.py'),
                 fc_transport_sha256=sha(ROOT/'fc/tilemind_flow/minivggnet/fpga_single_sweep/worker.py'),
                 local_dependency_hashes={str(p.relative_to(ROOT)):sha(p) for p in dependencies},
                 bitstream_inventory=inventory)
    (HERE/'READY.json').write_text(json.dumps(ready,indent=2)+'\n')
    print('READY: 155 final images and Spike checks, source/helper/bitstream pins verified')

if __name__=='__main__':main()
