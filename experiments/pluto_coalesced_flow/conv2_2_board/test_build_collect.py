#!/usr/bin/env python3
"""Local tests of the coalesced board builder and collector (no toolchain, no board).

    python3 experiments/pluto_coalesced_flow/conv2_2_board/test_build_collect.py

1. expected blob cache: the key changes with scalar.c, the harness, a harness header, a layer header, the aliases and
   the reference flags; make_expected rebuilds for a new key and reuses the blob for the same key.
2. layer table: every layer resolves its cells from the source tree and checks its dimensions.
3. Spike identity: two revisions with the same variant name and different hashes; the collector gives each board
   task only the verdict of its own revision.
"""
import importlib.util
import json
from pathlib import Path
import shutil
import sys
import tempfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[2]
LAYERS = ROOT / 'conv/pluto_coalesced_flow/minivggnet'


def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


build = load('coalesced_build', HERE / 'build.py')
collect = load('coalesced_collect', HERE / 'collect.py')
passed = []


def ok(text):
    passed.append(text)
    print('  ok ', text)


def copy_layer(layer, cells, work):
    src = work / layer
    for header in (LAYERS / layer).glob('*.h'):
        (src).mkdir(parents=True, exist_ok=True)
        shutil.copyfile(header, src / header.name)
    shutil.copytree(LAYERS / layer / 'harness', src / 'harness')
    for cell in cells:
        for name in ('scalar.c', 'simple.c', 'measurements.csv'):
            (src / cell).mkdir(parents=True, exist_ok=True)
            shutil.copyfile(LAYERS / layer / cell / name, src / cell / name)
        shutil.copytree(LAYERS / layer / cell / 'harness', src / cell / 'harness')
    return src


def test_expected_cache(work):
    build.tool_versions = lambda: {'clang': 'clang test', 'spike': 'spike test'}
    cell = 'dInput/NHWC'
    src = copy_layer('conv2_2', [cell, 'fwd/NHWC'], work)
    build.CELLS.clear(); build.CELLS.update(build.cell_table(*build.LAYERS['conv2_2']))
    base, _ = build.expected_key(src, cell)
    for name, path in (('scalar.c', src / cell / 'scalar.c'), ('harness/check.c', src / cell / 'harness/check.c'),
                       ('harness header', src / 'harness/check.h'), ('layer header', next(src.glob('*.h')))):
        text = path.read_text()
        path.write_text(text + '\n/* changed */\n')
        changed, _ = build.expected_key(src, cell)
        path.write_text(text)
        assert changed != base, name
        ok('expected key changes with %s' % name)
    saved = build.CELLS[cell]
    build.CELLS[cell] = (saved[0][:-1], saved[1])
    assert build.expected_key(src, cell)[0] != base
    build.CELLS[cell] = saved
    ok('expected key changes with the reference aliases (dInput/NHWC packing renames)')
    flags = build.flags
    build.flags = lambda spike: flags(spike) + ['-DEXTRA']
    assert build.expected_key(src, cell)[0] != base
    build.flags = flags
    ok('expected key changes with the reference compile flags')
    assert build.expected_key(src, cell)[0] == base
    ok('expected key is stable for unchanged inputs')

    runs = []
    size = build.CELLS[cell][1]

    def fake_objects(src_, cell_, kernel, mode, out, extra=()):
        return []

    def fake_link(objs, elf, spike, log):
        Path(elf).write_bytes(b'elf')

    def fake_run(cmd, log, timeout=1200):
        runs.append(cmd)
        Path(log).write_text('X ' + ('00' * size) + '\nDUMP DONE\n')

    build.objects, build.link, build.run = fake_objects, fake_link, fake_run
    out = work / 'out'
    first = build.make_expected(src, out, cell)
    again = build.make_expected(src, out, cell)
    assert first == again and len(runs) == 1
    ok('make_expected reuses the blob of the same key (1 Spike dump)')
    scalar = src / cell / 'scalar.c'
    scalar.write_text(scalar.read_text() + '\n/* new reference revision */\n')
    third = build.make_expected(src, out, cell)
    assert third != first and len(runs) == 2 and third.exists() and first.exists()
    meta = json.loads((third.parent / 'expected.json').read_text())
    assert meta['key'] == build.expected_key(src, cell)[0]
    ok('a changed scalar.c forces a new Spike dump into expected/%s/%s/' % (cell.replace('/', '__'), third.parent.name))
    harness = src / cell / 'harness/check.c'
    harness.write_text(harness.read_text() + '\n/* new harness revision */\n')
    fourth = build.make_expected(src, out, cell)
    assert fourth not in (first, third) and len(runs) == 3
    ok('a changed harness forces a new Spike dump')
    assert 'packing' in ' '.join(build.CELLS[cell][0]) or '-Dprepare_dinput_weights=reference_prepare_weights' in build.CELLS[cell][0]
    ok('dInput/NHWC keeps the packing renames: %s' % ' '.join(build.CELLS[cell][0][2:]))


