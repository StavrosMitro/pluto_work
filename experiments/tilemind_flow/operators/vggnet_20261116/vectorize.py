#!/usr/bin/env python3
"""Lower actual tiled loops to e32/m1 assembly, retaining reduction seeds.

No output unrolling, no padding, no overcomputation. Cephes exp is the sole
approximate primitive; all other arithmetic keeps separate FP32 operations.
"""
# The FP32 exp polynomial/range reduction is derived from Ara exp.h:
# Copyright 2022 ETH Zurich and University of Bologna.
# SPDX-License-Identifier: Apache-2.0
# Licensed under the Apache License, Version 2.0; see
# https://www.apache.org/licenses/LICENSE-2.0
# Distributed on an "AS IS" basis, WITHOUT WARRANTIES OR CONDITIONS OF ANY
# KIND, either express or implied. See the License for the specific language
# governing permissions and limitations under the License.
import copy
import argparse
import json
import re
import sys
import suite as s

sys.path.insert(0, str(s.OLD))
import asm_backend as a
import rvv_code
import simple_placement as placement
import vectorize as shared_v

# This script is also called vectorize.py: resolve the shared module explicitly
# when executing it as a CLI (Python's import search otherwise finds this file).
if not hasattr(shared_v, 'Packet'):
    shared_v = s.oldrun.load_module('operator_shared_vectorize', s.OLD / 'vectorize.py')
v = a.v
ca = v.ca

HOST = r'''
static inline float operator_exp_scalar(float input){
 float x=fmaxf(fminf(input,88.3762626647949f),-88.3762626647949f);
 float fx=x*1.44269504088896341f;fx=fx+0.5f;
 float tmp=(float)(int)fx;fx=tmp-(fx<tmp?1.0f:0.0f);
 tmp=fx*0.693359375f;x=x-tmp;tmp=fx*(-2.12194440e-4f);x=x-tmp;
 float z=x*x;float y=1.9875691500E-4f;
 y=y*x;y=y+1.3981999507E-3f;y=y*x;y=y+8.3334519073E-3f;
 y=y*x;y=y+4.1665795894E-2f;y=y*x;y=y+1.6666665459E-1f;
 y=y*x;y=y+5.0000001201E-1f;y=y*z;y=y+x;y=y+1.0f;
 uint32_t bits=(uint32_t)((int)fx+127)<<23;float scale;memcpy(&scale,&bits,4);
 return y*scale;
}
static inline fv f_exp(fv a,size_t n){fv r;for(size_t i=0;i<n;i++)r.x[i]=operator_exp_scalar(a.x[i]);return r;}
static inline mv m_not(mv a,size_t n){mv r;for(size_t i=0;i<n;i++)r.x[i]=!a.x[i];return r;}
static inline fv f_mload(const float *p,ptrdiff_t stride,mv m,size_t n){fv r;for(size_t i=0;i<n;i++)if(m.x[i])r.x[i]=*(const float*)((const char*)p+i*stride);return r;}
static inline fv f_maskadd(fv a,fv b,mv m,size_t n){fv r;for(size_t i=0;i<n;i++)if(m.x[i])r.x[i]=a.x[i]+b.x[i];return r;}
static inline void f_mstore(float *p,ptrdiff_t stride,fv a,mv m,size_t n){for(size_t i=0;i<n;i++)if(m.x[i])*(float*)((char*)p+i*stride)=a.x[i];}
static inline float f_maxred(fv a,float seed,size_t n){for(size_t i=0;i<n;i++)if(a.x[i]>seed)seed=a.x[i];return seed;}
'''


