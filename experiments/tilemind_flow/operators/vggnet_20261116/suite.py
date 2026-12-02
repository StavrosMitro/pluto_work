#!/usr/bin/env python3
"""MiniVGGNet standalone operators: scalar -> TileMind/Pluto -> simple RVV.

Full widths 32/64/512, batch32, CIFAR100. Original source trees are read-only.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
from pathlib import Path
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[3]
OLD = ROOT / 'experiments/tilemind_flow/fusion/four_variants_20261116'
sys.path.insert(0, str(OLD))
import run as oldrun

DEST = ROOT / 'operators/tilemind_flow/minivggnet/standalone_20261116'
RESULTS = ROOT / 'results/tilemind_flow/operators/vggnet_20261116'
SOURCE = Path('/home/stavros/vggnet')
ARA = Path('/home/stavros/ara/apps/vggnet')
B = 32


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def write(p, value):
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(json.dumps(value, indent=2) + '\n')


def dims(c, h, layout):
    return [B, c, h, h] if layout == 'NCHW' else [B, h, h, c]


def ref(name, layout, n='n', c='c', y='y', x='x'):
    return name + (f'[{n}][{c}][{y}][{x}]' if layout == 'NCHW' else f'[{n}][{y}][{x}][{c}]')


def loops(c, h, text, order='cn'):
    specs = {'c': c, 'n': B, 'y': h, 'x': h}
    axes = list(order) + (['y', 'x'] if h > 1 else [])
    return ''.join(f'for(int {a}=0;{a}<{specs[a]};{a}++){{\n' for a in axes) + text + '\n' + '}' * len(axes)


def bn(layer, c, h, layout, mode):
    shape = dims(c, h, layout)
    arrays = {a: ('float', shape) for a in ['I', 'Y', 'Xnorm', 'DY', 'DX', 'DXnorm']}
    arrays.update({a: ('float', [c]) for a in ['bn_gamma', 'bn_beta', 'bn_mean', 'bn_var',
        'running_mean', 'running_var', 'bn_sum', 'bn_sqsum', 'invstd', 'DG', 'DB', 'S1', 'S2']})
    at = lambda a: ref(a, layout, y='y' if h > 1 else '0', x='x' if h > 1 else '0')
    ns = lambda text: loops(c, h, text, 'n')
    point = lambda text: loops(c, h, text, 'n')
    m = B * h * h
    if mode == 'training':
        body = f'''for(int c=0;c<{c};c++){{
bn_sum[c]=0.0f;
{ns('bn_sum[c]+='+at('I')+';')}
bn_mean[c]=bn_sum[c]*(1.0f/{m});
bn_sqsum[c]=0.0f;
{ns('bn_sqsum[c]+=('+at('I')+'-bn_mean[c])*('+at('I')+'-bn_mean[c]);')}
bn_var[c]=bn_sqsum[c]*(1.0f/{m});
running_mean[c]=(1.0f-0.1f)*running_mean[c]+0.1f*bn_mean[c];
running_var[c]=(1.0f-0.1f)*running_var[c]+0.1f*(bn_var[c]*((float){m}/((float){m}-1.0f)));
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
{point(at('Xnorm')+'=('+at('I')+'-bn_mean[c])*invstd[c];'+at('Y')+'=bn_gamma[c]*'+at('Xnorm')+'+bn_beta[c];')}
}}'''
        observed = ['Y', 'Xnorm', 'bn_mean', 'bn_var', 'running_mean', 'running_var']
    elif mode == 'inference':
        body = f'''for(int c=0;c<{c};c++){{
invstd[c]=1.0f/sqrtf(running_var[c]+0.00001);
{point(at('Y')+'=(bn_gamma[c]*('+at('I')+'-running_mean[c]))*invstd[c]+bn_beta[c];')}
}}'''
        observed = ['Y', 'Xnorm', 'bn_mean', 'bn_var', 'running_mean', 'running_var']
    else:
        full = mode == 'backward_full'
        red = f'''{at('DXnorm')}={at('DY')}*bn_gamma[c];
S1[c]+={at('DXnorm')};
S2[c]+={at('DXnorm')}*{at('Xnorm')};'''
        if full:
            red = f'DG[c]+={at("Xnorm")}*{at("DY")};DB[c]+={at("DY")};' + red
        body = f'''for(int c=0;c<{c};c++){{
S1[c]=0.0f;S2[c]=0.0f;{('DG[c]=0.0f;DB[c]=0.0f;' if full else '')}
{ns(red)}
invstd[c]=1.0f/sqrtf(bn_var[c]+0.00001);
{point(at('DX')+'=invstd[c]*('+at('DXnorm')+'-(S1[c]+'+at('Xnorm')+'*S2[c])/(float)'+str(m)+');')}
}}'''
        observed = ['DX', 'DXnorm', 'S1', 'S2', 'DG', 'DB']
    return dict(layer=layer, family='batchnorm', channels=c, height=h, layout=layout,
                mode=mode, arrays=arrays, body=body, observed=observed)


def pool(layer, c, h, layout, mode):
    arrays = {a: ('float', dims(c, h, layout)) for a in ['I', 'DX']}
    arrays.update({a: ('float', dims(c, h // 2, layout)) for a in ['Y', 'DY']})
    at = lambda a, ry, rx: ref(a, layout, y=f'2*y+{ry}', x=f'2*x+{rx}')
    p = [at('I', 0, 0), at('I', 1, 0), at('I', 0, 1), at('I', 1, 1)]
    # Original forward MAX uses strict > and scans x outer / y inner.
    mx = p[0]
    for q in p:
        mx = f'(({mx})>{q}?({mx}):{q})'
    if mode == 'forward':
        content = ref('Y', layout) + '=' + mx + ';'
    else:
        # Exact original backward sentinel, strict comparisons and += semantics.
        # Four affine destinations avoid indirect/scatter stores. Windows disjoint.
        initial = '-1111111.0f'
        best = initial
        selected = []
        for q in p:
            selected.append(f'({q}>({best}))')
            best = f'({q}>({best})?{q}:({best}))'
        choices = []
        for i in range(4):
            later = ' && '.join(f'!{s}' for s in selected[i + 1:])
            choose = selected[i] + (' && ' + later if later else '')
            if i == 0:
                choose = '(' + choose + ') || !(' + ' || '.join(selected) + ')'
            choices.append(choose)
        # Store only the selected destination; no additions of zero to other
        # pixels (which would change -0 and add redundant arithmetic).
        content = '\n'.join(f'{at("DX", ry, rx)}=({choices[i]})?{at("DX", ry, rx)}+{ref("DY", layout)}:{at("DX", ry, rx)};'
            for i, (ry, rx) in enumerate([(0, 0), (1, 0), (0, 1), (1, 1)]))
    body = loops(c, h // 2, content, 'ncyx'[:2])
    return dict(layer=layer, family='maxpool', channels=c, height=h, layout=layout,
                mode=mode, arrays=arrays, body=body, observed=['Y'] if mode == 'forward' else ['DX'])


def softmax(mode):
    u = 100
    arrays = {a: ('float', [B, u]) for a in ['I', 'Y', 'E', 'DY', 'DX']}
    arrays.update({a: ('float', [B]) for a in ['maximum', 'total', 'dot', 'loss']})
    arrays['labels'] = ('int', [B])
    if mode == 'forward':
        body = f'''for(int n=0;n<{B};n++){{
maximum[n]=I[n][0];
for(int i=1;i<{u};i++) maximum[n]=I[n][i]>maximum[n]?I[n][i]:maximum[n];
for(int i=0;i<{u};i++) E[n][i]=expf(I[n][i]-maximum[n]);
total[n]=0.0f;
for(int i=0;i<{u};i++) total[n]+=E[n][i];
for(int i=0;i<{u};i++) Y[n][i]=E[n][i]/total[n];
}}'''
        observed = ['Y', 'maximum', 'total', 'E']
    elif mode == 'backward':
        body = f'''for(int n=0;n<{B};n++){{
dot[n]=0.0f;
for(int i=0;i<{u};i++) dot[n]+=DY[n][i]*Y[n][i];
for(int i=0;i<{u};i++) DX[n][i]=Y[n][i]*(DY[n][i]-dot[n]);
}}'''
        observed = ['DX', 'dot']
    else:
        # Input is the stable forward probabilities. Labels stay scalar integers;
        # the one-hot is an explicit input array for affine PET accesses.
        arrays['onehot'] = ('float', [B, u])
        body = f'''for(int n=0;n<{B};n++){{
for(int i=0;i<{u};i++) DX[n][i]=(Y[n][i]-onehot[n][i])*(1.0f/{B});
}}'''
        observed = ['DX']
    return dict(layer='softmax', family='softmax', channels=u, height=1,
                layout='NC', mode=mode, arrays=arrays, body=body, observed=observed)


def source(row):
    declarations = '\n'.join(t + ' ' + a + ''.join('[' + str(x) + ']' for x in d) + ';'
        for a, (t, d) in row['arrays'].items())
    # The retained multi-phase adapter supplies the single explicit SCoP.
    return '#include <math.h>\n' + declarations + '\nvoid kernel(void){\n' + row['body'] + '\n}\n'


def generate():
    rows = []
    for layer, c, h in [('bn1', 32, 32), ('bn2', 32, 32), ('bn3', 64, 16), ('bn4', 64, 16), ('bn5', 512, 1)]:
        for layout in (['NCHW', 'NHWC'] if h > 1 else ['NC']):
            for mode in ['training', 'inference', 'backward_full', 'backward_input']:
                rows.append(bn(layer, c, h, 'NHWC' if layout == 'NC' else layout, mode))
                if layout == 'NC': rows[-1]['layout'] = 'NC'
    for layer, c, h in [('pool1', 32, 32), ('pool2', 64, 16)]:
        for layout in ['NCHW', 'NHWC']:
            for mode in ['forward', 'backward']:
                rows.append(pool(layer, c, h, layout, mode))
    rows += [softmax(m) for m in ['forward', 'backward', 'cross_entropy_backward']]
    provenance = {}
    for base, tag in [(SOURCE, 'scalar'), (ARA, 'ara_reference')]:
        for name in ['kernel/batchnorm_layer.c', 'kernel/maxpooling_layer.c', 'kernel/activation_layer.c', 'kernel/train.c', 'kernel/alexnet.h', 'Makefile']:
            path = base / name
            provenance[tag + '/' + name] = dict(path=str(path), sha256=sha(path))
    exp_header = Path('/home/stavros/ara/apps/exp/kernel/exp.h')
    provenance['ara_reference/exp/kernel/exp.h'] = dict(path=str(exp_header), sha256=sha(exp_header))
    for row in rows:
        row['identity'] = '_'.join(row[x] for x in ['layer', 'layout', 'mode'])
        folder = DEST / row['layer'] / row['layout'] / row['mode']
        folder.mkdir(parents=True, exist_ok=True)
        row['directory'] = str(folder.relative_to(ROOT))
        (folder / 'scalar.c').write_text(source(row))
        row['scalar_sha256'] = sha(folder / 'scalar.c')
        row['overcomputation'] = False
        write(folder / 'provenance.json', row)
    write(HERE / 'cases.json', rows)
    write(HERE / 'UPSTREAM.json', provenance)
    print('Generated', len(rows), 'cases', flush=True)


def tile_one(row):
    folder = ROOT / row['directory']
    retained = folder / 'scalar.c'
    if row['family'] == 'batchnorm':
        # A real max-fusion schedule pass precedes the retained tiling adapter.
        # The adapter's .precut then preserves this actual fused schedule.
        fusion = HERE / 'fusion' / row['scalar_sha256']
        fusion.mkdir(parents=True, exist_ok=True)
        ready = fusion / 'fused.c'
        if not ready.exists():
            text = retained.read_text().replace('void kernel(void){', 'void kernel(void){\n#pragma scop')
            text = text.rsplit('}', 1)[0] + '\n#pragma endscop\n}\n'
            (fusion / 'input.c').write_text(text)
            cmd = ['/home/stavros/pluto/polycc', 'input.c', '--pet', '--lastwriter', '--maxfuse',
                   '--notile', '--prevector', '--noparallel', '--nounrolljam', '--debug', '-o', 'out.c']
            r = subprocess.run(cmd, cwd=fusion, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=180)
            (fusion / 'pluto.log').write_text(r.stdout)
            write(fusion / 'COMMAND.json', dict(command=cmd, exit_code=r.returncode))
            if r.returncode: return dict(row, tiling='FAIL', tiling_log=str((fusion / 'pluto.log').relative_to(ROOT)))
            output_text = (fusion / 'out.c').read_text()
            output_text = '\n'.join(l for l in output_text.splitlines() if not l.strip().startswith('#pragma')) + '\n'
            ready.write_text(output_text)
        shutil.copyfile(ready, folder / 'pluto_maxfuse.c')
        # The user accepts dimension-dependent fusion. Preserve the actual
        # stock Pluto result, including legitimately separate reduction passes.
        shutil.copyfile(ready, folder / 'fused.c')
        row.update(fusion='PLUTO_MAXFUSE', fused_sha256=sha(folder / 'fused.c'),
                   pluto_maxfuse_sha256=sha(ready), fusion_directory=str(fusion.relative_to(ROOT)))
        retained = folder / 'fused.c'
    # Share exact source bytes for identical BN layer shapes; preserve aliases.
    output = HERE / 'tiling_fused' / sha(retained)
    report = output / 'result.json'
    if not report.exists():
        spec = output.with_suffix('.spec.json')
        write(spec, dict(source=str(retained), source_sha256=sha(retained),
              function='kernel', layout=row['layout'], group=row['family'] + '_' + row['mode']))
        cmd = [str(Path.home() / '.venvs/tilemind/bin/python'), '-B', str(ROOT / 'tools/tilemind/flow.py'),
               '--fusion-spec', str(spec), '--out-dir', str(output), '--cache-bytes', '2097152',
               '--timeout', '120', '--max-combinations', '1000000']
        r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        output.with_suffix('.log').write_text(r.stdout)
        if r.returncode:
            print(row['identity'], 'TILING FAIL', r.stdout[-1200:], flush=True)
            return dict(row, tiling='FAIL', tiling_log=str(output.with_suffix('.log').relative_to(ROOT)))
    result = json.loads(report.read_text())
    shutil.copyfile(result['tiled_source'], folder / 'tiled.c')
    row.update(tiling='PASS', tiled_sha256=sha(folder / 'tiled.c'), tiling_report=str(report.relative_to(ROOT)),
               cache_tiles=result['tiles'], cache_band=result['band'])
    print(row['identity'], 'tiles', result['tiles'], flush=True)
    return row


def tile(jobs):
    rows = json.loads((HERE / 'cases.json').read_text())
    # Dedup before concurrency: never race two writers for the same source hash.
    unique = list({r['scalar_sha256']: r for r in rows}.values())
    with ThreadPoolExecutor(max_workers=jobs) as pool:
        output = list(pool.map(tile_one, unique))
    mapping = {r['scalar_sha256']: r for r in output}
    for r in rows:
        found = mapping[r['scalar_sha256']]
        for key in ['tiling', 'tiling_log', 'tiling_report', 'cache_tiles', 'cache_band', 'tiled_sha256', 'fusion', 'fused_sha256', 'fusion_directory', 'pluto_maxfuse_sha256']:
            if key in found: r[key] = found[key]
        if r['tiling'] == 'PASS':
            shutil.copyfile(ROOT / found['directory'] / 'tiled.c', ROOT / r['directory'] / 'tiled.c') if r['directory'] != found['directory'] else None
            if r.get('fusion') and r['directory'] != found['directory']:
                shutil.copyfile(ROOT / found['directory'] / 'fused.c', ROOT / r['directory'] / 'fused.c')
                shutil.copyfile(ROOT / found['directory'] / 'pluto_maxfuse.c', ROOT / r['directory'] / 'pluto_maxfuse.c')
        write(ROOT / r['directory'] / 'provenance.json', r)
    write(HERE / 'cases.json', rows)
    print('Tiling', sum(r['tiling'] == 'PASS' for r in rows), '/', len(rows))


if __name__ == '__main__':
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('stage', choices=['generate', 'tile'])
    p.add_argument('--jobs', type=int, default=2)
    args = p.parse_args()
    generate() if args.stage == 'generate' else tile(args.jobs)
