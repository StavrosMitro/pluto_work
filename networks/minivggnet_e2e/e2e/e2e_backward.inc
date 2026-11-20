    // ================= backward (order of backward_alexnet; conv1_1 dInput omitted, decision A1) =================
    float *dfw2, *dfw1, *dw_c1, *dw_c2, *dw_c3, *dw_c4, *dz, *dp2, *dn3p, *dp1p, *dn1p, *gb;
    // ---- fc2
    E2E_OP("fc2.dW.in", 1, fc2_dW_in(nf, dl));
    E2E_OP("fc2.dW", 1, fc2_dW_run());
    dfw2 = fc2_dW_out();
    E2E_OP("fc2.db", 1, dbias_nc(dl, dfb2, 100));
    E2E_OP("fc2.dIn(standin)", 1, e2e_fc_dinput_standin(dl, fw2, dnf, B, 512, 100));
    E2E_OP("drop_fc.bwd", 1, e2e_mul(dnf, mf, B * 512));
    E2E_OP("bn5.bwd", 1, bn5_bwd_run(dnf, xnf, g5, vr5, dg5, dbe5, drf));
    // ---- relu5 + fc1 dInput (one slot) and fc1 dW
    E2E_OP("fc1.dIn.in", 1, fc1_dIn_in(drf, f1));
    E2E_OP("relu5.bwd+fc1.dIn", 1, fc1_dIn_run());
    dz = fc1_dIn_dz(); dp2 = fc1_dIn_out();
#ifdef E2E_DEBUG_FC1
    { int bad = 0; for (int q = 0; q < B * 512; q++) { float e = f1[q] > 0.0f ? drf[q] : 0.0f; if (e != dz[q]) bad++; }
      printf("DBG dz mismatches %d / %d\n", bad, B * 512);
      double mx = 0; for (int i = 0; i < 64; i++) { double a = 0; for (int j = 0; j < 512; j++) a += (double)dz[j] * fw1[i * 512 + j];
          double d = a - dp2[i]; if (d < 0) d = -d; if (d > mx) mx = d; printf("DBG dx[0][%d] got %.6f want %.6f\n", i, (double)dp2[i], a); }
      printf("DBG max abs diff dX row0 first 64 = %.8f\n", mx); }
