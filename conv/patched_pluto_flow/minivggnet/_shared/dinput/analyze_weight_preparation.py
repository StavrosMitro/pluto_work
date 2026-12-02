#!/usr/bin/env python3
"""Theoretical FP32 dInput weight rotation/packing cost; no kernels executed."""

# Resolve workspace resources from their canonical locations.
from pathlib import Path as _WorkspacePath
import sys as _workspace_sys
_workspace_root = next(p for p in _WorkspacePath(__file__).resolve().parents
                       if (p / '.workspace-root').is_file() or (p / '.git').is_dir())
_workspace_sys.path.insert(0, str(_workspace_root / 'lib'))
import workspace_paths as _ws
_workspace_sys.path[:0] = [str(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput'),
                         str(_workspace_root / 'lib/conv'),
                         str(_workspace_root / 'tools/conv')]

import csv
import hashlib
import json
from workspace_paths import os
from pathlib import Path

HERE=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput')
OUT=_ws.resource(_workspace_root / 'conv/minivggnet/_shared/dinput/notes/weight_preparation_analysis')
BYTES=4
ALPHAS=(1,4,16) # Sustained dInput MAC/s divided by effective logical packing B/s.


def case(meta):
    s=meta['shape'];n,c,k,h,w=(s[a] for a in ('N','C','K','P','Q'))
    e=c*k*9;reuse=n*h*w;traffic=2*BYTES*e;macs=e*reuse
    return dict(layer=meta['layer'],batch=n,C=c,K=k,H=h,W=w,
                weight_elements=e,weight_bytes=BYTES*e,packing_logical_bytes=traffic,
                packing_reads=e,packing_writes=e,additional_buffer_bytes=BYTES*e,
                dense_macs=macs,dense_flops=2*macs,weight_reuse=reuse,
                valid_contribution_macs=n*c*k*(3*h-2)*(3*w-2),
                flat_stream_macs=n*c*k*h*(w+2)*9,
                packing_bytes_per_dense_mac=traffic/macs,
                relative_time_overhead_percent={str(a):100*8*a/reuse for a in ALPHAS},
                maximum_alpha_for_overhead_below={str(p)+'pct':(p/100)*reuse/8 for p in (1,5,10)},
                hypothetical_packing_time_us={str(b)+'GBps':traffic/(b*1e9)*1e6 for b in (.1,1,10)})


def plot(rows):
    os.environ.setdefault('MPLCONFIGDIR',str(_ws.resource(OUT/'.matplotlib_cache')))
    import matplotlib
    matplotlib.use('Agg')
    import matplotlib.pyplot as plt
    import numpy as np
    plt.rcParams.update({'font.size':10,'svg.fonttype':'none','pdf.fonttype':42})
    fig,(ax,bx)=plt.subplots(1,2,figsize=(14.8,5.4),gridspec_kw={'width_ratios':[1.25,1]})
    x=np.geomspace(16,262144,350)
    for alpha in ALPHAS:
        ax.plot(x,100*8*alpha/x,label=rf'$\alpha={alpha}$ MAC/byte',lw=2)
    ax.axvspan(4096,65536,color='#5da971',alpha=.1,label='Our batch/spatial reuse range')
    for y,style in [(1,'--'),(5,':')]:
        ax.axhline(y,color='.5',ls=style,lw=.9)
        ax.text(180000,y*1.08,f'{y}% threshold',ha='right',fontsize=8,color='.35')
    for reuse,label in [(4096,'conv2_2, N=16'),(16384,'conv1_2, N=16\nconv2_2, N=64'),(65536,'conv1_2, N=64')]:
        y=100*8*4/reuse;ax.scatter(reuse,y,c='#d66a27',s=35,zorder=5)
        ax.annotate(label,(reuse,y),xytext=(10,13),textcoords='offset points',fontsize=8,arrowprops={'arrowstyle':'-','color':'.5','lw':.5})
    ax.scatter(49,100*8*4/49,c='#a82828',s=40,zorder=5)
    ax.annotate('N=1, 7 x 7\n65.3% at alpha=4',(49,100*8*4/49),xytext=(14,-5),textcoords='offset points',fontsize=8,color='#8b2222')
    ax.set(xscale='log',yscale='log',xlim=(16,262144),ylim=(.002,1200),
           xlabel='Weight reuse: batch x spatial positions (N x H x W)',
           ylabel='Preparation time / kernel time (%)',title='Amortization of one weight preparation')
    ax.grid(True,which='both',alpha=.16);ax.legend(loc='upper right',fontsize=8)
    names=[r['layer']+'\nN='+str(r['batch']) for r in rows]
    values=[r['relative_time_overhead_percent']['4'] for r in rows]
    bars=bx.bar(range(len(rows)),values,color=['#487cac' if r['layer']=='conv1_2' else '#d18a42' for r in rows],width=.66)
    for b,y in zip(bars,values):bx.text(b.get_x()+b.get_width()/2,y+.025,f'{y:.3f}%',ha='center',fontsize=8)
    bx.axhline(1,color='.45',ls='--',lw=1);bx.text(5.45,1.02,'1%',ha='right',color='.4',fontsize=9)
    bx.set(xticks=range(len(rows)),xticklabels=names,ylim=(0,1.18),ylabel='Preparation time / kernel time (%)',title='Our layers: one preparation per batch\nHypothetical alpha = 4 MAC/byte')
    bx.grid(axis='y',alpha=.17);bx.set_axisbelow(True)
    fig.suptitle('dInput weight preparation overhead — theoretical model',fontsize=14,y=.99)
    fig.text(.5,.015,'Fused FP32 rotation + packing: one read and one write per weight. Setup/synchronization excluded. Rates are illustrative, not FPGA measurements.',ha='center',fontsize=9)
    fig.tight_layout(rect=(0,.055,1,.94))
    for ext in ('png','svg','pdf'):fig.savefig(_ws.resource(OUT/('weight_preparation_overhead.'+ext)),dpi=180)
    plt.close(fig)


def main():
    OUT.mkdir(exist_ok=True)
    source=_ws.resource(_workspace_root / 'conv/patched_pluto_flow/minivggnet/_shared/dinput/paired/summary.json');data=json.loads(source.read_text())
    metas=[m for m in data['results'] if m['mode']=='noskew' and m['layout']=='nchw']
    rows=sorted((case(m) for m in metas),key=lambda r:(r['layer'],r['batch']))
    examples=[dict(name=name,N=n,H=h,W=w,reuse=n*h*w,relative_overhead_percent_alpha4=100*8*4/(n*h*w))
              for name,n,h,w in [('conv1_2 single sample',1,32,32),('conv2_2 single sample',1,16,16),('small spatial map, single sample',1,7,7),('small spatial map, batch16',16,7,7)]]
    result=dict(scope='3x3 stride1 pad1, FP32, dense padded dInput MAC count',
                definition='alpha = sustained kernel MAC/s / effective logical packing bytes/s',
                assumptions=['One fused rotation/channel-layout packing pass per unchanged weight version, reused across the whole batch.',
                             'One FP32 read and one FP32 write per weight; logical traffic, not guaranteed DDR traffic.',
                             'Zero fixed setup time in numeric examples; packing and kernel rates are hypothetical.',
                             'No measured FPGA packing bandwidth, dInput throughput or overhead is available.'],
                source=str(_ws.relative(source, HERE.parent)),source_sha256=hashlib.sha256(source.read_bytes()).hexdigest(),analysis_script_sha256=hashlib.sha256(_ws.resource(Path(__file__)).read_bytes()).hexdigest(),
                rows=rows,hypothetical_examples=examples,alpha_values=ALPHAS,
                model='Tprep = L + 8*E/B; Tkernel = E*N*H*W/P; relative extra time r = L/Tkernel + 8*alpha/(N*H*W)',
                fpga_run=False,kernels_executed=False)
    (_ws.resource(OUT/'analysis.json')).write_text(json.dumps(result,indent=2)+'\n')
    fields=['layer','batch','weight_elements','weight_bytes','packing_logical_bytes','weight_reuse','dense_macs']+[f'overhead_pct_alpha{a}' for a in ALPHAS]
    with (_ws.resource(OUT/'cases.csv')).open('w',newline='') as f:
        writer=csv.DictWriter(f,fieldnames=fields);writer.writeheader()
        for row in rows:
            writer.writerow({**{k:row[k] for k in fields if k in row},**{f'overhead_pct_alpha{a}':row['relative_time_overhead_percent'][str(a)] for a in ALPHAS}})
    plot(rows)
    print('THEORETICAL ONLY; no kernel runs')
    for r in rows:print(r['layer'],'N'+str(r['batch']),'weights_KiB',r['weight_bytes']/1024,'traffic_KiB',r['packing_logical_bytes']/1024,'MACs',r['dense_macs'],'reuse',r['weight_reuse'],'overhead_pct_alpha4',r['relative_time_overhead_percent']['4'])
if __name__=='__main__':main()
