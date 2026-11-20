#include <stdio.h>
#include <stddef.h>
asm(".pushsection .data\n.balign 64\n.global I\nI:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nchw_dweights/validation/v4096_m1_uk1_uc3_ur3_us3_uvw1_uph2_sp/I.bin\"\n.popsection");
asm(".pushsection .data\n.balign 64\n.global W\nW:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nchw_dweights/validation/v4096_m1_uk1_uc3_ur3_us3_uvw1_uph2_sp/W.bin\"\n.popsection");
float O[64][32][3][3];
asm(".pushsection .data\n.balign 64\n.global expected\nexpected:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nchw_dweights/validation/v4096_m1_uk1_uc3_ur3_us3_uvw1_uph2_sp/O.bin\"\n.popsection");
extern float expected[];
#include "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nchw_dweights/unrolls/v4096_m1_uk1_uc3_ur3_us3_uvw1_uph2_sp/rvv.c"
int main(void) { size_t bytes; asm volatile("csrr %0, vlenb":"=r"(bytes));
if(bytes!=512)return 2;
kernel();
long bad=0; for(size_t q=0;q<sizeof(O)/sizeof(float);q++) if(((float*)O)[q]!=expected[q])bad++;
printf("RVV outputs=%ld bad=%ld\n",(long)(sizeof(O)/sizeof(float)),bad); return bad!=0; }
