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
/* Same storage; restore legacy singleton axes explicitly. */
static float * const legacy_storage_base_I = (float*)I;
#undef I
#define I (*(float (*)[1][1][P+2][Q+2][C])legacy_storage_base_I)
/* Same storage; restore legacy singleton axes explicitly. */
static float * const legacy_storage_base_W = (float*)W;
#undef W
#define W (*(float (*)[1][1][3][3][C][K])legacy_storage_base_W)
/* Same storage; restore legacy singleton axes explicitly. */
static float * const legacy_storage_base_bias = (float*)bias;
#undef bias
#define bias (*(float (*)[1][K])legacy_storage_base_bias)
/* Same storage; restore legacy singleton axes explicitly. */
static float * const legacy_storage_base_O = (float*)O;
#undef O
#define O (*(float (*)[1][1][P][Q][K])legacy_storage_base_O)
