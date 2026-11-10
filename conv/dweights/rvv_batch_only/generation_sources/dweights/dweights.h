#ifndef DWEIGHTS_SHAPES_H
#define DWEIGHTS_SHAPES_H
#ifndef N
#define N 16
#endif
#ifndef C
#define C 32
#endif
#ifndef K
#define K 32
#endif
#ifndef P
#define P 32
#endif
#ifndef Q
#define Q 32
#endif
#ifndef LAYOUT
#define LAYOUT 0
#endif
#define WP (Q+2)
#define STREAM (P*WP)
#if LAYOUT == 1
extern float I[N][P+2][Q+2][C];
extern float G[N][P][Q][K];
extern float O[K][3][3][C];
#define INPUT(n,c,h,w) I[n][h][w][c]
#define UPSTREAM(n,k,h,w) G[n][h][w][k]
#define WEIGHT_GRAD(k,c,r,s) O[k][r][s][c]
#elif LAYOUT == 2
extern float I[N][C][(P+2)*WP+2];
extern float G[N][K][STREAM];
extern float O[K][C][3][3];
#define INPUT(n,c,h,w) I[n][c][(h)*WP+(w)]
#define UPSTREAM(n,k,h,w) G[n][k][(h)*WP+(w)]
#define WEIGHT_GRAD(k,c,r,s) O[k][c][r][s]
#else
extern float I[N][C][P+2][Q+2];
extern float G[N][K][P][Q];
extern float O[K][C][3][3];
#define INPUT(n,c,h,w) I[n][c][h][w]
#define UPSTREAM(n,k,h,w) G[n][k][h][w]
#define WEIGHT_GRAD(k,c,r,s) O[k][c][r][s]
#endif
void dweight(void);
#endif
