#!/usr/bin/env python3
"""Stock Pluto owns tiling: one statement, tile.sizes, no unroll-and-jam.

One Pluto or GCC process at a time, 2 GiB address-space limit. Scratch runs
are copied to pluto/tk{128,64,32,512} only after checksum/elementwise checks.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/pluto_unroll_flow/resnet18/layer4_0_conv1/fwd/NHWC'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import hashlib
import json
from pathlib import Path
import re
import resource
import shutil
from workspace_paths import subprocess
import tempfile

HERE = _ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC')
PLUTO = _ws.resource(Path.home()/'pluto/polycc')
FLAGS = ['--pet', '--noparallel', '--identity', '--nounrolljam', '--debug']
TILES = (128, 64, 32, 512)


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2*1024**3, 2*1024**3))


def sha(path):
    return hashlib.sha256(_ws.resource(Path(path)).read_bytes()).hexdigest()


def main():
    results = []
    (_ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto')).mkdir(exist_ok=True)
    for tk in TILES:
        with tempfile.TemporaryDirectory(prefix='nhwc_s2_tiles_') as tmp:
            d = _ws.resource(Path(tmp))
            sizes = [tk, 1, 1, 3, 3, 256]
            (_ws.resource(d/'tile.sizes')).write_text('\n'.join(map(str, sizes))+'\n')
            subprocess.run(['gcc','-E','-P',str(_ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC/conv_nhwc_s2.c')),'-o','input.c'],
                           cwd=d, check=True, timeout=60, preexec_fn=limit)
            command = [str(PLUTO), 'input.c', *FLAGS, '-o', 'out.c']
            (_ws.resource(d/'command.txt')).write_text(' '.join(command)+'\n')
            with (_ws.resource(d/'out.log')).open('w') as log:
                subprocess.run(command, cwd=d, check=True, timeout=180,
                               stdout=log, stderr=subprocess.STDOUT, preexec_fn=limit)
            assert (_ws.resource(d/'out.c')).stat().st_size < 100000, 'Unexpected code growth: refuse compilation'
            subprocess.run(['gcc','-O1','-ffp-contract=off','out.c','-o','check'], cwd=d,
                           check=True, timeout=60, preexec_fn=limit)
            check = subprocess.run([str(_ws.resource(d/'check'))], cwd=d, capture_output=True, text=True,
                                   check=True, timeout=120, preexec_fn=limit)
            assert re.fullmatch(r'checksum (\S+) reference \1\n', check.stdout), check.stdout
            (_ws.resource(d/'checksum.log')).write_text(check.stdout)
            orders = re.findall(r'^T\(S1\).*$', (_ws.resource(d/'out.log')).read_text(), re.M)
            assert orders, 'Missing single-statement schedule'
            function = (_ws.resource(d/'out.c')).read_text().split('void conv_kernel',1)[1].split('int printf',1)[0]
            vector = re.search(r'lbv=(.*);\n\s*ubv=(.*);[\s\S]*?#pragma vector always\s*\n\s*(for \([^\n]+\))',function)
            assert vector, 'Missing marked vector loop and bounds'
            result = dict(TK=tk, tile_sizes=sizes, source_sha256=sha(_ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC/conv_nhwc_s2.c')),
                          input_sha256=sha(_ws.resource(d/'input.c')), output_sha256=sha(_ws.resource(d/'out.c')),
                          checksum=check.stdout.strip(), elementwise_check=True,
                          schedule=orders[-1], vector_loop=vector[3], vector_lower=vector[1],vector_upper=vector[2],
                          loop_headers=re.findall(r'for \([^\n]+\)',function),
                          command=command, bytes=(_ws.resource(d/'out.c')).stat().st_size)
            target = _ws.resource(_ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto')/f'tk{tk}')
            target.mkdir(exist_ok=True)
            for name in ('input.c','out.c','out.log','tile.sizes','command.txt','checksum.log'):
                shutil.copy2(_ws.resource(d/name), _ws.resource(target/name))
            (_ws.resource(target/'metadata.json')).write_text(json.dumps(result, indent=2)+'\n')
            results.append(result)
            print(f'TK={tk}: {result["checksum"]}; elementwise PASS; {result["bytes"]} bytes', flush=True)
    (_ws.resource(_workspace_root / 'conv/resnet18/layer4_0_conv1/fwd/NHWC/pluto/results.json')).write_text(json.dumps(results, indent=2)+'\n')


if __name__ == '__main__':
    main()
