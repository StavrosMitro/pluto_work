#!/usr/bin/env python3
"""Single-kernel board worker for coroni (Python 3.6). Default is a DRY RUN; --execute enables board I/O.

    python3 worker_coroni.py --build OUT --runs RUNS [--session NAME] [--limit N] [--cells a,b] [--tags T,..] --execute

Adapted from fc/tilemind_flow/minivggnet/fpga_single_sweep/worker.py (laptop) and docs/FPGA_ON_CORONI.md.
Rules (docs/conv/FAIR_MEASUREMENTS.md and the user's 2026-12-03 instructions):
- one kernel per binary; tasks grouped by bitstream (L4_V512, L2_V1024, L4_V2048, L2_V4096); PL is reprogrammed
  only when the bitstream changes or after FIVE consecutive timeouts; no retry of a timeout;
- every run: board in reset, binary staged by JTAG (xsdb) into DDR 0x4E000000, copied to the board's RAM /tmp
  (not the SD), md5 checked, loaded by k4_app_prep_aligned.sh, DDR image md5 checked, trap flag cleared, run, reset,
  condump; the whole result text is kept;
- timeout: --timeout (30 s for the sweep, 8 s cut kernels of 8-14 s); per cell+bitstream, after 5 completed runs it
  becomes max(4, ceil(2.5 x slowest completed run)) when that is below --timeout (poll resolution is 1 s);
- status: PASS (bad=0), NUMERICAL_FAIL (bad>0, cycles kept), TIMEOUT, TRAP, INCOMPLETE;
- a run that never started (no VLEN= line) gets a PS reboot and runs once more (2026-12-08); its first try is kept
  in <run>/not_started_N/.
Resumable: a task with a status.json is skipped.
"""
import argparse, csv, fcntl, gzip, hashlib, json, math, os, re, subprocess, sys, tarfile, time, uuid
from datetime import datetime, timezone
from pathlib import Path

TAGS = ['L4_V512', 'L2_V1024', 'L4_V2048', 'L2_V4096', 'L2_V2048', 'L4_V4096']
# The exact bitstreams of the laptop measurements (fc single sweep status.json). The archive on coroni also holds
# probes-llc_20261118 and noprobes_20261202 builds of the same tags; picking "the last file" chose probes-llc (2026-12-03).
BITSTREAMS = {
    'L4_V512': ('cheshire_top_xilinx_L4_V512_LLC2M_FPUS_DMA1_AXI128_noAtomics_noDbg_allfixes_20261015.bit',
                '30bdc441473519d92dfd78564e51fb51ae39d816dfdc25374789890f20e27d25'),
    'L2_V1024': ('cheshire_top_xilinx_L2_V1024_LLC2M_FPUS_DMA1_AXI64_noAtomics_noDbg_allfixes_20261014.bit',
                 '6f01911e14fad90c1e5bf1e3a1051790925aa814b3f9479368ef5e84ca260a10'),
    'L4_V2048': ('cheshire_top_xilinx_L4_V2048_LLC2M_FPUS_DMA1_AXI128_noAtomics_noDbg_allfixes_20261015.bit',
                 '9abc1f265567f8a0da8e3d6b6070d17988125b0a95360ec8a86b80b44d587c19'),
    'L2_V4096': ('cheshire_top_xilinx_L2_V4096_LLC2M_FPUS_DMA1_AXI64_noAtomics_noDbg_allfixes_20261015.bit',
                 'a5d03d20624eb839265c58d63d6871b60756e94025307ff78fbf29822a881eed'),
    # 2026-12-07 (user): the two extra tags use the LLC 2 MiB, FP32, no-probe builds of 2026-12-02 (no 2026-10 build
    # of L2_V2048 exists). Same configuration as the four above.
    'L2_V2048': ('cheshire_top_xilinx_L2_V2048_LLC2M_FPUS_DMA1_AXI64_noAtomics_noDbg_allfixes_noprobes_20261202.bit',
                 '5e033015ae80a3cc24bf37b5b58ce93ac33b8de47458f055d6cb6bf950828f3f'),
    'L4_V4096': ('cheshire_top_xilinx_L4_V4096_LLC2M_FPUS_DMA1_AXI128_noAtomics_noDbg_allfixes_noprobes_20261202.bit',
                 'cd3790cfc3c23cb3eb6f1f87e666db6907578c054e3d7fdda7d3286a4ae5d51c'),
}
BITS = Path.home() / 'cheshire_soc/bitstream_archive'
VIVADO = '/opt/Xilinx/Vivado/2021.1/bin/vivado'
XSDB = '/opt/Xilinx/Vitis/2021.1/bin/xsdb'
HW_SERVER = '/opt/Xilinx/Vivado/2021.1/bin/hw_server'
LOCK = Path.home() / 'fpga_test/FPGA_CONTROLLER.lock'
HERE = Path(__file__).resolve().parent


