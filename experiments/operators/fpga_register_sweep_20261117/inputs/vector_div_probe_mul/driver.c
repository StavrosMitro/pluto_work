#include <printf.h>
#define printf printf_
#include <stdint.h>
#include <string.h>
#include "source.h"
extern const unsigned char expected_data[];
static void initialize(int data){for(int i=0;i<16;i++){A[i]=1.0f;B[i]=2.0f;Y[i]=-99.0f;}}
int main(void){int failed=0;for(int data=0;data<3;data++){initialize(data);kernel();int bad=0;for(int i=0;i<16;i++){float want;memcpy(&want,expected_data+data*64+i*4,4);bad+=Y[i]!=want;}printf("CHECK data=%d bad=%d\n",data,bad);failed+=bad;}printf("OPERATORS %s\n",failed?"FAIL":"PASS");return failed!=0;}
