#!/usr/bin/env python3
"""Six sampled whole-layer runs in three pairs, outside production results."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import fcntl
import json
from pathlib import Path

import dinput_exhaustive as ex
import start_dinput_exhaustive as launcher


def main():
    launcher.check_owners()
    lock = (_ws.resource(launcher.HERE/'logs/FPGA_CONTROLLER.lock')).open('a')
    fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    ex.configure()
    s = ex.sweep
    original = ex.OUT
    tag = 'L2_V1024'
    selection = json.loads((_ws.resource(original/'selection.json')).read_text())
    images = json.loads((_ws.resource(original/'images.json')).read_text())['images']
    image_by_key = {(i['group'], i['name']): i for i in images}
    chosen = []
    for layout in ('flat', 'nchw', 'nhwc'):
        for layer in ('conv1_2', 'conv2_2'):
            group = f'{layout}_{layer}_n32'
            matches = []
            for path in _ws.glob_paths(_ws.resource(original/'runs'), '*/dose_*/metadata.json'):
                m = json.loads(path.read_text())
                if m['tag'] == tag and m['group'] == group and m['status'] == 'complete' and m['results'][0]['status'] == 'PASS':
                    assert s.sha(_ws.resource(path.with_name('result.txt'))) == m['result_sha256']
                    matches.append((m['results'][0]['cycles'], path, m))
            cycles, path, baseline = min(matches, key=lambda x: x[0])
            image = image_by_key[group, baseline['names'][0]]
            assert image['binary_md5'] == baseline['binary_md5']
            assert s.sha(s.ROOT/image['binary_path']) == image['binary_sha256']
            chosen.append((image, cycles, path))
    folder = _ws.resource(_ws.resource(original/'cadence_pilots')/s.now().replace(':','').replace('+','_'))
    folder.mkdir(parents=True)
    s.save(_ws.resource(folder/'selection.json'), selection)
    s.OUT = folder
    s.Runner.PREP_SCRIPT = '/mnt/sd/conv/k4_app_prep_aligned.sh'
    s.Runner.PROGRAM_EVERY = 2
    runner = s.Runner(selection, argparse.Namespace(tags=[tag]))
    results = []
    try:
        for image, cycles, baseline_path in chosen:
            remote = s.deploy(image)
            measured = runner.dose(tag, image, remote, [0], 10)
            record = runner.state['doses'][-1]
            actual = measured[0]['cycles'] if measured else None
            item = dict(group=image['group'], name=image['name'], binary_md5=image['binary_md5'],
                        baseline_metadata=str(_ws.relative(baseline_path, s.ROOT)), baseline_cycles=cycles,
                        cycles=actual, difference_percent=(actual/cycles-1)*100 if actual else None,
                        status=measured[0]['status'] if measured else record['status'],
                        pl_reprogrammed=record['pl_reprogrammed'],
                        position=record['binary_position_after_program'], wall_seconds=record['wall_seconds'],
                        metadata=str((_ws.resource(_ws.resource(Path(record['directory']))/'metadata.json'))))
            results.append(item)
            s.save(_ws.resource(folder/'comparison.json'), results)
            print('PAIR_PILOT_RESULT', json.dumps(item), flush=True)
        accepted = all(r['status']=='PASS' and abs(r['difference_percent'])<=3 for r in results)
        assert [r['pl_reprogrammed'] for r in results] == [True, False]*3
        runner.state.update(status='finished', finished=s.now()); runner.persist()
        summary = dict(complete=True, accepted=accepted, sampled=True, tag=tag,
                       expected_programs=3, binaries=6, maximum_cycle_difference_percent=3,
                       original_measurements_unchanged=True, production_results_imported=False,
                       results=results, run=str(_ws.relative(runner.directory, s.ROOT)))
        s.save(_ws.resource(folder/'summary.json'), summary)
        s.save(_ws.resource(original/'pair_programming_pilot.json'), summary)
        print('PAIR_PILOT_FINISHED', json.dumps(dict(accepted=accepted, report=str(_ws.resource(folder/'summary.json')))), flush=True)
    finally:
        s.step('echo 1 > /sys/class/gpio/gpio412/value; sync', 20)


if __name__ == '__main__':
    main()
