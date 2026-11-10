/* Backward-data, 3x3 stride1 pad1. I=padded dY; W=flipped/transposed F; O=dX. */
#include "dinput.h"
float I[N][K][P+2][Q+2];
float W[C][K][3][3];
float O[N][C][P][Q];
void dinput(void) {
  int n,c,h,w,k,r,s;
  for(n=0;n<N;n++) for(c=0;c<C;c++)
    for(h=0;h<P;h++) for(w=0;w<Q;w++) O[n][c][h][w]=0.0f;
#pragma scop
  for(n=0;n<N;n++)
    for(c=0;c<C;c++)
      for(h=0;h<P;h++)
        for(w=0;w<Q;w++)
          for(k=0;k<K;k++)
            for(r=0;r<3;r++)
              for(s=0;s<3;s++)
                O[n][c][h][w] += I[n][k][h+r][w+s]*W[c][k][r][s];
#pragma endscop
}
