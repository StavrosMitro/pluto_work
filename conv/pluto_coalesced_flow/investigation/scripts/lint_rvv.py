#!/usr/bin/env python3
"""Static checks of the generated RVV sources of the coalesced layers (and of their objects, when given).

    python3 investigation/scripts/lint_rvv.py [--objects DIR] [--layer conv2_2 ...]

Per source (simple.c and rvv/*.c of every cell):
- every inline asm with a vector load or store lists "memory";
- every instruction that writes a vector register clobbers all physical registers of its LMUL group (one register
  for vmv.s.x and vfredusum.vs, which write one element);
- the innermost loops that hold the MAC (vfmacc) contain no '/', '%', min( or max( in their body or header
  (except vl = min(reduce_vl, avl): the real VL of one vector chunk of a horizontal row)
  (fwd/FLAT keeps the original emitters: their skewed-tile row bounds are reported, not failed);
- tu appears only in the horizontal dWeights cells, and no horizontal source uses vfslide1down.
With --objects DIR (the output of verify.py compile), the objects of the horizontal cells are disassembled
(llvm-objdump) and must hold no vfslide1down and at least one vfredusum.vs.
"""

import argparse
from collections import Counter
from pathlib import Path
import re
import subprocess
import sys

FLOW = Path(__file__).resolve().parents[2]
LAYERS = ("conv2_2", "conv2_1", "conv1_2", "conv1_1")
OBJDUMP = Path.home() / "ara/install/riscv-llvm/bin/llvm-objdump"
WRITES = re.compile(r'"(vle32\.v|vlse32\.v|vfmacc\.vf|vfmacc\.vv|vmv\.v\.i|vfmv\.v\.f|vfslide1down\.vf|vfmax\.vf|'
                    r'vmv\.s\.x|vfredusum\.vs|vfmv\.v\.f)\s+v(\d+)')
SINGLE = {"vmv.s.x", "vfredusum.vs"}


def statements(text):
    """asm volatile(...) statements with balanced parentheses."""
    for match in re.finditer(r"asm volatile\(", text):
        depth, i = 1, match.end()
        while depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        yield text[match.start():i]


def blank(text):
    """Comments to spaces and string contents to 'x', keeping every offset."""
    text = re.sub(r"/\*.*?\*/", lambda m: re.sub(r"[^\n]", " ", m[0]), text, flags=re.S)
    return re.sub(r'"(?:[^"\\]|\\.)*"', lambda m: '"' + "x" * (len(m[0]) - 2) + '"', text)


def matches(code, opening, closing):
    pairs, stack = {}, []
    for i, ch in enumerate(code):
        if ch == opening:
            stack.append(i)
        elif ch == closing:
            pairs[stack.pop()] = i
    return pairs


def innermost_mac_loops(text):
    """(header, body) of every for loop that holds vfmacc and no nested for (one pass over the braces)."""
    code = blank(text)
    parens, braces = matches(code, "(", ")"), matches(code, "{", "}")
    for match in re.finditer(r"\bfor \(", code):
        close = parens[match.end() - 1]
        header = code[match.start():close + 1]
        j = close + 1
        while code[j] in " \n":
            j += 1
        end = braces[j] + 1 if code[j] == "{" else code.find(";", j) + 1
        body = code[j:end]
        if "vfmacc" in text[j:end] and not re.search(r"\bfor \(", body):
            yield header, body


def functions(text):
    """Top-level functions with their own vtype (the dInput/NHWC weight packing runs at m4 before the kernel)."""
    starts = [m.start() for m in re.finditer(r"^(?:static )?(?:inline )?void \w+\(void\)", text, re.M)]
    return [text[a:b] for a, b in zip(starts, starts[1:] + [len(text)])]


def lint_source(path, horizontal, legacy):
    problems, notes = [], []
    text = path.read_text()
    for function in functions(text):
        lmul = {int(m) for m in re.findall(r"e32, m(\d)", function)}
        if not lmul:
            continue
        if len(lmul) != 1:
            problems.append(f"{path.name}: one function uses LMUL {sorted(lmul)}")
            continue
        more, extra = lint_function(path, function, lmul.pop(), horizontal, legacy)
        problems += more
        notes += extra
    return problems, notes


