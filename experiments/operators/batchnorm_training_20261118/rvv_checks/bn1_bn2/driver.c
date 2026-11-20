#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
static float x[32][C][S], y[32][C][S], xn[32][C][S];
static float gamma_data[C], beta_data[C], mean_data[C], var_data[C], rm[C], rv[C], sum_data[C], sq_data[C], inv_data[C];
static uint32_t state;
static uint32_t random_word(void) {state=state*1664525u+1013904223u;return state;}
static float random_value(void) {return ((int)(random_word()%2049)-1024)*0.001953125f;}
static void fixture(int dataset) {
 state=1234567u+dataset;
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int s=0;s<S;s++) {
  float value=random_value();
  if(dataset==1)value=0.0f;
  if(dataset==2)value*=0.001f;
  if(dataset==3)value*=100.0f;
  if(dataset==4)value=64.0f+(float)((s+3*c+7*n)%17-8)*0.25f;
  x[n][c][s]=value;y[n][c][s]=-77.0f;xn[n][c][s]=-77.0f;
 }
 for(int c=0;c<C;c++) {
  gamma_data[c]=random_value();beta_data[c]=random_value();rm[c]=random_value();rv[c]=1.0f+0.25f*random_value();
  mean_data[c]=var_data[c]=sum_data[c]=sq_data[c]=inv_data[c]=-77.0f;
 }
}
#define ARGS x,y,xn,gamma_data,beta_data,mean_data,var_data,rm,rv,sum_data,sq_data,inv_data
#define VECTOR_ARGS const float input[restrict 32][C][S], float output[restrict 32][C][S], float x_norm[restrict 32][C][S], const float gamma[restrict C], const float beta[restrict C], float mean[restrict C], float variance[restrict C], float running_mean[restrict C], float running_var[restrict C], float sum[restrict C], float sq[restrict C], float inv[restrict C]
#ifdef NATIVE
#define kernel reference
#include "tiled.c"
#undef kernel
#define kernel original
#include "scalar.c"
#undef kernel
static float saved_y[32][C][S],saved_xn[32][C][S], saved_m[C],saved_v[C],saved_rm[C],saved_rv[C];
int main(int argc,char **argv) {
 if(argc!=2)return 1;
 FILE *file=fopen(argv[1],"wb");if(!file)return 2;
 for(int dataset=0;dataset<5;dataset++) {
  fixture(dataset);
  original(&x[0][0][0],&y[0][0][0],&xn[0][0][0],gamma_data,beta_data,mean_data,var_data,rm,rv);
  memcpy(saved_y,y,sizeof(y));memcpy(saved_xn,xn,sizeof(xn));memcpy(saved_m,mean_data,sizeof(mean_data));memcpy(saved_v,var_data,sizeof(var_data));memcpy(saved_rm,rm,sizeof(rm));memcpy(saved_rv,rv,sizeof(rv));
  fixture(dataset);reference(ARGS);
  int bad=memcmp(saved_y,y,sizeof(y))||memcmp(saved_xn,xn,sizeof(xn))||memcmp(saved_m,mean_data,sizeof(mean_data))||memcmp(saved_v,var_data,sizeof(var_data))||memcmp(saved_rm,rm,sizeof(rm))||memcmp(saved_rv,rv,sizeof(rv));
  printf("NATIVE dataset=%d bad=%d\n",dataset,bad);if(bad)return 3;
  float *arrays[]={&y[0][0][0],&xn[0][0][0],mean_data,var_data,rm,rv,sum_data,sq_data,inv_data};
  for(int a=0;a<9;a++){size_t count=a<2?32*C*S:C;if(fwrite(arrays[a],sizeof(float),count,file)!=count)return 4;}
 }
 return fclose(file);
}
#else
void kernel(VECTOR_ARGS);
extern const uint32_t expected_data[];
extern void tohost_exit(uintptr_t);
uintptr_t handle_trap(uintptr_t cause,uintptr_t epc,uintptr_t regs[32]) {(void)regs;printf("TRAP cause=%lu pc=%lx\n",(unsigned long)cause,(unsigned long)epc);tohost_exit(1337);return epc;}
int main(void) {
 const uint32_t *expected=expected_data;
 for(int dataset=0;dataset<5;dataset++) {
  fixture(dataset);kernel(ARGS);
  float *arrays[]={&y[0][0][0],&xn[0][0][0],mean_data,var_data,rm,rv,sum_data,sq_data,inv_data};
  size_t bad=0;
  for(int a=0;a<9;a++) {
   size_t count=a<2?32*C*S:C;
   for(size_t i=0;i<count;i++) {uint32_t bits;memcpy(&bits,arrays[a]+i,4);if(bits!=*expected){if(bad==0)printf("FIRST dataset=%d array=%d i=%lu got=%x expected=%x\n",dataset,a,(unsigned long)i,bits,*expected);bad++;}expected++;}
  }
  printf("BN dataset=%d bad=%lu\n",dataset,(unsigned long)bad);if(bad)return 1;
 }
 printf("BN PASS\n");return 0;
}
#endif
