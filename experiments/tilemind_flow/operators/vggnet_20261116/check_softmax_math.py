#!/usr/bin/env python3
"""Check the new generic backward against an independent dense Jacobian."""
import json
import math
import struct
import suite as s


def main():
    row = next(r for r in json.loads((s.HERE / 'cases.json').read_text())
               if r['family'] == 'softmax' and r['mode'] == 'backward')
    base = s.HERE / 'validation' / row['identity'] / 'tiled'
    data = (base / 'inputs.bin').read_bytes()
    outputs = (base / 'expected.bin').read_bytes()
    offset = 0; output_offset = 0; worst = 0.; batches = 0
    for dataset in range(3):
        values = {}
        for name, (typ, shape) in row['arrays'].items():
            count = math.prod(shape)
            values[name] = struct.unpack_from('<' + ('f' if typ == 'float' else 'i') * count, data, offset)
            offset += 4 * count
        dx = struct.unpack_from('<3200f', outputs, output_offset)
        output_offset += (3200 + 32) * 4  # DX and dot from the ordered FP32 checker
        for n in range(32):
            y = values['Y'][n * 100:(n + 1) * 100]
            dy = values['DY'][n * 100:(n + 1) * 100]
            for j in range(100):
                expected = sum(dy[i] * y[i] * ((1. if i == j else 0.) - y[j]) for i in range(100))
                error = abs(dx[n * 100 + j] - expected)
                worst = max(worst, error)
                assert error <= 1.e-6, (dataset, n, j, error)
            batches += 1
    report = dict(status='PASS', datasets=3, rows=batches, units=100, max_abs_error=worst,
                  tolerance=1.e-6, oracle='Explicit dense float64 Jacobian, independent of the factored candidate expression')
    s.write(s.RESULTS / 'SOFTMAX_JACOBIAN.json', report)
    print(json.dumps(report))


if __name__ == '__main__': main()
