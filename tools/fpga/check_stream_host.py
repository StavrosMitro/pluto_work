#!/usr/bin/env python3
"""Check selected generated stream kernels with scalar RVV operations on the host.

Uses the existing dse/main.c integer reference and both datasets, compiled at
gcc -O0. This checks generated loop/index/bias semantics, not RVV hardware.
Artifacts and compiler/test output are preserved under fpga/host_checks/.
"""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'tools/fpga'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import argparse
import datetime
from pathlib import Path
import re
import resource
from workspace_paths import subprocess
from zoneinfo import ZoneInfo


HERE = _ws.resource(_workspace_root / 'tools/fpga')
DSE = _ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/FLAT')


def scalarize(source):
    source = re.sub(r'#include "(?:\.\./)+dse\.h"', '#include "dse.h"', source)
    source = source.replace("  size_t avl, vl;", "  size_t avl, vl;\n  float host_v[32][2048];")
    lines = []
    for line in source.splitlines():
        if "asm volatile" not in line:
            lines.append(line)
            continue
        instruction = line.strip().replace(' : "memory");', ');')
        m = re.fullmatch(r'asm volatile\("vsetvli %0, %1, e" SEWS ", m(\d), ta, ma" : "=r"\(vl\) : "r"\(avl\)\);', instruction)
        if m:
            lines.append(f"vl = avl < HOST_VLEN / 32 * {m[1]} ? avl : HOST_VLEN / 32 * {m[1]};")
            continue
        m = re.fullmatch(r'asm volatile\("v(l|s)e" SEWS "\.v v(\d+), \(%0\)" :: "r"\((.*)\)\);', instruction)
        if m:
            op = (f"host_v[{m[2]}][host_j] = host_ptr[host_j]" if m[1] == "l"
                  else f"host_ptr[host_j] = host_v[{m[2]}][host_j]")
            lines.append(f"{{ float *host_ptr = {m[3]}; for (size_t host_j=0; host_j<vl; ++host_j) {op}; }}")
            continue
        m = re.fullmatch(r'asm volatile\("vfmv\.v\.f v(\d+), %0" :: "f"\((.*)\)\);', instruction)
        if m:
            lines.append(f"for (size_t host_j=0; host_j<vl; ++host_j) host_v[{m[1]}][host_j] = {m[2]};")
            continue
        m = re.fullmatch(r'asm volatile\("vmv\.v\.v v(\d+), v(\d+)"\);', instruction)
        if m:
            lines.append(f"for (size_t host_j=0; host_j<vl; ++host_j) host_v[{m[1]}][host_j] = host_v[{m[2]}][host_j];")
            continue
        m = re.fullmatch(r'asm volatile\("vfmacc\.vf v(\d+), %0, v(\d+)" :: "f"\((.*)\)\);', instruction)
        if m:
            lines.append(f"for (size_t host_j=0; host_j<vl; ++host_j) host_v[{m[1]}][host_j] += ({m[3]}) * host_v[{m[2]}][host_j];")
            continue
        m = re.fullmatch(r'asm volatile\("vfslide1down\.vf v(\d+), v(\d+), %0" :: "f"\((.*)\)\);', instruction)
        if m:
            lines.append(f"{{ float host_tail = {m[3]}; for (size_t host_j=0; host_j+1<vl; ++host_j) host_v[{m[1]}][host_j] = host_v[{m[2]}][host_j+1]; host_v[{m[1]}][vl-1] = host_tail; }}")
            continue
        raise ValueError(f"Unsupported inline assembly: {instruction}")
    return "\n".join(lines) + "\n"


def memory_limit():
    resource.setrlimit(resource.RLIMIT_AS, (2_000_000_000, 2_000_000_000))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("names", nargs="+")
    ap.add_argument("--vlen", type=int, default=2048, choices=(128, 256, 512, 1024, 2048, 4096, 8192))
    args = ap.parse_args()
    entries = {}
    for table in ("kernels_pluto.c", "kernels.c"):
        for line in (_ws.resource(DSE / table)).read_text().splitlines():
            m = re.match(r'\s*\{"(\w+)",', line)
            if m:
                entries[m[1]] = line
    if any(name not in entries for name in args.names) or len(set(args.names)) != len(args.names):
        ap.error("provide distinct kernel names from the dse tables")
    stamp = datetime.datetime.now(ZoneInfo("Europe/Athens")).strftime("%Y%m%d_%H%M%S_%f")
    out = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/host_checks') / stamp)
    out.mkdir(parents=True)
    main_c = (_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/FLAT/main.c')).read_text()
    main_c = main_c.replace('asm volatile("fence; csrr %0, cycle" : "=r"(c));', 'c = 0;')
    main_c = re.sub(r'asm volatile\("vsetvli %0, zero, e" SEWS ", m(\d), ta, ma" : "=r"\(v(\d)\)\);',
                    lambda m: f"v{m[2]} = HOST_VLEN / 32 * {m[1]};", main_c)
    if "asm volatile" in main_c:
        raise ValueError("Untranslated inline assembly in main.c")
    (_ws.resource(out / "main.c")).write_text(main_c)
    for name in args.names:
        source_dir = "kernels_pluto" if name.startswith("p_") else "kernels"
        (_ws.resource(out / f"{name}.c")).write_text(scalarize((_ws.resource(_ws.resource(DSE / source_dir) / f"{name}.c")).read_text()))
    table = ['#include "dse.h"']
    table += [f"void dse_{name}(void);" for name in args.names]
    table += ["const dse_kernel_t dse_pluto_kernels[] = {"]
    table += [entries[name] for name in args.names]
    table += ["};", f"const int dse_num_pluto_kernels = {len(args.names)};",
              "const dse_kernel_t dse_gen_kernels[1] = {{0}};", "const int dse_num_gen_kernels = 0;"]
    (_ws.resource(out / "tables.c")).write_text("\n".join(table) + "\n")
    command = ["gcc", "-O0", "-std=gnu99", "-DARA_LINUX=1", "-DSEW=32",
               f"-DHOST_VLEN={args.vlen}", "-I", str(DSE), "-o", str(_ws.resource(out / "check"))]
    command += [str(p) for p in sorted(_ws.glob_paths(out, "*.c"))]
    (_ws.resource(out / "command.txt")).write_text("\n".join(command) + "\n")
    with (_ws.resource(out / "build.log")).open("w") as log:
        subprocess.run(command, stdout=log, stderr=subprocess.STDOUT, check=True,
                       preexec_fn=memory_limit, timeout=120)
    result = subprocess.run([str(_ws.resource(out / "check"))], capture_output=True, text=True,
                            preexec_fn=memory_limit, timeout=120)
    (_ws.resource(out / "result.log")).write_text(result.stdout + result.stderr)
    print(result.stdout, end="")
    print(f"Artifacts: {out}")
    raise SystemExit(result.returncode)


if __name__ == "__main__":
    main()
