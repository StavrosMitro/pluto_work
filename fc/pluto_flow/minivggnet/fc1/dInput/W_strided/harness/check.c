extern float dI[32][4096], dO[32][512], W[4096][512];

#define BATCH 32
#define IN 4096
#define OUT 512
#define RESULT dI

#include "../../../../check.h"
