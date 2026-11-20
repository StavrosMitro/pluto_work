#include "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/conv/tilemind_prepared_20261113_baseline_sources/conv1_2_flat_fwd/input.c"
#include <stdio.h>
#include <math.h>
static float xv(int n,int c,int y,int x){return (float)((n*3+c*5+y*7+x*2)%11-5);}
static float wv(int k,int c,int r,int s){return (float)((k*3+c*5+r*7+s*11)%13-6);}

int main(void) {
int bad=0; long checked=0; double maxerr=0;
for(long q=0;q<1185792;q++) ((float*)I)[q]=0;
for(long q=0;q<9216;q++) ((float*)W)[q]=0;
for(long q=0;q<1114112;q++) ((float*)O)[q]=0;
for(long q=0;q<32;q++) ((float*)bias)[q]=0;
for(int n=0;n<32;n++) for(int c=0;c<32;c++)
for(int y=0;y<32;y++) for(int x=0;x<32;x++) I[n][c][(y+1)*34+(x+1)]=xv(n,c,y,x);
for(int k=0;k<32;k++) bias[k]=(float)(k%3-1);
for(int k=0;k<32;k++) for(int c=0;c<32;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++)
W[k][c][r][s]=wv(k,c,r,s);
for(int n=0;n<32;n++) for(int k=0;k<32;k++) for(int y=0;y<32;y++) for(int x=0;x<34;x++) O[n][k][(y)*34+(x)]=(float)(k%3-1);
kernel();
for(int n=0;n<32;n++) for(int k=0;k<32;k++) for(int y=0;y<32;y++) for(int x=0;x<34;x++) {
double reference=(float)(k%3-1);
for(int c=0;c<32;c++) for(int r=0;r<3;r++) for(int s=0;s<3;s++) {
int iy=y+r-1, ix=x+s-1;
if(x<32) {
if(iy>=0&&iy<32&&ix>=0&&ix<32) reference+=(double)xv(n,c,iy,ix)*wv(k,c,r,s);
} else {
reference+=(double)I[n][c][(y+r)*34+(x+s)]*W[k][c][r][s];
}
}
double error=fabs((double)O[n][k][(y)*34+(x)]-reference);
if(error>maxerr)maxerr=error; if(error!=0)bad++; checked++;
}
printf("CHECK outputs=%ld bad=%d max_error=%.1f\n",checked,bad,maxerr);
if(bad)return 1;FILE *file=fopen("/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/conv/tilemind_prepared_20261113_baselines/cases/conv1_2_flat_fwd/independent.bin","wb");if(!file)return 2;for(int n=0;n<32;n++)for(int k=0;k<32;k++)for(int y=0;y<32;y++)if(fwrite(&O[n][k][y*34],4,32,file)!=32)return 3;fclose(file);return 0;
}
