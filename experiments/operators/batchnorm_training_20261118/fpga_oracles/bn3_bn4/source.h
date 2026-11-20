#define C 64
#define S 256
#define N (32*C*S)
#define ND (2*N+7*C)
extern float input[N],output[ND],gamma_data[C],beta_data[C];
void kernel(void);
