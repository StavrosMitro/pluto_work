#!/usr/bin/env python3
"""Compare adjacent output and reduction loop coalescings of one MiniVGGNet conv layer.

    python3 -B study_layer.py --layer conv2_1 [--jobs 6]

Generalization of study_conv2_2.py (2026-12-10): same trials, same Pluto command per cell, same pass and footprint
model. Only the layer dimensions change (C, K, H and the padded strides H+2, (H+2)^2, (H+2)^2+2). --layer conv2_2
reproduces study_conv2_2.py (family conv2_2_kernel_coalescing). Layers without dInput cells (conv1_1) skip them.
The "active" trial is the cell's current coalesced scalar.c and exists only where one was selected before.
"""

import argparse
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
import csv
from dataclasses import dataclass
from functools import lru_cache
from itertools import product
from math import ceil, prod
from pathlib import Path
import re
import resource
import shlex
import shutil
import subprocess
import sys

ARCHIVE = Path(__file__).resolve().parents[1]
LIMIT = 2 * 1024 * 1024
# layer -> (input channels C, output channels K, output height = width H); batch 32, 3x3 taps, stride 1, pad 1
LAYERS = {"conv2_2": (64, 64, 16), "conv2_1": (32, 64, 16), "conv1_2": (32, 32, 32), "conv1_1": (3, 32, 32)}
LAYER = FAMILY = OLD_FLOW = None
DOMAIN = {}
PAD = PLANE = FLATLEN = 0


def set_layer(name):
    """Point the module at one layer. Must run before any trial is built or measured."""
    global LAYER, FAMILY, OLD_FLOW, PAD, PLANE, FLATLEN
    C, K, H = LAYERS[name]
    LAYER = ARCHIVE.parent / "minivggnet" / name
    OLD_FLOW = ARCHIVE.parents[1] / "pluto_flow/minivggnet" / name
    FAMILY = f"{name}_kernel_coalescing"
    PAD = H + 2                  # padded row length
    PLANE = PAD * PAD            # padded plane (NCHW)
    FLATLEN = PLANE + 2          # padded FLAT stream per channel (TileMind layout)
    DOMAIN.clear()
    DOMAIN.update(n=32, h=H, w=H, t=PAD * H, c=C, k=K, r=3, s=3)


@dataclass(frozen=True)
class Kernel:
    path: str
    output: str
    reduction: str
    vector: str
    active_out: str
    active_red: str

    @property
    def forward(self):
        return self.path.startswith("fwd")

    @property
    def dweights(self):
        return self.path.startswith("dWeights")

    @property
    def horizontal(self):
        return self.path.startswith("dWeights_reduction")

    @property
    def rotated(self):
        return self.path == "dInput/NHWC"

    @property
    def fused(self):
        return self.path.startswith("fwd_fused")

    @property
    def entry_array(self):
        return "O" if self.forward else "dW" if self.dweights else "dI"

    @property
    def input_channel(self):
        return "c" if self.forward or self.dweights else "k"

    @property
    def output_channel(self):
        return "k" if self.forward or self.dweights else "c"


HAS_ACTIVE = False
KERNELS = (
    Kernel("fwd/NHWC", "nhwk", "rsc", "k", "nh_w_k", "rsc"),
    Kernel("fwd/NCHW", "nkhw", "crs", "w", "nk_h_w", "crs"),
    Kernel("fwd/FLAT", "nkt", "crs", "t", "n_k_t", "c_r_s"),
    Kernel("dInput/NHWC", "nhwc", "rsk", "c", "nh_w_c", "rs_k"),
    Kernel("dInput/NCHW", "nchw", "krs", "w", "nc_h_w", "krs"),
    Kernel("dInput/FLAT", "nct", "krs", "t", "nc_t", "k_r_s"),
    Kernel("dWeights_pluto_order/NHWC", "rsck", "nhw", "k", "rs_c_k", "nh_w"),
    Kernel("dWeights_pluto_order/NCHW", "kcrs", "nhw", "s", "kc_rs", "n_h_w"),
    Kernel("dWeights_reduction_NCHW", "kcrs", "nhw", "w", "kc_rs", "n_h_w"),
    Kernel("dWeights_reduction_flat", "kcrs", "nt", "t", "kc_rs", "n_t"),
    Kernel("fwd_fused_conv_relu/NHWC", "nhwk", "rsc", "k", "nh_w_k", "rsc"),
)


