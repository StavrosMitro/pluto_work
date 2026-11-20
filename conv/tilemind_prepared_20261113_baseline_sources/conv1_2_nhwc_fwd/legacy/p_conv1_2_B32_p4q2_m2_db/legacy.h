#include <stddef.h>
typedef float elem_t;
#define SEWS "32"
#define C 32
#define K 32
#define P 32
#define Q 32
#define WP 34
#define S 1088
#define B 32
#define CB 1
#define KB 1
extern float I[1][1][P+2][Q+2][C];
extern float W[1][1][3][3][C][K];
extern float bias[1][K];
extern float O[1][1][P][Q][K];
