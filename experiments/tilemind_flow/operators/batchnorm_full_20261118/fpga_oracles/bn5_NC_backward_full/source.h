#define C 512
#define S 1
#define FORWARD 0
#define N (32*C*S)
#define ND 35328
extern float input[N],aux[N],output[ND],p[C],q[C];
void kernel(void);
