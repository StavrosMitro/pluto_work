extern float I[32][4096], dO[32][512], dW[4096][512];

#define BATCH 32
#define IN 4096
#define OUT 512
#define RESULT dW
#define DWEIGHTS

#include "../../../../check.h"
