extern float dI_T[4096][32], dO_T[512][32], W[4096][512];

#define BATCH 32
#define IN 4096
#define OUT 512
#define RESULT dI_T
#define TRANSPOSED

#include "../../../../check.h"