def test_layers():
    for layer, (C, K, H) in sorted(build.LAYERS.items()):
        src = LAYERS / layer
        build.check_layer(src, layer)
        table = build.cell_table(C, K, H)
        cells = [c for c in table if (src / c / 'measurements.csv').exists()]
        assert len(cells) == (8 if layer == 'conv1_1' else 11), (layer, cells)
        try:
            build.check_layer(src, 'conv2_2' if layer != 'conv2_2' else 'conv1_2')
        except AssertionError:
            pass
        else:
            raise AssertionError('dimension check accepted the wrong layer for %s' % layer)
        ok('%s: %d cells from the source tree, dimensions checked, output bytes %s' % (
            layer, len(cells), sorted({table[c][1] for c in cells})))


def test_spike_identity():
    base = dict(cell='fwd/NHWC', variant='m1_up4_uw1_uv1_db', vlen=1024, layer='conv2_2', bad='0', check=True,
                harness_sha256='h' * 64, expected_sha256='e' * 64, expected_key='k' * 64)
    old = dict(base, source_sha256='a' * 64, source_bundle_sha256='A' * 64)
    new = dict(base, source_sha256='b' * 64, source_bundle_sha256='B' * 64, bad='3', check=False)
    with tempfile.TemporaryDirectory() as work:
        spike = Path(work)
        (spike / 'old.json').write_text(json.dumps([old]))
        (spike / 'new.json').write_text(json.dumps([new]))
        entries = collect.spike_entries(spike)
    task = dict(base, bitstream='L2_V1024')
    for name, extra, expected in (
            ('old revision', dict(source_sha256='a' * 64, source_bundle_sha256='A' * 64), ('PASS', 'same_revision')),
            ('new revision', dict(source_sha256='b' * 64, source_bundle_sha256='B' * 64), ('FAIL', 'same_revision')),
            ('unchecked revision', dict(source_sha256='c' * 64, source_bundle_sha256='C' * 64), ('', 'other_revision')),
            ('same source, other harness bundle', dict(source_sha256='a' * 64, source_bundle_sha256='Z' * 64),
             ('', 'other_revision')),
            ('same source, other expected key', dict(source_sha256='a' * 64, source_bundle_sha256='A' * 64,
                                                     expected_key='x' * 64), ('', 'other_revision'))):
        got = collect.spike_verdict(dict(task, **extra), 1024, entries)
        assert got == expected, (name, got)
        ok('collector, %s: spike=%r match=%s' % (name, got[0], got[1]))
    got = collect.spike_verdict(dict(task, source_sha256='a' * 64, source_bundle_sha256='A' * 64), 2048, entries)
    assert got == ('', 'none')
    ok('collector: no verdict for a VLEN that Spike did not check')
    row = dict(op='dInput', timing_scope='prepacked', packing_cycles=0)
    assert collect.timing_note(row)
    ok('collector: dInput prepacked runs with packing_cycles=0 get a timing note')


def main():
    with tempfile.TemporaryDirectory(prefix='coalesced-build-test-') as work:
        test_expected_cache(Path(work))
    test_layers()
    test_spike_identity()
    print('%d checks passed' % len(passed))


if __name__ == '__main__':
    sys.exit(main())
