/* Native model of the GEMM interface for packing/combine validation.
 * This is NOT the implementation used for RVV or performance measurements. */
#include <stddef.h>
void dw_gemm_32(float *o,const float*a,const float*b,unsigned long m,unsigned long n,unsigned long p) {
  for(size_t i=0;i<m;i++)for(size_t j=0;j<p;j++) {
    float sum=0;
    for(size_t k=0;k<n;k++)sum=__builtin_fmaf(a[i*n+k],b[k*p+j],sum);
    o[i*p+j]=sum;
  }
}
void dw_gemm_16(_Float16 *o,const _Float16*a,const _Float16*b,unsigned long m,unsigned long n,unsigned long p) {
  for(size_t i=0;i<m;i++)for(size_t j=0;j<p;j++) {
    _Float16 sum=0;
    for(size_t k=0;k<n;k++)sum=(_Float16)__builtin_fmaf((float)a[i*n+k],(float)b[k*p+j],(float)sum);
    o[i*p+j]=sum;
  }
}
