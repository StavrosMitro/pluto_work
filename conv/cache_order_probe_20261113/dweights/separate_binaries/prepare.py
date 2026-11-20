#!/usr/bin/env python3
"""Prepare four identical one-call images from the measured repeat4 image.

Only the kernel_count data word changes: no compilation, relinking or board I/O.
Host and Spike versions of the same one-word change are checked offline.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess

HERE = Path(__file__).resolve().parent
SOURCE = HERE.parent


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def save(path, data):
    path.write_text(json.dumps(data, indent=2) + '\n')


def call(command, log):
    with log.open('w') as output:
        subprocess.run(list(map(str, command)), stdout=output, stderr=subprocess.STDOUT,
                       check=True, timeout=1800)


def change_count(args, mode):
    source = SOURCE / 'build' / mode / ('check' if mode == 'host' else 'study.elf')
    directory = HERE / 'build' / mode
    directory.mkdir(parents=True, exist_ok=True)
    symbols = subprocess.check_output([args.llvm / 'llvm-nm', '-n', '-S', source], text=True)
    fields = [line.split() for line in symbols.splitlines() if line.split()[-1:] == ['kernel_count']]
    assert len(fields) == 1 and int(fields[0][1], 16) == 4
    address = int(fields[0][0], 16)
    original = source.read_bytes()
    assert original[:6] == b'\x7fELF\x02\x01'  # ELF64, little endian
    phoff = struct.unpack_from('<Q', original, 32)[0]
    entsize, count = struct.unpack_from('<HH', original, 54)
    assert entsize == 56
    offsets = []
    for i in range(count):
        kind, flags, offset, vaddr, paddr, filesz, memsz, align = struct.unpack_from(
            '<IIQQQQQQ', original, phoff + i * entsize)
        if kind == 1 and vaddr <= address and address + 4 <= vaddr + filesz:
            offsets.append(offset + address - vaddr)
    assert len(offsets) == 1
    offset = offsets[0]
    assert original[offset:offset + 4] == struct.pack('<I', 4)
    changed = bytearray(original)
    changed[offset:offset + 4] = struct.pack('<I', 1)
    assert [i for i, (a, b) in enumerate(zip(original, changed)) if a != b] == [offset]
    target = directory / source.name
    target.write_bytes(changed)
    target.chmod(0o755)
    record = dict(mode=mode, source_elf_sha256=sha(source), single_call_elf_sha256=sha(target),
                  kernel_count_address=address, elf_changed_byte_offset=offset,
                  old_count=4, new_count=1, changed_bytes=1)
    if mode != 'fpga':
        command = ([target] if mode == 'host' else [args.spike, '-m128', '--isa=rv64gcv_zfh',
                                                   '--varch=vlen:2048,elen:64', target])
        call(command, directory / 'result.log')
        text = (directory / 'result.log').read_text().replace('\r', '')
        assert 'MEASUREMENT case=conv1_1_flat_dweights N=32 DATASETS=1 count=1' in text
        results = re.findall(r'^RESULT kernel=(\d+) data=(\d+) total=(\d+) outputs=(\d+) bad=(\d+)$', text, re.M)
        assert len(results) == 1 and results[0][0:2] == ('0', '0') and results[0][3:] == ('864', '0')
        assert 'CHECK PASS' in text
        record.update(pass_check=True, invocations=1, outputs_checked=864)
        return record
    binary = directory / 'study.bin'
    call([args.llvm / 'llvm-objcopy', '-O', 'binary', target, binary], directory / 'objcopy.log')
    original_raw = (SOURCE / 'build/fpga/study.bin').read_bytes()
    new_raw = binary.read_bytes()
    assert len(new_raw) == len(original_raw)
    raw_offset = address - 0x40000000
    assert original_raw[raw_offset:raw_offset + 4] == struct.pack('<I', 4)
    assert new_raw[raw_offset:raw_offset + 4] == struct.pack('<I', 1)
    assert [i for i, (a, b) in enumerate(zip(original_raw, new_raw)) if a != b] == [raw_offset]
    manifest = json.loads((SOURCE / 'build/fpga/manifest.json').read_text())
    assert hashlib.sha256(original_raw).hexdigest() == manifest['binary_sha256']
    assert manifest['linked_kernel_definitions'] == 1
    files = HERE / 'binaries'
    files.mkdir(exist_ok=True)
    records = []
    for i in range(1, 5):
        path = files / ('%02d.bin' % i)
        shutil.copyfile(binary, path)
        assert sha(path) == sha(binary)
        records.append(dict(order=i, binary=str(path.relative_to(HERE)), sha256=sha(path),
                            md5=hashlib.md5(path.read_bytes()).hexdigest(), bytes=path.stat().st_size,
                            kernel_count=1, fpga_executed=False))
    startup = subprocess.check_output([args.llvm / 'llvm-objdump',
                  '--disassemble-symbols=reset_vector,_eoc', target], text=True)
    (directory / 'startup_and_exit.disasm.txt').write_text(startup)
    (directory / 'table.original.c').write_text((SOURCE / 'build/fpga/table.c').read_text())
    record.update(source_binary_sha256=manifest['binary_sha256'], binary_sha256=sha(binary),
                  raw_changed_byte_offset=raw_offset, byte_identical_outside_kernel_count=True,
                  kernel_text_symbol=manifest['kernel_text_symbol'], kernel_text_address=manifest['kernel_text_address'],
                  memory_symbols=manifest['memory_symbols'], files=records,
                  initialization_padding_and_packing_unchanged=True,
                  runtime_boot_and_exit_flush_unchanged=True, fpga_executed=False)
    save(HERE / 'manifest.json', record)
    return record


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--ara-root', type=Path, required=True)
    args = ap.parse_args()
    args.ara_root = args.ara_root.resolve()
    args.llvm = args.ara_root / 'install/riscv-llvm/bin'
    args.spike = args.ara_root / 'install/riscv-isa-sim/bin/spike'
    os.environ['PATH'] = str(args.spike.parent) + os.pathsep + os.environ.get('PATH', '')
    with ThreadPoolExecutor(max_workers=3) as executor:
        results = list(executor.map(lambda mode: change_count(args, mode), ['host', 'spike', 'fpga']))
    save(HERE / 'READY.json', dict(binaries=4, identical_binary_hashes=True,
         calls_per_binary=1, bitstream='L4_V2048', results=results,
         board_execution_by='user', fpga_executed=False, pl_programmed=False))
    print('READY: four identical one-call binaries; host/Spike PASS; no board actions')


if __name__ == '__main__':
    main()
