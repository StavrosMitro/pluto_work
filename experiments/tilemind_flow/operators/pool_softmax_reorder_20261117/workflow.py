#!/usr/bin/env python3
"""Normal layer flow: full-extent reorder/SIMD probe, then cache tiling.

Pooling and Softmax only. Keep the accepted per-shape BN collection intact.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import copy
import hashlib
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
PREVIOUS = ROOT / 'experiments/tilemind_flow/operators/vggnet_20261116'
sys.path.insert(0, str(PREVIOUS))
import suite as legacy
DEST = ROOT / 'operators/tilemind_flow/minivggnet/pool_softmax_reordered_20261117'
RESULTS = ROOT / 'results/tilemind_flow/operators/pool_softmax_reorder_20261117'
PYTHON = str(Path.home() / '.venvs/tilemind/bin/python')


def parse_tree(text):
    # The legacy scalar parser deliberately drops all pragmas. This workflow
    # must retain the actual SIMD/private-reduction markers through composition.
    from pycparser import c_parser
    text = re.sub(r'/\*.*?\*/|//[^\n]*', '', text, flags=re.S)
    lines = []
    for line in text.splitlines():
        if line.lstrip().startswith('#') and not re.match(r'\s*#pragma\s+(vector always|ivdep|tilemind reduction)\b', line): continue
        lines.append(line)
    return c_parser.CParser().parse('\n'.join(lines))


def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def write(p, data):
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(json.dumps(data, indent=2) + '\n')


def declarations(row, names=None, extern=False):
    return '\n'.join(('extern ' if extern else '') + typ + ' ' + name + ''.join(f'[{x}]' for x in dims) + ';'
        for name, (typ, dims) in row['arrays'].items() if names is None or name in names)


def compose(row, phase_files):
    blocks = []
    for path in phase_files:
        tree = parse_tree(path.read_text())
        fn = legacy.oldrun.function(tree)
        if row['family'] == 'softmax':
            # Reassemble the independent phase analyses under the original
            # shared sample loop. Every phase's batch extent must remain whole.
            ca = legacy.oldrun.c_ast
            def replace_ids(n, old):
                if isinstance(n, ca.ID) and n.name == old: n.name = 'operator_batch'
                for _, child in n.children(): replace_ids(child, old)
            removed = []
            def visit(n):
                if isinstance(n, ca.For):
                    var = legacy.oldrun.iterator(n)
                    lo = n.init.decls[0].init if isinstance(n.init, ca.DeclList) else n.init.rvalue
                    start = legacy.oldrun.GEN.visit(lo)
                    stop = legacy.oldrun.GEN.visit(n.cond.right)
                    accesses = []
                    class Arrays(ca.NodeVisitor):
                        def visit_ArrayRef(self, ref):
                            indexes=[];base=ref
                            while isinstance(base,ca.ArrayRef):indexes.insert(0,base.subscript);base=base.name
                            if isinstance(base,ca.ID) and base.name in row['arrays']:
                                if len(indexes)==len(row['arrays'][base.name][1]):accesses.append(indexes)
                            self.generic_visit(ref)
                    Arrays().visit(n.stmt)
                    batch = any(legacy.oldrun.GEN.visit(dd[0]) == var for dd in accesses)
                    if batch and start == '0' and (stop == '31' and n.cond.op == '<=' or stop == '32' and n.cond.op == '<'):
                        body = n.stmt; replace_ids(body, var); removed.append(var)
                        return visit(body)
                    n.stmt=visit(n.stmt)
                elif isinstance(n,ca.Compound):n.block_items=[visit(c) for c in n.block_items or []]
                return n
            fn.body=visit(fn.body)
            assert removed, ('No complete sample loop to reassemble', path)
            if 'tiling' in path.parts and any(x in path.parts for x in ('maximum', 'sum', 'dot')):
                # The final Pluto C does not print our private reduction marker.
                # Restore that distinct marker only for a proved invariant
                # reduction destination. Never synthesize "vector always".
                marked = []
                def mark(n):
                    if isinstance(n,ca.For):
                        child_loops=[]
                        class Loops(ca.NodeVisitor):
                            def visit_For(self,x): child_loops.append(x);self.generic_visit(x)
                        Loops().visit(n.stmt)
                        if not child_loops:
                            var=legacy.oldrun.iterator(n)
                            updates=[]
                            class Updates(ca.NodeVisitor):
                                def visit_Assignment(self,x): updates.append(x)
                            Updates().visit(n.stmt)
                            if updates and all(var not in legacy.oldrun.names(x.lvalue) for x in updates):
                                marked.append(var)
                                return ca.Compound([ca.Pragma('tilemind reduction'),n])
                        n.stmt=mark(n.stmt)
                    elif isinstance(n,ca.Compound):n.block_items=[mark(x) for x in n.block_items or []]
                    return n
                fn.body=mark(fn.body)
                assert len(marked)==1, ('Expected exactly one retained ordered reduction',path,marked)
        blocks.append(legacy.oldrun.GEN.visit(fn.body))
    body = '\n'.join(blocks)
    if row['family'] == 'softmax': body = 'for(int operator_batch=0;operator_batch<32;operator_batch++){\n' + body + '\n}'
    return '''#include <math.h>
#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
''' + declarations(row) + '\nvoid kernel(void){\n' + body + '\n}\n'


def phase_inputs(row):
    if row['family'] == 'maxpool':
        return [('pool', '', row['body'])]
    if row['mode'] == 'forward':
        return [
            ('maximum', 'for(int n=0;n<32;n++)maximum[n]=I[n][0];',
             'for(int n=0;n<32;n++)for(int j=0;j<99;j++)maximum[n]=I[n][j+1]>maximum[n]?I[n][j+1]:maximum[n];'),
            ('exp', '', 'for(int n=0;n<32;n++)for(int i=0;i<100;i++)E[n][i]=expf(I[n][i]-maximum[n]);'),
            ('sum', 'for(int n=0;n<32;n++)total[n]=0.0f;',
             'for(int n=0;n<32;n++)for(int i=0;i<100;i++)total[n]+=E[n][i];'),
            ('normalize', '', 'for(int n=0;n<32;n++)for(int i=0;i<100;i++)Y[n][i]=E[n][i]/total[n];')]
    if row['mode'] == 'backward':
        return [
            ('dot', 'for(int n=0;n<32;n++)dot[n]=0.0f;',
             'for(int n=0;n<32;n++)for(int i=0;i<100;i++)dot[n]+=DY[n][i]*Y[n][i];'),
            ('gradient', '', 'for(int n=0;n<32;n++)for(int i=0;i<100;i++)DX[n][i]=Y[n][i]*(DY[n][i]-dot[n]);')]
    return [('gradient', '', row['body'])]


def prepare():
    before = json.loads((PREVIOUS / 'cases.json').read_text())
    # An exact baseline archive makes the new schedule's effects reviewable.
    write(HERE / 'BN_UNCHANGED.json', {str((ROOT / r['directory'] / f).relative_to(ROOT)):
        sha(ROOT / r['directory'] / f) for r in before if r['family'] == 'batchnorm'
        for f in ['scalar.c', 'fused.c', 'tiled.c', 'simple.c', 'host_model.c', 'provenance.json']})
    rows = []
    for source in before:
        if source['family'] == 'batchnorm': continue
        row = {k: copy.deepcopy(source[k]) for k in ['layer', 'family', 'channels', 'height', 'layout',
               'mode', 'arrays', 'body', 'observed', 'identity', 'approximate_exp']}
        folder = DEST / row['layer'] / row['layout'] / row['mode']
        folder.mkdir(parents=True, exist_ok=True)
        row['directory'] = str(folder.relative_to(ROOT))
        row['previous_directory'] = source['directory']
        shutil.copyfile(ROOT / source['directory'] / 'scalar.c', folder / 'original.c')
        row['original_sha256'] = sha(folder / 'original.c')
        row['phases'] = []
        for name, init, body in phase_inputs(row):
            target = folder / 'phases' / name
            target.mkdir(parents=True, exist_ok=True)
            names = {a for a in row['arrays'] if __import__('re').search(r'\b' + a + r'\s*\[', init + body)}
            text = '#include <math.h>\n' + declarations(row, names) + '\nvoid kernel(void){\n' + init
            text += '\n#pragma scop\n' + body + '\n#pragma endscop\n}\n'
            (target / 'input.c').write_text(text)
            row['phases'].append(dict(name=name, directory=str(target.relative_to(ROOT)),
                input_sha256=sha(target / 'input.c')))
        # This baseline differs only in phase boundaries/max index renaming.
        (folder / 'scalar.c').write_text(compose(row, [ROOT / p['directory'] / 'input.c' for p in row['phases']]))
        row['scalar_sha256'] = sha(folder / 'scalar.c')
        write(folder / 'provenance.json', row)
        rows.append(row)
    write(HERE / 'cases.json', rows)
    print('Prepared', len(rows), 'cases and', sum(len(r['phases']) for r in rows), 'phase inputs', flush=True)


def whole_softmax():
    """Inspect Pluto's whole-function output before any phase adapter decision."""
    rows = json.loads((HERE / 'cases.json').read_text())
    reports = []
    for row in rows:
        if row['family'] != 'softmax': continue
        folder = ROOT / row['directory'] / 'whole_function_probe'
        folder.mkdir(exist_ok=True)
        text = (ROOT / row['directory'] / 'original.c').read_text()
        text = text.replace('void kernel(void){', 'void kernel(void){\n#pragma scop')
        text = text.rsplit('}', 1)[0] + '\n#pragma endscop\n}\n'
        (folder / 'input.c').write_text(text)
        # Whole-function diagnostic: full envelopes, not cache-selected tiles.
        (folder / 'tile.sizes').write_text('1000000\n' * 16)
        command = ['/home/stavros/pluto/polycc', 'input.c', '--pet', '--tile', '--identity',
            '--intratileopt', '--prevector', '--noparallel', '--nodiamond-tile', '--nounrolljam', '--debug', '-o', 'out.c']
        result = subprocess.run(command, cwd=folder, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=120)
        (folder / 'pluto.log').write_text(result.stdout)
        output = (folder / 'out.c').read_text() if (folder / 'out.c').exists() else ''
        report = dict(identity=row['identity'], command=command, exit_code=result.returncode,
            pragma_count=output.count('#pragma vector always'), directory=str(folder.relative_to(ROOT)),
            diagnostic_only=True, cache_tiling=False)
        write(folder / 'COMMAND.json', report); reports.append(report)
        print('Whole Softmax', row['mode'], result.returncode, report['pragma_count'], 'pragmas', flush=True)
    write(RESULTS / 'WHOLE_SOFTMAX.json', reports)


