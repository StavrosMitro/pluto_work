#!/usr/bin/env python3
"""Generate dInput simple kernels and FC-style row x SIMD-strip RVV blocks."""
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent
N = 512

LAYOUTS = {
    'nontransposed': {
        'rows': 32, 'width': 4096, 'row': 'i', 'output': 'dX',
        'operand': 'W', 'scalar': 'dZ', 'tile_axis': 1,
    },
    'transposed': {
        'rows': 4096, 'width': 32, 'row': 'k', 'output': 'dX_T',
        'operand': 'dZ_T', 'scalar': 'W', 'tile_axis': 1,
    },
}


def sha(data):
    return hashlib.sha256(data).hexdigest()


def reg(index, lmul):
    return f'v{index * lmul}'


def reg_clobbers(index, lmul):
    base = index * lmul
    return ', '.join(f'"v{base + lane}"' for lane in range(lmul))


def asm_load_acc(register, address, index, lmul):
    return (f'  asm volatile("vle32.v {register}, (%0)" :: "r"(&{address}) '
            f': {reg_clobbers(index, lmul)}, "memory");')


def asm_store_acc(register, address):
    return f'  asm volatile("vse32.v {register}, (%0)" :: "r"(&{address}) : "memory");'


def asm_load_operand(register, layout, row_expr, j_expr, index, lmul):
    cfg = LAYOUTS[layout]
    if layout == 'transposed':
        return asm_load_acc(register, f'dZ_T[{j_expr}][{row_expr}]', index, lmul)
    address = f'{cfg["operand"]}[{row_expr}][{j_expr}]'
    return (f'  asm volatile("vlse32.v {register}, (%0), %1" '
            f':: "r"(&{address}), "r"((size_t)(512 * sizeof(float))) '
            f': {reg_clobbers(index, lmul)}, "memory");')


def asm_fma(acc, operand, scalar, index, lmul):
    return (f'  asm volatile("vfmacc.vf {acc}, %0, {operand}" '
            f':: "f"({scalar}) : {reg_clobbers(index, lmul)});')


def emit_block(layout, lmul, row_unroll, strip_unroll, indent=''):
    cfg = LAYOUTS[layout]
    row, width, output = cfg['row'], cfg['width'], cfg['output']
    scalar, operand = cfg['scalar'], cfg['operand']
    r, s_count = row_unroll, strip_unroll
    lines = []
    accs = [[reg(q * r + u, lmul) for u in range(r)] for q in range(s_count)]
    w0, w1 = reg(r * s_count, lmul), reg(r * s_count + 1, lmul)
    for q in range(s_count):
        for u in range(r):
            rr = f'row + {u}' if u else 'row'
            off = 's' if q == 0 else f'(s + {q} * vl)'
            lines.append(indent + asm_load_acc(accs[q][u], f'{output}[{rr}][{off}]', q * r + u, lmul))
    lines.append(indent + 'for (int j = jt; j < jt + JT; j += 2) {')
    for q in range(s_count):
        off = 's' if q == 0 else f'(s + {q} * vl)'
        lines.append(indent + asm_load_operand(w0, layout, off, 'j', r * s_count, lmul))
        rr0 = 'row'
        lines.append(indent + asm_fma(accs[q][0], w0, f'{scalar}[{rr0}][j]', q * r, lmul))
        lines.append(indent + asm_load_operand(w1, layout, off, 'j + 1', r * s_count + 1, lmul))
        for u in range(1, r):
            rr = f'row + {u}'
            lines.append(indent + asm_fma(accs[q][u], w0, f'{scalar}[{rr}][j]', q * r + u, lmul))
        for u in range(r):
            rr = f'row + {u}' if u else 'row'
            lines.append(indent + asm_fma(accs[q][u], w1, f'{scalar}[{rr}][j + 1]', q * r + u, lmul))
    lines.append(indent + '}')
    for q in range(s_count):
        for u in range(r):
            rr = f'row + {u}' if u else 'row'
            off = 's' if q == 0 else f'(s + {q} * vl)'
            lines.append(indent + asm_store_acc(accs[q][u], f'{output}[{rr}][{off}]'))
    return lines


