#!/usr/bin/env python3
"""Whole-layer dInput/dWeights reports from the completed FPGA sweeps."""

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

import argparse, csv, hashlib, json, re, shutil; from workspace_paths import os
from collections import Counter
from pathlib import Path
os.environ.setdefault('MPLCONFIGDIR','/tmp/backward_matplotlib')
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.backends.backend_pdf import PdfPages
import numpy as np

ROOT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared')
TAGS=['L2_V256','L4_V512','L2_V1024','L4_V2048','L2_V4096','L4_V8192']
PAIRS=[(16,'L2_V256','L4_V512'),(64,'L2_V1024','L4_V2048'),(256,'L2_V4096','L4_V8192')]
LAYERS=['conv1_2','conv2_2']
NAMES={'flat':'Flat reduction','nchw':'NCHW reduction','nhwc':'NHWC','im2col':'im2col + GEMM'}
COLORS={'flat':'#0072B2','nchw':'#D89000','nhwc':'#009E73','im2col':'#CC79A7'}
plt.rcParams.update({'font.size':10,'axes.titlesize':12,'figure.titlesize':18,
    'axes.spines.top':False,'axes.spines.right':False,'axes.grid':True,'grid.alpha':.18,
    'savefig.dpi':160,'pdf.fonttype':42})
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def best(rows):return min(rows,key=lambda r:(r['cycles'],r['name'])) if rows else None
def writecsv(p,rows):
    if not rows:return
    with p.open('w',newline='') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
def load(suite):
    folder=_ws.resource(_ws.resource(_workspace_root / 'tools/fpga')/f'{suite}_n32_exhaustive')
    selection=json.loads((_ws.resource(folder/'selection.json')).read_text())
    specs={(r['group'],r['name']):r for r in selection['rows']}
    images=json.loads((_ws.resource(folder/'images.json')).read_text())['images']
    image_md5={(r['group'],r['name']):r['binary_md5'] for r in images}
    rows=list(csv.DictReader((_ws.resource(folder/'measurements_total.csv')).open()));seen=set();evidence=[]
    expected={(tag,r['group'],r['name']) for r in selection['rows'] for tag in r['eligible_tags']}
    for r in rows:
        key=(r['tag'],r['group'],r['name']);assert key in expected and key not in seen;seen.add(key)
        spec=specs[key[1:]];p=_ws.resource(ROOT/r['metadata']);m=json.loads(p.read_text());raw=_ws.resource(p.with_name('result.txt'))
        assert m['result_sha256']==sha(raw)
        assert (m['tag'],m['group'],m['names'][0])==key and len(m['names'])==1
        assert m['binary_md5']==image_md5[key[1:]] and m['timeout']==10
        if r['status'] in ('PASS','FAIL'):
            rr=m['results'][0];assert m['status']=='complete' and rr['status']==r['status']
            r['cycles']=int(r['cycles']);assert rr['cycles']==r['cycles']>0
            assert rr['name']==r['name']
            assert re.search(r'^WHOLE '+re.escape(r['name'])+' cycles='+str(r['cycles'])+'$',raw.read_text(),re.M)
        else:assert r['status']==m['status'].upper()
        r['category']='im2col' if r.get('implementation')=='im2col_gemm' else r['layout']
        r['lmul']=int(r['lmul']);r['factors']=spec['factors'];r['schedule']=spec.get('schedule',spec['mode'])
        evidence.append(dict(metadata=r['metadata'],metadata_sha256=sha(p),result_sha256=sha(raw)))
    assert seen==expected
    coverage=json.loads((_ws.resource(folder/'coverage.json')).read_text())
    assert len(rows)==coverage['expected_executions'] and coverage['all_attempted']
    return folder,rows,coverage,evidence

