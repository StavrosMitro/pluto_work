#include "common.h"
#define kernel compute
#define O B
#include "rvv_original.c"
void run_case(void){compute();compact_output();}
