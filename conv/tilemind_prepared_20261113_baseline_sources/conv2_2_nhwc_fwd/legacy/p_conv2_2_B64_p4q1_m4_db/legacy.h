#include <stddef.h>
typedef float elem_t;
#define SEWS "32"
#define C 64
#define K 64
#define P 16
#define Q 16
#define WP 18
#define S 288
#define B 64
#define CB 1
#define KB 1
extern float I[1][1][P+2][Q+2][C];
extern float W[1][1][3][3][C][K];
extern float bias[1][K];
extern float O[1][1][P][Q][K];
