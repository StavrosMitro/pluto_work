#include "scalar.h"
static uint32_t ref[1024*288+2], actual[1024*288+2];
int main(void) {
  const dw_geometry cases[]={
    {3,34,34,32,32,3,3,1,1,1,1},
    {32,34,34,32,32,3,3,1,1,1,1},
    {32,18,18,16,16,3,3,1,1,1,1},
    {64,18,18,16,16,3,3,1,1,1,1},
    {2,9,12,3,4,3,3,2,2,2,2}
  };
  for(size_t i=0;i<sizeof(cases)/sizeof(cases[0]);i++) {
    dw_layout l;
    if(dw_scalar_layout(&cases[i],&l)) return 1;
    actual[0]=actual[l.offset_count+1]=0xdeadbeef;
    if(dw_scalar_offsets(&cases[i],ref,l.offset_count) ||
       dw_vector_offsets(&cases[i],actual+1,l.offset_count)) return 2;
    for(size_t j=0;j<l.offset_count;j++) if(ref[j]!=actual[j+1]) return 3;
    if(actual[0]!=0xdeadbeef || actual[l.offset_count+1]!=0xdeadbeef) return 4;
  }
  return 0;
}
