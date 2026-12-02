extern unsigned active_kernel;
const unsigned kernel_count=4;
void compute_3d13c5485829d172a920(void);
void compute_28bf219c7e64e015d338(void);
void compute_227f1d5e0efb9f85cf7d(void);
void compute_8d5e45e25c7ab1e0e5ff(void);
void run_case(void){switch(active_kernel){
case 0:compute_3d13c5485829d172a920();break;
case 1:compute_28bf219c7e64e015d338();break;
case 2:compute_227f1d5e0efb9f85cf7d();break;
case 3:compute_8d5e45e25c7ab1e0e5ff();break;
default:break;}}
