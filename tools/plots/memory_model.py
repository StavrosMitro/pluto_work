#!/usr/bin/env python3
"""Memory requirement (bytes) of every MiniVGGNet kernel, by buffer role.

    python3 tools/plots/memory_model.py            # self-check against the e2e ELF symbol sizes, print table

buffers(layer, op, layout, algorithm, batch) -> list of (role, name, bytes)
The buffers are those the timed operation touches (pad + kernel + compaction): the dense tensor that a pad step
reads is listed as its own buffer, so NCHW / NHWC / FLAT are compared on the same footing.
Unroll factors and cache tile sizes do not change the buffers (registers / loop order only), so the requirement
depends on (layer, op, layout, algorithm). Sizes follow the harness declarations:
  * conv: padded input (H+2)(W+2); FLAT input (H+2)(W+2)+2 per channel, FLAT output stream H(W+2) per channel
    followed by compaction into the dense tensor; weights K*C*3*3
  * dW direct_gather: uint32 byte-offset LUT 4*H*W*C*9; packed_tiled: A/B/partial scratch
    (conv/tilemind_flow/minivggnet/_shared/dweights/packed_tiled/memory_accounting.json, pure algorithm, without the unused LUT
    that the shared benchmark driver keeps); packed_full_batch: A+B+partial over the whole batch (README there);
    im2col_gemm: workspace from the im2col metadata.json (source slab, packed dY, im2col panel, partial)
  * pool: int32 argmax index per output element; BN: x_norm kept for backward, per-channel statistics
  * FC update: weights, velocity (momentum), dW
The self-check compares these numbers with the symbol sizes of the e2e network ELFs (networks/minivggnet_e2e).
"""
import json
from pathlib import Path

W = Path(__file__).resolve().parent
while not (W / '.workspace-root').exists():
    W = W.parent
F = 4  # FP32 / int32 / uint32 bytes
N32 = 32
CONV = {'conv1_1': (3, 32, 32), 'conv1_2': (32, 32, 32), 'conv2_1': (32, 64, 16), 'conv2_2': (64, 64, 16)}  # C, K, H(=W)
POOL = {'pool1': (32, 32), 'pool2': (64, 16)}                     # C, H(=W) of the input
BN = {'bn1_bn2': (32, 1024), 'bn3_bn4': (64, 256), 'bn5': (512, 1)}  # C, H*W
FC = {'fc1': (4096, 512), 'fc2': (512, 100)}                      # in, out
ROLES = ['input', 'padded / expanded copy', 'weights', 'output', 'output stream + compaction',
         'algorithm workspace', 'indices / statistics']

_acc = {r['layer']: r for r in json.loads(
    (W / 'conv/tilemind_flow/minivggnet/_shared/dweights/packed_tiled/memory_accounting.json').read_text())['rows']}
_FULL_BATCH = {'conv1_2': 41_981_056, 'conv2_2': 21_121_280}  # packed_full_batch/README.md (A+B+partial)


def _im2col(layer, layout):
    p = W / f'conv/patched_pluto_flow/minivggnet/{layer}/dWeights/{layout}/history/im2col_gemm/n32_fp32/e32/metadata.json'
    if not p.exists():
        p = W / f'conv/patched_pluto_flow/minivggnet/{layer}/dWeights/NCHW/history/im2col_gemm/n32_fp32/e32/metadata.json'
    ws = json.loads(p.read_text())['workspace']
    return [('algorithm workspace', 'im2col source slab', ws['source_slab']),
            ('algorithm workspace', 'packed dY panel', ws['packed_gradient']),
            ('algorithm workspace', 'im2col(X) panel', ws['im2col']),
            ('algorithm workspace', 'partial dW', ws['partial_output'])]


