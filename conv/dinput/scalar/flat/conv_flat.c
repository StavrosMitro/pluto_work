/* dInput physical stream: manual h/w coalescing, two extra outputs per row.
 * I is zero-padded dY, W is original F with channel transpose and 3x3 flip.
 * Valid output position is t=h*(Q+2)+w, 0<=w<Q. Other positions are garbage.
 * Two extra input guard elements make even the last garbage output safe.
 * This is the forward stream representation, not compact t=h*Q+w.
 */
#include "flat.h"
float I[N][K][INPUT_STORAGE];
float W[C][K][3][3];
float O[N][C][STREAM];
void dinput(void) {
  int n,c,t,k,r,s;
  for(n=0;n<N;n++) for(c=0;c<C;c++)
    for(t=0;t<STREAM;t++) O[n][c][t]=0.0f;
#pragma scop
  for(n=0;n<N;n++)
    for(c=0;c<C;c++)
      for(t=0;t<STREAM;t++)
        for(k=0;k<K;k++)
          for(r=0;r<3;r++)
            for(s=0;s<3;s++)
              O[n][c][t] += I[n][k][t+r*WP+s]*W[c][k][r][s];
#pragma endscop
}
