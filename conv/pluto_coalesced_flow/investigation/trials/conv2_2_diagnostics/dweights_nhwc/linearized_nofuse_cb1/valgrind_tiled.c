#define S1(zT4,zT5,zT6,zT7,r,s,c,k)	dW[r][s][c][k] = 0;
#define S2(zT5,zT6,zT7,zT8,zT9,r,s,c,k,q)	dW[r][s][c][k] += (I[q / 256][r + q / 16 - 16 * (q / 256)][(q % 16) + s][c] * dO[q / 256][q / 16 - 16 * (q / 256)][q % 16][k]);

		int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11;

	register int lbv, ubv;

/* Start of CLooG code */
for (t4=0;t4<=1;t4++) {
  for (t6=0;t6<=2;t6++) {
    for (t7=0;t7<=2;t7++) {
      for (t8=32*t4;t8<=32*t4+31;t8++) {
        lbv=0;
        ubv=63;
        #pragma ivdep
        #pragma vector always
        for (t9=lbv;t9<=ubv;t9++) {
          S1(0,0,t4,0,t6,t7,t8,t9);
        }
      }
    }
  }
}
for (t4=0;t4<=2;t4++) {
  for (t6=0;t6<=93;t6++) {
    for (t7=0;t7<=2;t7++) {
      for (t8=0;t8<=2;t8++) {
        for (t9=24*t4;t9<=min(63,24*t4+23);t9++) {
          for (t10=88*t6;t10<=min(8191,88*t6+87);t10++) {
            lbv=0;
            ubv=63;
            #pragma ivdep
            #pragma vector always
            for (t11=lbv;t11<=ubv;t11++) {
              S2(0,0,t4,0,t6,t7,t8,t9,t11,t10);
            }
          }
        }
      }
    }
  }
}
/* End of CLooG code */
