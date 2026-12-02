from pathlib import Path
import numpy as np,json,hashlib,csv
HERE=Path(__file__).resolve().parent
actual=np.fromfile(HERE/'actual.bin',dtype='<f4');expected=np.fromfile(HERE/'expected.bin',dtype='<f4')
assert actual.size==expected.size==35328
ab=actual.view(np.uint32);eb=expected.view(np.uint32);mismatch=ab!=eb
assert mismatch.sum()==4925, 'Readback does not match finalized run mismatch count'
def ordered(bits):
 return np.where(bits & np.uint32(0x80000000),~bits,bits | np.uint32(0x80000000)).astype(np.int64)
ulp=np.abs(ordered(ab)-ordered(eb));absolute=np.abs(actual.astype(np.float64)-expected.astype(np.float64))
relative=np.divide(absolute,np.abs(expected.astype(np.float64)),out=np.full(actual.size,np.inf),where=expected!=0);relative[(expected==0)&(actual==0)]=0
segments=[('dxnorm',16384),('d_input',16384),('d_gamma',512),('d_beta',512),('S1',512),('S2',512),('inv_std',512)]
rows=[];start=0
with (HERE/'bn5_backward_L4_V4096_per_element.csv').open('w') as f:
 writer=csv.writer(f);writer.writerow(['flat_index','array','array_index','actual','expected','actual_bits','expected_bits','absolute_error','relative_error','ulp','bit_mismatch'])
 for name,count in segments:
  sl=slice(start,start+count);diff=mismatch[sl];finite=np.isfinite(actual[sl])&np.isfinite(expected[sl]);finite_abs=absolute[sl][finite];rel=relative[sl];fr=rel[np.isfinite(rel)]
  summary=dict(array=name,count=count,bit_mismatches=int(diff.sum()),max_absolute_error=float(finite_abs.max()),mean_absolute_error=float(finite_abs.mean()),max_relative_error_nonzero_expected=float(fr.max()) if fr.size else None,max_ulp=int(ulp[sl][finite].max()),nonfinite_actual=int((~np.isfinite(actual[sl])).sum()),expected_zero_actual_nonzero=int(((expected[sl]==0)&(actual[sl]!=0)).sum()),ulp_histogram={str(k):int(((ulp[sl]==k)&diff).sum()) for k in range(5)},over_4_ulp=int(((ulp[sl]>4)&diff).sum()))
  rows.append(summary)
  for i in range(start,start+count):writer.writerow([i,name,i-start,float(actual[i]),float(expected[i]),f'{ab[i]:08x}',f'{eb[i]:08x}',absolute[i],relative[i],int(ulp[i]),int(mismatch[i])])
  start+=count
assert start==actual.size
worst=np.argsort(absolute)[-10:][::-1]
result=dict(case='bn5_NC_backward_full',architecture='L4_V4096',task_id=91,source_final='../bn_seed_alignment_20261118/board_runs/g0091/FINAL.json',total=int(actual.size),bit_mismatches=int(mismatch.sum()),readback_matches_finalized_bad_count=True,actual_sha256=hashlib.sha256((HERE/'actual.bin').read_bytes()).hexdigest(),expected_sha256=hashlib.sha256((HERE/'expected.bin').read_bytes()).hexdigest(),arrays=rows,worst_absolute=[dict(index=int(i),actual=float(actual[i]),expected=float(expected[i]),absolute=float(absolute[i]),relative=float(relative[i]),ulp=int(ulp[i])) for i in worst])
(HERE/'SUMMARY.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))
