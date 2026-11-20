#define C 512
#define S 1
#define FORWARD 1
#define N (32*C*S)
#define ND 36352
extern float input[N],aux[N],output[ND],p[C],q[C];
void kernel(void);
