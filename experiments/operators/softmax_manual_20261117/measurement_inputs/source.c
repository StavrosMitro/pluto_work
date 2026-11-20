#include "simple.c"
float input[3200],delta_preds[3200],loss_value;
int labels[32];
__attribute__((noinline)) void kernel(void){loss_value=cross_entropy_loss(delta_preds,input,labels,100,32);}
