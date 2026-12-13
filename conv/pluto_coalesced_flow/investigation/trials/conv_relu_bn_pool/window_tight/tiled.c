#define S1(zT3,zT4,zT5,p,x,k)	XN[32 * p + 2 * x][k] = ((R[2 * p][2 * x][k] - mean[k]) * inv[k]);
#define S2(zT3,zT4,zT5,p,x,k)	Y[32 * p + 2 * x][k] = ((bn_gamma[k] * XN[32 * p + 2 * x][k]) + bn_beta[k]);
#define S3(zT3,zT4,zT5,p,x,k)	XN[32 * p + 2 * x + 1][k] = ((R[2 * p][2 * x + 1][k] - mean[k]) * inv[k]);
#define S4(zT3,zT4,zT5,p,x,k)	Y[32 * p + 2 * x + 1][k] = ((bn_gamma[k] * XN[32 * p + 2 * x + 1][k]) + bn_beta[k]);
#define S5(zT3,zT4,zT5,p,x,k)	XN[32 * p + 2 * x + 16][k] = ((R[2 * p + 1][2 * x][k] - mean[k]) * inv[k]);
#define S6(zT3,zT4,zT5,p,x,k)	Y[32 * p + 2 * x + 16][k] = ((bn_gamma[k] * XN[32 * p + 2 * x + 16][k]) + bn_beta[k]);
#define S7(zT3,zT4,zT5,p,x,k)	XN[32 * p + 2 * x + 17][k] = ((R[2 * p + 1][2 * x + 1][k] - mean[k]) * inv[k]);
#define S8(zT3,zT4,zT5,p,x,k)	Y[32 * p + 2 * x + 17][k] = ((bn_gamma[k] * XN[32 * p + 2 * x + 17][k]) + bn_beta[k]);
#define S9(zT3,zT4,zT5,p,x,k)	P[p][x][k] = Y[32 * p + 2 * x][k];
#define S10(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = 0;
#define S11(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = ((Y[32 * p + 2 * x + 1][k] > P[p][x][k]) ? 1 : PI[p][x][k]);
#define S12(zT3,zT4,zT5,p,x,k)	P[p][x][k] = ((Y[32 * p + 2 * x + 1][k] > P[p][x][k]) ? Y[32 * p + 2 * x + 1][k] : P[p][x][k]);
#define S13(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = ((Y[32 * p + 2 * x + 16][k] > P[p][x][k]) ? 2 : PI[p][x][k]);
#define S14(zT3,zT4,zT5,p,x,k)	P[p][x][k] = ((Y[32 * p + 2 * x + 16][k] > P[p][x][k]) ? Y[32 * p + 2 * x + 16][k] : P[p][x][k]);
#define S15(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = ((Y[32 * p + 2 * x + 17][k] > P[p][x][k]) ? 3 : PI[p][x][k]);
#define S16(zT3,zT4,zT5,p,x,k)	P[p][x][k] = ((Y[32 * p + 2 * x + 17][k] > P[p][x][k]) ? Y[32 * p + 2 * x + 17][k] : P[p][x][k]);

		int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13;

	register int lbv, ubv;

/* Start of CLooG code */
for (t1=0;t1<=7;t1++) {
  for (t4=32*t1;t4<=32*t1+31;t4++) {
    for (t5=0;t5<=7;t5++) {
      lbv=0;
      ubv=63;
      #pragma ivdep
      #pragma vector always
      for (t6=lbv;t6<=ubv;t6++) {
        S10(t1,0,0,t4,t5,t6);
        S7(t1,0,0,t4,t5,t6);
        S8(t1,0,0,t4,t5,t6);
        S5(t1,0,0,t4,t5,t6);
        S6(t1,0,0,t4,t5,t6);
        S3(t1,0,0,t4,t5,t6);
        S4(t1,0,0,t4,t5,t6);
        S1(t1,0,0,t4,t5,t6);
        S2(t1,0,0,t4,t5,t6);
        S9(t1,0,0,t4,t5,t6);
        S11(t1,0,0,t4,t5,t6);
        S12(t1,0,0,t4,t5,t6);
        S13(t1,0,0,t4,t5,t6);
        S14(t1,0,0,t4,t5,t6);
        S15(t1,0,0,t4,t5,t6);
        S16(t1,0,0,t4,t5,t6);
      }
    }
  }
}
/* End of CLooG code */