class Packet(placement.CachedPacket):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.observed_cache = {}
        self.observed_loads = {}

    def value(self, node, want=None):
        if isinstance(node, ca.FuncCall) and node.name.name == 'expf':
            key = (v.GEN.visit(node), 'f')
            if key not in self.cache:
                arg = self.value(node.args.exprs[0], 'f')
                self.cache[key] = self.emit('fv', f'f_exp({arg},{self.vl})')
            return self.cache[key]
        if isinstance(node, ca.UnaryOp) and node.op == '!':
            arg = self.value(node.expr, 'm')
            return self.emit('mv', f'm_not({arg},{self.vl})')
        return super().value(node, want)

    def assignment(self, node):
        target = v.GEN.visit(node.lvalue)
        if (node.op == '=' and isinstance(node.rvalue, ca.TernaryOp)
                and v.GEN.visit(node.rvalue.iffalse) == target):
            rhs = node.rvalue
            if self.stride(node.lvalue) == 0:
                # Stable softmax maximum. Finite logits are the supported domain.
                value = self.value(rhs.iftrue, 'f')
                self.lines.append(f'{target}=f_maxred({value},{target},{self.vl});')
                self.reductions += 1
                return
            # Predicated pooling +=: no loads/additions/stores on inactive lanes.
            if isinstance(rhs.iftrue, ca.BinaryOp) and rhs.iftrue.op == '+' and v.GEN.visit(rhs.iftrue.left) == target:
                mask = self.value(rhs.cond, 'm')
                value = self.value(rhs.iftrue.right, 'f')
                stride = self.stride(node.lvalue)
                old = self.emit('fv', f'f_mload(&{target},{stride},{mask},{self.vl})')
                new = self.emit('fv', f'f_maskadd({old},{value},{mask},{self.vl})')
                self.lines.append(f'f_mstore(&{target},{stride},{new},{mask},{self.vl});')
                self.stores += 1
                return
        return super().assignment(node)


