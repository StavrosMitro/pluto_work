#ifndef FUSION_RVV_H
#define FUSION_RVV_H
#include <stddef.h>
#include <stdint.h>
/* e32/m1, dynamic VL. Host mode models the emitted operations, not hardware. */
#ifdef FUSION_HOST
#ifndef FUSION_HOST_VLMAX
#define FUSION_HOST_VLMAX 17
#endif
typedef struct { float x[FUSION_HOST_VLMAX]; } fv;
typedef struct { int32_t x[FUSION_HOST_VLMAX]; } iv;
typedef struct { unsigned char x[FUSION_HOST_VLMAX]; } mv;
static inline size_t f_vl(size_t n) {return n<FUSION_HOST_VLMAX?n:FUSION_HOST_VLMAX;}
static inline fv f_splat(float x,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=x;return r;}
static inline iv i_splat(int32_t x,size_t n){iv r;for(size_t j=0;j<n;j++)r.x[j]=x;return r;}
static inline fv f_load(const float*p,ptrdiff_t s,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=*(const float*)((const char*)p+j*s);return r;}
static inline iv i_load(const int32_t*p,ptrdiff_t s,size_t n){iv r;for(size_t j=0;j<n;j++)r.x[j]=*(const int32_t*)((const char*)p+j*s);return r;}
static inline void f_store(float*p,ptrdiff_t s,fv a,size_t n){for(size_t j=0;j<n;j++)*(float*)((char*)p+j*s)=a.x[j];}
static inline void i_store(int32_t*p,ptrdiff_t s,iv a,size_t n){for(size_t j=0;j<n;j++)*(int32_t*)((char*)p+j*s)=a.x[j];}
#define FBIN(NAME,OP) static inline fv NAME(fv a,fv b,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=a.x[j] OP b.x[j];return r;}
FBIN(f_add,+) FBIN(f_sub,-) FBIN(f_mul,*) FBIN(f_div,/)
#define FCMP(NAME,OP) static inline mv NAME(fv a,fv b,size_t n){mv r;for(size_t j=0;j<n;j++)r.x[j]=a.x[j] OP b.x[j];return r;}
FCMP(f_lt,<) FCMP(f_le,<=) FCMP(f_gt,>) FCMP(f_ge,>=) FCMP(f_eq,==) FCMP(f_ne,!=)
static inline mv m_and(mv a,mv b,size_t n){mv r;for(size_t j=0;j<n;j++)r.x[j]=a.x[j]&&b.x[j];return r;}
static inline mv m_or(mv a,mv b,size_t n){mv r;for(size_t j=0;j<n;j++)r.x[j]=a.x[j]||b.x[j];return r;}
static inline fv f_sel(fv no,fv yes,mv m,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=m.x[j]?yes.x[j]:no.x[j];return r;}
static inline iv i_sel(iv no,iv yes,mv m,size_t n){iv r;for(size_t j=0;j<n;j++)r.x[j]=m.x[j]?yes.x[j]:no.x[j];return r;}
static inline float f_red(fv a,float seed,size_t n){for(size_t j=0;j<n;j++)seed+=a.x[j];return seed;}
#else
#include <riscv_vector.h>
typedef vfloat32m1_t fv;
typedef vint32m1_t iv;
typedef vbool32_t mv;
static inline size_t f_vl(size_t n){return __riscv_vsetvl_e32m1(n);}
static inline fv f_splat(float x,size_t n){return __riscv_vfmv_v_f_f32m1(x,n);}
static inline iv i_splat(int32_t x,size_t n){return __riscv_vmv_v_x_i32m1(x,n);}
static inline fv f_load(const float*p,ptrdiff_t s,size_t n){return s==4?__riscv_vle32_v_f32m1(p,n):__riscv_vlse32_v_f32m1(p,s,n);}
static inline iv i_load(const int32_t*p,ptrdiff_t s,size_t n){return s==4?__riscv_vle32_v_i32m1(p,n):__riscv_vlse32_v_i32m1(p,s,n);}
static inline void f_store(float*p,ptrdiff_t s,fv a,size_t n){if(s==4)__riscv_vse32_v_f32m1(p,a,n);else __riscv_vsse32_v_f32m1(p,s,a,n);}
static inline void i_store(int32_t*p,ptrdiff_t s,iv a,size_t n){if(s==4)__riscv_vse32_v_i32m1(p,a,n);else __riscv_vsse32_v_i32m1(p,s,a,n);}
#define FBIN(NAME,INSN) static inline fv NAME(fv a,fv b,size_t n){return __riscv_##INSN##_vv_f32m1(a,b,n);}
FBIN(f_add,vfadd) FBIN(f_sub,vfsub) FBIN(f_mul,vfmul) FBIN(f_div,vfdiv)
#define FCMP(NAME,INSN) static inline mv NAME(fv a,fv b,size_t n){return __riscv_##INSN##_vv_f32m1_b32(a,b,n);}
FCMP(f_lt,vmflt) FCMP(f_le,vmfle) FCMP(f_eq,vmfeq) FCMP(f_ne,vmfne)
static inline mv f_gt(fv a,fv b,size_t n){return f_lt(b,a,n);}
static inline mv f_ge(fv a,fv b,size_t n){return f_le(b,a,n);}
static inline mv m_and(mv a,mv b,size_t n){return __riscv_vmand_mm_b32(a,b,n);}
static inline mv m_or(mv a,mv b,size_t n){return __riscv_vmor_mm_b32(a,b,n);}
static inline fv f_sel(fv no,fv yes,mv m,size_t n){return __riscv_vmerge_vvm_f32m1(no,yes,m,n);}
static inline iv i_sel(iv no,iv yes,mv m,size_t n){return __riscv_vmerge_vvm_i32m1(no,yes,m,n);}
static inline float f_red(fv a,float seed,size_t n){
 fv s=__riscv_vfmv_s_f_f32m1(seed,1);
 return __riscv_vfmv_f_s_f32m1_f32(__riscv_vfredosum_vs_f32m1_f32m1(a,s,n));
}
#endif
#undef FBIN
#undef FCMP
#endif