def buffers(layer, op, layout, algorithm='direct', batch=N32):
    n = int(batch)
    out = []
    a = lambda role, name, elems: out.append((role, name, int(elems) * F))
    if layer in CONV:
        C, K, H = CONV[layer]
        dense = lambda ch: n * ch * H * H
        pad = lambda ch: n * ch * (H + 2) * (H + 2)
        pad_flat = lambda ch: n * ch * ((H + 2) * (H + 2) + 2)
        stream = lambda ch: n * ch * H * (H + 2)
        flat = layout == 'FLAT'
        if op == 'fwd':
            a('input', 'X (dense, pad source)', dense(C))
            a('padded / expanded copy', 'X padded' + (' (FLAT)' if flat else ''), pad_flat(C) if flat else pad(C))
            a('weights', 'W', K * C * 9)
            a('weights', 'bias', K)
            if flat:
                a('output stream + compaction', 'Y stream H(W+2)', stream(K))
            a('output', 'Y (dense)', dense(K))
        elif op == 'dIn':
            a('input', 'dY (dense, pad source)', dense(K))
            a('padded / expanded copy', 'dY padded' + (' (FLAT)' if flat else ''), pad_flat(K) if flat else pad(K))
            a('weights', 'W', K * C * 9)
            if flat:
                a('output stream + compaction', 'dX stream H(W+2)', stream(C))
            a('output', 'dX (dense)', dense(C))
        elif op == 'dW':
            a('input', 'X (dense, pad source)', dense(C))
            a('padded / expanded copy', 'X padded' + (' (FLAT)' if flat else ''), pad_flat(C) if flat else pad(C))
            a('input', 'dY (dense)', dense(K))
            if flat:
                a('padded / expanded copy', 'dY stream H(W+2)', stream(K))
            a('output', 'dW', K * C * 9)
            if algorithm.startswith('direct_gather'):
                out.append(('algorithm workspace', 'gather LUT (uint32 offsets)', _acc[layer]['gather_offsets']))
            elif algorithm == 'packed_tiled':
                r = _acc[layer]
                out += [('algorithm workspace', 'packed A (dY)', r['packed_A']),
                        ('algorithm workspace', 'packed B (im2col X) + guard', r['packed_B_with_guard']),
                        ('algorithm workspace', 'partial dW', r['packed_partial'])]
            elif algorithm == 'packed_full_batch':
                out.append(('algorithm workspace', 'packed A+B+partial (whole batch)', _FULL_BATCH[layer]))
            elif algorithm == 'im2col_gemm':
                out += _im2col(layer, layout)
    elif layer in POOL and op in ('fwd', 'bwd'):
        C, H = POOL[layer]
        big, small = n * C * H * H, n * C * (H // 2) * (H // 2)
        if op == 'fwd':
            a('input', 'X', big); a('output', 'Y', small); a('indices / statistics', 'argmax (int32)', small)
        else:
            a('input', 'dY', small); a('indices / statistics', 'argmax (int32)', small); a('output', 'dX', big)
    elif layer in BN and op in ('fwd', 'bwd'):
        C, HW = BN[layer]
        t = n * C * HW
        if op == 'fwd':
            a('input', 'X', t); a('output', 'Y', t); a('output', 'x_norm (kept for backward)', t)
            a('indices / statistics', 'per-channel (gamma, beta, mean, var, running, sums)', 10 * C)
        else:
            a('input', 'dY', t); a('input', 'x_norm', t); a('algorithm workspace', 'dx_norm', t); a('output', 'dX', t)
            a('indices / statistics', 'per-channel (gamma, var, dgamma, dbeta, invstd, S1, S2)', 7 * C)
    elif layer in FC:
        I, O = FC[layer]
        if op == 'fwd':
            a('input', 'X', n * I); a('weights', 'W', I * O); a('weights', 'bias', O); a('output', 'Y', n * O)
        elif op == 'dW':
            a('input', 'X', n * I); a('input', 'dY', n * O); a('output', 'dW', I * O)
        elif op == 'dIn':  # FC1 dInput fused with ReLU5 backward
            a('input', 'dY', n * O); a('input', 'fc1 output (ReLU mask)', n * O)
            a('algorithm workspace', 'dZ (after ReLU)', n * O); a('weights', 'W', I * O); a('output', 'dX', n * I)
        elif op == 'update':
            a('weights', 'W', I * O); a('algorithm workspace', 'velocity (momentum)', I * O); a('input', 'dW', I * O)
    elif layer == 'softmax' and op == 'fwd':
        a('input', 'logits', n * 100); a('output', 'probabilities / dlogits', n * 100)
        a('indices / statistics', 'labels (int32)', n)
    return out


def total(*args, **kw):
    return sum(b for _, _, b in buffers(*args, **kw))


# ---- self-check against the compiled end-to-end network (exact symbol sizes) ----
def _check():
    import subprocess, re
    e2e = W / 'networks/minivggnet_e2e'
    sel = json.loads((e2e / 'selection.json').read_text())
    bad = ok = 0
    for net, slots in sel.items():
        elf = e2e / f'build/bin/e2e_{net}_spike.spike'
        if not elf.exists():
            continue
        syms = {}
        for line in subprocess.run(['riscv64-unknown-elf-nm', '-S', str(elf)], capture_output=True, text=True).stdout.splitlines():
            p = line.split()
            if len(p) == 4 and '__' in p[3] and p[2] in 'bBdD':
                slot, name = p[3].split('__', 1)
                syms.setdefault(slot, {})[name] = int(p[1], 16)
        for slot, s in slots.items():
            m = re.match(r'(conv\d_\d)\.(fwd|dIn|dW)$', slot)
            if not m or s.get('layout') in (None, '-'):
                continue
            key = slot.replace('.', '_')
            if key not in syms:
                continue
            layer, op = m.groups()
            kern = s['kernel']
            batch = 1 if op == 'fwd' and layer in ('conv1_2', 'conv2_2') else N32  # per-image calls in the e2e net
            alg = 'direct_gather' if 'direct_gather' in kern else 'direct'
            model = {b for _, _, b in buffers(layer, op, s['layout'], alg, batch)}
            got = sorted(v for k, v in syms[key].items() if v > 4096)
            miss = [v for v in got if v not in model and v // 32 * 32 not in model]
            if miss:
                bad += 1
                print(f'MISMATCH {net} {slot} {s["layout"]} {kern}: ELF {got} model {sorted(model)}')
            else:
                ok += 1
    print(f'self-check: {ok} slots match the ELF symbol sizes, {bad} mismatches')
    return bad == 0


if __name__ == '__main__':
    _check()
    for layer in list(CONV) + list(POOL) + list(BN) + list(FC) + ['softmax']:
        for op in ('fwd', 'dIn', 'dW', 'bwd', 'update'):
            bs = buffers(layer, op, 'NCHW')
            if bs:
                print(f'{layer:8s} {op:6s} NCHW {sum(b for *_, b in bs) / 2**20:8.2f} MiB')
