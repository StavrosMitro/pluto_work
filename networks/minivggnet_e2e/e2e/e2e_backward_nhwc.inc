    // ================= backward (order of backward_alexnet; conv1_1 dInput omitted, decision A1) =================
    float *dfw2, *dfw1, *dw_c1, *dw_c2, *dw_c3, *dw_c4, *dz, *dp2, *dn3p, *dp1p, *dn1p, *gb;
    // ---- fc2
    E2E_OP("fc2.dW.in", 1, fc2_dW_in(nf, dl));
    E2E_OP("fc2.dW", 1, fc2_dW_run());
    dfw2 = fc2_dW_out();
    E2E_OP("fc2.db", 1, dbias_nc(dl, dfb2, 100));
    E2E_OP("fc2.dIn(standin)", 1, e2e_fc_dinput_standin(dl, fw2, dnf, B, 512, 100));
    E2E_OP("drop_fc.bwd", 1, e2e_mul(dnf, mf, B * 512));
    bn5_bwd_CALL("bn5.bwd", dnf, xnf, g5, vr5, dg5, dbe5, drf);
    // ---- relu5 + fc1 dInput (one slot) and fc1 dW
    E2E_OP("fc1.dIn.in", 1, fc1_dIn_in(drf, f1));
    E2E_OP("relu5.bwd+fc1.dIn", 1, fc1_dIn_run());
    dz = fc1_dIn_dz(); dp2 = fc1_dIn_out();
    E2E_OP("fc1.dW.in", 1, fc1_dW_in(p2, dz));
    E2E_OP("fc1.dW", 1, fc1_dW_run());
    dfw1 = fc1_dW_out();
    E2E_OP("fc1.db", 1, dbias_nc(dz, dfb1, 512));
    // ---- block 2 (NHWC)
    E2E_OP("drop2.bwd", 1, e2e_mul(dp2, m2, S4));
    E2E_OP("pool2.bwd", 1, pool2_bwd_run(dp2, i2, dn4));
    bn3bn4_bwd_CALL("bn4.bwd", dn4, xn4, g4, vr4, dg4, dbe4, dr4);
    float *dc4p = conv2_2_dW_DYBUF(dc4);
    E2E_OP("relu4.bwd", 1, e2e_relu_b(c4, dr4, dc4p, S3));
    E2E_OP("conv2_2.dIn", 1, dn3p = conv2_2_dIn_CALL(dc4p, cw4, dn3));
    E2E_OP("conv2_2.dW", 1, dw_c4 = conv2_2_dW_CALL(n3, dc4p));
    E2E_OP("conv2_2.db", 1, dbias(dc4p, dcb4, 64, 256, 1));
    bn3bn4_bwd_CALL("bn3.bwd", dn3p, xn3, g3, vr3, dg3, dbe3, dr3);
    float *dc3p = conv2_1_dW_DYBUF(dc3);
    E2E_OP("relu3.bwd", 1, e2e_relu_b(c3, dr3, dc3p, S3));
    E2E_OP("conv2_1.dIn", 1, dp1p = conv2_1_dIn_CALL(dc3p, cw3, dp1));
    E2E_OP("conv2_1.dW", 1, dw_c3 = conv2_1_dW_CALL(p1, dc3p));
    E2E_OP("conv2_1.db", 1, dbias(dc3p, dcb3, 64, 256, 1));
    // ---- block 1 (NHWC, or NCHW in the MIX version: the pool1 backward then changes NHWC -> NCHW)
    E2E_OP("drop1.bwd", 1, e2e_mul(dp1p, m1, S2));
    E2E_OP("pool1.bwd", 1, pool1_bwd_run(dp1p, i1, dn2));
    bn1bn2_bwd_CALL("bn2.bwd", dn2, xn2, g2, vr2, dg2, dbe2, dr2);
    gb = conv1_2_dW_DYBUF(dc2);
    E2E_OP("relu2.bwd", 1, e2e_relu_b(c2, dr2, gb, S1));
    E2E_OP("conv1_2.dIn", 1, dn1p = conv1_2_dIn_CALL(gb, cw2, dn1));
    E2E_OP("conv1_2.dW", 1, dw_c2 = conv1_2_dW_CALL(n1, gb));
    E2E_OP("conv1_2.db", 1, dbias(gb, dcb2, 32, 1024, B1NHWC));
    bn1bn2_bwd_CALL("bn1.bwd", dn1p, xn1, g1, vr1, dg1, dbe1, dr1);
    gb = conv1_1_dW_DYBUF(dc1);
    E2E_OP("relu1.bwd", 1, e2e_relu_b(c1, dr1, gb, S1));
    E2E_OP("conv1_1.dW", 1, dw_c1 = conv1_1_dW_CALL(x0, gb));
    E2E_OP("conv1_1.db", 1, dbias(gb, dcb1, 32, 1024, B1NHWC));
    e2e_report();
    printf("E2E_LOSS %.7f (ref %.7f)\n", (double)loss, (double)ref_bin[0]);

    // ---- comparison with the host reference (rel L2 per tensor, after mapping to the canonical layouts)
    {
        const float *r = ref_bin;
        verdict("logits", rel_l2(f2, r + 1, B * 100)); r += 1 + B * 100;
        verdict("conv1.dW", rel_l2_conv(dw_c1, r, 3, 32, B1NHWC)); r += 864;   verdict("conv1.db", rel_l2(dcb1, r, 32)); r += 32;
        verdict("conv2.dW", rel_l2_conv(dw_c2, r, 32, 32, B1NHWC)); r += 9216; verdict("conv2.db", rel_l2(dcb2, r, 32)); r += 32;
        verdict("conv3.dW", rel_l2_conv(dw_c3, r, 32, 64, 1)); r += 18432; verdict("conv3.db", rel_l2(dcb3, r, 64)); r += 64;
        verdict("conv4.dW", rel_l2_conv(dw_c4, r, 64, 64, 1)); r += 36864; verdict("conv4.db", rel_l2(dcb4, r, 64)); r += 64;
        verdict("bn1.dg", rel_l2(dg1, r, 32)); r += 32;  verdict("bn1.dbeta", rel_l2(dbe1, r, 32)); r += 32;
        verdict("bn2.dg", rel_l2(dg2, r, 32)); r += 32;  verdict("bn2.dbeta", rel_l2(dbe2, r, 32)); r += 32;
        verdict("bn3.dg", rel_l2(dg3, r, 64)); r += 64;  verdict("bn3.dbeta", rel_l2(dbe3, r, 64)); r += 64;
        verdict("bn4.dg", rel_l2(dg4, r, 64)); r += 64;  verdict("bn4.dbeta", rel_l2(dbe4, r, 64)); r += 64;
        verdict("bn5.dg", rel_l2(dg5, r, 512)); r += 512; verdict("bn5.dbeta", rel_l2(dbe5, r, 512)); r += 512;
        verdict("fc1.dW", rel_l2_fc1(dfw1, r)); r += 4096 * 512; verdict("fc1.db", rel_l2(dfb1, r, 512)); r += 512;
        verdict("fc2.dW", rel_l2(dfw2, r, 512 * 100)); r += 512 * 100;   verdict("fc2.db", rel_l2(dfb2, r, 100));
    }
    CHK("d_bn5", 22, dnf, B * 512, 512, 1, 0); CHK("d_relu5", 23, drf, B * 512, 512, 1, 0); CHK("d_fc1", 24, dz, B * 512, 512, 1, 0);
    CHK("d_pool2", 25, dp2, S4, 64, 64, 1);
    CHK("d_bn4", 26, dn4, S3, 64, 256, 1); CHK("d_relu4", 27, dr4, S3, 64, 256, 1); CHK("d_conv4", 28, dc4p, S3, 64, 256, 1);
    CHK("d_bn3", 29, dn3p, S3, 64, 256, 1); CHK("d_relu3", 30, dr3, S3, 64, 256, 1); CHK("d_conv3", 31, dc3p, S3, 64, 256, 1);
    CHK("d_pool1", 32, dp1p, S2, 32, 256, 1); CHK("d_bn2", 33, dn2, S1, 32, 1024, B1NHWC); CHK("d_relu2", 34, dr2, S1, 32, 1024, B1NHWC);
    CHK("d_conv2", 35, conv1_2_dW_DYBUF(dc2), S1, 32, 1024, B1NHWC); CHK("d_bn1", 36, dn1p, S1, 32, 1024, B1NHWC);
    CHK("d_relu1", 37, dr1, S1, 32, 1024, B1NHWC); CHK("d_conv1", 38, conv1_1_dW_DYBUF(dc1), S1, 32, 1024, B1NHWC);
    printf("E2E_RESULT %s (%d tensors FAIL)\n", nfail ? "FAIL" : "PASS", nfail);
