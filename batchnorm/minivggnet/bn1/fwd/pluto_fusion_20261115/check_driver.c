/* Independent oracle following the user-pasted scalar BN, BN_ACC_DOUBLE=0. */
#include <math.h>
#include <stdio.h>
#include <stdint.h>
extern float input[32][32][1024],output[32][32][1024],x_norm[32][32][1024];
extern float avg[32],variance[32],bn_gamma[32],beta[32],running_mean[32],running_var[32];
void BN_ENTRY(void);
static float ref_output[32][32][1024], ref_norm[32][32][1024];
static float ra[32],rv[32],rrm[32],rrv[32];
static unsigned bits(float f){union{float f;unsigned u;}v;v.f=f;return v.u;}
int main(void){
 for(int dataset=0;dataset<3;dataset++){
  for(int c=0;c<32;c++){
   bn_gamma[c]=(float)(c%7-3)*0.125f;beta[c]=(float)(c%11-5)*0.25f;
   avg[c]=ra[c]=999.0f;variance[c]=rv[c]=888.0f;
   running_mean[c]=rrm[c]=(float)(c%13-6)*0.25f;
   running_var[c]=rrv[c]=0.5f+(float)c/32.0f;
  }
  for(int n=0;n<32;n++)for(int c=0;c<32;c++)for(int s=0;s<1024;s++){
   input[n][c][s]=dataset==0 ? 3.25f :
    (dataset==1 ? (float)((n*13+c*7+s*3)%29-14)*0.125f : 1024.0f+(float)((n*5+c*3+s*7)%17-8)*0.125f);
   output[n][c][s]=1234567.0f;
   x_norm[n][c][s]=ref_norm[n][c][s]=1234567.0f;
  }
#if BN_TRAINING
  for(int c=0;c<32;c++){
   const float factor=1.0f/(32*1024);
   float a=0.0f;
   for(int p=0;p<32;p++)for(int i=0;i<1024;i++)a+=input[p][c][i];
   a*=factor;
   float v=0.0f;
   for(int p=0;p<32;p++)for(int i=0;i<1024;i++){float diff=input[p][c][i]-a;v+=diff*diff;}
   ra[c]=a;rv[c]=v*factor;
  }
  const float N=(float)(32*1024),bessel=N/(N-1.0f);
  for(int c=0;c<32;c++){
   rrm[c]=(1.0f-0.1f)*rrm[c]+0.1f*ra[c];
   rrv[c]=(1.0f-0.1f)*rrv[c]+0.1f*(rv[c]*bessel);
  }
#endif
  for(int n=0;n<32;n++)for(int c=0;c<32;c++){
#if BN_TRAINING
   const float inv=1.0f/sqrtf(rv[c]+0.00001);
   for(int s=0;s<1024;s++){
    ref_norm[n][c][s]=(input[n][c][s]-ra[c])*inv;
    ref_output[n][c][s]=bn_gamma[c]*ref_norm[n][c][s]+beta[c];
   }
#else
   const float inv=1.0f/sqrtf(rrv[c]+0.00001);
   const float mean=rrm[c],g=bn_gamma[c],b=beta[c];
   for(int s=0;s<1024;s++)ref_output[n][c][s]=g*(input[n][c][s]-mean)*inv+b;
#endif
  }
  BN_ENTRY();
  size_t bad=0;
  for(int c=0;c<32;c++)
   bad+=bits(avg[c])!=bits(ra[c])||bits(variance[c])!=bits(rv[c])||bits(running_mean[c])!=bits(rrm[c])||bits(running_var[c])!=bits(rrv[c]);
  for(int n=0;n<32;n++)for(int c=0;c<32;c++)for(int s=0;s<1024;s++)
   bad+=bits(output[n][c][s])!=bits(ref_output[n][c][s])||bits(x_norm[n][c][s])!=bits(ref_norm[n][c][s]);
  printf("BN_CHECK data=%d outputs=1048576 bad=%lu\n",dataset,(unsigned long)bad);
  if(bad)return 1;
 }
 puts("BN CHECK PASS");return 0;
}
