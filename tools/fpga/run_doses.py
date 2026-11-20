#!/usr/bin/env python3
"""Collect production FPGA kernels in bounded doses, preserving code addresses.

Each dose reprograms PL, loads the verified production binary, patches only
the DDR call-table entries/counts while reset is asserted, and reads every
patch back over PSU JTAG. No tracing, cache flushes or timed instrumentation.
Complete disjoint doses are aggregated with explicit provenance; they are
never represented as one uninterrupted execution.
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
from collections import Counter
import datetime
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
from workspace_paths import subprocess
import sys
import time
import uuid
from zoneinfo import ZoneInfo

from probe_flat import board_step
from rank import ROW, read_result
from run_batch import NAMES, TAGS, unmount_board

HERE = _ws.resource(_workspace_root / 'tools/fpga')
NM = "/home/stavros/ara/install/riscv-llvm/bin/llvm-nm"
XSDB = "/tools/Xilinx/Vivado_Lab/2021.1/bin/xsdb"
BASE = 0x40000000
DEFAULT_TAGS = ("L4_V2048", "L4_V512", "L2_V256", "L2_V1024", "L2_V4096", "L4_V8192")


def now():
    return datetime.datetime.now(ZoneInfo("Europe/Athens")).isoformat(timespec="seconds")


def uart(command, timeout=20):
    marker = "DOSE_" + uuid.uuid4().hex
    command += "; echo " + marker
    if len(command) > 500:
        raise ValueError("UART command exceeds screen's safe stuff size")
    return board_step(command, marker, timeout)


def image_info(name, directory=None):
    directory = _ws.resource(Path(directory)) if directory is not None else _ws.resource(_workspace_root / 'experiments/fpga/bin')
    symbols = {}
    for line in subprocess.check_output([NM, "-S", str(_ws.resource(directory / (name + ".elf")))], text=True).splitlines():
        fields = line.split()
        if len(fields) == 4:
            symbols[fields[3]] = (int(fields[0], 16), int(fields[1], 16))
    data = (_ws.resource(directory / (name + ".fpga.bin"))).read_bytes()
    layout = (("dse_kernels", "dse_num_kernels", 32),) if name.startswith("nchwc_") else (
        ("dse_pluto_kernels", "dse_num_pluto_kernels", 48),
        ("dse_gen_kernels", "dse_num_gen_kernels", 48))
    tables, entries = [], []
    for table, count_symbol, stride in layout:
        address, size = symbols[table]
        count_address, count_size = symbols[count_symbol]
        if count_size != 4:
            raise ValueError("Unexpected count symbol size")
        count = struct.unpack_from("<I", data, count_address - BASE)[0]
        if size != count * stride:
            raise ValueError("Unexpected RV64 table layout")
        index = len(tables)
        tables.append(dict(name=table, address=address, count_address=count_address, stride=stride, total=count))
        for local_index in range(count):
            start = address - BASE + local_index * stride
            raw = data[start:start + stride]
            pointer, function = struct.unpack_from("<QQ", raw)
            begin = pointer - BASE
            kernel = data[begin:data.index(b"\0", begin)].decode("ascii")
            if not re.fullmatch(r"\w+", kernel) or symbols["dse_" + kernel][0] != function:
                raise ValueError("Table name/function identity mismatch")
            entries.append(dict(name=kernel, table=index, local_index=local_index, raw=raw))
    selection = re.search(r'_(\d+)$', name)
    expected = 28 if name.startswith("nchwc_") else int(selection[1]) if selection else 200
    if len(entries) != expected or len({e["name"] for e in entries}) != expected:
        raise ValueError("Unexpected production kernel count")
    return dict(name=name, md5=hashlib.md5(data).hexdigest(), tables=tables, entries=entries)


class Sweep:
    def __init__(self, args):
        self.args = args
        self.stamp = datetime.datetime.now().strftime("%Y%m%d_%H%M%S_") + uuid.uuid4().hex[:6]
        self.directory = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results/doses') / self.stamp)
        self.directory.mkdir(parents=True)
        self.state_file = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs/doses') / (self.stamp + ".json"))
        self.state_file.parent.mkdir(parents=True, exist_ok=True)
        self.state = dict(started=now(), execution_mode="doses", tags=args.tags, names=args.names,
                          chunk_size=args.chunk_size, timeout=args.timeout, nchwc_modes=args.nchwc_modes, doses=[], completed=[], missing=[], partial=[])
        self.suspects = set()
        self.persist()

    def persist(self):
        self.state["updated"] = now()
        self.state_file.write_text(json.dumps(self.state, indent=2) + "\n")

    def signature(self, tag, image, entry):
        lmul = struct.unpack_from('<I', entry['raw'], 16)[0]
        offset = 36 if image['name'].startswith('flat_') else 40
        slides = struct.unpack_from('<I', entry['raw'], offset)[0] if image['name'].startswith(('flat_', 'nchw_')) else 0
        return tag, image['name'], lmul, slides

    def historical(self, tag, image):
        """Reuse only complete, disjoint, MD5-matched raw doses; retain hangs."""
        expected = {e['name']: e for e in image['entries']}
        completed, covered, timed_out = [], set(), {}
        for path in sorted(_ws.glob_paths(_ws.resource(_workspace_root / 'experiments/fpga/results/doses'), '*/*/metadata.json')):
            record = json.loads(path.read_text())
            if (record.get('tag') != tag or record.get('binary') != image['name']
                    or record.get('binary_md5') != image['md5']):
                continue
            selected = record.get('selected_kernels', [])
            if not selected or not set(selected) <= expected.keys():
                continue
            raw_path = _ws.resource(HERE.parent / record['result_path'])
            if hashlib.md5(raw_path.read_bytes()).hexdigest() != record['result_md5']:
                raise RuntimeError('Historical dose hash mismatch')
            if record['status'] == 'timeout' and len(selected) == 1:
                timed_out[selected[0]] = record
                self.suspects.add(self.signature(tag, image, expected[selected[0]]))
            if record['status'] != 'complete' or not record.get('reference_ok') or covered.intersection(selected):
                continue
            raw = raw_path.read_text()
            rows = [line for line in raw.splitlines() if ROW.fullmatch(line)]
            if [line.split()[0] for line in rows] != selected:
                raise RuntimeError('Historical dose names mismatch')
            completed.append(dict(record=record, rows=rows, header=re.search(r'^SEW=.*$', raw, re.M)[0]))
            covered.update(selected)
        for kernel, record in timed_out.items():
            if kernel not in covered:
                self.state['missing'].append(dict(tag=tag, binary=image['name'], kernel=kernel,
                    reason='verified_single_kernel_timeout', result_path=record['result_path']))
        self.persist()
        if completed or timed_out:
            print(f"DOSE_RESUME {tag} {image['name']} measured={len(covered)} timed_out={len(timed_out.keys()-covered)}", flush=True)
        return completed

    def dose(self, tag, image, entries, start, attempt=0):
        suspect = [e for e in entries if self.signature(tag, image, e) in self.suspects]
        if len(entries) > 1 and suspect:
            healthy = [e for e in entries if e not in suspect]
            positions = {e['name']: i for i, e in enumerate(image['entries'])}
            completed = self.dose(tag, image, healthy, positions[healthy[0]['name']], attempt) if healthy else []
            for entry in suspect:
                completed += self.dose(tag, image, [entry], positions[entry['name']], max(1, attempt))
            return completed
        name = image["name"]
        suffix = f"{name}_dose_{start:03d}_{len(entries):03d}_{len(self.state['doses']):03d}_{self.stamp}"
        stem = tag + "_" + suffix
        directory = self.directory / stem
        directory.mkdir()
        remote = f"/mnt/sd/conv/results/{stem}.txt"
        # Reduce retry limits for smaller doses; allow the original budget
        # for 50-kernel groups and the 28-kernel NCHWc binaries.
        timeout = self.args.timeout if attempt == 0 else max(20, self.args.timeout * len(entries) // self.args.chunk_size)
        record = dict(tag=tag, binary=name, binary_md5=image["md5"], started=now(), start=start,
                      count=len(entries), selected_kernels=[e["name"] for e in entries],
                      timeout_seconds=timeout, attempt=attempt, execution_mode="dose", status="programming")
        self.state["doses"].append(record)
        self.persist()
        print(f"DOSE_START {tag} {name} {start}:{start+len(entries)} timeout={timeout}", flush=True)
        began = time.monotonic()
        subprocess.run(["bash", str(_ws.resource(_workspace_root / 'tools/fpga/run_board.sh')), "program", tag], check=True)
        shutil.copy2(_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs') / f"program_{tag}.log"), _ws.resource(directory / "program.log"))
        checksum = uart(f"md5sum /mnt/sd/conv/{name}.fpga.bin")
        if image["md5"] + f"  /mnt/sd/conv/{name}.fpga.bin" not in checksum:
            raise RuntimeError("Board binary identity mismatch")
        staging = uart(f"sh /mnt/sd/k4_app_prep.sh /mnt/sd/conv/{name}.fpga.bin > /tmp/conv_dose.prep 2>&1; "
                       "grep -E 'LOAD_EXIT|K4_APP_PREP_DONE|FATAL' /tmp/conv_dose.prep; "
                       "echo RESET=$(cat /sys/class/gpio/gpio412/value)", 60)
        if "LOAD_EXIT=0 " not in staging or "K4_APP_PREP_DONE" not in staging or "\nRESET=1\n" not in staging:
            raise RuntimeError("Staging/reset validation failed")
        patches = []
        for index, table in enumerate(image["tables"]):
            selected = [e for e in entries if e["table"] == index]
            if selected:
                patches.append((table["name"], table["address"], b"".join(e["raw"] for e in selected)))
            patches.append((table["name"] + "_count", table["count_address"], struct.pack("<I", len(selected))))
        tcl = ["connect -url tcp:127.0.0.1:3121", "after 1000", 'targets -set -filter {name =~ "PSU"}']
        for label, address, content in patches:
            path = _ws.resource(directory / (label + ".bin"))
            path.write_bytes(content)
            readback = _ws.resource(directory / (label + ".readback.bin"))
            tcl += [f"mwr -force -bin -file {{{path}}} 0x{address:X} {len(content)//4}",
                    f"mrd -force -bin -file {{{readback}}} 0x{address:X} {len(content)//4}"]
        tcl.append("disconnect")
        script = _ws.resource(directory / "selection.tcl")
        script.write_text("\n".join(tcl) + "\n")
        with (_ws.resource(directory / "xsdb.log")).open("w") as output:
            subprocess.run([XSDB, "-no-ini", str(script)], stdout=output, stderr=subprocess.STDOUT,
                           check=True, timeout=60)
        for label, _, content in patches:
            if (_ws.resource(directory / (label + ".readback.bin"))).read_bytes() != content:
                raise RuntimeError("JTAG table/count readback mismatch; core remains in reset")
        record.update(status="running", patches=[dict(address=address, size=len(content),
                      md5=hashlib.md5(content).hexdigest()) for _, address, content in patches])
        self.persist()
        output = uart(f"sh /mnt/sd/k4_app_poll.sh {timeout}; /mnt/sd/conv/condump > {remote}; "
                      "echo 1 > /sys/class/gpio/gpio412/value; sync", timeout + 60)
        (_ws.resource(directory / "board.log")).write_text(checksum + staging + output)
        subprocess.run([sys.executable, str(_ws.resource(_workspace_root / 'tools/fpga/fetch_results.py')), tag, suffix], check=True)
        result_path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / (stem + ".txt"))
        result_path.rename(_ws.resource(directory / (stem + ".txt")))
        result_path = _ws.resource(directory / (stem + ".txt"))
        raw = result_path.read_text()
        elapsed = re.search(r"DONE after (\d+)s", output)
        record.update(finished=now(), runtime_seconds=int(elapsed[1]) if elapsed else None,
                      wall_seconds=round(time.monotonic()-began, 3), result_md5=hashlib.md5(result_path.read_bytes()).hexdigest(),
                      result_path=str(_ws.relative(result_path, HERE.parent)))
        if "still running/hung after " in output:
            if not re.search(r"^sentinel 0xDEADDEAD$", raw, re.M):
                raise RuntimeError("Timeout without busy sentinel")
            record["status"] = "timeout"
            self.persist()
            (_ws.resource(directory / "metadata.json")).write_text(json.dumps(record, indent=2) + "\n")
            print(f"DOSE_TIMEOUT {tag} {name} {start}:{start+len(entries)}", flush=True)
            if len(entries) > 1:
                half = len(entries)//2
                return (self.dose(tag, image, entries[:half], start, attempt+1)
                        + self.dose(tag, image, entries[half:], start+half, attempt+1))
            if attempt == 0:
                return self.dose(tag, image, entries, start, 1)
            self.state["missing"].append(dict(tag=tag, binary=name, kernel=entries[0]["name"],
                                              reason="timeout", result_path=record['result_path']))
            self.suspects.add(self.signature(tag, image, entries[0]))
            self.persist()
            return []
        # Validate with the normal parser under an unselected filename, then
        # independently require exactly the intended dose's names and order.
        validation_name = re.sub(r'_\d+$', '', name)
        validation_dir = _ws.resource(_ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/logs/doses_validation') / self.stamp) / stem)
        validation_dir.mkdir(parents=True, exist_ok=True)
        fixture = _ws.resource(validation_dir / (tag + "_" + validation_name + ".txt"))
        fixture.write_text(raw)
        result = read_result(fixture)
        if [r["name"] for r in result["rows"]] != [e["name"] for e in entries]:
            raise RuntimeError("Dose output differs from the selected original table")
        row_lines = [line for line in raw.splitlines() if ROW.fullmatch(line)]
        header = re.search(r"^SEW=.*$", raw, re.M)[0]
        record.update(status="complete", passed=result["passed"], failed=result["failed"], skipped=result["skipped"],
                      reference_ok=result["reference_ok"])
        (_ws.resource(directory / "metadata.json")).write_text(json.dumps(record, indent=2) + "\n")
        self.persist()
        print("DOSE_RESULT " + json.dumps({k:record[k] for k in ("tag","binary","start","count","passed","failed","skipped","runtime_seconds","wall_seconds")}), flush=True)
        return [dict(record=record, rows=row_lines, header=header)]

    def aggregate(self, tag, image, completed):
        rows = [line for d in completed for line in d["rows"]]
        expected = [e["name"] for e in image["entries"]]
        indexed = {line.split()[0]: line for line in rows}
        if len(indexed) != len(rows) or not indexed.keys() <= set(expected):
            raise RuntimeError('Duplicate or unexpected dose rows')
        rows = [indexed[name] for name in expected if name in indexed]
        if [line.split()[0] for line in rows] != expected:
            missing = [r for r in self.state['missing'] if r['tag'] == tag and r['binary'] == image['name']]
            partial = dict(tag=tag, binary=image['name'], binary_md5=image['md5'], coverage='partial',
                           expected_kernels=expected, measured_kernels=list(indexed), missing=missing,
                           policy_excluded_kernels=[e['name'] for e in image['entries'] if e['name'] not in indexed and image['name'].startswith('nchwc_') and self.args.nchwc_modes == 'db' and not e['name'].endswith('_db')],
                           all_attempted=False,
                           dose_paths=[d['record']['result_path'] for d in completed], finished=now())
            partial['all_attempted'] = set(expected) == indexed.keys() | {r['kernel'] for r in missing} | set(partial['policy_excluded_kernels'])
            partial['coverage'] = 'selected_complete' if partial['all_attempted'] and not missing else 'partial'
            directory = _ws.resource(_workspace_root / 'experiments/fpga/results/partial')
            directory.mkdir(parents=True, exist_ok=True)
            (_ws.resource(directory / (tag+'_'+image['name']+'.json'))).write_text(json.dumps(partial, indent=2)+'\n')
            self.state['partial'].append(partial)
            self.persist()
            label = "SELECTED_SET_COMPLETE" if partial["coverage"] == "selected_complete" else "INCOMPLETE_SET"
            print(f"{label} {tag} {image['name']}: {len(rows)}/{len(expected)} policy_excluded={len(partial['policy_excluded_kernels'])}", flush=True)
            return
        counts = Counter(line.split()[1] for line in rows)
        reference = all(d["record"]["reference_ok"] for d in completed)
        exit_code = min(counts["FAIL"], 254) if reference else 255
        console = "\n".join([f"MEASUREMENT_MODE=doses DOSES={len(completed)}", completed[0]["header"],
                  "kernel result cycles_data0 cycles_data1", *rows,
                  f"== {len(rows)} kernels, {counts['PASS']} PASS, {counts['FAIL']} FAIL, {counts['SKIP']} SKIP, reference {'ok' if reference else 'WRONG'} ==", ""])
        text = (f"sentinel 0x{exit_code:08X}\nbytes {len(console.encode())}\ntrap_flag 0x00000000\n"
                f"COMPOSITE_RESULT: {len(completed)} disjoint doses; original per-kernel timings retained\n"
                f"PRODUCTION_BINARY_MD5 {image['md5']}\nDOSE_SESSION {self.stamp}\n" + console)
        stem = tag + "_" + image["name"]
        path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / (stem + ".txt"))
        obsolete_partial = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results/partial') / (stem + '.json'))
        if obsolete_partial.exists():
            obsolete_partial.unlink()
        for previous in (path, _ws.resource(path.with_suffix(".json"))):
            if previous.exists():
                archive = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results/archive') / self.stamp)
                archive.mkdir(parents=True, exist_ok=True)
                shutil.copy2(previous, _ws.resource(archive / previous.name))
        path.write_text(text)
        validated = read_result(path)
        metadata = dict(tag=tag, binary=image["name"], binary_md5=image["md5"], execution_mode="doses",
                        dose_count=len(completed), started=completed[0]["record"]["started"], finished=now(),
                        runtime_seconds=sum(d["record"]["runtime_seconds"] or 0 for d in completed),
                        wall_seconds=sum(d["record"]["wall_seconds"] for d in completed),
                        total=len(rows), passed=validated["passed"], failed=validated["failed"], skipped=validated["skipped"],
                        reference_ok=reference, result_md5=hashlib.md5(path.read_bytes()).hexdigest(),
                        dose_paths=[d["record"]["result_path"] for d in completed],
                        clean=reference and counts["FAIL"]==0, session=self.stamp)
        _ws.resource(path.with_suffix(".json")).write_text(json.dumps(metadata, indent=2) + "\n")
        self.state["completed"].append(metadata)
        self.persist()
        print("SET_COMPLETE " + json.dumps(metadata), flush=True)

    def run(self):
        try:
            for tag in self.args.tags:
                for name in self.args.names:
                    image = image_info(name)
                    path = _ws.resource(_ws.resource(_workspace_root / 'experiments/fpga/results') / (tag + "_" + name + ".json"))
                    if path.exists():
                        previous = json.loads(path.read_text())
                        if previous.get("execution_mode") == "doses" and previous.get("binary_md5") == image["md5"]:
                            result = read_result(_ws.resource(path.with_suffix(".txt")))
                            if len(result["rows"]) == len(image["entries"]) and result["reference_ok"] and not result["failed"]:
                                print(f"SET_ALREADY_COMPLETE {tag} {name}", flush=True)
                                continue
                    completed = self.historical(tag, image)
                    positions = {e['name']: i for i, e in enumerate(image['entries'])}
                    # A new layer may avoid the old flat m8/load hang. Test one
                    # kernel first, rather than exposing a mixed dose to that
                    # already observed hardware class. Never skip its siblings.
                    if name == 'flat_conv2_2_100':
                        proven_class = False
                        for evidence in _ws.glob_paths(_ws.resource(_workspace_root / 'experiments/fpga/results/doses'), '*/*/metadata.json'):
                            prior = json.loads(evidence.read_text())
                            if (prior.get('tag') == tag and prior.get('binary', '').startswith('flat_')
                                    and prior.get('status') == 'timeout' and prior.get('count') == 1
                                    and re.search(r'(?:^g_m8_.*_ld$|_m8_ld$)', prior['selected_kernels'][0])):
                                proven_class = True
                                break
                        risky = [e for e in image['entries'] if self.signature(tag, image, e)[2:] == (8, 0)]
                        observed = {line.split()[0] for d in completed for line in d['rows']}
                        missing = {r['kernel'] for r in self.state['missing'] if r['tag'] == tag and r['binary'] == name}
                        if proven_class and risky and not (observed | missing).intersection(e['name'] for e in risky):
                            entry = risky[0]
                            print(f"CLASS_PREFLIGHT {tag} {name} {entry['name']} timeout=20", flush=True)
                            completed += self.dose(tag, image, [entry], positions[entry['name']], 1)
                    while True:
                        done = {line.split()[0] for d in completed for line in d['rows']}
                        done.update(r['kernel'] for r in self.state['missing']
                                    if r['tag'] == tag and r['binary'] == name)
                        remaining = [e for e in image['entries'] if e['name'] not in done
                                     and (not name.startswith('nchwc_') or self.args.nchwc_modes == 'all' or e['name'].endswith('_db'))]
                        if not remaining:
                            break
                        healthy = [e for e in remaining if self.signature(tag, image, e) not in self.suspects]
                        selected = healthy[:self.args.chunk_size] if healthy else remaining[:1]
                        retry = 1 if not healthy else 0
                        completed += self.dose(tag, image, selected, positions[selected[0]['name']], retry)
                    self.aggregate(tag, image, completed)
                subprocess.run([sys.executable, str(_ws.resource(_workspace_root / 'tools/fpga/export_all_measurements.py'))], check=True)
            self.state["finished"] = now()
        except BaseException as exc:
            self.state.update(stopped=now(), error=str(exc))
            raise
        finally:
            self.persist()
            if not self.args.keep_mounted:
                unmount_board()
        print("DOSE_SWEEP_DONE " + str(self.state_file), flush=True)
        return int(bool(self.state["missing"]) or any(not r["clean"] for r in self.state["completed"]))


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--tags", nargs="+", choices=TAGS, default=list(DEFAULT_TAGS))
    ap.add_argument("--names", nargs="+", choices=NAMES, default=list(NAMES))
    ap.add_argument("--chunk-size", type=int, default=50)
    ap.add_argument("--timeout", type=int, default=60)
    ap.add_argument("--keep-mounted", action="store_true")
    ap.add_argument("--nchwc-modes", choices=("all", "db"), default="db", help="restrict future NCHWc doses; retain already measured variants")
    ap.add_argument("--plan", action="store_true")
    args = ap.parse_args()
    if not 1 <= args.chunk_size <= 100 or not 10 <= args.timeout <= 300:
        ap.error("chunk-size must be 1..100 and timeout 10..300 seconds")
    if args.plan:
        for name in args.names:
            image = image_info(name)
            selected = [e for e in image["entries"] if not name.startswith("nchwc_") or args.nchwc_modes == "all" or e["name"].endswith("_db")]
            print(name, len(selected), "selected kernels /", len(image["entries"]), "in image", (len(selected)+args.chunk_size-1)//args.chunk_size,
                  "doses", image["md5"])
        return 0
    return Sweep(args).run()


if __name__ == "__main__":
    raise SystemExit(main())
