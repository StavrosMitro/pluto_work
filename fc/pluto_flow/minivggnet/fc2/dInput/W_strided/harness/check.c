extern float dI[32][512], dO[32][100], W[512][100];

#define BATCH 32
#define IN 512
#define OUT 100
#define RESULT dI

#include "../../../../check.h"
