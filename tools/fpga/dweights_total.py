#!/usr/bin/env python3
"""dW batch-32 suite with the rules of dinput_total.py: padding, kernel, compaction.

  prepare    selection.json from dweights/rvv_unrolled/fpga_selection_un1_maximal.csv, N=32:
             every componentwise-maximal vector-register block (28-32 registers, >= 75% main
             coverage, per schedule), Un=1, and the rvv_batch_only baselines. Only sl/db, except
             the NHWC blocks with Ur=Us=1: one input stream, so loads are their only form (rolled
             taps). The Flat m8 loads fallback is dropped, as in dInput. All six bitstreams, every LMUL.
  validate   sampled Spike runs of the new harness, one kernel per layout and layer.
  build      one linked kernel per binary, SD package and archive.
  run        board execution, single-kernel 10-second protocol of dinput_sweep.py.
  summarize  measurements_total.csv and TOTAL.md.

Timing per call, all 32 images at once (fence; csrr cycle):
  pad         dense forward input X -> zero-padded kernel input I (every layout), and in Flat
              also dense dO -> stream G (2 zero positions per row), the way the network glue
              pads: memset_vectorized_zero_f32 + one memcpy_vectorized_f32 per row;
  kernel      dweight() alone;
  compaction  none: every layout writes a dense dW (empty call, a few cycles).
NCHW/NHWC read the dense dO in place (G), as the network holds it. dW is checked in full
against an independent integer scatter reference (dweights/check.c), exact in fp32.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import collections
import concurrent.futures
import csv
import hashlib
import json
import re
import signal
import statistics
from workspace_paths import subprocess
import tarfile

import dinput_sweep as sweep
import dinput_total as dt

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dweights_n32_total')
SUBDIR = 'dweights_n32_total'
# True: padding + kernel + compaction as one interval, no cycle reads in between (dweights_exhaustive.py).
WHOLE = False
DW = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dweights')
SELECTION = _ws.resource(_workspace_root / 'results/conv/dweights/rvv_unrolled/fpga_selection_un1_maximal.csv')
LAYOUT_ID = {'nchw': 0, 'nhwc': 1, 'flat': 2}

# check.c's data, so the reference and the board use the same values.
DATA = '\n'.join(line for line in (_ws.resource(DW / 'check.c')).read_text().splitlines()
                 if re.match(r'static int [xg]value\(', line))

LAYOUT = {
    'nchw': dict(
        dense='float X_dense[N][C][P][Q];',
        init='for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)\n'
             '  X_dense[n][c][h][w]=(float)xvalue(n,c,h,w);\n'
             'for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)\n'
             '  UPSTREAM(n,k,h,w)=(float)gvalue(n,k,h,w);',
        poison='',
        pad='memset_vectorized_zero_f32(&I[0][0][0][0], (size_t)N * C * (P + 2) * (Q + 2));\n'
            'for (int n = 0; n < N; ++n)\n'
            '    for (int c = 0; c < C; ++c)\n'
            '        for (int y = 0; y < P; ++y)\n'
            '            memcpy_vectorized_f32(&I[n][c][y + 1][1], &X_dense[n][c][y][0], Q);'),
    'nhwc': dict(
        dense='float X_dense[N][P][Q][C];',
        init='for(int n=0;n<N;n++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)for(int c=0;c<C;c++)\n'
             '  X_dense[n][h][w][c]=(float)xvalue(n,c,h,w);\n'
             'for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)\n'
             '  UPSTREAM(n,k,h,w)=(float)gvalue(n,k,h,w);',
        poison='',
        # A padded NHWC row holds Q*C contiguous elements after the left border pixel.
        pad='memset_vectorized_zero_f32(&I[0][0][0][0], (size_t)N * (P + 2) * (Q + 2) * C);\n'
            'for (int n = 0; n < N; ++n)\n'
            '    for (int y = 0; y < P; ++y)\n'
            '        memcpy_vectorized_f32(&I[n][y + 1][1][0], &X_dense[n][y][0][0], (size_t)Q * C);'),
    'flat': dict(
        dense='float X_dense[N][C][P][Q];\nfloat dO_dense[N][K][P][Q];',
        init='for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)\n'
             '  X_dense[n][c][h][w]=(float)xvalue(n,c,h,w);\n'
             'for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)\n'
             '  dO_dense[n][k][h][w]=(float)gvalue(n,k,h,w);',
        poison='for(size_t z=0;z<sizeof(G)/sizeof(float);z++)((float*)G)[z]=1234567.0f;',
        # I: (P+2) rows of WP plus the 2 positions the last stream row reads.
        # G: P rows of WP, the last 2 of each row zero (they meet the garbage columns).
        pad='memset_vectorized_zero_f32(&I[0][0][0], (size_t)N * C * ((P + 2) * WP + 2));\n'
            'for (int n = 0; n < N; ++n)\n'
            '    for (int c = 0; c < C; ++c)\n'
            '        for (int y = 0; y < P; ++y)\n'
            '            memcpy_vectorized_f32(&I[n][c][(y + 1) * WP + 1], &X_dense[n][c][y][0], Q);\n'
            'memset_vectorized_zero_f32(&G[0][0][0], (size_t)N * K * STREAM);\n'
            'for (int n = 0; n < N; ++n)\n'
            '    for (int k = 0; k < K; ++k)\n'
            '        for (int y = 0; y < P; ++y)\n'
            '            memcpy_vectorized_f32(&G[n][k][y * WP], &dO_dense[n][k][y][0], Q);'),
}


def driver(row):
    layout = LAYOUT[row['layout']]
    # compile_one keys generated source, so include the layout header in that key.
    lines = [f'// dweights.h sha256: {sweep.sha(_ws.resource(DW / "dweights.h"))}',
             '#include <stdint.h>', '#include <stddef.h>', '#include <string.h>',
             '#include "printf.h"', f'#include "{DW}/dweights.h"', layout['dense'],
             'extern const float dw_expected[];',
             'typedef struct { uint32_t count; uint32_t indices[1]; } di_select;',
             'volatile di_select di_selection = {1, {0}};',
             'static inline uint64_t cycles(void) { uint64_t x; asm volatile("fence; csrr %0, cycle" : "=r"(x) :: "memory"); return x; }',
             DATA, dt.VECTOR_COPY,
             '__attribute__((noinline)) static void pad_input(void) {', layout['pad'], '}',
             '__attribute__((noinline)) static void compact_output(void) {', '}',
             '#ifndef SPIKE', 'extern char __bss_start[];', 'extern char bss_orphans_end[] __asm__("timer");', '#endif',
             'int main(void) {',
             '#ifndef SPIKE',
             'memset_vectorized_zero_f32((float *)__bss_start, (size_t)(bss_orphans_end - __bss_start) / sizeof(float));',
             '#endif',
             'size_t vlmax; asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));',
             f'printf("DWEIGHT group={row["group"]} N=32 DATASETS=1 VLEN=%lu selected=%u\\n", vlmax*32,di_selection.count);',
             layout['init'],
             'unsigned failures=0;', 'if(di_selection.count>1)return 254;',
             'for(unsigned j=0;j<di_selection.count;j++) {',
             'if(di_selection.indices[j]>=1)return 253;',
             # Poison: a skipped padding fails the check; the kernel must write every dW.
             'for(size_t z=0;z<sizeof(I)/sizeof(float);z++)((float*)I)[z]=1234567.0f;',
             layout['poison'],
             'for(size_t z=0;z<sizeof(O)/sizeof(float);z++)((float*)O)[z]=16777216.0f;',
             *(['uint64_t t0=cycles();', 'pad_input();', 'dweight();', 'compact_output();', 'uint64_t t1=cycles();']
               if WHOLE else
               ['uint64_t t0=cycles();', 'pad_input();', 'uint64_t t1=cycles();',
                'dweight();', 'uint64_t t2=cycles();',
                'compact_output();', 'uint64_t t3=cycles();']),
             'size_t bad=0;',
             'for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++) {',
             'size_t z=(((size_t)k*C+c)*3+r)*3+s;',
             'if(WEIGHT_GRAD(k,c,r,s)!=dw_expected[z]) {',
             'if(bad==0)printf("BAD index=%lu\\n",(unsigned long)z);', 'bad++;', '}', '}',
             f'printf("CASE %s %s cycles=%lu checked=%lu bad=%lu\\n","{row["name"]}",bad?"FAIL":"PASS",(unsigned long)' + ('(t1-t0)' if WHOLE else '(t2-t1)') + ',(unsigned long)(K*C*9),(unsigned long)bad);',
             f'printf("WHOLE %s cycles=%lu\\n","{row["name"]}",(unsigned long)(t1-t0));' if WHOLE else
             f'printf("TIMING %s pad=%lu kernel=%lu compaction=%lu total=%lu\\n","{row["name"]}",(unsigned long)(t1-t0),(unsigned long)(t2-t1),(unsigned long)(t3-t2),(unsigned long)(t3-t0));',
             'failures+=(bad!=0);', '}',
             'printf("COMPLETE %u kernels failures=%u datasets=1\\n",di_selection.count,failures);',
             'return failures>250?250:failures;', '}']
    return '\n'.join(lines) + '\n'


def reference(layer):
    """dW of check.c's integer scatter reference, as float32 [K][C][3][3]."""
    directory = _ws.resource(_ws.resource(OUT / 'references') / layer)
    directory.mkdir(parents=True, exist_ok=True)
    path = _ws.resource(directory / 'reference.bin')
    shape = sweep.base.LAYERS[layer]
    source = _ws.resource(directory / 'reference.c')
    text = '\n'.join(['#include <stdint.h>', '#include <stdio.h>', '#include <stdlib.h>', DATA,
        'int main(void) {',
        '  int64_t *ref=calloc((size_t)K*C*9,sizeof(*ref)); if(!ref)return 2;',
        '  for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int x=0;x<P;x++)for(int y=0;y<Q;y++)',
        '    for(int r=0;r<3;r++)for(int s=0;s<3;s++) {',
        '      int h=x-r+1,w=y-s+1; if(h<0||h>=P||w<0||w>=Q)continue;',
        '      for(int k=0;k<K;k++)ref[(((size_t)k*C+c)*3+r)*3+s]+=(int64_t)xvalue(n,c,x,y)*gvalue(n,k,h,w);',
        '    }',
        '  FILE *f=fopen("reference.bin","wb"); if(!f)return 3;',
        '  for(size_t z=0;z<(size_t)K*C*9;z++) {',
        '    if(ref[z]>16777216||ref[z]<-16777216)return 4;  /* exact in fp32 */',
        '    float v=(float)ref[z]; if(fwrite(&v,sizeof v,1,f)!=1)return 5; }',
        '  return fclose(f)?6:0;', '}']) + '\n'
    key = hashlib.sha256(text.encode() + json.dumps(shape).encode()).hexdigest()
    stamp = _ws.resource(directory / 'reference.key')
    if not path.exists() or not stamp.exists() or stamp.read_text() != key:
        source.write_text(text)
        defs = [f'-D{k}={v}' for k, v in dict(N=32, **shape).items()]
        sweep.command(['gcc', '-O2', '-std=c99', *defs, source, '-o', _ws.resource(directory / 'reference.gen')], _ws.resource(directory / 'build.log'))
        sweep.command([_ws.resource(directory / 'reference.gen')], _ws.resource(directory / 'run.log'), cwd=directory)
        stamp.write_text(key)
    assert path.stat().st_size == shape['K'] * shape['C'] * 9 * 4
    return path


