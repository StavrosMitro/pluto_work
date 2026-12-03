extern float dI[32][512], dO[32][100], WT[100][512];
extern float W[512][100];

#define BATCH 32
#define IN 512
#define OUT 100
#define RESULT dI
#define PACK_WEIGHTS

#include "../../../../check.h"
