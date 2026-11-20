#!/usr/bin/env python3
"""Build and measure existing batch-32 dInput sources one at a time.

No kernel generation. Select componentwise-maximal output blocks at Uk=1.
Keep preferred-access baselines and existing vector batch-block controls.
One deterministic dataset; independent scatter reference, checked in full.
Each binary links exactly one kernel and is run with a ten-second deadline.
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
import concurrent.futures
from collections import Counter
import datetime
import hashlib
import json
import math
from pathlib import Path
import re
import resource
import signal
import struct
from workspace_paths import subprocess
import sys
import time
import uuid

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
sys.path.insert(0, str(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')))
import prepare as base
from select_pool import coverage, TEMPS
from deploy_uart_jtag import step
from dinput_policy import excluded_lmuls, allowed_lmul_tags, execution_enabled

ARA = _ws.resource(Path.home() / 'ara')
CC = _ws.resource(ARA / 'install/riscv-llvm/bin/clang')
NM = _ws.resource(CC.with_name('llvm-nm'))
OBJDUMP = _ws.resource(CC.with_name('llvm-objdump'))
OBJCOPY = _ws.resource(CC.with_name('llvm-objcopy'))
SYSROOT = _ws.resource(ARA / 'install/riscv-llvm/riscv64-unknown-elf')
OUT = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')
SD_SUBDIR = 'dinput_n32_single'
PROTOCOL = 'single_kernel_10s'
EXECUTION_SECONDS = 10
TAGS = ('L4_V512', 'L2_V256', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L4_V8192')
FLAGS = ['-march=rv64imafc_zve64f', '-mabi=lp64', '-mno-relax',
         f'--sysroot={SYSROOT}', f'-resource-dir={ARA}/install/riscv-llvm-fp16only-rt/resource-dir',
         '-fno-vectorize', '-fno-slp-vectorize', '-mllvm', '-scalable-vectorization=off',
         '-mllvm', '-riscv-v-vector-bits-min=0', '-mno-implicit-float', '-mcmodel=medany',
         '-O3', '-g0', '-fno-fast-math', '-ffp-contract=off', '-fno-common',
         '-fno-builtin-printf', '-ffunction-sections', '-fdata-sections', '-DFPGA=1',
         '-std=gnu99', '-Wno-unused-command-line-argument', f'-I{ARA}/apps/common']


def sha(path):
    return hashlib.sha256(_ws.resource(Path(path)).read_bytes()).hexdigest()


def now():
    return datetime.datetime.now().astimezone().isoformat(timespec='seconds')


def save(path, value):
    path = _ws.resource(Path(path))
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = _ws.resource(path.with_suffix(path.suffix + '.tmp'))
    tmp.write_text(json.dumps(value, indent=2) + '\n')
    tmp.replace(path)


def limited():
    resource.setrlimit(resource.RLIMIT_AS, (2 << 30, 2 << 30))


def command(args, log, timeout=180, cwd=None):
    # Bound compiler jobs only. Vivado maps device databases larger than 2 GiB.
    limit_compiler = str(args[0]) in (str(CC), 'gcc')
    with _ws.resource(Path(log)).open('w') as f:
        r = subprocess.run(list(map(str, args)), cwd=cwd, stdout=f, stderr=subprocess.STDOUT,
                           timeout=timeout, preexec_fn=limited if limit_compiler else None)
    if r.returncode:
        raise RuntimeError(f'Command failed ({r.returncode}); see {log}')


def program_with_port_retry(tag, directory):
    """Retry only the transient cs_server port conflict, before core release."""
    program_log = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs') / f'program_{tag}.log')
    for attempt in range(1, 4):
        try:
            command(['bash', _ws.resource(_workspace_root / 'tools/fpga/run_board.sh'), 'program', tag],
                    _ws.resource(directory / 'program_wrapper.log'), timeout=100)
        except RuntimeError:
            details = program_log.read_text() if program_log.exists() else ''
            (_ws.resource(directory / f'program_failed_attempt_{attempt}.log')).write_text(details)
            wrapper = _ws.resource(directory / 'program_wrapper.log')
            if wrapper.exists():
                (_ws.resource(directory / f'program_wrapper_failed_attempt_{attempt}.log')).write_bytes(wrapper.read_bytes())
            if 'Cannot start server on port 3042: already in use.' not in details or attempt == 3:
                raise
            print(f'PROGRAM_PORT_RETRY {tag} attempt={attempt}/3; kernel not started', flush=True)
            time.sleep(3 * attempt)
        else:
            (_ws.resource(directory / 'program.log')).write_bytes(program_log.read_bytes())
            return


def maximal(row):
    axes = {'flat': ('n', 'c'), 'nchw': ('n', 'c', 'h'), 'nhwc': ('n', 'h', 'w')}[row['layout']]
    shape = base.LAYERS[row['layer']]
    extents = dict(n=row['batch'], c=shape['C'], h=shape['P'], w=shape['Q'])
    factors = row['factors']
    cap = 32 // row['lmul'] - TEMPS[row['mode']]
    for axis in axes:
        upper = min(cap, extents[axis], row['cache_tiles'][axis], 2 if axis == 'n' else cap)
        for value in range(factors[axis] + 1, upper + 1):
            extended = dict(factors, **{axis: value})
            if math.prod(extended[a] for a in axes) > cap:
                continue
            share = math.prod(coverage(extents[a], row['cache_tiles'][a], extended[a]) for a in axes)
            if share >= .75:
                return False
    return True


def select():
    pool_path = _ws.resource(base.CATALOGUE / 'pool.json')
    pool = json.loads(pool_path.read_text())
    rows, excluded = [], []
    for row in pool['rows']:
        if row['batch'] != 32:
            continue
        preferred = 'db' if row['layout'] == 'nhwc' else 'sl'
        reason = None
        if row['factors']['k'] != 1:
            reason = 'reduction unroll does not add live vector groups'
        elif row['control']:
            if row['control_reason'] not in ('small_baseline', 'batch_unroll_4') or row['mode'] != preferred:
                reason = 'access-mode comparison outside vector-blocking sweep'
        elif not maximal(row):
            reason = 'output block has a feasible extension'
        if reason:
            excluded.append(dict(group=row['group'], name=row['name'], reason=reason,
                                 source=str(_ws.relative(_ws.resource(base.case_dir(row) / 'rvv.c'), ROOT))))
            continue
        row = dict(row)
        source = _ws.resource(base.case_dir(row) / 'rvv.c')
        result = json.loads(_ws.resource(source.with_name('result.json')).read_text())
        assert sha(source) == result['artifacts']['rvv.c'], source
        row.update(production_source=str(_ws.relative(source, ROOT)), scalar_source_sha256=row['source_sha256'], source_sha256=sha(source),
                   function=result['function'])
        rows.append(row)
    # Controls first provide an early known reference. Keep the rest deterministic.
    rows.sort(key=lambda r: (r['group'], r['control_reason'] != 'small_baseline',
                             r['lmul'], r['factors']['k'], r['name']))
    result = dict(created=now(), batch=32, datasets=1, pool_sha256=sha(pool_path),
                  protocol=PROTOCOL, kernels_per_binary=1,
                  execution_limit_seconds=EXECUTION_SECONDS,
                  policy='componentwise maximal vector output blocks; Uk=1; preferred-access baselines and vector batch-block controls',
                  new_kernel_generation=False, unique_sources=len(rows),
                  non_vector_register_unrolls_scheduled=False,
                  excluded_sources_preserved=len(excluded),
                  controls=sum(r['control'] for r in rows),
                  by_group=dict(Counter(r['group'] for r in rows)),
                  by_tag={t: sum(t in r['eligible_tags'] for r in rows) for t in TAGS}, rows=rows)
    save(_ws.resource(OUT / 'selection.json'), result)
    save(_ws.resource(OUT / 'excluded.json'), dict(batch=32, deleted=False, rows=excluded))
    return result


def write_if_changed(path, data):
    if not path.exists() or path.read_text() != data:
        path.write_text(data)


def compile_one(source, target, extra=()):
    cmd = [CC, *FLAGS, *extra, '-c', source, '-o', target]
    key = hashlib.sha256(source.read_bytes() + json.dumps(list(map(str, cmd))).encode()).hexdigest()
    stamp = _ws.resource(target.with_suffix('.key'))
    if not target.exists() or not stamp.exists() or stamp.read_text() != key:
        command(cmd, _ws.resource(target.with_suffix('.compile.log')))
        stamp.write_text(key)
    return target


def reference(layer):
    directory = _ws.resource(_ws.resource(OUT / 'references') / layer)
    directory.mkdir(parents=True, exist_ok=True)
    path = _ws.resource(directory / 'reference.bin')
    checker = _ws.resource(base.HERE / 'validation/check.c')
    scalar = base.TILED / f'nchw_{layer}_n32/out.c'
    key = hashlib.sha256(checker.read_bytes() + scalar.read_bytes()).hexdigest()
    stamp = _ws.resource(directory / 'reference.key')
    if not path.exists() or not stamp.exists() or stamp.read_text() != key:
        text = checker.read_text().replace('#include "../scalar/dinput.h"',
                                           f'#include "{base.HERE}/scalar/dinput.h"')
        dump = '''
  FILE *dump=fopen("reference.bin","wb"); if(!dump)return 4;
  for(size_t z=0;z<size;z++) { float v=(float)ref[z]; if(fwrite(&v,sizeof(v),1,dump)!=1)return 5; }
  if(fclose(dump))return 6;
'''
        text = text.replace('  dinput();', dump + '\n  dinput();')
        source = _ws.resource(directory / 'reference.c')
        source.write_text(text)
        defs = [f'-D{k}={v}' for k, v in dict(N=32, **base.LAYERS[layer]).items()]
        command(['gcc', '-O2', '-std=c99', *defs, scalar, source, '-o', _ws.resource(directory / 'reference.check')],
                _ws.resource(directory / 'build.log'))
        command([_ws.resource(directory / 'reference.check')], _ws.resource(directory / 'check.log'), cwd=directory)
        assert 'RESULT PASS' in (_ws.resource(directory / 'check.log')).read_text()
        stamp.write_text(key)
    shape = base.LAYERS[layer]
    assert path.stat().st_size == 32 * shape['C'] * shape['P'] * shape['Q'] * 4
    return path


def driver(group, rows):
    row = rows[0]
    flat = row['layout'] == 'flat'
    header = base.HERE / ('scalar/flat/flat.h' if flat else 'scalar/dinput.h')
    declarations = '\n'.join(line for line in (_ws.resource(ROOT / row['source'])).read_text().splitlines()
                             if re.match(r'^float [IWO]\[', line))
    lines = ['#include <stdint.h>', '#include <stddef.h>', '#include <string.h>',
             '#include "printf.h"', f'#include "{header}"', declarations,
             'extern const float di_expected[];']
    lines += [f'void {r["function"]}(void);' for r in rows]
    lines += ['typedef struct { const char *name; void (*fn)(void); } di_case;',
              'static const di_case cases[] = {']
    lines += ['{"' + r['name'] + '", ' + r['function'] + '},' for r in rows]
    lines += ['};', f'typedef struct {{ uint32_t count; uint32_t indices[{len(rows)}]; }} di_select;',
              'volatile di_select di_selection = {' + str(len(rows)) + ', {' +
              ','.join(str(i) for i in range(len(rows))) + '}};',
              'static inline uint64_t cycles(void) { uint64_t x; asm volatile("fence; csrr %0, cycle" : "=r"(x) :: "memory"); return x; }',
              'static int dy(int n,int k,int h,int w) {return n-31+(k*5+h*3+w)%7-3;}',
              'static int fw(int k,int c,int r,int s) {return (k*3+c*5+r*7+s*11)%13-6;}',
              'int main(void) {',
              'size_t vlmax; asm volatile("vsetvli %0, zero, e32, m1, ta, ma" : "=r"(vlmax));',
              f'printf("DINPUT group={group} N=32 DATASETS=1 VLEN=%lu selected=%u\\n", vlmax*32,di_selection.count);',
              'memset(I,0,sizeof(I));', 'memset(W,0,sizeof(W));',
              'for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int h=1;h<=P;h++)for(int w=1;w<=Q;w++)',
              '  INPUT(n,k,h,w)=(float)dy(n,k,h-1,w-1);',
              'for(int c=0;c<C;c++)for(int k=0;k<K;k++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)',
              '  WEIGHT(c,k,r,s)=(float)fw(k,c,2-r,2-s);',
              'unsigned failures=0;', f'if(di_selection.count>{len(rows)})return 254;',
              'for(unsigned j=0;j<di_selection.count;j++) {',
              'unsigned test=di_selection.indices[j];', f'if(test>={len(rows)})return 253;',
              'for(size_t z=0;z<sizeof(O)/sizeof(float);z++)((float*)O)[z]=1234567.0f;',
              'uint64_t start=cycles();', 'cases[test].fn();', 'uint64_t elapsed=cycles()-start;',
              'size_t bad=0;',
              'for(int n=0;n<N;n++)for(int c=0;c<C;c++)for(int h=0;h<P;h++)for(int w=0;w<Q;w++) {',
              'size_t z=(((size_t)n*C+c)*P+h)*Q+w;',
              'if(OUTPUT(n,c,h,w)!=di_expected[z]) {',
              'if(bad==0)printf("BAD index=%lu\\n",(unsigned long)z);', 'bad++;', '}', '}',
              'printf("CASE %s %s cycles=%lu checked=%lu bad=%lu\\n",cases[test].name,bad?"FAIL":"PASS",(unsigned long)elapsed,(unsigned long)(N*C*P*Q),(unsigned long)bad);',
              'failures+=(bad!=0);', '}',
              'printf("COMPLETE %u kernels failures=%u datasets=1\\n",di_selection.count,failures);',
              'return failures>250?250:failures;', '}']
    return '\n'.join(lines) + '\n'


def build(group, rows, allowed_reduction_unrolls=(1,)):
    assert len(rows) == 1, 'Single-kernel protocol: link exactly one kernel'
    directory = _ws.resource(_ws.resource(_ws.resource(OUT / 'build') / group) / rows[0]['name'])
    directory.mkdir(parents=True, exist_ok=True)
    ref = reference(rows[0]['layer'])
    asm = _ws.resource(directory / 'reference.S')
    write_if_changed(asm, '# reference_sha256=' + sha(ref) + '\n.section .rodata\n.balign 4\n.global di_expected\ndi_expected:\n.incbin "' + str(ref) + '"\n')
    ref_obj = compile_one(asm, _ws.resource(directory / 'reference.o'))
    source = _ws.resource(directory / 'main.c')
    write_if_changed(source, driver(group, rows))
    shape = dict(N=32, **base.LAYERS[rows[0]['layer']], NHWC=int(rows[0]['layout'] == 'nhwc'))
    main = compile_one(source, _ws.resource(directory / 'main.o'), [f'-D{k}={v}' for k, v in shape.items()])
    def kernel(row):
        src = _ws.resource(ROOT / row['production_source'])
        assert sha(src) == row['source_sha256']
        target = compile_one(src, _ws.resource(directory / (row['name'] + '.o')))
        return target
    with concurrent.futures.ThreadPoolExecutor(max_workers=2) as executor:
        objects = list(executor.map(kernel, rows))
    runtime = [_ws.resource(_ws.resource(ARA / 'apps/common') / (p + '.o.fpga16')) for p in
               ('crt0.S', 'printf.c', 'string.c', 'serial.c', 'util.c')]
    elf = _ws.resource(directory / 'study.elf')
    cmd = [CC, *FLAGS, '-fuse-ld=lld', '-o', elf, *runtime, main, ref_obj, *objects,
           f'-L{SYSROOT}/lib/rv64imac/lp64', '-static', '-nostartfiles',
           _ws.resource(SYSROOT / 'lib/rv64imac/lp64/libm.a'), '-Wl,--gc-sections', '-T' + str(_ws.resource(_workspace_root / 'tools/fpga/link.fpga.ld'))]
    command(cmd, _ws.resource(directory / 'link.log'))
    binary = _ws.resource(directory / 'study.fpga.bin')
    command([OBJCOPY, '-O', 'binary', elf, binary], _ws.resource(directory / 'objcopy.log'))
    dis = subprocess.check_output([str(OBJDUMP), '--mattr=+v,+d', '-d', str(elf)], text=True)
    assert not re.search(r'\s(?:fld|fsd|f[a-z]+\.d|fcvt\.[a-z]+\.d|fcvt\.d\.[a-z]+|fmv\.d\.x|fmv\.x\.d)\s', dis), 'Unexpected D instruction'
    assert not re.search(r'\s(?:vl[1248]re\d+\.v|vs[1248]r\.v)\s', dis), 'Unexpected vector spill'
    symbols = {}
    for line in subprocess.check_output([str(NM), '-S', str(elf)], text=True).splitlines():
        f = line.split()
        if len(f) == 4:
            symbols[f[3]] = (int(f[0], 16), int(f[1], 16))
    assert symbols['di_selection'][1] == (len(rows) + 1) * 4
    assert symbols['_stack_top'][0] == 0x5ff00000 if '_stack_top' in symbols else True
    assert symbols['__bss_end'][0] < 0x4e000000
    assert all(symbols[a][0] + symbols[a][1] < 0x4e000000 for a in ('I', 'W', 'O'))
    assert {name for name in symbols if name.startswith('dp_')} == {r['function'] for r in rows}
    assert all(r['factors']['k'] in allowed_reduction_unrolls for r in rows)
    info = dict(group=group, name=rows[0]['name'], built=now(), kernels=len(rows),
                build_directory=str(_ws.relative(directory, ROOT)),
                protocol=PROTOCOL, execution_limit_seconds=EXECUTION_SECONDS,
                object_sha256=sha(objects[0]), elf_sha256=sha(elf),
                binary_sha256=sha(binary), binary_md5=hashlib.md5(binary.read_bytes()).hexdigest(),
                binary_size=binary.stat().st_size, selection_address=symbols['di_selection'][0],
                reference_sha256=sha(ref), no_double_instructions=True, no_whole_vector_spills=True,
                compiler=str(CC), flags=FLAGS, link_command=list(map(str, cmd)), rows=rows)
    save(_ws.resource(directory / 'build.json'), info)
    print(f'BUILT {group}/{rows[0]["name"]} kernels=1 bytes={binary.stat().st_size}', flush=True)
    return info


def package(builds, max_kernels=1):
    """Package binaries that each contain exactly one linked kernel function."""
    assert max_kernels == 1
    directory = _ws.resource(_ws.resource(_ws.resource(OUT / 'sd_card') / 'conv') / SD_SUBDIR)
    directory.mkdir(parents=True, exist_ok=True)
    images = []
    for build_info in builds:
        assert build_info['kernels'] == 1
        raw = (_ws.resource(_ws.resource(ROOT / build_info['build_directory']) / 'study.fpga.bin')).read_bytes()
        start = build_info['selection_address'] - 0x40000000
        by_lmul = {}
        for i, row in enumerate(build_info['rows']):
            by_lmul.setdefault(row['lmul'], []).append(i)
        for lmul, indices in sorted(by_lmul.items()):
            for part, begin in enumerate(range(0, len(indices), max_kernels)):
                chosen = indices[begin:begin + max_kernels]
                tags = build_info['rows'][chosen[0]]['eligible_tags']
                assert all(build_info['rows'][i]['eligible_tags'] == tags for i in chosen)
                patch = struct.pack('<' + 'I' * (len(chosen) + 1), len(chosen), *chosen)
                payload = raw[:start] + patch + raw[start + len(patch):]
                assert len(payload) == len(raw) and payload[:start] == raw[:start] and payload[start + len(patch):] == raw[start + len(patch):]
                md5 = hashlib.md5(payload).hexdigest()
                name = f'{build_info["group"]}_{build_info["name"]}_{md5}.bin'
                path = _ws.resource(directory / name)
                if not path.exists() or path.read_bytes() != payload:
                    path.write_bytes(payload)
                info = dict(build_info, base_binary_md5=build_info['binary_md5'], binary_md5=md5,
                            binary_sha256=sha(path), binary_path=str(_ws.relative(path, ROOT)), sd_name=name,
                            default_indices=chosen, eligible_tags=tags, lmul=lmul, part=part,
                            kernel_count=len(chosen), image_id=f'{build_info["group"]}_{build_info["name"]}')
                images.append(info)
    save(_ws.resource(OUT / 'images.json'), dict(batch=32, datasets=1, max_kernels_per_image=max_kernels,
                                 images=images))
    entries = [dict(name=i['sd_name'], group=i['group'], lmul=i['lmul'],
                    kernels=[i['rows'][j]['name'] for j in i['default_indices']],
                    eligible_tags=i['eligible_tags'], size=(_ws.resource(ROOT / i['binary_path'])).stat().st_size,
                    md5=i['binary_md5'], sha256=i['binary_sha256']) for i in images]
    (_ws.resource(directory / 'md5sums.txt')).write_text(''.join(f'{i["md5"]}  {i["name"]}\n' for i in entries))
    reduction_factors = sorted({r['factors']['k'] for build_info in builds for r in build_info['rows'] if r.get('factors')})
    manifest = dict(batch=32, datasets=1, Uk=reduction_factors[0] if len(reduction_factors) == 1 else reduction_factors, protocol=PROTOCOL,
                    kernels_per_binary=1, execution_limit_seconds=EXECUTION_SECONDS,
                    timeout_origin='GPIO reset release after programming/loading; includes startup, initialization, kernel, checking and exit flush',
                    unique_kernels=sum(len(i['kernels']) for i in entries),
                    binaries=len(entries), total_bytes=sum(i['size'] for i in entries),
                    destination=f'/conv/{SD_SUBDIR}/', files=entries,
                    executions_by_tag={t: sum(len(i['kernels']) for i in entries if t in i['eligible_tags']) for t in TAGS})
    save(_ws.resource(OUT / 'sd_card/manifest.json'), manifest)
    (_ws.resource(OUT / 'sd_card/README.txt')).write_text(
        'ACTIVE dInput batch-32 suite: Uk=1, exactly one linked kernel per binary.\n'
        'Copy conv/ into the SD root, keeping all existing files.\n'
        f'Files belong in /conv/{SD_SUBDIR}/. Verify there: md5sum -c md5sums.txt\n'
        'Every run has a 10-second program-execution deadline, starting at reset release.\n'
        'Programming/loading precede this deadline; initialization/checking/exit are inside it.\n'
        'No grouped runs, first-run timeout extension or timeout splitting.\n'
        'Old Uk>1 sources and binaries are retained on the host and are not scheduled.\n'
        'Resume after SD copy: PYTHONDONTWRITEBYTECODE=1 python -u fpga/dinput_sweep.py --run\n')
    print(f'PACKAGE {len(images)} binaries, {manifest["unique_kernels"]} kernels, {manifest["total_bytes"]} bytes', flush=True)
    return images


def deploy(info):
    # Files are copied on the host before the SD is returned to the board.
    # Missing files stop execution instead of initiating a JTAG upload.
    remote = f'/mnt/sd/conv/{SD_SUBDIR}/{info["sd_name"]}'
    response = step(f'echo 1 > /sys/class/gpio/gpio412/value; grep " /mnt/sd " /proc/mounts; md5sum {remote}', 20)
    assert re.search(r'^\S+ /mnt/sd \S+ ', response, re.M) and info['binary_md5'] + '  ' + remote in response, 'Active SD package is missing, unmounted or has a different hash'
    return remote


CASE = re.compile(r'^CASE (\w+) (PASS|FAIL) cycles=(\d+) checked=(\d+) bad=(\d+)$', re.M)


class StopAfterDose(Exception):
    pass


class Runner:
    # Console header and checked-element count; the dW suite overrides both.
    HEADER = 'DINPUT'
    PREP_SCRIPT = '/mnt/sd/k4_app_prep.sh'
    PROGRAM_EVERY = 1

    def expected_checked(self, row):
        shape = base.LAYERS[row['layer']]
        return 32 * shape['C'] * shape['P'] * shape['Q']

    def __init__(self, selection, args):
        self.args = args
        self.selection = selection
        self.stop_requested = False
        self.programmed_tag = None
        self.runs_since_program = 0
        assert self.PROGRAM_EVERY in (1, 2)
        self.stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S_') + uuid.uuid4().hex[:6]
        self.directory = _ws.resource(_ws.resource(OUT / 'runs') / self.stamp)
        self.directory.mkdir(parents=True)
        self.state = dict(started=now(), batch=32, datasets=1, tags=args.tags, selection_sha256=sha(_ws.resource(OUT / 'selection.json')),
                          protocol=PROTOCOL, kernels_per_run=1,
                          execution_limit_seconds=EXECUTION_SECONDS,
                          reprogram_every_binaries=self.PROGRAM_EVERY,
                          execution_exclusions=sorted(excluded_lmuls(OUT)),
                          allowed_lmul_tags=allowed_lmul_tags(OUT),
                          status='running', doses=[], results=[], pending=[], timeouts=[], failures=[])
        self.persist()

    def persist(self):
        self.state['updated'] = now()
        save(_ws.resource(self.directory / 'state.json'), self.state)
        save(_ws.resource(OUT / 'latest.json'), dict(run=str(_ws.relative(self.directory, ROOT)), **{k: v for k, v in self.state.items() if k != 'doses'}))

    def history(self, tag, info):
        found = {}
        expected = {info['rows'][i]['name'] for i in info['default_indices']}
        for path in sorted(_ws.glob_paths(_ws.resource(OUT / 'runs'), '*/dose_*/metadata.json')):
            r = json.loads(path.read_text())
            if (r.get('tag') != tag or r.get('group') != info['group']
                    or r.get('binary_md5') != info['binary_md5'] or r.get('status') != 'complete'
                    or r.get('protocol') != PROTOCOL or r.get('timeout') != EXECUTION_SECONDS
                    or len(r.get('names', [])) != 1):
                continue
            raw = _ws.resource(path.with_name('result.txt'))
            assert sha(raw) == r['result_sha256']
            for row in r['results']:
                assert row['name'] in expected
                found[row['name']] = dict(row, metadata=str(_ws.relative(path, ROOT)))
        return found

    def historical_timeouts(self, tag, info):
        found = {}
        expected = {info['rows'][i]['name'] for i in info['default_indices']}
        for path in sorted(_ws.glob_paths(_ws.resource(OUT / 'runs'), '*/dose_*/metadata.json')):
            r = json.loads(path.read_text())
            if (r.get('tag') != tag or r.get('group') != info['group']
                    or r.get('binary_md5') != info['binary_md5']
                    or r.get('protocol') != PROTOCOL or r.get('timeout') != EXECUTION_SECONDS
                    or r.get('status') not in ('timeout', 'trap') or len(r.get('names', [])) != 1):
                continue
            name = r['names'][0]
            assert name in expected
            assert sha(_ws.resource(path.with_name('result.txt'))) == r['result_sha256']
            found[name] = dict(tag=tag, group=info['group'], name=name, trap=r['status'] == 'trap',
                               metadata=str(_ws.relative(path, ROOT)), reused_verified_isolated_attempt=True)
        return found

    def check_stop(self):
        if self.stop_requested or (_ws.resource(OUT / 'STOP_AFTER_DOSE')).exists():
            raise StopAfterDose('Stop requested; completed dose results preserved')

    def dose(self, tag, info, remote, indices, timeout):
        assert len(indices) == 1 and len(info['rows']) == 1 and info['kernel_count'] == 1
        assert timeout == EXECUTION_SECONDS
        assert execution_enabled(OUT, info['lmul'], tag), 'Kernel excluded by execution policy'
        self.check_stop()
        directory = self.directory / f'dose_{len(self.state["doses"]):04d}_{tag}_{info["group"]}'
        directory.mkdir()
        record = dict(tag=tag, group=info['group'], binary_md5=info['binary_md5'], started=now(),
                      image_id=info['image_id'], sd_name=info['sd_name'],
                      protocol=PROTOCOL, timeout_origin='GPIO reset release, after PL programming and binary loading',
                      indices=indices, names=[info['rows'][i]['name'] for i in indices], timeout=timeout,
                      status='programming', directory=str(_ws.relative(directory, ROOT)))
        self.state['doses'].append(record)
        self.persist()
        began = time.monotonic()
        print(f'DOSE {tag} {info["group"]} count={len(indices)} timeout={timeout}', flush=True)
        needs_program = self.programmed_tag != tag or self.runs_since_program >= self.PROGRAM_EVERY
        record.update(reprogram_every_binaries=self.PROGRAM_EVERY, pl_reprogrammed=needs_program)
        if needs_program:
            program_with_port_retry(tag, directory)
            self.programmed_tag = tag
            self.runs_since_program = 0
        else:
            reset = step('echo 1 > /sys/class/gpio/gpio412/value; echo RESET=$(cat /sys/class/gpio/gpio412/value)', 20)
            assert '\nRESET=1\n' in reset, reset
            (_ws.resource(directory / 'program_reused.log')).write_text(
                f'{tag}: binary {self.runs_since_program+1}/{self.PROGRAM_EVERY}; core reset asserted before loading.\n')
        record['binary_position_after_program'] = self.runs_since_program + 1
        self.persist()
        response = step(f'sh {self.PREP_SCRIPT} {remote} > /tmp/di_prep 2>&1; grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/di_prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)', 60)
        assert 'LOAD_EXIT=0 ' in response and 'K4_APP_PREP_DONE' in response and '\nRESET=1\n' in response, response
        # Clear the previous trap diagnostics explicitly: flag is meaningful only
        # when written by this run's handler, not as stale DDR content.
        step('devmem 0x50000050 32 0; devmem 0x50000040 32 0; devmem 0x50000048 32 0; devmem 0x5000004C 32 0', 20)
        address = info['selection_address']
        values = [len(indices), *indices]
        assert indices == info['default_indices'] == [0]
        record['selection_method'] = 'single-kernel SD binary; no selection override'
        reads = '; '.join(f'devmem 0x{address+4*i:X} 32' for i in range(len(values)))
        readback = step(reads, 20)
        actual = [int(v, 16) for v in re.findall(r'^0x([0-9A-Fa-f]{8})$', readback, re.M)]
        assert actual == values, 'Selection readback mismatch'
        response += readback
        (_ws.resource(directory / 'selection.bin')).write_bytes(struct.pack('<' + 'I'*len(values), *values))
        (_ws.resource(directory / 'selection.readback.bin')).write_bytes(struct.pack('<' + 'I'*len(actual), *actual))
        record['status'] = 'running'
        self.persist()
        self.check_stop()
        stem = f'{tag}_di_{self.stamp}_{len(self.state["doses"]):04d}'
        remote_result = f'/mnt/sd/conv/results/{stem}.txt'
        # Stop the core immediately after polling, before extracting the log.
        # The additional host UART allowance does not extend program execution.
        response += step(f'sh /mnt/sd/k4_app_poll.sh {timeout}; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump > {remote_result}; sync', timeout + 30)
        (_ws.resource(directory / 'board.log')).write_text(response)
        command([sys.executable, _ws.resource(_workspace_root / 'tools/fpga/fetch_results.py'), tag, stem[len(tag)+1:]], _ws.resource(directory / 'fetch.log'), timeout=90)
        fetched = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / (stem + '.txt'))
        raw = fetched.read_text()
        fetched.replace(_ws.resource(directory / 'result.txt'))
        matches = CASE.findall(raw)
        results = [dict(name=name, status=status, cycles=int(c), checked=int(ch), bad=int(b)) for name, status, c, ch, b in matches]
        trap = bool(re.search(r'^trap_flag 0x7[Aa]7[Aa]7[Aa]7[Aa]$', raw, re.M))
        complete = re.search(r'^COMPLETE (\d+) kernels failures=(\d+) datasets=1$', raw, re.M)
        busy = 'still running/hung after ' in response
        record.update(finished=now(), wall_seconds=round(time.monotonic() - began, 3),
                      result_sha256=sha(_ws.resource(directory / 'result.txt')), results=results, trap=trap,
                      status='trap' if trap else 'timeout' if busy else 'complete')
        if not trap and not busy:
            assert complete and int(complete[1]) == len(indices), 'Incomplete output'
            assert [r['name'] for r in results] == record['names'], 'Wrong result names/order'
            assert all(r['checked'] == self.expected_checked(info['rows'][0]) for r in results)
            assert int(complete[2]) == sum(r['status'] == 'FAIL' for r in results)
            sentinel = re.search(r'^sentinel 0x([0-9A-Fa-f]+)$', raw, re.M)
            assert sentinel and int(sentinel[1], 16) == int(complete[2]), 'Unexpected sentinel'
            assert raw.find(self.HEADER + ' group=' + info['group'] + ' N=32 DATASETS=1') >= 0
            assert int(re.search(r' VLEN=(\d+)', raw)[1]) == int(tag.split('_V')[1])
        save(_ws.resource(directory / 'metadata.json'), record)
        if record['status'] == 'complete' and all(r['status'] == 'PASS' for r in results):
            self.runs_since_program += 1
        else:
            # A timeout, trap or numerical failure always requires fresh PL.
            self.programmed_tag = None
            self.runs_since_program = 0
        self.persist()
        print(f'DOSE_{record["status"].upper()} wall={record["wall_seconds"]} rows={len(results)}', flush=True)
        if busy or trap:
            self.state['timeouts'].append(dict(tag=tag, group=info['group'], name=record['names'][0], trap=trap,
                                               metadata=str(_ws.relative(_ws.resource(directory / 'metadata.json'), ROOT))))
            self.persist()
            return []
        for r in results:
            r.update(tag=tag, group=info['group'], binary_md5=info['binary_md5'], metadata=str(_ws.relative(_ws.resource(directory / 'metadata.json'), ROOT)))
            self.state['results'].append(r)
            if r['status'] == 'FAIL':
                self.state['failures'].append(r)
        self.persist()
        return results

    def run(self, builds):
        for tag in self.args.tags:
            for info in builds:
                self.check_stop()
                assert info['kernel_count'] == 1 and len(info['rows']) == 1
                if tag not in info['eligible_tags']:
                    continue
                if not execution_enabled(OUT, info['lmul'], tag):
                    continue
                done = self.history(tag, info)
                previous_timeouts = {k: v for k, v in self.historical_timeouts(tag, info).items() if k not in done}
                self.state['timeouts'].extend(previous_timeouts.values())
                pending = [i for i in info['default_indices']
                           if info['rows'][i]['name'] not in done and info['rows'][i]['name'] not in previous_timeouts]
                self.state['results'].extend(dict(r, tag=tag, group=info['group'], binary_md5=info['binary_md5']) for r in done.values())
                self.persist()
                if not pending:
                    continue
                remote = deploy(info)
                for index in pending:
                    self.dose(tag, info, remote, [index], EXECUTION_SECONDS)
        self.state.update(status='finished', finished=now(), pending=[])
        self.persist()
        step('echo 1 > /sys/class/gpio/gpio412/value; sync', 20)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument('--plan', action='store_true')
    mode.add_argument('--build', action='store_true')
    mode.add_argument('--run', action='store_true')
    mode.add_argument('--run-prepared', action='store_true', help='run the audited package without recompiling/relinking')
    ap.add_argument('--tags', nargs='+', choices=TAGS, default=list(TAGS))
    ap.add_argument('--groups', nargs='+')
    ap.add_argument('--chunk-size', type=int, choices=(1,), default=1)
    ap.add_argument('--timeout', type=int, choices=(EXECUTION_SECONDS,), default=EXECUTION_SECONDS)
    args = ap.parse_args()
    if args.run_prepared:
        selection = json.loads((_ws.resource(OUT / 'selection.json')).read_text())
        audit = json.loads((_ws.resource(OUT / 'package_audit.json')).read_text())
        assert audit['complete'] and audit['exactly_one_linked_kernel_per_binary']
        assert selection['protocol'] == PROTOCOL and selection['execution_limit_seconds'] == EXECUTION_SECONDS
        images = json.loads((_ws.resource(OUT / 'images.json')).read_text())['images']
        for image in images:
            assert image['protocol'] == PROTOCOL and image['execution_limit_seconds'] == EXECUTION_SECONDS
            assert image['kernel_count'] == len(image['rows']) == 1 and image['default_indices'] == [0]
            assert sha(_ws.resource(ROOT / image['binary_path'])) == image['binary_sha256']
            row = image['rows'][0]
            assert sha(_ws.resource(ROOT / row['production_source'])) == row['source_sha256']
        assert sum(image['kernel_count'] for image in images) == selection['unique_sources']
    else:
        selection = select()
    excluded = excluded_lmuls(OUT)
    active_rows = [r for r in selection['rows']
                   if any(execution_enabled(OUT, r['lmul'], tag) for tag in r['eligible_tags'])]
    description = {k: v for k, v in selection.items() if k != 'rows'}
    description.update(execution_excluded_lmuls=sorted(excluded),
                       allowed_lmul_tags=allowed_lmul_tags(OUT),
                       active_unique_kernels=len(active_rows),
                       active_eligible_executions=sum(execution_enabled(OUT, r['lmul'], tag)
                                                     for r in active_rows for tag in r['eligible_tags']))
    print(json.dumps(description, indent=2), flush=True)
    if args.plan or not (args.build or args.run or args.run_prepared):
        return
    groups = list(selection['by_group'])
    if args.groups:
        assert set(args.groups) <= set(groups)
        groups = args.groups
    if args.run_prepared:
        images = [image for image in images if image['group'] in groups]
    else:
        rows = [r for r in selection['rows'] if r['group'] in groups]
        # Prepare references once, before parallel case builds touch their cache.
        for layer in sorted({r['layer'] for r in rows}):
            reference(layer)
        with concurrent.futures.ThreadPoolExecutor(max_workers=2) as executor:
            builds = list(executor.map(lambda r: build(r['group'], [r]), rows))
        images = package(builds, args.chunk_size)
    if args.run or args.run_prepared:
        runner = Runner(selection, args)
        def request_stop(signum, frame):
            runner.stop_requested = True
            print(f'STOP_AFTER_DOSE_REQUESTED signal={signum}', flush=True)
        signal.signal(signal.SIGINT, request_stop)
        signal.signal(signal.SIGTERM, request_stop)
        try:
            runner.run(images)
        except StopAfterDose as exc:
            runner.state.update(status='stopped', stop_reason=str(exc))
            runner.persist()
            step('echo 1 > /sys/class/gpio/gpio412/value; sync', 20)
        except BaseException as exc:
            runner.state.update(status='error', error=repr(exc))
            runner.persist()
            try:
                step('echo 1 > /sys/class/gpio/gpio412/value; sync', 20)
            except BaseException:
                pass
            raise


if __name__ == '__main__':
    main()
