#!/usr/bin/env python3
"""Generate nets/<net>/ from selection.json: one directory per slot with a byte-identical kernel copy and the glue
that follows the measurement harness of that kernel, and the op list (e2e_ops.h / slots.txt).

  python3 networks/minivggnet_e2e/make_nets.py nchw_L2_V1024 [net ...]

Slot directory  nets/<net>/slots/<slot_id>/
  manifest.json   slot, source (workspace-relative), sha256, extra compile flags, family
  kernel.c ...    byte-identical copies of the measured kernel files
  glue.c          the measurement harness code (patched only where a dense array of the harness becomes a pointer to
                  the network tensor), plus <slot_id>_{prep,run,...}() entry points
build.sh renames every global symbol of kernel.o/glue.o with objcopy (--redefine-syms), so the machine code of the
kernel is exactly the one that was measured and slots cannot collide.
"""
import hashlib, json, re, shutil, sys
from pathlib import Path

W = Path(__file__).resolve().parent
while not (W / '.workspace-root').exists():
    W = W.parent
HERE = W / 'networks/minivggnet_e2e'


from families import sid, ptr_slot, fc_slot, softmax_slot, tm_slot, exh_slot, gather_slot, bn_nhwc_slot


def sha(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


DECL = re.compile(r'^(static )?float (\w+)((?:\[\d+\])+)( __attribute__\(\(aligned\(\d+\)\)\))?;', re.M)


def ptrify(text, names):
    """float NAME[a][b][c] -> static float (*NAME)[b][c];  (the dense harness array becomes a pointer to the net tensor)"""
    def rep(m):
        if m.group(2) not in names:
            return m.group(0)
        dims = re.findall(r'\[\d+\]', m.group(3))
        return f"static float (*{m.group(2)}){''.join(dims[1:])};" if len(dims) > 1 else f"static float *{m.group(2)};"
    return DECL.sub(rep, text)


def dense_slot(slot, e, out, kind):
    """dense_sources/<id>: the harness' source.c is the glue. kind: conv_fwd | fc_dw | conv_dw_flat"""
    s = W / e['source']
    d = s.parent
    out.mkdir(parents=True, exist_ok=True)
    for f in d.iterdir():
        if f.name in ('kernel.c', 'legacy.h', 'source.h', 'arrays.h'):
            shutil.copy2(f, out / f.name)
    src = (d / 'source.c').read_text()
    i = sid(slot)
    if kind == 'conv_fwd':
        if re.search(r'#define \w+ D\b', src):     # D is the kernel's own output array (39): keep it, alias it as the net tensor
            src = ptrify(src, {'input'})
            tail = f'''
/* ---- network entry points (appended by make_nets.py; everything above is the measurement harness) ---- */
#include <string.h>
void {i}_prep(const float *w, const float *b) {{ memcpy(W, w, sizeof W); memcpy(bias, b, sizeof bias); }}
float *{i}_run(const float *in, float *out) {{ (void)out; input = (void *)in; kernel(); return &D[0][0][0][0]; }}   /* D is the kernel's own output array: alias */
'''
        else:                                         # D is filled by dense_output() (pad + kernel + copy-out are all timed)
            src = ptrify(src, {'input', 'D'})
            tail = f'''
/* ---- network entry points (appended by make_nets.py; everything above is the measurement harness) ---- */
#include <string.h>
void {i}_prep(const float *w, const float *b) {{ memcpy(W, w, sizeof W); memcpy(bias, b, sizeof bias); }}
float *{i}_run(const float *in, float *out) {{ input = (void *)in; D = (void *)out; kernel(); return out; }}
'''
    elif kind == 'fc_dw':     # fc1.dW: input / d_output / d_weights are the kernel's own arrays -> copy-in glue, alias out
        tail = f'''
#include "e2e_helpers.h"
void {i}_in(const float *x, const float *dz) {{ e2e_copy(&input[0][0], x, sizeof input / 4); e2e_copy(&d_output[0][0], dz, sizeof d_output / 4); }}
void {i}_run(void) {{ kernel(); }}
float *{i}_out(void) {{ return &d_weights[0][0]; }}
'''
    elif kind == 'conv_dw_flat':
        src = ptrify(src, {'input', 'G'})
        tail = f'''
#include <string.h>
float *{i}_run(const float *x, const float *dy) {{ input = (void *)x; G = (void *)dy; kernel(); return &D[0][0][0][0]; }}
'''
    else:
        raise SystemExit(kind)
    (out / 'glue.c').write_text(src + tail)
    protos = {'conv_fwd': [f'void {i}_prep(const float *w, const float *b);', f'float *{i}_run(const float *in, float *out);'],
              'fc_dw': [f'void {i}_in(const float *x, const float *dz);', f'void {i}_run(void);', f'float *{i}_out(void);'],
              'conv_dw_flat': [f'float *{i}_run(const float *x, const float *dy);']}[kind]
    macros = {'conv_dw_flat': [f'#define {i}_DYBUF(local) (local)', f'#define {i}_CALL(x, dy) {i}_run(x, dy)']}.get(kind, [])
    return dict(family='dense_sources', flags=['-fno-unroll-loops'], fpga_flags=['-fno-unroll-loops'], kernel_files=['kernel.c'], protos=protos, macros=macros)


def main(nets):
    sel = json.loads((HERE / 'selection.json').read_text())
    for net in nets:
        root = HERE / 'nets' / net
        if root.exists():
            shutil.rmtree(root)
        slots = {}
        for slot, e in sel[net].items():
            out = root / 'slots' / sid(slot)
            fam = None
            src = e['source']
            if 'dense_sources' in src:
                kind = {'conv1_1.fwd': 'conv_fwd', 'conv1_2.fwd': 'conv_fwd', 'conv2_1.fwd': 'conv_fwd', 'conv2_2.fwd': 'conv_fwd',
                        'fc1.dW': 'fc_dw', 'conv2_1.dW': 'conv_dw_flat'}[slot]
                fam = dense_slot(slot, e, out, kind)
            role = None
            if fam is None:
                tbl = {'bn1,bn2.fwd': 'bn_fwd', 'bn3,bn4.fwd': 'bn_fwd', 'bn5.fwd': 'bn_fwd', 'bn1,bn2.bwd': 'bn_bwd',
                       'bn3,bn4.bwd': 'bn_bwd', 'bn5.bwd': 'bn_bwd', 'pool1.fwd': 'pool_fwd', 'pool2.fwd': 'pool_fwd',
                       'pool1.bwd': 'pool_bwd', 'pool2.bwd': 'pool_bwd'}
                if slot.startswith('bn') and 'NHWC_' in src:      # register_sweep NHWC BN (fwd = measured, bwd = Spike-only stand-in)
                    fam = bn_nhwc_slot(slot, e, out, 'bn_nhwc_fwd' if slot.endswith('.fwd') else 'bn_nhwc_bwd')
                elif slot in tbl and not e.get('standin'):
                    fam = ptr_slot(slot, e, out, tbl[slot])
                elif slot in ('fc1.fwd', 'fc2.fwd'):
                    fam = fc_slot(slot, e, out, 'fc_fwd')
                elif slot == 'fc2.dW':
                    fam = fc_slot(slot, e, out, 'fc_dw')
                elif slot == 'fc1.dIn':
                    fam = fc_slot(slot, e, out, 'fc_dinput_relu')
                elif 'minivgg_double_buffer' in src and slot.startswith(('conv1_1', 'conv2_1')):
                    fam = tm_slot(slot, e, out, {'fwd': 'tm_fwd', 'dIn': 'tm_dinput', 'dW': 'tm_dw'}[slot.split('.')[1]])
                elif 'n32_exhaustive' in src and slot.endswith('.dIn'):
                    fam = exh_slot(slot, e, out, 'dIn')
                elif 'direct_gather' in src and slot == 'conv2_2.dW':
                    fam = gather_slot(slot, e, out)
                elif 'rvv_unrolled' in src and slot.endswith('.dW'):
                    fam = exh_slot(slot, e, out, 'dW')
                elif slot == 'softmax_ce':
                    fam = softmax_slot(slot, e, out)
            if fam is None:
                continue   # other families: added as they are implemented
            fam.update(slot=slot, id=sid(slot), source=src, sha256=e['sha256'], layout=e['layout'], kernel=e['kernel'])
            slots[sid(slot)] = fam
            kf = next((out / c for c in ('kernel.c', 'k/k/kernel.c', 'simple.c') if (out / c).exists()), None)
            assert kf is not None, slot
            assert sha(kf) == e['sha256'] == sha(W / src), (slot, 'kernel copy differs from the selected source')
            fam['kernel_copy'] = str(kf.relative_to(out))
            (out / 'manifest.json').write_text(json.dumps(fam, indent=1))
        (root / 'slots.json').write_text(json.dumps(slots, indent=1))
        PREP = {'conv1_1_fwd': 'cw1, cb1', 'conv1_2_fwd': 'cw2, cb2', 'conv2_1_fwd': 'cw3, cb3', 'conv2_2_fwd': 'cw4, cb4',
                'fc1_fwd': 'fw1, fb1', 'fc2_fwd': 'fw2, fb2', 'fc1_dIn': 'fw1', 'conv1_2_dIn': 'cw2', 'conv2_2_dIn': 'cw4',
                'conv2_2_dW': ''}
        hdr = ['// generated by make_nets.py: entry points of the slots of ' + net, '#ifndef E2E_SLOTS_H', '#define E2E_SLOTS_H']
        for i, m in slots.items():
            hdr += m['protos'] + m.get('macros', [])
        calls = ' '.join(f'{i}_prep({a});' for i, a in PREP.items() if i in slots and any(f' {i}_prep(' in pr or f'*{i}_prep(' in pr for pr in slots[i]['protos']))
        hdr += [f'#define E2E_PREP_ALL() do {{ {calls} }} while (0)', '#endif']
        (root / 'e2e_slots.h').write_text('\n'.join(hdr) + '\n')
        print(net, len(slots), 'slots generated:', ' '.join(slots))


if __name__ == '__main__':
    main(sys.argv[1:] or ['nchw_L2_V1024'])