class Report:
    def __init__(self,suite):
        self.suite=suite;self.folder,self.rows,self.coverage,self.evidence=load(suite)
        self.out=_ws.resource(self.folder/'plots');self.out.mkdir(exist_ok=True)
        self.title='dInput' if suite=='dinput' else 'dWeights'
        self.names=dict(NAMES)
        if suite=='dinput':self.names.update(flat='Flat',nchw='NCHW')
        self.cats=['flat','nchw','nhwc']+(['im2col'] if suite=='dweights' else [])
        self.pages=[];self.winners=[];self.lmul_winners=[];self.scaling=[]
    def subset(self,layer,cat,tag,lmul=None,schedule=None,passes=True):
        return [r for r in self.rows if r['layer']==layer and r['category']==cat and r['tag']==tag
                and (not passes or r['status']=='PASS') and (lmul is None or r['lmul']==lmul)
                and (schedule is None or r['schedule']==schedule)]
    def page(self,title,subtitle):
        f=plt.figure(figsize=(14,8));f.suptitle(self.title+' | '+title,x=.055,y=.96,ha='left',weight='bold')
        f.text(.055,.90,subtitle,fontsize=10.5,color='#444444')
        f.text(.055,.025,'FP32 | batch 32 | one dataset | whole-layer cycles | PASS results only in performance plots',fontsize=9,color='#555555')
        return f
    def emit(self,f,name):
        f.text(.955,.025,str(len(self.pages)+1),ha='right',fontsize=9)
        self.pdf.savefig(f);f.savefig(self.out/(name+'.png'));f.savefig(self.out/(name+'.svg'));f.savefig(self.out/(name+'.pdf'))
        self.pages.append(name);plt.close(f)
    def factors(self,r):
        f=r['factors']
        if self.suite=='dweights':return f'k{f.get("k",1)} c{f.get("c",1)}\nr{f.get("r",1)} s{f.get("s",1)}'
        if r['category']=='flat':return f'n{f.get("n",1)} c{f.get("c",1)}'
        return f'n{f.get("n",1)} c{f.get("c",1)}\nh{f.get("h",1)} w{f.get("w",1)}'
    def record(self,r):
        return dict(layer=r['layer'],category=r['category'],tag=r['tag'],name=r['name'],LMUL=r['lmul'],
            schedule=r['schedule'],registers=r['registers'],factors=json.dumps(r['factors'],sort_keys=True),cycles=r['cycles'],metadata=r['metadata'])
    def coverage_page(self):
        f=self.page('coverage and measurement scope','Completed sweep across all six architecture combinations; missing valid results remain explicitly unavailable.')
        ax=f.add_axes([.08,.40,.85,.40]);x=np.arange(6);bottom=np.zeros(6)
        for status,color in [('PASS','#009E73'),('FAIL','#D55E00'),('TIMEOUT','#999999')]:
            values=np.array([sum(r['tag']==t and r['status']==status for r in self.rows) for t in TAGS])
            ax.bar(x,values,bottom=bottom,color=color,label=status)
            for i,v in enumerate(values):
                if v:ax.text(i,bottom[i]+v/2,str(v),ha='center',va='center',color='white',fontsize=10)
            bottom+=values
        ax.set_xticks(x,[t.replace('_',' / ') for t in TAGS]);ax.set_ylabel('Attempted kernels');ax.legend(ncol=3,loc='upper right')
        c=Counter(r['status'] for r in self.rows)
        f.text(.08,.28,f'{len(self.rows)} attempts: {c["PASS"]} PASS, {c["FAIL"]} numerical FAIL, {c["TIMEOUT"]} timeout. No unattempted eligible runs.',fontsize=12,weight='bold')
        scope='padding + dInput kernel + output compaction (Flat only)' if self.suite=='dinput' else 'padding + dWeights kernel, including im2col/GEMM workspace work; no output compaction'
        f.text(.08,.20,'Timing: '+scope+'.\nOne fenced interval, without fences between these components. Older kernel-only timings are excluded.',fontsize=10.5)
        note='Numerical FAIL results occur in Flat/NCHW reduction kernels; the root cause remains unresolved.' if self.suite=='dweights' else 'Timeouts are incomplete attempts, not zero-cycle or 10-second performance measurements.'
        f.text(.08,.11,note+'\nWinner means fastest PASS among the tested candidates; candidate availability differs by architecture.',fontsize=10.5)
        self.emit(f,'00_coverage')
    def best_page(self,layer):
        f=self.page(layer+': best implementation per architecture','Each bar is the fastest PASS kernel for a layout/dataflow; N/A means no successful measurement.')
        ax=f.add_axes([.08,.27,.86,.53]);x=np.arange(6);width=.78/len(self.cats)
        ceiling=max(r['cycles']/1e6 for cat in self.cats for t in TAGS if (r:=best(self.subset(layer,cat,t))))
        for i,cat in enumerate(self.cats):
            wins=[best(self.subset(layer,cat,t)) for t in TAGS];vals=[r['cycles']/1e6 if r else 0 for r in wins]
            pos=x+(i-(len(self.cats)-1)/2)*width
            bars=ax.bar(pos,vals,width*.94,label=self.names[cat],color=COLORS[cat])
            for bar,r in zip(bars,wins):
                if r:
                    self.winners.append(self.record(r));label=f'{r["cycles"]/1e6:.1f}'
                else:label='N/A'
                ax.annotate(label,(bar.get_x()+bar.get_width()/2,bar.get_height()),xytext=(0,4),textcoords='offset points',ha='center',fontsize=8,rotation=90 if r else 0)
        ax.set_ylim(0,ceiling*1.24);ax.set_xticks(x,[t.replace('_',' / ') for t in TAGS]);ax.set_ylabel('Whole-layer cycles (millions) — lower is better');ax.legend(ncol=len(self.cats),loc='upper right',fontsize=9)
        f.text(.08,.13,'Best blocks and schedules are exported in winners.csv. Flat/NCHW dWeights use spatial vector reductions;\nNHWC vectorizes output channels. im2col + GEMM includes its workspace preparation.',fontsize=10) if self.suite=='dweights' else f.text(.08,.13,'Results include all layer preparation and Flat compaction. These bars compare layouts with their own\nbest measured block and LMUL; they do not hold the unroll fixed.',fontsize=10)
        self.emit(f,'01_best_'+layer)
    def scaling_page(self,layer,fixed=False):
        mode='fixed kernel' if fixed else 'retuned best kernel'
        f=self.page(layer+': scaling with '+mode,'Fixed vector bytes per lane within each panel; lane count and VLEN double together from left to right.')
        for i,(ratio,ta,tb) in enumerate(PAIRS):
            ax=f.add_axes([.075+i*.305,.31,.26,.47]);ratios=[]
            for cat in self.cats:
                a=best(self.subset(layer,cat,ta));b=best(self.subset(layer,cat,tb))
                if fixed:
                    b=next((r for r in self.subset(layer,cat,tb) if a and r['name']==a['name']),None)
                vals=[a['cycles']/1e6 if a else np.nan,b['cycles']/1e6 if b else np.nan]
                ax.plot([2,4],vals,'-o',lw=1.8,color=COLORS[cat],label=self.names[cat])
                if a and b:
                    speed=a['cycles']/b['cycles'];ratios.append(f'{self.names[cat]} {speed:.2f}×')
                    self.scaling.append(dict(layer=layer,category=cat,mode=mode,bytes_per_lane=ratio,
                        from_tag=ta,to_tag=tb,from_kernel=a['name'],to_kernel=b['name'],from_cycles=a['cycles'],to_cycles=b['cycles'],speedup=speed))
            ax.set_title(f'{ratio} vector bytes / lane');ax.set_xticks([2,4],[f'2 lanes\nVLEN {ta.split("_V")[1]}',f'4 lanes\nVLEN {tb.split("_V")[1]}'])
            ax.set_ylabel('Whole-layer cycles (millions)');ax.legend(fontsize=8,loc='best')
            f.text(.075+i*.305,.13,'\n'.join(ratios) if ratios else 'No successful comparable pair.',fontsize=9)
        f.text(.075,.065,('Fixed: retain the best L2 kernel within each pair; draw L4 only when that exact kernel passed.' if fixed else 'Retuned: choose the fastest PASS independently at each endpoint. Speedup includes changes in the winning kernel.'),fontsize=9)
        self.emit(f,'02_scaling_'+('fixed_' if fixed else 'retuned_')+layer)
    def unroll_page(self,layer,cat):
        f=self.page(layer+' / '+self.names[cat]+': best block by LMUL','Each bar selects the fastest PASS block for one LMUL. Labels give unroll factors and schedule.')
        allwins=[best(self.subset(layer,cat,t,m)) for t in TAGS for m in (1,2,4,8)]
        ymax=max((r['cycles']/1e6 for r in allwins if r),default=1)*1.38
        for i,t in enumerate(TAGS):
            ax=f.add_axes([.075+(i%3)*.305,.56-(i//3)*.30,.26,.235])
            wins=[best(self.subset(layer,cat,t,m)) for m in (1,2,4,8)]
            for j,(m,r) in enumerate(zip((1,2,4,8),wins)):
                if r:
                    ax.bar(j,r['cycles']/1e6,color=COLORS[cat],width=.65)
                    ax.text(j,r['cycles']/1e6+ymax*.025,self.factors(r)+'\n'+r['schedule'],ha='center',fontsize=7)
                    self.lmul_winners.append(self.record(r))
                else:ax.text(j,ymax*.06,'N/A',ha='center',fontsize=8,color='#777777')
            ax.set_title(t.replace('_',' / '),fontsize=10);ax.set_xticks(range(4),['m1','m2','m4','m8']);ax.set_ylim(0,ymax);ax.set_ylabel('Cycles (M)',fontsize=9);ax.tick_params(labelsize=8)
        f.text(.075,.10,'Factors are selected jointly; this is not a one-dimensional unroll sweep. The tested maximal blocks\nneed not have identical factors across LMULs or architectures. N/A includes timeout, failed or ineligible cases.',fontsize=10)
        self.emit(f,'03_best_unroll_'+cat+'_'+layer)
    def schedule_page(self,layer):
        f=self.page(layer+': reduction load/slide schedules','Fastest PASS for each schedule and architecture, with independent block selection.')
        for i,cat in enumerate(('flat','nchw')):
            ax=f.add_axes([.08+i*.47,.31,.40,.48]);x=np.arange(6)
            for j,(sched,color) in enumerate([('sl','#0072B2'),('sl_pipe','#D55E00')]):
                wins=[best(self.subset(layer,cat,t,schedule=sched)) for t in TAGS]
                bars=ax.bar(x+(j-.5)*.34,[r['cycles']/1e6 if r else 0 for r in wins],width=.32,label=sched,color=color)
                for bar,r in zip(bars,wins):
                    if not r:ax.text(bar.get_x()+bar.get_width()/2,0,'N/A',rotation=90,ha='center',va='bottom',fontsize=7)
            ax.set_xticks(x,[t.replace('_','\n') for t in TAGS],fontsize=8);ax.set_title(self.names[cat]);ax.set_ylabel('Whole-layer cycles (M)');ax.legend()
        f.text(.08,.13,'sl: slide-based schedule. sl_pipe: pipelined slide schedule with additional input buffers.\nNumerical failures are excluded; a missing schedule is not evidence of poor speed.',fontsize=10)
        self.emit(f,'04_reduction_schedules_'+layer)
    def generate(self):
        filename=('DINPUT' if self.suite=='dinput' else 'DWEIGHTS')+'_PRESENTATION_PLOTS.pdf'
        with PdfPages(self.out/filename,metadata={'Title':self.title+' whole-layer FPGA results'}) as self.pdf:
            self.coverage_page()
            for layer in LAYERS:
                self.best_page(layer);self.scaling_page(layer);self.scaling_page(layer,True)
                for cat in ('flat','nchw','nhwc'):self.unroll_page(layer,cat)
                if self.suite=='dweights':self.schedule_page(layer)
        writecsv(_ws.resource(self.out/'winners.csv'),self.winners);writecsv(_ws.resource(self.out/'best_per_lmul.csv'),self.lmul_winners);writecsv(_ws.resource(self.out/'scaling.csv'),self.scaling)
        manifest=dict(suite=self.suite,pdf=filename,pages=self.pages,coverage={s:sum(r['status']==s for r in self.rows) for s in ('PASS','FAIL','TIMEOUT')},
            timing=self.coverage['timing'],csv_sha256=sha(_ws.resource(self.folder/'measurements_total.csv')),selection_sha256=sha(_ws.resource(self.folder/'selection.json')),
            script_sha256=sha(_ws.resource(Path(__file__))),evidence=self.evidence,performance_filter='PASS only',old_kernel_only_data_used=False)
        (_ws.resource(self.out/'manifest.json')).write_text(json.dumps(manifest,indent=2)+'\n')
        (_ws.resource(self.out/'README.md')).write_text('# '+self.title+' whole-layer presentation plots\n\n[PDF report]('+filename+')\n\n'
            'English labels. Coverage, best layout/dataflow per architecture, retuned and fixed-kernel scaling at constant vector bytes per lane, '
            'and best unroll block per LMUL. dWeights additionally compares reduction schedules. All six bitstreams and both layers are included.\n\n'
            'Only PASS results enter performance plots. N/A never means zero cycles. Numerical FAIL and timeout counts are shown separately. '
            'The dWeights reduction numerical failures remain unresolved; the valid subset does not establish full implementation correctness.\n\n'
            'Current whole-layer measurements replace earlier kernel-only figures. Single executions; no statistical error bars.\n\n'
            '[Winners](winners.csv) · [Best per LMUL](best_per_lmul.csv) · [Scaling](scaling.csv) · [Evidence and hashes](manifest.json)\n\n'
            'Regenerate: `python3 fpga/plot_backward_presentation.py --suite '+self.suite+'`\n')
        if self.suite=='dinput':
            legacy=_ws.resource(_workspace_root / 'experiments/fpga/dinput_n32_single/plots')
            legacy.mkdir(parents=True,exist_ok=True)
            shutil.copy2(self.out/filename,_ws.resource(legacy/filename))
            (_ws.resource(legacy/'README.md')).write_text('# dInput presentation report — updated whole-layer measurements\n\n'
                '[Updated PDF](DINPUT_PRESENTATION_PLOTS.pdf) · [Current figures and tables](../../dinput_n32_exhaustive/plots/README.md)\n\n'
                'The combined PDF now uses the completed whole-layer sweep: 981 attempts, 698 PASS and 283 timeouts. '
                'Timing includes padding + kernel + Flat compaction. It replaces the older 355-PASS kernel-only report.\n\n'
                'The other standalone figures, tables and ZIP previously stored in this historical folder remain kernel-only; '
                'use the current figures and tables linked above for the updated measurements.\n\n'
                'Regenerate: `python3 fpga/plot_dinput_presentation.py` or `python3 fpga/plot_backward_presentation.py --suite dinput`.\n')
        print(self.out/filename,len(self.pages),'pages')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--suite',choices=['dinput','dweights','both'],default='both');args=p.parse_args()
    for suite in (['dinput','dweights'] if args.suite=='both' else [args.suite]):Report(suite).generate()