#endif
    E2E_OP("fc1.dW.in", 1, fc1_dW_in(p2, dz));
    E2E_OP("fc1.dW", 1, fc1_dW_run());
    dfw1 = fc1_dW_out();
    E2E_OP("fc1.db", 1, dbias_nc(dz, dfb1, 512));
    // ---- block 2
    E2E_OP("drop2.bwd", 1, e2e_mul(dp2, m2, S4));
    E2E_OP("pool2.bwd", 1, pool2_bwd_run(dp2, i2, dn4));
    E2E_OP("bn4.bwd", 1, bn3bn4_bwd_run(dn4, xn4, g4, vr4, dg4, dbe4, dr4));
    float *dc4p = conv2_2_dW_DYBUF(dc4);
    E2E_OP("relu4.bwd", 1, e2e_relu_b(c4, dr4, dc4p, S3));
    E2E_OP("conv2_2.dIn", 1, dn3p = conv2_2_dIn_CALL(dc4p, cw4, dn3));
    E2E_OP("conv2_2.dW", 1, dw_c4 = conv2_2_dW_CALL(n3, dc4p));
    E2E_OP("conv2_2.db", 1, dbias_nchw(dc4p, dcb4, 64, 256));
    E2E_OP("bn3.bwd", 1, bn3bn4_bwd_run(dn3p, xn3, g3, vr3, dg3, dbe3, dr3));
    float *dc3p = conv2_1_dW_DYBUF(dc3);
    E2E_OP("relu3.bwd", 1, e2e_relu_b(c3, dr3, dc3p, S3));
    E2E_OP("conv2_1.dIn", 1, dp1p = conv2_1_dIn_CALL(dc3p, cw3, dp1));
    E2E_OP("conv2_1.dW", 1, dw_c3 = conv2_1_dW_CALL(p1, dc3p));
    E2E_OP("conv2_1.db", 1, dbias_nchw(dc3p, dcb3, 64, 256));
    // ---- block 1
    E2E_OP("drop1.bwd", 1, e2e_mul(dp1p, m1, S2));
    E2E_OP("pool1.bwd", 1, pool1_bwd_run(dp1p, i1, dn2));
    E2E_OP("bn2.bwd", 1, bn1bn2_bwd_run(dn2, xn2, g2, vr2, dg2, dbe2, dr2));
    gb = conv1_2_dW_DYBUF(dc2);                  // NCHW dW kernels read dO from their own array G: the producer writes there
    E2E_OP("relu2.bwd", 1, e2e_relu_b(c2, dr2, gb, S1));
    E2E_OP("conv1_2.dIn", 1, dn1p = conv1_2_dIn_CALL(gb, cw2, dn1));
    E2E_OP("conv1_2.dW", 1, dw_c2 = conv1_2_dW_CALL(n1, gb));
    E2E_OP("conv1_2.db", 1, dbias_nchw(gb, dcb2, 32, 1024));
    E2E_OP("bn1.bwd", 1, bn1bn2_bwd_run(dn1p, xn1, g1, vr1, dg1, dbe1, dr1));
    gb = conv1_1_dW_DYBUF(dc1);
    E2E_OP("relu1.bwd", 1, e2e_relu_b(c1, dr1, gb, S1));
    E2E_OP("conv1_1.dW", 1, dw_c1 = conv1_1_dW_CALL(x0, gb));
    E2E_OP("conv1_1.db", 1, dbias_nchw(gb, dcb1, 32, 1024));
    e2e_report();
    printf("E2E_LOSS %.7f (ref %.7f)\n", (double)loss, (double)ref_bin[0]);

    // ---- comparison with the host reference (rel L2 per tensor; PASS <= 1e-3, WARN <= 1e-2)
    {
        const float *r = ref_bin;
        verdict("logits", rel_l2(f2, r + 1, B * 100)); r += 1 + B * 100;
        verdict("conv1.dW", rel_l2(dw_c1, r, 864)); r += 864;   verdict("conv1.db", rel_l2(dcb1, r, 32)); r += 32;
        verdict("conv2.dW", rel_l2(dw_c2, r, 9216)); r += 9216; verdict("conv2.db", rel_l2(dcb2, r, 32)); r += 32;
        verdict("conv3.dW", rel_l2(dw_c3, r, 18432)); r += 18432; verdict("conv3.db", rel_l2(dcb3, r, 64)); r += 64;
        verdict("conv4.dW", rel_l2(dw_c4, r, 36864)); r += 36864; verdict("conv4.db", rel_l2(dcb4, r, 64)); r += 64;
        verdict("bn1.dg", rel_l2(dg1, r, 32)); r += 32;  verdict("bn1.dbeta", rel_l2(dbe1, r, 32)); r += 32;
        verdict("bn2.dg", rel_l2(dg2, r, 32)); r += 32;  verdict("bn2.dbeta", rel_l2(dbe2, r, 32)); r += 32;
        verdict("bn3.dg", rel_l2(dg3, r, 64)); r += 64;  verdict("bn3.dbeta", rel_l2(dbe3, r, 64)); r += 64;
        verdict("bn4.dg", rel_l2(dg4, r, 64)); r += 64;  verdict("bn4.dbeta", rel_l2(dbe4, r, 64)); r += 64;
        verdict("bn5.dg", rel_l2(dg5, r, 512)); r += 512; verdict("bn5.dbeta", rel_l2(dbe5, r, 512)); r += 512;
        verdict("fc1.dW", rel_l2(dfw1, r, 4096 * 512)); r += 4096 * 512; verdict("fc1.db", rel_l2(dfb1, r, 512)); r += 512;
        verdict("fc2.dW", rel_l2(dfw2, r, 512 * 100)); r += 512 * 100;   verdict("fc2.db", rel_l2(dfb2, r, 100));
    }
    CHK("d_bn5", 22, dnf, B * 512); CHK("d_relu5", 23, drf, B * 512); CHK("d_fc1", 24, dz, B * 512); CHK("d_pool2", 25, dp2, S4);
    CHK("d_bn4", 26, dn4, S3); CHK("d_relu4", 27, dr4, S3); CHK("d_conv4", 28, dc4p, S3); CHK("d_bn3", 29, dn3p, S3);
    CHK("d_relu3", 30, dr3, S3); CHK("d_conv3", 31, dc3p, S3); CHK("d_pool1", 32, dp1p, S2); CHK("d_bn2", 33, dn2, S1);
    CHK("d_relu2", 34, dr2, S1); CHK("d_conv2", 35, conv1_2_dW_DYBUF(dc2), S1); CHK("d_bn1", 36, dn1p, S1);
    CHK("d_relu1", 37, dr1, S1); CHK("d_conv1", 38, conv1_1_dW_DYBUF(dc1), S1);
    printf("E2E_RESULT %s (%d tensors FAIL)\n", nfail ? "FAIL" : "PASS", nfail);
