/* Shared scalar RVV operations. Kept out of line to bound host compiler work. */
#ifndef IS_HOST_HELPERS_H
#define IS_HOST_HELPERS_H
#define HFN static __attribute__((noinline,noipa,optimize("O3")))
HFN void hl(float *d,const float *s,size_t vl,size_t stride,unsigned char *seen) {
    if(seen) for(size_t j=0;j<vl;j++) assert(seen[s+j*stride-(elem_t*)O]);
    for(size_t j=0;j<vl;j++) d[j]=s[j*stride];
}
HFN void hs(float *d,const float *s,size_t vl,size_t stride,unsigned char *seen) {
    for(size_t j=0;j<vl;j++) {seen[d+j*stride-(elem_t*)O]=1;d[j*stride]=s[j];}
}
HFN void hfill(float *d,float value,size_t vl) {for(size_t j=0;j<vl;j++) d[j]=value;}
HFN void hcopy(float *d,const float *s,size_t vl) {for(size_t j=0;j<vl;j++) d[j]=s[j];}
HFN void hfma(float *d,float value,const float *s,size_t vl) {
    for(size_t j=0;j<vl;j++) d[j]=__builtin_fmaf(value,s[j],d[j]);
}
HFN void hmul(float *d,const float *a,const float *b,size_t vl) {
    for(size_t j=0;j<vl;j++) d[j]=a[j]*b[j];
}
HFN void hvfma(float *d,const float *a,const float *b,size_t vl) {
    for(size_t j=0;j<vl;j++) d[j]=__builtin_fmaf(a[j],b[j],d[j]);
}
HFN void hslide(float *d,const float *s,float tail,size_t vl) {
    for(size_t j=0;j+1<vl;j++) d[j]=s[j+1];d[vl-1]=tail;
}
HFN float hred(float sum,const float *s,size_t vl) {
    for(size_t j=0;j<vl;j++) sum+=s[j];return sum;
}
#undef HFN
#endif
