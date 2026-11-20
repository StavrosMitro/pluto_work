extern unsigned active_kernel;
const unsigned kernel_count=4;
void compute_420d78ed5f49da6a6bc5(void);
void compute_63571d2d82f3df063c69(void);
void compute_fb6f1e3c9fdc669dd8a3(void);
void compute_6784b6877ad368164cc9(void);
void run_case(void){switch(active_kernel){
case 0:compute_420d78ed5f49da6a6bc5();break;
case 1:compute_63571d2d82f3df063c69();break;
case 2:compute_fb6f1e3c9fdc669dd8a3();break;
case 3:compute_6784b6877ad368164cc9();break;
default:break;}}
