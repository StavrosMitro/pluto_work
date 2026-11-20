#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <printf.h>
#define printf printf_
#include "source.h"

static float from_bits(uint32_t u){float f;memcpy(&f,&u,4);return f;}
static float fixture(int data,size_t window,int k){
 if(data==0)return (float)((int)((window*19+k*37)%257)-128)*0.125f;
 if(data==1)return from_bits((window+k)%2?0x80000000u:0u);
 static const uint32_t v[]={0x7fc12345u,0x3f800000u,0x7f800000u,0xff800000u,0x7fc54321u,0xbf800000u};
 return from_bits(v[(window+k)%6]);
}
static void initialize(int data){
 for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int y=0;y<OH;y++)for(int x=0;x<OH;x++){
  size_t w=(((size_t)n*C+c)*OH+y)*OH+x;
  for(int k=0;k<4;k++){
   int iy=2*y+k/2,ix=2*x+k%2;
   size_t pos=INPUT_NHWC?(((size_t)n*H+iy)*H+ix)*C+c:(((size_t)n*C+c)*H+iy)*H+ix;
   input[pos]=fixture(data,w,k);
  }
 }
 for(int i=0;i<NO;i++){output[i]=123.0f;indices[i]=-9;}
}

extern const unsigned char expected_data[];
static int check(int data){
 const unsigned char *expected=expected_data+(size_t)data*NO*8;int bad=0;
 for(int i=0;i<NO;i++){
  uint32_t got,want;memcpy(&got,output+i,4);memcpy(&want,expected+(size_t)i*4,4);bad+=got!=want;
 }
 expected+=(size_t)NO*4;
 for(int i=0;i<NO;i++){
  int32_t want;memcpy(&want,expected+(size_t)i*4,4);bad+=indices[i]!=want;
 }
 return bad;
}

int main(void){int failed=0;
 for(int data=0;data<3;data++){initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\n",data,bad);failed+=bad;}
 printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed!=0;}