def probe_one(phase):
    folder = ROOT / phase['directory']
    output = folder / 'probe_v2'
    reduction_axis = {'maximum': 'j', 'sum': 'i', 'dot': 'i'}.get(phase['name'])
    automatic = None
    if reduction_axis:
        # First inspect the automatic full-extent reordering without claiming
        # that an ordered reduction is a Pluto parallel SIMD loop.
        automatic = folder / 'automatic_reduction_probe'
        automatic.mkdir(exist_ok=True)
        if not (automatic / 'out.c').exists():
            shutil.copyfile(folder / 'input.c', automatic / 'input.c')
            # The two original band extents are n32 and i100/j99.
            (automatic / 'tile.sizes').write_text('32\n' + ('99\n' if reduction_axis == 'j' else '100\n'))
            command = ['/home/stavros/pluto/polycc', 'input.c', '--pet', '--tile', '--identity', '--intratileopt',
                       '--prevector', '--noparallel', '--nodiamond-tile', '--nounrolljam', '--debug', '-o', 'out.c']
            result = subprocess.run(command, cwd=automatic, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, timeout=120)
            (automatic / 'pluto.log').write_text(result.stdout)
            (automatic / 'pluto.stderr.log').write_text(result.stderr)
            write(automatic / 'COMMAND.json', command)
            assert result.returncode == 0, result.stderr
        raw = (automatic / 'out.c').read_text()
        assert '#pragma vector always' not in raw, 'Automatic reduction SIMD appeared; inspect before explicit lowering'
        history = re.findall(r'^T\(S1\): \((.*)\)$', (automatic / 'pluto.log').read_text(), re.M)
        assert history
        coordinates = [x.strip() for x in history[-1].split(',')]
        order = [x for x in coordinates if x in ('n', reduction_axis)]
        assert order == ['n', reduction_axis], ('Automatic reduction order changed', coordinates)
        phase.update(automatic_vector_pragma=False, automatic_original_axis_order=order,
                     automatic_probe_directory=str(automatic.relative_to(ROOT)),
                     vector_axis_kind='custom_ordered_reduction')
    if not (output / 'probe.json').exists():
        command = [PYTHON, '-B', str(ROOT / 'tools/tilemind/probe.py'), '--input', str(folder / 'input.c'),
                   '--function', 'kernel', '--out-dir', str(output), '--timeout', '120']
        if reduction_axis: command += ['--reduction-axis', reduction_axis]
        result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=600)
        (folder / 'probe.log').write_text(result.stdout)
        if result.returncode:
            print(phase['directory'], 'PROBE FAIL', result.stdout[-1500:], flush=True)
            return dict(phase, probe='FAIL', error=result.stdout[-1500:])
    report = json.loads((output / 'probe.json').read_text())
    print(phase['directory'], 'axis', report['vector_axis'], 'order', report['original_axis_order'], flush=True)
    return dict(phase, probe='PASS', vector_axis=report['vector_axis'],
                original_axis_order=report['original_axis_order'],
                generated_to_original=report['generated_to_original'],
                effectively_untiled=report['effectively_untiled'],
                vector_axis_kind=phase.get('vector_axis_kind', 'pluto_parallel_pragma'),
                probe_directory=str(output.relative_to(ROOT)),
                probe_report=str((output / 'probe.json').relative_to(ROOT)))


