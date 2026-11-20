#include <stddef.h>
typedef float elem_t;
#define SEWS "32"
#define C 64
#define K 64
#define P 16
#define Q 16
#define WP 18
#define S 288
extern float I[1][C][(P+2)*WP+2];
extern float W[K][C][3][3];
extern float bias[K];
extern float F[1][K][S];
extern float O[1][K][P][Q];
