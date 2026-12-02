#include <stdio.h>
#include <stddef.h>
asm(".pushsection .data\n.balign 64\n.global I\nI:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/step1_un2_uh3_uw3_uv1/I.bin\"\n.popsection");
asm(".pushsection .data\n.balign 64\n.global W\nW:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/step1_un2_uh3_uw3_uv1/W.bin\"\n.popsection");
float O[32][32][32][3];
asm(".pushsection .data\n.balign 64\n.global expected\nexpected:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/step1_un2_uh3_uw3_uv1/O.bin\"\n.popsection");
extern float expected[];
#include "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/step1_un2_uh3_uw3_uv1/rvv.c"
int main(void) { size_t bytes; asm volatile("csrr %0, vlenb":"=r"(bytes));
if(bytes!=64)return 2;
kernel();
long bad=0; for(size_t q=0;q<sizeof(O)/sizeof(float);q++) if(((float*)O)[q]!=expected[q])bad++;
printf("RVV outputs=%ld bad=%ld\n",(long)(sizeof(O)/sizeof(float)),bad); return bad!=0; }
