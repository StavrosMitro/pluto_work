#define C 64
#define S 256
#define FORWARD 0
#define N (32*C*S)
#define ND 1048896
extern float input[N],aux[N],output[ND],p[C],q[C];
void kernel(void);
