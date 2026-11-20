/* Offline full-output FC checker. Never deploys or measures the FPGA.
 * Nondegenerate datasets vary along both indices, unlike the old checksum inputs.
 */
#include <stddef.h>
#if defined(SPIKE)
#include "printf.h"
#else
#include <stdio.h>
#endif
#include "arrays.h"

#ifndef FC_BATCH
#define FC_BATCH 32
#endif
#ifndef FC_IN
#define FC_IN 4096
#endif
#ifndef FC_OUT
#define FC_OUT 512
#endif
#ifndef FC_LABEL
#define FC_LABEL "FC1"
#endif

#if FC_DW
#define OUTPUTS (FC_IN*FC_OUT)
#define OUTDATA ((float*)d_weights)
#ifndef FC_EXTERNAL_ARRAYS
float input[FC_BATCH][FC_IN] __attribute__((aligned(128)));
float d_output[FC_BATCH][FC_OUT] __attribute__((aligned(128)));
float d_weights[FC_IN][FC_OUT] __attribute__((aligned(128)));
#endif
#else
#define OUTPUTS (FC_BATCH*FC_OUT)
#define OUTDATA ((float*)c)
#ifndef FC_EXTERNAL_ARRAYS
float a[FC_BATCH][FC_IN] __attribute__((aligned(128)));
float b[FC_IN][FC_OUT] __attribute__((aligned(128)));
float c[FC_BATCH][FC_OUT] __attribute__((aligned(128)));
float bias[FC_OUT] __attribute__((aligned(128)));
#endif
#endif

#if FC_REFERENCE
static float reference[OUTPUTS];
#else
extern const float expected[2][OUTPUTS];
void FC_ENTRY(void);
#endif

static void initialize(int dataset) {
#if FC_DW
    for(int n=0;n<FC_BATCH;n++)for(int k=0;k<FC_IN;k++)
        input[n][k]=(float)((n*7+k*3+dataset*5)%11-5);
    for(int n=0;n<FC_BATCH;n++)for(int p=0;p<FC_OUT;p++)
        d_output[n][p]=(float)((n*5+p*3+dataset*7)%13-6);
#else
    for(int n=0;n<FC_BATCH;n++)for(int j=0;j<FC_IN;j++)
        a[n][j]=(float)((n*7+j*3+dataset*5)%11-5);
    for(int j=0;j<FC_IN;j++)for(int p=0;p<FC_OUT;p++)
        b[j][p]=(float)((j*5+p*3+dataset*7)%13-6);
    for(int p=0;p<FC_OUT;p++)bias[p]=(float)((p+dataset)%3-1);
#endif
}

int main(void) {
    size_t total_bad=0;
    for(int dataset=0;dataset<2;dataset++) {
        initialize(dataset);
#if FC_REFERENCE
#if FC_DW
        for(int k=0;k<FC_IN;k++)for(int p=0;p<FC_OUT;p++) {
            double sum=0;
            for(int n=0;n<FC_BATCH;n++)sum+=(double)input[n][k]*d_output[n][p];
            reference[k*FC_OUT+p]=(float)sum;
        }
#else
        for(int n=0;n<FC_BATCH;n++)for(int p=0;p<FC_OUT;p++) {
            double sum=bias[p];
            for(int j=0;j<FC_IN;j++)sum+=(double)a[n][j]*b[j][p];
            reference[n*FC_OUT+p]=(float)sum;
        }
#endif
        if(fwrite(reference, sizeof(float), OUTPUTS, stdout)!=OUTPUTS)return 2;
#else
        for(size_t q=0;q<OUTPUTS;q++) {
#if FC_SCALAR
#if FC_DW
            OUTDATA[q]=0;
#else
            OUTDATA[q]=bias[q%FC_OUT];
#endif
#else
            OUTDATA[q]=1234567.0f; /* RVV must initialize its own accumulators. */
#endif
        }
        FC_ENTRY();
        size_t bad=0;
        for(size_t q=0;q<OUTPUTS;q++)bad+=OUTDATA[q]!=expected[dataset][q];
        total_bad+=bad;
        printf(FC_LABEL "_CHECK data=%d outputs=%lu bad=%lu\n",dataset,(unsigned long)OUTPUTS,(unsigned long)bad);
#endif
    }
#if !FC_REFERENCE
    printf(FC_LABEL " CHECK %s\n",total_bad?"FAIL":"PASS");
#endif
    return total_bad!=0;
}
