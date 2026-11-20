#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <printf.h>
#define printf printf_
#include "source.h"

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

extern const unsigned char expected_data[];
static int check(int data){int bad=0;const unsigned char *expected=expected_data+(size_t)data*ND*4;
 for(int i=0;i<ND;i++){uint32_t got,want;memcpy(&got,output+i,4);memcpy(&want,expected+(size_t)i*4,4);bad+=got!=want;}
 return bad;}
int main(void){int failed=0;for(int data=0;data<3;data++){initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\n",data,bad);failed+=bad;}printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed!=0;}
