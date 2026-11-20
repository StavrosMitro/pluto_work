#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <printf.h>
#define printf printf_
#include "source.h"

static void initialize(int data){
 for(int i=0;i<NG;i++){
  uint32_t value=data==0?0x3f800000u+(i%255)*1024:data==1?0x80000000u:0x7fc12345u;
  memcpy(input+i,&value,4);
  indices[i]=data==2?i%6-1:(i+data)%4;
 }
 for(int i=0;i<ND;i++)output[i]=123.0f;
}

extern const unsigned char expected_data[];
static int check(int data){int bad=0;const unsigned char *expected=expected_data+(size_t)data*ND*4;
 for(int i=0;i<ND;i++){uint32_t got,want;memcpy(&got,output+i,4);memcpy(&want,expected+(size_t)i*4,4);bad+=got!=want;}
 return bad;}

int main(void){int failed=0;for(int data=0;data<3;data++){
 initialize(data);kernel();int bad=check(data);printf("CHECK data=%d bad=%d\n",data,bad);failed+=bad;
 }printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed!=0;}
