#!/usr/bin/env python3
"""Copy measured winners and change only their output path. No board access."""
import csv
import hashlib
import json
import re
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def dump(path, data):
    path.write_text(json.dumps(data, indent=2, ensure_ascii=False) + '\n')


def select():
    choices = []
    tables = [('fwd', 'results/conv/fpga/results/plots/best_kernel_by_architecture.csv'),
              ('dinput', 'results/conv/fpga/dinput_n32_exhaustive/plots/winners.csv')]
    for operation, table in tables:
        for row in csv.DictReader((ROOT / table).open()):
            if row.get('layout', row.get('category', '')).lower() != 'flat':
                continue
            if row.get('bitstream', row.get('tag')).endswith(('_V256', '_V8192')):
                continue
            layer = row['layer']; name = row.get('kernel', row.get('name'))
            if operation == 'fwd':
                folder = ('conv/minivggnet/_shared/fwd/FLAT' if layer == 'conv1_2'
                          else 'experiments/fpga/layers/conv2_2/flat')
                source = ROOT / folder / 'kernels' / (name + '.c')
            else:
                source = ROOT / 'conv/minivggnet' / layer / 'dInput/FLAT/implementations/n32_exhaustive/n32_fp32' / name / 'rvv.c'
            assert source.is_file(), source
            choices.append(dict(operation=operation, layer=layer, kernel=name,
                bitstream=row.get('bitstream', row.get('tag')), lmul=int(row.get('lmul', row.get('LMUL'))),
                original_cycles=int(row.get('cycles_data0', row.get('cycles'))),
                original_timing='kernel only' if operation == 'fwd' else 'padding + kernel + compaction',
                source=str(source.relative_to(ROOT)), source_sha256=sha(source),
                evidence_table=table, evidence_table_sha256=sha(ROOT / table), evidence_row=row))
    assert len(choices) == 16
    assert len({(r['operation'],r['layer'],r['bitstream']) for r in choices}) == 16
    return choices


def asm_clobbers(text, m):
    """Make old forward's implicit register/memory effects explicit, both methods."""
    lines = []
    for line in text.splitlines():
        if 'asm volatile(' not in line:
            lines.append(line); continue
        assert line.rstrip().endswith(');'), line
        if 'vsetvli' in line:
            line = line.rstrip()[:-2] + ' : "memory");'
        elif re.search(r'"(?:vle32\.v|vfmacc\.[a-z]+|vfmv\.v\.f|vmv\.v\.i|vfslide1down\.vf) v(\d+)', line):
            reg = int(re.search(r'"[a-z0-9.]+ v(\d+)', line).group(1))
            names = ['"v%d"' % r for r in range(reg, reg+m)] + ['"memory"']
            # Existing dInput clobbers are valid; only forward needs these.
            if ' : "memory"' not in line and not re.search(r': "v\d+"', line):
                line = line.rstrip()[:-2] + ' : ' + ', '.join(names) + ');'
        elif 'vse32.v' in line and ': "memory"' not in line:
            line = line.rstrip()[:-2] + ' : "memory");'
        lines.append(line)
    return '\n'.join(lines) + '\n'


STORE = re.compile(r'(?m)^(?P<indent>\s*)asm volatile\("vse32\.v v(?P<reg>\d+), \(%0\)" :: "r"\(&B\[(?P<n>[^\]\n]+)\]\[(?P<c>[^\]\n]+)\]\[(?P<x>[^\]\n]+)\]\)\s*:\s*"memory"\);')


def split_stores(text, m):
    lines = text.splitlines(); result = []; groups = 0; i = 0
    while i < len(lines):
        hit = STORE.fullmatch(lines[i])
        if not hit:
            result.append(lines[i]); i += 1; continue
        stores = []
        while i < len(lines) and (hit := STORE.fullmatch(lines[i])):
            stores.append(hit.groupdict()); i += 1
        regs = {int(s['reg']) for s in stores}
        scratch = next((r for r in range(32-m, -1, -m) if r not in regs), None)
        assert scratch is not None, 'No dead operand group for extraction'
        # Assert stores share a strip; scalar plan/configuration is shared too.
        origin = stores[0]['x']; assert all(s['x'] == origin for s in stores)
        indent = stores[0]['indent']; groups += 1
        body = ['{', f'  size_t fc_start = (size_t)({origin});',
                '  size_t fc_off = 0;', '  while (fc_off < vl) {',
                '    size_t fc_t = fc_start + fc_off;',
                '    size_t fc_col = fc_t % FC_WP;',
                '    size_t fc_len = FC_WP - fc_col;',
                '    if (fc_len > vl - fc_off) fc_len = vl - fc_off;',
                '    if (fc_col >= FC_H) { fc_off += fc_len; continue; }',
                '    if (fc_len > FC_H - fc_col) fc_len = FC_H - fc_col;',
                f'    asm volatile("vsetvli zero, %0, e32, m{m}, ta, ma" :: "r"(fc_len) : "memory");']
        clobbers = ', '.join('"v%d"' % r for r in range(scratch, scratch+m)) + ', "memory"'
        for s in stores:
            body += [f'    asm volatile("vslidedown.vx v{scratch}, v{s["reg"]}, %0" :: "r"(fc_off) : {clobbers});',
                     f'    asm volatile("vse32.v v{scratch}, (%0)" :: "r"(&D[{s["n"]}][{s["c"]}][fc_t / FC_WP][fc_col]) : "memory");']
        body += ['    fc_off += fc_len;', '  }',
                 f'  asm volatile("vsetvli zero, %0, e32, m{m}, ta, ma" :: "r"(vl) : "memory");', '}']
        result.extend(indent + s for s in body)
    assert groups and '"vse32.v' in '\n'.join(result)
    return '\n'.join(result)+'\n', groups