def configure():
    sweep.OUT = OUT
    sweep.SD_SUBDIR = SUBDIR
    dt.install_strip_l2()


def defines(row):
    return [f'-D{k}={v}' for k, v in dict(N=32, **sweep.base.LAYERS[row['layer']], LAYOUT=LAYOUT_ID[row['layout']]).items()]


def build_one(row):
    """dinput_sweep.build for dweight(): one kernel, the same flags, runtime and checks."""
    directory = _ws.resource(_ws.resource(_ws.resource(OUT / 'build') / row['group']) / row['name'])
    directory.mkdir(parents=True, exist_ok=True)
    ref = reference(row['layer'])
    asm = _ws.resource(directory / 'reference.S')
    sweep.write_if_changed(asm, '# reference_sha256=' + sweep.sha(ref) + '\n.section .rodata\n.balign 4\n'
                           '.global dw_expected\ndw_expected:\n.incbin "' + str(ref) + '"\n')
    ref_obj = sweep.compile_one(asm, _ws.resource(directory / 'reference.o'))
    source = _ws.resource(directory / 'main.c')
    sweep.write_if_changed(source, driver(row))
    main = sweep.compile_one(source, _ws.resource(directory / 'main.o'), defines(row))
    kernel = _ws.resource(ROOT / row['production_source'])
    assert sweep.sha(kernel) == row['source_sha256']
    obj = sweep.compile_one(kernel, _ws.resource(directory / 'kernel.o'), ['-I' + str(_ws.resource(ROOT / d)) for d in row.get('include_dirs', ())])
    # im2col+GEMM links the copied GEMM microkernel as a second object.
    extra = [sweep.compile_one(_ws.resource(ROOT / s), _ws.resource(directory / _ws.resource((_ws.resource(ROOT / s)).with_suffix('.o')).name)) for s in row.get('extra_sources', ())]
    runtime = [_ws.resource(_ws.resource(sweep.ARA / 'apps/common') / (p + '.o.fpga16')) for p in ('crt0.S', 'printf.c', 'string.c', 'serial.c', 'util.c')]
    elf = _ws.resource(directory / 'study.elf')
    cmd = [sweep.CC, *sweep.FLAGS, '-fuse-ld=lld', '-o', elf, *runtime, main, ref_obj, obj, *extra,
           f'-L{sweep.SYSROOT}/lib/rv64imac/lp64', '-static', '-nostartfiles',
           _ws.resource(sweep.SYSROOT / 'lib/rv64imac/lp64/libm.a'), '-Wl,--gc-sections', '-T' + str(_ws.resource(sweep.HERE / 'link.fpga.ld'))]
    sweep.command(cmd, _ws.resource(directory / 'link.log'))
    binary = _ws.resource(directory / 'study.fpga.bin')
    sweep.command([sweep.OBJCOPY, '-O', 'binary', elf, binary], _ws.resource(directory / 'objcopy.log'))
    dis = subprocess.check_output([str(sweep.OBJDUMP), '--mattr=+v,+d', '-d', str(elf)], text=True)
    assert not re.search(r'\s(?:fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s', dis), 'Unexpected D instruction'
    assert not re.search(r'\s(?:vl[1248]re\d+\.v|vs[1248]r\.v)\s', dis), 'Unexpected vector spill'
    symbols = {}
    for line in subprocess.check_output([str(sweep.NM), '-S', str(elf)], text=True).splitlines():
        f = line.split()
        if len(f) == 4:
            symbols[f[3]] = (int(f[0], 16), int(f[1], 16))
    assert symbols['di_selection'][1] == 8 and 'dweight' in symbols
    info = dict(group=row['group'], name=row['name'], built=sweep.now(), kernels=1,
                build_directory=str(_ws.relative(directory, ROOT)), protocol=sweep.PROTOCOL,
                execution_limit_seconds=sweep.EXECUTION_SECONDS, object_sha256=sweep.sha(obj),
                elf_sha256=sweep.sha(elf), binary_sha256=sweep.sha(binary),
                binary_md5=hashlib.md5(binary.read_bytes()).hexdigest(), binary_size=binary.stat().st_size,
                selection_address=symbols['di_selection'][0], reference_sha256=sweep.sha(ref),
                no_double_instructions=True, no_whole_vector_spills=True, compiler=str(sweep.CC),
                flags=sweep.FLAGS, link_command=list(map(str, cmd)), rows=[row])
    dt.check_image(info, arrays=('I', 'G', 'O', 'X_dense', 'dO_dense'))
    sweep.save(_ws.resource(directory / 'build.json'), info)
    print(f'BUILT {row["group"]}/{row["name"]} bytes={binary.stat().st_size}', flush=True)
    return info


