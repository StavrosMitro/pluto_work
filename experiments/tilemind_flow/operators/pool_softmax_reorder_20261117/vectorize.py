#!/usr/bin/env python3
"""Honor the actual tiled Pluto SIMD markers; custom reductions are explicit."""
import copy
import json
import workflow as w

prior = w.legacy.oldrun.load_module('prior_operator_vectorization', w.PREVIOUS / 'vectorize.py')
v = prior.v
ca = v.ca


class Lower(prior.Lower):
    def __init__(self, tree, host=False):
        super().__init__(tree, host=host)
        self.marked = {}
        self.unmarked_scalar_loops = []
        def visit(node):
            if isinstance(node, ca.Compound):
                items = node.block_items or []
                for i, child in enumerate(items[:-1]):
                    if isinstance(child, ca.Pragma) and child.string in ('vector always', 'tilemind reduction'):
                        assert isinstance(items[i + 1], ca.For)
                        self.marked[id(items[i + 1])] = child.string
            for _, child in node.children(): visit(child)
        visit(tree)
        assert self.marked, 'No verified SIMD/reduction marker in tiled input'

    def for_loop(self, node):
        if id(node) not in self.marked:
            if not v.nodes(node.stmt, ca.For): self.unmarked_scalar_loops.append(w.legacy.oldrun.iterator(node))
            return f'for({v.GEN.visit(node.init)};{v.GEN.visit(node.cond)};{v.GEN.visit(node.next)})' + self.statement(node.stmt)
        assert not v.nodes(node.stmt, ca.For), 'Marked vector axis must be innermost in this backend'
        axis, lo, hi, step = v.loop_info(node)
        init = node.init.decls[0].init if isinstance(node.init, ca.DeclList) else node.init.rvalue
        try: span = v.sp.simplify(v.index(node.cond.right) - v.index(init) + 1 - int(node.cond.op == '<'))
        except v.Unsupported: return super().for_loop(node)
        if not span.is_Integer or int(span) <= 16: return super().for_loop(node)
        assert step == 1
        count = int(span)
        width = self.name('vl')
        body = self.leaf_body(node.stmt, axis, step, width)
        def config(n):
            return f'size_t {width}={n};' + ('' if self.host else prior.a.assembly(f'vsetivli zero, {n}, e32, m1, ta, ma'))
        # Known complete strips have no unreachable dynamic tail config. This
        # permits safe config motion across their enclosing uniform loops.
        text = '{' + v.GEN.visit(node.init) + ';'
        text += f'for(;{axis}+15<=({hi});{axis}+=16)' + '{' + config(16) + body + '}'
        if count % 16:
            text += '{' + config(count % 16) + body + f'{axis}+={count % 16};' + '}'
        return text + '}'


def main():
    rows = json.loads((w.HERE / 'cases.json').read_text())
    for row in rows:
        folder = w.ROOT / row['directory']
        tree = w.parse_tree((folder / 'tiled.c').read_text())
        lower = Lower(copy.deepcopy(tree)); text, motion = lower.generate()
        (folder / 'simple.c').write_text(text)
        host = Lower(copy.deepcopy(tree), host=True); model, _ = host.generate()
        (folder / 'host_model.c').write_text(model)
        row.update(simple_sha256=w.sha(folder / 'simple.c'), host_sha256=w.sha(folder / 'host_model.c'),
            register_unrolling=False, target_vlen=512, lmul=1, config_motion=motion,
            retained_reductions=lower.retained, packet_register_peak=lower.packet_peak,
            packet_sites=lower.rows, marker_count=len(lower.marked),
            unmarked_scalar_loops=lower.unmarked_scalar_loops)
        w.write(folder / 'provenance.json', row)
        print(row['identity'], 'markers', len(lower.marked), 'registers', lower.packet_peak, flush=True)
    w.write(w.HERE / 'cases.json', rows)


if __name__ == '__main__': main()
