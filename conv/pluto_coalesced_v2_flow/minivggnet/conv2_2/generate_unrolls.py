#!/usr/bin/env python3
"""Lower rectangular Pluto tiles to RVV register blocks for one MiniVGGNet conv layer.

The layer is the name of the directory that holds this file (conv2_2, conv2_1, conv1_2, conv1_1). The same file is
used in every layer directory; only the dimensions below change.

Every cell is checked before anything is written (2026-12-10 audit):
- schedule.json must hold a non-empty "After tiling" with the statements of the cell, must equal the schedule of
  the cell's pluto.log, and must equal term by term the frozen schedule of the selection
  (../../investigation/selected_schedules.json); tiled.c must be byte-identical to the archived selection.
- the tile bands of init (S1), MAC (S2) and epilogue (S3, fused cell) must have the widths and the active loop order
  that the lowering below supports. fwd/FLAT keeps the original RVV emitters of the pluto_flow; its schedule is
  checked against the tiles those emitters hard-code.
- the lowering is replayed in Python: t tiles of FLAT dInput and p-tile boxes of the dWeights cells must cover each
  Pluto tile exactly, without overlap and without moving outputs to another tile.
A failed check raises ScheduleError (layer, cell, statement, coordinate) before simple.c, rvv/ or measurements.csv
are written.

MAC lowering (RVV_UNROLL_PROMPT.md): divisions, modulo, min/max and constant address parts are computed once per
block, row or tile, outside the innermost reduction loop; every output keeps its terms and its FMA order. Modes with
two operand groups (db, sp, grouped_sp) double-buffer the operand: the first operand is loaded before the loop,
each step loads the next operand into the free group before the FMAs of the current one, and the epilogue consumes
the last operand. A prefetch never leaves the reduction range of the tile, the row (output-stationary NHWC/dW) or
the input channel plane (planar sp), and never the strip. Horizontal reductions load every tap (no vfslide1down
under tu) and reduce with vfredusum.vs after the MAC of the tile.
"""

import argparse
from collections import Counter
import csv
from dataclasses import dataclass
import hashlib
import json
from itertools import product
from math import gcd, prod
from pathlib import Path
import re
import shutil
import sys

ROOT = Path(__file__).resolve().parent
LAYER = ROOT.name
# layer -> (input channels C, output channels K, output height = width H); batch 32, 3x3 taps, stride 1, pad 1
LAYERS = {"conv2_2": (64, 64, 16), "conv2_1": (32, 64, 16), "conv1_2": (32, 32, 32), "conv1_1": (3, 32, 32)}
C, K, H = LAYERS[LAYER]
PAD = H + 2
OLD_FLOW = ROOT.parents[2] / "pluto_flow/minivggnet" / LAYER
REFERENCE = ROOT.parents[1] / "investigation/selected_schedules.json"
SCALAR_CACHE_LIMIT = 8
sys.path.insert(0, str(OLD_FLOW))

from fwd import generate_unrolls as legacy_forward
from fwd.generate_unrolls import Emitter, LMULS, VLENS, clobbers
try:
    from generate_backward_unrolls import prepare_dinput_weights
except ImportError:          # layers without dInput cells (conv1_1)
    prepare_dinput_weights = None
from generate_scheduled_unrolls import ScheduledEmitter
# The pluto_flow modules stay as measured; fwd/FLAT of conv1_1 still uses their block rules unchanged.
from generate_scheduled_unrolls import group_count as legacy_group_count
from generate_scheduled_unrolls import maximal_blocks as legacy_maximal_blocks
from generate_scheduled_unrolls import operand_groups as legacy_operand_groups

# v2 lowering rules (2026-12-14, todo/coalesced_v2):
# 1. fwd / dInput accumulators start from the bias or zero in registers (no separate init pass).
# 3. NHWC taps: "rolled" (r, s loops around the channel MAC, as v1) or "full" (the 9 taps inside the channel MAC);
#    both address the operands from per-row base pointers set once per register block.
# 4. horizontal dWeights may coalesce p with k fastest (k_fast; see investigation/scripts/kfast_dweights.py).
# 6. horizontal dWeights mode grouped_alt: one double-buffered operand chain that alternates a load and a
#    vfslide1down per input row (taps s, s+1 from one load; never two slides in a row).
INIT_IN_REGISTERS = True
HORIZONTAL_MODE = "grouped_alt"
# 7. horizontal dWeights grouped_alt, fewer scalar instructions per strip (2026-12-15): one pointer per gradient row
#    and per input row of the block, set once per image (and advanced per row for NCHW); strips run in a counted loop
#    at VL = reduce_vl (no min / vsetvli per strip) and the pointers advance by vl; the remainder of a row (span not a
#    multiple of uv * reduce_vl) runs once in a tail block. Same strips, banks and order as before, so the result is
#    bit-identical. Variant names end in _lean; the measured grouped_alt sources keep their names.
LEAN_STRIPS = True
LEAN_SUFFIX = "_lean"


def operand_groups(mode, factors):
    if mode == HORIZONTAL_MODE:
        return 2, factors[0]            # double-buffered input rows, uk gradient registers
    return legacy_operand_groups(mode, factors)


def group_count(mode, factors):
    inputs, gradients = operand_groups(mode, factors)
    return prod(factors) + inputs + gradients


