#!/usr/bin/env python3
"""Live, diagnostic-only tracing of original flat kernel instruction addresses.

Stages the original production image, redirects only its function table pointers
to scalar trampolines in unused DDR, and verifies all injected bytes over JTAG.
Each trampoline flushes a progress mailbox before jumping to its original kernel.
This changes cache state and timing: output is NOT a benchmark ranking input.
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
import hashlib
import json
from pathlib import Path
import re
import struct
from workspace_paths import subprocess
import time

from probe_flat import HERE, NM, XSDB, board_step

ARA = _ws.resource(Path('/home/stavros/ara'))
BASE = 0x4F000000


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('tag', choices=('L4_V512', 'L2_V256', 'L4_V2048'))
    ap.add_argument('--stall-seconds', type=int, default=30)
    ap.add_argument('--first-one', action='store_true', help='validate tracing on the first kernel only')
    args = ap.parse_args()
    name = 'flat_trace_first' if args.first_one else 'flat_trace'
    stem = f'{args.tag}_{name}'
    directory = _ws.resource(_ws.resource(_workspace_root / 'conv/minivggnet/_shared/fwd/NCHWc/out_of_plan/flat_trace_20261015') / stem)
    directory.mkdir(parents=True, exist_ok=True)
    image = (_ws.resource(_workspace_root / 'artifacts/conv/fpga/bin/flat_conv1_2.fpga.bin')).read_bytes()
    expected = hashlib.md5(image).hexdigest()
    symbols = {f[2]: int(f[0], 16) for line in subprocess.check_output(
        [NM, '-n', str(_ws.resource(_workspace_root / 'artifacts/conv/fpga/bin/flat_conv1_2.elf'))], text=True).splitlines()
        if len(f := line.split()) == 3}
    names, functions, tables = [], [], []
    for table, count in (('dse_pluto_kernels', 397), ('dse_gen_kernels', 71)):
        address = symbols[table]
        content = bytearray(image[address - 0x40000000:address - 0x40000000 + count * 48])
        for i in range(count):
            pointer, fn = struct.unpack_from('<QQ', content, i * 48)
            start = pointer - 0x40000000
            names.append(image[start:image.index(b'\0', start)].decode())
            functions.append(fn)
        tables.append((table, address, content))
    assembly = ['.option norvc', '.option norelax', '.section .text', '.balign 64']
    for index, fn in enumerate(functions):
        assembly += [f'.global trace_{index}', f'trace_{index}:',
                     f'li t3, {index}', f'li t4, 0x{fn:X}', 'j trace_dispatch']
    assembly += ['.balign 64', '.global trace_dispatch', 'trace_dispatch:',
                 'li t0, 0x50000090', 'lw t1, 4(t0)', 'addi t1, t1, 1',
                 'sw t3, 0(t0)', 'sw t1, 4(t0)', 'sd t4, 8(t0)', 'fence rw, rw',
                 'li t0, 0x03001000', 'li t6, 0', 'j .Lpoll',
                 # First visit warms the poll/return instruction cache line
                 # before isolating the LLC port during the actual flush.
                 '.Lflush:', 'lw t2, 0x28(t0)', 'li t1, 1', 'sll t1, t1, t2',
                 'addi t1, t1, -1', 'sw t1, 8(t0)', 'sw zero, 12(t0)',
                 'li t6, 1', 'li t1, 1', 'sw t1, 16(t0)',
                 '.Lpoll:', 'lw t1, 8(t0)', 'bnez t1, .Lpoll',
                 'beqz t6, .Lflush', 'jr t4']
    source = _ws.resource(directory / 'trace.S')
    source.write_text('\n'.join(assembly) + '\n')
    obj, elf, binary = [_ws.resource(directory / ('trace.' + suffix)) for suffix in ('o', 'elf', 'bin')]
    subprocess.run([str(_ws.resource(ARA / 'install/riscv-llvm/bin/clang')), '-march=rv64imac', '-mabi=lp64',
                    '-mno-relax', '-c', str(source), '-o', str(obj)], check=True)
    subprocess.run([str(_ws.resource(ARA / 'install/riscv-llvm/bin/ld.lld')), '-m', 'elf64lriscv', '--no-relax',
                    f'-Ttext=0x{BASE:X}', '-e', 'trace_dispatch', str(obj), '-o', str(elf)], check=True)
    subprocess.run([str(_ws.resource(ARA / 'install/riscv-llvm/bin/llvm-objcopy')), '-O', 'binary', str(elf), str(binary)], check=True)
    trace_symbols = {f[2]: int(f[0], 16) for line in subprocess.check_output(
        [NM, '-n', str(elf)], text=True).splitlines() if len(f := line.split()) == 3}
    uploads = [('trace_code', BASE, binary.read_bytes())]
    index = 0
    for table, address, content in tables:
        for i in range(len(content) // 48):
            struct.pack_into('<Q', content, i * 48 + 8, trace_symbols[f'trace_{index}'])
            index += 1
        uploads.append((table, address, bytes(content)))
    subprocess.run(['bash', str(_ws.resource(_workspace_root / 'tools/fpga/run_board.sh')), 'program', args.tag], check=True)
    remote = f'/mnt/sd/conv/results/{stem}.txt'
    staged = f'TRACE_STAGED_{stem}'
    board = board_step('md5sum /mnt/sd/conv/flat_conv1_2.fpga.bin; '
                       'sh /mnt/sd/k4_app_prep.sh /mnt/sd/conv/flat_conv1_2.fpga.bin '
                       f'> {remote}.prep 2>&1; '
                       f"grep -E 'LOAD_EXIT|K4_APP_PREP_DONE|FATAL' {remote}.prep; "
                       'echo TRACE_RESET=$(cat /sys/class/gpio/gpio412/value); '
                       f'echo {staged}', staged, 60)
    if (f'{expected}  /mnt/sd/conv/flat_conv1_2.fpga.bin' not in board
            or 'LOAD_EXIT=0 ' not in board or 'K4_APP_PREP_DONE' not in board
            or '\nTRACE_RESET=1\n' not in board):
        raise SystemExit('Trace staging/reset validation failed')
    tcl = ['connect -url tcp:127.0.0.1:3121', 'targets 5']
    checks = []
    for label, address, content in uploads:
        patch, readback = _ws.resource(directory / f'{label}.bin'), _ws.resource(directory / f'{label}.readback.bin')
        patch.write_bytes(content)
        assert len(content) % 4 == 0
        tcl += [f'mwr -force -bin -file {{{patch}}} 0x{address:X} {len(content)//4}',
                f'mrd -force -bin -file {{{readback}}} 0x{address:X} {len(content)//4}']
        checks.append((readback, content))
    if args.first_one:
        tcl += [f"mwr -force 0x{symbols['dse_num_pluto_kernels']:X} 1",
                f"mwr -force 0x{symbols['dse_num_gen_kernels']:X} 0"]
    tcl.append('disconnect')
    script = _ws.resource(directory / 'inject.tcl')
    script.write_text('\n'.join(tcl) + '\n')
    with (_ws.resource(directory / 'inject.log')).open('w') as f:
        subprocess.run([XSDB, '-no-ini', str(script)], stdout=f, stderr=subprocess.STDOUT, check=True)
    for readback, content in checks:
        if readback.read_bytes() != content:
            raise SystemExit('Trace JTAG readback mismatch; core remains reset')
    log = _ws.resource(_workspace_root / 'results/conv/fpga/logs/screen.log')
    offset = log.stat().st_size
    end = f'TRACE_END_{stem}'
    command = (f'sh /mnt/sd/k4_app_poll.sh 600; /mnt/sd/conv/condump > {remote}; '
               'echo 1 > /sys/class/gpio/gpio412/value; sync; '
               f'echo {end}\r')
    subprocess.run(['screen', '-S', 'board', '-X', 'stuff', command], check=True)
    monitor = _ws.resource(directory / 'monitor.tcl')
    monitor.write_text('connect -url tcp:127.0.0.1:3121\ntargets 5\n'
                       'puts [mrd -force 0x50000090 4]\nputs [mrd -force 0x5FFFF010]\ndisconnect\n')
    snapshots = []
    last_count, changed = -1, time.monotonic()
    aborted = False
    deadline = time.monotonic() + 660
    while time.monotonic() < deadline:
        data = log.read_bytes()[offset:].replace(b'\r', b'').decode(errors='replace')
        if re.search(r'^' + end + r'$', data, re.M):
            break
        output = subprocess.check_output([XSDB, '-no-ini', str(monitor)], text=True)
        words = {int(a, 16): int(v, 16) for a, v in re.findall(r'(?m)^([0-9A-Fa-f]{8}):\s+([0-9A-Fa-f]{8})', output)}
        count, kernel = words[0x50000094], words[0x50000090]
        snapshot = dict(elapsed=round(time.monotonic() - (deadline - 660)), calls=count,
                        kernel_index=kernel, kernel=names[kernel] if kernel < len(names) else 'unknown',
                        sentinel=f'0x{words[0x5FFFF010]:08X}')
        snapshots.append(snapshot)
        (_ws.resource(directory / 'progress.json')).write_text(json.dumps(snapshots, indent=2) + '\n')
        print('TRACE_PROGRESS ' + json.dumps(snapshot), flush=True)
        if count != last_count:
            last_count, changed = count, time.monotonic()
        if not aborted and words[0x5FFFF010] == 0xDEADDEAD and time.monotonic() - changed > args.stall_seconds:
            abort = ('connect -url tcp:127.0.0.1:3121; targets 5; '
                     'mwr -force 0x5FFFF010 0xAB0A0003; disconnect')
            subprocess.run([XSDB, '-no-ini', '-eval', abort], check=True)
            aborted = True
            print('TRACE_STALLED_OPERATOR_ABORT', flush=True)
        time.sleep(8)
    else:
        raise SystemExit('Trace wrapper did not return; inspect/reset board')
    output = subprocess.check_output([XSDB, '-no-ini', str(monitor)], text=True)
    words = {int(a, 16): int(v, 16) for a, v in re.findall(r'(?m)^([0-9A-Fa-f]{8}):\s+([0-9A-Fa-f]{8})', output)}
    kernel = words[0x50000090]
    snapshots.append(dict(elapsed=round(time.monotonic() - (deadline - 660)),
                          calls=words[0x50000094], kernel_index=kernel,
                          kernel=names[kernel] if kernel < len(names) else 'unknown',
                          sentinel=f'0x{words[0x5FFFF010]:08X}'))
    (_ws.resource(directory / 'progress.json')).write_text(json.dumps(snapshots, indent=2) + '\n')
    (_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs') / f'{stem}.board.txt')).write_text(board + data)
    subprocess.run(['python3', str(_ws.resource(_workspace_root / 'tools/fpga/fetch_results.py')), args.tag, name], check=True)
    text = (_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / f'{stem}.txt')).read_text()
    summary = re.search(r'^== (\d+) kernels, (\d+) PASS, (\d+) FAIL, reference (ok|WRONG) ==$', text, re.M)
    if summary:
        actual_names = re.findall(r'^(\w+) (?:PASS|FAIL) \d+ \d+ -?\d+$', text, re.M)
        if actual_names != names[:1 if args.first_one else len(names)]:
            raise SystemExit('Trace output kernel names differ from original table order')
    record = dict(tag=args.tag, binary='flat_conv1_2', original_binary_md5=expected,
                  operator_aborted=aborted, last_progress=snapshots[-1] if snapshots else None,
                  completed=bool(summary), passed=int(summary[2]) if summary else None,
                  failed=int(summary[3]) if summary else None,
                  note='All original kernel instruction addresses preserved; trace flush changes cache state and timings. Excluded from rankings.')
    (_ws.resource(directory / 'result.json')).write_text(json.dumps(record, indent=2) + '\n')
    print('TRACE_RESULT ' + json.dumps(record), flush=True)


if __name__ == '__main__':
    main()
