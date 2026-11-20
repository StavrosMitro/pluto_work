"""Total-layer driver adapted from the FPGA-passed Flat four-kernel driver.

No board/controller imports. The generator only returns C source.
"""


def driver(case):
    if case.get('kernel_batch')==1:return legacy_batch_driver(case)
    n,c,k,h=(case['shape'][a] for a in ('N','C','K','H'))
    layout,op=case['layout'],case['operation']
    flat,nhwc=layout=='flat',layout=='nhwc'
    di,dw=op=='dinput',op=='dweights'
    ci,co=(k,c) if di else (c,k)
    def decl(name,shape,static=False):
        return ('static ' if static else '')+'float '+name+''.join('[%d]'%x for x in shape)+' __attribute__((aligned(64)));'
    def ref(name,*indices):return name+''.join('['+str(i)+']' for i in indices)
    x=lambda nn,cc,yy,xx:ref('input',nn,yy,xx,cc) if nhwc else ref('input',nn,cc,yy,xx)
    weight=lambda kk,cc,rr,ss:ref('W',rr,ss,cc,kk) if nhwc else ref('W',kk,cc,rr,ss)
    raw=lambda kk,cc,rr,ss:ref('RAW',rr,ss,cc,kk) if nhwc else ref('RAW',kk,cc,rr,ss)
    gradient=lambda nn,kk,yy,xx:ref('G',nn,kk,yy,xx) if flat else ref('W',nn,yy,xx,kk) if nhwc else ref('W',nn,kk,yy,xx)
    dense=lambda nn,kk,yy,xx:ref('D',nn,yy,xx,kk) if nhwc else ref('D',nn,kk,yy,xx)
    dwout=lambda kk,cc,rr,ss:ref('D',rr,ss,cc,kk) if nhwc else ref('D',kk,cc,rr,ss)
    output_shape=[n,co,h,h] if flat and not dw else case['arrays']['O']
    code=['/* Adapted from flat_correction/four_v2048/driver_four.c. */',
          '#include <stdint.h>','#include <stddef.h>',
          '#if defined(FPGA) || defined(SPIKE)\n#include "printf.h"\n#else\n#include <stdio.h>\n#endif',
          '#define N %d'%n,'#define C %d'%c,'#define K %d'%k,'#define H %d'%h,
          '#define CI %d'%ci,'#define CO %d'%co,'#define WP %d'%(h+2),
          decl('I',case['arrays']['I']),decl('W',case['arrays']['W']),decl('D',output_shape),
          decl('input',[n,h,h,ci] if nhwc else [n,ci,h,h],True)]
    if flat and not dw:code.append(decl('B',case['arrays']['O']))
    if op=='fwd':code.append(decl('bias',[co]))
    if di:code.append(decl('RAW',[3,3,c,k] if nhwc else [k,c,3,3],True))
    if dw and flat:code.append(decl('G',[n,k,h,h],True))
    code+=['unsigned active_kernel;','extern const unsigned kernel_count;','void run_case(void);',
           '#ifndef FC_REFERENCE\nextern const float expected[];\n#endif',
           'static inline uint64_t cycles(void){\n#if defined(HOST_CHECK) || defined(FC_REFERENCE)\nreturn 0;\n#else\nuint64_t t; asm volatile("fence; csrr %0, cycle":"=r"(t)::"memory");return t;\n#endif\n}',
           '__attribute__((noinline)) static void zero(float *p,size_t left){\n#if defined(HOST_CHECK) || defined(FC_REFERENCE)\nfor(size_t q=0;q<left;q++)p[q]=0;\n#else\nwhile(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vmv.v.i v24,0; vse32.v v24,(%0)"::"r"(p):"v24","v25","v26","v27","v28","v29","v30","v31","memory");p+=vl;left-=vl;}\n#endif\n}',
           '__attribute__((noinline)) static void copy_row(float *d,const float *s,size_t left){\n#if defined(HOST_CHECK) || defined(FC_REFERENCE)\nfor(size_t q=0;q<left;q++)d[q]=s[q];\n#else\nwhile(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vle32.v v24,(%0); vse32.v v24,(%1)"::"r"(s),"r"(d):"v24","v25","v26","v27","v28","v29","v30","v31","memory");d+=vl;s+=vl;left-=vl;}\n#endif\n}',
           'static void poison(float *p,size_t count){for(size_t q=0;q<count;q++)p[q]=12345.0f;}',
           'static float xv(int n,int c,int y,int x,int dataset){return (float)((n*3+c*5+y*7+x*2+dataset*3)%11-5);}',
           'static float wv(int k,int c,int r,int s,int dataset){return (float)((k*3+c*5+r*7+s*11+dataset)%13-6);}',
           'static void initialize(int dataset){',
           'for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)for(int x=0;x<H;x++)'+x('n','c','y','x')+'=xv(n,c,y,x,dataset);']
    if dw:
        code+=['for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++)'+gradient('n','k','y','x')+'=xv(n,k,y,x,dataset);']
    else:
        dest=raw('k','c','r','s') if di else weight('k','c','r','s')
        code+=['for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)'+dest+'=wv(k,c,r,s,dataset);']
        if not di:code+=['for(int k=0;k<K;k++)bias[k]=(float)(k%3-1);']
    code+=['}', '__attribute__((noinline)) static void prepare(void){','zero((float*)I,sizeof(I)/sizeof(float));']
    if nhwc:code+=['for(int n=0;n<N;n++)for(int y=0;y<H;y++)copy_row(&I[n][y+1][1][0],&input[n][y][0][0],H*CI);']
    elif flat:code+=['for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)copy_row(&I[n][c][(y+1)*WP+1],&input[n][c][y][0],H);']
    else:code+=['for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)copy_row(&I[n][c][y+1][1],&input[n][c][y][0],H);']
    if di:
        code+=['for(int k=0;k<CO;k++)for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++)'+weight('k','c','r','s')+'='+raw('c','k','2-r','2-s')+';']
    if dw and flat:
        code+=['zero((float*)W,sizeof(W)/sizeof(float));',
               'for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int y=0;y<H;y++)copy_row(&W[n][k][y*WP],&G[n][k][y][0],H);']
    code+=['}', '__attribute__((noinline)) static void dense_output(void){']
    if flat and not dw:
        code+=['#if defined(HOST_CHECK) || defined(FC_REFERENCE)',
               'for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++)D[n][k][y][x]=B[n][k][y*WP+x];',
               '#else',
               'asm volatile("vsetvli zero,%0,e32,m8,ta,ma"::"r"((size_t)H):"memory");',
               'for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)asm volatile("vle32.v v24,(%0); vse32.v v24,(%1)"::"r"(&B[n][k][y*WP]),"r"(&D[n][k][y][0]):"v24","v25","v26","v27","v28","v29","v30","v31","memory");',
               '#endif']
    code+=['}', '#ifdef FC_REFERENCE','static void reference(int dataset){']
    if dw:
        code+=['for(int k=0;k<K;k++)for(int c=0;c<C;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){float sum=0;',
               'for(int n=0;n<N;n++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){int iy=y+r-1,ix=x+s-1;',
               'if(iy>=0&&iy<H&&ix>=0&&ix<H)sum+='+x('n','c','iy','ix')+'*'+gradient('n','k','y','x')+';}',
               dwout('k','c','r','s')+'=sum;}']
    else:
        seed='0.0f' if di else 'bias[k]'
        coords='int iy=y-r+1,ix=x-s+1;' if di else 'int iy=y+r-1,ix=x+s-1;'
        wt=raw('c','k','r','s') if di else weight('k','c','r','s')
        code+=['for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){float sum='+seed+';',
               'for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){'+coords,
               'if(iy>=0&&iy<H&&ix>=0&&ix<H)sum+='+x('n','c','iy','ix')+'*'+wt+';}',dense('n','k','y','x')+'=sum;}']
    code+=['}','#endif','int main(void){',
           '#ifdef FPGA\nextern char __bss_start[];extern char measurement_bss_end[] __asm__("timer");for(volatile char *p=__bss_start;p<measurement_bss_end;p++)*p=0;\n#endif',
           'unsigned failures=0;', '#ifndef FC_REFERENCE',
           'printf("MEASUREMENT case='+case['name']+' N='+str(n)+' DATASETS=1 count=%u\\n",kernel_count);',
           '#endif','for(active_kernel=0;active_kernel<kernel_count;active_kernel++){',
           '#ifndef FC_REFERENCE\nprintf("BEGIN kernel=%u\\n",active_kernel);\n#endif',
           'for(int dataset=0;dataset<1;dataset++){initialize(dataset);',
           '#ifdef FC_REFERENCE','reference(dataset);','if(fwrite(D,1,sizeof(D),stdout)!=sizeof(D))return 2;',
           '#else','poison((float*)I,sizeof(I)/sizeof(float));','poison((float*)D,sizeof(D)/sizeof(float));']
    if flat and not dw:code+=['poison((float*)B,sizeof(B)/sizeof(float));']
    if di or (dw and flat):code+=['poison((float*)W,sizeof(W)/sizeof(float));']
    code+=['uint64_t begin=cycles();prepare();run_case();dense_output();uint64_t elapsed=cycles()-begin;',
           'size_t bad=0;for(size_t q=0;q<sizeof(D)/sizeof(float);q++)bad+=((float*)D)[q]!=expected[q];',
           'failures+=bad!=0;',
           'printf("RESULT kernel=%u data=%d total=%lu outputs=%lu bad=%lu\\n",active_kernel,dataset,(unsigned long)elapsed,(unsigned long)(sizeof(D)/sizeof(float)),(unsigned long)bad);',
           '#endif','}}','#ifndef FC_REFERENCE\nprintf("CHECK %s\\n",failures?"FAIL":"PASS");\n#endif','return failures!=0;}']
    return '\n'.join(code)+'\n'


