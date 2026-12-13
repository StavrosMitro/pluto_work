#!/usr/bin/env python3
"""Verify the non-convolution flow on the host and cross-compile its RVV sources."""

import argparse
from concurrent.futures import ThreadPoolExecutor
import csv
import os
from pathlib import Path
import re
import subprocess
from tempfile import TemporaryDirectory

from study import flow


def checked(command, *, env=None, timeout=180):
    p = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, env=env, timeout=timeout)
    if p.returncode:
        raise RuntimeError(f"{' '.join(map(str, command))}\n{p.stdout}")
    return p.stdout


def host(cell, source):
    with TemporaryDirectory(prefix="nonconv-host-") as work:
        exe = f"{work}/check"
        checked(["cc", "-O2", "-fcommon", "-ffp-contract=fast", "-fno-fast-math",
                 str(cell / "harness/check.c"), str(cell / source), "-lm", "-o", exe])
        report = checked([exe])
        results = re.findall(r"^RESULT .*?\bbad=(\d+)", report, re.M)
        if results != ["0"] * 3:
            raise RuntimeError(f"{cell}/{source}: {report}")


class RvvChecks:
    def __init__(self, ara, work):
        self.compiler = ara / "install/riscv-llvm/bin/clang"
        self.sysroot = ara / "install/riscv-llvm/riscv64-unknown-elf"
        self.spike = ara / "install/riscv-isa-sim/bin/spike"
        self.runtime = ara / "apps/riscv-tests/benchmarks/common"
        self.headers = ara / "apps/common"
        self.work = work
        self.base = [self.compiler, f"--sysroot={self.sysroot}", "-O3", "-fno-fast-math", "-ffp-contract=off",
                     "-fcommon", "-mno-relax", "-mcmodel=medany", "-fno-vectorize", "-fno-slp-vectorize",
                     "-fno-unroll-loops", "-mno-implicit-float", "-fno-builtin-printf",
                     "-ffunction-sections", "-fdata-sections", "-std=gnu11"]

    def compile_rvv(self, path):
        checked([*self.base, "-march=rv64imafc_zve64f", "-mabi=lp64", "-c", "-o", "/dev/null", path])

    @property
    def spike_flags(self):
        return [*self.base, "-march=rv64gcv", "-mabi=lp64d", "-DSPIKE=1",
                f"-I{self.work}", f"-I{self.runtime}", f"-I{self.headers}"]

    def build_runtime(self):
        (self.work / "printf.h").write_text("#include <stdio.h>\n")
        for source in ("crt.S", "syscalls.c"):
            checked([*self.spike_flags, "-c", self.runtime / source, "-o", self.work / (source + ".o")])

    def reference(self, manifest, directory):
        cell = manifest.parent
        if not cell.parts[-3].startswith("fc") or cell.parts[-2] == "update":
            return None
        exe = directory / "dump"
        checked(["cc", "-O2", "-fcommon", "-ffp-contract=fast", "-fno-fast-math",
                 "-DDUMP_EXPECTED", "-DDATASETS=1", cell / "harness/check.c", cell / "scalar.c", "-o", exe])
        report = checked([exe])
        if "DUMP DONE" not in report:
            raise RuntimeError(f"reference dump failed for {cell}")
        data = directory / "expected.bin"
        data.write_bytes(bytes.fromhex("".join(line[2:] for line in report.splitlines() if line.startswith("X "))))
        asm = directory / "expected.S"
        asm.write_text(f'.section .rodata.expected,"a"\n.balign 64\n'
                       f'.globl host_expected\nhost_expected:\n.incbin "{data}"\n')
        return asm

    def spike_cell(self, manifest, baselines_only=False):
        cell = manifest.parent
        with manifest.open() as stream:
            rows = {row["variant"]: row for row in csv.DictReader(stream)}
        samples = [(rows["simple"], 1024)]
        if cell.parts[-2] == "update" or baselines_only:
            samples = [(rows["simple"], vlen) for vlen in (512, 1024, 2048, 4096)]
        elif cell.parts[-3].startswith("fc"):
            for mode in ("reuse", "db"):
                candidates = [row for name, row in rows.items()
                              if name != "simple" and row["schedule"] == mode and "2048" in row["maximal_vlens"].split()]
                if candidates:
                    samples.append((max(candidates, key=lambda row: int(row["ur"])), 2048))
        else:
            test_vlen = 512 if cell.parts[-3].startswith("relu") or "_to_" in cell.name else 4096
            candidates = [row for name, row in rows.items()
                          if name != "simple" and str(test_vlen) in row["maximal_vlens"].split()]
            if candidates:
                samples.append((max(candidates, key=lambda row: (int(row.get("uv") or 0),
                                                                 int(row["vector_registers"]))), test_vlen))
        with TemporaryDirectory(prefix="cell-", dir=self.work) as scratch:
            directory = Path(scratch)
            expected = self.reference(manifest, directory)
            env = dict(os.environ, PATH=f"{self.spike.parent}{os.pathsep}{os.environ['PATH']}")
            library = self.sysroot / "lib/rv64imafdc/lp64d"
            for row, vlen in samples:
                datasets = 1 if expected else 3
                reference = ["-DHOST_EXPECTED", expected] if expected else []
                elf = directory / "check.elf"
                checked([*self.spike_flags, "-fuse-ld=lld", "-static", "-nostartfiles", "-nostdlib",
                         f"-T{self.runtime / 'test.ld'}", "-Wl,--gc-sections", self.work / "crt.S.o",
                         self.work / "syscalls.c.o", f"-DDATASETS={datasets}", *reference,
                         cell / "harness/check.c", cell / row["source"], f"-L{library}", "-lm", "-lc", "-o", elf])
                report = checked([self.spike, "-m512", "--isa=rv64gcv", f"--varch=vlen:{vlen},elen:64", elf],
                                 env=env, timeout=1200)
                results = re.findall(r"^RESULT .*?\bbad=(\d+)", report, re.M)
                if results != ["0"] * datasets:
                    raise RuntimeError(f"{cell}/{row['source']} VLEN={vlen}: {report}")
                print(f"{cell.parts[-3:]}/{row['variant']} VLEN={vlen} PASS", flush=True)
            return len(samples)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--jobs", type=int, default=8)
    parser.add_argument("--family", choices=("conv", "fc", "operators"), action="append")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--updates", action="store_true", help="check the per-layer SGD kernels")
    group.add_argument("--batchnorm-baselines", action="store_true", help="check the hand-tuned BatchNorm simple.c files")
    parser.add_argument("--ara", type=Path, default=Path.home() / "ara")
    parser.add_argument("stage", choices=("host", "compile", "spike", "all"))
    args = parser.parse_args()
    families = args.family or (("conv", "fc", "operators") if args.updates else ("fc", "operators"))
    manifests = [manifest for family in families
                 for manifest in sorted((flow(family) / "minivggnet").glob("*/*/*/measurements.csv"))
                 if (manifest.parent.parent.name == "update") == args.updates]
    if args.batchnorm_baselines:
        manifests = [path for path in manifests if path.parts[-4].startswith("bn")]
    with TemporaryDirectory(prefix="nonconv-rvv-") as work, ThreadPoolExecutor(max_workers=args.jobs) as pool:
        rvv = RvvChecks(args.ara, Path(work))
        if args.stage in ("host", "all"):
            tests = [(manifest.parent, source) for manifest in manifests for source in ("scalar.c", "tiled.c")]
            list(pool.map(lambda test: host(*test), tests))
            print(f"Host: {len(tests)}/{len(tests)} scalar and tiled cases, 3 datasets each", flush=True)
        if args.stage in ("compile", "all"):
            sources = []
            for path in manifests:
                with path.open() as stream:
                    sources.extend(path.parent / row["source"] for row in csv.DictReader(stream)
                                   if not args.batchnorm_baselines or row["variant"] == "simple")
            list(pool.map(rvv.compile_rvv, sources))
            print(f"RVV: {len(sources)}/{len(sources)} cross-compiles", flush=True)
        if args.stage in ("spike", "all"):
            rvv.build_runtime()
            print(f"Spike: {sum(pool.map(lambda p: rvv.spike_cell(p, args.batchnorm_baselines), manifests))} checks passed",
                  flush=True)


if __name__ == "__main__":
    main()
