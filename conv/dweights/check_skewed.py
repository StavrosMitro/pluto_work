#!/usr/bin/env python3
"""Two additional native samples for the skewed schedule class found by Pluto."""
import json
import os
import re
from pathlib import Path
import prepare as base


def main():
    os.environ['UBSAN_OPTIONS'] = 'halt_on_error=1:print_stacktrace=1'
    rows = []
    for layout, layer, batch in [('nchw', 'conv2_2', 16), ('nhwc', 'conv1_2', 64)]:
        directory = base.OUT / 'free' / f'{layout}_{layer}_n{batch}'
        metadata = json.loads((directory / 'metadata.json').read_text())
        if not metadata['generated'] or not re.search(r'\d+n\+h', metadata['pre_tile_schedule']):
            raise RuntimeError('Expected an existing skewed batch/row schedule')
        output = base.HERE / 'checks_v2' / metadata['name']
        output.mkdir(parents=True, exist_ok=True)
        shape = metadata['shape']
        defs = [f'-D{k}={v}' for k, v in dict(**shape, LAYOUT=base.LAYOUTS[layout]).items()]
        command = ['gcc', '-O2', '-std=c99', '-fno-fast-math', '-ffp-contract=off',
                   '-fsanitize=undefined,bounds', '-Wno-unknown-pragmas', *defs,
                   '-I' + str(base.HERE), str(directory / 'out.c'),
                   str(base.HERE / 'check.c'), '-o', str(output / 'check')]
        base.event(metadata['name'], 'ADDITIONAL_SKEW_CHECK_START')
        base.operation(command, output, output / 'compile.log', 120)
        base.operation([str(output / 'check')], output, output / 'check.log', 120)
        m = re.search(r'^RESULT PASS checked=(\d+) mismatches=0 checksum=(-?\d+) '
                      r'valid_contributions=(\d+) dense_macs=(\d+) stream_macs=(\d+) datasets=1$',
                      (output / 'check.log').read_text(), re.M)
        if not m:
            raise RuntimeError(f'Failed reference output: {output}')
        checked, checksum, valid, dense, stream = map(int, m.groups())
        c, k, p, q = (shape[x] for x in ('C', 'K', 'P', 'Q'))
        assert checked == k*c*9
        assert valid == batch*c*k*(3*p-2)*(3*q-2)
        assert dense == stream == batch*c*k*p*q*9
        row = dict(name=metadata['name'], result='PASS', shape=shape, layout=layout,
                   checked_elements=checked, checksum=checksum, datasets=1,
                   compile_command=command, schedule=metadata['pre_tile_schedule'],
                   sources={str(f): base.sha(f) for f in
                            [directory / 'out.c', directory / 'metadata.json',
                             base.HERE / 'check.c', base.HERE / 'dweights.h',
                             Path(__file__).resolve()]},
                   gcc_version=metadata['tools']['gcc_version'])
        (output / 'metadata.json').write_text(json.dumps(row, indent=2) + '\n')
        rows.append(row)
        base.event(metadata['name'], 'ADDITIONAL_SKEW_CHECK_PASS', checked_elements=checked)
    (base.HERE / 'checks_v2/summary.json').write_text(json.dumps(
        dict(result='PASS', checks=2, datasets_per_case=1, fpga_run=False,
             rvv_generated=False, results=rows), indent=2) + '\n')


if __name__ == '__main__':
    main()
