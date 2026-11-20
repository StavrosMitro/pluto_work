#ifndef DINPUT_FLAT_H
#define DINPUT_FLAT_H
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
#define WP (Q+2)
#define STREAM (P*WP)
#define INPUT_STORAGE ((P+2)*WP+2)
extern float I[N][K][INPUT_STORAGE];
extern float W[C][K][3][3];
extern float O[N][C][STREAM];
#define INPUT(n,k,h,w) I[n][k][(h)*WP+(w)]
#define WEIGHT(c,k,r,s) W[c][k][r][s]
#define OUTPUT(n,c,h,w) O[n][c][(h)*WP+(w)]
void dinput(void);
#endif
