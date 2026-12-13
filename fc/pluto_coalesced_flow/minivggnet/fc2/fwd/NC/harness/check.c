extern float I[32][512], W[512][100], O[32][100], bias[100];

#define BATCH 32
#define IN 512
#define OUT 100
#define RESULT O
#define FORWARD

#include "../../../../check.h"
