#include <math.h>
#include "fusion_rvv.h"
#include <string.h>

static inline float operator_exp_scalar(float input){
 float x=fmaxf(fminf(input,88.3762626647949f),-88.3762626647949f);
 float fx=x*1.44269504088896341f;fx=fx+0.5f;
 float tmp=(float)(int)fx;fx=tmp-(fx<tmp?1.0f:0.0f);
 tmp=fx*0.693359375f;x=x-tmp;tmp=fx*(-2.12194440e-4f);x=x-tmp;
 float z=x*x;float y=1.9875691500E-4f;
 y=y*x;y=y+1.3981999507E-3f;y=y*x;y=y+8.3334519073E-3f;
 y=y*x;y=y+4.1665795894E-2f;y=y*x;y=y+1.6666665459E-1f;
 y=y*x;y=y+5.0000001201E-1f;y=y*z;y=y+x;y=y+1.0f;
 uint32_t bits=(uint32_t)((int)fx+127)<<23;float scale;memcpy(&scale,&bits,4);
 return y*scale;
}
static inline fv f_exp(fv a,size_t n){fv r;for(size_t i=0;i<n;i++)r.x[i]=operator_exp_scalar(a.x[i]);return r;}
static inline mv m_not(mv a,size_t n){mv r;for(size_t i=0;i<n;i++)r.x[i]=!a.x[i];return r;}
static inline fv f_mload(const float *p,ptrdiff_t stride,mv m,size_t n){fv r;for(size_t i=0;i<n;i++)if(m.x[i])r.x[i]=*(const float*)((const char*)p+i*stride);return r;}
static inline fv f_maskadd(fv a,fv b,mv m,size_t n){fv r;for(size_t i=0;i<n;i++)if(m.x[i])r.x[i]=a.x[i]+b.x[i];return r;}
static inline void f_mstore(float *p,ptrdiff_t stride,fv a,mv m,size_t n){for(size_t i=0;i<n;i++)if(m.x[i])*(float*)((char*)p+i*stride)=a.x[i];}
static inline float f_maxred(fv a,float seed,size_t n){for(size_t i=0;i<n;i++)if(a.x[i]>seed)seed=a.x[i];return seed;}

static inline fv f_index(int first,size_t n){fv r;for(size_t j=0;j<n;j++)r.x[j]=(float)(first+(int)j);return r;}
static inline fv f_msub(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]-y.x[j];return r;}
static inline fv f_mmul(fv x,fv y,mv mask,size_t n){fv r={0};for(size_t j=0;j<n;j++)if(mask.x[j])r.x[j]=x.x[j]*y.x[j];return r;}

