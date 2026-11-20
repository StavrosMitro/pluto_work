#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define N (32*C*S)
#if FORWARD
#define ND (2*N+7*C)
#else
#define ND (2*N+5*C)
#endif
static float input[N],aux[N],output[ND],p[C],q[C];
static uint32_t state;
static uint32_t random_word(void){state=state*1664525u+1013904223u;return state;}
static float random_value(void){return ((int)(random_word()%2049)-1024)*0.001953125f;}
static void initialize(int data){
 state=1234567u+data;
 for(int i=0;i<N;i++){
  float v=random_value();
  if(data==1)v=0.0f;
  if(data==2)v*=0.001f;
  if(data==3)v*=100.0f;
  if(data==4)v=16.0f+(float)(i%17-8)*0.25f;
  input[i]=v;aux[i]=random_value();
 }
 for(int i=0;i<ND;i++)output[i]=-77.0f;
 for(int c=0;c<C;c++){
  p[c]=random_value();
#if FORWARD
  q[c]=random_value();output[2*N+2*C+c]=random_value();output[2*N+3*C+c]=1.0f+random_value()*0.25f;
#else
  q[c]=c==0?0.0f:1.0f+random_value()*0.25f;
#endif
 }
}
#if S==1
#define VIEW(a) ((float (*)[C])(a))
#define CONST_VIEW(a) ((const float (*)[C])(a))
#define TENSOR [restrict 32][C]
#else
#define VIEW(a) ((float (*)[C][S])(a))
#define CONST_VIEW(a) ((const float (*)[C][S])(a))
#define TENSOR [restrict 32][C][S]
#endif
#if FORWARD
#define ARGS CONST_VIEW(input),VIEW(output),VIEW(output+N),p,q,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,output+2*N+4*C,output+2*N+5*C,output+2*N+6*C
#define PARAMETERS const float x TENSOR,float y TENSOR,float xn TENSOR,const float g[restrict C],const float b[restrict C],float m[restrict C],float v[restrict C],float rm[restrict C],float rv[restrict C],float sum[restrict C],float sq[restrict C],float inv[restrict C]
#else
#define ARGS CONST_VIEW(input),CONST_VIEW(aux),p,q,VIEW(output),output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,VIEW(output+N),output+2*N+4*C
#define PARAMETERS const float dy TENSOR,const float xn TENSOR,const float g[restrict C],const float v[restrict C],float dxn TENSOR,float dg[restrict C],float db[restrict C],float s1[restrict C],float s2[restrict C],float dx TENSOR,float inv[restrict C]
#endif
#ifdef NATIVE
#define kernel original
#include "scalar.c"
#undef kernel
#define kernel reference
#include "tiled.c"
#undef kernel
static float saved[ND];
int main(int argc,char **argv){
 if(argc!=2)return 1;FILE *file=fopen(argv[1],"wb");if(!file)return 2;
 for(int data=0;data<5;data++){
  initialize(data);original(ARGS);memcpy(saved,output,sizeof(output));
  initialize(data);reference(ARGS);
  size_t bad=0;for(int i=0;i<ND;i++){uint32_t a,b;memcpy(&a,saved+i,4);memcpy(&b,output+i,4);bad+=a!=b;}
  printf("ORACLE data=%d bad=%lu\n",data,(unsigned long)bad);if(bad)return 3;
  if(fwrite(output,4,ND,file)!=ND)return 4;
 }
 return fclose(file);
}
#else
void kernel(PARAMETERS);
extern const uint32_t expected_data[];
extern void tohost_exit(uintptr_t);
uintptr_t handle_trap(uintptr_t cause,uintptr_t epc,uintptr_t regs[32]){(void)regs;printf("TRAP cause=%lu pc=%lx\n",(unsigned long)cause,(unsigned long)epc);tohost_exit(1337);return epc;}
int main(void){
 const uint32_t *expected=expected_data;
 for(int data=0;data<5;data++){
  initialize(data);kernel(ARGS);size_t bad=0;
  for(int i=0;i<ND;i++){uint32_t got;memcpy(&got,output+i,4);if(got!=*expected){if(!bad)printf("FIRST data=%d i=%d got=%x expected=%x\n",data,i,got,*expected);bad++;}expected++;}
  printf("CHECK data=%d bad=%lu\n",data,(unsigned long)bad);if(bad)return 1;
 }
 printf("BN PASS\n");return 0;
}
#endif
