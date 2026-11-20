#include <stdint.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "scalar.c"
#define NG 131072
#define ND 524288
float input[NG],output[ND];int indices[NG];

static void initialize(int data){
 for(int i=0;i<NG;i++){
  uint32_t value=data==0?0x3f800000u+(i%255)*1024:data==1?0x80000000u:0x7fc12345u;
  memcpy(input+i,&value,4);
  indices[i]=data==2?i%6-1:(i+data)%4;
 }
 for(int i=0;i<ND;i++)output[i]=123.0f;
}
int main(int argc,char **argv){FILE *f=fopen(argv[1],"wb");if(!f)return 1;
for(int data=0;data<3;data++){initialize(data);for(int n=0;n<32;n++){
mp_op_backward_nhwc_to_nchw_pluto(input+(size_t)n*4096,indices+(size_t)n*4096,output+(size_t)n*16384,64,16,16,8,8);}fwrite(output,4,ND,f);}fclose(f);return 0;}
