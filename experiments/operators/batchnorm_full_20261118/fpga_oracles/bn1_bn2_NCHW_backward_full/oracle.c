#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "source.h"
#define kernel original
#include "scalar.c"
#undef kernel
#define kernel reference
#include "tiled.c"
#undef kernel
float input[N],aux[N],output[ND],p[C],q[C];

static void initialize(int data){
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int s=0;s<S;s++){
  int i=(n*C+c)*S+s;
  float v=(float)((s+3*c+7*n)%17-8)*0.25f;
  if(data==1)v=0.0f;
  if(data==2)v=16.0f+v*0.001f;
  input[i]=v;aux[i]=(float)((s+5*c+3*n)%13-6)*0.125f;
 }
 for(int i=0;i<ND;i++)output[i]=-77.0f;
 for(int c=0;c<C;c++){
  p[c]=(float)(c%9-4)*0.25f;
#if FORWARD
  q[c]=(float)(c%7-3)*0.125f;output[2*N+2*C+c]=(float)(c%11-5)*0.125f;output[2*N+3*C+c]=1.0f+(float)(c%5)*0.125f;
#else
  q[c]=c==0?0.0f:1.0f+(float)(c%5)*0.125f;
#endif
 }
}
static float saved[ND];
int main(int argc,char **argv){if(argc!=2)return 1;FILE *file=fopen(argv[1],"wb");if(!file)return 2;for(int data=0;data<3;data++){initialize(data);original((const float (*)[C][S])input,(const float (*)[C][S])aux,p,q,(float (*)[C][S])output,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,(float (*)[C][S])(output+N),output+2*N+4*C);memcpy(saved,output,sizeof(output));initialize(data);reference((const float (*)[C][S])input,(const float (*)[C][S])aux,p,q,(float (*)[C][S])output,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,(float (*)[C][S])(output+N),output+2*N+4*C);if(memcmp(saved,output,sizeof(output)))return 3;if(fwrite(output,4,ND,file)!=ND)return 4;printf("ORACLE data=%d PASS\n",data);}return fclose(file);}
