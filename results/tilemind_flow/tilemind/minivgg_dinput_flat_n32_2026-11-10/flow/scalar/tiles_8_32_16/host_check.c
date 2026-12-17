#include "out.c"
int printf(const char *, ...);
int main(void) {
  for(int n=0;n<32;n++) for(int k=0;k<32;k++) for(int t=0;t<1158;t++)
    I[n][k][t]=(float)((n*3+k*5+t*7)%11-5);
  for(int c=0;c<32;c++) for(int k=0;k<32;k++) for(int r=0;r<3;r++) for(int s=0;s<3;s++)
    W[c][k][r][s]=(float)((c*3+k*5+r*7+s)%7-3);
  dinput();
  int bad=0; double max_error=0;
  for(int n=0;n<32;n++) for(int c=0;c<32;c++) for(int t=0;t<1088;t++) {
    double ref=0;
    for(int k=0;k<32;k++) for(int r=0;r<3;r++) for(int s=0;s<3;s++)
      ref+=(double)I[n][k][t+34*r+s]*(double)W[c][k][r][s];
    double error=(double)O[n][c][t]-ref;
    if(error<0) error=-error;
    if(error>0) bad++;
    if(error>max_error) max_error=error;
  }
  printf("outputs 1114112 mismatches %d max_error %.1f\n",bad,max_error);
  return bad!=0;
}
