#include "common.h"
#define O B
extern unsigned active_kernel;
const unsigned kernel_count=4;
#define kernel compute_0
#include "kernel_0.c"
#undef kernel
#define kernel compute_1
#include "kernel_1.c"
#undef kernel
#define kernel compute_2
#include "kernel_2.c"
#undef kernel
#define kernel compute_3
#include "kernel_3.c"
#undef kernel
void run_case(void){switch(active_kernel){
case 0:compute_0();break;
case 1:compute_1();break;
case 2:compute_2();break;
case 3:compute_3();break;
default:break;}compact_output();}