class Assembly(a.PacketAssembly):
    def __init__(self, lines, seeds):
        super().__init__([])
        # Extend the typed operation IR locally; the fusion backend is unchanged.
        self.ops = []
        self.seeds = seeds
        self.busy.update(seeds.values())
        for line in lines:
            match = re.fullmatch(r'(fv|iv|mv) (rv_v\d+)=(\w+)\((.*)\);', line)
            if match:
                typ, name, fn, parameters = match.groups()
                self.ops.append((name, typ, fn, a.args(parameters)[:-1])); continue
            match = re.fullmatch(r'(f_mstore|[fi]_store)\((.*)\);', line)
            if match:
                self.ops.append((None, None, match[1], a.args(match[2])[:-1])); continue
            match = re.fullmatch(r'(.+)=f_(red|maxred)\((.*)\);', line)
            if match:
                self.ops.append((None, None, 'f_' + match[2], [match[1]] + a.args(match[3])[:-1])); continue
            raise ValueError('Unknown operator IR ' + line)
        self.last = {}
        for i, (_, _, _, args) in enumerate(self.ops):
            for arg in args:
                if re.fullmatch(r'rv_v\d+', arg): self.last[arg] = i

    def exp(self, dest, src):
        scratch = [self.allocate('fv') for _ in range(6)]
        x, fx, tmp, z, poly, integer = ['v' + str(r) for r, _ in scratch]
        constants = ['88.3762626647949f', '-88.3762626647949f', '1.44269504088896341f',
            '0.5f', '1.0f', '0.693359375f', '-2.12194440e-4f', '1.9875691500E-4f',
            '1.3981999507E-3f', '8.3334519073E-3f', '4.1665795894E-2f',
            '1.6666665459E-1f', '5.0000001201E-1f']
        ins = [f'vfmin.vf {x}, {src}, %0', f'vfmax.vf {x}, {x}, %1',
            f'vfmul.vf {fx}, {x}, %2', f'vfadd.vf {fx}, {fx}, %3',
            f'vfcvt.rtz.x.f.v {integer}, {fx}', f'vfcvt.f.x.v {tmp}, {integer}',
            f'vmflt.vv v0, {fx}, {tmp}', f'vfsub.vf {z}, {tmp}, %4',
            f'vmerge.vvm {fx}, {tmp}, {z}, v0', f'vfmul.vf {tmp}, {fx}, %5',
            f'vfsub.vv {x}, {x}, {tmp}', f'vfmul.vf {tmp}, {fx}, %6',
            f'vfsub.vv {x}, {x}, {tmp}', f'vfmul.vv {z}, {x}, {x}', f'vfmv.v.f {poly}, %7']
        for k in range(8, 13): ins += [f'vfmul.vv {poly}, {poly}, {x}', f'vfadd.vf {poly}, {poly}, %{k}']
        ins += [f'vfmul.vv {poly}, {poly}, {z}', f'vfadd.vv {poly}, {poly}, {x}',
            f'vfadd.vf {poly}, {poly}, %4', f'vfcvt.rtz.x.f.v {integer}, {fx}',
            f'vadd.vx {integer}, {integer}, %13', f'vsll.vi {integer}, {integer}, 23',
            f'vfmul.vv {dest}, {poly}, {integer}']
        self.busy.difference_update(r for r, _ in scratch)
        return '\\n\\t'.join(ins), ', '.join('"f"(' + x + ')' for x in constants) + ', "r"((long)127)', scratch + [(0, 1)]

    def emit(self):
        for i, (name, typ, fn, args) in enumerate(self.ops):
            dest = self.allocate(typ) if name else None
            if name: self.reg[name] = dest
            rr = lambda x: 'v' + str(self.reg[x][0])
            d = 'v' + str(dest[0]) if dest else None
            writes = [dest] if dest else []
            inputs = outputs = ''
            if fn in ('f_splat', 'i_splat'):
                ins = ('vfmv.v.f' if fn == 'f_splat' else 'vmv.v.x') + ' ' + d + ', %0'
                inputs = ('"f"' if fn == 'f_splat' else '"r"') + '(' + args[0] + ')'
            elif fn in ('f_load', 'i_load', 'f_mload'):
                stride = int(args[1]); ins = ('vle32.v ' + d + ', (%0)' if stride == 4 else 'vlse32.v ' + d + ', (%0), %1')
                inputs = '"r"(' + args[0] + ')' + (', "r"((ptrdiff_t)(' + args[1] + '))' if stride != 4 else '')
                if fn == 'f_mload': ins = 'vmmv.m v0, ' + rr(args[2]) + '\\n\\t' + ins + ', v0.t'; writes.append((0, 1))
            elif fn in ('f_store', 'i_store', 'f_mstore'):
                stride = int(args[1]); ins = ('vse32.v ' + rr(args[2]) + ', (%0)' if stride == 4 else 'vsse32.v ' + rr(args[2]) + ', (%0), %1')
                inputs = '"r"(' + args[0] + ')' + (', "r"((ptrdiff_t)(' + args[1] + '))' if stride != 4 else '')
                if fn == 'f_mstore': ins = 'vmmv.m v0, ' + rr(args[3]) + '\\n\\t' + ins + ', v0.t'; writes.append((0, 1))
            elif fn in ('f_add', 'f_sub', 'f_mul', 'f_div', 'f_maskadd'):
                op = {'f_add': 'vfadd', 'f_sub': 'vfsub', 'f_mul': 'vfmul', 'f_div': 'vfdiv', 'f_maskadd': 'vfadd'}[fn]
                ins = op + '.vv ' + d + ', ' + rr(args[0]) + ', ' + rr(args[1])
                if fn == 'f_maskadd': ins = 'vmmv.m v0, ' + rr(args[2]) + '\\n\\t' + ins + ', v0.t'; writes.append((0, 1))
            elif fn in ('f_lt', 'f_le', 'f_gt', 'f_ge', 'f_eq', 'f_ne'):
                left, right = args
                if fn in ('f_gt', 'f_ge'): left, right = right, left
                op = {'f_lt': 'vmflt', 'f_le': 'vmfle', 'f_gt': 'vmflt', 'f_ge': 'vmfle', 'f_eq': 'vmfeq', 'f_ne': 'vmfne'}[fn]
                ins = op + '.vv ' + d + ', ' + rr(left) + ', ' + rr(right)
            elif fn in ('m_and', 'm_or', 'm_not'):
                ins = ('vmnand.mm ' + d + ', ' + rr(args[0]) + ', ' + rr(args[0]) if fn == 'm_not' else
                       ('vmand' if fn == 'm_and' else 'vmor') + '.mm ' + d + ', ' + rr(args[0]) + ', ' + rr(args[1]))
            elif fn in ('f_sel', 'i_sel'):
                ins = 'vmmv.m v0, ' + rr(args[2]) + '\\n\\tvmerge.vvm ' + d + ', ' + rr(args[0]) + ', ' + rr(args[1]) + ', v0'
                writes.append((0, 1))
            elif fn in ('f_red', 'f_maxred'):
                target, data, initial = args
                assert target in self.seeds, ('Reduction seed was not retained', target)
                seed = 'v' + str(self.seeds[target])
                ins = ('vfredosum' if fn == 'f_red' else 'vfredmax') + '.vs ' + seed + ', ' + rr(data) + ', ' + seed
                writes.append((self.seeds[target], 1))
            elif fn == 'f_exp':
                ins, inputs, scratch = self.exp(d, rr(args[0])); writes += scratch
            else: raise ValueError(fn)
            self.lines.append(a.assembly(ins, outputs, inputs, writes))
            for key, (r, width) in list(self.reg.items()):
                if self.last.get(key, -1) <= i:
                    self.busy.difference_update(range(r, r + width)); del self.reg[key]
        return '\n'.join(self.lines)


