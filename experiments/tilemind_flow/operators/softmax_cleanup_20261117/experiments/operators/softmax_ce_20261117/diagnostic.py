#!/usr/bin/env python3
"""Untimed phase milestones to localize FPGA stalls; never performance data."""
import copy
import json
import os
import shutil
import flow as f
s=f.backend.load('ce_diagnostic_sweep',f.HERE.parent/'fpga_register_sweep_20261117/sweep.py')
diag=f.backend.load('ce_diagnostic_flush',s.HERE/'diagnostics_v2.py')
built=json.loads((s.HERE/'BUILT_softmax_ce.json').read_text())
image=next(x for x in built['images'] if x['spike_vlen']==512)
old=s.HERE/'inputs'/image['image_key'];d=s.HERE/'inputs'/'softmax_ce_phase_diagnostic';d.mkdir(exist_ok=True)
for name in image['inputs']['files']:shutil.copyfile(old/name,d/name)
source=(d/'source.c').read_text().replace('void kernel(void)',
 '#include <printf.h>\nvoid diagnostic_flush(void);\n#define CE_MARK(s) do {if(operator_batch==0){printf_("DIAG CE %s\\n",s);diagnostic_flush();}}while(0)\nvoid kernel(void)')
source=source.replace('maximum[operator_batch] = I[operator_batch][0];','CE_MARK("MAX_START");\nmaximum[operator_batch] = I[operator_batch][0];')
marker='asm volatile("vfmv.f.s %0, v31"';start=source.index(marker);end=source.index(';',start)+1
source=source[:end]+'\nCE_MARK("MAX_DONE");'+source[end:]
source=source.replace('total[operator_batch] = 0.0f;','CE_MARK("EXP_DONE");\ntotal[operator_batch] = 0.0f;')
source=source.replace('inverse[operator_batch] = 1.0f / total[operator_batch];','CE_MARK("SUM_DONE");\ninverse[operator_batch] = 1.0f / total[operator_batch];\nCE_MARK("INVERSE_DONE");')
line='loss[0] += logf(total[operator_batch]) + (maximum[operator_batch] - I[operator_batch][labels[operator_batch]]);'
assert line in source
source=source.replace(line,line+'\nCE_MARK("LOG_DONE");')
source=source.replace('    label_value[operator_batch]', '    CE_MARK("NORMALIZE_DONE");\n    label_value[operator_batch]',1)
source=source.replace('loss[0] *= 1.0f / 32.0f;','printf_("DIAG CE ALL_SAMPLES_DONE\\n");diagnostic_flush();\nloss[0] *= 1.0f / 32.0f;')
(d/'source.c').write_text(source)
for name in ('driver.c','measurement.c'):
 t=(d/name).read_text();t=t.replace('int main(',diag.FLUSH+'\nint main(')
 if name=='measurement.c':
  t=t.replace('initialize(0);expected_offset=0;','printf("DIAG CE ENTER\\n");diagnostic_flush();initialize(0);expected_offset=0;printf("DIAG CE INITIALIZED\\n");diagnostic_flush();')
 (d/name).write_text(t)
e=copy.deepcopy(image['aliases'][0]);e.update(case='softmax_ce_phase_diagnostic',kind='diagnostic',source=str((d/'source.c').relative_to(s.ROOT)),source_sha256=s.sha(d/'source.c'))
job=dict(image_key=d.name,identity=e['case'],aliases=[e],vlen=512,outputs=image['outputs'],input_hashes={name:s.sha(d/name) for name in image['inputs']['files']},diagnostic=True)
s.save(s.HERE/'inputs/jobs_softmax_ce_diagnostic.json',[job]);print('DIAGNOSTIC PREPARED')
