/* Physical stream t=h*(Q+2)+w, as in forward/dInput.
 * Crucial: the two extra G columns per row are ZERO, otherwise their
 * contributions would corrupt dW. I has two trailing guards for safe reads. */
#include "dweights.h"
float I[N][C][(P+2)*WP+2];
float G[N][K][STREAM];
float O[K][C][3][3];
void dweight(void) {
  int n,c,k,t,r,s;
  for(k=0;k<K;k++) for(c=0;c<C;c++)
    for(r=0;r<3;r++) for(s=0;s<3;s++) O[k][c][r][s]=0.0f;
#pragma scop
  for(k=0;k<K;k++)
    for(c=0;c<C;c++)
      for(r=0;r<3;r++)
        for(s=0;s<3;s++)
          for(n=0;n<N;n++)
            for(t=0;t<STREAM;t++)
              O[k][c][r][s] += I[n][c][t+r*WP+s]*G[n][k][t];
#pragma endscop
}
