#!/usr/bin/env python3
"""Batch32 2x2/stride2 pooling: real scalar C -> LLC-only TileMind/Pluto.

No RVV or host-model generation. The original per-image functions remain the
reference. This input uses output/indices as per-point state to avoid unsupported
data-dependent if statements and PET's dropped loop-local scalar definitions.
"""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
DEST = ROOT / 'operators/tilemind_flow/minivggnet'
LAYOUTS = ('NCHW', 'NCHW_to_NHWC', 'NHWC')
SHAPES = (('pool1', 32, 32), ('pool2', 64, 16))
PYTHON = str(Path.home() / '.venvs/tilemind/bin/python')


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def specialized(layer, channels, height, layout):
    width = height
    oh = height // 2
    ow = width // 2
    ni = 32 * channels * height * width
    no = 32 * channels * oh * ow
    function = f'mp_{layer}_{layout.lower()}_batch32'
    axes = ('c', 'out_y', 'out_x') if layout == 'NCHW' else ('out_y', 'out_x', 'c')
    extents = dict(n=32, c=channels, out_y=oh, out_x=ow)
    if layout == 'NCHW':
        dst = f'n * {channels * oh * ow} + c * {oh * ow} + out_y * {ow} + out_x'
    else:
        dst = f'n * {channels * oh * ow} + (out_y * {ow} + out_x) * {channels} + c'
    values = []
    for ry, rx in ((0, 0), (0, 1), (1, 0), (1, 1)):
        if layout == 'NHWC':
            pos = (f'n * {channels * height * width} + '
                   f'((2 * out_y + {ry}) * {width} + (2 * out_x + {rx})) * {channels} + c')
        else:
            pos = (f'n * {channels * height * width} + c * {height * width} + '
                   f'(2 * out_y + {ry}) * {width} + (2 * out_x + {rx})')
        values.append('input[' + pos + ']')
    out = 'output[' + dst + ']'
    idx = 'indices[' + dst + ']'
    lines = [
        '/* Specialized scalar input for stock Pluto; batch32, 2x2, stride2.',
        ' * Same strict > and first-maximum rule as the supplied scalar.c.',
        ' * Per-point state lives in the output slots so PET retains all statements.',
        ' * This is executable scalar C, not a host model or RVV generator output. */',
        f'void {function}(',
        f'    const float input[restrict {ni}],',
        f'    float output[restrict {no}],',
        f'    int indices[restrict {no}])',
        '{', '    int n, c, out_y, out_x;', '', '#pragma scop']
    for depth, axis in enumerate(('n', *axes)):
        lines.append('    ' * (depth + 1) + f'for ({axis} = 0; {axis} < {extents[axis]}; {axis}++) {{')
    indent = '    ' * 5
    lines += [indent + out + ' = ' + values[0] + ';', indent + idx + ' = 0;']
    for k in (1, 2, 3):
        condition = f'({values[k]} > {out})'
        lines += ['', indent + f'/* Position {k}: update the index before changing the maximum. */',
                  indent + idx + ' =', indent + '    ' + condition + f' ? {k} : ' + idx + ';',
                  indent + out + ' =', indent + '    ' + condition + ' ? ' + values[k] + ' : ' + out + ';']
    for depth in reversed(range(4)):
        lines.append('    ' * (depth + 1) + '}')
    lines += ['#pragma endscop', '}', '']
    return '\n'.join(lines), function, extents, ni, no


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--prepare-only', action='store_true')
    args = parser.parse_args()
    rows = []
    for layer, channels, height in SHAPES:
        for layout in LAYOUTS:
            folder = DEST / layer / 'fwd' / layout / 'scalar'
            folder.mkdir(parents=True, exist_ok=True)
            text, function, extents, ni, no = specialized(layer, channels, height, layout)
            source = folder / 'pluto_input.c'
            if source.exists() and source.read_text() != text:
                raise RuntimeError('Refusing to overwrite edited source: ' + str(source))
            source.write_text(text)
            row = dict(layer=layer, layout=layout, channels=channels, height=height,
                       batch=32, function=function, extents=extents,
                       input_elements=ni, output_elements=no, indices_elements=no,
                       whole_batch_bytes=4 * (ni + 2 * no),
                       scalar_reference=str((folder / 'scalar.c').relative_to(ROOT)),
                       reference_sha256=digest(folder / 'scalar.c'),
                       source=str(source.relative_to(ROOT)), source_sha256=digest(source),
                       flow=str((HERE / layer / layout / 'flow').relative_to(ROOT)),
                       rvv_generated=False, fpga_executed=False)
            rows.append(row)
    (HERE / 'CASES.json').write_text(json.dumps(rows, indent=2) + '\n')
    if args.prepare_only:
        return
    for row in rows:
        folder = ROOT / row['flow']
        folder.parent.mkdir(parents=True, exist_ok=True)
        command = [PYTHON, '-B', str(ROOT / 'tools/tilemind/flow.py'),
                   '--input', str(ROOT / row['source']), '--function', row['function'],
                   '--out-dir', str(folder), '--cache-bytes', '2097152',
                   '--vector-policy', 'none', '--timeout', '45']
        with (folder.parent / 'flow.log').open('w') as log:
            result = subprocess.run(command, cwd=ROOT, stdout=log, stderr=subprocess.STDOUT,
                                    timeout=240)
        print(row['layer'], row['layout'], result.returncode, flush=True)
        if result.returncode:
            print((folder.parent / 'flow.log').read_text()[-2000:], flush=True)
    return 0


if __name__ == '__main__':
    sys.exit(main())