def emit_kernel(layout, function, lmul, row_unroll, strip_unroll, vlen=None):
    cfg = LAYOUTS[layout]
    rows, width = cfg['rows'], cfg['width']
    vmax = min(width, (vlen * lmul // 32) if vlen else width)
    if width % vmax:
        raise ValueError(f'{layout}: vector width {width} is not divisible by VLMAX {vmax}')
    strips = width // vmax
    lines = [f'void {function}(void)', '{', f'  const int JT = {cfg["tile_j"]};',
             f'  const size_t AVL = {width if strip_unroll == 1 else vmax};',
             '  size_t vl;', '  int jt, row;',
             f'  asm volatile("vsetvli %0, %1, e32, m{lmul}, ta, ma" : "=r"(vl) : "r"(AVL) : "memory");',
             '  for (jt = 0; jt < 512; jt += JT) {',
             f'    for (row = 0; row + {row_unroll} <= {rows}; row += {row_unroll}) {{',
             f'      for (long s = 0; s + {strip_unroll} * (long)vl <= {width}; s += {strip_unroll} * (long)vl) {{']
    lines += emit_block(layout, lmul, row_unroll, strip_unroll, '        ')
    lines.extend(['      }'])
    tail_strips = strips % strip_unroll
    if tail_strips:
        lines.extend([f'      for (long s = {width - tail_strips * vmax}; s < {width}; s += (long)vl * {tail_strips}) {{'])
        lines += emit_block(layout, lmul, row_unroll, tail_strips, '        ')
        lines.append('      }')
    lines.append('    }')
    if rows % row_unroll:
        lines.extend(['    for (; row < ' + str(rows) + '; row++) {',
                      '      for (long s = 0; s < ' + str(width) + '; ) {'])
        lines += emit_block(layout, lmul, 1, 1, '        ')
        lines.extend(['        s += (long)vl;', '      }', '    }'])
    lines.extend(['  }', '}'])
    return '\n'.join(lines)


def emit_simple(layout, cfg):
    """Emit the tiled initialization/ReLU block and the baseline GEMM."""
    transposed = layout == 'transposed'
    name = f'fc1_dinput_{layout}'
    macro = f'FC1_DINPUT_{layout.upper()}_KERNEL'
    suffix = '_T' if transposed else ''
    output = cfg['output']
    tiled = (ROOT / layout / 'tiled.c').read_text()
    start = tiled.index('\nfor (') + 1
    end = tiled.rindex('for (t3=0;t3<=7;t3++) {')
    scalar_prep = tiled[start:end]

    def vectorize(match):
        indent, lane, lo, hi, row, relu = match.groups()
        lines = [
            f'for (long s = {lo}; s <= {hi}; ) {{',
            '  size_t vl;',
            f'  size_t avl = (size_t)({hi} + 1 - s);',
            '  asm volatile("vsetvli %0, %1, e32, m1, ta, ma" : "=r"(vl) : "r"(avl));',
            '  asm volatile("vmv.v.i v3, 0" ::: "v3");',
            f'  asm volatile("vse32.v v3, (%0)" :: "r"(&{output}[{row}][s]) : "memory");',
        ]
        if relu:
            lines += [
                f'  asm volatile("vle32.v v1, (%0)" :: "r"(&O{suffix}[{row}][s]) : "v1", "memory");',
                f'  asm volatile("vle32.v v2, (%0)" :: "r"(&dO{suffix}[{row}][s]) : "v2", "memory");',
                '  asm volatile("vmfgt.vf v0, v1, %0" :: "f"(zero) : "v0");',
                '  asm volatile("vmerge.vvm v3, v3, v2, v0" ::: "v3");',
                f'  asm volatile("vse32.v v3, (%0)" :: "r"(&dZ{suffix}[{row}][s]) : "memory");',
            ]
        return '\n'.join(indent + line for line in [*lines, '  s += (long)vl;', '}'])

    pattern = (r'^([ ]*)for \((t\d+)=([^;\n]+);\2<=([^;\n]+);\2\+\+\) \{\n'
               rf'[ ]*{output}\[(t\d+)\]\[\2\] = 0\.0f;;\n'
               r'([ ]*dZ[^\n]*\n)?[ ]*\}')
    scalar_prep = re.sub(r'^#pragma[^\n]*\n', '', scalar_prep, flags=re.M)
    body, count = re.subn(pattern, vectorize, scalar_prep, flags=re.M)
    if count != (3 if transposed else 2):
        raise ValueError(f'{layout}: unsupported initialization/ReLU schedule')
    setup = (f'\nvoid {name}_prepare(void)\n{{\n'
             '  const float zero = 0.0f;\n'
             + '  int t1, t2, lbv, ubv;\n'
             + ''.join('  ' + line + '\n' for line in body.splitlines())
             + '}\n')
    entry = f"""
#ifndef {macro}
#define {macro} {name}_simple
#endif
void {macro}(void);

/* Time this entry to include fused preparation and the selected GEMM. */
void {name}_measured(void)
{{
  {name}_prepare();
  {macro}();
}}
"""
    header = ('/* GENERATED by generate_unrolls.py. GEMM baseline: row x strip = 1 x 1. */\n'
              '#include <stddef.h>\n#include "../arrays.h"\n'
              '#define min(x,y) ((x) < (y) ? (x) : (y))\n'
              '#define max(x,y) ((x) > (y) ? (x) : (y))\n')
    return header + setup + '\n' + emit_kernel(layout, name + '_simple', 1, 1, 1) + '\n' + entry


def maximal_blocks(rows, strips, lmul):
    capacity = 32 // lmul - 2
    blocks = []
    for row in range(1, min(rows, capacity) + 1):
        for strip in range(1, min(strips, capacity // row) + 1):
            if row < rows and (row + 1) * strip <= capacity:
                continue
            if strip < strips and row * (strip + 1) <= capacity:
                continue
            blocks.append((row, strip))
    return blocks


def emit_unrolls(root_report):
    for layout, cfg in LAYOUTS.items():
        folder = root_report / layout
        report = json.loads((folder / 'gemm_profiles.json').read_text())
        row_tile, cfg['tile_j'], vector_tile = report['tile_sizes']
        if (row_tile, vector_tile) != (cfg['rows'], cfg['width']):
            raise ValueError(f'{layout}: expected full output tiles')
        if N % cfg['tile_j'] or cfg['tile_j'] % 2:
            raise ValueError(f'{layout}: expected complete even reduction tiles')
        (folder / 'simple.c').write_text(emit_simple(layout, cfg))
        selected = [v for v in report['variants'] if v['status'] == 'selected']
        target = root_report / layout / 'unrolls'
        target.mkdir(parents=True, exist_ok=True)
        kernels, arch_map = [], {}
        emitted = {}
        row_axis = cfg['row']
        vector_axis = 'k' if layout == 'nontransposed' else 'i'
        for v in selected:
            vlen, lmul = v['vlen'], v['lmul']
            vmax = min(cfg['width'], vlen * lmul // 32)
            if cfg['width'] % vmax:
                raise ValueError(f'{layout}: width is not an integral number of selected VL strips')
            strips = cfg['width'] // vmax
            available = []
            for rows, simd_strips in maximal_blocks(cfg['rows'], strips, lmul):
                suffix = f'm{lmul}_u{row_axis}{rows}_uv{vector_axis}{simd_strips}_uj2_db'
                if simd_strips == 1:
                    filename = suffix + '.c'
                    function = f'fc1_dinput_{layout}_{suffix}'
                    kernel_vlen = None
                else:
                    filename = f'v{vlen}_' + suffix + '.c'
                    function = f'fc1_dinput_{layout}_v{vlen}_{suffix}'
                    kernel_vlen = vlen
                source = ('/* GENERATED by generate_unrolls.py; maximal row x SIMD-strip block. */\n'
                          '#include <stddef.h>\n#include "../../arrays.h"\n\n'
                          + emit_kernel(layout, function, lmul, rows, simd_strips, kernel_vlen) + '\n')
                if filename not in emitted:
                    (target / filename).write_text(source)
                    emitted[filename] = source
                    kernels.append({
                        'function': function, 'source': filename, 'lmul': lmul,
                        'row_axis': row_axis, 'row_unroll': rows,
                        'vector_axis': vector_axis, 'simd_strip_unroll': simd_strips,
                        'reduction_axis': 'j', 'reduction_pipeline': 2,
                        'registers_reserved': (rows * simd_strips + 2) * lmul,
                        'row_extent': cfg['rows'], 'row_tail': cfg['rows'] % rows,
                        'vector_width': cfg['width'], 'vlmax': vmax,
                        'full_strips': strips, 'strip_tail': strips % simd_strips,
                        'tile_j': cfg['tile_j'], 'sha256': sha(source.encode()),
                        'compiled': False, 'numerically_validated': False, 'board_run': False
                    })
                available.append(filename)
            arch_map[f'v{vlen}_m{lmul}'] = available
        manifest = {
            'layout': layout,
            'generator_sha256': sha(Path(__file__).read_bytes()),
            'simple_base': '../simple.c',
            'tiled_sha256': sha((folder / 'tiled.c').read_bytes()),
            'selected_architectures': sorted(arch_map),
            'physical_unroll_sources': len(emitted),
            'architecture_profiles': arch_map,
            'policy': 'TileMind-selected VLEN/LMUL; all componentwise-maximal output-row x SIMD-strip blocks; two shared operand groups; fixed reduction pipeline x2; simple 1x1 baseline is separate.',
            'kernels': kernels,
            'compiled': False, 'numerically_validated': False, 'board_run': False
        }
        (target / 'manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')


if __name__ == '__main__':
    emit_unrolls(ROOT)
    print('Generated simple.c and TileMind-derived dInput RVV unrolls.')
