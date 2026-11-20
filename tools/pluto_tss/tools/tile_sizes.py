#!/usr/bin/env python3
"""Automatic tile.sizes for STOCK Pluto, from the v3 model.

    tile_sizes.py input.c [Pluto flags ...] [-o tile.sizes] [--allow-no-fit]

Exit codes: 0 every band FIT; 2 some band NO_FIT (no tile of the searched
family passes the model; tile.sizes is written only with --allow-no-fit, and
then holds the fallback tile, which does NOT pass); 3 the model could not be
evaluated (NOT_EVALUATED); 1 Pluto failed otherwise.

Runs tss/bin/polycc (v3) on a copy of input.c in a temporary directory,
with --tile --determine-tile-size added if missing, under a 2 GiB address
space limit. Prints the v3 report and the sizes of the loop dimensions of each
band. With -o, writes them in tile.sizes format (one band only: stock Pluto
re-reads tile.sizes from the start for every band).

The cache parameters are --cache-size (default here 2097152) and the
PLUTO_TSS_LINE / PLUTO_TSS_WAYS / PLUTO_TSS_RESERVE / PLUTO_TSS_VLMAX
environment variables (defaults 64, 8, 1, 0 = 512). On the L4 (AXI128)
bitstreams the LLC line is 128 B: PLUTO_TSS_LINE=128.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/pluto_tss/tools'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import re, resource, shutil, sys, tempfile; from workspace_paths import subprocess
from pathlib import Path

V3 = _ws.resource(_workspace_root / 'artifacts/tss/bin/polycc')


def limit():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def main():
    args = sys.argv[1:]
    out = None
    allow_no_fit = '--allow-no-fit' in args
    args = [a for a in args if a != '--allow-no-fit']
    if '-o' in args:
        i = args.index('-o')
        out = _ws.resource(Path(args[i + 1]))
        del args[i:i + 2]
    if not args:
        sys.exit(__doc__)
    src = _ws.resource(_ws.resource(Path(args[0])).resolve())
    flags = args[1:]
    for f in ['--tile', '--determine-tile-size', '--nounrolljam']:
        if f not in flags:
            flags.append(f)
    if not any(f.startswith('--cache-size') for f in flags):
        flags.append('--cache-size=2097152')
    with tempfile.TemporaryDirectory(prefix='tss_') as tmp:
        shutil.copy(src, _ws.resource(Path(tmp)) / src.name)
        r = subprocess.run([str(V3), src.name, *flags, '-o', 'out.c'], cwd=tmp,
                           capture_output=True, text=True, timeout=900, preexec_fn=limit)
    log = r.stdout + r.stderr
    for line in log.splitlines():
        if line.startswith('[tss-v3]'):
            print(line)
    if r.returncode == 3 or 'status=NOT_EVALUATED' in log:
        print('RESULT: NOT_EVALUATED (the model could not be evaluated); no tile.sizes written')
        sys.exit(3)
    if r.returncode:
        sys.exit(log[-3000:] + f'\nv3 Pluto failed (rc={r.returncode})')
    bands = []
    for block in re.split(r'^(?=\[tss-v3\] band )', log, flags=re.M)[1:]:
        kinds = re.findall(r'^\[tss-v3\]   d\d+: (loop|scalar) ', block, re.M)
        st = re.search(r'^\[tss-v3\] status=(\w+) sizes=([\d,]+)', block, re.M)
        sizes = [int(x) for x, k in zip(st[2].split(','), kinds) if k == 'loop']
        bands.append((st[1], sizes))
    for b, (status, sizes) in enumerate(bands):
        note = '' if status == 'FIT' else '   <-- fallback, does NOT pass the model'
        print(f'band {b}: {status}  tile.sizes = {" ".join(map(str, sizes))}{note}')
    no_fit = any(status != 'FIT' for status, _ in bands)
    print('RESULT:', 'NO_FIT in some band' if no_fit else 'FIT in every band')
    if out:
        if len(bands) != 1:
            sys.exit(f'{len(bands)} bands: stock tile.sizes cannot hold different sizes per band; '
                     'use tss/bin/polycc directly')
        if no_fit and not allow_no_fit:
            print(f'{out} NOT written (use --allow-no-fit to write the fallback tile)')
            sys.exit(2)
        out.write_text('\n'.join(map(str, bands[0][1])) + '\n')
        print(f'wrote {out}')
    sys.exit(2 if no_fit else 0)


if __name__ == '__main__':
    main()
