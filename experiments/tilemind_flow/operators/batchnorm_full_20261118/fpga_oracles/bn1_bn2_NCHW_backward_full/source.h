#define C 32
#define S 1024
#define FORWARD 0
#define N (32*C*S)
#define ND 2097312
extern float input[N],aux[N],output[ND],p[C],q[C];
void kernel(void);