def prepare():
    OUT.mkdir(exist_ok=True)
    rows, dropped = [], []
    for r in csv.DictReader(SELECTION.open()):
        if r['N'] != '32':
            continue
        mode = r['name'].split('_')[-1]
        if mode == 'ld' and r['layout'] != 'nhwc':
            dropped.append(dict(group=r['group'], name=r['name'], reason='Flat m8 loads fallback; only sl/db, as in dInput'))
            continue
        source = _ws.resource(ROOT / r['source'])
        result = json.loads(_ws.resource(source.with_name('result.json')).read_text()) if _ws.resource(source.with_name('result.json')).exists() else {}
        baseline = r['role'] == 'baseline'
        factors = dict(n=1, k=int(r['Uk'] or 1), c=int(r['Uc'] or 1), r=int(r['Ur'] or 1),
                       s=int(r['Us'] or (3 if '_s3_' in r['name'] else 1)))
        rows.append(dict(group=r['group'], name=r['name'], layout=r['layout'], layer=r['layer'], batch=32,
                         lmul=int(r['LMUL']), mode=mode, schedule=r['schedule'], factors=factors,
                         accumulators=int(r['accumulators']) if r['accumulators'] else None,
                         registers=int(r['registers']) if r['registers'] else None,
                         main_coverage=float(r['main_coverage']) if r['main_coverage'] else None,
                         origin='rvv_batch_only_baseline' if baseline else 'maximal_vector_block',
                         function='dweight', production_source=r['source'], source_sha256=sweep.sha(source),
                         recorded_rvv_sha256=result.get('artifacts', {}).get('rvv.c') if isinstance(result.get('artifacts'), dict) else None,
                         eligible_tags=list(sweep.TAGS)))
    for row in rows:
        if row['recorded_rvv_sha256']:
            assert row['recorded_rvv_sha256'] == row['source_sha256'], row['name']
    rows.sort(key=lambda r: (r['group'], r['origin'] != 'rvv_batch_only_baseline', r['lmul'], r['name']))
    result = dict(created=sweep.now(), protocol=sweep.PROTOCOL, execution_limit_seconds=sweep.EXECUTION_SECONDS,
                  batch=32, datasets=1, kernels_per_binary=1, unique_sources=len(rows),
                  timing='pad (X -> padded I; Flat also dO -> stream G), kernel, compaction (none), total',
                  policy='maximal vector-register blocks (28-32 registers, >=75% coverage, per schedule), Un=1, '
                         'rvv_batch_only baselines; sl/db plus NHWC one-stream loads; all six bitstreams, every LMUL',
                  by_origin=dict(collections.Counter(r['origin'] for r in rows)),
                  by_group=dict(collections.Counter(r['group'] for r in rows)),
                  by_mode=dict(collections.Counter(f'{r["layout"]}_{r["mode"]}' for r in rows)),
                  executions=len(rows) * len(sweep.TAGS), dropped=dropped,
                  selection_csv_sha256=sweep.sha(SELECTION), rows=rows)
    sweep.save(_ws.resource(OUT / 'selection.json'), result)
    sweep.save(_ws.resource(OUT / 'execution_policy.json'), dict(excluded_lmuls=[], reason='User 2026-11-01: every kernel on all six bitstreams'))
    print('PREPARED', len(rows), 'kernels,', result['executions'], 'executions', json.dumps(result['by_mode']), flush=True)


