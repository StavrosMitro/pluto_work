
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
_Static_assert(sizeof(int)==4 && sizeof(float)==4, "32-bit indices and FP32 required");
void mp_op_forward_nchw_to_nhwc_batch32(const float *, float *, int32_t *, int, int, int, int, int);
void mp_pool1_nchw_to_nhwc_batch32(const float *, float *, int *);
static uint32_t bits(float x) { uint32_t u; memcpy(&u,&x,4); return u; }
static float from_bits(uint32_t u) { float x; memcpy(&x,&u,4); return x; }
static size_t input_pos(int n,int c,int y,int x) {
    return INPUT_NHWC ? (((size_t)n*H+y)*H+x)*C+c
                      : (((size_t)n*C+c)*H+y)*H+x;
}
static size_t output_pos(int n,int c,int y,int x) {
    return OUTPUT_NHWC ? (((size_t)n*OH+y)*OH+x)*C+c
                       : (((size_t)n*C+c)*OH+y)*OH+x;
}
static float value(int data,size_t window,int k) {
    if(data==0) return (float)((int)((window*19+k*37)%257)-128)*0.125f;
    if(data==1) return -3.0f;
    if(data==2) return (float)k-100.0f;
    if(data==3) return k==(int)(window%4)?9.0f:-9.0f;
    if(data==4) return from_bits((window+k)%2?0x80000000u:0u);
    if(data==5) {
        static const uint32_t v[]={0x7fc12345u,0x3f800000u,0x7f800000u,
                                  0xff800000u,0x7fc54321u,0xbf800000u};
        return from_bits(v[(window+k)%6]);
    }
    if(data==6) return -2000000.0f-(float)((window+k*13)%128);
    return k==1 || k==2 ? 7.0f : -1.0f;
}
static void guard_fill(uint32_t *p,size_t words) {
    for(size_t i=0;i<words+32;i++)p[i]=0xa55a1234u;
}
static int guard_bad(const uint32_t *p,size_t words) {
    int bad=0;
    for(size_t i=0;i<16;i++)bad+=p[i]!=0xa55a1234u;
    for(size_t i=words+16;i<words+32;i++)bad+=p[i]!=0xa55a1234u;
    return bad;
}
int main(void) {
    const size_t ni=(size_t)32*C*H*H, no=(size_t)32*C*OH*OH;
    uint32_t *raw_i=malloc((ni+32)*4), *raw_y=malloc((no+32)*4), *raw_idx=malloc((no+32)*4);
    float *reference=malloc(no*4); int32_t *reference_idx=malloc(no*4);
    if(!raw_i||!raw_y||!raw_idx||!reference||!reference_idx)return 2;
    float *input=(float *)(raw_i+16), *output=(float *)(raw_y+16);
    int *indices=(int *)(raw_idx+16);
    int failed=0;
    for(int data=0;data<8;data++) {
        guard_fill(raw_i,ni);guard_fill(raw_y,no);guard_fill(raw_idx,no);
        for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int y=0;y<OH;y++)for(int x=0;x<OH;x++) {
            size_t w=(((size_t)n*C+c)*OH+y)*OH+x;
            for(int k=0;k<4;k++) input[input_pos(n,c,2*y+k/2,2*x+k%2)]=value(data,w,k);
        }
        mp_op_forward_nchw_to_nhwc_batch32(input,reference,reference_idx,C,H,H,OH,OH);
        mp_pool1_nchw_to_nhwc_batch32(input,output,indices);
        int bad=guard_bad(raw_i,ni)+guard_bad(raw_y,no)+guard_bad(raw_idx,no);
        for(int n=0;n<32;n++)for(int c=0;c<C;c++)for(int y=0;y<OH;y++)for(int x=0;x<OH;x++) {
            size_t w=(((size_t)n*C+c)*OH+y)*OH+x;
            size_t pos=output_pos(n,c,y,x);
            float want=value(data,w,0);int arg=0;
            for(int k=1;k<4;k++) {
                float cur=value(data,w,k);
                if(cur>want){want=cur;arg=k;}
            }
            bad+=bits(reference[pos])!=bits(want) || reference_idx[pos]!=arg;
            bad+=bits(output[pos])!=bits(want) || indices[pos]!=arg;
            for(int k=0;k<4;k++)
                bad+=bits(input[input_pos(n,c,2*y+k/2,2*x+k%2)])!=bits(value(data,w,k));
        }
        printf("CHECK dataset=%d windows=%lu bad=%d\n",data,no,bad);
        failed+=bad;
    }
    free(raw_i);free(raw_y);free(raw_idx);free(reference);free(reference_idx);
    return failed!=0;
}

/* Allocation/trap handling for the test executable only. */
static unsigned char test_arena[9 * 1024 * 1024] __attribute__((aligned(64)));
static size_t test_used;
void *malloc(size_t length) {
    size_t next = (length + 63) & ~(size_t)63;
    if (next > sizeof(test_arena) - test_used) return 0;
    void *result = test_arena + test_used;
    test_used += next;
    return result;
}
void free(void *pointer) { (void)pointer; }
extern void tohost_exit(uintptr_t);
uintptr_t handle_trap(uintptr_t cause, uintptr_t epc, uintptr_t regs[32]) {
    uintptr_t value;
    (void)regs;
    asm volatile("csrr %0, mtval" : "=r"(value));
    printf("TRAP cause=%lu pc=%lx value=%lx\n", (unsigned long)cause,
           (unsigned long)epc, (unsigned long)value);
    tohost_exit(1337);
    return epc;
}