@dataclass(frozen=True)
class Trial:
    kernel: Kernel
    name: str
    output: tuple
    reduction: tuple
    relu: str = ""

    @property
    def directory(self):
        return ARCHIVE / "trials" / FAMILY / self.name / self.kernel.path

    def axis_names(self):
        return loop_names(self.output, ("p", "x", "z")), loop_names(self.reduction, ("q", "u"))


def loop_names(groups, merged):
    names = iter(merged)
    return tuple(group if len(group) == 1 else next(names) for group in groups)


def partitions(axes, keep):
    for cuts in product((False, True), repeat=len(axes) - 1):
        groups = [axes[0]]
        for cut, axis in zip(cuts, axes[1:]):
            if cut:
                groups.append(axis)
            else:
                groups[-1] += axis
        if not keep or keep not in axes or keep in groups:
            yield tuple(groups)


def trials(kernel):
    yield Trial(kernel, "baseline", tuple(kernel.output), tuple(kernel.reduction))
    if HAS_ACTIVE:
        yield Trial(kernel, "active", tuple(kernel.active_out.split("_")), tuple(kernel.active_red.split("_")))
    keep = "k" if kernel.path.endswith("/NHWC") else ""
    for output, reduction in product(partitions(kernel.output, keep), partitions(kernel.reduction, keep)):
        name = "_".join(output) + "__" + "_".join(reduction)
        for relu in ("separate", "last") if kernel.fused else ("",):
            yield Trial(kernel, f"{name}__{relu}" if relu else name, output, reduction, relu)


def span(group):
    return prod(DOMAIN[axis] for axis in group)


def source_indices(groups, names):
    indices = {}
    for group, name in zip(groups, names):
        for i, axis in enumerate(group):
            stride = span(group[i + 1:])
            term = name if stride == 1 else f"{name} / {stride}"
            indices[axis] = f"({term} % {DOMAIN[axis]})" if i else f"({term})"
    return indices


def array_access(name, axes):
    return name + "".join(f"[{axis}]" for axis in axes)


def loops(groups, names, level):
    return ["    " * (level + i) + f"for (int {name} = 0; {name} < {span(group)}; ++{name})"
            for i, (group, name) in enumerate(zip(groups, names))]


def case_source(trial):
    kernel = trial.kernel
    old = (OLD_FLOW / kernel.path / "scalar.c").read_text()
    if trial.name == "baseline":
        return old
    if trial.name == "active":
        return (LAYER / kernel.path / "scalar.c").read_text()
    source = (LAYER / kernel.path / "scalar.c").read_text() if kernel.rotated else old
    prefix, _, suffix = source.partition("#pragma scop")
    end = suffix[suffix.index("#pragma endscop"):]
    old_access = array_access(kernel.entry_array, kernel.output)
    output_names, reduction_names = trial.axis_names()
    output_depth = len(output_names)
    arrays = ("O", "R") if kernel.path.endswith("/NHWC") and kernel.forward else (kernel.entry_array,)
    shape = "".join(f"[{span(group)}]" for group in trial.output)
    for array in arrays:
        prefix, found = re.subn(rf"^float {array}\[.*?\];", f"float {array}{shape};", prefix, flags=re.M)
        if found != 1:
            raise ValueError(f"{kernel.path}: expected array {array}")
    if kernel.horizontal:
        prefix = prefix.replace("&dW[0][0][0][0]", "(float *)dW")
    indices = source_indices(trial.output + trial.reduction, output_names + reduction_names)
    original_mac = next(line.strip() for line in old.splitlines() if f"{old_access} +=" in line)
    mac = original_mac.split(" += ", 1)[1]
    if kernel.rotated:
        mac = "dO[n][h + r][w + s][k] * W_RSKC[r][s][k][c];"
    mac = re.sub(r"\b[a-z]\b", lambda match: indices[match[0]], mac)
    target = array_access(kernel.entry_array, output_names)
    block = loops(trial.output, output_names, 1)
    if not kernel.horizontal:
        block[-1] += " {"
        init = f"bias[{indices['k']}]" if kernel.forward else "0"
        block.append("    " * (1 + output_depth) + f"{target} = {init};")
    block += loops(trial.reduction, reduction_names, 1 + output_depth)
    body = "    " * (1 + output_depth + len(reduction_names))
    block.append(body + f"{target} += {mac}")
    if kernel.fused:
        relu = f"{array_access('R', output_names)} = {target} > 0.0f ? {target} : 0.0f;"
        if trial.relu == "last":
            condition = " && ".join(f"{name} == {span(group) - 1}"
                                    for name, group in zip(reduction_names, trial.reduction))
            block[-2] += " {"
            block += [body + f"if ({condition})", body + "    " + relu, body[4:] + "}"]
        else:
            block += ["    " * output_depth + "}", "", *loops(trial.output, output_names, 1),
                      "    " * (1 + output_depth) + relu]
    if not kernel.horizontal and trial.relu != "separate":
        block.append("    " * output_depth + "}")
    return prefix + "#pragma scop\n" + "\n".join(block) + "\n" + end