def probe(jobs):
    rows = json.loads((HERE / 'cases.json').read_text())
    tasks = [p for r in rows for p in r['phases']]
    with ThreadPoolExecutor(max_workers=jobs) as pool: output = list(pool.map(probe_one, tasks))
    mapping = {p['directory']: p for p in output}
    for r in rows:
        r['phases'] = [mapping[p['directory']] for p in r['phases']]
        if all(p['probe'] == 'PASS' for p in r['phases']):
            target = ROOT / r['directory'] / 'reordered.c'
            target.write_text(compose(r, [ROOT / p['probe_directory'] / 'scheduled.c' for p in r['phases']]))
            r['reordered_sha256'] = sha(target)
        write(ROOT / r['directory'] / 'provenance.json', r)
    write(HERE / 'cases.json', rows)
    write(RESULTS / 'AXES.json', dict(phases=output, total=len(output), passed=sum(p['probe'] == 'PASS' for p in output)))


def tile_one(phase):
    assert phase['probe'] == 'PASS'
    folder = ROOT / phase['directory']; output = folder / 'tiling'
    if not (output / 'result.json').exists():
        command = [PYTHON, '-B', str(ROOT / 'tools/tilemind/flow.py'), '--probe-dir', str(ROOT / phase['probe_directory']),
            '--out-dir', str(output), '--cache-bytes', '2097152', '--vlen', '512', '--lmul', '1',
            '--vector-policy', 'minimum', '--max-combinations', '1000000', '--timeout', '120']
        result = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=600)
        (folder / 'tiling.log').write_text(result.stdout)
        if result.returncode:
            print(phase['directory'], 'TILING FAIL', result.stdout[-1600:], flush=True)
            return dict(phase, tiling='FAIL', error=result.stdout[-1600:])
    result = json.loads((output / 'result.json').read_text())
    assert phase['generated_to_original'][result['vector_axis']] == phase['vector_axis']
    print(phase['directory'], result['band_original_axes'], result['tiles'], 'axis retained', phase['vector_axis'], flush=True)
    return dict(phase, tiling='PASS', cache_tiles=result['tiles'], cache_band_original=result['band_original_axes'],
                tiled_vector_axis=result['vector_axis'], tiling_report=str((output / 'result.json').relative_to(ROOT)))