def alt_events(factors):
    """Operand events of one grouped_alt bank: uc*ur rows, each a load (+ slide) per pair of taps."""
    _, uc, ur, us, _ = factors
    return uc * ur * ((us + 1) // 2)


def maximal_blocks(path, mode, *, shape, stream_count=None):
    """legacy maximal_blocks (pluto_flow) with the v2 register count; grouped_alt needs two operand events."""
    if mode != HORIZONTAL_MODE:
        return legacy_maximal_blocks(path, mode, shape=shape, stream_count=stream_count)
    axes, (_, span) = shape
    sizes = tuple(axis[2] for axis in axes)
    blocks = {}
    for vlen in VLENS:
        for lmul in LMULS:
            vlmax = vlen * lmul // 32
            if lmul > 1 and span <= vlmax // 2:
                continue
            strips = (span + vlmax - 1) // vlmax
            cap = 32 // lmul
            feasible = set()
            for block in product(*(range(1, min(n, cap - 1) + 1) for n in sizes + (strips,))):
                if group_count(mode, block) > cap or alt_events(block) < 2:
                    continue
                feasible.add(block)
            for block in sorted(feasible):
                if all(block[:i] + (factor + 1,) + block[i + 1:] not in feasible
                       for i, factor in enumerate(block)):
                    blocks.setdefault((lmul, block), []).append(vlen)
    return sorted(blocks.items())


class ScheduleError(ValueError):
    """Incompatible or unsupported Pluto schedule: names layer, cell, statement and schedule coordinate."""

    def __init__(self, cell, statement, coordinate, reason):
        self.cell, self.statement, self.coordinate, self.reason = cell, statement, coordinate, reason
        super().__init__(f"{LAYER} {cell} {statement} coordinate {coordinate}: {reason}")


@dataclass(frozen=True)
class Cell:
    path: str
    domain: tuple
    reduction: int

    @property
    def horizontal(self):
        return self.path.startswith("dWeights_reduction_")

    @property
    def layout(self):
        return self.path.rsplit("/", 1)[-1].rsplit("_", 1)[-1].upper()

    @property
    def operation(self):
        return self.path.split("/")[0]

    @property
    def fused(self):
        return self.operation == "fwd_fused_conv_relu"

    @property
    def forward(self):
        return self.operation.startswith("fwd")

    @property
    def dinput(self):
        return self.operation == "dInput"

    @property
    def planar(self):
        return (self.forward or self.dinput) and self.layout != "NHWC"

    @property
    def dinput_nhwc(self):
        return self.path == "dInput/NHWC"

    @property
    def dweights(self):
        return self.path.startswith("dWeights")

    @property
    def statements(self):
        return ("S1",) if self.horizontal else ("S1", "S2", "S3") if self.fused else ("S1", "S2")

    @property
    def reduction_domain(self):
        if self.dweights and self.layout == "NHWC":
            # The tiled coordinate is z = a*q + w with q = H*n + h: a = H-1 for Pluto's skew of the (nh, w) reduction
            # (conv2_2: 15*q+w), a = H when the scalar coalesces n,h,w into one index (z is that index).
            a = DW_NHWC_STRIDE.get(self.path, H - 1)
            return "z", a * (32 * H - 1) + H
        return "q", self.reduction

    @property
    def output(self):
        return "O" if self.forward else "dI" if self.dinput else "dW"

    @property
    def entry(self):
        if self.fused:
            return "forward_relu"
        return f"{self.operation.split('_')[0]}_{self.layout}"

    @property
    def tiled_entry(self):
        return "forward_relu" if self.path == "fwd/NHWC" else self.entry

    @property
    def modes(self):
        if self.horizontal:
            return (HORIZONTAL_MODE,)
        return ("plain", "sc", "sp") if self.planar else ("plain", "db")

    @property
    def init_in_registers(self):
        """Change 1: fwd and dInput blocks start from bias / zero in registers (the MAC has the whole reduction)."""
        return INIT_IN_REGISTERS and (self.forward or self.dinput) and not self.fused and self.path != "fwd/FLAT"

    @property
    def tap_modes(self):
        """Change 3: NHWC fwd / dInput variants with rolled taps (v1 names) and with the 9 taps in the MAC."""
        return ("rolled", "full") if self.path in ("fwd/NHWC", "dInput/NHWC") else ("rolled",)


# p = 32 batches x output channels (fwd: K, dInput: C); t = PAD * H padded spatial stream
PLANAR_FWD = (("p", 32 * K), ("h", H), ("w", H))
PLANAR_DIN = (("p", 32 * C), ("h", H), ("w", H))
FLAT_FWD = (("p", 32 * K), ("t", PAD * H))
FLAT_DIN = (("p", 32 * C), ("t", PAD * H))
HORIZONTAL = (("k", K), ("c", C), ("r", 3), ("s", 3))
NHWC_OUT = (("p", 32 * H), ("w", H))
CELLS = tuple(cell for cell in (
    Cell("fwd/NCHW", PLANAR_FWD, 9 * C),
    Cell("fwd/FLAT", FLAT_FWD, 9 * C),
    Cell("fwd/NHWC", (*NHWC_OUT, ("k", K)), 9 * C),
    Cell("dInput/NCHW", PLANAR_DIN, 9 * K),
    Cell("dInput/FLAT", FLAT_DIN, 9 * K),
    Cell("dInput/NHWC", (*NHWC_OUT, ("c", C)), 9 * K),
    Cell("dWeights_pluto_order/NCHW", HORIZONTAL, 32 * H * H),
    Cell("dWeights_pluto_order/NHWC", (("p", 9), ("c", C), ("k", K)), 32 * H * H),
    Cell("dWeights_reduction_NCHW", HORIZONTAL, 32 * H * H),
    Cell("dWeights_reduction_flat", HORIZONTAL, 32 * PAD * H),
    Cell("fwd_fused_conv_relu/NHWC", (*NHWC_OUT, ("k", K)), 9 * C),
) if (ROOT / cell.path).is_dir())    # conv1_1 has no dInput cells


DW_NHWC_STRIDE = {}     # dWeights NHWC: cell path -> a in z = a*q + w (set by read_tiles from the schedule)
# dWeights NCHW/FLAT: the coalesced output index p of the scalar. ("k", "c"): p = C*k + c, x = 3*r + s;
# ("k", "c", "r"): p = 3*(C*k + c) + r with s separate (rule's choice when the (k,c),(r,s) tile does not fit in 2 MiB).
P_GROUP = {}
# cell path -> p tile width, when Pluto's p tiles do not hold whole channel groups of one k (C % width != 0 or
# p = (k,c,r)); each p tile is then lowered as a few rectangular boxes over (k, c[, r]).
P_BOXES = {}
# FLAT dInput: cell path -> t tile width when Pluto tiles the vectorized t axis (conv1_2: t/512 of 1088)
T_TILE = {}


def sha256(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def range_boxes(lo, hi, radices):
    """Rectangles that cover [lo, hi) of a mixed-radix number (outer digit unbounded, inner digits `radices`).

    Each box is (starts, extents) with one entry per digit, outer first. The boxes are disjoint and every number
    in [lo, hi) lies in exactly one of them."""
    if hi <= lo:
        return []
    if not radices:
        return [((lo,), (hi - lo,))]
    m = prod(radices)
    first, last = lo // m, (hi - 1) // m
    if first == last:
        return [((first, *st), (1, *ex)) for st, ex in range_boxes(lo - first * m, hi - first * m, radices[1:])]
    out = []
    head_end = (first + 1) * m if lo % m else lo
    tail_start = last * m if hi % m else hi
    out += range_boxes(lo, head_end, radices)
    if tail_start > head_end:
        out.append(((head_end // m, *(0 for _ in radices)), ((tail_start - head_end) // m, *radices)))
    out += range_boxes(tail_start, hi, radices)
    return out


# ---------------------------------------------------------------------------------------------------------------
# Schedule checks
# ---------------------------------------------------------------------------------------------------------------

def parse_pluto_log(log):
    """Same parser as generate_tiled.py."""
    phases = {}
    phase = "affine"
    for line in log.splitlines():
        if line.startswith("[Pluto] After "):
            phase = line.removeprefix("[Pluto] ").removesuffix(":")
        match = re.fullmatch(r"T\((S\d+)\): \((.*)\)", line)
        if match:
            phases.setdefault(phase, {})[match[1]] = match[2].split(", ")
    return phases


def reference_schedule(cell):
    try:
        return json.loads(REFERENCE.read_text())[LAYER][cell.path]
    except (OSError, KeyError) as error:
        raise ScheduleError(cell.path, "-", "-", f"no frozen selection schedule in {REFERENCE.name}") from error


def compare_band(cell, statement, got, expected):
    if got == expected:
        return
    index = next((i for i, (g, e) in enumerate(zip(got, expected)) if g != e), min(len(got), len(expected)))
    if len(got) != len(expected):
        term = got[index] if index < len(got) else "end"
        split = sum("/" in x for x in got), sum("/" in x for x in expected)
        raise ScheduleError(cell.path, statement, f"{index} ({term})",
                            f"incompatible split: {split[0]} tile coordinates and {len(got)} in all, the selection "
                            f"has {split[1]} and {len(expected)} ({expected[index] if index < len(expected) else 'end'})")
    g, e = got[index], expected[index]
    g_axis, e_axis = g.rpartition("/")[0], e.rpartition("/")[0]
    if "/" in g and "/" in e and g_axis == e_axis:
        reason = f"tile width of {e_axis} changed: selection {e}, schedule {g}"
    elif "/" in g and "/" in e and g_axis in [t.rpartition("/")[0] for t in expected if "/" in t]:
        reason = f"active tile loops reordered: the selection has {e} here, the schedule {g}"
    elif "/" in g or "/" in e:
        reason = f"incompatible split: selection {e}, schedule {g}"
    else:
        reason = f"selection {e}, schedule {g}"
    raise ScheduleError(cell.path, statement, f"{index} ({g})", reason)


def load_schedule(cell, directory):
    """schedule.json of the cell, checked against its pluto.log, the frozen selection and the archived tiled.c."""
    path = directory / "schedule.json"
    if not path.exists():
        raise ScheduleError(cell.path, "-", "-", "schedule.json is missing")
    phases = json.loads(path.read_text())
    tiled = phases.get("After tiling") or {}
    if not tiled or not all(tiled.values()):
        raise ScheduleError(cell.path, "After tiling", "-", "empty 'After tiling' schedule")
    if tuple(sorted(tiled)) != cell.statements:
        raise ScheduleError(cell.path, "After tiling", "-",
                            f"statements {sorted(tiled)}, the cell needs {list(cell.statements)}")
    reference = reference_schedule(cell)
    expected = reference["phases"]
    order = ["After tiling", *(p for p in expected if p != "After tiling")]
    for phase in order:
        if phase not in phases:
            raise ScheduleError(cell.path, phase, "-", "phase missing from schedule.json")
        for statement, band in expected[phase].items():
            if statement not in phases[phase]:
                raise ScheduleError(cell.path, f"{phase} {statement}", "-", "statement missing")
            compare_band(cell, f"{phase} {statement}", phases[phase][statement], band)
        if set(phases[phase]) != set(expected[phase]):
            extra = sorted(set(phases[phase]) - set(expected[phase]))
            raise ScheduleError(cell.path, phase, "-", f"statements {extra} are not in the selection")
    if set(phases) != set(expected):
        raise ScheduleError(cell.path, "-", "-", f"phases {sorted(set(phases) - set(expected))} not in the selection")
    log = directory / "pluto.log"
    if log.exists() and parse_pluto_log(log.read_text()) != phases:
        raise ScheduleError(cell.path, "-", "-", "schedule.json differs from the pluto.log of the same run")
    if sha256(directory / "tiled.c") != reference["tiled_sha256"]:
        raise ScheduleError(cell.path, "tiled.c", "-", "tiled.c is not byte-identical to the archived selection")
    return phases


@dataclass(frozen=True)
class Tiles:
    init: tuple
    mac: tuple


def require_full_tile(terms, limits, fail, offset):
    if len(terms) != len(limits):
        fail(offset, f"unexpected reduction band {terms}")
    for j, (term, (coordinate, maximum)) in enumerate(zip(terms, limits)):
        axis, _, width = term.rpartition("/")
        if axis != coordinate:
            fail(offset + j, f"expected the reduction coordinate {coordinate}")
        if not width.isdigit() or int(width) <= maximum:
            fail(offset + j, f"splits {coordinate} across reduction tiles (width {width}, needs > {maximum})")


def decode_dinput_nhwc_tiles(terms, cell, fail):
    if len(terms) == 3:
        return terms
    if len(terms) != 5:
        fail(len(terms) - 1, "unexpected tile band")
    require_full_tile(terms[3:], (("q", 8), (f"({K - 1}q+k)", (K - 1) * 9)), fail, 3)
    return [*terms[:3], f"q/{cell.reduction}"]


def decode_dinput_flat_tiles(terms, cell, fail):
    p, t, *reduction = terms
    if reduction:
        limits = (("k", K - 1), ("(2k+r)", 2 * K), ("(6k+2r+s)", 6 * K))
        require_full_tile(reduction, limits, fail, 2)
        return [p, t, f"q/{cell.reduction}"]
    return terms


def decode_dweights_tiles(terms, cell, fail):
    if cell.layout == "NHWC":
        if len(terms) == 3:
            return terms
        if len(terms) == 4 and DW_NHWC_STRIDE.get(cell.path) == H:
            # n,h,w coalesced into q (0 .. 32*H*H-1): the reduction tile is a plain interval of z = q
            whole = re.fullmatch(r"q/([1-9][0-9]*)", terms[3])
            if not whole:
                fail(3, f"needs a q/<width> reduction tile, got {terms[3]}")
            return [*terms[:3], f"z/{whole[1]}"]
        if len(terms) != 5:
            fail(len(terms) - 1, "unexpected reduction band")
        require_full_tile(terms[3:4], (("q", 32 * H - 1),), fail, 3)
        skew = re.fullmatch(rf"\({H - 1}q\+w\)/([1-9][0-9]*)", terms[4])
        if not skew:
            fail(4, f"needs the skewed {H - 1}*q+w reduction coordinate, got {terms[4]}")
        return [*terms[:3], f"z/{skew[1]}"]

    p, x, *reduction = terms
    p_tile = re.fullmatch(r"p/([1-9][0-9]*)", p)
    x_tile = re.fullmatch(r"x/([1-9][0-9]*)", x)
    s_tile = re.fullmatch(r"s/([1-9][0-9]*)", x)
    group = P_GROUP.get(cell.path, ("k", "c"))
    if not p_tile:
        fail(0, f"needs a p/<width> output tile, got {p}")
    if group == ("c", "k"):
        # v2 change 4: p = K*c + k. A p tile of width K/m holds consecutive k of one input channel c.
        width = int(p_tile[1])
        if K % width or not (x_tile and int(x_tile[1]) >= 9):
            fail(0, f"k-fast p tiles of {width} with {x} need K % width == 0 and whole taps (K = {K})")
        output = [f"k/{width}", "c/1", "r/3", "s/3"]
        if reduction:
            T = PAD * H
            limits = (("n", 31), (f"({T - 1}n+t)", (T - 1) * 32)) if cell.layout == "FLAT" else (
                ("n", 31), (f"({H - 1}n+h)", (H - 1) * 32), (f"({(H - 1) * H}n+{H - 1}h+w)", (H - 1) * H * 32),
            )
            require_full_tile(reduction, limits, fail, 2)
            output.append(f"q/{cell.reduction}")
        return output
    if (group == ("k", "c") and not (x_tile and int(x_tile[1]) >= 9)) or (
            group == ("k", "c", "r") and not (s_tile and int(s_tile[1]) >= 3)):
        fail(1, f"splits the tap group of p = {group} (got {x}); needs whole taps in each tile")
    if group == ("k", "c") and C % int(p_tile[1]) == 0:
        # p = C*k+c. Each p tile belongs to one k. x covers the nine r,s taps.
        output = ["k/1", f"c/{p_tile[1]}", "r/3", "s/3"]
    else:
        # p tiles cross channel groups (or r): lowered as boxes; the k/c/r tile names below are only placeholders
        P_BOXES[cell.path] = int(p_tile[1])
        output = ["k/1", f"c/{C}", "r/3", "s/3"]
    if reduction:
        T = PAD * H
        limits = (("n", 31), (f"({T - 1}n+t)", (T - 1) * 32)) if cell.layout == "FLAT" else (
            ("n", 31), (f"({H - 1}n+h)", (H - 1) * 32), (f"({(H - 1) * H}n+{H - 1}h+w)", (H - 1) * H * 32),
        )
        require_full_tile(reduction, limits, fail, 2)
        output.append(f"q/{cell.reduction}")
    return output


def read_tiles(cell, directory, phases):
    """Tile rectangles of init and MAC from the checked schedule; raises ScheduleError on unsupported bands."""
    for table in (DW_NHWC_STRIDE, P_GROUP, P_BOXES, T_TILE):
        table.pop(cell.path, None)
    schedules = phases["After tiling"]
    if cell.dweights and cell.layout != "NHWC":
        scalar = (directory / "scalar.c").read_text()
        shape = re.search(r"^float dW((?:\[\d+\])+);", scalar, re.M)[1]
        groups = {f"[{K * C}][9]": ("k", "c"), f"[{3 * K * C}][3]": ("k", "c", "r")}
        if shape not in groups:
            raise ScheduleError(cell.path, "scalar.c", "dW", f"unsupported coalesced dW shape {shape}")
        P_GROUP[cell.path] = groups[shape]
        if f"dW[(p % {K}) * {C} + p / {K}][x] +=" in scalar:
            P_GROUP[cell.path] = ("c", "k")       # v2 change 4: same KCRS dW, p = K*c + k
        elif "dW[p][" not in scalar:
            raise ScheduleError(cell.path, "scalar.c", "dW", "unsupported dW access (neither C*k+c nor K*c+k)")
    if cell.dweights and cell.layout == "NHWC":
        skew = [re.fullmatch(r"\((\d+)q\+w\)/[1-9][0-9]*", term) for term in schedules["S2"]]
        skew = [int(m[1]) for m in skew if m]
        if skew:
            DW_NHWC_STRIDE[cell.path] = skew[0]
        elif re.search(rf"for \(int q = 0; q < {32 * H * H}; \+\+q\)", (directory / "scalar.c").read_text()):
            DW_NHWC_STRIDE[cell.path] = H
        else:
            DW_NHWC_STRIDE[cell.path] = H - 1
        if DW_NHWC_STRIDE[cell.path] not in (H - 1, H):
            raise ScheduleError(cell.path, "S2", "-", f"unsupported row skew {DW_NHWC_STRIDE[cell.path]}q+w")
    domain = (*cell.domain, cell.reduction_domain)

    def rectangle(statement, extents):
        schedule = schedules[statement]
        positions = [i for i, axis in enumerate(schedule) if "/" in axis]

        def fail(j, reason):
            index = positions[min(j, len(positions) - 1)] if positions else "-"
            term = schedule[index] if positions else "-"
            raise ScheduleError(cell.path, statement, f"{index} ({term})", reason)

        terms = [schedule[i] for i in positions]
        if not terms:
            fail(0, "no tile loops")
        if cell.dinput_nhwc:
            terms = decode_dinput_nhwc_tiles(terms, cell, fail)
        elif cell.path == "dInput/FLAT":
            terms = decode_dinput_flat_tiles(terms, cell, fail)
        elif cell.dweights:
            terms = decode_dweights_tiles(terms, cell, fail)
        names = [name for name, _ in extents]
        pairs = [re.fullmatch(r"([a-z]+)/([1-9][0-9]*)", axis) for axis in terms]
        for j, match in enumerate(pairs):
            if not match or j >= len(names) or match[1] != names[j]:
                fail(j, f"not the expected rectangular tile over ({', '.join(names)}): {terms}")
        if len(pairs) != len(names):
            fail(len(pairs), f"not the expected rectangular tile over ({', '.join(names)}): {terms}")
        sizes = {match[1]: int(match[2]) for match in pairs}
        return tuple((name, sizes[name], min(extent, sizes[name])) for name, extent in extents)

    def position(statement, axis):
        schedule = schedules[statement]
        index = next((i for i, term in enumerate(schedule) if term.startswith(f"{axis}/")), "-")
        return f"{index} ({schedule[index]})" if index != "-" else "-"

    mac_statement = "S1" if cell.horizontal else "S2"
    mac = rectangle(mac_statement, domain)
    init = () if cell.horizontal else rectangle("S1", cell.domain)
    if cell.planar:
        outputs = C if cell.dinput else K
        width = mac[0][2]
        if width >= cell.domain[0][1] or outputs % width:
            raise ScheduleError(cell.path, mac_statement, position(mac_statement, "p"),
                                f"p tile {width} crosses a batch boundary (p = {outputs}*n + channel)")
    if (cell.forward or cell.dinput) and mac[-1][2] < cell.reduction:
        raise ScheduleError(cell.path, mac_statement, position(mac_statement, "q"),
                            f"reduction tile {mac[-1][2]} splits the {cell.reduction} terms; this lowering needs one "
                            "reduction pass per output tile")
    if not cell.horizontal and any(tile[-1][2] != cell.domain[-1][1] for tile in (init, mac[:-1])):
        axis, extent = cell.domain[-1]
        widths = {init[-1][2], mac[-2][2]}
        if cell.path == "dInput/FLAT" and len(widths) == 1:
            T_TILE[cell.path] = widths.pop()      # same t tiles for zeroing and MAC: strips run inside each tile
        else:
            statement = "S1" if init[-1][2] != extent else "S2"
            raise ScheduleError(cell.path, statement, position(statement, axis),
                                f"splits the vectorized output axis {axis} ({extent}) into tiles {sorted(widths)}")
    if cell.dinput_nhwc:
        final = phases.get("After intra-tile optimize", schedules)
        if final["S2"][-1] != "c":
            raise ScheduleError(cell.path, "After intra-tile optimize S2", f"{len(final['S2']) - 1}",
                                "requires the packed c axis innermost")
    if cell.fused:
        tile_coordinates = [f"{axis}/{size}" for axis, size, _ in init]
        for statement in ("S1", "S2", "S3"):
            if schedules[statement][:len(init)] != tile_coordinates:
                raise ScheduleError(cell.path, statement, "0", "bias, MAC and ReLU must share one tile band "
                                    f"{tile_coordinates}, got {schedules[statement][:len(init)]}")
        if mac[-1][2] != cell.reduction or init != mac[:-1]:
            raise ScheduleError(cell.path, "S2", position("S2", "q"), "requires the full reduction in the fused band")
        tiled = (directory / "tiled.c").read_text()
        if not (re.search(r"(O(?:\[[^\]\n]+\])+)\s*=\s*bias\[[^\]\n]+\];+\s*\n\s*\1\s*\+=", tiled)
                and re.search(r"O(?:\[[^\]\n]+\])+\s*\+=.*;\s*\n\s*R\[", tiled)):
            raise ScheduleError(cell.path, "S3", "-", "requires Pluto's fused start and end of the MAC")
    elif not cell.horizontal and (schedules["S1"][0], schedules["S2"][0]) != ("0", "1"):
        raise ScheduleError(cell.path, "S1", "0", "requires Pluto to schedule init and MAC separately")
    return Tiles(init, mac)


def check_forward_flat(cell, directory, phases):
    """fwd/FLAT keeps the original RVV emitters: check the schedule against the tiles they hard-code."""
    legacy = OLD_FLOW / cell.path
    if (directory / "tiled.c").read_bytes() != (legacy / "tiled.c").read_bytes():
        raise ScheduleError(cell.path, "tiled.c", "-", "the original RVV generator requires the original tiled.c")
    simple = (legacy / "simple.c").read_text()
    init_part, mac_part = simple.split("\n\n    for (int k_tile", 1) if "\n\n    for (int k_tile" in simple else ("", "")
    T = PAD * H
    schedules = phases["After tiling"]
    axes = legacy_forward.AXES["FLAT"]
    vector, span = legacy_forward.VECTOR["FLAT"]
    init_k = re.search(r"for \(int k = (\d+) \* k_tile; k < \1 \* k_tile \+ \1;", init_part)
    mac_k = axes[1][2]

    def tiles(statement):
        schedule = schedules[statement]
        return [(i, term) for i, term in enumerate(schedule) if "/" in term]

    def expect(statement, j, expected, reason):
        found = tiles(statement)
        if j >= len(found):
            raise ScheduleError(cell.path, statement, "-", f"missing tile coordinate {expected}")
        index, term = found[j]
        if term != expected:
            raise ScheduleError(cell.path, statement, f"{index} ({term})", f"{reason}: the RVV emitter needs {expected}")

    if not init_k:
        raise ScheduleError(cell.path, "S1", "-", "legacy simple.c has no k-tiled bias pass")
    t_width = int(re.fullmatch(r"t/(\d+)", tiles("S2")[2][1])[1]) if len(tiles("S2")) > 2 and \
        re.fullmatch(r"t/(\d+)", tiles("S2")[2][1]) else None
    if t_width is None:
        raise ScheduleError(cell.path, "S2", "-", "missing the t tile coordinate")
    if (T > t_width and t_width != span) or (T <= t_width and span != T):
        raise ScheduleError(cell.path, "S2", f"{tiles('S2')[2][0]} ({tiles('S2')[2][1]})",
                            f"tile width of t changed: the RVV emitter runs t strips of {span} (t = {T})")
    if T > t_width and f"min({t_width}, {T} - {t_width} * t_tile)" not in simple:
        raise ScheduleError(cell.path, "S2", f"{tiles('S2')[2][0]}", f"legacy simple.c has no t tiles of {t_width}")
    if (schedules["S1"][0], schedules["S2"][0]) != ("0", "1"):
        raise ScheduleError(cell.path, "S1", "0", "requires Pluto to schedule bias and MAC separately")
    expect("S1", 0, "n/32", "n is not tiled by the RVV emitter")
    expect("S1", 1, f"k/{init_k[1]}", "tile width of the bias pass changed")
    expect("S1", 2, f"t/{t_width}", "bias and MAC must share the t tiles")
    expect("S2", 0, "n/32", "n is not tiled by the RVV emitter")
    expect("S2", 1, f"k/{mac_k}", "tile width of k changed")
    reduction = tiles("S2")[3:]
    widths = {term.rpartition("/")[2] for _, term in reduction}
    if [term.rpartition("/")[0] for _, term in reduction] != ["c", "(2c+r)", "(6c+2r+s)"] or len(widths) != 1:
        index, term = reduction[0] if reduction else ("-", "-")
        raise ScheduleError(cell.path, "S2", f"{index} ({term})", "the RVV emitter needs the c, 2c+r, 6c+2r+s band")
    width = widths.pop()
    if int(width) > 6 * (C - 1) + 6:
        # one tile holds the whole c, 2c+r, 6c+2r+s reduction (conv1_1): the emitter runs one full pass
        if f"for (int c = 0; c < {C}; ++c)" not in mac_part:
            raise ScheduleError(cell.path, "S2", f"{reduction[0][0]} ({reduction[0][1]})",
                                "the reduction fits one tile but the RVV emitter does not run one full pass")
        variables = ()
    else:
        variables = ("t6", "t7")
    for variable in variables:
        if f"{width} * {variable}" not in mac_part:
            raise ScheduleError(cell.path, "S2", f"{reduction[0][0]} ({reduction[0][1]})",
                                f"tile width {width} of the skewed reduction is not the one of the RVV emitter")
    if len(tiles("S1")) != 3 or len(tiles("S2")) != 6:
        raise ScheduleError(cell.path, "S2", "-", "unexpected number of tile loops")


def p_tile_boxes(cell):
    """[(phase, [box, ...]), ...] for every p tile phase; box = ((axis, offset, extent), ...) over the p group,
    with the k offset relative to p_tile / M."""
    width = P_BOXES[cell.path]
    group = P_GROUP[cell.path]
    radices = (C,) if group == ("k", "c") else (C, 3)
    m = prod(radices)
    total = K * m
    if total % width:
        raise ScheduleError(cell.path, "S1" if cell.horizontal else "S2", "p",
                            f"p tiles of {width} do not divide the {total} outputs")
    phases = sorted({(width * j) % m for j in range(m // gcd(m, width))})
    return m, [(phase, [tuple(zip(group, st, ex)) for st, ex in range_boxes(phase, phase + width, radices)])
               for phase in phases]


def check_lowering(cell, tiles):
    """Replay the loops the emitter writes; return a description of what was verified."""
    facts = []
    if cell.path in T_TILE:
        width, span = T_TILE[cell.path], PAD * H
        lowered = [(t, min(width, span - t)) for t in range(0, span, width)]       # t_tile loop, tile_span
        pluto = [(t, min(t + width, span) - t) for t in range(0, span, width)]     # Pluto: t/width tiles of 0..span-1
        if lowered != pluto or sum(n for _, n in lowered) != span:
            raise ScheduleError(cell.path, "S2", "t", f"t tiles {lowered} do not match Pluto's {pluto}")
        if LAYER == "conv1_2" and [n for _, n in lowered] != [512, 512, 64]:
            raise ScheduleError(cell.path, "S2", "t", f"conv1_2 needs t tiles 512, 512, 64, got {lowered}")
        facts.append("t tiles " + ", ".join(f"[{t}, {t + n})" for t, n in lowered))
    if P_GROUP.get(cell.path) == ("c", "k"):
        width = tiles.mac[0][1]
        covered = []
        for c in range(C):
            for k_tile in range(0, K, width):
                tile = [K * c + k for k in range(k_tile, k_tile + width)]
                if tile != list(range(tile[0], tile[0] + width)) or tile[0] % width:
                    raise ScheduleError(cell.path, "S1", "p", f"k-fast tile (c={c}, k_tile={k_tile}) is not a p tile")
                covered += tile
        if covered != list(range(K * C)):
            raise ScheduleError(cell.path, "S1", "p", "k-fast tiles do not cover p in Pluto's order")
        facts.append(f"p = {K}*c + k: {K * C // width} p tiles of {width} = (c, {width} consecutive k), "
                     "c tile loop outermost (Pluto's p order)")
    if cell.path in P_BOXES:
        m, phases = p_tile_boxes(cell)
        width = P_BOXES[cell.path]
        boxes = dict(phases)
        group = P_GROUP[cell.path]
        count = 0
        for p_tile in range(0, K * m, width):
            k_base = p_tile // m
            covered = []
            for box in boxes[p_tile % m]:
                spans = {axis: range(start, start + extent) for axis, start, extent in box}
                for k, c, *r in product(spans["k"], spans["c"], *([spans["r"]] if "r" in spans else [])):
                    k += k_base
                    p = C * k + c if group == ("k", "c") else 3 * (C * k + c) + r[0]
                    covered.append(p)
            if len(covered) != len(set(covered)):
                raise ScheduleError(cell.path, "S2", "p", f"boxes of p tile {p_tile} overlap")
            if sorted(covered) != list(range(p_tile, p_tile + width)):
                stray = sorted(set(covered) - set(range(p_tile, p_tile + width)))
                raise ScheduleError(cell.path, "S2", "p", f"boxes of p tile {p_tile} cover {len(covered)} outputs"
                                    f" of {width}; outputs of other tiles: {stray[:4]}")
            count += 1
        facts.append(f"{count} p tiles of {width} over p = {group}: {len(phases)} phases, boxes cover each tile "
                     "exactly once, no output leaves its tile")
    return facts


def read_prefix(cell, directory):
    source = (directory / "tiled.c").read_text()
    if cell.dinput_nhwc and not re.search(r"dI.*\+=.*W_RSKC\[", source):
        raise ScheduleError(cell.path, "tiled.c", "-", "needs packed RSKC weights in Pluto's tiled.c")
    start = source.index(f"void {cell.tiled_entry}(void)\n{{")
    declarations = source[:start] + f"void {cell.entry}(void)"
    if cell.dinput and cell.planar:
        declarations = prepare_dinput_weights(declarations, cell.layout)
    return declarations.replace("#include <math.h>", "#include <stddef.h>\n#include <math.h>", 1)


def geometry(cell, tiles):
    if cell.path in P_BOXES:
        _, phases = p_tile_boxes(cell)
        widths = {axis: max(ex for _, boxes in phases for box in boxes for a, _, ex in box if a == axis)
                  for axis in P_GROUP[cell.path]}
        widths.update(r=widths.get("r", 3), s=3)
        names = ("k", "c", "r", "s") if cell.horizontal else ("k", "c", "r")
        vector, span = (("t", PAD * H) if cell.layout == "FLAT" else ("w", H)) if cell.horizontal else ("s", 3)
        if cell.horizontal:
            span = min(span, tiles.mac[-1][2])
        return tuple((name, f"{name}_tile", widths[name]) for name in names), (vector, span)
    if cell.horizontal:
        vector, span = ("t", PAD * H) if cell.layout == "FLAT" else ("w", H)
        span = min(span, tiles.mac[-1][2])
        axes = tiles.mac[:-1]
    else:
        vector, span = cell.domain[-1]
        axes = tiles.mac[:-2]
    return tuple((name, f"{name}_tile", width) for name, _, width in axes), (vector, span)


# ---------------------------------------------------------------------------------------------------------------
# RVV emitter
# ---------------------------------------------------------------------------------------------------------------

class CoalescedEmitter(Emitter):
    def __init__(self, cell, tiles, prefix, mode, lmul, factors, taps="rolled"):
        self.cell = cell
        self.taps = taps
        self.tiles = tiles
        self.path = cell.path
        self.layout = cell.layout
        self.mode = mode
        self.lmul = lmul
        self.factors = factors
        self.strips = factors[-1]
        self.horizontal = cell.horizontal
        self.groups = operand_groups(mode, factors)[0]      # operand groups: 2 = double buffered
        self.axes, (self.vector, self.span) = geometry(cell, tiles)
        if group_count(mode, factors) * lmul > 32:
            raise ValueError(f"{cell.path} {mode} {factors}: more than 32 vector registers")
        if not cell.horizontal and cell.layout == "NHWC":
            # the vector axis is the contiguous channel axis of one (p, w) or (tap, c) point: k, c (x = C*w + c) or k
            channels = C if cell.dinput_nhwc else K
            if self.span != channels:
                raise ValueError(f"{cell.path}: strips must stay inside the {channels} channels of one point")
        self.lines = [
            "/* Generated by generate_unrolls.py from the Pluto tile schedule.",
            f" * Schedule={mode}, LMUL={lmul}, factors={factors}" + (", taps=full (9 taps in the MAC)" if taps == "full" else "") + ".",
            f" * Peak physical vector registers={group_count(mode, factors) * lmul}.",
            " */",
            prefix,
            "{",
        ]

    # -- vector configuration ------------------------------------------------------------------------------

    @property
    def vtype(self):
        tail = "tu" if self.horizontal else "ta"
        return f"e32, m{self.lmul}, {tail}, ma"

    @property
    def lean(self):
        return LEAN_STRIPS and self.horizontal and self.mode == HORIZONTAL_MODE

    @property
    def uniform_vl(self):
        # A power-of-two AVL and VLMAX give a stable min(AVL, VLMAX) for every strip.
        return not self.horizontal and self.path not in T_TILE and (self.span & (self.span - 1)) == 0

    def select_vl(self, level, span):
        if self.uniform_vl:
            return
        self.emit(level, f"if (active_vl != {span}) {{")
        self.set_vl(level + 1, span)
        self.emit(level + 1, f"active_vl = {span};")
        self.emit(level, "}")

    def slide(self, level, dest, src, tail):
        self.emit(level, f'asm volatile("vfslide1down.vf v{dest}, v{src}, %0"')
        self.emit(level, f'             :: "f"({tail}) : {clobbers(dest, self.lmul)});')

    def vfmacc_vv(self, level, acc, operand, gradient):
        self.emit(level, f'asm volatile("vfmacc.vv v{acc}, v{operand}, v{gradient}" ::: {clobbers(acc, self.lmul)});')

    @property
    def output_span(self):
        return "tile_span" if self.path in T_TILE else str(self.span)

    @property
    def strip_base(self):
        return "(size_t)t_tile + " if self.path in T_TILE else ""

    def output(self, point, strip):
        coordinates = self.coordinates(point)
        if not self.horizontal:
            coordinates += (self.strip_origin(strip),)
        return self.output_address(coordinates)

    def output_address(self, coordinates):
        if self.cell.dweights and self.layout != "NHWC":
            k, c, r, s = coordinates
            if P_GROUP.get(self.path) == ("k", "c", "r"):
                return f"dW[3 * ({C} * ({k}) + {c}) + {r}][{s}]"
            return f"dW[{C} * ({k}) + {c}][3 * ({r}) + {s}]"
        return self.cell.output + "".join(f"[{i}]" for i in coordinates)

    # -- operand streams -----------------------------------------------------------------------------------
    # An event is (address of one vector operand, steps); a step is ("fma", accumulator, scalar operand),
    # ("slide", next element) or ("vv", accumulator, gradient register). Steps run in order on the loaded operand.

    def term_names(self, level, events, prefix="scalar_"):
        """Name the scalar operands that one term reuses (bounded set)."""
        counts = Counter(step[2] for _, steps in events for step in steps if step[0] == "fma")
        names = {}
        for expr, count in counts.items():
            if count > 1 and len(names) < SCALAR_CACHE_LIMIT:
                names[expr] = f"{prefix}{len(names)}"
                self.emit(level, f"const float {names[expr]} = {expr};")
        return names

    def consume(self, level, reg, steps, names):
        for kind, *arguments in steps:
            if kind == "fma":
                acc, scalar = arguments
                self.fma(level, acc, names.get(scalar, scalar), reg)
            elif kind == "slide":
                self.slide(level, reg, reg, arguments[0])
            else:
                acc, gradient = arguments
                self.vfmacc_vv(level, acc, reg, gradient)

    def chain(self, level, terms, groups, after=None):
        """Emit terms (lists of events) in order. groups[0] already holds the first operand. Every step loads the
        next operand into the other group before it uses the current one; `after` is the first operand of the next
        loop iteration (None: the last operand is consumed without a prefetch)."""
        flat = [(t, event) for t, events in enumerate(terms) for event in events]
        names = {}
        for j, (t, (_, steps)) in enumerate(flat):
            if j == 0 or flat[j - 1][0] != t:
                names = self.term_names(level, terms[t], f"scalar_{t}_")
            following = flat[j + 1][1][0] if j + 1 < len(flat) else after
            if following is not None:
                if len(groups) < 2:
                    raise AssertionError("prefetch with a single operand group")
                self.load(level, groups[(j + 1) % 2], following)
            self.consume(level, groups[j % 2], steps, names)
        if len(flat) % 2 and after is not None:
            raise AssertionError("an odd chain must not continue into the next iteration")

    @staticmethod
    def shifted(var, offset):
        return f"{var} + {offset}" if offset else var

    def operand_loop(self, level, var, start, end, events, scratch):
        """Reduction over var in [start, end) (never empty). events(term) lists the operands of one term."""
        if self.groups == 1:
            self.emit(level, f"for (int {var} = {start}; {var} < {end}; ++{var}) {{")
            current = events(var)
            names = self.term_names(level + 1, current)
            for address, steps in current:
                self.load(level + 1, scratch, address)
                self.consume(level + 1, scratch, steps, names)
            self.emit(level, "}")
            return
        groups = (scratch, scratch + self.lmul)
        step = 1 if len(events(var)) % 2 == 0 else 2     # an even number of operands per loop step
        self.emit(level, "{")
        self.emit(level + 1, f"int {var} = {start};")
        self.load(level + 1, groups[0], events(var)[0][0])
        self.emit(level + 1, f"for (; {var} + {step} < {end}; {var} += {step}) {{")
        self.chain(level + 2, [events(self.shifted(var, i)) for i in range(step)], groups,
                   after=events(self.shifted(var, step))[0][0])
        self.emit(level + 1, "}")
        if step == 1:
            self.chain(level + 1, [events(var)], groups)
        else:
            self.emit(level + 1, f"if ({var} + 1 < {end}) {{")
            self.chain(level + 2, [events(var), events(f"{var} + 1")], groups)
            self.emit(level + 1, "} else {")
            self.chain(level + 2, [events(var)], groups)
            self.emit(level + 1, "}")
        self.emit(level, "}")

    # -- per-block setup and MAC ---------------------------------------------------------------------------

    def point_setup(self, level, points):
        """Decode the coalesced coordinates of each output point once per register block."""
        for slot, point in enumerate(points):
            first = self.coordinates(point)[0]
            if self.cell.planar:
                outputs = C if self.cell.dinput else K
                self.emit(level, f"const int o_{slot} = ({first}) % {outputs};")
            elif self.cell.forward or self.cell.dinput_nhwc:          # p = H*n + h
                self.emit(level, f"const int n_{slot} = ({first}) / {H};")
                self.emit(level, f"const int h_{slot} = ({first}) % {H};")
            elif self.cell.dweights and self.layout == "NHWC":        # p = 3*r + s
                self.emit(level, f"const int r_{slot} = ({first}) / 3;")
                self.emit(level, f"const int s_{slot} = ({first}) % 3;")
        if self.layout == "NHWC" and (self.cell.forward or self.cell.dinput_nhwc):
            # v2: one base pointer per row of the block (&I[n][h][w][0]); taps and w offsets are constants
            source = "dO" if self.cell.dinput_nhwc else "I"
            for name, slots in self.nhwc_rows(points).values():
                slot = slots[0][0]
                w = self.coordinates((points[slot][0], 0))[1]
                self.emit(level, f"const float *{name} = &{source}[n_{slot}][h_{slot}][{w}][0];")

    def strip_loop(self, level, shape):
        points = list(product(*(range(n) for n in shape)))
        self.point_setup(level, points)
        if self.horizontal:
            (self.lean_strips if self.lean else self.reduction_strips)(level, points)
        else:
            self.output_strips(level, points)

    def output_strips(self, level, points):
        span, base = self.output_span, self.strip_base
        self.emit(level, f"size_t avl = {span};")
        self.emit(level, "const size_t vl = full_vl;")
        self.emit(level, f"while (avl >= {self.strips} * vl) {{")
        self.emit(level + 1, f"const size_t {self.vector} = {base}{span} - avl;")
        self.output_group(level + 1, points, self.strips)
        self.emit(level + 1, f"avl -= {self.strips} * vl;")
        self.emit(level, "}")
        # Full strips left after the main block (powers of two bound the cleanup code), then one partial strip.
        for count in (1 << bit for bit in reversed(range((self.strips - 1).bit_length()))):
            self.emit(level, f"if (avl >= {count} * vl) {{")
            self.emit(level + 1, f"const size_t {self.vector} = {base}{span} - avl;")
            self.output_group(level + 1, points, count)
            self.emit(level + 1, f"avl -= {count} * vl;")
            self.emit(level, "}")
        if not self.uniform_vl:
            self.emit(level, "if (avl > 0) {")
            self.emit(level + 1, "const size_t vl = avl;")
            self.emit(level + 1, f"const size_t {self.vector} = {base}{span} - avl;")
            self.output_group(level + 1, points, 1)
            self.emit(level, "}")

    def output_group(self, level, points, length):
        strips = range(length)
        scratch = length * len(points) * self.lmul
        self.select_vl(level, "vl")
        if self.cell.fused:
            for strip in strips:
                for slot in range(len(points)):
                    self.load(level, self.accumulator(slot, strip, points), f"bias[{self.strip_origin(strip)}]")
        elif self.cell.init_in_registers:
            self.start_accumulators(level, points, strips)
        else:
            self.transfer(level, points, strips, self.load)
        if self.cell.planar:
            self.planar_mac(level, points, strips, scratch)
        elif self.cell.dinput_nhwc:
            self.nhwc_mac(level, points, strips, scratch, "W_RSKC", K, "k")
        elif self.cell.dweights and self.layout == "NHWC":
            self.dweights_nhwc_mac(level, points, strips, scratch)
        elif self.cell.dweights:
            self.dweights_nchw_mac(level, points, strips, scratch)
        else:
            self.nhwc_mac(level, points, strips, scratch, "W", C, "c")
        self.transfer(level, points, strips, self.store)
        if self.cell.fused:
            for strip in strips:
                for slot, point in enumerate(points):
                    acc = self.accumulator(slot, strip, points)
                    self.emit(level, f'asm volatile("vfmax.vf v{acc}, v{acc}, %0"'
                                     f' :: "f"(0.0f) : {clobbers(acc, self.lmul)});')
                    self.store(level, acc, "R" + self.output(point, strip)[1:])

    def start_accumulators(self, level, points, strips):
        """Change 1: the block starts from the bias (fwd) or zero (dInput) in registers; the one reduction pass of
        the tile follows, so the separate init pass of v1 (store, then reload in the MAC) is gone."""
        for strip in strips:
            first = self.accumulator(0, strip, points)
            for slot in range(len(points)):
                acc = self.accumulator(slot, strip, points)
                if self.cell.dinput:
                    self.emit(level, f'asm volatile("vmv.v.i v{acc}, 0" ::: {clobbers(acc, self.lmul)});')
                elif self.cell.planar:
                    self.emit(level, f'asm volatile("vfmv.v.f v{acc}, %0" :: "f"(bias[o_{slot}]) : {clobbers(acc, self.lmul)});')
                elif slot == 0:
                    self.load(level, acc, f"bias[{self.strip_origin(strip)}]")
                else:
                    self.emit(level, f'asm volatile("vmv.v.v v{acc}, v{first}" ::: {clobbers(acc, self.lmul)});')

    def nhwc_rows(self, points):
        """Rows of an NHWC block: p offset -> (row pointer name, slots [(slot, w offset)]). The pointers are set
        once per block in point_setup."""
        rows = {}
        for slot, (p_offset, w_offset) in enumerate(points):
            rows.setdefault(p_offset, (f"row_{p_offset}", []))[1].append((slot, w_offset))
        return rows

    def nhwc_mac(self, level, points, strips, scratch, weights, channels, var):
        """fwd NHWC (q = r, s, c) and dInput NHWC (q = r, s, k): operands row[(PAD*r + s + w offset)*channels + var]
        from the row pointers of the block. rolled: r, s loops around the channel MAC (one tap offset per tap);
        full: the 9 taps inside the channel MAC with constant offsets."""
        rows = self.nhwc_rows(points)
        if self.taps == "full":
            def events(v):
                out = []
                for r in range(3):
                    for s in range(3):
                        for strip in strips:
                            out.append((f"{weights}[{r}][{s}][{v}][{self.strip_origin(strip)}]",
                                        [("fma", self.accumulator(slot, strip, points),
                                          f"{name}[{(PAD * r + s + w) * channels} + {v}]")
                                         for name, slots in rows.values() for slot, w in slots]))
                return out

            self.operand_loop(level, var, "0", str(channels), events, scratch)
            return
        self.emit(level, "for (int r = 0; r < 3; ++r) {")
        self.emit(level + 1, "for (int s = 0; s < 3; ++s) {")
        self.emit(level + 2, f"const int tap = ({PAD} * r + s) * {channels};")

        def events(v):
            return [(f"{weights}[r][s][{v}][{self.strip_origin(strip)}]",
                     [("fma", self.accumulator(slot, strip, points),
                       f"{name}[tap + {w * channels + 0} + {v}]" if w else f"{name}[tap + {v}]")
                      for name, slots in rows.values() for slot, w in slots]) for strip in strips]

        self.operand_loop(level + 2, var, "0", str(channels), events, scratch)
        self.emit(level + 1, "}")
        self.emit(level, "}")

    def dweights_nhwc_mac(self, level, points, strips, scratch):
        # rows q = H*n + h of the reduction tile; (n, h) advance with q, w_first/w_end are set at the row entry
        a = DW_NHWC_STRIDE.get(self.path, H - 1)
        self.emit(level, "int n = n_first;")
        self.emit(level, "int h = h_first;")
        self.emit(level, "for (int q = q_first; q < q_end; ++q) {")
        self.emit(level + 1, f"const int w_first = max(0, z0 - {a} * q);")
        self.emit(level + 1, f"const int w_end = min({H}, z_end - {a} * q);")
        self.emit(level + 1, f"const float (*gradient)[{K}] = dO[n][h];")
        for slot in range(len(points)):
            self.emit(level + 1, f"const float (*input_{slot})[{C}] = I[n][h + r_{slot}] + s_{slot};")

        def events(w):
            return [(f"gradient[{w}][{self.strip_origin(strip)}]",
                     [("fma", self.accumulator(slot, strip, points), f"input_{slot}[{w}][{self.coordinates(point)[1]}]")
                      for slot, point in enumerate(points)]) for strip in strips]

        # q_first..q_end only holds rows that meet [z0, z_end), so w_first < w_end
        self.operand_loop(level + 1, "w", "w_first", "w_end", events, scratch)
        self.emit(level + 1, f"if (++h == {H}) {{")
        self.emit(level + 2, "h = 0;")
        self.emit(level + 2, "++n;")
        self.emit(level + 1, "}")
        self.emit(level, "}")

    def dweights_nchw_mac(self, level, points, strips, scratch):
        # Pluto-order dWeights NCHW: vector axis s (3 lanes), reduction n, h, w; w is the MAC
        rows, gradients = {}, {}
        for slot, point in enumerate(points):
            k, c, r = self.coordinates(point)
            rows.setdefault((c, r), f"input_{len(rows)}")
            gradients.setdefault(k, f"gradient_{len(gradients)}")
        self.emit(level, "for (int n = 0; n < 32; ++n) {")
        self.emit(level + 1, f"for (int h = 0; h < {H}; ++h) {{")
        for (c, r), name in rows.items():
            self.emit(level + 2, f"const float *{name} = I[n][{c}][h + {r}];")
        for k, name in gradients.items():
            self.emit(level + 2, f"const float *{name} = dO[n][{k}][h];")

        def events(w):
            streams = {}
            for strip in strips:
                for slot, point in enumerate(points):
                    k, c, r = self.coordinates(point)
                    address = f"{rows[c, r]}[{w} + {self.strip_origin(strip)}]"
                    streams.setdefault(address, []).append(
                        ("fma", self.accumulator(slot, strip, points), f"{gradients[k]}[{w}]"))
            return list(streams.items())

        self.operand_loop(level + 2, "w", "0", str(H), events, scratch)
        self.emit(level + 1, "}")
        self.emit(level, "}")

    def planar_rows(self, points, strips, r):
        """Input rows of one (channel, r) step: [((row, start), [(acc, weight with {tap})]), ...]."""
        streams = {}
        for strip in strips:
            origin = self.strip_origin(strip)
            for slot, point in enumerate(points):
                _, *height = self.coordinates(point)
                source = "dO" if self.cell.dinput else "I"
                if self.cell.dinput:
                    weight = f"W_KRSC[channel][{r}][{{tap}}][o_{slot}]"
                else:
                    weight = f"W[o_{slot}][channel][{r}][{{tap}}]"
                if height:
                    row, start = f"{source}[batch][channel][{height[0]} + {r}]", origin
                else:
                    row, start = f"{source}[batch][channel]", f"{origin} + {PAD} * {r}"
                streams.setdefault((row, start), []).append((self.accumulator(slot, strip, points), weight))
        return list(streams.items())

    def planar_events(self, points, strips, r):
        """One event per input row: load tap 0, then slide to taps 1 and 2 (sc, sp)."""
        events = []
        for (row, start), items in self.planar_rows(points, strips, r):
            steps = [("fma", acc, weight.format(tap=0)) for acc, weight in items]
            for tap in (1, 2):
                steps.append(("slide", f"{row}[{start} + {tap} + vl - 1]"))
                steps += [("fma", acc, weight.format(tap=tap)) for acc, weight in items]
            events.append((f"{row}[{start}]", steps))
        return events

    def planar_mac(self, level, points, strips, scratch):
        # q = (channel, r, s) over the whole reduction (checked): channel and r loops, s taps in registers
        reduction = K if self.cell.dinput else C
        self.emit(level, f"for (int channel = 0; channel < {reduction}; ++channel) {{")
        if self.mode == "sp":
            # double buffering inside one input channel plane: rows of r = 0, 1, 2 in a chain
            terms = [self.planar_events(points, strips, r) for r in range(3)]
            self.load(level + 1, scratch, terms[0][0][0])
            self.chain(level + 1, terms, (scratch, scratch + self.lmul))
        else:
            self.emit(level + 1, "for (int r = 0; r < 3; ++r) {")
            if self.mode == "plain":
                self.emit(level + 2, "for (int s = 0; s < 3; ++s) {")
                for (row, start), items in self.planar_rows(points, strips, "r"):
                    self.load(level + 3, scratch, f"{row}[{start} + s]")
                    for acc, weight in items:
                        self.fma(level + 3, acc, weight.format(tap="s"), scratch)
                self.emit(level + 2, "}")
            else:
                events = self.planar_events(points, strips, "r")
                names = self.term_names(level + 2, events)
                for address, steps in events:
                    self.load(level + 2, scratch, address)
                    self.consume(level + 2, scratch, steps, names)
            self.emit(level + 1, "}")
        self.emit(level, "}")

    # -- horizontal dWeights ------------------------------------------------------------------------------

    def reduction_events(self, points):
        gradients, rows = {}, {}
        for slot, point in enumerate(points):
            k, c, r, s = self.coordinates(point)
            if self.layout == "FLAT":
                grad, row, offset = f"dO[n][{k}][t]", f"I[n][{c}]", f"t + {PAD} * ({r})"
            else:
                grad, row, offset = f"dO[n][{k}][h][w]", f"I[n][{c}][h + {r}]", "w"
            g = gradients.setdefault(grad, len(gradients))
            rows.setdefault((row, offset), {}).setdefault(s, []).append((slot, g))
        return gradients, list(rows.items())

    def horizontal_segment(self, level, points, bank):
        gradients, rows = self.reduction_events(points)
        first_grad = len(points) * self.strips * self.lmul
        first_input = first_grad + len(gradients) * self.lmul
        if first_input + self.groups * self.lmul > 32:
            raise AssertionError(f"{self.path}: horizontal block needs more than 32 vector registers")
        for address, slot in gradients.items():
            self.load(level, first_grad + slot * self.lmul, address)

        def products(items):
            return [("vv", self.accumulator(slot, bank, points), first_grad + grad * self.lmul) for slot, grad in items]

        if self.mode == HORIZONTAL_MODE:
            # v2 change 6: per input row, taps (s, s+1) come from one load and one vfslide1down, the next tap
            # from a new load: load -> slide -> load -> ... The two operand groups double-buffer the loads, so a
            # slide never follows a slide and the next row is loaded while the current one is consumed.
            events = []
            for (row, offset), taps in rows:
                keys = list(taps)                       # s, s + 1, s + 2: consecutive taps of the block
                offsets = [int(m[1] or 0) for m in (re.fullmatch(r"[a-z_0-9]+?(?: \+ (\d+))?", key) for key in keys)]
                if offsets != list(range(offsets[0], offsets[0] + len(offsets))):
                    raise AssertionError(f"{self.path}: taps {keys} of {row} are not consecutive")
                for i in range(0, len(keys), 2):
                    steps = products(taps[keys[i]])
                    if i + 1 < len(keys):
                        steps.append(("slide", f"{row}[{offset} + {keys[i + 1]} + vl - 1]"))
                        steps += products(taps[keys[i + 1]])
                    events.append((f"{row}[{offset} + {keys[i]}]", steps))
        else:
            # every tap is a unit-stride load of the same row (no vfslide1down under tu)
            events = [(f"{row}[{offset} + {tap}]", products(items))
                      for (row, offset), taps in rows for tap, items in taps.items()]
        if self.groups == 2 and len(events) > 1:
            groups = (first_input, first_input + self.lmul)
            self.load(level, groups[0], events[0][0])
            self.chain(level, [events], groups)
        else:
            for address, steps in events:
                self.load(level, first_input, address)
                self.consume(level, first_input, steps, {})

    def reduction_strips(self, level, points):
        count = len(points) * self.strips
        self.select_vl(level, "reduce_vl")
        for slot in range(count):
            acc = slot * self.lmul
            self.emit(level, f'asm volatile("vmv.v.i v{acc}, 0" ::: {clobbers(acc, self.lmul)});')
        self.emit(level, "for (int n = 0; n < 32; ++n) {")
        if self.layout == "NCHW":
            self.emit(level + 1, f"for (int h = 0; h < {H}; ++h) {{")
            level += 1
        self.emit(level + 1, f"int {self.vector} = 0;")
        self.emit(level + 1, f"size_t avl = {self.span};")
        self.emit(level + 1, "while (avl > 0) {")
        for bank in range(self.strips):
            self.emit(level + 2, "{" if bank == 0 else "if (avl > 0) {")
            self.emit(level + 3, "const size_t vl = min(reduce_vl, avl);")
            self.select_vl(level + 3, "vl")
            self.horizontal_segment(level + 3, points, bank)
            self.emit(level + 3, f"{self.vector} += (int)vl;")
            self.emit(level + 3, "avl -= vl;")
            self.emit(level + 2, "}")
        self.emit(level + 1, "}")
        self.emit(level, "}")
        if self.layout == "NCHW":
            level -= 1
            self.emit(level, "}")
        self.reduction_epilogue(level, points)

    def reduction_epilogue(self, level, points):
        count = len(points) * self.strips
        # Epilogue of the tile: one vfredusum.vs per bank. Seed and destination are LMUL-aligned groups after the
        # accumulators (their single registers are the first of each group) and never overlap an accumulator.
        self.select_vl(level, "reduce_vl")
        seed, dest = count * self.lmul, (count + 1) * self.lmul
        if dest >= 32 or seed % self.lmul or dest % self.lmul:
            raise AssertionError(f"{self.path}: reduction registers v{seed}, v{dest} out of range")
        self.emit(level, f'asm volatile("vmv.s.x v{seed}, zero" ::: "v{seed}");')
        for slot, point in enumerate(points):
            self.emit(level, "{")
            self.emit(level + 1, "float sum, partial;")
            for bank in range(self.strips):
                acc = self.accumulator(slot, bank, points)
                self.emit(level + 1, f'asm volatile("vfredusum.vs v{dest}, v{acc}, v{seed}\\n\\t"')
                self.emit(level + 1, f'             "vfmv.f.s %0, v{dest}" : "=f"(partial) :: "v{dest}");')
                self.emit(level + 1, "sum += partial;" if bank else "sum = partial;")
            self.emit(level + 1, f"{self.output(point, 0)} += sum;")
            self.emit(level, "}")


    # -- change 7: lean strip loop of the horizontal dWeights (grouped_alt) ------------------------------------

    def lean_operands(self, points):
        """One pointer per gradient row (g<j>, dO of one k) and per input row (x<i>, I of one (c, r)), at the start of
        the image (FLAT) or of row h = 0 (NCHW); taps s + o of a row are x<i>[o]."""
        gradients, rows, declarations = {}, {}, []
        start = "[0]" if self.layout == "FLAT" else "[0][0]"
        for slot, point in enumerate(points):
            k, c, r, s = self.coordinates(point)
            if k not in gradients:
                gradients[k] = len(gradients)
                declarations.append(f"const float *g{gradients[k]} = &dO[n][{k}]{start};")
            match = re.fullmatch(r"([a-z_0-9]+?)(?: \+ (\d+))?", s)
            if match is None:
                raise AssertionError(f"{self.path}: tap {s} is not var + constant")
            base, offset = match[1], int(match[2] or 0)
            if (c, r, base) not in rows:
                i = len(rows)
                rows[c, r, base] = (i, {})
                address = f"I[n][{c}][{PAD} * ({r}) + {base}]" if self.layout == "FLAT" else f"I[n][{c}][{r}][{base}]"
                declarations.append(f"const float *x{i} = &{address};")
            rows[c, r, base][1].setdefault(offset, []).append((slot, gradients[k]))
        return len(gradients), [taps for _, taps in rows.values()], declarations

    def lean_segment(self, level, points, bank, gradients, rows):
        first_grad = len(points) * self.strips * self.lmul
        first_input = first_grad + gradients * self.lmul
        if first_input + self.groups * self.lmul > 32:
            raise AssertionError(f"{self.path}: horizontal block needs more than 32 vector registers")
        for j in range(gradients):
            self.load(level, first_grad + j * self.lmul, f"g{j}[0]")

        def products(items):
            return [("vv", self.accumulator(slot, bank, points), first_grad + grad * self.lmul) for slot, grad in items]

        events = []
        for i, taps in enumerate(rows):
            offsets = sorted(taps)
            if offsets != list(range(offsets[0], offsets[0] + len(offsets))):
                raise AssertionError(f"{self.path}: taps {offsets} of row x{i} are not consecutive")
            for a in range(0, len(offsets), 2):          # load -> slide -> load ... (change 6)
                steps = products(taps[offsets[a]])
                if a + 1 < len(offsets):
                    steps.append(("slide", f"x{i}[{offsets[a + 1]} + vl - 1]"))
                    steps += products(taps[offsets[a + 1]])
                events.append((f"x{i}[{offsets[a]}]", steps))
        if self.groups == 2 and len(events) > 1:
            groups = (first_input, first_input + self.lmul)
            self.load(level, groups[0], events[0][0])
            self.chain(level, [events], groups)
        else:
            for address, steps in events:
                self.load(level, first_input, address)
                self.consume(level, first_input, steps, {})

    def lean_strips(self, level, points):
        count = len(points) * self.strips
        self.select_vl(level, "reduce_vl")
        for slot in range(count):
            acc = slot * self.lmul
            self.emit(level, f'asm volatile("vmv.v.i v{acc}, 0" ::: {clobbers(acc, self.lmul)});')
        gradients, rows, declarations = self.lean_operands(points)
        pointers = [f"g{j}" for j in range(gradients)], [f"x{i}" for i in range(len(rows))]
        advance = " ".join(f"{name} += vl;" for name in pointers[0] + pointers[1])
        if self.layout == "NCHW" and self.strips == 1:
            # One strip per row whenever reduce_vl covers the row (every VLEN >= the row): the h loop is the strip
            # loop, vl is the constant row length and the pointers step one row (dO: H, padded I: PAD).
            self.emit(level, f"if (reduce_vl == {self.span}u) {{")
            self.emit(level + 1, "for (int n = 0; n < 32; ++n) {")
            for line in declarations:
                self.emit(level + 2, line)
            self.emit(level + 2, f"for (int h = 0; h < {H}; ++h) {{")
            self.emit(level + 3, f"const size_t vl = {self.span}u;")
            self.lean_segment(level + 3, points, 0, gradients, rows)
            self.emit(level + 3, " ".join([f"{name} += {H};" for name in pointers[0]] +
                                          [f"{name} += {PAD};" for name in pointers[1]]))
            self.emit(level + 2, "}")
            self.emit(level + 1, "}")
            self.emit(level, "} else {")
            level += 1
        self.emit(level, "for (int n = 0; n < 32; ++n) {")
        for line in declarations:
            self.emit(level + 1, line)
        inner = level + 1
        if self.layout == "NCHW":
            if self.span != H:
                raise AssertionError(f"{self.path}: NCHW strips must cover one row of {H}")
            self.emit(inner, f"for (int h = 0; h < {H}; ++h) {{")
            inner += 1
        self.emit(inner, "for (size_t it = body_iters; it != 0; --it) {")
        for bank in range(self.strips):
            self.emit(inner + 1, "{")
            self.emit(inner + 2, "const size_t vl = reduce_vl;")
            self.lean_segment(inner + 2, points, bank, gradients, rows)
            self.emit(inner + 2, advance)
            self.emit(inner + 1, "}")
        self.emit(inner, "}")
        self.emit(inner, "if (strip_rest) {")
        self.emit(inner + 1, "size_t avl = strip_rest;")
        for bank in range(self.strips):
            self.emit(inner + 1, "{" if bank == 0 else "if (avl > 0) {")
            self.emit(inner + 2, "const size_t vl = min(reduce_vl, avl);")
            self.select_vl(inner + 2, "vl")
            self.lean_segment(inner + 2, points, bank, gradients, rows)
            self.emit(inner + 2, advance)
            self.emit(inner + 2, "avl -= vl;")
            self.emit(inner + 1, "}")
        self.select_vl(inner + 1, "reduce_vl")
        self.emit(inner, "}")
        if self.layout == "NCHW":
            # dO rows are contiguous (the next row starts at + span); padded I rows are PAD apart
            self.emit(inner, " ".join(f"x{i} += {PAD - self.span};" for i in range(len(rows))))
            inner -= 1
            self.emit(inner, "}")
        self.emit(level, "}")
        if self.layout == "NCHW" and self.strips == 1:
            level -= 1
            self.emit(level, "}")
        self.reduction_epilogue(level, points)

    # -- tiles ---------------------------------------------------------------------------------------------

    def setup(self):
        if self.horizontal:
            self.emit(1, "memset_vectorized_zero_f32((float *)dW, sizeof(dW) / sizeof(float));")
        if self.uniform_vl:
            self.emit(1, "size_t full_vl;")
            self.set_vl(1, f"(size_t){self.span}", "full_vl")
        else:
            self.emit(1, "size_t vlmax;")
            self.emit(1, f'asm volatile("vsetvli %0, zero, {self.vtype}" : "=r"(vlmax));')
            self.emit(1, "size_t active_vl = vlmax;")
            name = "reduce_vl" if self.horizontal else "full_vl"
            self.emit(1, f"const size_t {name} = min(vlmax, {self.span}u);")
            if self.lean:
                self.emit(1, f"const size_t body_iters = {self.span}u / ({self.strips}u * reduce_vl);")
                self.emit(1, f"const size_t strip_rest = {self.span}u - body_iters * {self.strips}u * reduce_vl;")

    def tile_loops(self, tiles, level, finish):
        dimensions = dict((*self.cell.domain, self.cell.reduction_domain))
        for axis, _, width in tiles:
            extent = dimensions[axis]
            if width < extent:
                self.emit(level, f"for (int {axis}_tile = 0; {axis}_tile < {extent}; {axis}_tile += {width}) {{")
                level += 1
        finish(level)
        for axis, _, width in reversed(tiles):
            if width < dimensions[axis]:
                level -= 1
                self.emit(level, "}")

    def initialize(self, level):
        for (axis, extent), (_, _, width) in zip(self.cell.domain[:-1], self.tiles.init):
            base = f"{axis}_tile" if width < extent else "0"
            bound = f"min({extent}, {base} + {width})" if width < extent else str(extent)
            self.emit(level, f"for (int {axis} = {base}; {axis} < {bound}; ++{axis}) {{")
            level += 1
        if self.path in T_TILE:     # zero only this t tile
            end = f"min({self.span}, t_tile + {T_TILE[self.path]})"
            self.emit(level, f"for (size_t {self.vector} = t_tile; {self.vector} < {end};) {{")
            self.emit(level + 1, f"const size_t vl = min(full_vl, {end} - {self.vector});")
        else:
            self.emit(level, f"for (size_t {self.vector} = 0; {self.vector} < {self.span};) {{")
            self.emit(level + 1, f"const size_t vl = min(full_vl, {self.span} - {self.vector});")
        self.select_vl(level + 1, "vl")
        if self.cell.forward and self.layout == "NHWC":
            self.load(level + 1, 0, f"bias[{self.vector}]")
        elif self.cell.forward:
            self.emit(level + 1, f'asm volatile("vfmv.v.f v0, %0" :: "f"(bias[p % {K}]) : {clobbers(0, self.lmul)});')
        else:
            self.emit(level + 1, f'asm volatile("vmv.v.i v0, 0" ::: {clobbers(0, self.lmul)});')
        address = self.output_address(tuple(axis for axis, _ in self.cell.domain))
        self.store(level + 1, 0, address)
        self.emit(level + 1, f"{self.vector} += vl;")
        self.emit(level, "}")
        for _ in self.cell.domain[:-1]:
            level -= 1
            self.emit(level, "}")

    def mac_tile(self, level):
        if self.cell.dweights and self.layout == "NHWC":
            _, extent = self.cell.reduction_domain
            width = self.tiles.mac[-1][2]
            self.emit(level, f"const int z0 = {'z_tile' if width < extent else '0'};")
            self.emit(level, f"const int z_end = min(z0 + {width}, {extent});")
            a = DW_NHWC_STRIDE.get(self.path, H - 1)
            # rows q = H*n + h that meet [z0, z_end): z0 - a*q < H and z_end - a*q > 0
            self.emit(level, f"const int q_first = max(0, ceild(z0 - {H - 1}, {a}));")
            self.emit(level, f"const int q_end = min({32 * H}, ceild(z_end, {a}));")
            self.emit(level, f"const int n_first = q_first / {H};")
            self.emit(level, f"const int h_first = q_first % {H};")
        elif self.cell.planar:
            outputs = C if self.cell.dinput else K
            self.emit(level, f"const int batch = p_tile / {outputs};     /* a p tile stays inside one batch */")
            if self.path in T_TILE:
                width = T_TILE[self.path]
                self.emit(level, f"const size_t tile_span = min({width}, {self.span} - t_tile);")
        self.tile_points(level)

    def tile_points(self, level, i=0, axes=()):
        if i == len(self.axes):
            saved = self.axes
            self.axes = axes
            self.block_loops(level)
            self.axes = saved
            return
        axis, tile, width = self.axes[i]
        extent = dict(self.cell.domain)[axis]
        base = tile if width < extent else "0"
        rest = extent % width
        if rest:
            self.emit(level, f"if ({tile} < {extent - rest}) {{")
            self.tile_points(level + 1, i + 1, (*axes, (axis, base, width)))
            self.emit(level, "} else {")
            self.tile_points(level + 1, i + 1, (*axes, (axis, base, rest)))
            self.emit(level, "}")
        else:
            self.tile_points(level, i + 1, (*axes, (axis, base, width)))

    def block_loops(self, level, shape=()):
        # The old emitter's fixed cleanup can also receive a short Pluto tile.
        if len(shape) < len(self.axes):
            i = len(shape)
            variable, base, extent = self.axes[i]
            if self.factors[i] > extent:
                self.emit(level, "{")
                self.emit(level + 1, f"const int {variable} = {base};")
                self.block_loops(level + 1, (*shape, extent))
                self.emit(level, "}")
                return
        super().block_loops(level, shape)

    def box_loops(self, level, finish):
        """p tile loop of a boxed dWeights cell: one branch per tile phase, finish(level, box) per box."""
        m, phases = p_tile_boxes(self.cell)
        width = P_BOXES[self.path]
        self.emit(level, f"for (int p_tile = 0; p_tile < {K * m}; p_tile += {width}) {{")
        self.emit(level + 1, f"const int k_base = p_tile / {m};")
        for i, (phase, boxes) in enumerate(phases):
            if len(phases) > 1:
                keyword = "if" if i == 0 else "} else if"
                self.emit(level + 1, f"{keyword} (p_tile % {m} == {phase}) {{" if i < len(phases) - 1 else "} else {")
            inner = level + (2 if len(phases) > 1 else 1)
            for box in boxes:
                self.emit(inner, "{")
                finish(inner + 1, box)
                self.emit(inner, "}")
        if len(phases) > 1:
            self.emit(level + 1, "}")
        self.emit(level, "}")

    def box_axes(self, box):
        spans = {"r": ("0", 3), "s": ("0", 3)}
        for axis, start, extent in box:
            base = f"k_base + {start}" if axis == "k" and start else "k_base" if axis == "k" else str(start)
            spans[axis] = (base, extent)
        names = ("k", "c", "r", "s") if self.horizontal else ("k", "c", "r")
        return tuple((name, *spans[name]) for name in names)

    def box_initialize(self, level, box):
        axes = self.box_axes(box)
        for name, base, extent in axes:
            bound = f"{base} + {extent}" if base != "0" else str(extent)
            self.emit(level, f"for (int {name} = {base}; {name} < {bound}; ++{name}) {{")
            level += 1
        self.emit(level, f"for (size_t {self.vector} = 0; {self.vector} < {self.span};) {{")
        self.emit(level + 1, f"const size_t vl = min(full_vl, {self.span} - {self.vector});")
        self.select_vl(level + 1, "vl")
        self.emit(level + 1, f'asm volatile("vmv.v.i v0, 0" ::: {clobbers(0, self.lmul)});')
        self.store(level + 1, 0, self.output_address(tuple(name for name, _, _ in axes) + (self.vector,)))
        self.emit(level + 1, f"{self.vector} += vl;")
        self.emit(level, "}")
        for _ in axes:
            level -= 1
            self.emit(level, "}")

    def box_points(self, level, box):
        saved = self.axes
        self.axes = self.box_axes(box)
        self.block_loops(level)
        self.axes = saved

    def generate(self, variant):
        self.setup()
        if self.path in P_BOXES:
            if self.tiles.init:
                self.box_loops(1, self.box_initialize)
            self.box_loops(1, self.box_points)
        else:
            if self.tiles.init and not self.cell.fused and not self.cell.init_in_registers:
                self.tile_loops(self.tiles.init, 1, self.initialize)
            mac = self.tiles.mac
            if P_GROUP.get(self.path) == ("c", "k"):
                mac = tuple(sorted(mac, key=lambda tile: tile[0] != "c"))   # p = K*c + k: c tiles outermost
            self.tile_loops(mac, 1, self.mac_tile)
        self.emit(0, "}")
        output = "\n".join(self.lines) + "\n"
        if variant:
            output = re.sub(r'^#include "\.\./', '#include "../../', output, flags=re.MULTILINE)
        return output


# ---------------------------------------------------------------------------------------------------------------
# Cells
# ---------------------------------------------------------------------------------------------------------------

def update_measurements(path, rows, *, preserve_variants=False):
    columns = ["layer", "op", "layout", "batch", "variant", "lmul", "source", "fpga_status", "arch", "cycles",
               "up", "uk", "uc", "ur", "us", "uh", "uw", "uv", "vector_axis", "vector_registers",
               "maximal_vlens", "reduction", "schedule", "input_groups", "gradient_groups"]
    existing = {}
    if path.exists():
        with path.open(newline="") as stream:
            reader = csv.DictReader(stream)
            columns.extend(c for c in reader.fieldnames if c not in columns)
            for row in reader:
                existing.setdefault(row["source"], []).append(row)
    columns.extend(dict.fromkeys(key for row in rows for key in row if key not in columns))
    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=columns, lineterminator="\n")
        writer.writeheader()
        for row in rows:
            previous = existing.get(row["source"], [{"fpga_status": "NOT_RUN"}])
            writer.writerows({**result, **row} for result in previous)
        if preserve_variants:
            for source, previous in existing.items():
                if source != "simple.c":
                    writer.writerows(previous)


@dataclass
class Plan:
    """A cell whose schedule and lowering passed every check; nothing is written before all plans exist."""
    cell: Cell
    directory: Path
    tiles: Tiles = None
    prefix: str = ""
    facts: tuple = ()


def plan_cell(cell, directory=None):
    directory = directory or ROOT / cell.path
    if cell.path == "fwd/FLAT" and (directory / "ONE_PASS").exists():
        # v2 change 5: written by investigation/scripts/flat_one_pass.py (Pluto's own k tile, one reduction pass)
        return Plan(cell, directory, facts=("v2 one-pass FLAT: " + (directory / "ONE_PASS").read_text().strip(),))
    phases = load_schedule(cell, directory)
    if cell.path == "fwd/FLAT":
        check_forward_flat(cell, directory, phases)
        return Plan(cell, directory, facts=("original FLAT tiles of the pluto_flow RVV emitters",))
    tiles = read_tiles(cell, directory, phases)
    facts = check_lowering(cell, tiles)
    prefix = read_prefix(cell, directory)
    return Plan(cell, directory, tiles, prefix, tuple(facts))


def generate_forward_flat(plan, simple_only=False):
    # The selected forward schedule is the original FLAT schedule (checked by check_forward_flat). Its
    # existing RVV entry point and emitters already implement these tiles.
    cell, directory = plan.cell, plan.directory
    legacy = OLD_FLOW / cell.path
    source = (legacy / "simple.c").read_text()
    (directory / "simple.c").write_text(source)
    (directory / "rvv").mkdir(exist_ok=True)
    rows = [dict(layer=LAYER, op="fwd", layout="FLAT", batch=32, variant="simple", lmul=4,
                 source="simple.c", un=1, uk=1, uv=1, schedule="sc", vector_axis="t",
                 vector_registers=8, reduction="output_stationary", input_groups=1, gradient_groups=0)]
    for mode in () if simple_only else cell.modes:
        blocks = legacy_forward.maximal_blocks("FLAT") if mode == "plain" else legacy_maximal_blocks(cell.path, mode)
        for (lmul, factors), vlens in blocks:
            if mode == "plain":
                emitter = legacy_forward.Emitter("FLAT", lmul, factors, source)
            else:
                emitter = ScheduledEmitter(cell.path, mode, lmul, factors, source)
            un, uk, uv = factors
            name = f"m{lmul}_un{un}_uk{uk}_uv{uv}_{mode}"
            relative = f"rvv/{name}.c"
            (directory / relative).write_text(emitter.generate())
            rows.append(dict(layer=LAYER, op="fwd", layout="FLAT", batch=32, variant=name,
                             lmul=lmul, source=relative, un=un, uk=uk, uv=uv, schedule=mode,
                             vector_axis="t", vector_registers=legacy_group_count(mode, factors) * lmul,
                             maximal_vlens=" ".join(map(str, vlens)), reduction="output_stationary",
                             input_groups=legacy_operand_groups(mode, factors)[0], gradient_groups=0))
    update_measurements(directory / "measurements.csv", rows, preserve_variants=simple_only)
    print(f"{cell.path}: simple.c and {len(rows) - 1} register blocks")


def generate_cell(plan, simple_only=False):
    cell, directory, tiles, prefix = plan.cell, plan.directory, plan.tiles, plan.prefix
    if cell.path == "fwd/FLAT" and (directory / "ONE_PASS").exists():
        print(f"{cell.path}: kept as written by flat_one_pass.py (v2 change 5)")
        return
    if cell.path == "fwd/FLAT":
        generate_forward_flat(plan, simple_only)
        return
    shape = geometry(cell, tiles)
    names = tuple("u" + name for name, _, _ in shape[0]) + ("uv",)
    simple_mode = "grouped" if cell.horizontal else "sc" if cell.planar else "plain"
    outputs = {}
    rows = []

    def write(mode, lmul, factors, vlens=(), variant=False, taps="rolled"):
        named = dict(zip(names, factors))
        parts = [f"{key}{value}" for key, value in named.items()]
        if taps == "full":          # change 3: the 9 taps inside the channel MAC
            parts.insert(len(parts) - 1, "ur3_us3")
        name = f"m{lmul}_" + "_".join(parts) + f"_{mode}"
        if variant and cell.horizontal and mode == HORIZONTAL_MODE and LEAN_STRIPS:
            name += LEAN_SUFFIX         # change 7
        relative = f"rvv/{name}.c" if variant else "simple.c"
        outputs[relative] = CoalescedEmitter(cell, tiles, prefix, mode, lmul, factors, taps).generate(variant)
        inputs, gradients = operand_groups(mode, factors)
        extra = dict(ur=3, us=3) if taps == "full" else {}
        rows.append(dict(layer=LAYER, op=cell.operation, layout=cell.layout, batch=32,
                         variant=name if variant else "simple", lmul=lmul, source=relative, **named, **extra,
                         taps=taps if cell.layout == "NHWC" and not cell.dweights else "",
                         vector_axis=shape[1][0], vector_registers=group_count(mode, factors) * lmul,
                         maximal_vlens=" ".join(map(str, vlens)), schedule=mode,
                         reduction="unordered" if cell.horizontal else "output_stationary",
                         input_groups=inputs, gradient_groups=gradients))

    write(simple_mode, 4, (1,) * len(names))
    axes, (vector_axis, span) = shape
    block_shape = axes, (vector_axis, T_TILE.get(cell.path, span))
    for mode in () if simple_only else cell.modes:
        def streams(factors):
            return factors[-1] * (factors[1] if cell.layout == "NCHW" else 1)

        for (lmul, factors), vlens in maximal_blocks(cell.path, mode, shape=block_shape, stream_count=streams):
            for taps in cell.tap_modes:
                write(mode, lmul, factors, vlens, variant=True, taps=taps)
    # every source is emitted in memory first; only then the cell is written
    (directory / "rvv").mkdir(exist_ok=True)
    for relative, text in outputs.items():
        (directory / relative).write_text(text)
    update_measurements(directory / "measurements.csv", rows, preserve_variants=simple_only)
    print(f"{cell.path}: simple.c and {len(rows) - 1} register blocks")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--cell", action="append", choices=[cell.path for cell in CELLS])
    parser.add_argument("--simple-only", action="store_true", help="generate the base simple.c for each cell")
    parser.add_argument("--check-only", action="store_true", help="check schedules and lowering, write nothing")
    options = parser.parse_args()
    selected = [cell for cell in CELLS if not options.cell or cell.path in options.cell]
    try:
        plans = [plan_cell(cell) for cell in selected]
    except ScheduleError as error:
        sys.exit(f"schedule check failed, nothing written: {error}")
    for plan in plans:
        tiles = plan.tiles
        bands = "original FLAT emitter" if tiles is None else (
            f"init {[f'{a}/{w}' for a, w, _ in tiles.init]} mac {[f'{a}/{w}' for a, w, _ in tiles.mac]}")
        print(f"{LAYER} {plan.cell.path}: schedule OK ({bands})" + "".join(f"; {fact}" for fact in plan.facts))
    if options.check_only:
        return
    for plan in plans:
        if not options.simple_only and plan.tiles is not None and (plan.directory / "rvv").exists():
            shutil.rmtree(plan.directory / "rvv")       # stale variants of earlier rules must not stay behind
        generate_cell(plan, options.simple_only)


if __name__ == "__main__":
    main()