def validate():
    import spike_smoke as spike
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    chosen = []
    for group in sorted(selection['by_group']):
        candidates = [r for r in selection['rows'] if r['group'] == group and r['origin'] != 'rvv_batch_only_baseline']
        # One-stream NHWC (rolled taps) and the slide pipelines, where present.
        chosen.append(sorted(candidates, key=lambda r: (r['mode'] != 'ld', r['schedule'] != 'sl_pipe', r['lmul'], r['name']))[0])
    directory = _ws.resource(OUT / 'validation/spike')
    directory.mkdir(parents=True, exist_ok=True)
    spike.OUT = directory
    rt = spike.runtime()
    results = []
    for row in chosen:
        d = _ws.resource(_ws.resource(directory / row['group']) / row['name'])
        d.mkdir(parents=True, exist_ok=True)
        ref = reference(row['layer'])
        asm = _ws.resource(d / 'reference.S')
        asm.write_text('.section .rodata\n.balign 4\n.global dw_expected\ndw_expected:\n.incbin "' + str(ref) + '"\n')
        source = _ws.resource(d / 'main.c')
        source.write_text(driver(row))
        objects = [spike.compile_one(source, _ws.resource(d / 'main.o'), defines(row)), spike.compile_one(asm, _ws.resource(d / 'reference.o')),
                   spike.compile_one(_ws.resource(ROOT / row['production_source']), _ws.resource(d / 'kernel.o'))]
        elf = _ws.resource(d / 'study.elf')
        subprocess.run([str(spike.CC), *spike.FLAGS, '-o', str(elf), *map(str, rt + objects), '-static', '-nostdlib',
                        '-Wl,--gc-sections', '-T' + str(_ws.resource(spike.ARA / 'apps/riscv-tests/benchmarks/common/test.ld'))],
                       check=True, capture_output=True, timeout=120)
        vlen = 256 if row['lmul'] < 8 else 512
        log = _ws.resource(d / f'spike_v{vlen}.log')
        with log.open('w') as f:
            rc = subprocess.run([str(spike.SPIKE), '-m64', '--isa=rv64imafcv', f'--varch=vlen:{vlen},elen:64', str(elf)],
                                stdout=f, stderr=subprocess.STDOUT, timeout=3600).returncode
        text = log.read_text()
        case, timing = sweep.CASE.search(text), dt.TIMING.search(text)
        ok = bool(rc == 0 and case and case[2] == 'PASS' and int(case[5]) == 0 and timing
                  and 'COMPLETE 1 kernels failures=0' in text)
        results.append(dict(group=row['group'], name=row['name'], vlen=vlen, passed=ok,
                            timing=dict(zip(('pad', 'kernel', 'compaction', 'total'), map(int, timing.groups()[1:]))) if timing else None,
                            log=str(_ws.relative(log, ROOT))))
        print('SPIKE', 'PASS' if ok else 'FAIL', row['group'], row['name'], results[-1]['timing'], flush=True)
    sweep.save(_ws.resource(OUT / 'validation.json'), dict(complete=all(r['passed'] for r in results), sampled=True,
                                            kernels=len(results), results=results))
    assert all(r['passed'] for r in results)