def tile(jobs):
    rows = json.loads((HERE / 'cases.json').read_text())
    tasks = [p for r in rows for p in r['phases']]
    with ThreadPoolExecutor(max_workers=jobs) as pool: output = list(pool.map(tile_one, tasks))
    mapping = {p['directory']: p for p in output}
    for r in rows:
        r['phases'] = [mapping[p['directory']] for p in r['phases']]
        if all(p['tiling'] == 'PASS' for p in r['phases']):
            target = ROOT / r['directory'] / 'tiled.c'
            target.write_text(compose(r, [ROOT / p['directory'] / 'tiling/pluto/out.c' for p in r['phases']]))
            r.update(tiling='PASS', tiled_sha256=sha(target))
        write(ROOT / r['directory'] / 'provenance.json', r)
    write(HERE / 'cases.json', rows)
    write(RESULTS / 'TILING.json', dict(phases=output, total=len(output), passed=sum(p['tiling'] == 'PASS' for p in output)))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('stage', choices=['prepare', 'whole', 'probe', 'tile'])
    parser.add_argument('--jobs', type=int, default=2)
    args = parser.parse_args()
    {'prepare': prepare, 'whole': whole_softmax, 'probe': lambda: probe(args.jobs), 'tile': lambda: tile(args.jobs)}[args.stage]()
