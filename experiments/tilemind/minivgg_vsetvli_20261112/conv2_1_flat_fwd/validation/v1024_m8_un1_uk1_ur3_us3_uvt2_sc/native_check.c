#include "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv2_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt2_sc/native_program.c"
#include <stdio.h>
#include <math.h>
static float xv(int n,int c,int y,int x){return (float)((n*3+c*5+y*7+x*2)%11-5);}
static float wv(int k,int c,int r,int s){return (float)((k*3+c*2+r*5+s*4)%7-3);}

int main(void) {
int bad=0; long checked=0; double maxerr=0;
for(long q=0;q<333824;q++) ((float*)I)[q]=0;
for(long q=0;q<18432;q++) ((float*)W)[q]=0;
for(long q=0;q<589824;q++) ((float*)O)[q]=0;
for(long q=0;q<64;q++) ((float*)bias)[q]=0;
for(int n=0;n<32;n++) for(int c=0;c<32;c++)
for(int y=0;y<16;y++) for(int x=0;x<16;x++) I[n][c][(y+1)*18+(x+1)]=xv(n,c,y,x);
for(int k=0;k<64;k++) bias[k]=(float)(k%3-1);
for(int k=0;k<64;k++) for(int c=0;c<32;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++)
W[k][c][r][s]=wv(k,c,r,s);
for(int n=0;n<32;n++) for(int k=0;k<64;k++) for(int y=0;y<16;y++) for(int x=0;x<18;x++) O[n][k][(y)*18+(x)]=(float)(k%3-1);
for(size_t q=0;q<sizeof(O)/sizeof(float);q++) ((float*)O)[q]=12345.0f;
kernel();
for(int n=0;n<32;n++) for(int k=0;k<64;k++) for(int y=0;y<16;y++) for(int x=0;x<18;x++) {
double reference=(float)(k%3-1);
for(int c=0;c<32;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {
int iy=y+r-1, ix=x+s-1;
if(x<16) {
if(iy>=0&&iy<16&&ix>=0&&ix<16) reference+=(double)xv(n,c,iy,ix)*wv(k,c,r,s);
} else {
reference+=(double)I[n][c][(y+r)*18+(x+s)]*W[k][c][r][s];
}
}
double error=fabs((double)O[n][k][(y)*18+(x)]-reference);
if(error>maxerr)maxerr=error; if(error!=0)bad++; checked++;
}
printf("CHECK outputs=%ld bad=%d max_error=%.1f\n",checked,bad,maxerr);
if(bad)return 1;
{ FILE *f=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv2_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt2_sc/I.bin","wb"); if(!f)return 2; if(fwrite(I,1,sizeof(I),f)!=sizeof(I))return 3; fclose(f); }
{ FILE *f=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv2_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt2_sc/W.bin","wb"); if(!f)return 2; if(fwrite(W,1,sizeof(W),f)!=sizeof(W))return 3; fclose(f); }
{ FILE *f=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv2_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt2_sc/O.bin","wb"); if(!f)return 2; if(fwrite(O,1,sizeof(O),f)!=sizeof(O))return 3; fclose(f); }
{ FILE *f=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/tilemind/minivgg_compact_slides_20261112/conv2_1_flat_fwd/validation/v1024_m8_un1_uk1_ur3_us3_uvt2_sc/bias.bin","wb"); if(!f)return 2; if(fwrite(bias,1,sizeof(bias),f)!=sizeof(bias))return 3; fclose(f); }
return 0;
}
