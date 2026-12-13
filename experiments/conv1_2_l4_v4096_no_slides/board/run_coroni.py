#!/usr/bin/env python3
"""Run the conv1_2 no-slides binaries and their with-slides controls on the ZCU102 at coroni (Python 3.6).

    python3 run_coroni.py --worker ~/pluto_work_runs/pluto_flow_conv2_2_prepacked_20261203/scripts \
        --bins bins --out runs [--tags L2_V1024,L4_V2048,L2_V4096,L4_V4096] [--timeout 30]

bins/no_slides/<case>.bin are the binaries of ../build. bins/with_slides/<case>.bin are the original kernels
(untiled_comparison_20261118/dense_sources/2092, 2094, 2095) built with the same Makefile, source.c and measurement.c
(../with_slides), so that the only difference is the kernel. Each binary prints TIMING_ONLY cycles=... outputs=...
checksum=...; the timed region is the kernel() call, as in the 2026-11-18 runs.

The board steps (JTAG transfer, md5 of the package and of the DDR image, load, poll, condump, recovery) are the
Board class of the conv2_2 pluto_flow worker. Bitstreams are pinned by name and sha256.
"""
import argparse, json, re, sys
from pathlib import Path

CASES = ['dweights_flat', 'fwd_flat', 'dinput_nchw', 'dinput_flat']
L4_V4096 = ('cheshire_top_xilinx_L4_V4096_LLC2M_FPUS_DMA1_AXI128_noAtomics_noDbg_allfixes_20261114.bit',
            'b681977c942e6ebb8a79fa61cfdfe083a2c401ed2fbfe6a8ec18c7c78debab11')   # the bitstream of the 2026-11-18 runs


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--worker', type=Path, required=True); ap.add_argument('--bins', type=Path, required=True)
    ap.add_argument('--out', type=Path, required=True); ap.add_argument('--session', default='36487.pts-2.coroni')
    ap.add_argument('--tags', default='L2_V1024,L4_V2048,L2_V4096,L4_V4096'); ap.add_argument('--timeout', type=int, default=30)
    ap.add_argument('--cases', default=','.join(CASES))
    a = ap.parse_args()
    sys.path.insert(0, str(a.worker.resolve()))
    import worker_coroni as w
    w.BITSTREAMS['L4_V4096'] = L4_V4096
    a.out.mkdir(parents=True, exist_ok=True)
    board = w.Board(a.session, a.out)
    try:
        board.initialize()
    except TimeoutError as e:
        board.recover(a.out / 'recovery_startup', repr(e))
    res_file = a.out / 'results.json'                        # earlier rows are kept; a re-run replaces its own
    rows = json.loads(res_file.read_text()) if res_file.exists() else []
    for tag in a.tags.split(','):
        board.program(tag, a.out, 'conv1_2 slides vs no slides')
        for case in a.cases.split(','):
            for variant in ('with_slides', 'no_slides'):          # pairs run back to back on the same bitstream
                binary = (a.bins / variant / (case + '.bin')).resolve()
                task = dict(binary=str(binary), binary_sha256=w.sha(binary), binary_md5=w.md5(binary))
                d = a.out / tag / ('%s__%s' % (case, variant)); d.mkdir(parents=True, exist_ok=True)
                for attempt in range(3):
                    try:
                        board.stage(task, d); res = board.run(task, binary, d, a.timeout); break
                    except TimeoutError as e:
                        if 'board did not answer' not in str(e) or attempt == 2:
                            raise
                        board.recover(d / ('hang_%d' % (attempt + 1)), repr(e))
                        board.program(tag, a.out, 'after PS recovery')
                text = (d / 'result.txt').read_text(errors='replace')
                m = re.search(r'TIMING_ONLY cycles=(\d+) outputs=(\d+) checksum=([0-9a-f]+)', text)
                status = res['result'] if res['result'] in ('TRAP', 'TIMEOUT') else ('DONE' if m and 'POLL_DONE' in text else 'INCOMPLETE')
                row = dict(arch=tag, case=case, variant=variant, status=status, cycles=int(m.group(1)) if m else None,
                           outputs=int(m.group(2)) if m else None, checksum=m.group(3) if m else None,
                           seconds=res.get('seconds_to_done'), binary_md5=task['binary_md5'], evidence=str(d), time=w.now())
                rows = [x for x in rows if (x['arch'], x['case'], x['variant']) != (tag, case, variant)] + [row]
                print(json.dumps(row), flush=True); res_file.write_text(json.dumps(rows, indent=1))
    try:
        board.step('stty echo', 15)
    except TimeoutError:
        pass


if __name__ == '__main__':
    main()
