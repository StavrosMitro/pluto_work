#include "direct_gather.h"

void dw_direct_offsets(uint32_t *offsets, size_t c, size_t h, size_t w) {
  size_t d=c*9, pitch=w+2, plane=(h+2)*pitch;
  for(size_t y=0;y<h;y++) for(size_t x=0;x<w;x++)
    for(size_t ch=0;ch<c;ch++) for(size_t r=0;r<3;r++) for(size_t s=0;s<3;s++)
      offsets[(y*w+x)*d+ch*9+r*3+s]=(uint32_t)(4*(ch*plane+(y+r)*pitch+x+s));
}

void dw_direct_gather(const float *xp, const float *dy, const uint32_t *offsets,
                      float *out, size_t n, size_t c, size_t k,
                      size_t h, size_t w) {
  const size_t hw=h*w, d=c*9, image_bytes=c*(h+2)*(w+2)*sizeof(float);
  const size_t row_bytes=d*sizeof(uint32_t), dy_skip=(k-1)*hw*sizeof(float);
  for(size_t oc=0;oc<k;oc++) {
    for(size_t col=0;col<d;) {
#if defined(__riscv_vector)
      size_t vl, batches, left;
      const uint32_t *idx;
      const float *image, *g;
      __asm__ volatile(
        "vsetvli %[vl], %[avl], e32, m1, ta, ma\n\t"
        "vmv.v.i v24, 0\n\t"
        "mv %[nb], %[n]\n\t"
        "mv %[img], %[src]\n\t"
        "mv %[grad], %[dy]\n\t"
        "1:\n\t"
        "mv %[pos], %[table]\n\t"
        "mv %[cnt], %[hw]\n\t"
        "2:\n\t"
        "vle32.v v8, (%[pos])\n\t"
        "vluxei32.v v16, (%[img]), v8\n\t"
        "flw ft0, 0(%[grad])\n\t"
        "vfmacc.vf v24, ft0, v16\n\t"
        "add %[pos], %[pos], %[stride]\n\t"
        "addi %[grad], %[grad], 4\n\t"
        "addi %[cnt], %[cnt], -1\n\t"
        "bnez %[cnt], 2b\n\t"
        "add %[img], %[img], %[img_step]\n\t"
        "add %[grad], %[grad], %[grad_skip]\n\t"
        "addi %[nb], %[nb], -1\n\t"
        "bnez %[nb], 1b\n\t"
        "vse32.v v24, (%[dst])"
        : [vl] "=&r"(vl), [nb] "=&r"(batches), [cnt] "=&r"(left),
          [pos] "=&r"(idx), [img] "=&r"(image), [grad] "=&r"(g)
        : [avl] "r"(d-col), [n] "r"(n), [src] "r"(xp),
          [dy] "r"(dy+oc*hw), [table] "r"(offsets+col), [hw] "r"(hw),
          [stride] "r"(row_bytes), [img_step] "r"(image_bytes),
          [grad_skip] "r"(dy_skip), [dst] "r"(out+oc*d+col)
        : "v8", "v16", "v24", "ft0", "memory");
#else
      size_t vl=d-col < 7 ? d-col : 7;
      for(size_t j=0;j<vl;j++) {
        float sum=0;
        for(size_t batch=0;batch<n;batch++) for(size_t q=0;q<hw;q++)
          sum+=dy[(batch*k+oc)*hw+q]*xp[batch*c*(h+2)*(w+2)+offsets[q*d+col+j]/sizeof(float)];
        out[oc*d+col+j]=sum;
      }
#endif
      col+=vl;
    }
  }
}
