#!/usr/bin/env python3
"""Stock Pluto owns tiling: one statement, tile.sizes, no unroll-and-jam.

One Pluto or GCC process at a time, 2 GiB address-space limit. Scratch runs
are copied to pluto/tk{128,64,32,512} only after checksum/elementwise checks.
"""
import hashlib
import json
from pathlib import Path
import re
import resource
import shutil
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
PLUTO = Path.home()/'pluto/polycc'
FLAGS = ['--pet', '--noparallel', '--identity', '--nounrolljam', '--debug']
TILES = (128, 64, 32, 512)


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2*1024**3, 2*1024**3))


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def main():
    results = []
    (HERE/'pluto').mkdir(exist_ok=True)
    for tk in TILES:
        with tempfile.TemporaryDirectory(prefix='nhwc_s2_tiles_') as tmp:
            d = Path(tmp)
            sizes = [tk, 1, 1, 3, 3, 256]
            (d/'tile.sizes').write_text('\n'.join(map(str, sizes))+'\n')
            subprocess.run(['gcc','-E','-P',str(HERE/'conv_nhwc_s2.c'),'-o','input.c'],
                           cwd=d, check=True, timeout=60, preexec_fn=limit)
            command = [str(PLUTO), 'input.c', *FLAGS, '-o', 'out.c']
            (d/'command.txt').write_text(' '.join(command)+'\n')
            with (d/'out.log').open('w') as log:
                subprocess.run(command, cwd=d, check=True, timeout=180,
                               stdout=log, stderr=subprocess.STDOUT, preexec_fn=limit)
            assert (d/'out.c').stat().st_size < 100000, 'Unexpected code growth: refuse compilation'
            subprocess.run(['gcc','-O1','-ffp-contract=off','out.c','-o','check'], cwd=d,
                           check=True, timeout=60, preexec_fn=limit)
            check = subprocess.run([str(d/'check')], cwd=d, capture_output=True, text=True,
                                   check=True, timeout=120, preexec_fn=limit)
            assert re.fullmatch(r'checksum (\S+) reference \1\n', check.stdout), check.stdout
            (d/'checksum.log').write_text(check.stdout)
            orders = re.findall(r'^T\(S1\).*$', (d/'out.log').read_text(), re.M)
            assert orders, 'Missing single-statement schedule'
            function = (d/'out.c').read_text().split('void conv_kernel',1)[1].split('int printf',1)[0]
            vector = re.search(r'lbv=(.*);\n\s*ubv=(.*);[\s\S]*?#pragma vector always\s*\n\s*(for \([^\n]+\))',function)
            assert vector, 'Missing marked vector loop and bounds'
            result = dict(TK=tk, tile_sizes=sizes, source_sha256=sha(HERE/'conv_nhwc_s2.c'),
                          input_sha256=sha(d/'input.c'), output_sha256=sha(d/'out.c'),
                          checksum=check.stdout.strip(), elementwise_check=True,
                          schedule=orders[-1], vector_loop=vector[3], vector_lower=vector[1],vector_upper=vector[2],
                          loop_headers=re.findall(r'for \([^\n]+\)',function),
                          command=command, bytes=(d/'out.c').stat().st_size)
            target = HERE/'pluto'/f'tk{tk}'
            target.mkdir(exist_ok=True)
            for name in ('input.c','out.c','out.log','tile.sizes','command.txt','checksum.log'):
                shutil.copy2(d/name, target/name)
            (target/'metadata.json').write_text(json.dumps(result, indent=2)+'\n')
            results.append(result)
            print(f'TK={tk}: {result["checksum"]}; elementwise PASS; {result["bytes"]} bytes', flush=True)
    (HERE/'pluto/results.json').write_text(json.dumps(results, indent=2)+'\n')


if __name__ == '__main__':
    main()