class NotStarted(Exception):
    def __init__(self, msg, res):
        super().__init__(msg); self.res = res


def sha(p): return hashlib.sha256(Path(p).read_bytes()).hexdigest()
def md5(p): return hashlib.md5(Path(p).read_bytes()).hexdigest()
def now(): return datetime.now(timezone.utc).isoformat()
MAX_RECOVERIES = 30          # PS reboots per worker start (was 6)


def save(path, obj):
    path = Path(path); path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(path.suffix + '.tmp'); tmp.write_text(json.dumps(obj, indent=1) + '\n'); tmp.replace(path)


def classify(text):
    """Status from the board text. The RESULT line is parsed as key=value pairs (the cells print bad, bad_O, bad_R)."""
    line = re.search(r'^RESULT (.*)$', text, re.M)
    kv = dict(x.split('=', 1) for x in line.group(1).split() if '=' in x) if line else {}
    keys = [k for k in kv if k == 'bad' or k.startswith('bad_')]
    bad = sum(int(kv[k]) for k in keys) if keys else None    # None: not compared on the board (NO_CHECK)
    trap = re.search(r'^trap_flag 0x([0-9a-fA-F]+)$', text, re.M)
    done = re.search(r'DONE after (\d+)s', text)
    if trap and int(trap.group(1), 16):
        st = 'TRAP'
    elif 'still running/hung' in text:
        st = 'TIMEOUT'
    elif kv and ('CHECK FAIL' in text or bad):
        st = 'NUMERICAL_FAIL'
    elif kv and 'CHECK PASS' in text and 'POLL_DONE' in text:
        st = 'PASS'
    elif kv and 'CHECK SKIPPED' in text and 'POLL_DONE' in text:
        st = 'NO_CHECK'          # built with NO_CHECK: cycles only, correctness from Spike
    else:
        st = 'INCOMPLETE'
    r = dict(result=st, seconds_to_done=int(done.group(1)) if done else None, bad=bad, fields=kv,
             started=bool(re.search(r'^VLEN=', text, re.M)))     # the harness prints VLEN= before anything else
    for k in ('counter', 'padding', 'kernel', 'compaction', 'total', 'packing', 'total_with_packing'):
        if k in kv:
            r[k] = int(kv[k])
    return r


