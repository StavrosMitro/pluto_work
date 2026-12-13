extern float dI_T[512][32], dO_T[100][32], W[512][100];

#define BATCH 32
#define IN 512
#define OUT 100
#define RESULT dI_T
#define TRANSPOSED

#include "../../../../check.h"
