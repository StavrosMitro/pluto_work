#include <stddef.h>
typedef float elem_t;
#define SEWS "32"
#define C 32
#define K 32
#define P 32
#define Q 32
#define WP 34
#define S 1088
extern float I[1][C][(P+2)*WP+2];
extern float W[K][C][3][3];
extern float bias[K];
extern float F[1][K][S];
extern float O[1][K][P][Q];
