extern float I[32][4096], W[4096][512], O[32][512], bias[512];
extern float R[32][512];

#define BATCH 32
#define IN 4096
#define OUT 512
#define RESULT O
#define FORWARD
#define FUSED_RELU

#include "../../../../check.h"
