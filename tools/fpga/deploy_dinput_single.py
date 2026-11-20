#!/usr/bin/env python3
"""Install the verified single-kernel dInput SD package through reserved DDR.

Transfer a compressed archive in bounded PSU JTAG chunks, verify all hashes,
and install it only after complete extraction/verification. Keep CVA6 reset.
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

import datetime
import argparse
import hashlib
import json
from pathlib import Path
import re
from workspace_paths import subprocess
import tarfile

from deploy_uart_jtag import BASE, XSDB, step

HERE = _ws.resource(_workspace_root / 'tools/fpga')
ROOT = _ws.resource(_workspace_root / 'conv/minivggnet/_shared')
SUITE = _ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single')


def main():
    global SUITE
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--suite', choices=('dinput_n32_single', 'dinput_nhwc_taps', 'dinput_forward_unroll', 'dinput_n32_total', 'dweights_n32_total', 'dinput_n32_exhaustive', 'dweights_n32_exhaustive'), default='dinput_n32_single')
    SUITE = _ws.resource(HERE / parser.parse_args().suite)
    manifest = json.loads((_ws.resource(SUITE / 'sd_card/manifest.json')).read_text())
    count = manifest['binaries']
    assert manifest['protocol'] == 'single_kernel_10s' and count > 0
    assert manifest['destination'] == '/conv/' + SUITE.name + '/'
    assert count == len(manifest['files']) == json.loads((_ws.resource(SUITE / 'selection.json')).read_text())['unique_sources']
    archive = _ws.resource(SUITE / 'deploy/sd_package.tar.gz')
    with tarfile.open(archive, 'r:gz') as tar:
        members = tar.getmembers()
        assert all(m.isfile() and not _ws.resource(Path(m.name)).is_absolute() and '..' not in _ws.resource(Path(m.name)).parts for m in members)
    stamp = datetime.datetime.now().strftime('%Y%m%d_%H%M%S')
    directory = _ws.resource(_ws.resource(SUITE / 'deploy') / stamp)
    directory.mkdir(parents=True)
    remote_stage = '/mnt/sd/conv/.incoming_' + SUITE.name + '_' + stamp
    remote_final = '/mnt/sd' + manifest['destination'].rstrip('/')
    response = step('echo 1 > /sys/class/gpio/gpio412/value; echo RESET=$(cat /sys/class/gpio/gpio412/value); cat /proc/iomem')
    assert '\nRESET=1\n' in response
    for first, last in re.findall(r'^([0-9a-f]+)-([0-9a-f]+) : System RAM$', response, re.M):
        assert not (int(first, 16) < 0x4f000000 and int(last, 16) >= BASE), 'Reserved staging overlaps Linux'
    helper = (_ws.resource(_workspace_root / 'experiments/fpga/memread')).read_bytes()
    helper_md5 = hashlib.md5(helper).hexdigest()
    if helper_md5 + '  /tmp/conv_memread' not in step('md5sum /tmp/conv_memread 2>/dev/null'):
        step(': > /tmp/conv_memread')
        for start in range(0, len(helper), 40):
            octal = ''.join('\\\\%03o' % b for b in helper[start:start + 40])
            step("printf '" + octal + "' >> /tmp/conv_memread")
        assert helper_md5 + '  /tmp/conv_memread' in step('md5sum /tmp/conv_memread')
        step('chmod 700 /tmp/conv_memread')
    assert '\nNEGATIVE_EXIT=1\n' in step('/tmp/conv_memread 0 1 >/dev/null; echo NEGATIVE_EXIT=$?')
    step('mkdir -p ' + remote_stage)
    # Establish hw_server using the already-authorized initial architecture.
    with (_ws.resource(directory / 'program_wrapper.log')).open('w') as log:
        subprocess.run(['bash', str(_ws.resource(_workspace_root / 'tools/fpga/run_board.sh')), 'program', 'L4_V512'],
                       stdout=log, stderr=subprocess.STDOUT, check=True, timeout=100)
    data = archive.read_bytes()
    remote_parts, records = [], []
    for index, start in enumerate(range(0, len(data), 12 << 20)):
        chunk = data[start:start + (12 << 20)]
        payload = _ws.resource(directory / f'part{index:02d}.bin')
        payload.write_bytes(chunk + bytes(-len(chunk) % 4))
        script = _ws.resource(directory / f'part{index:02d}.tcl')
        script.write_text('connect -url tcp:127.0.0.1:3121\nafter 500\n'
                          'targets -set -filter {name =~ "PSU"}\n'
                          f'mwr -force -bin -file {{{payload}}} 0x{BASE:X} {payload.stat().st_size // 4}\n'
                          'disconnect\n')
        with _ws.resource(script.with_suffix('.log')).open('w') as log:
            subprocess.run([XSDB, '-no-ini', str(script)], stdout=log,
                           stderr=subprocess.STDOUT, check=True, timeout=240)
        remote = f'{remote_stage}/part{index:02d}'
        md5 = hashlib.md5(chunk).hexdigest()
        reply = step(f'/tmp/conv_memread 0x{BASE:X} {len(chunk)} > {remote}; md5sum {remote}', 60)
        assert md5 + '  ' + remote in reply, 'Transferred chunk hash differs'
        (_ws.resource(directory / f'part{index:02d}.board.log')).write_text(reply)
        remote_parts.append(remote)
        records.append(dict(index=index, bytes=len(chunk), md5=md5))
        print(f'DEPLOY_CHUNK_VERIFIED {index + 1} bytes={len(chunk)}', flush=True)
    remote_archive = remote_stage + '/package.tar.gz'
    reply = step('cat ' + ' '.join(remote_parts) + f' > {remote_archive}; md5sum {remote_archive}', 60)
    archive_md5 = hashlib.md5(data).hexdigest()
    assert archive_md5 + '  ' + remote_archive in reply
    print(f'DEPLOY_ARCHIVE_VERIFIED; extracting {count} binaries', flush=True)
    reply = step(f'tar -xzf {remote_archive} -C {remote_stage}; echo EXTRACT_EXIT=$?; sync', 240)
    assert '\nEXTRACT_EXIT=0\n' in reply
    (_ws.resource(directory / 'extract.log')).write_text(reply)
    extracted = remote_stage + manifest['destination'].rstrip('/')
    reply = step(f'cd {extracted} && md5sum -c md5sums.txt; cd /', 120)
    assert reply.count(': OK\n') == count and ': FAILED' not in reply
    (_ws.resource(directory / 'verification.log')).write_text(reply)
    # Preserve any earlier installation; atomically publish the verified folder.
    reply = step(f'if [ -d {remote_final} ]; then mv {remote_final} {remote_final}_before_{stamp}; fi; '
                 f'mv {extracted} {remote_final}; echo INSTALL_EXIT=$?; sync', 40)
    assert '\nINSTALL_EXIT=0\n' in reply
    report = dict(time=datetime.datetime.now().astimezone().isoformat(timespec='seconds'),
                  destination=remote_final, protocol=manifest['protocol'], binaries=count,
                  archive_bytes=len(data), archive_md5=archive_md5, chunks=records,
                  all_board_md5_verified=True, previous_files_preserved=True,
                  core_held_in_reset=True, board_log=str(_ws.relative(directory, ROOT)))
    (_ws.resource(SUITE / 'sd_deployment.json')).write_text(json.dumps(report, indent=2) + '\n')
    print(f'DEPLOY_COMPLETE {count} single-kernel binaries installed and verified', flush=True)


if __name__ == '__main__':
    main()
