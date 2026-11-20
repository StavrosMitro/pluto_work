#ifndef FLAT_CASE_H
#define FLAT_CASE_H
#include <stddef.h>
#define FC_N 1
#define FC_H 32
#define FC_C 32
#define FC_K 32
#define FC_WP (FC_H+2)
#define FC_S (FC_H*FC_WP)
#define FC_STORAGE ((FC_H+2)*FC_WP+2)
#define FC_FORWARD 1
#define FC_NAME "fwd/conv1_2/g_m1_k16_c1_r3_s3_sl"
#define C FC_C
#define K FC_K
#define P FC_H
#define Q FC_H
#define WP FC_WP
#define S FC_S
extern float I[FC_N][FC_C][FC_STORAGE];
extern float W[FC_K][FC_C][3][3];
extern float bias[FC_K];
extern float B[FC_N][FC_K][FC_S];
extern float D[FC_N][FC_K][FC_H][FC_H];
void compact_output(void);
void run_case(void);
#endif

extern float FC_STREAM[FC_N][FC_K][FC_S];
