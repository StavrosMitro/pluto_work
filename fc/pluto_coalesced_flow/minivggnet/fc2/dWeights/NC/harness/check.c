extern float I[32][512], dO[32][100], dW[512][100];

#define BATCH 32
#define IN 512
#define OUT 100
#define RESULT dW
#define DWEIGHTS

#include "../../../../check.h"