class Lower(a.Lower):
    def __init__(self, tree, host=False):
        super().__init__(tree, host=host)
        self.seeds = {}
        self.retained = []

    def packet(self, statements, axis, step, vl):
        p = Packet(self, axis, step, vl)
        for stmt in statements:
            if not isinstance(stmt, ca.EmptyStatement): p.assignment(stmt)
        self.rows.append(dict(axis=axis, stores=p.stores, reductions=p.reductions))
        if self.host: return '{\n' + '\n'.join(p.lines) + '\n}'
        translator = Assembly(p.lines, self.seeds)
        text = translator.emit(); self.packet_peak = max(self.packet_peak, translator.peak)
        return '{\n' + text + '\n}'

    def statement(self, node):
        if isinstance(node, ca.For) and not self.seeds:
            assignments = v.nodes(node.stmt, ca.Assignment)
            reduced = []
            for stmt in assignments:
                if not isinstance(stmt.lvalue, ca.ArrayRef): continue
                if stmt.op == '+=' or (stmt.op == '=' and isinstance(stmt.rvalue, ca.TernaryOp)
                        and v.GEN.visit(stmt.rvalue.iffalse) == v.GEN.visit(stmt.lvalue)
                        and not isinstance(stmt.rvalue.iftrue, ca.BinaryOp)):
                    reduced.append(stmt.lvalue)
            internal = {s.oldrun.iterator(loop) for loop in [node] + v.nodes(node.stmt, ca.For)}
            targets = list(dict.fromkeys(v.GEN.visit(x) for x in reduced))
            invariant = reduced and all(not s.oldrun.names(x).intersection(internal) for x in reduced)
            calls = [x for x in v.nodes(node, ca.FuncCall) if x.name.name not in ('min', 'max', 'floord', 'ceild')]
            if invariant and not calls:
                self.seeds = {target: 31 - i for i, target in enumerate(targets)}
                self.retained.append(dict(seeds=targets, scope_iterator=s.oldrun.iterator(node)))
                body = self.for_loop(node)
                if self.host:
                    self.seeds = {}; return body
                setup = a.assembly('vsetivli zero, 16, e32, m1, ta, ma')
                seed = '\n'.join(a.assembly(f'vfmv.s.f v{r}, %0', inputs='"f"(' + target + ')', writes=[(r, 1)]) for target, r in self.seeds.items())
                finish = '\n'.join(a.assembly(f'vfmv.f.s %0, v{r}', outputs='"=f"(' + target + ')') for target, r in self.seeds.items())
                self.seeds = {}
                return '{\n' + setup + '\n' + seed + '\n' + body + '\n' + finish + '\n}'
        # Bypass Conv-specific region discovery; all reductions are generic.
        return v.Lower.statement(self, node)

    def for_loop(self, node):
        if v.nodes(node.stmt, ca.For):
            return f'for({v.GEN.visit(node.init)};{v.GEN.visit(node.cond)};{v.GEN.visit(node.next)})' + self.statement(node.stmt)
        calls = [x.name.name for x in v.nodes(node.stmt, ca.FuncCall)]
        if any(x in ('sqrtf', 'logf') for x in calls):
            self.rows.append(dict(scalar_finalization=calls, axis=s.oldrun.iterator(node)))
            return v.GEN.visit(node)
        axis, lo, hi, step = v.loop_info(node)
        try:
            width = self.name('vl')
            body = self.leaf_body(node.stmt, axis, step, width)
            span = v.sp.simplify(v.index(node.cond.right) - v.index(node.init.rvalue) + 1 - int(node.cond.op == '<'))
            if span.is_Integer and 0 < int(span) // step <= 16:
                count = (int(span) - 1) // step + 1
                cfg = f'size_t {width}={count};' if self.host else f'size_t {width}={count};' + a.assembly(f'vsetivli zero, {count}, e32, m1, ta, ma')
                return '{' + v.GEN.visit(node.init) + ';' + cfg + body + f'{axis}+={count * step};' + '}'
            cfg = f'size_t {width}=16;' if self.host else 'size_t ' + width + '=16;' + a.assembly('vsetivli zero, 16, e32, m1, ta, ma')
            tail = f'size_t {width}=f_vl((size_t)((({hi})-{axis})/{step}+1));'
            if not self.host: tail = a.setvl(width, f'((({hi})-{axis})/{step}+1)')
            return '{' + v.GEN.visit(node.init) + ';' + f'for(;{axis}+{15 * step}<=({hi});{axis}+={16 * step})' + '{' + cfg + body + '}' + f'if({axis}<=({hi}))' + '{' + tail + body + f'{axis}+=(int){width}*{step};' + '}}'
        except (v.Unsupported, ValueError) as e:
            raise RuntimeError('Unvectorized leaf ' + v.GEN.visit(node)[:600] + ': ' + str(e)) from e

    def generate(self):
        text = super().generate().replace('void forward_relu_bn_pool(void)', 'void kernel(void)')
        if self.host:
            text = text.replace('#include "fusion_rvv.h"', '#include "fusion_rvv.h"\n#include <string.h>\n' + HOST)
            return text, {}
        return rvv_code.configure(text, vlen=512)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--only')
    args = parser.parse_args()
    rows = json.loads((s.HERE / 'cases.json').read_text())
    for row in rows:
        if args.only and args.only not in row['identity']: continue
        folder = s.ROOT / row['directory']
        assert row['tiling'] == 'PASS' and s.sha(folder / 'tiled.c') == row['tiled_sha256']
        tree = s.oldrun.parse((folder / 'tiled.c').read_text())
        lower = Lower(copy.deepcopy(tree))
        text, motion = lower.generate()
        (folder / 'simple.c').write_text(text)
        host = Lower(copy.deepcopy(tree), host=True)
        model, _ = host.generate()
        (folder / 'host_model.c').write_text(model)
        row.update(simple_sha256=s.sha(folder / 'simple.c'), host_sha256=s.sha(folder / 'host_model.c'),
            register_unrolling=False, target_vlen=512, lmul=1, config_motion=motion,
            retained_reductions=lower.retained, packet_register_peak=lower.packet_peak,
            packet_sites=lower.rows, approximate_exp=row['family'] == 'softmax' and row['mode'] == 'forward')
        s.write(folder / 'provenance.json', row)
        print(row['identity'], 'RVV', lower.packet_peak, 'regs', flush=True)
    s.write(s.HERE / 'cases.json', rows)


if __name__ == '__main__': main()
