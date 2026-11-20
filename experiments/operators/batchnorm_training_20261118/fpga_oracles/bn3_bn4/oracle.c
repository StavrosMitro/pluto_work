#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "source.h"
#define kernel original
#include "scalar.c"
#undef kernel
#define kernel reference
#include "reference.c"
#undef kernel
float input[N],output[ND],gamma_data[C],beta_data[C];

static void initialize(int data){
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int s=0;s<S;s++){
  float v=(float)((s+3*c+7*n)%17-8)*0.25f;
  if(data==1)v=0.0f;
  if(data==2)v=32.0f+v*0.001f;
  input[(n*C+c)*S+s]=v;
 }
 for(int i=0;i<ND;i++)output[i]=-77.0f;
 for(int c=0;c<C;c++){
  gamma_data[c]=(float)(c%9-4)*0.25f;
  beta_data[c]=(float)(c%7-3)*0.125f;
  output[2*N+2*C+c]=(float)(c%11-5)*0.125f;
  output[2*N+3*C+c]=1.0f+(float)(c%5)*0.125f;
 }
}
static float saved[2*N+4*C];
int main(int argc,char **argv){if(argc!=2)return 1;FILE *file=fopen(argv[1],"wb");if(!file)return 2;
for(int data=0;data<3;data++){
initialize(data);original(input,output,output+N,gamma_data,beta_data,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C);memcpy(saved,output,sizeof(saved));
initialize(data);reference(input,output,output+N,gamma_data,beta_data,output+2*N,output+2*N+C,output+2*N+2*C,output+2*N+3*C,output+2*N+4*C,output+2*N+5*C,output+2*N+6*C);
if(memcmp(saved,output,sizeof(saved)))return 3;
if(fwrite(output,4,ND,file)!=ND)return 4;printf("ORACLE data=%d PASS\n",data);
}return fclose(file);}
