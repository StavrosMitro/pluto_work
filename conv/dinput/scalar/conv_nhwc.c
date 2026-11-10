/* Backward-data, physical NHWC gradients and [r][s][k][c] backward weights. */
#include "dinput.h"
float I[N][P+2][Q+2][K];
float W[3][3][K][C];
float O[N][P][Q][C];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<N;n++) for(h=0;h<P;h++)
    for(w=0;w<Q;w++) for(c=0;c<C;c++) O[n][h][w][c]=0.0f;
#pragma scop
  for(n=0;n<N;n++)
    for(h=0;h<P;h++)
      for(w=0;w<Q;w++)
        for(c=0;c<C;c++)
          for(k=0;k<K;k++)
            for(r=0;r<3;r++)
              for(s=0;s<3;s++)
                O[n][h][w][c] += I[n][h+r][w+s][k]*W[r][s][k][c];
#pragma endscop
}