class Board:
    def __init__(self, session, out):
        self.session, self.out, self.tag, self.epoch = session, out, None, 0
        self.log = out / 'console.log'

    # one board shell command through the screen session (as ~/fpga_test/b.py)
    def step(self, cmd, timeout=60):
        tok = uuid.uuid4().hex[:12]
        line = cmd + '; echo; echo T""' + tok          # own line even if the output ends mid-line
        assert len(line) <= 450, 'command too long for screen stuff'
        scr = lambda *a: subprocess.run(['screen', '-S', self.session, '-X'] + list(a), check=True)
        scr('logfile', str(self.log)); scr('logfile', 'flush', '1'); scr('log', 'on'); time.sleep(0.3)
        off = self.log.stat().st_size if self.log.exists() else 0
        scr('stuff', line.replace('\\', '\\\\').replace('$', '\\$').replace('^', '\\^') + '\r')

        def wait(seconds):
            end = time.time() + seconds
            while time.time() < end:
                time.sleep(0.3)
                with self.log.open('rb') as f:
                    f.seek(off); data = f.read().decode('utf-8', 'replace').replace('\r', '')
                if re.search('^T' + tok + '$', data, re.M):
                    return data.split('T' + tok)[0]
            return None
        out = wait(timeout)
        if out is None:
            # 2026-12-03: A53 #0 halted ("External Debug Request") also right after a reboot. The typed command waits in the
            # tty; resume the core and wait again before the caller reboots. The CVA6 counts its own cycles.
            d = self.out / 'halts'; d.mkdir(exist_ok=True)
            stopped = self.resume_halted(d, now().replace(':', ''))
            if stopped:
                with (d / 'halts.log').open('a') as f:
                    f.write('%s resumed %s during: %s\n' % (now(), stopped, cmd[:80]))
                out = wait(timeout)
        if out is None:
            raise TimeoutError('board did not answer: ' + cmd[:80])
        return out

    def call(self, cmd, log, timeout=300):
        with Path(log).open('w') as f:
            r = subprocess.run([str(c) for c in cmd], stdout=f, stderr=subprocess.STDOUT, timeout=timeout)
        return r.returncode

    def initialize(self):
        if b'3121' not in subprocess.run(['ss', '-ltn'], stdout=subprocess.PIPE).stdout:
            subprocess.Popen(['setsid', 'nohup', HW_SERVER, '-s', 'tcp:127.0.0.1:3121'], stdout=open(str(self.out / 'hw_server.log'), 'w'),
                             stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL); time.sleep(6)
        # 2026-12-03: resets while the shell was dead (no umount) left the FAT damaged and the kernel set it read-only, so
        # the board scripts are only read: SD mounted ro, and the prep script runs from a /tmp copy whose load log goes
        # to /tmp instead of /mnt/sd/k4_load_out.txt (the only write to the SD). Same load commands.
        self.step('stty -echo; mkdir -p /mnt/sd /tmp/pf; mountpoint -q /mnt/sd || mount -t vfat -o ro /dev/mmcblk0p1 /mnt/sd; '
                  'mount -o remount,ro /mnt/sd', 15)
        r = self.step('sed "s#/mnt/sd/k4_load_out.txt#/tmp/pf/k4_load_out.txt#g" /mnt/sd/conv/k4_app_prep_aligned.sh > /tmp/pf/k4_app_prep.sh; '
                      'echo SDW=$(grep -c "> */mnt/sd" /tmp/pf/k4_app_prep.sh) TMPW=$(grep -c /tmp/pf/k4_load_out.txt /tmp/pf/k4_app_prep.sh) '
                      'RO=$(grep " /mnt/sd " /proc/mounts | grep -c " ro,")', 30)
        assert 'SDW=0 ' in r and 'TMPW=4 ' in r and 'RO=1' in r, 'prep copy or ro mount failed: ' + r
        t = self.step('[ -d /sys/class/gpio/gpio412 ] || echo 412 > /sys/class/gpio/export; echo out > /sys/class/gpio/gpio412/direction; '
                      'echo 1 > /sys/class/gpio/gpio412/value; grep "System RAM" /proc/iomem', 30)
        for a, b in re.findall(r'([0-9a-f]+)-([0-9a-f]+) : System RAM', t):
            assert not (int(a, 16) < 0x4f000000 and int(b, 16) >= 0x4e000000), 'transfer area is Linux RAM'
        helper = HERE / 'memread'
        self.step(': > /tmp/conv_memread'); data = helper.read_bytes()
        for i in range(0, len(data), 90):            # 90 bytes = 360 typed chars, under the 450 limit
            self.step("printf '" + ''.join('\\%03o' % b for b in data[i:i + 90]) + "' >> /tmp/conv_memread")
        assert md5(helper) in self.step('md5sum /tmp/conv_memread'), 'memread helper corrupted'
        self.step('chmod 700 /tmp/conv_memread; mkdir -p /tmp/pf')

    def xsdb(self, body, log):
        tcl = self.out / 'xsdb_cmd.tcl'
        tcl.write_text('connect -url tcp:127.0.0.1:3121\nafter 300\n' + body + '\ndisconnect\n')
        self.call([XSDB, '-no-ini', tcl], log, 120)
        return Path(log).read_text(errors='replace')

    def resume_halted(self, d, name):
        # A53 cores stopped by the debugger ("External Debug Request", "Reset Catch", ...); plain "(Reset)" is normal
        text = self.xsdb('puts [targets]', d / (name + '_targets.log'))
        stopped = re.findall(r'^\s*(\d+)\s+Cortex-A53 #0 \((?!Running|Reset\))', text, re.M)   # Linux runs on #0 only (nproc 1)
        if stopped:   # plain con can answer "Already running" on an External Debug Request halt; stop + con works
            self.xsdb(''.join('targets %s\ncatch {stop}\nafter 300\ncatch {con}\n' % i for i in stopped) + 'after 500\nputs [targets]',
                      d / (name + '_con.log'))
        return stopped

    # The PS sometimes stops answering: Cortex-A53 #0 halted with "External Debug Request" (2026-12-03, three times, once
    # with the CVA6 idle). Resume the core, reboot the PS (umount the SD first), set the board up again. Cycles are counted
    # by the CVA6 itself, so earlier results are not affected; the interrupted run is run again by the caller.
    # 2026-12-03 15:13 UTC: after reboot -f, U-Boot's autoboot was stopped (stray byte on the serial line), and xsdb
    # rst -system left A53 #0 in "Reset Catch" at 0xffff0000 (rst -system does not boot from the SD). Hence: PS soft reset
    # (CRL_APB.RESET_CTRL, what reboot -f does), and while waiting for Linux, "boot" at a U-Boot prompt and con on a caught core.
    def recover(self, d, why):
        # 2026-12-04 09:54: A53 #0 halted again during the set-up right after the reboot and the sweep stopped.
        # Retry the whole recovery (reset, boot, set-up) up to 3 times before giving up.
        for attempt in range(3):
            try:
                return self._recover_once(d if attempt == 0 else d / ('retry_%d' % attempt), why)
            except (TimeoutError, AssertionError) as e:
                if attempt == 2:
                    raise
                why = 'recovery attempt %d failed: %r' % (attempt + 1, e)

    def _recover_once(self, d, why):
        d.mkdir(parents=True, exist_ok=True)
        stopped = self.resume_halted(d, 'recovery')
        try:
            self.step('stty echo; sync; umount /mnt/sd; echo UMOUNT=$?', 10); how = 'reboot -f'   # SD is ro: umount is instant
        except TimeoutError:
            how = 'PS soft reset'
        off = self.log.stat().st_size
        if how == 'reboot -f':
            subprocess.run(['screen', '-S', self.session, '-X', 'stuff', 'reboot -f\r'], check=True)
        else:   # the write itself reports a DAP error, because the reset cuts the JTAG transaction
            self.xsdb('targets -set -filter {name =~ "PSU"}\ncatch {mwr -force 0xFF5E0218 0x10}', d / 'recovery_srst.log')
        end = time.time() + 300; booted = False; poke = time.time() + 6; data = ''   # A53 #0 often waits in Reset Catch
        while time.time() < end and not booted:
            time.sleep(3)
            with self.log.open('rb') as f:
                f.seek(off); data = f.read().decode('utf-8', 'replace')
            booted = bool(re.search(r'Run /init as init process[\s\S]*/ # ', data))
            if not booted and time.time() > poke:
                if re.search(r'ZynqMP>\s*$', data):
                    subprocess.run(['screen', '-S', self.session, '-X', 'stuff', 'boot\r'], check=True)
                else:
                    stopped += self.resume_halted(d, 'recovery_boot')
                poke = time.time() + 15
        (d / 'recovery_boot.log').write_text(data)
        assert booted, 'board did not boot again after ' + how
        time.sleep(2); self.tag = None
        self.initialize()
        return dict(time=now(), why=why, halted_cores=stopped, reset=how)

    def program(self, tag, d, why):
        name, digest = BITSTREAMS[tag]; bit = BITS / name
        assert sha(bit) == digest, 'bitstream sha256 mismatch: ' + str(bit)
        tcl = d / ('program_%s.tcl' % tag)
        tcl.write_text('set_param labtools.enable_cs_server 0\nopen_hw_manager\nconnect_hw_server -url 127.0.0.1:3121\n'
                       'set t [lindex [get_hw_targets] 0]\nputs "TARGET $t"\nopen_hw_target $t\nset_property PARAM.FREQUENCY 15000000 $t\n'
                       'set d [get_hw_devices xczu9_0]\ncurrent_hw_device $d\nset_property PROGRAM.FILE {%s} $d\nprogram_hw_devices $d\n'
                       'puts "PROGRAM_DONE"\nclose_hw_target\ndisconnect_hw_server\nexit\n' % bit)
        self.step('echo 1 > /sys/class/gpio/gpio412/value')
        log = d / ('program_%s.out' % tag)
        self.call([VIVADO, '-mode', 'batch', '-source', tcl, '-nojournal', '-log', d / ('program_%s.log' % tag)], log, 600)
        text = log.read_text(errors='replace')
        assert 'PROGRAM_DONE' in text and 'End of startup status: HIGH' in text, 'programming failed: ' + str(log)
        self.tag = tag; self.epoch += 1
        return dict(tag=tag, bitstream=str(bit), bitstream_md5=md5(bit), reason=why, epoch=self.epoch, time=now())

    def stage(self, task, d):
        binary = Path(task['binary']); assert sha(binary) == task['binary_sha256'], 'binary changed'
        pkg = d / 'package.tar.gz'
        with tarfile.open(str(pkg), 'w:gz') as tar:
            tar.add(str(binary), arcname='study.bin')
        data = pkg.read_bytes(); assert len(data) < 12 << 20
        payload = d / 'payload.bin'; payload.write_bytes(data + bytes(-len(data) % 4))
        tcl = d / 'transfer.tcl'
        # 2026-12-15 13:36 and 13:47 (coroni load ~38): "no targets found ... available targets: none" right after connect,
        # targets back seconds later. Wait up to 30 s for the PSU target, and run the whole transfer up to 3 times
        # (the md5 check below catches a bad copy).
        tcl.write_text('connect -url tcp:127.0.0.1:3121\nafter 500\n'
                       'for {set i 0} {$i < 60} {incr i} {\n'
                       '    if {![catch {targets -set -filter {name =~ "PSU"}}]} break\n    after 500\n}\n'
                       'targets -set -filter {name =~ "PSU"}\n'
                       'mwr -force -bin -file {%s} 0x4E000000 %d\ndisconnect\n' % (payload, payload.stat().st_size // 4))
        for attempt in range(3):
            if self.call([XSDB, '-no-ini', tcl], d / ('transfer.log' if attempt == 0 else 'transfer_%d.log' % attempt), 300) == 0:
                break
            assert attempt < 2, 'xsdb transfer failed'
            time.sleep(20)
        r = self.step('/tmp/conv_memread 0x4E000000 %d > /tmp/pf/p.tar.gz; md5sum /tmp/pf/p.tar.gz' % len(data), 90)
        assert md5(pkg) in r, 'transfer md5 mismatch'
        r = self.step('rm -f /tmp/pf/study.bin; tar -xzf /tmp/pf/p.tar.gz -C /tmp/pf; md5sum /tmp/pf/study.bin', 90)
        assert task['binary_md5'] in r, 'extracted binary md5 mismatch'
        return binary

    def run(self, task, binary, d, timeout):
        r = self.step('sh /tmp/pf/k4_app_prep.sh /tmp/pf/study.bin > /tmp/pf/prep 2>&1; '
                      'grep -E "LOAD_EXIT|K4_APP_PREP_DONE|FATAL" /tmp/pf/prep; echo RESET=$(cat /sys/class/gpio/gpio412/value)', 120)
        (d / 'prep.log').write_text(r)
        assert 'LOAD_EXIT=0 ' in r and 'K4_APP_PREP_DONE' in r and 'RESET=1' in r, 'load failed'
        size = binary.stat().st_size
        reads = ['/tmp/conv_memread 0x%X %d' % (0x40000000 + o, min(16 << 20, size - o)) for o in range(0, size, 16 << 20)]
        r = self.step('( ' + '; '.join(reads) + ' ) | md5sum', 120)
        (d / 'ddr_verification.log').write_text(r)
        assert task['binary_md5'] in r, 'DDR image md5 mismatch'
        self.step('devmem 0x50000050 32 0')
        text = self.step('sh /mnt/sd/k4_app_poll.sh %d; echo 1 > /sys/class/gpio/gpio412/value; /mnt/sd/conv/condump | head -c 16384' % timeout,
                         timeout + 90)
        (d / 'result.txt').write_text(text)
        assert 'POLL_DONE' in text, 'poll end not seen'
        return classify(text)


def plan(build, cells, tags):
    tasks = json.loads((build / 'tasks.json').read_text())
    tasks = [t for t in tasks if (not cells or t['cell'] in cells) and t['bitstream'] in tags]
    return sorted(tasks, key=lambda t: (TAGS.index(t['bitstream']), t['cell'], t['variant'] != 'simple', t['variant']))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--build', type=Path, required=True); ap.add_argument('--runs', type=Path, required=True)
    ap.add_argument('--session', default='board'); ap.add_argument('--limit', type=int, default=0)
    ap.add_argument('--cells', default=''); ap.add_argument('--exclude-cells', default='')
    ap.add_argument('--tags', default=','.join(TAGS))
    ap.add_argument('--variants', default='', help='only these variant names, e.g. simple (pilot)')
    ap.add_argument('--timeout', type=int, default=8, help='starting timeout in s (rule: 8)')
    ap.add_argument('--execute', action='store_true')
    a = ap.parse_args()
    a.build, a.runs = a.build.resolve(), a.runs.resolve()   # screen resolves relative log paths from its own cwd
    tasks = plan(a.build, set(filter(None, a.cells.split(','))), a.tags.split(','))
    tasks = [t for t in tasks if t['cell'] not in a.exclude_cells.split(',')]
    if a.variants:
        tasks = [t for t in tasks if t['variant'] in a.variants.split(',')]
    todo = [t for t in tasks if not (a.runs / t['bitstream'] / (t['cell'].replace('/', '__') + '__' + t['variant']) / 'status.json').exists()]
    print('tasks %d, already done %d, still to run %d' % (len(tasks), len(tasks) - len(todo), len(todo)))
    if a.limit:
        todo = todo[:a.limit]
    if not a.execute:
        for t in todo[:10]:
            print('  ', t['bitstream'], t['cell'], t['variant'], t['binary_bytes'])
        print('dry run: nothing touched the board'); return
    a.runs.mkdir(parents=True, exist_ok=True)
    lockf = open(str(LOCK), 'w')
    for wait in range(60):   # fails if another board run holds the board; the 60 s cover a driver that is still exiting
        try:                 # after a traceback (2026-12-15 13:36: the queued driver died on this lock)
            fcntl.flock(lockf, fcntl.LOCK_EX | fcntl.LOCK_NB); break
        except BlockingIOError:
            if wait == 59:
                raise
            time.sleep(1)
    stats = {}                                                # (cell, tag) -> completed run seconds, also from earlier sessions
    for t in tasks:
        sp = a.runs / t['bitstream'] / (t['cell'].replace('/', '__') + '__' + t['variant']) / 'status.json'
        if sp.exists():
            s = json.loads(sp.read_text())
            if s['result'] in ('PASS', 'NUMERICAL_FAIL', 'NO_CHECK') and s.get('seconds_to_done') is not None:
                stats.setdefault(t['cell'] + '|' + t['bitstream'], []).append(max(1, s['seconds_to_done']))
    state = dict(started=now(), total=len(todo), done=0, counts={}, timeouts={}, streak=0, programs=[], recoveries=[])
    board = Board(a.session, a.runs)
    try:
        board.initialize()
    except TimeoutError as e:
        state['recoveries'].append(board.recover(a.runs / 'recovery' / ('startup_' + now().replace(':', '')), repr(e)))
    try:
        loop(a, todo, board, state, stats)
    finally:
        try:
            board.step('stty echo', 15)                     # leave the console usable for people
        except Exception:
            pass


def loop(a, todo, board, state, stats):
    streak = 0
    for t in todo:
        if (a.runs / 'STOP').exists():                       # clean pause: touch runs/STOP, the current run finishes first
            state['paused'] = now(); save(a.runs / 'status.json', state); print('paused by STOP file'); return
        tag = t['bitstream']; d = a.runs / tag / (t['cell'].replace('/', '__') + '__' + t['variant'])
        d.mkdir(parents=True, exist_ok=True)
        if board.tag != tag:
            state['programs'].append(board.program(tag, a.runs, 'bitstream change')); streak = 0
        key = t['cell'] + '|' + tag; seen = stats.setdefault(key, [])
        timeout = a.timeout
        if len(seen) >= 5 and 2.5 * max(seen) < a.timeout:
            timeout = max(4, int(math.ceil(2.5 * max(seen))))
        state.update(current=dict(tag=tag, cell=t['cell'], variant=t['variant'], timeout=timeout), updated=now())
        save(a.runs / 'status.json', state)
        retried = not_started = 0
        while True:
            try:
                binary = board.stage(t, d)
                res = board.run(t, binary, d, timeout)
                # 2026-12-08 (user): a run that never started (no VLEN= line) is the board, not the kernel. On the
                # noprobes_20261202 bitstreams the CVA6 stopped starting any binary for hours, through PL reprogramming,
                # and started again only after a PS reboot. Reboot the PS and run the task once more. A TIMEOUT of a
                # kernel that started is kept as before (no retry).
                if (res['result'] in ('TIMEOUT', 'TRAP', 'INCOMPLETE') and not res['started'] and not not_started
                        and len(state['recoveries']) < MAX_RECOVERIES):
                    raise NotStarted('run did not start: %s' % res['result'], res)
                break
            except NotStarted as e:
                hd = d / ('not_started_%d' % (len(state['recoveries']) + 1)); hd.mkdir(exist_ok=True)
                for f in d.iterdir():
                    if f.is_file():
                        f.replace(hd / f.name)
                save(hd / 'error.json', dict(error=str(e), result=e.res, time=now()))
                state['recoveries'].append(dict(board.recover(hd, str(e)), tag=tag, cell=t['cell'], variant=t['variant']))
                state['programs'].append(board.program(tag, a.runs, 'after PS recovery (run did not start)')); streak = 0
                save(a.runs / 'status.json', state); not_started += 1
            except TimeoutError as e:
                # 2026-12-04: A53 #0 halts about once per 80 runs (mostly right after the JTAG transfer); 6 recoveries
                # stopped the sweep after ~6 h. Recoveries do not touch results (the CVA6 counts cycles; the run is redone).
                if 'board did not answer' not in str(e) or retried >= 2 or len(state['recoveries']) >= MAX_RECOVERIES:
                    save(d / 'error.json', dict(error=repr(e), time=now())); state['stopped'] = repr(e)
                    save(a.runs / 'status.json', state); raise
                hd = d / ('hang_%d' % (len(state['recoveries']) + 1)); hd.mkdir(exist_ok=True)
                for f in d.iterdir():
                    if f.is_file():
                        f.replace(hd / f.name)
                save(hd / 'error.json', dict(error=repr(e), time=now()))
                state['recoveries'].append(dict(board.recover(hd, repr(e)), tag=tag, cell=t['cell'], variant=t['variant']))
                state['programs'].append(board.program(tag, a.runs, 'after PS recovery')); streak = 0
                save(a.runs / 'status.json', state); retried += 1
            except Exception as e:                           # other infrastructure problem: record and stop, do not guess
                save(d / 'error.json', dict(error=repr(e), time=now())); state['stopped'] = repr(e)
                save(a.runs / 'status.json', state); raise
        res['after_recovery'] = bool(retried or not_started)
        if res['result'] in ('PASS', 'NUMERICAL_FAIL', 'NO_CHECK') and res['seconds_to_done'] is None:
            res['seconds_to_done'] = timeout      # finished after the last 1 s poll, seen only by the final read
        res.update(task=t, timeout_seconds=timeout, pl_epoch=board.epoch, time=now(), result_sha256=sha(d / 'result.txt'))
        save(d / 'status.json', res)
        with (a.runs / 'results.csv').open('a') as f:
            w = csv.writer(f)
            w.writerow([res['time'], tag, t['cell'], t['variant'], t.get('lmul'), res['result'], res.get('total', ''),
                        res.get('kernel', ''), res.get('padding', ''), res.get('compaction', ''), res.get('bad', ''),
                        res.get('seconds_to_done', ''), timeout, board.epoch, t['binary_md5']])
        if res['result'] in ('PASS', 'NUMERICAL_FAIL', 'NO_CHECK') and res.get('seconds_to_done') is not None:
            seen.append(max(1, res['seconds_to_done']))
        streak = streak + 1 if res['result'] == 'TIMEOUT' else 0
        state['counts'][res['result']] = state['counts'].get(res['result'], 0) + 1
        state['done'] += 1; state['streak'] = streak
        if streak >= 5:
            state['programs'].append(board.program(tag, a.runs, 'five consecutive timeouts')); streak = 0
        save(a.runs / 'status.json', state)
    state['finished'] = now(); save(a.runs / 'status.json', state)
    print('done', state['counts'])


if __name__ == '__main__':
    main()