def prepare():
    choices = select(); cases = []
    for key in sorted({(r['operation'], r['layer'], r['kernel']) for r in choices}):
        rows = [r for r in choices if (r['operation'],r['layer'],r['kernel']) == key]
        first = rows[0]; operation, layer, name = key
        relative = Path('cases') / operation / layer / name
        folder = HERE / relative; folder.mkdir(parents=True, exist_ok=True)
        original = (ROOT / first['source']).read_text()
        (folder / 'original.c').write_text(original)
        n, h, channels = (1 if operation == 'fwd' else 32), (32 if layer == 'conv1_2' else 16), (32 if layer == 'conv1_2' else 64)
        m = first['lmul']
        text = re.sub(r'#include "\.\./dse.h"', '#include "common.h"', original)
        text = re.sub(r'" SEWS "', '32', text)
        if operation == 'dinput':
            text = re.sub(r'^extern float [IWO]\[.*?;\s*$', '', text, flags=re.M)
            text = '#include "common.h"\n' + text
        text = re.sub(r'\bvoid (?:dse_|dp_)[a-zA-Z0-9_]+\(void\)', 'void compute(void)', text)
        text = re.sub(r'\b'+('F' if operation == 'fwd' else 'O')+r'(?=\[)', 'B', text)
        assert not re.search(r'vle32[^\n]*&B\[', text), 'Output partials require another lowering'
        text = asm_clobbers(text, m)
        split, groups = split_stores(text, m)
        (folder / 'separate.c').write_text(text + '\nvoid run_case(void) { compute(); compact_output(); }\n')
        (folder / 'split.c').write_text(split + '\nvoid run_case(void) { compute(); }\n')
        (folder / 'common.h').write_text(f'''#ifndef FLAT_CASE_H
#define FLAT_CASE_H
#include <stddef.h>
#define FC_N {n}
#define FC_H {h}
#define FC_C {channels}
#define FC_K {channels}
#define FC_WP (FC_H+2)
#define FC_S (FC_H*FC_WP)
#define FC_STORAGE ((FC_H+2)*FC_WP+2)
#define FC_FORWARD {int(operation=='fwd')}
#define FC_NAME "{operation}/{layer}/{name}"
#define C FC_C
#define K FC_K
#define P FC_H
#define Q FC_H
#define WP FC_WP
#define S FC_S
extern float I[FC_N][FC_C][FC_STORAGE];
extern float W[FC_K][FC_C][3][3];
extern float bias[FC_K];
extern float B[FC_N][FC_K][FC_S];
extern float D[FC_N][FC_K][FC_H][FC_H];
void compact_output(void);
void run_case(void);
#endif
''')
        metadata = dict(operation=operation, layer=layer, kernel=name, batch=n, h=h,
            channels=channels, lmul=m, directory=str(relative), bitstreams=[r['bitstream'] for r in rows],
            source=first['source'], original_sha256=first['source_sha256'], split_store_groups=groups,
            output_partials=False, precision='FP32', arithmetic_order_preserved=True,
            sources={p:sha(folder/p) for p in ('original.c','separate.c','split.c','common.h')})
        dump(folder / 'metadata.json', metadata); cases.append(metadata)
        for r in rows:r['directory']=str(relative)
    dump(HERE / 'selection.json', dict(policy='Latest measured winner per layer/bitstream in forward and active N32 dInput; V256/V8192 excluded',
        board_run=False, selections=choices, cases=cases))
    plan=[dict(operation=r['operation'],layer=r['layer'],kernel=r['kernel'],bitstream=r['bitstream'],
               method=method,source=r['directory']+'/'+method+'.c',
               binary='build/fpga/'+r['operation']+'/'+r['layer']+'/'+r['kernel']+'/'+method+'/check.fpga.bin',
               datasets=2,timing='padding + compute + dense output',status='pending FPGA measurement')
          for r in choices for method in ('separate','split')]
    assert len({(r['operation'],r['layer'],r['bitstream'],r['method']) for r in plan})==32
    for row in plan:
        binary=HERE/row['binary']
        if binary.is_file():row['binary_sha256']=sha(binary)
    dump(HERE/'run_plan.json',plan)
    index=['# FLAT correction: επιλεγμένοι κώδικες','',
           'Νικητές από τους τελευταίους πίνακες forward/dInput, χωρίς V256/V8192.',
           'Forward N=1, dInput N=32, FP32. Κάθε κώδικας αποθηκεύεται μία φορά.', '',
           '| Pass | Layer | Unroll | Bitstreams | Αρχικός | Χωριστό compaction | Σπαστά stores |',
           '|---|---|---|---|---|---|---|']
    for c in cases:
        d=c['directory']
        index.append('| '+ ' | '.join([c['operation'],c['layer'],c['kernel'],', '.join(c['bitstreams']),
            f'[original.c]({d}/original.c)',f'[separate.c]({d}/separate.c)',f'[split.c]({d}/split.c)'])+' |')
    (HERE/'INDEX.md').write_text('\n'.join(index)+'\n')
    print(f'{len(choices)} kernel/bitstream selections; {len(cases)} unique kernels; {2*len(cases)} method sources')


if __name__ == '__main__':
    prepare()
