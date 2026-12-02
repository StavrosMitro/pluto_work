#include <stdio.h>
#include <stddef.h>
asm(".pushsection .data\n.balign 64\n.global I\nI:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/validation/v512_m4_un1_uh2_uw3_ur3_us3_upc2_uvk1_db/I.bin\"\n.popsection");
asm(".pushsection .data\n.balign 64\n.global W\nW:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/validation/v512_m4_un1_uh2_uw3_ur3_us3_upc2_uvk1_db/W.bin\"\n.popsection");
float O[32][16][16][64];
asm(".pushsection .data\n.balign 64\n.global bias\nbias:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/validation/v512_m4_un1_uh2_uw3_ur3_us3_upc2_uvk1_db/bias.bin\"\n.popsection");
asm(".pushsection .data\n.balign 64\n.global expected\nexpected:\n.incbin \"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/validation/v512_m4_un1_uh2_uw3_ur3_us3_upc2_uvk1_db/O.bin\"\n.popsection");
extern float expected[];
#include "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_double_buffer_20261112/conv2_1_nhwc_fwd/unrolls/v512_m4_un1_uh2_uw3_ur3_us3_upc2_uvk1_db/rvv.c"
int main(void) { size_t bytes; asm volatile("csrr %0, vlenb":"=r"(bytes));
if(bytes!=64)return 2;
kernel();
long bad=0; for(size_t q=0;q<sizeof(O)/sizeof(float);q++) if(((float*)O)[q]!=expected[q])bad++;
printf("RVV outputs=%ld bad=%ld\n",(long)(sizeof(O)/sizeof(float)),bad); return bad!=0; }
