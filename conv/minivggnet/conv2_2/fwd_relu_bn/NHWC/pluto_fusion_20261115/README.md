# NHWC forward + ReLU + spatial training BN

Διορθωμένη είσοδος BN με traversal `n,y,x,k`, ανεξάρτητο FP32 sum ανά k.

Το [out.c](out.c) είναι το fusion-only αποτέλεσμα. Το [vectorization/out.c](vectorization/out.c) έχει τον channel άξονα εσωτερικά και stock vector pragmas.

Η νεότερη δοκιμή με πρώτα ολοκληρωμένο forward+ReLU βρίσκεται στο [from_vector_relu](from_vector_relu/README.md).

Native validation PASS για input/output, 3 datasets. Χωρίς RVV/FPGA.