def build():
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    for layer in ('conv1_2', 'conv2_2'):
        reference(layer)
    with concurrent.futures.ThreadPoolExecutor(2) as workers:
        builds = list(workers.map(build_one, selection['rows']))
    images = sweep.package(builds)
    names = {i['sd_name'] for i in images}
    for path in _ws.glob_paths(_ws.resource(_ws.resource(OUT / 'sd_card/conv') / SUBDIR), '*.bin'):
        if path.name not in names:
            path.unlink()
    (_ws.resource(OUT / 'sd_card/README.txt')).write_text(
        f'dW batch-32 suite: exactly one linked kernel per binary. Files belong in /conv/{SUBDIR}/.\n'
        'Verify there: md5sum -c md5sums.txt. Each run has a 10-second program deadline from reset release.\n'
        'Run: PYTHONDONTWRITEBYTECODE=1 python3 -u fpga/dweights_total.py run\n')
    sweep.save(_ws.resource(OUT / 'package_audit.json'), dict(complete=True, binaries=len(images), exactly_one_linked_kernel_per_binary=True,
               source_hashes_verified=True, no_double_instructions=True, no_whole_vector_spills=True, timed_padding=True))
    directory = _ws.resource(OUT / 'deploy')
    directory.mkdir(exist_ok=True)
    archive = _ws.resource(directory / 'sd_package.tar.gz')
    with tarfile.open(archive, 'w:gz') as tar:
        for path in sorted(_ws.iterdir(_ws.resource(_ws.resource(OUT / 'sd_card/conv') / SUBDIR))):
            if path.is_file():
                tar.add(path, arcname=f'conv/{SUBDIR}/' + path.name)
    print('ARCHIVE', archive.stat().st_size, 'bytes,', len(images), 'binaries', flush=True)


