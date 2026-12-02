#include "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/step1_un2_uh3_uw3_uv1/native_program.c"
#include <stdio.h>
#include <math.h>
static float xv(int n,int c,int y,int x){return (float)((n*3+c*5+y*7+x*2)%11-5);}
static float wv(int k,int c,int r,int s){return (float)((k*3+c*2+r*5+s*4)%7-3);}

int main(void) {
int bad=0; long checked=0; double maxerr=0;
for(long q=0;q<1183744;q++) ((float*)I)[q]=0;
for(long q=0;q<864;q++) ((float*)W)[q]=0;
for(long q=0;q<98304;q++) ((float*)O)[q]=0;
for(int n=0;n<32;n++) for(int c=0;c<32;c++)
for(int y=0;y<32;y++) for(int x=0;x<32;x++) I[n][y+1][x+1][c]=xv(n,c,y,x);
for(int k=0;k<3;k++) for(int c=0;c<32;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++)
W[r][s][c][k]=wv(c,k,2-r,2-s);
for(int n=0;n<32;n++) for(int k=0;k<3;k++) for(int y=0;y<32;y++) for(int x=0;x<32;x++) O[n][y][x][k]=0.0f;
for(size_t q=0;q<sizeof(O)/sizeof(float);q++) ((float*)O)[q]=12345.0f;
kernel();
for(int n=0;n<32;n++) for(int k=0;k<3;k++) for(int y=0;y<32;y++) for(int x=0;x<32;x++) {
double reference=0.0f;
for(int c=0;c<32;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {
int iy=y-r+1, ix=x-s+1;
if(iy>=0&&iy<32&&ix>=0&&ix<32) reference+=(double)xv(n,c,iy,ix)*wv(c,k,r,s);
}
double error=fabs((double)O[n][y][x][k]-reference);
if(error>maxerr)maxerr=error; if(error!=0)bad++; checked++;
}
printf("CHECK outputs=%ld bad=%d max_error=%.1f\n",checked,bad,maxerr);
if(bad)return 1;
{ FILE *f=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/step1_un2_uh3_uw3_uv1/I.bin","wb"); if(!f)return 2; if(fwrite(I,1,sizeof(I),f)!=sizeof(I))return 3; fclose(f); }
{ FILE *f=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/step1_un2_uh3_uw3_uv1/W.bin","wb"); if(!f)return 2; if(fwrite(W,1,sizeof(W),f)!=sizeof(W))return 3; fclose(f); }
{ FILE *f=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/spill_retry_inner_mac_20261112/conv1_1_nhwc_dinput/m1_un3_uh3_uw3_ur3_us3_upc2_uvk1_db/validation/step1_un2_uh3_uw3_uv1/O.bin","wb"); if(!f)return 2; if(fwrite(O,1,sizeof(O),f)!=sizeof(O))return 3; fclose(f); }
return 0;
}
