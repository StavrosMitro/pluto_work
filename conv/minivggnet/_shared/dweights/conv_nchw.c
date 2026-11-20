/* dW of a forward cross-correlation: no weight input, no spatial flip.
 * I=padded original X, G=dY, O=dF in original [k][c][r][s] coordinates. */
#include "dweights.h"
float I[N][C][P+2][Q+2];
float G[N][K][P][Q];
float O[K][C][3][3];
void dweight(void) {
  int n,c,k,h,w,r,s;
  for(k=0;k<K;k++) for(c=0;c<C;c++)
    for(r=0;r<3;r++) for(s=0;s<3;s++) O[k][c][r][s]=0.0f;
#pragma scop
  for(k=0;k<K;k++)
    for(c=0;c<C;c++)
      for(r=0;r<3;r++)
        for(s=0;s<3;s++)
          for(n=0;n<N;n++)
            for(h=0;h<P;h++)
              for(w=0;w<Q;w++)
                O[k][c][r][s] += I[n][c][h+r][w+s]*G[n][k][h][w];
#pragma endscop
}
