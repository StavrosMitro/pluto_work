#define C 32
#define H 32
#define OH 16
#define NO 262144
#define NI 1048576
#define INPUT_NHWC 1
extern float input[NI],output[NO];
extern int indices[NO];
void kernel(void);
