#include <stddef.h>
#include <stdint.h>
#include <printf.h>
static float input[16] __attribute__((aligned(128)));
static float result[16] __attribute__((aligned(128)));
static unsigned bits(float x) { union {float f;unsigned u;}v;v.f=x;return v.u; }
int main(void) {
  for(int i=0;i<16;i++)input[i]=(float)(i+1);
  const float seed=-3.0f,zero=0.0f;
  asm volatile("vsetivli zero, 16, e32, m1, tu, ma\n\t"
               "vfmv.v.f v0, %0\n\t"
               "vle32.v v1, (%1)\n\t"
               "vfredosum.vs v0, v1, v0\n\t"
               "vse32.v v0, (%2)"
               :: "f"(seed),"r"(input),"r"(result) : "v0","v1","memory");
  if(result[0]!=133.0f)return 1;
  for(int i=1;i<16;i++)if(result[i]!=seed)return 2;
  asm volatile("vfmax.vf v0, v0, %0\n\tvse32.v v0, (%1)"
               :: "f"(zero),"r"(result) : "v0","memory");
  size_t vl;
  asm volatile("csrr %0, vl" : "=r"(vl));
  if(vl!=16||result[0]!=133.0f)return 3;
  for(int i=1;i<16;i++)if(bits(result[i])!=bits(0.0f))return 4;
  printf_("TU_REDUCTION_RELU_PASS vl=%lu preserved_tail_lanes=15\n",(unsigned long)vl);
  return 0;
}