def lint_function(path, text, lmul, horizontal, legacy):
    problems, notes = [], []
    for statement in statements(text):
        clobbers = set(re.findall(r'"(v\d+|memory)"\s*(?:,|\))', statement.split(":", 1)[-1])) if ":" in statement else set()
        tail = statement[statement.find(":"):] if ":" in statement else ""
        listed = set(re.findall(r'"(v\d+)"', tail)) | ({"memory"} if '"memory"' in tail else set())
        if re.search(r'"v(?:l|s)s?e32\.v', statement) and "memory" not in listed:
            problems.append(f"{path.name}: load/store without \"memory\": {statement[:90]}")
        for op, reg in WRITES.findall(statement):
            reg = int(reg)
            group = {f"v{reg}"} if op in SINGLE else {f"v{r}" for r in range(reg, reg + lmul)}
            if reg % (1 if op in SINGLE else lmul):
                problems.append(f"{path.name}: {op} v{reg} not aligned to LMUL {lmul}")
            if not group <= listed:
                problems.append(f"{path.name}: {op} v{reg} clobbers {sorted(listed)} miss {sorted(group - listed)}")
    if "tu, ma" in text and not horizontal:
        problems.append(f"{path.name}: tu outside the horizontal reductions")
    if horizontal and "vfslide1down" in text:
        problems.append(f"{path.name}: vfslide1down in a horizontal reduction")
    for header, body in innermost_mac_loops(text):
        # the VL of each vector chunk (real VL, explicit vsetvli) is not an index computation
        body = body.replace("min(reduce_vl, avl)", "VL_OF_CHUNK")
        found = [token for token in ("/", "%", "min(", "max(") if token in body or token in header]
        if found:
            message = f"{path.name}: MAC loop with {found}: {header.strip()[:80]}"
            (notes if legacy else problems).append(message)
    return problems, notes


def disassemble(objects, layer, cell):
    problems, checked = [], 0
    for obj in sorted((objects / cell).rglob("*.o")):
        text = subprocess.run([str(OBJDUMP), "-d", "--mattr=+v", str(obj)], stdout=subprocess.PIPE, text=True,
                              check=True).stdout
        checked += 1
        if "vfslide1down" in text:
            problems.append(f"{layer} {cell} {obj.name}: vfslide1down in the object")
        if "vfredusum.vs" not in text:
            problems.append(f"{layer} {cell} {obj.name}: no vfredusum.vs in the object")
    return problems, checked


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--layer", action="append", choices=LAYERS)
    parser.add_argument("--objects", type=Path, help="DIR/<layer>/<cell>/... objects of verify.py compile")
    options = parser.parse_args()
    failures, total = [], Counter()
    for layer in options.layer or LAYERS:
        root = FLOW / "minivggnet" / layer
        for measurements in sorted(root.glob("**/measurements.csv")):
            cell = str(measurements.parent.relative_to(root))
            horizontal = cell.startswith("dWeights_reduction_")
            legacy = cell == "fwd/FLAT"
            sources = [measurements.parent / "simple.c", *sorted((measurements.parent / "rvv").glob("*.c"))]
            notes = []
            for source in sources:
                problems, more = lint_source(source, horizontal, legacy)
                failures += [f"{layer} {cell} {p}" for p in problems]
                notes += more
            total["sources"] += len(sources)
            line = f"{layer} {cell}: {len(sources)} sources"
            if notes:
                line += f", original emitters: {len(notes)} MAC loops with skewed-tile row bounds (e.g. {notes[0]})"
            if horizontal and options.objects:
                problems, checked = disassemble(options.objects / layer, layer, cell)
                failures += problems
                total["objects"] += checked
                line += f", {checked} objects disassembled: no vfslide1down, vfredusum.vs present" if not problems else ""
            print(line)
    for failure in failures[:40]:
        print("FAIL", failure)
    print(f"{total['sources']} sources, {total['objects']} objects, {len(failures)} problems")
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
