#!/usr/bin/env python3
"""dInput batch-32 suite timed like the network forward: padding, kernel, compaction.

  prepare    selection.json:
             - every componentwise-maximal vector-register block of dinput_n32_single
               (sl/db only, Uk=1, with its small-baseline and batch-unroll controls);
             - every NHWC block also with the r/s taps (1,1), (1,3), (3,1);
             - the forward-winner unrolls of dinput_forward_unroll not already present,
               the NHWC ones with all four tap forms.
             Every kernel is eligible on all six bitstreams, every LMUL.
  validate   sampled Spike runs of the new harness, one kernel per layout and layer.
  build      one linked kernel per binary, SD package and archive.
  run        board execution, single-kernel 10-second protocol of dinput_sweep.py.
  summarize  measurements_total.csv and TOTAL.md: pad, kernel, compaction, total.

Timing per call, all 32 images at once (fence; csrr cycle):
  pad         dense dO -> zero-padded kernel input, as the network glue pads
              (memset_vectorized_zero_f32 + one memcpy_vectorized_f32 per row);
  kernel      the dInput kernel alone, the window of the earlier suites;
  compaction  Flat only: stream output -> dense dI, one memcpy per row (glue_flat.h).
The CASE line keeps the kernel cycles, so the dinput_sweep.py runner is unchanged.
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
import copy
import csv
import json
import re
import signal
import statistics
from workspace_paths import subprocess
import sys
import tarfile
from pathlib import Path

import dinput_sweep as sweep

ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_total')
SUBDIR = 'dinput_n32_total'
KERNELS = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/n32_total')
BASE = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')
FORWARD = _ws.resource(_workspace_root / 'experiments/fpga/dinput_forward_unroll')
TAPS = ((3, 3), (1, 3), (3, 1), (1, 1))
sys.path.insert(0, str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')))
import pool_emit  # noqa: E402

TIMING = re.compile(r'^TIMING (\w+) pad=(\d+) kernel=(\d+) compaction=(\d+) total=(\d+)$', re.M)
# whole=True drivers: one interval from the start of padding to the end of compaction.
WHOLE = re.compile(r'^WHOLE (\w+) cycles=(\d+)$', re.M)

# Verbatim from vggnet_fwd/src/kernel/utils.c: the routines the network glue times.
VECTOR_COPY = r'''
__attribute__((noinline)) void memset_vectorized_zero_f32(float *dst, size_t n_elements)
{
    size_t vlmax;
    asm volatile("vsetvli %0, zero, e32, m8, ta, ma" : "=r"(vlmax));
    asm volatile("vmv.v.i v16, 0");
    while (n_elements > 0) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n_elements));
        asm volatile("vse32.v v16, (%0)" :: "r"(dst) : "memory");
        dst += vl;
        n_elements -= vl;
    }
}

__attribute__((noinline)) void memcpy_vectorized_f32(float *dst, const float *src, size_t n_elements)
{
    while (n_elements > 0) {
        size_t vl;
        asm volatile("vsetvli %0, %1, e32, m8, ta, ma" : "=r"(vl) : "r"(n_elements));
        asm volatile("vle32.v v16, (%0)" :: "r"(src) : "memory");
        asm volatile("vse32.v v16, (%0)" :: "r"(dst) : "memory");
        src += vl;
        dst += vl;
        n_elements -= vl;
    }
}
'''

# Per layout: dense dO declaration, its initialization, the timed padding, the
# timed compaction and the output element the check reads.
LAYOUT = {
    'nchw': dict(
        dense='float dO_dense[N][K][P][Q];',
        init='for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)\n'
             '  dO_dense[n][k][h][w]=(float)dy(n,k,h,w);',
        pad='memset_vectorized_zero_f32(&I[0][0][0][0], (size_t)N * K * (P + 2) * (Q + 2));\n'
            'for (int n = 0; n < N; ++n)\n'
            '    for (int k = 0; k < K; ++k)\n'
            '        for (int y = 0; y < P; ++y)\n'
            '            memcpy_vectorized_f32(&I[n][k][y + 1][1], &dO_dense[n][k][y][0], Q);',
        compact='', result='OUTPUT(n,c,h,w)'),
    'nhwc': dict(
        dense='float dO_dense[N][P][Q][K];',
        init='for(int n=0;n<N;n++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)for(int k=0;k<K;k++)\n'
             '  dO_dense[n][h][w][k]=(float)dy(n,k,h,w);',
        # A padded NHWC row holds Q*K contiguous elements after the left border pixel.
        pad='memset_vectorized_zero_f32(&I[0][0][0][0], (size_t)N * (P + 2) * (Q + 2) * K);\n'
            'for (int n = 0; n < N; ++n)\n'
            '    for (int y = 0; y < P; ++y)\n'
            '        memcpy_vectorized_f32(&I[n][y + 1][1][0], &dO_dense[n][y][0][0], (size_t)Q * K);',
        compact='', result='OUTPUT(n,c,h,w)'),
    'flat': dict(
        dense='float dO_dense[N][K][P][Q];\nfloat dI_dense[N][C][P][Q];',
        init='for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++)\n'
             '  dO_dense[n][k][h][w]=(float)dy(n,k,h,w);',
        # Each channel is (P+2) rows of WP plus the 2 positions the last stream row reads.
        pad='memset_vectorized_zero_f32(&I[0][0][0], (size_t)N * K * INPUT_STORAGE);\n'
            'for (int n = 0; n < N; ++n)\n'
            '    for (int k = 0; k < K; ++k)\n'
            '        for (int y = 0; y < P; ++y)\n'
            '            memcpy_vectorized_f32(&I[n][k][(y + 1) * WP + 1], &dO_dense[n][k][y][0], Q);',
        # Drop the 2 garbage positions at the end of every stream row.
        compact='for (int n = 0; n < N; ++n)\n'
                '    for (int c = 0; c < C; ++c)\n'
                '        for (int y = 0; y < P; ++y)\n'
                '            memcpy_vectorized_f32(&dI_dense[n][c][y][0], &O[n][c][y * WP], Q);',
        result='dI_dense[n][c][h][w]'),
}


def driver(group, rows, whole=False):
    """Single-kernel FPGA/Spike driver with timed padding and compaction.

    whole=True times padding, kernel and compaction as one operation, with no cycle reads in between."""
    assert len(rows) == 1
    row = rows[0]
    layout = LAYOUT[row['layout']]
    flat = row['layout'] == 'flat'
    header = sweep.base.HERE / ('scalar/flat/flat.h' if flat else 'scalar/dinput.h')
    declarations = '\n'.join(line for line in (_ws.resource(ROOT / row['source'])).read_text().splitlines()
                             if re.match(r'^float [IWO]\[', line))
    poison = ['for(size_t z=0;z<sizeof(I)/sizeof(float);z++)((float*)I)[z]=1234567.0f;',
              'for(size_t z=0;z<sizeof(O)/sizeof(float);z++)((float*)O)[z]=1234567.0f;']
    if flat:
        poison.append('for(size_t z=0;z<sizeof(dI_dense)/sizeof(float);z++)((float*)dI_dense)[z]=1234567.0f;')
    lines = ['#include <stdint.h>', '#include <stddef.h>', '#include <string.h>',
             '#include "printf.h"', f'#include "{header}"', declarations, layout['dense'],
             'extern const float di_expected[];', f'void {row["function"]}(void);',
             'typedef struct { const char *name; void (*fn)(void); } di_case;',
             'static const di_case cases[] = {', '{"' + row['name'] + '", ' + row['function'] + '},', '};',
             'typedef struct { uint32_t count; uint32_t indices[1]; } di_select;',
             'volatile di_select di_selection = {1, {0}};',
             'static inline uint64_t cycles(void) { uint64_t x; asm volatile("fence; csrr %0, cycle" : "=r"(x) :: "memory"); return x; }',
             'static int dy(int n,int k,int h,int w) {return n-31+(k*5+h*3+w)%7-3;}',
             'static int fw(int k,int c,int r,int s) {return (k*3+c*5+r*7+s*11)%13-6;}',
             VECTOR_COPY,
             '__attribute__((noinline)) static void pad_input(void) {', layout['pad'], '}',
             '__attribute__((noinline)) static void compact_output(void) {', layout['compact'], '}',
             # As vggnet_fwd/src/main.c: the .bin stops at __bss_start (build() drops .l2),
             # so .bss, its orphan .bss.* sections and .l2 are cleared before any use.
             '#ifndef SPIKE', 'extern char __bss_start[];', 'extern char bss_orphans_end[] __asm__("timer");', '#endif',
             'int main(void) {',
             '#ifndef SPIKE',
             'memset_vectorized_zero_f32((float *)__bss_start, (size_t)(bss_orphans_end - __bss_start) / sizeof(float));',
             '#endif',
             'size_t vlmax; asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));',
             f'printf("DINPUT group={group} N=32 DATASETS=1 VLEN=%lu selected=%u\\n", vlmax*32,di_selection.count);',
             'memset(W,0,sizeof(W));', layout['init'],
             'for(int c=0;c<C;c++)for(int k=0;k<K;k++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)',
             '  WEIGHT(c,k,r,s)=(float)fw(k,c,2-r,2-s);',
             'unsigned failures=0;', 'if(di_selection.count>1)return 254;',
             'for(unsigned j=0;j<di_selection.count;j++) {',
             'unsigned test=di_selection.indices[j];', 'if(test>=1)return 253;',
             # Poison: a skipped padding or compaction cannot pass the full check.
             *poison,
             *(['uint64_t t0=cycles();', 'pad_input();', 'cases[test].fn();', 'compact_output();', 'uint64_t t1=cycles();']
               if whole else
               ['uint64_t t0=cycles();', 'pad_input();', 'uint64_t t1=cycles();',
                'cases[test].fn();', 'uint64_t t2=cycles();',
                'compact_output();', 'uint64_t t3=cycles();']),
             'size_t bad=0;',
             'for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++) {',
             'size_t z=(((size_t)n*C+c)*P+h)*Q+w;',
             f'if({layout["result"]}!=di_expected[z]) {{',
             'if(bad==0)printf("BAD index=%lu\\n",(unsigned long)z);', 'bad++;', '}', '}',
             'printf("CASE %s %s cycles=%lu checked=%lu bad=%lu\\n",cases[test].name,bad?"FAIL":"PASS",(unsigned long)'
             + ('(t1-t0)' if whole else '(t2-t1)') + ',(unsigned long)(N*C*P*Q),(unsigned long)bad);',
             'printf("WHOLE %s cycles=%lu\\n",cases[test].name,(unsigned long)(t1-t0));' if whole else
             'printf("TIMING %s pad=%lu kernel=%lu compaction=%lu total=%lu\\n",cases[test].name,(unsigned long)(t1-t0),(unsigned long)(t2-t1),(unsigned long)(t3-t2),(unsigned long)(t3-t0));',
             'failures+=(bad!=0);', '}',
             'printf("COMPLETE %u kernels failures=%u datasets=1\\n",di_selection.count,failures);',
             'return failures>250?250:failures;', '}']
    return '\n'.join(lines) + '\n'


def configure():
    sweep.OUT = OUT
    sweep.SD_SUBDIR = SUBDIR
    sweep.driver = driver
    install_strip_l2()


def install_strip_l2():
    # Without .l2 the .bin stops at .rodata/.sdata, before the ~17 MB of zero
    # .bss (the dense dO/dI arrays included); main() clears it. ELF unchanged.
    if not getattr(sweep.command, 'strips_l2', False):
        command = sweep.command
        def strip_l2(args, log, timeout=180, cwd=None):
            if args and args[0] == sweep.OBJCOPY and list(map(str, args[1:3])) == ['-O', 'binary']:
                args = [args[0], '-O', 'binary', '--remove-section=.l2', *args[3:]]
            return command(args, log, timeout, cwd)
        strip_l2.strips_l2 = True
        sweep.command = strip_l2


def check_image(info, arrays=('I', 'W', 'O', 'dO_dense', 'dI_dense')):
    """As vggnet_fwd/build.sh: NOBITS only in [__bss_start, timer), nothing but .l2
    with contents after __bss_start, and the .bin ends at __bss_start (up to its ALIGN(16))."""
    elf = _ws.resource(_ws.resource(ROOT / info['build_directory']) / 'study.elf')
    sections = []
    for line in subprocess.check_output([str(_ws.resource(sweep.CC.with_name('llvm-readelf'))), '-S', '-W', str(elf)], text=True).splitlines():
        f = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]{16})\s+[0-9a-f]+\s+([0-9a-f]+)\s+\S+\s+(\S+)', line)
        if f and 'A' in f[5]:
            sections.append((f[1], f[2], int(f[3], 16), int(f[4], 16)))
    symbols = {}
    for line in subprocess.check_output([str(sweep.NM), '-S', str(elf)], text=True).splitlines():
        f = line.split()
        if len(f) >= 3:
            symbols[f[-1]] = (int(f[0], 16), int(f[1], 16) if len(f) == 4 else 0)
    lo, hi = symbols['__bss_start'][0], symbols['timer'][0]
    for name, kind, address, size in sections:
        if kind == 'NOBITS' and size:
            assert lo <= address and address + size <= hi, (info['name'], name)
        if kind == 'PROGBITS' and name != '.l2' and size:
            assert address + size <= lo, (info['name'], name)
    for name in arrays:
        if name in symbols:
            assert lo <= symbols[name][0] and sum(symbols[name]) <= hi < 0x4e000000, (info['name'], name)
    binary = _ws.resource(_ws.resource(ROOT / info['build_directory']) / 'study.fpga.bin')
    end = 0x40000000 + binary.stat().st_size
    assert lo - 16 < end <= lo, (info['name'], hex(end), hex(lo))
    assert info['selection_address'] + 8 <= lo


def generate(row, taps, name):
    """A tap-unroll variant of an existing row, emitted by the unchanged generator."""
    meta = json.loads((_ws.resource(ROOT / row['baseline_metadata'])).read_text())
    source = _ws.resource(ROOT / row['source'])
    variant = copy.deepcopy(row)
    variant.update(name=name, function='dp_' + name, tap_unroll=list(taps), baseline_name=row['name'])
    variant['factors'].update(r=taps[0], s=taps[1])
    directory = _ws.resource(_ws.resource(KERNELS / row['group']) / name)
    directory.mkdir(parents=True, exist_ok=True)
    rvv, scalar, info = pool_emit.generate(source, meta, row['lmul'], row['lowering_factors'], row['mode'],
                                           tap_unroll=tuple(taps))
    rvv = pool_emit.linked_source(rvv, variant['function'])
    assert rvv.count('vsetvli') == 1 and 'vfslide' not in rvv
    assert info['registers_reserved'] == row['registers']
    sweep.write_if_changed(_ws.resource(directory / 'rvv.c'), rvv)
    sweep.write_if_changed(_ws.resource(directory / 'scalar.c'), scalar)
    sweep.save(_ws.resource(directory / 'metadata.json'), dict(baseline=row['production_source'], tap_unroll=list(taps), lowering=info))
    variant.update(production_source=str(_ws.relative(_ws.resource(directory / 'rvv.c'), ROOT)),
                   source_sha256=sweep.sha(_ws.resource(directory / 'rvv.c')), lowering=info, directory=str(directory))
    return variant


def tapped(name, taps):
    base = re.sub(r'_r\ds\d$', '', name)
    return base if tuple(taps) == (3, 3) else f'{base}_r{taps[0]}s{taps[1]}'


def prepare():
    OUT.mkdir(exist_ok=True)
    base_rows = json.loads((_ws.resource(BASE / 'selection.json')).read_text())['rows']
    forward_rows = json.loads((_ws.resource(FORWARD / 'selection.json')).read_text())['rows']
    rows, origin, dropped = [], {}, []
    for row in base_rows:
        if row['mode'] not in ('sl', 'db'):
            dropped.append(dict(group=row['group'], name=row['name'], reason='only sl and db access modes'))
            continue
        row = dict(copy.deepcopy(row), tap_unroll=[3, 3])
        rows.append(row)
        origin[row['group'], row['name']] = 'maximal_vector_block' if not row['control'] else row['control_reason']
    present = {(r['group'], r['name']) for r in rows}
    for row in forward_rows:
        if (row['group'], row['name']) in present:
            continue
        row = copy.deepcopy(row)
        rows.append(row)
        present.add((row['group'], row['name']))
        origin[row['group'], row['name']] = 'forward_winner_unroll'
    # Every NHWC block in all four tap forms: (3,3) is the existing source;
    # for the forward rows (1,1) is, and the other three are generated here.
    variants = []
    for row in [r for r in rows if r['layout'] == 'nhwc']:
        for taps in TAPS:
            if list(taps) == row.get('tap_unroll', [3, 3]):
                continue
            name = tapped(row['name'], taps)
            if (row['group'], name) in present:
                continue
            variant = generate(row, taps, name)
            variants.append(variant)
            present.add((row['group'], name))
            origin[row['group'], name] = origin[row['group'], row['name']] + f'_taps_r{taps[0]}s{taps[1]}'
    rows += variants
    for row in rows:
        row['eligible_tags'] = list(sweep.TAGS)
        row['origin'] = origin[row['group'], row['name']]
        assert sweep.sha(_ws.resource(ROOT / row['production_source'])) == row['source_sha256'], row['name']
        assert row['mode'] in ('sl', 'db')
    rows.sort(key=lambda r: (r['group'], r['origin'] != 'small_baseline', r['lmul'], r['name']))
    assert len({(r['group'], r['name']) for r in rows}) == len(rows)
    result = dict(created=sweep.now(), protocol=sweep.PROTOCOL, execution_limit_seconds=sweep.EXECUTION_SECONDS,
                  batch=32, datasets=1, kernels_per_binary=1, unique_sources=len(rows),
                  timing='pad (dense dO -> padded input), kernel, compaction (Flat stream -> dense dI), total',
                  policy='maximal vector-register blocks (sl/db, Uk=1) + controls; NHWC r/s taps (3,3),(1,3),(3,1),(1,1); '
                         'forward-winner unrolls; all six bitstreams, every LMUL',
                  by_origin=dict(collections.Counter(r['origin'].split('_taps')[0] + ('+taps' if '_taps' in r['origin'] else '')
                                                     for r in rows)),
                  by_group=dict(collections.Counter(r['group'] for r in rows)),
                  by_tag={t: len(rows) for t in sweep.TAGS}, executions=len(rows) * len(sweep.TAGS),
                  dropped=dropped, base_selection_sha256=sweep.sha(_ws.resource(BASE / 'selection.json')),
                  forward_selection_sha256=sweep.sha(_ws.resource(FORWARD / 'selection.json')),
                  generator_sha256=sweep.sha(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/rvv_schedule.py')), rows=rows)
    sweep.save(_ws.resource(OUT / 'selection.json'), result)
    sweep.save(_ws.resource(OUT / 'execution_policy.json'), dict(excluded_lmuls=[], reason='User 2026-11-01: every kernel on all six bitstreams'))
    print('PREPARED', len(rows), 'kernels,', result['executions'], 'executions', json.dumps(result['by_origin']), flush=True)


def validate():
    """Spike: the new harness, linked with one kernel per layout and layer."""
    import spike_smoke as spike
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    chosen = []
    for group in sorted(selection['by_group']):
        candidates = [r for r in selection['rows'] if r['group'] == group]
        # Rolled taps where available, so the NHWC loop forms are exercised.
        chosen.append(sorted(candidates, key=lambda r: (r.get('tap_unroll') != [1, 1], r['lmul'], r['name']))[0])
    directory = _ws.resource(OUT / 'validation/spike')
    directory.mkdir(parents=True, exist_ok=True)
    spike.OUT = directory
    rt = spike.runtime()
    results = [spike_check(row, directory, rt) for row in chosen]
    sweep.save(_ws.resource(OUT / 'validation.json'), dict(complete=all(r['passed'] for r in results), sampled=True,
                                            kernels=len(results), results=results))
    assert all(r['passed'] for r in results)


def spike_check(row, directory, rt, whole=False):
    """One kernel in the new harness on Spike: dI checked in full, the timings present."""
    import spike_smoke as spike
    d = _ws.resource(_ws.resource(directory / row['group']) / row['name'])
    d.mkdir(parents=True, exist_ok=True)
    ref = sweep.reference(row['layer'])
    asm = _ws.resource(d / 'reference.S')
    asm.write_text('.section .rodata\n.balign 4\n.global di_expected\ndi_expected:\n.incbin "' + str(ref) + '"\n')
    shape = dict(N=32, **sweep.base.LAYERS[row['layer']], NHWC=int(row['layout'] == 'nhwc'))
    source = _ws.resource(d / 'main.c')
    source.write_text(driver(row['group'], [row], whole))
    objects = [spike.compile_one(source, _ws.resource(d / 'main.o'), [f'-D{k}={v}' for k, v in shape.items()]),
               spike.compile_one(asm, _ws.resource(d / 'reference.o')),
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
    case = sweep.CASE.search(text)
    timing = (WHOLE if whole else TIMING).search(text)
    ok = rc == 0 and case and case[2] == 'PASS' and timing and int(case[5]) == 0
    ok = ok and 'COMPLETE 1 kernels failures=0' in text
    names = ('whole',) if whole else ('pad', 'kernel', 'compaction', 'total')
    result = dict(group=row['group'], name=row['name'], vlen=vlen, passed=bool(ok),
                  timing=dict(zip(names, map(int, timing.groups()[1:]))) if timing else None,
                  log=str(_ws.relative(log, ROOT)))
    print('SPIKE', 'PASS' if ok else 'FAIL', row['group'], row['name'], result['timing'], flush=True)
    return result


def build():
    configure()
    selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
    for layer in ('conv1_2', 'conv2_2'):
        sweep.reference(layer)
    reductions = tuple(sorted({r['factors']['k'] for r in selection['rows']}))
    with concurrent.futures.ThreadPoolExecutor(2) as workers:
        builds = list(workers.map(lambda row: sweep.build(row['group'], [row], reductions), selection['rows']))
    for info in builds:
        check_image(info)
    images = sweep.package(builds)
    names = {i['sd_name'] for i in images}
    for path in _ws.glob_paths(_ws.resource(_ws.resource(OUT / 'sd_card/conv') / SUBDIR), '*.bin'):
        if path.name not in names:
            path.unlink()
    sweep.save(_ws.resource(OUT / 'package_audit.json'), dict(complete=True, binaries=len(images), exactly_one_linked_kernel_per_binary=True,
               source_hashes_verified=True, no_double_instructions=True, no_whole_vector_spills=True,
               timed_padding=True, timed_compaction_flat=True))
    directory = _ws.resource(OUT / 'deploy')
    directory.mkdir(exist_ok=True)
    archive = _ws.resource(directory / 'sd_package.tar.gz')
    with tarfile.open(archive, 'w:gz') as tar:
        for path in sorted(_ws.iterdir(_ws.resource(_ws.resource(OUT / 'sd_card/conv') / SUBDIR))):
            if path.is_file():
                tar.add(path, arcname=f'conv/{SUBDIR}/' + path.name)
    print('ARCHIVE', archive.stat().st_size, 'bytes,', len(images), 'binaries', flush=True)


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
    runner = sweep.Runner(selection, argparse.Namespace(tags=tags))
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
    measured, timeouts = {}, {}
    for path in sorted(_ws.glob_paths(_ws.resource(OUT / 'runs'), '*/dose_*/metadata.json')):
        record = json.loads(path.read_text())
        if record.get('status') in ('timeout', 'trap'):
            timeouts[record['tag'], record['group'], record['names'][0]] = record['status'].upper()
            continue
        if record.get('status') != 'complete':
            continue
        raw = _ws.resource(path.with_name('result.txt')).read_text()
        assert sweep.sha(_ws.resource(path.with_name('result.txt'))) == record['result_sha256']
        times = {m[0]: m for m in TIMING.findall(raw)}
        for result in record['results']:
            name, pad, kernel, compaction, total = times[result['name']]
            assert int(kernel) == result['cycles']
            measured[record['tag'], record['group'], name] = dict(
                tag=record['tag'], group=record['group'], name=name, status=result['status'],
                pad=int(pad), kernel=int(kernel), compaction=int(compaction), total=int(total),
                metadata=str(_ws.relative(path, ROOT)))
    out = []
    for (tag, group, name), m in sorted(measured.items()):
        r = rows[group, name]
        out.append(dict(m, layout=r['layout'], layer=r['layer'], lmul=r['lmul'], mode=r['mode'],
                        Un=r['factors']['n'], Uc=r['factors']['c'], Uh=r['factors']['h'], Uw=r['factors']['w'],
                        Uk=r['factors']['k'], Ur=r.get('tap_unroll', [3, 3])[0], Us=r.get('tap_unroll', [3, 3])[1],
                        origin=r['origin']))
    if out:
        with (_ws.resource(OUT / 'measurements_total.csv')).open('w', newline='') as f:
            writer = csv.DictWriter(f, fieldnames=list(out[0]))
            writer.writeheader()
            writer.writerows(out)
    best = collections.OrderedDict()
    for m in out:
        if m['status'] != 'PASS':
            continue
        key = (m['tag'], m['layout'], m['layer'])
        if key not in best or m['total'] < best[key]['total']:
            best[key] = m
    lines = ['# dInput batch 32: padding + kernel + compaction', '',
             f'Executions: {len(out)} measured, {len(timeouts)} timeouts/traps, of {selection["executions"]}.', '',
             '| Bitstream | Layout / layer | Best by total | pad | kernel | compaction | total |',
             '|---|---|---|---:|---:|---:|---:|']
    for (tag, layout, layer), m in sorted(best.items()):
        lines.append(f'| {tag} | {layout} / {layer} | {m["name"]} | {m["pad"]:,} | {m["kernel"]:,} | '
                     f'{m["compaction"]:,} | {m["total"]:,} |')
    if out:
        lines += ['', 'Median pad and compaction per bitstream, layout and layer (kernel-independent work):', '',
                  '| Bitstream | Layout / layer | pad median | compaction median | n |', '|---|---|---:|---:|---:|']
        groups = collections.defaultdict(list)
        for m in out:
            groups[m['tag'], m['layout'], m['layer']].append(m)
        for (tag, layout, layer), ms in sorted(groups.items()):
            lines.append(f'| {tag} | {layout} / {layer} | {statistics.median(m["pad"] for m in ms):,.0f} | '
                         f'{statistics.median(m["compaction"] for m in ms):,.0f} | {len(ms)} |')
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
