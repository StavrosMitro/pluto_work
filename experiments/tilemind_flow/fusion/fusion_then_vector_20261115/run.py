#!/usr/bin/env python3
"""Compare separate fusion/vector-order passes on plain and tiled NHWC BN."""
from pathlib import Path
import argparse
import concurrent.futures
import importlib.util
import json
import re

ROOT = Path(__file__).resolve().parents[4]
HERE = Path(__file__).resolve().parent
spec = importlib.util.spec_from_file_location(
    'staged', HERE.parent / 'flat_staged_bn_20261115/run.py')
staged = importlib.util.module_from_spec(spec)
spec.loader.exec_module(staged)

COMMON = ['--pet', '--lastwriter', '--noparallel', '--nounrolljam', '--debug']
FUSION = COMMON + ['--maxfuse', '--notile', '--noprevector', '--nointratileopt']
VECTOR = COMMON + ['--identity', '--notile', '--prevector', '--intratileopt']
ENVELOPE = COMMON + ['--identity', '--tile', '--nodiamond-tile',
                     '--prevector', '--intratileopt']
SOURCES = {
    'plain': ROOT / 'conv/tilemind_flow/minivggnet/conv1_2/fwd_fused_conv_relu_bn/NHWC/'
                    'pluto_fusion_20261115/from_vector_relu/input.c',
    'tiled': HERE.parent / 'tiling_before_bn_20261115/post_bn/input.c',
}


def run(kind, stage):
    parent = HERE / kind
    if stage == 'fusion':
        src = SOURCES[kind]
        # Remove pragmas from the earlier forward+ReLU stage. No loop or
        # arithmetic changes are made to either incoming BN SCoP.
        code = re.sub(r'(?m)^[ \t]*#pragma (?:ivdep|vector always)[^\n]*$',
                      '', src.read_text())
        flags = FUSION
    else:
        src = parent / 'fusion/out.c'
        code = staged.wrap(src, 'forward_relu_bn')
        flags = VECTOR if stage == 'vector_notile' else ENVELOPE
    d = parent / stage
    d.mkdir(parents=True, exist_ok=True)
    (d / 'input.c').write_text(code)
    if stage == 'vector_envelope':
        (d / 'tile.sizes').write_text('1048576\n' * 64)
    (d / 'provenance.json').write_text(json.dumps(dict(
        incoming_source=str(src.relative_to(ROOT)),
        incoming_sha256=staged.sha(src),
        preparation=('remove old vector/ivdep pragmas only' if stage == 'fusion'
                     else 'alpha-rename generated iterators; wrap actual fused C in SCoP'),
        layer='conv1_2', layout='NHWC', batch=32,
        envelope=('1048576: activates tiled optimizer; not a TileMind cache tile'
                  if stage == 'vector_envelope' else None)), indent=2) + '\n')
    result = staged.invoke(d, flags)
    if stage == 'vector_envelope':
        result = audit_envelope(d)
    return result


def audit_envelope(d):
    code = (d / 'out.c').read_text()
    body = code[code.index('{', code.index('void forward_')):]
    assert '1048576' not in body and 'floord(' not in body and 'ceild(' not in body
    if d.parent.name == 'tiled':
        assert 't10=16*t6;t10<=16*t6+15' in body
        assert 't12=8*t8;t12<=8*t8+7' in body
    result = staged.vector.audit(code, 'NHWC')
    # This experiment requires contiguous or invariant accesses in every
    # pragma loop, not merely a count of emitted pragmas.
    assert all(access['unit_stride'] or access['invariant']
               for loop in result['loops'] if loop['vector_pragma']
               for access in loop['accesses'])
    result.update(source_sha256=staged.sha(d / 'out.c'),
                  no_active_envelope_tile_arithmetic=True,
                  original_cache_tiles_preserved=(d.parent.name == 'tiled'),
                  numeric_validation='see results/tilemind_flow/fusion/fusion_then_vector_20261115/CHECKS.json')
    (d / 'ACCESS_AUDIT.json').write_text(json.dumps(result, indent=2) + '\n')
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('stage', choices=['fusion', 'vector_notile', 'vector_envelope', 'audit'])
    a = p.parse_args()
    if a.stage == 'audit':
        for kind in SOURCES:
            audit_envelope(HERE / kind / 'vector_envelope')
        return
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as pool:
        list(pool.map(lambda kind: run(kind, a.stage), SOURCES))


if __name__ == '__main__':
    main()
