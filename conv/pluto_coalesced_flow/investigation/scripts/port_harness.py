#!/usr/bin/env python3
"""Port a layer's pluto_flow harness to its pluto_coalesced_flow cells, with the same edits as conv2_2.

    python3 -B port_harness.py --layer conv2_1

conv2_2 (pluto_flow -> pluto_coalesced_flow) changed only:
- harness/check.h: the dInput preparation hooks (weak definitions, direct calls; see the comment in check.h). The
  file is the same in every layer apart from the include guard, so it is copied from conv2_2 with the guard renamed.
- the extern declarations of the output arrays, to the coalesced shapes the kernels define (scalar.c of each cell);
  coalescing keeps the element order, so only the declared shape changes;
- fwd/NHWC and fwd_fused_conv_relu/NHWC index O / R as [H*n + h][w][k] (p = H*n + h);
- harness/flat_compact.h reads the FLAT stream as [32*channels][t] (dInput/FLAT has p = C*n + c); fwd/FLAT keeps
  O[32][K][t] and passes it with a cast;
- harness/check_dw_reduction.h declares dW with the coalesced shape (per FLAT_DWEIGHTS branch when the two
  horizontal cells of the layer chose different output coalescings, conv1_1).
Cells without a scalar.c yet keep the pluto_flow harness unchanged and are listed.
"""

import argparse
import re
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parents[4]
LAYERS = {"conv2_2": (64, 64, 16), "conv2_1": (32, 64, 16), "conv1_2": (32, 32, 32), "conv1_1": (3, 32, 32)}
OUTPUTS = {"fwd": ("O",), "fwd_fused_conv_relu": ("O", "R"), "dInput": ("dI",), "dWeights_pluto_order": ("dW",),
           "dWeights_reduction_NCHW": ("dW",), "dWeights_reduction_flat": ("dW",)}


def declared_shape(source, array):
    match = re.search(rf"^float {array}((?:\[\d+\])+);", source, re.M)
    if not match:
        raise ValueError(f"no declaration of {array}")
    return match[1]


def set_extern(text, array, shape, where):
    pattern = rf"(\b{array})((?:\[\d+\])+)(?=[,;])"
    lines = text.splitlines(keepends=True)
    hits = 0
    for i, line in enumerate(lines):
        if line.lstrip().startswith("extern float") and re.search(rf"\b{array}\[", line):
            lines[i], n = re.subn(pattern, lambda m: m[1] + shape, line)
            hits += n
    if hits != 1:
        raise ValueError(f"{where}: expected one extern declaration of {array}, found {hits}")
    return "".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--layer", required=True, choices=sorted(set(LAYERS) - {"conv2_2"}))
    opts = parser.parse_args()
    C, K, H = LAYERS[opts.layer]
    T = (H + 2) * H
    old = ROOT / "conv/pluto_flow/minivggnet" / opts.layer
    new = ROOT / "conv/pluto_coalesced_flow/minivggnet" / opts.layer
    ref = ROOT / "conv/pluto_coalesced_flow/minivggnet/conv2_2"
    guard_old, guard_new = "CONV2_2", opts.layer.upper()

    (new / "harness").mkdir(exist_ok=True)
    for header in sorted((old / "harness").glob("*.h")):
        shutil.copyfile(header, new / "harness" / header.name)
    (new / "harness/check.h").write_text((ref / "harness/check.h").read_text().replace(guard_old, guard_new))

    flat = new / "harness/flat_compact.h"
    text = flat.read_text()
    text = text.replace(f"const float stream[32][FLAT_CHANNELS][{T}]", f"const float stream[32 * FLAT_CHANNELS][{T}]")
    text, n1 = re.subn(r"stream\[n\]\[channel\]\[", "stream[FLAT_CHANNELS * n + channel][", text)
    assert n1 == 2 and text.count(f"stream[32 * FLAT_CHANNELS][{T}]") == 2, "flat_compact.h layout changed"
    flat.write_text(text)

    pending = []
    reduction_shapes = {}
    for cell_dir in sorted(p.parent for p in new.glob("**/pluto_command.txt")):
        cell = str(cell_dir.relative_to(new))
        (cell_dir / "harness").mkdir(exist_ok=True)
        check = cell_dir / "harness/check.c"
        shutil.copyfile(old / cell / "harness/check.c", check)
        if not (cell_dir / "scalar.c").exists():
            pending.append(cell)
            continue
        source = (cell_dir / "scalar.c").read_text()
        text = check.read_text()
        arrays = OUTPUTS[cell.split("/")[0]]
        if cell.startswith("dWeights_reduction"):
            reduction_shapes[cell] = declared_shape(source, "dW")
        else:
            for array in arrays:
                if cell == "fwd/FLAT":
                    continue      # baseline schedule: O keeps [32][K][t]; the compaction gets a cast below
                text = set_extern(text, array, declared_shape(source, array), check)
        if cell in ("fwd/NHWC", "fwd_fused_conv_relu/NHWC"):
            for array in arrays:
                text = text.replace(f"{array}[n][h][w][k]", f"{array}[{H} * n + h][w][k]")
        if cell == "fwd/FLAT":
            for call in ("flat_reference_output", "flat_compact"):
                text, n = re.subn(rf"{call}\(O, dense\)", f"{call}((const float (*)[{T}])O, dense)", text)
                assert n == 1, (cell, call)
        check.write_text(text)
    # check_dw_reduction.h serves both horizontal cells. One declaration when their dW shapes agree (as in conv2_2);
    # otherwise one per cell inside the header's existing FLAT_DWEIGHTS branches.
    dw = new / "harness/check_dw_reduction.h"
    shapes = set(reduction_shapes.values())
    if len(shapes) == 1:
        dw.write_text(set_extern(dw.read_text(), "dW", shapes.pop(), dw))
    elif shapes:
        text = dw.read_text()
        text, n = re.subn(r"^extern float dW(?:\[\d+\])+;\n", "", text, flags=re.M)
        assert n == 1, dw
        flat_shape = reduction_shapes["dWeights_reduction_flat"]
        nchw_shape = reduction_shapes["dWeights_reduction_NCHW"]
        text = text.replace("#ifdef FLAT_DWEIGHTS\n", f"#ifdef FLAT_DWEIGHTS\nextern float dW{flat_shape};\n", 1)
        text = text.replace("#else\n", f"#else\nextern float dW{nchw_shape};\n", 1)
        assert text.count("extern float dW") == 2, dw
        dw.write_text(text)
    print(opts.layer, "harness ported; cells without scalar.c (pluto_flow harness kept):", pending or "none")


if __name__ == "__main__":
    main()
