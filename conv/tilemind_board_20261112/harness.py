"""Native reference and total-layer FPGA/Spike driver for the supplied case contract."""
def driver(case):
 n,c,k,h=[case['shape'][a] for a in ('N','C','K','H')];layout=case['layout'];op=case['operation'];di=op=='dinput';dw=op=='dweights';ci,co=(k,c) if di else (c,k)
 decl=lambda name,shape:'float '+name+''.join(f'[{v}]' for v in shape)+' __attribute__((aligned(64)));'
 code=['#include <stdint.h>','#include <stddef.h>','#include "printf.h"',f'#define N {n}',f'#define C {c}',f'#define K {k}',f'#define H {h}',f'#define CI {ci}',f'#define CO {co}',f'#define WP {h+2}']
 code += [decl(name,shape) for name,shape in case['arrays'].items()]
 shape=[n,h,h,ci] if layout=='nhwc' else [n,ci,h,h];code.append(decl('X',shape))
 if dw:code.append(decl('G',[n,h,h,k] if layout=='nhwc' else [n,k,h,h]))
 if di:code.append(decl('RAW',[3,3,co,ci] if layout=='nhwc' else [ci,co,3,3]))
 if layout=='flat' and not dw:code.append(decl('D',[n,co,h,h]))
 code+=['extern const float expected[];', 'typedef struct { const char *name; void (*fn)(void); } entry_t;', 'extern const unsigned count; void invoke(unsigned);',
 '#ifdef SPIKE\nstatic volatile uint32_t progress_words[5];\n#define PROGRESS progress_words\n#else\n#define PROGRESS ((volatile uint32_t*)0x50000060UL)\n#endif',
 'static void phase(unsigned i,unsigned p){PROGRESS[0]=i;PROGRESS[1]=p;asm volatile("fence":::"memory");}',
 'static uint64_t cycles(void){uint64_t t;asm volatile("fence; csrr %0, cycle":"=r"(t)::"memory");return t;}',
 'static float xv(int n,int c,int y,int x){return (float)((n*3+c*5+y*7+x*2)%11-5);}',
 'static float wv(int k,int c,int r,int s){return (float)((k*3+c*2+r*5+s*4)%7-3);}',
 '''static void zero(float *p,size_t left){while(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vmv.v.i v24,0; vse32.v v24,(%0)"::"r"(p):"v24","v25","v26","v27","v28","v29","v30","v31","memory");p+=vl;left-=vl;}}''',
 '''static void copy(float *d,const float *s,size_t left){while(left){size_t vl;asm volatile("vsetvli %0,%1,e32,m8,ta,ma":"=r"(vl):"r"(left):"memory");asm volatile("vle32.v v24,(%0); vse32.v v24,(%1)"::"r"(s),"r"(d):"v24","v25","v26","v27","v28","v29","v30","v31","memory");d+=vl;s+=vl;left-=vl;}}''',
 'static void poison(float *p,size_t left){for(size_t q=0;q<left;q++)p[q]=12345.0f;}',
 'static void initialize(void){']
 x='X[n][y][x][c]' if layout=='nhwc' else 'X[n][c][y][x]'
 code += [f'for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){x}=xv(n,c,y,x);']
 if dw:
  g='G[n][y][x][k]' if layout=='nhwc' else 'G[n][k][y][x]'
  code += [f'for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){g}=xv(n,k,y,x);']
 elif di:
  raw='RAW[r][s][k][c]' if layout=='nhwc' else 'RAW[c][k][r][s]'
  code += [f'for(int k=0;k<CO;k++)for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){raw}=wv(c,k,r,s);']
 else:
  wt='W[r][s][c][k]' if layout=='nhwc' else 'W[k][c][r][s]'
  code += [f'for(int k=0;k<CO;k++)for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){wt}=wv(k,c,r,s);','for(int k=0;k<CO;k++)bias[k]=(float)(k%3-1);']
 code += ['}','static void prepare(void){','zero((float*)I,sizeof(I)/4);']
 if layout=='nhwc':code += ['for(int n=0;n<N;n++)for(int y=0;y<H;y++)copy(&I[n][y+1][1][0],&X[n][y][0][0],H*CI);']
 elif layout=='flat':code += ['for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)copy(&I[n][c][(y+1)*WP+1],&X[n][c][y][0],H);']
 else:code += ['for(int n=0;n<N;n++)for(int c=0;c<CI;c++)for(int y=0;y<H;y++)copy(&I[n][c][y+1][1],&X[n][c][y][0],H);']
 if di:
  wt='W[r][s][c][k]' if layout=='nhwc' else 'W[k][c][r][s]';raw='RAW[2-r][2-s][k][c]' if layout=='nhwc' else 'RAW[c][k][2-r][2-s]'
  code += [f'for(int k=0;k<CO;k++)for(int c=0;c<CI;c++)for(int r=0;r<3;r++)for(int s=0;s<3;s++){wt}={raw};']
 if dw:
  code+=['zero((float*)W,sizeof(W)/4);']
  if layout=='nhwc':code+=['for(int n=0;n<N;n++)for(int y=0;y<H;y++)copy(&W[n][y][0][0],&G[n][y][0][0],H*K);']
  elif layout=='flat':code+=['for(int n=0;n<N;n++)for(int k=0;k<K;k++)for(int y=0;y<H;y++)copy(&W[n][k][y*WP],&G[n][k][y][0],H);']
  else:code+=['copy((float*)W,(float*)G,sizeof(W)/4);']
 code+=['}','static void dense_output(void){']
 if layout=='flat' and not dw:code+=['for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)copy(&D[n][k][y][0],&O[n][k][y*WP],H);']
 code+=['}','static unsigned check(void){unsigned bad=0;']
 if layout=='flat' and not dw:
  code+=['for(int n=0;n<N;n++)for(int k=0;k<CO;k++)for(int y=0;y<H;y++)for(int x=0;x<H;x++){size_t q=((n*CO+k)*H+y)*WP+x;bad+=D[n][k][y][x]!=expected[q];}']
 else:code+=['for(size_t q=0;q<sizeof(O)/4;q++)bad+=((float*)O)[q]!=expected[q];']
 checked=n*co*h*h if not dw else k*c*9
 code+=['return bad;}', 'int main(void){\n#ifdef FPGA\nphase(0,5); extern char __bss_start[]; extern char bss_end[] __asm__("timer"); for(volatile char *p=__bss_start;p<bss_end;p++)*p=0;\n#endif\nphase(0,0);initialize();unsigned failures=0;',f'printf("TILEMIND case={case["name"]} N={n} DATASETS=1 count=%u\\n",count);',
 'for(unsigned i=PROGRESS[4];i<count;i++){phase(i,31);poison((float*)O,sizeof(O)/4);phase(i,32);']
 if layout=='flat' and not dw:code+=['poison((float*)D,sizeof(D)/4);phase(i,33);']
 code+=['printf("BEGIN %u\\n",i);phase(i,34);phase(i,1);uint64_t t0=cycles();prepare();invoke(i);dense_output();uint64_t elapsed=cycles()-t0;phase(i,2);unsigned bad=check();failures+=bad!=0;',f'printf("CASE %u %s cycles=%lu checked={checked} bad=%u\\n",i,bad?"FAIL":"PASS",(unsigned long)elapsed,bad);',
 '}printf("COMPLETE failures=%u\\n",failures);phase(count,4);return failures!=0;}']
 return '\n'.join(code)+'\n'
