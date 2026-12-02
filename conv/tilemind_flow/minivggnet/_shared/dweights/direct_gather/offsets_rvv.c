#include "scalar.h"

int dw_vector_offsets(const dw_geometry *g, uint32_t *offsets, size_t capacity) {
  dw_layout l;
  if (!offsets || dw_scalar_layout(g,&l) || capacity<l.offset_count) return -1;
#if defined(__riscv_vector)
  if (g->filter_h==3 && g->filter_w==3) {
    uint32_t pattern[9];
    for(size_t r=0;r<3;r++) for(size_t s=0;s<3;s++)
      pattern[r*3+s]=(uint32_t)(sizeof(float)*
                     (r*g->dilation_h*g->input_w+s*g->dilation_w));
    for(size_t h=0;h<g->output_h;h++)
      for(size_t w=0;w<g->output_w;w++)
        for(size_t c=0;c<g->channels;c++) {
          uint32_t base=(uint32_t)(sizeof(float)*
            ((c*g->input_h+h*g->stride_h)*g->input_w+w*g->stride_w));
          uint32_t *dst=offsets+((h*g->output_w+w)*g->channels+c)*9;
          for(size_t done=0;done<9;) {
            size_t vl;
            __asm__ volatile(
              "vsetvli %0, %1, e32, m1, ta, ma\n\t"
              "vle32.v v8, (%2)\n\t"
              "vadd.vx v16, v8, %3\n\t"
              "vse32.v v16, (%4)"
              : "=&r"(vl)
              : "r"((size_t)9-done), "r"(pattern+done),
                "r"((size_t)base), "r"(dst+done)
              : "v8", "v16", "memory");
            done+=vl;
          }
        }
    return 0;
  }
#endif
  return dw_scalar_offsets(g,offsets,capacity);
}
