#!/usr/bin/env python3
"""Compare coalesced kernels with the original scalar references of the layer (directory name: conv2_2, conv2_1, ...)."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
import os
import random
from pathlib import Path
import re
import shlex
import subprocess
from threading import Lock

from generate_unrolls import C, CELLS, H, K, OLD_FLOW, PAD, ROOT, T_TILE, geometry, plan_cell

REF_NAMES = {
    "fwd/NCHW": ("fwd_NCHW=reference",),
    "fwd/FLAT": ("fwd_FLAT=reference_mac",),
    "fwd/NHWC": ("forward_relu=reference",),
    "fwd_fused_conv_relu/NHWC": ("forward_relu=reference",),
    "dInput/NCHW": ("dInput_NCHW=reference_mac", "pad_dO_NCHW=reference_pad"),
    "dInput/FLAT": ("dInput_FLAT=reference_mac", "pad_dO_FLAT=reference_pad"),
    "dInput/NHWC": ("dInput_NHWC=reference_mac", "pad_dO_NHWC=reference_pad"),
    "dWeights_pluto_order/NCHW": ("dWeights_NCHW=reference",),
    "dWeights_pluto_order/NHWC": ("dWeights_NHWC=reference",),
    "dWeights_reduction_NCHW": ("dWeights_NCHW=reference_mac",),
    "dWeights_reduction_flat": ("dWeights_FLAT=reference_mac", "pad_dWeights_FLAT=reference_pad"),
}
FULL_TAPS = "_ur3_us3_"                       # v2 change 3 variants (generate_unrolls.py, taps="full")
FULL_TAP_CELLS = ("fwd/NHWC", "dInput/NHWC")
TOLERANCE = 2e-5                                # |kernel - reference| <= TOLERANCE * (1 + |reference|)


def tolerance_harness(cell, harness):
    """The cell harness with the bitwise output check replaced by the rounding bound (Spike only, never on the board)."""
    text = harness.read_text().replace('#include "../', f'#include "{harness.parent}/../')
    if cell.path == "fwd/NHWC":
        pattern = re.compile(r"bad_o \+= bits\(expected_o\[n\]\[h\]\[w\]\[k\]\) != bits\((O\[[^;]*?)\);")
        found = pattern.findall(text)
        if len(found) != 1:
            raise RuntimeError("fwd/NHWC harness: unexpected output check")
        new = ("{ float e = expected_o[n][h][w][k], d = e - %s; d = d < 0 ? -d : d; "
               "e = e < 0 ? -e : e; bad_o += !(d <= %sf * (1.0f + e)); }" % (found[0], TOLERANCE))
        return pattern.sub(lambda _: new, text)
    # dInput/NHWC uses the generic check.h: CHECK_ERROR_SCALE gives bound = 4e-6 * scale per element
    return (f"#define CHECK_ERROR_SCALE v2_tolerance_scale\n{text}\n"
            "static float v2_tolerance_scale(size_t i)\n{\n"
            f"    float e = expected[i] < 0 ? -expected[i] : expected[i];\n    return {TOLERANCE / 4e-6:.1f}f * (1.0f + e);\n}}\n")


HOST = ("cc", "-O3", "-march=native", "-std=gnu11", "-fno-fast-math", "-ffp-contract=fast",
        "-fno-tree-vectorize", "-fno-unroll-loops", "-fcommon")


class Checks:
    def __init__(self, opts):
        self.opts = opts
        self.out = opts.out.resolve()
        self.out.mkdir(parents=True, exist_ok=True)
        self.log_lock = Lock()
        self.commands = self.out / "commands.txt"
        self.commands.write_text("")
        self.llvm = opts.ara / "install/riscv-llvm"
        self.spike = opts.ara / "install/riscv-isa-sim/bin/spike"
        self.runtime = opts.ara / "apps/riscv-tests/benchmarks/common"
        # riscv-tests syscalls provide printf directly.
        (self.out / "printf.h").write_text("#include <stdio.h>\n")
        self.env = dict(os.environ, PATH=f"{self.spike.parent}{os.pathsep}{os.environ['PATH']}")
        self.flags = (
            self.llvm / "bin/clang", f"--sysroot={self.llvm / 'riscv64-unknown-elf'}",
            "-O3", "-std=gnu11", "-fno-fast-math", "-ffp-contract=off", "-fcommon",
            "-fno-vectorize", "-fno-slp-vectorize", "-fno-unroll-loops", "-mno-implicit-float",
            "-mno-relax", "-mcmodel=medany", "-ffunction-sections", "-fdata-sections",
            f"-I{self.out}", f"-I{self.runtime}", f"-I{opts.ara / 'apps/common'}",
            "-fno-builtin-printf", "-Wno-unknown-pragmas",
        )

    def run(self, args, log):
        cmd = [str(arg) for arg in args]
        with self.log_lock, self.commands.open("a") as stream:
            stream.write(shlex.join(cmd) + " > " + shlex.quote(str(log)) + " 2>&1\n")
        with log.open("w") as stream:
            result = subprocess.run(cmd, stdout=stream, stderr=subprocess.STDOUT, env=self.env, timeout=3600)
        if result.returncode:
            raise RuntimeError(f"exit {result.returncode} in {log}\n{log.read_text()[-2500:]}")
        return log.read_text()

    def host_objects(self, cell, work):
        macros = [f"-D{name}" for name in REF_NAMES[cell.path]]
        self.run([*HOST, *macros, "-c", OLD_FLOW / cell.path / "scalar.c", "-o", work / "ref.o"],
                 work / "ref.log")

    def host(self, cell):
        work = self.out / cell.path
        work.mkdir(parents=True, exist_ok=True)
        self.host_objects(cell, work)
        directory = ROOT / cell.path
        entry = ("-DCHECK_KERNEL=forward_relu",) if cell.path == "fwd/NHWC" else ()
        rows = []
        for source in ("scalar.c", "tiled.c"):
            binary = work / source.removesuffix(".c")
            self.run([*HOST, *entry, f"-DDATASETS={self.opts.datasets}", directory / source,
                      directory / "harness/check.c", work / "ref.o", "-lm", "-o", binary],
                     binary.with_suffix(".build.log"))
            output = self.run([binary], binary.with_suffix(".run.log"))
            rows.append(self.check(cell, source, "", output))
        return rows

    def compile_all(self, pair):
        cell, source = pair
        work = self.out / cell.path / source.parent
        work.mkdir(parents=True, exist_ok=True)
        self.run([*self.flags, "-march=rv64imafc_zve64f", "-mabi=lp64", "-c",
                  ROOT / cell.path / source, "-o", work / source.with_suffix(".o").name],
                 work / source.with_suffix(".log").name)
        return [(cell.path, str(source), "", "PASS", "rv64imafc_zve64f/lp64")]

    def build_runtime(self):
        for source in ("crt.S", "syscalls.c"):
            name = Path(source).stem
            self.run([*self.spike_flags, "-c", self.runtime / source, "-o", self.out / f"{name}.o"],
                     self.out / f"{name}.log")

    @property
    def spike_flags(self):
        return (*self.flags, "-march=rv64gcv", "-mabi=lp64d", "-DSPIKE=1")

    def spike_prepare(self, cell):
        work = self.out / cell.path
        work.mkdir(parents=True, exist_ok=True)
        directory = ROOT / cell.path
        harness = directory / "harness/check.c"
        self.host_objects(cell, work)
        self.run([*HOST, "-DCHECK_KERNEL=" + cell.tiled_entry, "-DDUMP_EXPECTED", "-DDATASETS=1",
                  harness, directory / "scalar.c", work / "ref.o", "-lm", "-o", work / "dump"],
                 work / "dump.build.log")
        output = self.run([work / "dump"], work / "dump.run.log")
        if "DUMP DONE" not in output:
            raise RuntimeError(f"no reference data for {cell.path}")
        output_bytes = bytes.fromhex("".join(line[2:] for line in output.splitlines() if line.startswith("X ")))
        count = 2 if cell.fused else 1
        for axis, extent in cell.domain:
            count *= H if axis == "t" else extent      # t: padded stream, the dump holds the dense H x H plane
            if axis == "t":
                count *= H
        if len(output_bytes) != count * 4:
            raise RuntimeError(f"{cell.path}: expected {count * 4} bytes, got {len(output_bytes)}")
        blob = work / "expected.bin"
        blob.write_bytes(output_bytes)
        asm = work / "expected.S"
        asm.write_text(f'.section .rodata.expected,"a"\n.balign 64\n'
                       f'.globl host_expected\nhost_expected:\n.incbin "{blob}"\n')
        self.run([*self.spike_flags, "-c", asm, "-o", work / "expected.o"], work / "expected.log")
        self.run([*self.spike_flags, "-DHOST_EXPECTED", "-DDATASETS=1", "-c", harness, "-o", work / "h.o"],
                 work / "h.log")
        if cell.path in FULL_TAP_CELLS:
            tolerant = work / "check_tolerance.c"
            tolerant.write_text(tolerance_harness(cell, harness))
            self.run([*self.spike_flags, "-DHOST_EXPECTED", "-DDATASETS=1", f"-I{harness.parent}", "-c", tolerant,
                      "-o", work / "h_tolerance.o"], work / "h_tolerance.log")

    def spike_check(self, job):
        cell, source, vlens = job
        work = self.out / cell.path
        name = Path(source).stem
        binary = work / f"{name}.elf"
        self.run([*self.spike_flags, "-fuse-ld=lld", "-static", "-nostartfiles", "-nostdlib",
                  f"-T{self.runtime / 'test.ld'}", "-Wl,--gc-sections", self.out / "crt.o",
                  self.out / "syscalls.o", work / "h.o", work / "expected.o", ROOT / cell.path / source,
                  "-o", binary], work / f"{name}.build.log")
        if cell.path in FULL_TAP_CELLS and FULL_TAPS in name:
            # v2 change 3: the 9 taps inside the channel MAC sum each output in (channel, r, s) order instead of
            # the (r, s, channel) order of the reference, so the board harness (bitwise) reports rounding
            # differences. Spike checks these kernels against the same reference with a rounding bound.
            self.run([*self.spike_flags, "-fuse-ld=lld", "-static", "-nostartfiles", "-nostdlib",
                      f"-T{self.runtime / 'test.ld'}", "-Wl,--gc-sections", self.out / "crt.o",
                      self.out / "syscalls.o", work / "h_tolerance.o", work / "expected.o", ROOT / cell.path / source,
                      "-o", binary], work / f"{name}.build.log")
        rows = []
        for vlen in vlens:
            output = self.run([self.spike, "-m512", "--isa=rv64gcv", f"--varch=vlen:{vlen},elen:64",
                               binary], work / f"{name}.{vlen}.run.log")
            rows.append(self.check(cell, source, vlen, output))
        return rows

    def check(self, cell, source, vlen, output):
        if "CHECK PASS" not in output:
            raise RuntimeError(f"{cell.path} {source} {vlen}\n{output}")
        details = "; ".join(" ".join(re.findall(r"\b(?:data|bad|bad_O|bad_R|max_error|max_ratio)=\S+", line))
                            for line in output.splitlines() if line.startswith("RESULT "))
        print(cell.path, source, vlen, "PASS", flush=True)
        return cell.path, source, vlen, "PASS", details


def variants(cell):
    with (ROOT / cell.path / "measurements.csv").open(newline="") as stream:
        return list(csv.DictReader(stream))


def spike_jobs(cells, vlens):
    for cell in cells:
        yield cell, "simple.c", vlens
        for mode in cell.modes:
            # Exercise multi-strip and cleanup paths when the selected schedule has them.
            for vlen in (min(vlens), max(vlens)):
                candidates = [row for row in variants(cell)
                              if row["schedule"] == mode and str(vlen) in row["maximal_vlens"].split()]
                if candidates:
                    row = max(candidates, key=lambda x: (int(x["uv"]), int(x["vector_registers"])))
                    yield cell, row["source"], (vlen,)


def sample_jobs(cells, vlens, fraction):
    """simple.c at every VLEN, plus max(1, round(fraction * variants)) random variants per cell at one VLEN of
    their maximal_vlens (same rule and seed as the board builder's Spike sample)."""
    rnd = random.Random(20261203)
    for cell in cells:
        yield cell, "simple.c", vlens
        rows = [row for row in variants(cell) if row["source"] != "simple.c"]
        for row in rnd.sample(rows, min(len(rows), max(1, round(len(rows) * fraction)))):
            choices = [int(v) for v in row["maximal_vlens"].split()] or list(vlens)
            yield cell, row["source"], (rnd.choice(choices),)


def strip_paths(span, vlmax, strips, uniform):
    """Output strip groups that output_strips() runs for one span: main block, power-of-two cleanup, partial tail."""
    vl, avl, paths = min(vlmax, span), span, []
    if avl >= strips * vl:
        paths.append(("main", strips))
        avl %= strips * vl
    for count in (1 << bit for bit in reversed(range((strips - 1).bit_length()))):
        if avl >= count * vl:
            paths.append(("cleanup", count))
            avl -= count * vl
    if not uniform and avl > 0:
        paths.append(("tail", 1))
    return paths


def epilogue(trips, step):
    """Operands left for the epilogue of a double-buffered loop of `trips` terms."""
    var = 0
    while var + step < trips:
        var += step
    return trips - var


def coverage_features(cell, plan, row, vlen):
    """Code paths of one variant at one VLEN (generate_unrolls.CoalescedEmitter)."""
    mode, lmul = row["schedule"], int(row["lmul"])
    names = [key for key in row if key.startswith("u") and row[key] not in ("", None)]
    axes, (vector, span) = geometry(cell, plan.tiles)
    factors = [int(row["u" + name]) for name, _, _ in axes] + [int(row["uv"])]
    vlmax = vlen * lmul // 32
    features = {("mode", mode, lmul)}
    for (name, _, extent), factor in zip(axes, factors):
        if factor > extent:
            features.add(("short_tile", mode, name))
        elif extent % factor:
            features.add(("block_tail", mode, name))
    strips = factors[-1]
    if cell.horizontal:
        vl = min(vlmax, span)
        chunks = -(-span // vl)
        features.add(("banks", mode, "complete" if chunks % strips == 0 else "incomplete"))
        if span % vl:
            features.add(("short_last_chunk", mode))
        return features
    uniform = cell.path not in T_TILE and (span & (span - 1)) == 0
    spans = [min(T_TILE[cell.path], span - t) for t in range(0, span, T_TILE[cell.path])] if cell.path in T_TILE else [span]
    rows_per_strip = 1
    if cell.dweights and cell.layout != "NHWC":       # Pluto-order dW NCHW: one operand row per (c, r)
        rows_per_strip = factors[1] * factors[2]
    trips = {"fwd/NHWC": C, "fwd_fused_conv_relu/NHWC": C, "dInput/NHWC": K}.get(cell.path, H)
    for each in sorted(set(spans)):
        for kind, length in strip_paths(each, vlmax, strips, uniform):
            features.add((kind, mode, length if kind != "tail" else 1))
            operands = length * rows_per_strip
            if mode == "db":
                step = 1 if operands % 2 == 0 else 2
                features.add(("db_step", step, epilogue(trips, step)))
            if mode == "sp":
                features.add(("sp_rows", "even" if operands % 2 == 0 else "odd"))
    return features


def coverage_jobs(cells, vlens, out):
    """simple.c at every VLEN, plus a greedy set of (variant, VLEN) pairs that runs every code path of the new
    emitters at least once (modes x LMUL, block tails, short tiles, main/cleanup/tail strips, double-buffer steps and
    epilogues, sp row parity, horizontal bank shapes). fwd/FLAT keeps the original emitters: one random variant per
    mode at one of its VLENs. Writes coverage.tsv with the paths of each pick."""
    rnd = random.Random(20261210)
    picked = []
    for cell in cells:
        yield cell, "simple.c", vlens
        rows = [row for row in variants(cell) if row["source"] != "simple.c"]
        if cell.path == "fwd/FLAT":
            for mode in cell.modes:
                options = [row for row in rows if row["schedule"] == mode]
                row = rnd.choice(options)
                vlen = rnd.choice([int(v) for v in row["maximal_vlens"].split()])
                picked.append((cell.path, row["source"], vlen, "original emitter, one per mode"))
                yield cell, row["source"], (vlen,)
            continue
        plan = plan_cell(cell)
        candidates = {(row["source"], vlen): coverage_features(cell, plan, row, vlen)
                      for row in rows for vlen in (int(v) for v in row["maximal_vlens"].split())}
        universe = set().union(*candidates.values()) if candidates else set()
        covered = set()
        while covered != universe:
            key = max(sorted(candidates), key=lambda k: len(candidates[k] - covered))
            new = candidates[key] - covered
            covered |= new
            picked.append((cell.path, key[0], key[1], " ".join(sorted("/".join(map(str, f)) for f in new))))
            yield cell, key[0], (key[1],)
    with (out / "coverage.tsv").open("w", newline="") as stream:
        writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
        writer.writerow(("cell", "source", "vlen", "new_paths"))
        writer.writerows(picked)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mode", choices=("host", "compile", "spike"))
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--ara", type=Path, default=Path.home() / "ara")
    parser.add_argument("--cell", action="append", choices=[cell.path for cell in CELLS])
    parser.add_argument("--vlen", action="append", type=int, default=[])
    parser.add_argument("--datasets", type=int, default=3)
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--sample", type=float, help="spike: simple.c at every VLEN + this fraction of the variants")
    parser.add_argument("--coverage", action="store_true",
                        help="spike: simple.c at every VLEN + variants that cover every code path of the emitters")
    opts = parser.parse_args()
    checks = Checks(opts)
    cells = tuple(cell for cell in CELLS if not opts.cell or cell.path in opts.cell)
    with ThreadPoolExecutor(max_workers=opts.jobs) as pool:
        if opts.mode == "host":
            results = pool.map(checks.host, cells)
        elif opts.mode == "compile":
            results = pool.map(checks.compile_all,
                               ((cell, Path(row["source"])) for cell in cells for row in variants(cell)))
        else:
            checks.build_runtime()
            list(pool.map(checks.spike_prepare, cells))
            grouped = {}
            vlens = tuple(opts.vlen or [512, 1024, 2048, 4096])
            if opts.coverage:
                jobs = coverage_jobs(cells, vlens, checks.out)
            elif opts.sample:
                jobs = sample_jobs(cells, vlens, opts.sample)
            else:
                jobs = spike_jobs(cells, vlens)
            for cell, source, vlens in jobs:
                grouped.setdefault((cell, source), set()).update(vlens)
            results = pool.map(checks.spike_check,
                               ((cell, source, sorted(vlens)) for (cell, source), vlens in grouped.items()))
        count = 0
        with (checks.out / "results.tsv").open("w", newline="") as stream:
            writer = csv.writer(stream, delimiter="\t", lineterminator="\n")
            writer.writerow(("cell", "source", "vlen", "status", "details"))
            for rows in results:
                writer.writerows(rows)
                stream.flush()
                count += len(rows)
    print(f"{count} checks passed")


if __name__ == "__main__":
    main()
