#include <stddef.h>
#include <stdint.h>
void mp_op_backward_nhwc_to_nchw_pluto(const float *restrict d_output,const int32_t *restrict indices,float *restrict d_input,int channels,int in_h,int in_w,int out_h,int out_w){
int c,out_y,out_x,y,x;
#pragma scop
for(c=0;c<channels;c++){
for(y=0;y<in_h;y++){
for(x=0;x<in_w;x++){
d_input[c*in_h*in_w+y*in_w+x]=0.0f;
}
}
}
for(out_y=0;out_y<out_h;out_y++){
for(out_x=0;out_x<out_w;out_x++){
for(c=0;c<channels;c++){
float grad=d_output[(out_y*out_w+out_x)*channels+c];int32_t idx=indices[(out_y*out_w+out_x)*channels+c];
d_input[c*in_h*in_w+(2*out_y+0)*in_w+2*out_x+0]=(idx==0)?grad:0.0f;
d_input[c*in_h*in_w+(2*out_y+0)*in_w+2*out_x+1]=(idx==1)?grad:0.0f;
d_input[c*in_h*in_w+(2*out_y+1)*in_w+2*out_x+0]=(idx==2)?grad:0.0f;
d_input[c*in_h*in_w+(2*out_y+1)*in_w+2*out_x+1]=(idx==3)?grad:0.0f;
}
}
}
#pragma endscop
}