#define min(a,b) ((a)<(b)?(a):(b))
#define max(a,b) ((a)>(b)?(a):(b))
#define floord(n,d) (((n)<0)?-((-(n)+(d)-1)/(d)):(n)/(d))
#define ceild(n,d) (((n)<0)?-((-(n))/(d)):((n)+(d)-1)/(d))
float I[32][100];
float Y[32][100];
float total[32];
void kernel(void)
{
int lbv;
int operator_batch;
int t1;
int t2;
int t3;
int t4;
int ubv;
{
for(operator_batch = 0;operator_batch < (32 - 22);operator_batch += 23){
total[operator_batch + 0] = 0.0f;
total[operator_batch + 1] = 0.0f;
total[operator_batch + 2] = 0.0f;
total[operator_batch + 3] = 0.0f;
total[operator_batch + 4] = 0.0f;
total[operator_batch + 5] = 0.0f;
total[operator_batch + 6] = 0.0f;
total[operator_batch + 7] = 0.0f;
total[operator_batch + 8] = 0.0f;
total[operator_batch + 9] = 0.0f;
total[operator_batch + 10] = 0.0f;
total[operator_batch + 11] = 0.0f;
total[operator_batch + 12] = 0.0f;
total[operator_batch + 13] = 0.0f;
total[operator_batch + 14] = 0.0f;
total[operator_batch + 15] = 0.0f;
total[operator_batch + 16] = 0.0f;
total[operator_batch + 17] = 0.0f;
total[operator_batch + 18] = 0.0f;
total[operator_batch + 19] = 0.0f;
total[operator_batch + 20] = 0.0f;
total[operator_batch + 21] = 0.0f;
total[operator_batch + 22] = 0.0f;























{t4 = 0;for(;t4+63<=(99);t4+=64){size_t rv_vl1=64;{
fv rv_v2=f_load(&I[operator_batch + 0][t4],4,rv_vl1);
fv rv_v3=f_exp(rv_v2,rv_vl1);
total[operator_batch + 0]=f_red(rv_v3,total[operator_batch + 0],rv_vl1);
fv rv_v4=f_load(&I[operator_batch + 1][t4],4,rv_vl1);
fv rv_v5=f_exp(rv_v4,rv_vl1);
total[operator_batch + 1]=f_red(rv_v5,total[operator_batch + 1],rv_vl1);
fv rv_v6=f_load(&I[operator_batch + 2][t4],4,rv_vl1);
fv rv_v7=f_exp(rv_v6,rv_vl1);
total[operator_batch + 2]=f_red(rv_v7,total[operator_batch + 2],rv_vl1);
fv rv_v8=f_load(&I[operator_batch + 3][t4],4,rv_vl1);
fv rv_v9=f_exp(rv_v8,rv_vl1);
total[operator_batch + 3]=f_red(rv_v9,total[operator_batch + 3],rv_vl1);
fv rv_v10=f_load(&I[operator_batch + 4][t4],4,rv_vl1);
fv rv_v11=f_exp(rv_v10,rv_vl1);
total[operator_batch + 4]=f_red(rv_v11,total[operator_batch + 4],rv_vl1);
fv rv_v12=f_load(&I[operator_batch + 5][t4],4,rv_vl1);
fv rv_v13=f_exp(rv_v12,rv_vl1);
total[operator_batch + 5]=f_red(rv_v13,total[operator_batch + 5],rv_vl1);
fv rv_v14=f_load(&I[operator_batch + 6][t4],4,rv_vl1);
fv rv_v15=f_exp(rv_v14,rv_vl1);
total[operator_batch + 6]=f_red(rv_v15,total[operator_batch + 6],rv_vl1);
fv rv_v16=f_load(&I[operator_batch + 7][t4],4,rv_vl1);
fv rv_v17=f_exp(rv_v16,rv_vl1);
total[operator_batch + 7]=f_red(rv_v17,total[operator_batch + 7],rv_vl1);
fv rv_v18=f_load(&I[operator_batch + 8][t4],4,rv_vl1);
fv rv_v19=f_exp(rv_v18,rv_vl1);
total[operator_batch + 8]=f_red(rv_v19,total[operator_batch + 8],rv_vl1);
fv rv_v20=f_load(&I[operator_batch + 9][t4],4,rv_vl1);
fv rv_v21=f_exp(rv_v20,rv_vl1);
total[operator_batch + 9]=f_red(rv_v21,total[operator_batch + 9],rv_vl1);
fv rv_v22=f_load(&I[operator_batch + 10][t4],4,rv_vl1);
fv rv_v23=f_exp(rv_v22,rv_vl1);
total[operator_batch + 10]=f_red(rv_v23,total[operator_batch + 10],rv_vl1);
fv rv_v24=f_load(&I[operator_batch + 11][t4],4,rv_vl1);
fv rv_v25=f_exp(rv_v24,rv_vl1);
total[operator_batch + 11]=f_red(rv_v25,total[operator_batch + 11],rv_vl1);
fv rv_v26=f_load(&I[operator_batch + 12][t4],4,rv_vl1);
fv rv_v27=f_exp(rv_v26,rv_vl1);
total[operator_batch + 12]=f_red(rv_v27,total[operator_batch + 12],rv_vl1);
fv rv_v28=f_load(&I[operator_batch + 13][t4],4,rv_vl1);
fv rv_v29=f_exp(rv_v28,rv_vl1);
total[operator_batch + 13]=f_red(rv_v29,total[operator_batch + 13],rv_vl1);
fv rv_v30=f_load(&I[operator_batch + 14][t4],4,rv_vl1);
fv rv_v31=f_exp(rv_v30,rv_vl1);
total[operator_batch + 14]=f_red(rv_v31,total[operator_batch + 14],rv_vl1);
fv rv_v32=f_load(&I[operator_batch + 15][t4],4,rv_vl1);
fv rv_v33=f_exp(rv_v32,rv_vl1);
total[operator_batch + 15]=f_red(rv_v33,total[operator_batch + 15],rv_vl1);
fv rv_v34=f_load(&I[operator_batch + 16][t4],4,rv_vl1);
fv rv_v35=f_exp(rv_v34,rv_vl1);
total[operator_batch + 16]=f_red(rv_v35,total[operator_batch + 16],rv_vl1);
fv rv_v36=f_load(&I[operator_batch + 17][t4],4,rv_vl1);
fv rv_v37=f_exp(rv_v36,rv_vl1);
total[operator_batch + 17]=f_red(rv_v37,total[operator_batch + 17],rv_vl1);
fv rv_v38=f_load(&I[operator_batch + 18][t4],4,rv_vl1);
fv rv_v39=f_exp(rv_v38,rv_vl1);
total[operator_batch + 18]=f_red(rv_v39,total[operator_batch + 18],rv_vl1);
fv rv_v40=f_load(&I[operator_batch + 19][t4],4,rv_vl1);
fv rv_v41=f_exp(rv_v40,rv_vl1);
total[operator_batch + 19]=f_red(rv_v41,total[operator_batch + 19],rv_vl1);
fv rv_v42=f_load(&I[operator_batch + 20][t4],4,rv_vl1);
fv rv_v43=f_exp(rv_v42,rv_vl1);
total[operator_batch + 20]=f_red(rv_v43,total[operator_batch + 20],rv_vl1);
fv rv_v44=f_load(&I[operator_batch + 21][t4],4,rv_vl1);
fv rv_v45=f_exp(rv_v44,rv_vl1);
total[operator_batch + 21]=f_red(rv_v45,total[operator_batch + 21],rv_vl1);
fv rv_v46=f_load(&I[operator_batch + 22][t4],4,rv_vl1);
fv rv_v47=f_exp(rv_v46,rv_vl1);
total[operator_batch + 22]=f_red(rv_v47,total[operator_batch + 22],rv_vl1);
}}{size_t rv_vl1=36;{
fv rv_v48=f_load(&I[operator_batch + 0][t4],4,rv_vl1);
fv rv_v49=f_exp(rv_v48,rv_vl1);
total[operator_batch + 0]=f_red(rv_v49,total[operator_batch + 0],rv_vl1);
fv rv_v50=f_load(&I[operator_batch + 1][t4],4,rv_vl1);
fv rv_v51=f_exp(rv_v50,rv_vl1);
total[operator_batch + 1]=f_red(rv_v51,total[operator_batch + 1],rv_vl1);
fv rv_v52=f_load(&I[operator_batch + 2][t4],4,rv_vl1);
fv rv_v53=f_exp(rv_v52,rv_vl1);
total[operator_batch + 2]=f_red(rv_v53,total[operator_batch + 2],rv_vl1);
fv rv_v54=f_load(&I[operator_batch + 3][t4],4,rv_vl1);
fv rv_v55=f_exp(rv_v54,rv_vl1);
total[operator_batch + 3]=f_red(rv_v55,total[operator_batch + 3],rv_vl1);
fv rv_v56=f_load(&I[operator_batch + 4][t4],4,rv_vl1);
fv rv_v57=f_exp(rv_v56,rv_vl1);
total[operator_batch + 4]=f_red(rv_v57,total[operator_batch + 4],rv_vl1);
fv rv_v58=f_load(&I[operator_batch + 5][t4],4,rv_vl1);
fv rv_v59=f_exp(rv_v58,rv_vl1);
total[operator_batch + 5]=f_red(rv_v59,total[operator_batch + 5],rv_vl1);
fv rv_v60=f_load(&I[operator_batch + 6][t4],4,rv_vl1);
fv rv_v61=f_exp(rv_v60,rv_vl1);
total[operator_batch + 6]=f_red(rv_v61,total[operator_batch + 6],rv_vl1);
fv rv_v62=f_load(&I[operator_batch + 7][t4],4,rv_vl1);
fv rv_v63=f_exp(rv_v62,rv_vl1);
total[operator_batch + 7]=f_red(rv_v63,total[operator_batch + 7],rv_vl1);
fv rv_v64=f_load(&I[operator_batch + 8][t4],4,rv_vl1);
fv rv_v65=f_exp(rv_v64,rv_vl1);
total[operator_batch + 8]=f_red(rv_v65,total[operator_batch + 8],rv_vl1);
fv rv_v66=f_load(&I[operator_batch + 9][t4],4,rv_vl1);
fv rv_v67=f_exp(rv_v66,rv_vl1);
total[operator_batch + 9]=f_red(rv_v67,total[operator_batch + 9],rv_vl1);
fv rv_v68=f_load(&I[operator_batch + 10][t4],4,rv_vl1);
fv rv_v69=f_exp(rv_v68,rv_vl1);
total[operator_batch + 10]=f_red(rv_v69,total[operator_batch + 10],rv_vl1);
fv rv_v70=f_load(&I[operator_batch + 11][t4],4,rv_vl1);
fv rv_v71=f_exp(rv_v70,rv_vl1);
total[operator_batch + 11]=f_red(rv_v71,total[operator_batch + 11],rv_vl1);
fv rv_v72=f_load(&I[operator_batch + 12][t4],4,rv_vl1);
fv rv_v73=f_exp(rv_v72,rv_vl1);
total[operator_batch + 12]=f_red(rv_v73,total[operator_batch + 12],rv_vl1);
fv rv_v74=f_load(&I[operator_batch + 13][t4],4,rv_vl1);
fv rv_v75=f_exp(rv_v74,rv_vl1);
total[operator_batch + 13]=f_red(rv_v75,total[operator_batch + 13],rv_vl1);
fv rv_v76=f_load(&I[operator_batch + 14][t4],4,rv_vl1);
fv rv_v77=f_exp(rv_v76,rv_vl1);
total[operator_batch + 14]=f_red(rv_v77,total[operator_batch + 14],rv_vl1);
fv rv_v78=f_load(&I[operator_batch + 15][t4],4,rv_vl1);
fv rv_v79=f_exp(rv_v78,rv_vl1);
total[operator_batch + 15]=f_red(rv_v79,total[operator_batch + 15],rv_vl1);
fv rv_v80=f_load(&I[operator_batch + 16][t4],4,rv_vl1);
fv rv_v81=f_exp(rv_v80,rv_vl1);
total[operator_batch + 16]=f_red(rv_v81,total[operator_batch + 16],rv_vl1);
fv rv_v82=f_load(&I[operator_batch + 17][t4],4,rv_vl1);
fv rv_v83=f_exp(rv_v82,rv_vl1);
total[operator_batch + 17]=f_red(rv_v83,total[operator_batch + 17],rv_vl1);
fv rv_v84=f_load(&I[operator_batch + 18][t4],4,rv_vl1);
fv rv_v85=f_exp(rv_v84,rv_vl1);
total[operator_batch + 18]=f_red(rv_v85,total[operator_batch + 18],rv_vl1);
fv rv_v86=f_load(&I[operator_batch + 19][t4],4,rv_vl1);
fv rv_v87=f_exp(rv_v86,rv_vl1);
total[operator_batch + 19]=f_red(rv_v87,total[operator_batch + 19],rv_vl1);
fv rv_v88=f_load(&I[operator_batch + 20][t4],4,rv_vl1);
fv rv_v89=f_exp(rv_v88,rv_vl1);
total[operator_batch + 20]=f_red(rv_v89,total[operator_batch + 20],rv_vl1);
fv rv_v90=f_load(&I[operator_batch + 21][t4],4,rv_vl1);
fv rv_v91=f_exp(rv_v90,rv_vl1);
total[operator_batch + 21]=f_red(rv_v91,total[operator_batch + 21],rv_vl1);
fv rv_v92=f_load(&I[operator_batch + 22][t4],4,rv_vl1);
fv rv_v93=f_exp(rv_v92,rv_vl1);
total[operator_batch + 22]=f_red(rv_v93,total[operator_batch + 22],rv_vl1);
}}t4+=36;}














































{t4 = 0;for(;t4+63<=(99);t4+=64){size_t rv_vl94=64;{
fv rv_v95=f_load(&I[operator_batch + 0][t4],4,rv_vl94);
fv rv_v96=f_exp(rv_v95,rv_vl94);
fv rv_v97=f_splat((float)(total[operator_batch + 0]),rv_vl94);
fv rv_v98=f_div(rv_v96,rv_v97,rv_vl94);
fv rv_v99=f_load(&I[operator_batch + 1][t4],4,rv_vl94);
fv rv_v100=f_exp(rv_v99,rv_vl94);
fv rv_v101=f_splat((float)(total[operator_batch + 1]),rv_vl94);
fv rv_v102=f_div(rv_v100,rv_v101,rv_vl94);
fv rv_v103=f_load(&I[operator_batch + 2][t4],4,rv_vl94);
fv rv_v104=f_exp(rv_v103,rv_vl94);
fv rv_v105=f_splat((float)(total[operator_batch + 2]),rv_vl94);
fv rv_v106=f_div(rv_v104,rv_v105,rv_vl94);
fv rv_v107=f_load(&I[operator_batch + 3][t4],4,rv_vl94);
fv rv_v108=f_exp(rv_v107,rv_vl94);
fv rv_v109=f_splat((float)(total[operator_batch + 3]),rv_vl94);
fv rv_v110=f_div(rv_v108,rv_v109,rv_vl94);
fv rv_v111=f_load(&I[operator_batch + 4][t4],4,rv_vl94);
fv rv_v112=f_exp(rv_v111,rv_vl94);
fv rv_v113=f_splat((float)(total[operator_batch + 4]),rv_vl94);
fv rv_v114=f_div(rv_v112,rv_v113,rv_vl94);
fv rv_v115=f_load(&I[operator_batch + 5][t4],4,rv_vl94);
fv rv_v116=f_exp(rv_v115,rv_vl94);
fv rv_v117=f_splat((float)(total[operator_batch + 5]),rv_vl94);
fv rv_v118=f_div(rv_v116,rv_v117,rv_vl94);
fv rv_v119=f_load(&I[operator_batch + 6][t4],4,rv_vl94);
fv rv_v120=f_exp(rv_v119,rv_vl94);
fv rv_v121=f_splat((float)(total[operator_batch + 6]),rv_vl94);
fv rv_v122=f_div(rv_v120,rv_v121,rv_vl94);
fv rv_v123=f_load(&I[operator_batch + 7][t4],4,rv_vl94);
fv rv_v124=f_exp(rv_v123,rv_vl94);
fv rv_v125=f_splat((float)(total[operator_batch + 7]),rv_vl94);
fv rv_v126=f_div(rv_v124,rv_v125,rv_vl94);
fv rv_v127=f_load(&I[operator_batch + 8][t4],4,rv_vl94);
fv rv_v128=f_exp(rv_v127,rv_vl94);
fv rv_v129=f_splat((float)(total[operator_batch + 8]),rv_vl94);
fv rv_v130=f_div(rv_v128,rv_v129,rv_vl94);
fv rv_v131=f_load(&I[operator_batch + 9][t4],4,rv_vl94);
fv rv_v132=f_exp(rv_v131,rv_vl94);
fv rv_v133=f_splat((float)(total[operator_batch + 9]),rv_vl94);
fv rv_v134=f_div(rv_v132,rv_v133,rv_vl94);
fv rv_v135=f_load(&I[operator_batch + 10][t4],4,rv_vl94);
fv rv_v136=f_exp(rv_v135,rv_vl94);
fv rv_v137=f_splat((float)(total[operator_batch + 10]),rv_vl94);
fv rv_v138=f_div(rv_v136,rv_v137,rv_vl94);
fv rv_v139=f_load(&I[operator_batch + 11][t4],4,rv_vl94);
fv rv_v140=f_exp(rv_v139,rv_vl94);
fv rv_v141=f_splat((float)(total[operator_batch + 11]),rv_vl94);
fv rv_v142=f_div(rv_v140,rv_v141,rv_vl94);
fv rv_v143=f_load(&I[operator_batch + 12][t4],4,rv_vl94);
fv rv_v144=f_exp(rv_v143,rv_vl94);
fv rv_v145=f_splat((float)(total[operator_batch + 12]),rv_vl94);
fv rv_v146=f_div(rv_v144,rv_v145,rv_vl94);
fv rv_v147=f_load(&I[operator_batch + 13][t4],4,rv_vl94);
fv rv_v148=f_exp(rv_v147,rv_vl94);
fv rv_v149=f_splat((float)(total[operator_batch + 13]),rv_vl94);
fv rv_v150=f_div(rv_v148,rv_v149,rv_vl94);
fv rv_v151=f_load(&I[operator_batch + 14][t4],4,rv_vl94);
fv rv_v152=f_exp(rv_v151,rv_vl94);
fv rv_v153=f_splat((float)(total[operator_batch + 14]),rv_vl94);
fv rv_v154=f_div(rv_v152,rv_v153,rv_vl94);
fv rv_v155=f_load(&I[operator_batch + 15][t4],4,rv_vl94);
fv rv_v156=f_exp(rv_v155,rv_vl94);
fv rv_v157=f_splat((float)(total[operator_batch + 15]),rv_vl94);
fv rv_v158=f_div(rv_v156,rv_v157,rv_vl94);
fv rv_v159=f_load(&I[operator_batch + 16][t4],4,rv_vl94);
fv rv_v160=f_exp(rv_v159,rv_vl94);
fv rv_v161=f_splat((float)(total[operator_batch + 16]),rv_vl94);
fv rv_v162=f_div(rv_v160,rv_v161,rv_vl94);
fv rv_v163=f_load(&I[operator_batch + 17][t4],4,rv_vl94);
fv rv_v164=f_exp(rv_v163,rv_vl94);
fv rv_v165=f_splat((float)(total[operator_batch + 17]),rv_vl94);
fv rv_v166=f_div(rv_v164,rv_v165,rv_vl94);
fv rv_v167=f_load(&I[operator_batch + 18][t4],4,rv_vl94);
fv rv_v168=f_exp(rv_v167,rv_vl94);
fv rv_v169=f_splat((float)(total[operator_batch + 18]),rv_vl94);
fv rv_v170=f_div(rv_v168,rv_v169,rv_vl94);
fv rv_v171=f_load(&I[operator_batch + 19][t4],4,rv_vl94);
fv rv_v172=f_exp(rv_v171,rv_vl94);
fv rv_v173=f_splat((float)(total[operator_batch + 19]),rv_vl94);
fv rv_v174=f_div(rv_v172,rv_v173,rv_vl94);
fv rv_v175=f_load(&I[operator_batch + 20][t4],4,rv_vl94);
fv rv_v176=f_exp(rv_v175,rv_vl94);
fv rv_v177=f_splat((float)(total[operator_batch + 20]),rv_vl94);
fv rv_v178=f_div(rv_v176,rv_v177,rv_vl94);
fv rv_v179=f_load(&I[operator_batch + 21][t4],4,rv_vl94);
fv rv_v180=f_exp(rv_v179,rv_vl94);
fv rv_v181=f_splat((float)(total[operator_batch + 21]),rv_vl94);
fv rv_v182=f_div(rv_v180,rv_v181,rv_vl94);
fv rv_v183=f_load(&I[operator_batch + 22][t4],4,rv_vl94);
fv rv_v184=f_exp(rv_v183,rv_vl94);
fv rv_v185=f_splat((float)(total[operator_batch + 22]),rv_vl94);
fv rv_v186=f_div(rv_v184,rv_v185,rv_vl94);
f_store(&Y[operator_batch + 0][t4],4,rv_v98,rv_vl94);
f_store(&Y[operator_batch + 1][t4],4,rv_v102,rv_vl94);
f_store(&Y[operator_batch + 2][t4],4,rv_v106,rv_vl94);
f_store(&Y[operator_batch + 3][t4],4,rv_v110,rv_vl94);
f_store(&Y[operator_batch + 4][t4],4,rv_v114,rv_vl94);
f_store(&Y[operator_batch + 5][t4],4,rv_v118,rv_vl94);
f_store(&Y[operator_batch + 6][t4],4,rv_v122,rv_vl94);
f_store(&Y[operator_batch + 7][t4],4,rv_v126,rv_vl94);
f_store(&Y[operator_batch + 8][t4],4,rv_v130,rv_vl94);
f_store(&Y[operator_batch + 9][t4],4,rv_v134,rv_vl94);
f_store(&Y[operator_batch + 10][t4],4,rv_v138,rv_vl94);
f_store(&Y[operator_batch + 11][t4],4,rv_v142,rv_vl94);
f_store(&Y[operator_batch + 12][t4],4,rv_v146,rv_vl94);
f_store(&Y[operator_batch + 13][t4],4,rv_v150,rv_vl94);
f_store(&Y[operator_batch + 14][t4],4,rv_v154,rv_vl94);
f_store(&Y[operator_batch + 15][t4],4,rv_v158,rv_vl94);
f_store(&Y[operator_batch + 16][t4],4,rv_v162,rv_vl94);
f_store(&Y[operator_batch + 17][t4],4,rv_v166,rv_vl94);
f_store(&Y[operator_batch + 18][t4],4,rv_v170,rv_vl94);
f_store(&Y[operator_batch + 19][t4],4,rv_v174,rv_vl94);
f_store(&Y[operator_batch + 20][t4],4,rv_v178,rv_vl94);
f_store(&Y[operator_batch + 21][t4],4,rv_v182,rv_vl94);
f_store(&Y[operator_batch + 22][t4],4,rv_v186,rv_vl94);
}}{size_t rv_vl94=36;{
fv rv_v187=f_load(&I[operator_batch + 0][t4],4,rv_vl94);
fv rv_v188=f_exp(rv_v187,rv_vl94);
fv rv_v189=f_splat((float)(total[operator_batch + 0]),rv_vl94);
fv rv_v190=f_div(rv_v188,rv_v189,rv_vl94);
fv rv_v191=f_load(&I[operator_batch + 1][t4],4,rv_vl94);
fv rv_v192=f_exp(rv_v191,rv_vl94);
fv rv_v193=f_splat((float)(total[operator_batch + 1]),rv_vl94);
fv rv_v194=f_div(rv_v192,rv_v193,rv_vl94);
fv rv_v195=f_load(&I[operator_batch + 2][t4],4,rv_vl94);
fv rv_v196=f_exp(rv_v195,rv_vl94);
fv rv_v197=f_splat((float)(total[operator_batch + 2]),rv_vl94);
fv rv_v198=f_div(rv_v196,rv_v197,rv_vl94);
fv rv_v199=f_load(&I[operator_batch + 3][t4],4,rv_vl94);
fv rv_v200=f_exp(rv_v199,rv_vl94);
fv rv_v201=f_splat((float)(total[operator_batch + 3]),rv_vl94);
fv rv_v202=f_div(rv_v200,rv_v201,rv_vl94);
fv rv_v203=f_load(&I[operator_batch + 4][t4],4,rv_vl94);
fv rv_v204=f_exp(rv_v203,rv_vl94);
fv rv_v205=f_splat((float)(total[operator_batch + 4]),rv_vl94);
fv rv_v206=f_div(rv_v204,rv_v205,rv_vl94);
fv rv_v207=f_load(&I[operator_batch + 5][t4],4,rv_vl94);
fv rv_v208=f_exp(rv_v207,rv_vl94);
fv rv_v209=f_splat((float)(total[operator_batch + 5]),rv_vl94);
fv rv_v210=f_div(rv_v208,rv_v209,rv_vl94);
fv rv_v211=f_load(&I[operator_batch + 6][t4],4,rv_vl94);
fv rv_v212=f_exp(rv_v211,rv_vl94);
fv rv_v213=f_splat((float)(total[operator_batch + 6]),rv_vl94);
fv rv_v214=f_div(rv_v212,rv_v213,rv_vl94);
fv rv_v215=f_load(&I[operator_batch + 7][t4],4,rv_vl94);
fv rv_v216=f_exp(rv_v215,rv_vl94);
fv rv_v217=f_splat((float)(total[operator_batch + 7]),rv_vl94);
fv rv_v218=f_div(rv_v216,rv_v217,rv_vl94);
fv rv_v219=f_load(&I[operator_batch + 8][t4],4,rv_vl94);
fv rv_v220=f_exp(rv_v219,rv_vl94);
fv rv_v221=f_splat((float)(total[operator_batch + 8]),rv_vl94);
fv rv_v222=f_div(rv_v220,rv_v221,rv_vl94);
fv rv_v223=f_load(&I[operator_batch + 9][t4],4,rv_vl94);
fv rv_v224=f_exp(rv_v223,rv_vl94);
fv rv_v225=f_splat((float)(total[operator_batch + 9]),rv_vl94);
fv rv_v226=f_div(rv_v224,rv_v225,rv_vl94);
fv rv_v227=f_load(&I[operator_batch + 10][t4],4,rv_vl94);
fv rv_v228=f_exp(rv_v227,rv_vl94);
fv rv_v229=f_splat((float)(total[operator_batch + 10]),rv_vl94);
fv rv_v230=f_div(rv_v228,rv_v229,rv_vl94);
fv rv_v231=f_load(&I[operator_batch + 11][t4],4,rv_vl94);
fv rv_v232=f_exp(rv_v231,rv_vl94);
fv rv_v233=f_splat((float)(total[operator_batch + 11]),rv_vl94);
fv rv_v234=f_div(rv_v232,rv_v233,rv_vl94);
fv rv_v235=f_load(&I[operator_batch + 12][t4],4,rv_vl94);
fv rv_v236=f_exp(rv_v235,rv_vl94);
fv rv_v237=f_splat((float)(total[operator_batch + 12]),rv_vl94);
fv rv_v238=f_div(rv_v236,rv_v237,rv_vl94);
fv rv_v239=f_load(&I[operator_batch + 13][t4],4,rv_vl94);
fv rv_v240=f_exp(rv_v239,rv_vl94);
fv rv_v241=f_splat((float)(total[operator_batch + 13]),rv_vl94);
fv rv_v242=f_div(rv_v240,rv_v241,rv_vl94);
fv rv_v243=f_load(&I[operator_batch + 14][t4],4,rv_vl94);
fv rv_v244=f_exp(rv_v243,rv_vl94);
fv rv_v245=f_splat((float)(total[operator_batch + 14]),rv_vl94);
fv rv_v246=f_div(rv_v244,rv_v245,rv_vl94);
fv rv_v247=f_load(&I[operator_batch + 15][t4],4,rv_vl94);
fv rv_v248=f_exp(rv_v247,rv_vl94);
fv rv_v249=f_splat((float)(total[operator_batch + 15]),rv_vl94);
fv rv_v250=f_div(rv_v248,rv_v249,rv_vl94);
fv rv_v251=f_load(&I[operator_batch + 16][t4],4,rv_vl94);
fv rv_v252=f_exp(rv_v251,rv_vl94);
fv rv_v253=f_splat((float)(total[operator_batch + 16]),rv_vl94);
fv rv_v254=f_div(rv_v252,rv_v253,rv_vl94);
fv rv_v255=f_load(&I[operator_batch + 17][t4],4,rv_vl94);
fv rv_v256=f_exp(rv_v255,rv_vl94);
fv rv_v257=f_splat((float)(total[operator_batch + 17]),rv_vl94);
fv rv_v258=f_div(rv_v256,rv_v257,rv_vl94);
fv rv_v259=f_load(&I[operator_batch + 18][t4],4,rv_vl94);
fv rv_v260=f_exp(rv_v259,rv_vl94);
fv rv_v261=f_splat((float)(total[operator_batch + 18]),rv_vl94);
fv rv_v262=f_div(rv_v260,rv_v261,rv_vl94);
fv rv_v263=f_load(&I[operator_batch + 19][t4],4,rv_vl94);
fv rv_v264=f_exp(rv_v263,rv_vl94);
fv rv_v265=f_splat((float)(total[operator_batch + 19]),rv_vl94);
fv rv_v266=f_div(rv_v264,rv_v265,rv_vl94);
fv rv_v267=f_load(&I[operator_batch + 20][t4],4,rv_vl94);
fv rv_v268=f_exp(rv_v267,rv_vl94);
fv rv_v269=f_splat((float)(total[operator_batch + 20]),rv_vl94);
fv rv_v270=f_div(rv_v268,rv_v269,rv_vl94);
fv rv_v271=f_load(&I[operator_batch + 21][t4],4,rv_vl94);
fv rv_v272=f_exp(rv_v271,rv_vl94);
fv rv_v273=f_splat((float)(total[operator_batch + 21]),rv_vl94);
fv rv_v274=f_div(rv_v272,rv_v273,rv_vl94);
fv rv_v275=f_load(&I[operator_batch + 22][t4],4,rv_vl94);
fv rv_v276=f_exp(rv_v275,rv_vl94);
fv rv_v277=f_splat((float)(total[operator_batch + 22]),rv_vl94);
fv rv_v278=f_div(rv_v276,rv_v277,rv_vl94);
f_store(&Y[operator_batch + 0][t4],4,rv_v190,rv_vl94);
f_store(&Y[operator_batch + 1][t4],4,rv_v194,rv_vl94);
f_store(&Y[operator_batch + 2][t4],4,rv_v198,rv_vl94);
f_store(&Y[operator_batch + 3][t4],4,rv_v202,rv_vl94);
f_store(&Y[operator_batch + 4][t4],4,rv_v206,rv_vl94);
f_store(&Y[operator_batch + 5][t4],4,rv_v210,rv_vl94);
f_store(&Y[operator_batch + 6][t4],4,rv_v214,rv_vl94);
f_store(&Y[operator_batch + 7][t4],4,rv_v218,rv_vl94);
f_store(&Y[operator_batch + 8][t4],4,rv_v222,rv_vl94);
f_store(&Y[operator_batch + 9][t4],4,rv_v226,rv_vl94);
f_store(&Y[operator_batch + 10][t4],4,rv_v230,rv_vl94);
f_store(&Y[operator_batch + 11][t4],4,rv_v234,rv_vl94);
f_store(&Y[operator_batch + 12][t4],4,rv_v238,rv_vl94);
f_store(&Y[operator_batch + 13][t4],4,rv_v242,rv_vl94);
f_store(&Y[operator_batch + 14][t4],4,rv_v246,rv_vl94);
f_store(&Y[operator_batch + 15][t4],4,rv_v250,rv_vl94);
f_store(&Y[operator_batch + 16][t4],4,rv_v254,rv_vl94);
f_store(&Y[operator_batch + 17][t4],4,rv_v258,rv_vl94);
f_store(&Y[operator_batch + 18][t4],4,rv_v262,rv_vl94);
f_store(&Y[operator_batch + 19][t4],4,rv_v266,rv_vl94);
f_store(&Y[operator_batch + 20][t4],4,rv_v270,rv_vl94);
f_store(&Y[operator_batch + 21][t4],4,rv_v274,rv_vl94);
f_store(&Y[operator_batch + 22][t4],4,rv_v278,rv_vl94);
}}t4+=36;}
}
for(operator_batch = operator_batch;operator_batch < 32;operator_batch++){
{
total[operator_batch] = 0.0f;
{
{

{t4 = 0;for(;t4+63<=(99);t4+=64){size_t rv_vl279=64;{
fv rv_v280=f_load(&I[operator_batch][t4],4,rv_vl279);
fv rv_v281=f_exp(rv_v280,rv_vl279);
total[operator_batch]=f_red(rv_v281,total[operator_batch],rv_vl279);
}}{size_t rv_vl279=36;{
fv rv_v282=f_load(&I[operator_batch][t4],4,rv_vl279);
fv rv_v283=f_exp(rv_v282,rv_vl279);
total[operator_batch]=f_red(rv_v283,total[operator_batch],rv_vl279);
}}t4+=36;}
}
}
}
{
{


{t4 = 0;for(;t4+63<=(99);t4+=64){size_t rv_vl284=64;{
fv rv_v285=f_load(&I[operator_batch][t4],4,rv_vl284);
fv rv_v286=f_exp(rv_v285,rv_vl284);
fv rv_v287=f_splat((float)(total[operator_batch]),rv_vl284);
fv rv_v288=f_div(rv_v286,rv_v287,rv_vl284);
f_store(&Y[operator_batch][t4],4,rv_v288,rv_vl284);
}}{size_t rv_vl284=36;{
fv rv_v289=f_load(&I[operator_batch][t4],4,rv_vl284);
fv rv_v290=f_exp(rv_v289,rv_vl284);
fv rv_v291=f_splat((float)(total[operator_batch]),rv_vl284);
fv rv_v292=f_div(rv_v290,rv_v291,rv_vl284);
f_store(&Y[operator_batch][t4],4,rv_v292,rv_vl284);
}}t4+=36;}
}
}
}
}
}
