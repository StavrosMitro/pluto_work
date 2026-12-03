/* dW with physical NHWC activations; O uses the forward NHWC weight layout RSCK.
 * O[r][s][c][k] represents the same original dF[k][c][r][s], without flip. */
#include "dweights.h"
float I[N][P+2][Q+2][C];
float G[N][P][Q][K];
float O[3][3][C][K];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<K;k++) for(r=0;r<3;r++)
    for(s=0;s<3;s++) for(c=0;c<C;c++) O[r][s][c][k]=0.0f;
#pragma scop
  for(k=0;k<K;k++)
    for(r=0;r<3;r++)
      for(s=0;s<3;s++)
        for(c=0;c<C;c++)
          for(n=0;n<N;n++)
            for(h=0;h<P;h++)
              for(w=0;w<Q;w++)
                O[r][s][c][k] += I[n][h+r][w+s][c]*G[n][h][w][k];
#pragma endscop
}