def schedule(text, statement):
    phase = None
    phases = {}
    for line in text.splitlines():
        if line.startswith("[Pluto] After "):
            phase = line.removeprefix("[Pluto] ")
        prefix = f"T(S{statement}): ("
        if line.startswith(prefix):
            phases[phase] = line[len(prefix):-1].split(", ")
    if "After tiling:" not in phases:
        raise ValueError("the MAC schedule is missing an After tiling section")
    return phases["After tiling:"], next(reversed(phases.values()))


def terms(scattering):
    for term in scattering:
        if "/" not in term:
            continue
        expr, width = term.rsplit("/", 1)
        expr = expr.strip("()")
        coefficients = {}
        for part in re.findall(r"[+-]?[^+-]+", expr):
            match = re.fullmatch(r"([+-]?)([0-9]*)([a-z])", part)
            if not match:
                raise ValueError(f"unsupported tile expression {expr}")
            sign, coef, axis = match.groups()
            coefficients[axis] = coefficients.get(axis, 0) + (-1 if sign == "-" else 1) * int(coef or 1)
        yield coefficients, int(width)


def decode(group, value):
    out = {}
    for axis in reversed(group):
        value, out[axis] = divmod(value, DOMAIN[axis])
    return out


@lru_cache(maxsize=256)
def output_shapes(groups, widths, dweights, channel):
    pieces = []
    spatial_stride = {"n": FLATLEN if "t" in "".join(groups) else PLANE, "h": PAD, "w": 1, "t": 1}
    for group, width in zip(groups, widths):
        shapes = set()
        for start in range(0, span(group), width):
            stop = min(start + width, span(group))
            points = [decode(group, value) for value in range(start, stop)]
            step = PAD * min(point.get("r", 0) for point in points) + min(point.get("s", 0) for point in points)
            if dweights:
                offsets = tuple(sorted({(point.get("c", 0), PAD * point.get("r", 0) + point.get("s", 0) - step)
                                        for point in points}))
            else:
                bases = {sum(point.get(axis, 0) * stride for axis, stride in spatial_stride.items()) for point in points}
                first = min(bases)
                offsets = tuple(sorted(base - first for base in bases))
            channels = len({point.get(channel, 0) for point in points})
            shapes.add((stop - start, channels, offsets))
        pieces.append(shapes)

    combined = set()
    for parts in product(*pieces):
        count = prod(part[0] for part in parts)
        channels = prod(part[1] for part in parts)
        if dweights:
            offsets = [(sum(item[0] for item in point), sum(item[1] for item in point))
                       for point in product(*(part[2] for part in parts))]
            input_offsets = defaultdict(set)
            for c, offset in offsets:
                input_offsets[c].add(offset)
            pattern = offset_pattern(input_offsets)
        else:
            pattern = tuple(sorted({sum(point) for point in product(*(part[2] for part in parts))}))
        combined.add((count, channels, pattern))
    return combined


def offset_pattern(offsets):
    return tuple(sorted(Counter(tuple(sorted(values)) for values in offsets.values()).items()))


@lru_cache(maxsize=1024)
def unique_positions(positions, shifts):
    return len({position + shift for position in positions for shift in shifts})


