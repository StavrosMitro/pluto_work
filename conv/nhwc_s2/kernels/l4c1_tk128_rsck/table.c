#include "../../dse.h"
void dse_p_l4c1_tk128_rsck_p4q7_m1_ld(void);
void dse_p_l4c1_tk128_rsck_p7q4_m1_ld(void);
void dse_p_l4c1_tk128_rsck_p4q7_m1_db(void);
void dse_p_l4c1_tk128_rsck_p7q4_m1_db(void);
void dse_p_l4c1_tk128_rsck_p2q7_m2_ld(void);
void dse_p_l4c1_tk128_rsck_p7q2_m2_ld(void);
void dse_p_l4c1_tk128_rsck_p2q7_m2_db(void);
void dse_p_l4c1_tk128_rsck_p7q2_m2_db(void);
void dse_p_l4c1_tk128_rsck_p1q7_m4_ld(void);
void dse_p_l4c1_tk128_rsck_p7q1_m4_ld(void);
void dse_p_l4c1_tk128_rsck_p2q3_m4_db(void);
void dse_p_l4c1_tk128_rsck_p3q2_m4_db(void);
void dse_p_l4c1_tk128_rsck_p1q3_m8_ld(void);
void dse_p_l4c1_tk128_rsck_p3q1_m8_ld(void);
void dse_p_l4c1_tk128_rsck_p1q2_m8_db(void);
void dse_p_l4c1_tk128_rsck_p2q1_m8_db(void);
const dse_kernel_t dse_kernels[] = {
  {"p_l4c1_tk128_rsck_p4q7_m1_ld", dse_p_l4c1_tk128_rsck_p4q7_m1_ld, 1, 4, 7, 0},
  {"p_l4c1_tk128_rsck_p7q4_m1_ld", dse_p_l4c1_tk128_rsck_p7q4_m1_ld, 1, 7, 4, 0},
  {"p_l4c1_tk128_rsck_p4q7_m1_db", dse_p_l4c1_tk128_rsck_p4q7_m1_db, 1, 4, 7, 1},
  {"p_l4c1_tk128_rsck_p7q4_m1_db", dse_p_l4c1_tk128_rsck_p7q4_m1_db, 1, 7, 4, 1},
  {"p_l4c1_tk128_rsck_p2q7_m2_ld", dse_p_l4c1_tk128_rsck_p2q7_m2_ld, 2, 2, 7, 0},
  {"p_l4c1_tk128_rsck_p7q2_m2_ld", dse_p_l4c1_tk128_rsck_p7q2_m2_ld, 2, 7, 2, 0},
  {"p_l4c1_tk128_rsck_p2q7_m2_db", dse_p_l4c1_tk128_rsck_p2q7_m2_db, 2, 2, 7, 1},
  {"p_l4c1_tk128_rsck_p7q2_m2_db", dse_p_l4c1_tk128_rsck_p7q2_m2_db, 2, 7, 2, 1},
  {"p_l4c1_tk128_rsck_p1q7_m4_ld", dse_p_l4c1_tk128_rsck_p1q7_m4_ld, 4, 1, 7, 0},
  {"p_l4c1_tk128_rsck_p7q1_m4_ld", dse_p_l4c1_tk128_rsck_p7q1_m4_ld, 4, 7, 1, 0},
  {"p_l4c1_tk128_rsck_p2q3_m4_db", dse_p_l4c1_tk128_rsck_p2q3_m4_db, 4, 2, 3, 1},
  {"p_l4c1_tk128_rsck_p3q2_m4_db", dse_p_l4c1_tk128_rsck_p3q2_m4_db, 4, 3, 2, 1},
  {"p_l4c1_tk128_rsck_p1q3_m8_ld", dse_p_l4c1_tk128_rsck_p1q3_m8_ld, 8, 1, 3, 0},
  {"p_l4c1_tk128_rsck_p3q1_m8_ld", dse_p_l4c1_tk128_rsck_p3q1_m8_ld, 8, 3, 1, 0},
  {"p_l4c1_tk128_rsck_p1q2_m8_db", dse_p_l4c1_tk128_rsck_p1q2_m8_db, 8, 1, 2, 1},
  {"p_l4c1_tk128_rsck_p2q1_m8_db", dse_p_l4c1_tk128_rsck_p2q1_m8_db, 8, 2, 1, 1},
};
const int dse_num_kernels = 16;