def legacy_batch_driver(case):
    """Measure a logical N32 batch using an unchanged single-image kernel.

    The old fixed-address kernel needs per-sample staging/output extraction.
    Both are inside the ONE batch timing interval; no extrapolation of N1 time.
    """
    assert case['operation']=='fwd' and case['shape']['N']==32
    normal=dict(case);normal.pop('kernel_batch');text=driver(normal)
    n=case['shape']['N'];flat=case['layout']=='flat';nhwc=case['layout']=='nhwc'
    text=text.replace('float I[%d]'%n,'float I[1]',1)
    if flat:text=text.replace('float B[%d]'%n,'float B[1]',1)
    else:
        shape=list(case['arrays']['O']);shape[0]=1
        text=text.replace('unsigned active_kernel;',
            'float ONE'+''.join('[%d]'%v for v in shape)+' __attribute__((aligned(64)));\nunsigned active_kernel;',1)
    start=text.index('__attribute__((noinline)) static void prepare(void){')
    stop=text.index('__attribute__((noinline)) static void dense_output(void){')
    block=text[start:stop].replace('prepare(void)','prepare(int sample)').replace('n<N','n<1').replace('&input[n]','&input[sample]')
    text=text[:start]+block+text[stop:]
    start=text.index('__attribute__((noinline)) static void dense_output(void){');stop=text.index('#ifdef FC_REFERENCE\nstatic void reference')
    if flat:
        block=text[start:stop].replace('dense_output(void)','dense_output(int sample)').replace('n<N','n<1').replace('D[n][','D[sample][')
    else:
        block='__attribute__((noinline)) static void dense_output(int sample){copy_row((float*)&D[sample],(float*)&ONE[0],sizeof(ONE)/sizeof(float));}\n'
    text=text[:start]+block+text[stop:]
    old='uint64_t begin=cycles();prepare();run_case();dense_output();uint64_t elapsed=cycles()-begin;'
    assert old in text
    text=text.replace(old,'uint64_t begin=cycles();for(int sample=0;sample<N;sample++){prepare(sample);run_case();dense_output(sample);}uint64_t elapsed=cycles()-begin;')
    return text


def contract(case):
    op=case['operation'];flat=case['layout']=='flat'
    single=case.get('kernel_batch')==1
    return dict(case=case['name'],batch=case['shape']['N'],kernel_batch=case.get('kernel_batch',case['shape']['N']),dtype='fp32',
                inputs='activations and dO' if op=='dweights' else 'dO and original forward weights' if op=='dinput' else 'activations, native forward weights and bias',
                output='dW' if op=='dweights' else 'dX' if op=='dinput' else 'Y',
                timed=['input padding']+(['weight rotation/transpose once per batch'] if op=='dinput' else [])+
                      (['dO Flat packing and zero guard columns'] if op=='dweights' and flat else [])+
                      ['kernel']+(['Flat dense-output compaction'] if flat and op!='dweights' else [])+
                      (['32 actual N1 calls; per-sample staging and dense output extraction'] if single else []),
                outside_timing=['dataset/weight initialization per kernel','validation poison','dense reference check','logging'],
                raw_layout=case['layout'],layout_conversion_between_layers_included=False,
                full_output_validation=True,fpga_pass=False)
