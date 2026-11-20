#include "kernel.c"
#include "source.h"
float input[NI],output[NO];int indices[NO];
__attribute__((noinline)) void kernel(void){mp_pool1_nchw_batch32(input,output,indices);}
