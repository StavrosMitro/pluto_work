#define C 64
#define H 16
#define OH 8
#define NO 131072
#define NI 524288
#define INPUT_NHWC 0
extern float input[NI],output[NO];
extern int indices[NO];
void kernel(void);
