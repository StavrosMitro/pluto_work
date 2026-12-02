#ifndef DINPUT_SHAPES_H
#define DINPUT_SHAPES_H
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
#ifndef NHWC
#define NHWC 0
#endif
#if NHWC
extern float I[N][P+2][Q+2][K];
extern float W[3][3][K][C];
extern float O[N][P][Q][C];
#define INPUT(n,k,h,w) I[n][h][w][k]
#define WEIGHT(c,k,r,s) W[r][s][k][c]
#define OUTPUT(n,c,h,w) O[n][h][w][c]
#else
extern float I[N][K][P+2][Q+2];
extern float W[C][K][3][3];
extern float O[N][C][P][Q];
#define INPUT(n,k,h,w) I[n][k][h][w]
#define WEIGHT(c,k,r,s) W[c][k][r][s]
#define OUTPUT(n,c,h,w) O[n][c][h][w]
#endif
void dinput(void);
#endif