def reduction_shapes(groups, names, tile_terms, kernel):
    tiles = defaultdict(list)
    for values in product(*(range(span(group)) for group in groups)):
        point = dict(zip(names, values))
        key = tuple(sum(point[axis] * coef for axis, coef in expr) // width for expr, width in tile_terms)
        original = {axis: v for group, value in zip(groups, values) for axis, v in decode(group, value).items()}
        tiles[key].append(original)

    shapes = set()
    counts = []
    for tile in tiles.values():
        counts.append(len(tile))
        if kernel.dweights:
            if "t" in kernel.reduction:
                bases = [FLATLEN * point["n"] + point["t"] for point in tile]
            else:
                bases = [PLANE * point["n"] + PAD * point["h"] + point["w"] for point in tile]
            first = min(bases)
            pattern = tuple(sorted(base - first for base in bases))
        else:
            offsets = defaultdict(set)
            for point in tile:
                offsets[point[kernel.input_channel]].add(PAD * point["r"] + point["s"])
            pattern = offset_pattern(offsets)
        shapes.add((len(tile), pattern))
    return counts, shapes


@lru_cache(maxsize=len(KERNELS))
def full_reduction_shape(kernel):
    axes = tuple(kernel.reduction)
    _, shapes = reduction_shapes(axes, axes, (), kernel)
    return shapes


def footprint(outputs, reductions, dweights):
    maximum = 0
    for output_count, channels, output in outputs:
        for reduction_count, reduction in reductions:
            points, pattern = (reduction, output) if dweights else (output, reduction)
            input_count = sum(repeat * unique_positions(points, shifts) for shifts, repeat in pattern)
            maximum = max(maximum, 4 * (output_count + channels * reduction_count + input_count))
    return maximum


def measure(trial, tiled, final):
    out_names, red_names = trial.axis_names()
    widths = {name: span(group) for group, name in zip(trial.output, out_names)}
    red_terms = []
    for coefficients, width in terms(tiled):
        axes = set(coefficients)
        if axes <= widths.keys() and len(axes) == 1 and list(coefficients.values()) == [1]:
            axis, = axes
            widths[axis] = min(width, widths[axis])
        elif axes <= set(red_names):
            red_terms.append((tuple(coefficients.items()), width))
        else:
            raise ValueError(f"tile coordinates mix output and reduction axes: {coefficients}")
    sizes = tuple(widths.values())
    counts, shapes = reduction_shapes(trial.reduction, red_names, red_terms, trial.kernel)
    if sum(counts) != span(trial.kernel.reduction):
        raise ValueError("tile grouping lost reduction terms")
    outputs = output_shapes(trial.output, sizes, trial.kernel.dweights, trial.kernel.output_channel)
    max_bytes = footprint(outputs, shapes, trial.kernel.dweights)
    full_bytes = footprint(outputs, full_reduction_shape(trial.kernel), trial.kernel.dweights)
    point_dims = [term for term in final if "/" not in term and not term.isdigit()]
    return dict(reduction_tiles=len(counts), min_reduction_terms=min(counts), max_reduction_terms=max(counts),
                output_tile=" ".join(f"{n}={widths[n]}" for n in out_names),
                output_tiles=prod(ceil(span(g) / w) for g, w in zip(trial.output, sizes)),
                footprint_bytes=max_bytes, fits_2MiB=max_bytes <= LIMIT,
                full_reduction_bytes=full_bytes, full_reduction_fits_2MiB=full_bytes <= LIMIT,
                innermost=point_dims[-1])


def vector_stats(code, array):
    lines = code.splitlines()
    macs = marked = shared_relu = 0
    for i, line in enumerate(lines):
        if not line.lstrip().startswith(array + "[") or "+=" not in line:
            continue
        macs += 1
        for_line = next(j for j in reversed(range(i)) if lines[j].lstrip().startswith("for "))
        marked += "#pragma vector always" in lines[for_line - 1]
        shared_relu += lines[i + 1].lstrip().startswith("R[")
    return dict(mac_sites=macs, marked_mac_sites=marked, relu_shares_mac_loop=bool(shared_relu))


def command(kernel):
    # The active flow records the original flags with intratileopt enabled,
    # including the two horizontal dWeights cells.
    return shlex.split((LAYER / kernel.path / "pluto_command.txt").read_text())


def run(trial):
    kernel = trial.kernel
    work = trial.directory
    flags = command(kernel)
    try:
        result = subprocess.run(flags, cwd=work, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                                text=True, timeout=120)
        exit_code, log = result.returncode, result.stdout
    except subprocess.TimeoutExpired as error:
        exit_code, log = 124, (error.stdout or b"").decode(errors="replace") + "\nPluto timed out\n"
    (work / "pluto.log.txt").write_text(log)
    code = work / "tiled.c"
    row = dict(cell=kernel.path, variant=trial.name, output_groups=" ".join(trial.output),
               reduction_groups=" ".join(trial.reduction), rvv_axis=kernel.vector, pluto_exit=exit_code,
               archived_tiled_c=code.relative_to(ARCHIVE).as_posix() if code.exists() else "")
    if exit_code == 0 and code.exists():
        statement = 1 if kernel.horizontal else 2
        try:
            tiled, final = schedule(log, statement)
            row.update(tiled_schedule=", ".join(tiled), final_schedule=", ".join(final))
            row.update(vector_stats(code.read_text(), kernel.entry_array))
            row.update(measure(trial, tiled, final))
        except ValueError as error:
            row["metric_error"] = str(error)
    return row


def write_tsv(path, rows):
    fields = list(dict.fromkeys(key for row in rows for key in row))
    with path.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=5)
    parser.add_argument("--layer", required=True, choices=sorted(LAYERS))
    parser.add_argument("--cell", action="append", help="only these cells (default: every cell of the layer)")
    parser.add_argument("--family", help="trial family name (default <layer>_kernel_coalescing); for regressions")
    parser.add_argument("--no-manifest", action="store_true", help="do not record the commands in commands.tsv")
    opts = parser.parse_args()
    set_layer(opts.layer)
    global FAMILY
    FAMILY = opts.family or FAMILY
    global HAS_ACTIVE, KERNELS
    HAS_ACTIVE = opts.layer == "conv2_2"
    KERNELS = tuple(k for k in KERNELS if (OLD_FLOW / k.path / "scalar.c").exists()
                    and (not opts.cell or k.path in opts.cell))
    resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    cases = [trial for kernel in KERNELS for trial in trials(kernel)]
    for trial in cases:
        trial.directory.mkdir(parents=True, exist_ok=True)
        group = ARCHIVE / "trials" / FAMILY / trial.name
        for header in LAYER.glob("*.h"):
            if not (group / header.name).exists():
                shutil.copyfile(header, group / header.name)
        (trial.directory / "scalar.c").write_text(case_source(trial))
        (trial.directory / "tiled.c").unlink(missing_ok=True)
    with ThreadPoolExecutor(max_workers=opts.jobs) as pool:
        rows = list(pool.map(run, cases))
    path = ARCHIVE / f"{FAMILY}.tsv"
    if opts.cell and path.exists():      # partial rerun: keep the other cells' rows
        with path.open(newline="") as stream:
            kept = [row for row in csv.DictReader(stream, delimiter="\t") if row["cell"] not in opts.cell]
        rows_out = kept + rows
    else:
        rows_out = rows
    write_tsv(path, rows_out)

    manifest = ARCHIVE / "commands.tsv"
    if opts.no_manifest:
        return
    with manifest.open(newline="") as stream:
        reader = csv.DictReader(stream, delimiter="\t")
        fields = reader.fieldnames
        commands = [row for row in reader if row["experiment"] != FAMILY
                    or (opts.cell and not any(row["archive_cwd"].endswith("/" + c) for c in opts.cell))]
    for trial, row in zip(cases, rows):
        commands.append(dict(experiment=FAMILY, archive_cwd=trial.directory.relative_to(ARCHIVE).as_posix(),
                             original_cwd=str(trial.directory), c_output="tiled.c" if row["archived_tiled_c"] else "",
                             pluto_exit=row["pluto_exit"], command_source="recorded",
                             command=shlex.join(command(trial.kernel))))
    with manifest.open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=fields, delimiter="\t", lineterminator="\n")
        writer.writeheader()
        writer.writerows(commands)

    for kernel in KERNELS:
        results = [row for row in rows if row["cell"] == kernel.path]
        print(kernel.path, len(results), "trials", sum("reduction_tiles" in row for row in results),
              "with metrics", flush=True)


if __name__ == "__main__":
    main()
