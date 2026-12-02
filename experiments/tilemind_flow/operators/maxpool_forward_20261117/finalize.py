#!/usr/bin/env python3
"""Export formatted copies of validated stock-Pluto scalar C, with provenance."""
import hashlib
import json
from pathlib import Path
import subprocess

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
FORMAT = Path.home() / 'ara/install/riscv-llvm/bin/clang-format'


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def main():
    checks = json.loads((HERE / 'CHECKS.json').read_text())
    assert checks['passed'] == checks['total'] == 18
    for check in checks['checks']:
        assert digest(ROOT / check['source']) == check['source_sha256']
    for row in json.loads((HERE / 'CASES.json').read_text()):
        source = ROOT / row['source']
        folder = source.parent.parent / 'pluto'
        folder.mkdir(exist_ok=True)
        flow = ROOT / row['flow']
        assert digest(ROOT / row['scalar_reference']) == row['reference_sha256']
        result = json.loads((flow / 'result.json').read_text())
        probe = json.loads((flow / 'probe/probe.json').read_text())
        exports = {}
        for name, raw in [('reordered.c', flow / 'probe/scheduled.c'),
                          ('tiled.c', flow / 'pluto/out.c')]:
            formatted = subprocess.run([str(FORMAT), '--style={BasedOnStyle: LLVM, IndentWidth: 4, ColumnLimit: 100}',
                                        str(raw)], check=True, capture_output=True, text=True).stdout
            target = folder / name
            if target.exists() and target.read_text() != formatted:
                raise RuntimeError('Refusing to overwrite edited export: ' + str(target))
            target.write_text(formatted)
            exports[name] = dict(source=str(raw.relative_to(ROOT)), source_sha256=digest(raw),
                                 formatted_sha256=digest(target))
        row.update(cache_budget_bytes=2097152, cache_levels=1, scalar_l1_tiling=False,
                   band_original_axes=result['band_original_axes'], tiles=result['tiles'],
                   tile_footprint_bytes=result['footprint_bytes'],
                   vector_axis=probe['vector_axis'], vector_axis_origin='Pluto pragma',
                   outputs='Maximum value and local 2x2 int32 argmax',
                   selection_order=[0, 1, 2, 3], strict_comparison=True,
                   validation='PASS: 8 datasets, bitwise values and exact indices',
                   formatter=str(FORMAT), exports=exports)
        (folder / 'provenance.json').write_text(json.dumps(row, indent=2) + '\n')
        (folder / 'README.md').write_text(
            '# ' + row['layer'] + ' ' + row['layout'] + ' forward, batch32\n\n'
            '[Συλλογή](../README.md) · [Αρχικό scalar](../scalar/scalar.c) · '
            '[Είσοδος Pluto](../scalar/pluto_input.c) · [Reordered](reordered.c) · [Tiled](tiled.c) · '
            '[Provenance](provenance.json)\n\n'
            'LLC μόνο: tiles `' + str(result['tiles']) + '` στη σειρά `' +
            ','.join(result['band_original_axes']) + '`, footprint ' +
            str(result['footprint_bytes']) + '/2097152 bytes. Vector axis: `' +
            probe['vector_axis'] + '` (Pluto pragma).\n\n'
            'Native PASS σε 8 datasets, bitwise τιμές και ακριβή indices. '
            'Δεν έχει γίνει RVV vectorization ή FPGA εκτέλεση αυτής της συλλογής.\n')
        print(row['layer'], row['layout'], 'EXPORTED')


if __name__ == '__main__':
    main()
