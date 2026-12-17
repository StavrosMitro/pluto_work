#include <assert.h>
#include <stdio.h>
static int block;
#define BLK block
static int lmul_adds_vl(int lmul, unsigned long vlmax1)
{
    return lmul == 1 || vlmax1 * (unsigned long)(lmul / 2) < BLK;
}
int main(void) {
{ int got=0; block=8; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,4)) got |= l; assert(got==3); }
{ int got=0; block=16; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,4)) got |= l; assert(got==7); }
{ int got=0; block=32; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,4)) got |= l; assert(got==15); }
{ int got=0; block=64; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,4)) got |= l; assert(got==15); }
{ int got=0; block=8; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,8)) got |= l; assert(got==1); }
{ int got=0; block=16; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,8)) got |= l; assert(got==3); }
{ int got=0; block=32; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,8)) got |= l; assert(got==7); }
{ int got=0; block=64; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,8)) got |= l; assert(got==15); }
{ int got=0; block=8; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,16)) got |= l; assert(got==1); }
{ int got=0; block=16; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,16)) got |= l; assert(got==1); }
{ int got=0; block=32; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,16)) got |= l; assert(got==3); }
{ int got=0; block=64; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,16)) got |= l; assert(got==7); }
{ int got=0; block=8; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,32)) got |= l; assert(got==1); }
{ int got=0; block=16; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,32)) got |= l; assert(got==1); }
{ int got=0; block=32; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,32)) got |= l; assert(got==1); }
{ int got=0; block=64; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,32)) got |= l; assert(got==3); }
{ int got=0; block=8; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,64)) got |= l; assert(got==1); }
{ int got=0; block=16; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,64)) got |= l; assert(got==1); }
{ int got=0; block=32; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,64)) got |= l; assert(got==1); }
{ int got=0; block=64; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,64)) got |= l; assert(got==1); }
{ int got=0; block=8; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,128)) got |= l; assert(got==1); }
{ int got=0; block=16; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,128)) got |= l; assert(got==1); }
{ int got=0; block=32; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,128)) got |= l; assert(got==1); }
{ int got=0; block=64; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,128)) got |= l; assert(got==1); }
{ int got=0; block=8; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,256)) got |= l; assert(got==1); }
{ int got=0; block=16; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,256)) got |= l; assert(got==1); }
{ int got=0; block=32; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,256)) got |= l; assert(got==1); }
{ int got=0; block=64; for(int l=1;l<=8;l*=2) if(lmul_adds_vl(l,256)) got |= l; assert(got==1); }
puts("28 VLEN/block LMUL policy cases PASS");
return 0;
}
