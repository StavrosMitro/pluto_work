#include <stdio.h>
#include <stdint.h>
#include <string.h>
extern float I[32][32][18][18]; extern float W[64][32][3][3]; extern float O[32][64][16][16]; extern float bias[64];
void kernel(void);
int main(void){ uint32_t x=12345u; float *p;
#define FILL(A) p=(float*)A; for(size_t i=0;i<sizeof(A)/4;i++){x=x*1664525u+1013904223u; p[i]=((int)(x>>9)%2001-1000)/1000.0f;}
 FILL(I) FILL(W) FILL(bias) memset(O,0,sizeof(O)); kernel();
 uint64_t h=1469598103934665603ull; unsigned char*b=(unsigned char*)O; for(size_t i=0;i<sizeof(O);i++){h^=b[i];h*=1099511628211ull;}
 printf("%016llx\n",(unsigned long long)h); return 0;}
