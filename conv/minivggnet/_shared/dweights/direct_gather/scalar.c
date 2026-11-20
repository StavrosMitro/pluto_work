#include "scalar.h"

static int mul(size_t a, size_t b, size_t *out) {
  if (b && a > SIZE_MAX/b) return -1;
  *out=a*b; return 0;
}

int dw_scalar_layout(const dw_geometry *g, dw_layout *out) {
  dw_layout l;
  size_t taps, plane, y, x, tmp;
  if (!g || !out || !g->channels || !g->input_h || !g->input_w ||
      !g->output_h || !g->output_w || !g->filter_h || !g->filter_w ||
      !g->stride_h || !g->stride_w || !g->dilation_h || !g->dilation_w) return -1;
  if (mul(g->filter_h,g->filter_w,&taps) || mul(g->channels,taps,&l.features) ||
      mul(g->output_h,g->output_w,&l.positions) ||
      mul(g->input_h,g->input_w,&plane) || mul(g->channels,plane,&l.image_elements) ||
      mul(l.positions,l.features,&l.offset_count) ||
      mul(l.offset_count,sizeof(uint32_t),&tmp)) return -1;
  /* Check maximum tap coordinates using subtraction to avoid addition overflow. */
  if (mul(g->output_h-1,g->stride_h,&y) || y>=g->input_h ||
      mul(g->filter_h-1,g->dilation_h,&tmp) || tmp>=g->input_h-y ||
      mul(g->output_w-1,g->stride_w,&x) || x>=g->input_w ||
      mul(g->filter_w-1,g->dilation_w,&tmp) || tmp>=g->input_w-x) return -1;
  if (l.image_elements-1 > UINT32_MAX/sizeof(float)) return -1;
  *out=l; return 0;
}

int dw_scalar_offsets(const dw_geometry *g, uint32_t *offsets, size_t capacity) {
  dw_layout l;
  if (!offsets || dw_scalar_layout(g,&l) || capacity<l.offset_count) return -1;
  for (size_t h=0;h<g->output_h;h++)
    for (size_t w=0;w<g->output_w;w++)
      for (size_t c=0;c<g->channels;c++)
        for (size_t r=0;r<g->filter_h;r++)
          for (size_t s=0;s<g->filter_w;s++) {
            size_t q=h*g->output_w+w;
            size_t d=(c*g->filter_h+r)*g->filter_w+s;
            size_t y=h*g->stride_h+r*g->dilation_h;
            size_t x=w*g->stride_w+s*g->dilation_w;
            offsets[q*l.features+d]=(uint32_t)(sizeof(float)*
                                      ((c*g->input_h+y)*g->input_w+x));
          }
  return 0;
}

static int counts(const dw_geometry *g, size_t n, size_t k, dw_layout *l) {
  size_t tmp, bytes;
  if (!n || !k || dw_scalar_layout(g,l) ||
      mul(n,l->image_elements,&tmp) || mul(tmp,sizeof(float),&bytes) ||
      mul(n,k,&tmp) || mul(tmp,l->positions,&tmp) || mul(tmp,sizeof(float),&bytes) ||
      mul(k,l->features,&tmp) || mul(tmp,sizeof(float),&bytes)) return -1;
  return 0;
}

int dw_scalar_indexed(const dw_geometry *g, size_t n, size_t k,
                      const float *xp, const float *dy,
                      const uint32_t *offsets, float *out) {
  dw_layout l;
  if (!xp || !dy || !offsets || !out || counts(g,n,k,&l)) return -1;
  for (size_t oc=0;oc<k;oc++)
    for (size_t d=0;d<l.features;d++) out[oc*l.features+d]=0.0f;
  /* GEMM order: output row, reduction (batch/spatial), feature columns.
   * Future SIMD/unroll reuses each gathered feature vector across oc rows. */
  for (size_t oc=0;oc<k;oc++)
    for (size_t batch=0;batch<n;batch++)
      for (size_t q=0;q<l.positions;q++)
        for (size_t d=0;d<l.features;d++)
          out[oc*l.features+d] += dy[(batch*k+oc)*l.positions+q] *
            xp[batch*l.image_elements+offsets[q*l.features+d]/sizeof(float)];
  return 0;
}

int dw_scalar_affine(const dw_geometry *g, size_t n, size_t k,
                     const float *xp, const float *dy, float *out) {
  dw_layout l;
  if (!xp || !dy || !out || counts(g,n,k,&l)) return -1;
  for (size_t oc=0;oc<k;oc++)
    for (size_t d=0;d<l.features;d++) out[oc*l.features+d]=0.0f;
  for (size_t oc=0;oc<k;oc++)
    for (size_t batch=0;batch<n;batch++)
      for (size_t h=0;h<g->output_h;h++)
        for (size_t w=0;w<g->output_w;w++)
          for (size_t c=0;c<g->channels;c++)
            for (size_t r=0;r<g->filter_h;r++)
              for (size_t s=0;s<g->filter_w;s++)
                out[(oc*g->channels+c)*g->filter_h*g->filter_w+r*g->filter_w+s] +=
                  dy[((batch*k+oc)*g->output_h+h)*g->output_w+w] *
                  xp[((batch*g->channels+c)*g->input_h+h*g->stride_h+r*g->dilation_h)*
                     g->input_w+w*g->stride_w+s*g->dilation_w];
  return 0;
}
