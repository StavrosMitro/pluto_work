from pathlib import Path
import json,re,hashlib
P=Path(__file__).resolve().parent;BASE=P.parent
suite=json.loads((BASE/'selection.json').read_text());cases=[]
for c in suite['cases']:
 src=BASE/c['directory'];dst=P/c['directory'];dst.mkdir(parents=True,exist_ok=True)
 original=(src/'separate.c').read_text();split=(src/'split.c').read_text()
 stores=re.findall(r'asm volatile\("vse32\.v (v\d+), \(%0\)" :: "r"\(&[OB](\[[^;]+?)\)\s*:',original)
 inits=list(re.finditer(r'asm volatile\("(?:vmv\.v\.i|vfmv\.v\.f) (v\d+),[^\n]+?;',split))
 assert len(stores)==len(inits),(c['kernel'],len(stores),len(inits))
 # Remove convolution operand loads, scalar-input slides and MACs only.
 split=re.sub(r'^.*asm volatile\("(?:vle32\.v|vfmacc\.|vfslide1down\.)[^\n]*\n','',split,flags=re.M)
 inits=list(re.finditer(r'asm volatile\("(?:vmv\.v\.i|vfmv\.v\.f) (v\d+),[^\n]+?;',split))
 for m,(reg,index) in reversed(list(zip(inits,stores))):
  assert m[1]==reg
  old=m[0];clobber=old[old.rfind(':')+1:].strip().removesuffix(');').strip()
  if '"memory"' not in clobber:clobber+=', "memory"'
  replacement=f'asm volatile("vle32.v {reg}, (%0)" :: "r"(&FC_STREAM{index}) : {clobber});'
  split=split[:m.start()]+replacement+split[m.end():]
 (dst/'split.c').write_text(split)
 (dst/'common.h').write_text((src/'common.h').read_text()+'\nextern float FC_STREAM[FC_N][FC_K][FC_S];\n')
 case=dict(c);case['directory']=str(dst.relative_to(BASE));case['sources']={n:hashlib.sha256((dst/n).read_bytes()).hexdigest() for n in ['split.c','common.h']};cases.append(case)
(P/'selection.json').write_text(json.dumps({'cases':cases,'selections':suite['selections']},indent=2))
driver=(BASE/'driver.c').read_text();a=driver.index('    for (int dataset=0;dataset<2;dataset++) {');b=driver.index('#ifndef FC_REFERENCE\n    printf("CHECK',a)
body='''    for (int dataset=0;dataset<1;dataset++) {
        for (size_t n=0;n<FC_N;n++) for(size_t k=0;k<FC_K;k++)
            for(size_t t=0;t<FC_S;t++) FC_STREAM[n][k][t]=(float)((int)((n*17+k*13+t)%97)-48);
        for(size_t q=0;q<sizeof(D)/sizeof(float);q++) ((float*)D)[q]=12345.0f;
        uint64_t begin=cycles();
        run_case();
        uint64_t elapsed=cycles()-begin;
        size_t bad=0;
        for(size_t n=0;n<FC_N;n++) for(size_t k=0;k<FC_K;k++)
            for(size_t y=0;y<FC_H;y++) for(size_t x=0;x<FC_H;x++)
                bad+=D[n][k][y][x]!=FC_STREAM[n][k][y*FC_WP+x];
        failures+=bad!=0;
        printf("RESULT data=%d total=%lu outputs=%lu bad=%lu\\n",dataset,(unsigned long)elapsed,(unsigned long)(sizeof(D)/sizeof(float)),(unsigned long)bad);
    }
'''
driver=driver[:a]+body+driver[b:];driver=driver.replace('float D[','float FC_STREAM[FC_N][FC_K][FC_S] __attribute__((aligned(64)));\nfloat D[',1)
(P/'driver_store_only.c').write_text(driver)
print('Prepared',len(cases),'store-only kernels; synthetic vector loads replace accumulator initialization.')