class Runner(sweep.Runner):
    HEADER = 'DWEIGHT'

    def expected_checked(self, row):
        shape = sweep.base.LAYERS[row['layer']]
        return shape['K'] * shape['C'] * 9


def run(tags):
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    validation = json.loads((_ws.resource(OUT / 'validation.json')).read_text())
    deployment = json.loads((_ws.resource(OUT / 'sd_deployment.json')).read_text())
    assert validation['complete'] and deployment['all_board_md5_verified']
    images = json.loads((_ws.resource(OUT / 'images.json')).read_text())['images']
    assert len(images) == deployment['binaries'] == selection['unique_sources']
    for image in images:
        assert image['binary_sha256'] == sweep.sha(_ws.resource(ROOT / image['binary_path']))
        assert image['rows'][0]['source_sha256'] == sweep.sha(_ws.resource(ROOT / image['rows'][0]['production_source']))
    runner = Runner(selection, argparse.Namespace(tags=tags))
    def stop(signum, frame):
        runner.stop_requested = True
    signal.signal(signal.SIGINT, stop)
    signal.signal(signal.SIGTERM, stop)
    try:
        runner.run(images)
    except BaseException as exc:
        runner.state.update(status='stopped' if isinstance(exc, sweep.StopAfterDose) else 'error', error=repr(exc))
        runner.persist()
        sweep.step('echo 1 > /sys/class/gpio/gpio412/value; sync', 20)
        raise


