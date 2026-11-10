#!/usr/bin/env python3
"""Maintain durable progress and publish the finished, audited study artifacts."""
import argparse,hashlib,json,subprocess,time,zipfile
from pathlib import Path
from pilot import ROOT
OUT=ROOT/'input_stationary/spike'
def running():
    found=[]
    for path in Path('/proc').iterdir():
        if not path.name.isdigit():continue
        try:argv=(path/'cmdline').read_bytes().split(b'\0')
        except OSError:continue
        if len(argv)>1 and argv[0].endswith(b'python3') and argv[1]==b'input_stationary/spike.py':found.append(int(path.name))
    return found
def report():
    subprocess.run(['python3',str(ROOT/'input_stationary/spike_report.py')],check=True,stdout=subprocess.DEVNULL)
    status=json.loads((OUT/'status.json').read_text())
    print(time.strftime('%H:%M:%S'),status['checks'],'/',status['expected_checks'],status['status_counts'],'runners',running(),flush=True)
    return status
def publish(status):
    assert status['complete'] and not status['status_counts'].get('FAIL')
    subprocess.run(['python3',str(ROOT/'input_stationary/spike_plots.py')],check=True)
    if (OUT/'best_cases/summary.json').exists():
        subprocess.run(['python3',str(ROOT/'input_stationary/spike_best_report.py')],check=True)
    paths=[]
    for pattern in ('*.md','*.json','*.csv','runs/*.json','runs/*.log','plots/*','trace_bin/*record.json','histogram_validation/summary.json','memory/pilot_summary.json','memory/pilot_measurements.csv','best_cases/*','memory/shortlist/*.json','memory/shortlist/*.log','matched_controls/**/*.json','matched_controls/**/*.csv','matched_controls/**/*.md','matched_controls/**/*.c','matched_controls/**/*.log'):
        paths+=list(OUT.glob(pattern))
    paths=list(dict.fromkeys(p for p in paths if p.is_file() and p.name!='artifact_hashes.json'))
    sources=[ROOT/'input_stationary'/name for name in ('spike.py','spike_crt.S','spike_runtime.c','spike_report.py','spike_plots.py','spike_memory.py','spike_vl_trace.h','build_histogram_spike.py','validate_histogram_spike.py','spike_monitor.py','spike_controls.py','spike_control_memory.py','spike_control_report.py','spike_best.py','spike_best_report.py')]
    provenance={str(p.relative_to(ROOT)):hashlib.sha256(p.read_bytes()).hexdigest() for p in paths+sources}
    manifest=OUT/'artifact_hashes.json';manifest.write_text(json.dumps(provenance,indent=2)+'\n')
    archive=ROOT/'input_stationary/SPIKE_RESULTS.zip'
    with zipfile.ZipFile(archive,'w',zipfile.ZIP_DEFLATED) as z:
        for p in paths+sources+[manifest]:z.write(p,str(p.relative_to(ROOT)))
    with zipfile.ZipFile(archive) as z:assert z.testzip() is None
    print('PUBLISHED',archive,'bytes',archive.stat().st_size,flush=True)
def main():
    ap=argparse.ArgumentParser();ap.add_argument('--follow',action='store_true');ap.add_argument('--interval',type=int,default=50);args=ap.parse_args()
    while True:
        status=report()
        if status['complete'] and not running():publish(status);return
        if not running():raise RuntimeError('Primary runners stopped before the target was complete; inspect logs and resume successful caches')
        if not args.follow:return
        time.sleep(args.interval)
if __name__=='__main__':main()
