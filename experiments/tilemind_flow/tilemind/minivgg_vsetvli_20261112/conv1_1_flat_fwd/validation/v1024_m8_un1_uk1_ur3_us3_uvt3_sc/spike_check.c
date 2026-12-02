#include <stdio.h>
#include <stddef.h>
asm(".pushsection .data\n.balign 64\n.global I\nI:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv1_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt3_sc/I.bin\"\n.popsection");
asm(".pushsection .data\n.balign 64\n.global W\nW:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv1_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt3_sc/W.bin\"\n.popsection");
float O[32][32][1088];
asm(".pushsection .data\n.balign 64\n.global bias\nbias:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv1_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt3_sc/bias.bin\"\n.popsection");
asm(".pushsection .data\n.balign 64\n.global expected\nexpected:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv1_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt3_sc/O.bin\"\n.popsection");
extern float expected[];
#include "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv1_1_flat_fwd/unrolls/v1024_m8_un1_uk1_ur3_us3_uvt3_sc/rvv.c"
int main(void) { size_t bytes; asm volatile("csrr %0, vlenb":"=r"(bytes));
if(bytes!=128)return 2;
kernel();
long bad=0; for(size_t q=0;q<sizeof(O)/sizeof(float);q++) if(((float*)O)[q]!=expected[q])bad++;
printf("RVV outputs=%ld bad=%ld\n",(long)(sizeof(O)/sizeof(float)),bad); return bad!=0; }