def summarize():
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    rows = {(r['group'], r['name']): r for r in selection['rows']}
    out, timeouts = [], 0
    for path in sorted(_ws.glob_paths(_ws.resource(OUT / 'runs'), '*/dose_*/metadata.json')):
        record = json.loads(path.read_text())
        if record.get('status') in ('timeout', 'trap'):
            timeouts += 1
            continue
        if record.get('status') != 'complete':
            continue
        raw = _ws.resource(path.with_name('result.txt')).read_text()
        assert sweep.sha(_ws.resource(path.with_name('result.txt'))) == record['result_sha256']
        times = {m[0]: m for m in dt.TIMING.findall(raw)}
        for result in record['results']:
            name, pad, kernel, compaction, total = times[result['name']]
            assert int(kernel) == result['cycles']
            r = rows[record['group'], name]
            out.append(dict(tag=record['tag'], group=record['group'], name=name, status=result['status'],
                            pad=int(pad), kernel=int(kernel), compaction=int(compaction), total=int(total),
                            layout=r['layout'], layer=r['layer'], lmul=r['lmul'], mode=r['mode'], schedule=r['schedule'],
                            Uk=r['factors']['k'], Uc=r['factors']['c'], Ur=r['factors']['r'], Us=r['factors']['s'],
                            origin=r['origin'], metadata=str(_ws.relative(path, ROOT))))
    if out:
        with (_ws.resource(OUT / 'measurements_total.csv')).open('w', newline='') as f:
            writer = csv.DictWriter(f, fieldnames=list(out[0]))
            writer.writeheader()
            writer.writerows(out)
    best = {}
    for m in out:
        key = (m['tag'], m['layout'], m['layer'])
        if m['status'] == 'PASS' and (key not in best or m['total'] < best[key]['total']):
            best[key] = m
    lines = ['# dW batch 32: padding + kernel', '',
             f'Executions: {len(out)} measured, {timeouts} timeouts/traps, of {selection["executions"]}.', '',
             '| Bitstream | Layout / layer | Best by total | pad | kernel | total |', '|---|---|---|---:|---:|---:|']
    for (tag, layout, layer), m in sorted(best.items()):
        lines.append(f'| {tag} | {layout} / {layer} | {m["name"]} | {m["pad"]:,} | {m["kernel"]:,} | {m["total"]:,} |')
    if out:
        groups = collections.defaultdict(list)
        for m in out:
            groups[m['tag'], m['layout'], m['layer']].append(m)
        lines += ['', '| Bitstream | Layout / layer | pad median | n |', '|---|---|---:|---:|']
        for (tag, layout, layer), ms in sorted(groups.items()):
            lines.append(f'| {tag} | {layout} / {layer} | {statistics.median(m["pad"] for m in ms):,.0f} | {len(ms)} |')
    (_ws.resource(OUT / 'TOTAL.md')).write_text('\n'.join(lines) + '\n')
    print('\n'.join(lines))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('action', choices=('prepare', 'validate', 'build', 'run', 'summarize'))
    ap.add_argument('--tags', nargs='+', choices=sweep.TAGS, default=list(sweep.TAGS))
    args = ap.parse_args()
    if args.action == 'run':
        run(args.tags)
    else:
        globals()[args.action]()


if __name__ == '__main__':
    main()
