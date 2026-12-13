#define S1(zT3,zT4,zT5,p,w,k)	XN[16 * p + w][k] = ((R[p][w][k] - mean[k]) * inv[k]);
#define S2(zT3,zT4,zT5,p,w,k)	Y[16 * p + w][k] = ((bn_gamma[k] * XN[16 * p + w][k]) + bn_beta[k]);
#define S3(zT3,zT4,zT5,p,x,k)	P[p][x][k] = Y[32 * p + 2 * x][k];
#define S4(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = 0;
#define S5(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = ((Y[32 * p + 2 * x + 1][k] > P[p][x][k]) ? 1 : PI[p][x][k]);
#define S6(zT3,zT4,zT5,p,x,k)	P[p][x][k] = ((Y[32 * p + 2 * x + 1][k] > P[p][x][k]) ? Y[32 * p + 2 * x + 1][k] : P[p][x][k]);
#define S7(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = ((Y[32 * p + 2 * x + 16][k] > P[p][x][k]) ? 2 : PI[p][x][k]);
#define S8(zT3,zT4,zT5,p,x,k)	P[p][x][k] = ((Y[32 * p + 2 * x + 16][k] > P[p][x][k]) ? Y[32 * p + 2 * x + 16][k] : P[p][x][k]);
#define S9(zT3,zT4,zT5,p,x,k)	PI[p][x][k] = ((Y[32 * p + 2 * x + 17][k] > P[p][x][k]) ? 3 : PI[p][x][k]);
#define S10(zT3,zT4,zT5,p,x,k)	P[p][x][k] = ((Y[32 * p + 2 * x + 17][k] > P[p][x][k]) ? Y[32 * p + 2 * x + 17][k] : P[p][x][k]);

		int t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20;

	register int lbv, ubv;

/* Start of CLooG code */
for (t1=0;t1<=1;t1++) {
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S4(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=15;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=15;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S1(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=15;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=15;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S2(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S3(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S5(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S6(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S7(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S8(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S9(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
  for (t9=0;t9<=7;t9++) {
    for (t18=32*t9;t18<=32*t9+31;t18++) {
      for (t19=0;t19<=7;t19++) {
        lbv=32*t1;
        ubv=32*t1+31;
        #pragma ivdep
        #pragma vector always
        for (t20=lbv;t20<=ubv;t20++) {
          S10(t1,t9,0,t18,t19,t20);
        }
      }
    }
  }
}
/* End of CLooG code */
