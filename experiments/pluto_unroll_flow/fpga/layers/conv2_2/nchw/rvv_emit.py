"""Vector statements shared by gen_kernels.py and pluto2rvv.py (classic NCHW).

The same rule as dse/rvv_emit.py for the stream convolution; only the
addresses differ. Here a sum is one output row piece O[0][k][oj][lbv..] and an
input tap is I[0][c][oj + r][lbv + s ..].

A "row" is a run of up to 3 taps of one input row whose inputs are the same
data shifted by one element (the taps s = 0, 1, 2 of one kernel row). When
several output rows are computed together (oj unrolled), one input row feeds
every output row that needs it: its taps carry the vfmacc of all those sums.

Two input modes:

  loads   every tap is a unit-stride load into the same register.

  slides  the first tap of a row is a load, the others are vfslide1down from
          the tap before. The statements are ordered so that the load unit,
          the slide unit and the FPU can work at the same time:

              vle     A0 <- row 0, s = 0
              vfmacc  LEAD sums with A0          start the chain on the load
              slide   A1 <- A0 ; slide A2 <- A1  the two slides together
              vle     B0 <- row 1, s = 0         the load of the next row,
                                                 issued before the vfmacc below
              vfmacc  the other sums with A0, then all sums with A1, with A2
              vfmacc  LEAD sums with B0 ; slide B1, B2 ; vle C0 ; ...

          Four input registers are used in turn, so the early load of the
          next row never writes a register that is still being read.

Registers: the sums are in groups v0, vL, v2L, ...; the inputs come after
them. A kernel needs (sums + INPUT_REGS[mode]) * LMUL <= 32.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'experiments/pluto_unroll_flow/fpga/layers/conv2_2/nchw'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]


INPUT_REGS = {"loads": 1, "slides": 4}
LEAD = 1  # vfmacc issued on a freshly loaded vector before the slides


def fits(nsums, lmul, mode):
    return (nsums + INPUT_REGS[mode]) * lmul <= 32


def sum_reg(i, lmul):
    return "v%d" % (i * lmul)


def load_sums(e, ind, targets, lmul):
    """targets: C expressions of the output rows, e.g. "O[0][k][oj + 1]"."""
    for i, o in enumerate(targets):
        e(ind, 'asm volatile("vle" SEWS ".v %s, (%%0)" :: "r"(&%s[lbv]));' % (sum_reg(i, lmul), o))


def init_sums(e, ind, inits, lmul):
    """Start sums at the bias, in the registers: inits = [(sum index, bias
    expression)]. One vfmv.v.f per register and no memory access; the bias is
    still the first term of every sum, so the results do not change."""
    for i, b in inits:
        e(ind, 'asm volatile("vfmv.v.f %s, %%0" :: "f"(%s));' % (sum_reg(i, lmul), b))


def store_sums(e, ind, targets, lmul):
    for i, o in enumerate(targets):
        e(ind, 'asm volatile("vse" SEWS ".v %s, (%%0)" :: "r"(&%s[lbv]));' % (sum_reg(i, lmul), o))


def vsetvli(e, ind, lmul):
    e(ind, 'asm volatile("vsetvli %%0, %%1, e" SEWS ", m%d, ta, ma" : "=r"(vl) : "r"(avl));' % lmul)


def emit_rows(e, ind, rows, nsums, lmul, mode):
    """Emit the loads/slides and the vfmacc of a list of rows.

    rows: [(ibase, taps)], in execution order; ibase is the C expression of
    one input row, e.g. "I[0][c][oj + 2]". taps: [(off, macs)]; off is the
    index into that row of the first element of the strip for that tap,
    consecutive taps of a row being one element apart. macs: [(sum index,
    weight expression)], in the order the additions must happen.
    """
    def inp(j):
        return "v%d" % ((nsums + j) * lmul)

    def load(reg, ibase, off):
        e(ind, 'asm volatile("vle" SEWS ".v %s, (%%0)" :: "r"(&%s[%s]));' % (reg, ibase, off))

    def macs(reg, lst):
        for s, w in lst:
            e(ind, 'asm volatile("vfmacc.vf %s, %%0, %s" :: "f"(%s));' % (sum_reg(s, lmul), reg, w))

    if mode == "loads":
        for ibase, taps in rows:
            for off, lst in taps:
                load(inp(0), ibase, off)
                macs(inp(0), lst)
        return

    base = 0
    load(inp(base), rows[0][0], rows[0][1][0][0])
    for i, (ibase, taps) in enumerate(rows):
        others = [j for j in range(4) if j != base]
        first = taps[0][1]
        macs(inp(base), first[:LEAD])
        regs = [base]
        for j in range(1, len(taps)):
            # After the slide the last element of the strip is the one that
            # follows the strip of the tap before.
            e(ind, 'asm volatile("vfslide1down.vf %s, %s, %%0" :: "f"(%s[(%s) + (long)vl]));'
              % (inp(others[j - 1]), inp(regs[-1]), ibase, taps[j - 1][0]))
            regs.append(others[j - 1])
        nxt = others[2]
        if i + 1 < len(rows):
            load(inp(nxt), rows[i + 1][0], rows[i + 1][1][0][0])
        macs(inp(base), first[LEAD:])
        for j in range(1, len(taps)):
            macs(inp(regs[j]), taps[j][1])
        base = nxt
