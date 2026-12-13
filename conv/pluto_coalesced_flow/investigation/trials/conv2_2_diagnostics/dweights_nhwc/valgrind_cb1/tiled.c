#define S1(zT4,zT5,zT6,zT7,r,s,c,k)	dW[r][s][c][k] = 0;
#define S2(zT7,zT8,zT9,zT10,zT11,r,s,c,k,n,h,w)	dW[r][s][c][k] += (I[n][r + h][s + w][c] * dO[n][h][w][k]);

		int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15;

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
for (t7=0;t7<=2;t7++) {
  for (t8=0;t8<=2;t8++) {
    for (t9=0;t9<=63;t9++) {
      for (t10=0;t10<=31;t10++) {
        for (t12=0;t12<=15;t12++) {
          for (t14=0;t14<=15;t14++) {
            lbv=0;
            ubv=63;
            #pragma ivdep
            #pragma vector always
            for (t15=lbv;t15<=ubv;t15++) {
              S2(0,0,0,0,0,t7,t8,t9,t15,t10,t12,t14);
            }
          }
        }
      }
    }
  }
}
/* End of CLooG code */
