	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"rvv.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -848
	sd	ra, 840(sp)                     # 8-byte Folded Spill
	sd	s0, 832(sp)                     # 8-byte Folded Spill
	sd	s1, 824(sp)                     # 8-byte Folded Spill
	sd	s2, 816(sp)                     # 8-byte Folded Spill
	sd	s3, 808(sp)                     # 8-byte Folded Spill
	sd	s4, 800(sp)                     # 8-byte Folded Spill
	sd	s5, 792(sp)                     # 8-byte Folded Spill
	sd	s6, 784(sp)                     # 8-byte Folded Spill
	sd	s7, 776(sp)                     # 8-byte Folded Spill
	sd	s8, 768(sp)                     # 8-byte Folded Spill
	sd	s9, 760(sp)                     # 8-byte Folded Spill
	sd	s10, 752(sp)                    # 8-byte Folded Spill
	sd	s11, 744(sp)                    # 8-byte Folded Spill
	li	s8, 0
	sd	zero, 416(sp)                   # 8-byte Folded Spill
	lui	a3, 10
	lui	a0, 1
	li	a2, 16
.Lpcrel_hi0:
	auipc	a4, %pcrel_hi(I)
	lui	t0, 20
	lui	t4, 304
	lui	a5, 314
	lui	a6, 16
	lui	a7, 30
	addiw	s10, a3, 512
	addiw	a0, a0, -1776
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	#APP
	vsetvli	t1, a2, e32, m1, ta, ma
	#NO_APP
	addi	s7, a4, %pcrel_lo(.Lpcrel_hi0)
	addiw	s3, t0, 1316
	addiw	t2, t4, -876
	addiw	t3, a5, -364
	addiw	a5, t0, 1384
	addiw	s1, a3, 872
	addiw	s0, t0, 1312
	addiw	s6, a3, 800
	addiw	s4, t0, 1240
	addiw	s2, a3, 728
	addiw	a4, t4, -736
	addiw	a3, t4, -1024
	addiw	t0, t4, -808
	addiw	t5, t4, -880
	addiw	t6, t4, -952
	addiw	t4, t4, -664
	addiw	s5, a6, -1024
	addiw	a0, a7, 1536
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	addi	a6, s7, 216
	add	a7, s7, a5
	add	s9, s7, s1
	add	s11, s7, s0
	add	s6, s6, s7
	add	s4, s4, s7
	add	s2, s2, s7
	add	a4, a4, s7
	sd	a4, 216(sp)                     # 8-byte Folded Spill
	add	a3, a3, s7
	sd	a3, 208(sp)                     # 8-byte Folded Spill
	add	t0, t0, s7
	sd	t0, 200(sp)                     # 8-byte Folded Spill
	add	t5, t5, s7
	sd	t5, 192(sp)                     # 8-byte Folded Spill
	add	t6, t6, s7
	sd	t6, 184(sp)                     # 8-byte Folded Spill
	add	t4, t4, s7
	sd	t4, 176(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	add	a3, s7, t1
	add	t2, t2, t1
	add	t3, t3, t1
	add	a0, a3, s10
	add	t4, s7, t2
	add	t2, t2, a6
	sd	t2, 160(sp)                     # 8-byte Folded Spill
	addi	t0, a0, 292
	addi	a2, a0, 148
	li	a0, 3
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	li	a0, 5
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	li	a4, 1
	lui	a0, 18
	addiw	a0, a0, -1120
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	addi	a5, s7, 360
	addi	s1, s7, 288
	add	s0, a6, t1
	sd	s3, 280(sp)                     # 8-byte Folded Spill
	add	s3, s3, a3
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	addi	a0, t3, 144
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	addi	a1, s3, 72
	sd	t4, 168(sp)                     # 8-byte Folded Spill
	addi	a0, t4, 144
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	li	a0, 5
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	sd	s10, 728(sp)                    # 8-byte Folded Spill
	sd	s7, 648(sp)                     # 8-byte Folded Spill
	sd	s5, 400(sp)                     # 8-byte Folded Spill
	sd	t1, 440(sp)                     # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #         Child Loop BB0_7 Depth 4
                                        #           Child Loop BB0_8 Depth 5
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_15 Depth 3
                                        #         Child Loop BB0_16 Depth 4
                                        #     Child Loop BB0_20 Depth 2
                                        #       Child Loop BB0_21 Depth 3
                                        #         Child Loop BB0_22 Depth 4
                                        #           Child Loop BB0_23 Depth 5
                                        #         Child Loop BB0_26 Depth 4
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
                                        #       Child Loop BB0_35 Depth 3
                                        #       Child Loop BB0_37 Depth 3
	sd	a4, 16(sp)                      # 8-byte Folded Spill
	li	a0, 0
	ld	a4, 0(sp)                       # 8-byte Folded Reload
	add	a4, a4, s8
	sd	a4, 240(sp)                     # 8-byte Folded Spill
	ld	a4, 8(sp)                       # 8-byte Folded Reload
	add	a4, a4, s8
	sd	a4, 232(sp)                     # 8-byte Folded Spill
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	sd	a2, 272(sp)                     # 8-byte Folded Spill
	sd	s3, 32(sp)                      # 8-byte Folded Spill
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 144(sp)                     # 8-byte Folded Spill
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 248(sp)                     # 8-byte Folded Spill
	sd	s2, 88(sp)                      # 8-byte Folded Spill
	sd	s2, 392(sp)                     # 8-byte Folded Spill
	sd	s4, 96(sp)                      # 8-byte Folded Spill
	sd	s4, 384(sp)                     # 8-byte Folded Spill
	sd	s1, 48(sp)                      # 8-byte Folded Spill
	sd	s1, 376(sp)                     # 8-byte Folded Spill
	sd	t0, 72(sp)                      # 8-byte Folded Spill
	sd	t0, 368(sp)                     # 8-byte Folded Spill
	sd	s6, 104(sp)                     # 8-byte Folded Spill
	sd	s6, 360(sp)                     # 8-byte Folded Spill
	sd	s11, 112(sp)                    # 8-byte Folded Spill
	sd	s11, 352(sp)                    # 8-byte Folded Spill
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	sd	a5, 344(sp)                     # 8-byte Folded Spill
	sd	s9, 120(sp)                     # 8-byte Folded Spill
	sd	s9, 336(sp)                     # 8-byte Folded Spill
	sd	a1, 24(sp)                      # 8-byte Folded Spill
	sd	a1, 328(sp)                     # 8-byte Folded Spill
	sd	a7, 128(sp)                     # 8-byte Folded Spill
	sd	a7, 320(sp)                     # 8-byte Folded Spill
	sd	a6, 136(sp)                     # 8-byte Folded Spill
	sd	a6, 312(sp)                     # 8-byte Folded Spill
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	sd	s0, 304(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #         Child Loop BB0_7 Depth 4
                                        #           Child Loop BB0_8 Depth 5
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_15 Depth 3
                                        #         Child Loop BB0_16 Depth 4
	li	a1, 0
	mv	s11, a0
	addi	ra, a0, 1
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(W)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi1)
	sd	a0, 656(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 1168
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	addi	a0, s11, 2
	sd	a0, 672(sp)                     # 8-byte Folded Spill
	sd	s11, 640(sp)                    # 8-byte Folded Spill
	sd	ra, 632(sp)                     # 8-byte Folded Spill
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
                                        #         Child Loop BB0_7 Depth 4
                                        #           Child Loop BB0_8 Depth 5
	mv	a2, a1
	slli	a0, a1, 2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(bias)
	addi	a4, a2, 1
	sd	a2, 696(sp)                     # 8-byte Folded Spill
	addi	a2, a2, 2
	addi	a3, a1, %pcrel_lo(.Lpcrel_hi2)
	sd	a4, 688(sp)                     # 8-byte Folded Spill
	slli	a1, a4, 2
	sd	a2, 680(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 2
	add	a0, a0, a3
	sd	a0, 520(sp)                     # 8-byte Folded Spill
	add	a1, a1, a3
	sd	a1, 512(sp)                     # 8-byte Folded Spill
	sd	a3, 424(sp)                     # 8-byte Folded Spill
	add	a2, a2, a3
	sd	a2, 504(sp)                     # 8-byte Folded Spill
	ld	a3, 392(sp)                     # 8-byte Folded Reload
	ld	a4, 384(sp)                     # 8-byte Folded Reload
	ld	s1, 376(sp)                     # 8-byte Folded Reload
	ld	s0, 368(sp)                     # 8-byte Folded Reload
	ld	t2, 360(sp)                     # 8-byte Folded Reload
	ld	s2, 352(sp)                     # 8-byte Folded Reload
	ld	s3, 344(sp)                     # 8-byte Folded Reload
	ld	s6, 336(sp)                     # 8-byte Folded Reload
	ld	s7, 328(sp)                     # 8-byte Folded Reload
	ld	s8, 320(sp)                     # 8-byte Folded Reload
	ld	s9, 312(sp)                     # 8-byte Folded Reload
	ld	a6, 304(sp)                     # 8-byte Folded Reload
	ld	t1, 296(sp)                     # 8-byte Folded Reload
	ld	t5, 408(sp)                     # 8-byte Folded Reload
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	sd	a0, 736(sp)                     # 8-byte Folded Spill
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	s4, 0
	ld	a5, 520(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	ld	a1, 504(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v6, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v7, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v8, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v9, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v10, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v11, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v12, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v13, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v14, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v15, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v16, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v17, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v18, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v19, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v20, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v21, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v22, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v23, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v24, fa5
	#NO_APP
	flw	fa5, 0(a1)
	sd	t5, 544(sp)                     # 8-byte Folded Spill
	sd	t1, 536(sp)                     # 8-byte Folded Spill
	sd	a6, 624(sp)                     # 8-byte Folded Spill
	sd	s9, 616(sp)                     # 8-byte Folded Spill
	sd	s8, 608(sp)                     # 8-byte Folded Spill
	sd	s7, 600(sp)                     # 8-byte Folded Spill
	sd	s6, 592(sp)                     # 8-byte Folded Spill
	sd	s3, 584(sp)                     # 8-byte Folded Spill
	sd	s2, 576(sp)                     # 8-byte Folded Spill
	sd	t2, 568(sp)                     # 8-byte Folded Spill
	sd	s0, 560(sp)                     # 8-byte Folded Spill
	sd	s1, 552(sp)                     # 8-byte Folded Spill
	sd	a4, 496(sp)                     # 8-byte Folded Spill
	sd	a3, 488(sp)                     # 8-byte Folded Spill
	ld	a2, 736(sp)                     # 8-byte Folded Reload
	addi	a0, a2, 1
	sd	a0, 704(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.v.f	v25, fa5
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a2, 2
	sd	a0, 712(sp)                     # 8-byte Folded Spill
	addi	a0, a2, 3
	sd	a0, 720(sp)                     # 8-byte Folded Spill
	addi	a0, a2, 4
	#APP
	vfmv.v.f	v26, fa5
	#NO_APP
	li	a1, 72
	mul	a0, a0, a1
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	s5, 440(sp)                     # 8-byte Folded Reload
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	li	a0, 1296
	mul	s0, s4, a0
	mul	a0, s11, s10
	ld	a1, 736(sp)                     # 8-byte Folded Reload
	li	t3, 72
	mul	a2, a1, t3
	li	a1, 36
	mul	t1, s4, a1
	ld	a1, 696(sp)                     # 8-byte Folded Reload
	li	a7, 1152
	mul	a1, a1, a7
	mul	a3, ra, s10
	ld	a4, 672(sp)                     # 8-byte Folded Reload
	mul	a4, a4, s10
	ld	a5, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	ld	s1, 656(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	add	ra, a0, s0
	add	t4, a1, t1
	add	a1, ra, a2
	#APP
	vle32.v	v27, (a1)
	#NO_APP
	flw	fa5, 0(t4)
	add	a3, a3, a5
	add	s6, a3, s0
	add	a0, s6, a2
	#APP
	vfmacc.vf	v0, fa5, v27
	#NO_APP
	#APP
	vle32.v	v28, (a0)
	#NO_APP
	flw	fa5, 0(t4)
	add	a4, a4, a5
	add	s0, s0, a4
	add	a2, a2, s0
	#APP
	vfmacc.vf	v1, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (a2)
	#NO_APP
	flw	fa5, 0(t4)
	ld	a3, 688(sp)                     # 8-byte Folded Reload
	mul	a3, a3, a7
	add	a3, a3, s1
	add	a6, a3, t1
	#APP
	vfmacc.vf	v2, fa5, v29
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v3, fa5, v27
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v4, fa5, v28
	#NO_APP
	flw	fa5, 0(a6)
	ld	a3, 680(sp)                     # 8-byte Folded Reload
	mul	a3, a3, a7
	add	a3, a3, s1
	add	t1, t1, a3
	#APP
	vfmacc.vf	v5, fa5, v29
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmacc.vf	v6, fa5, v27
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmacc.vf	v7, fa5, v28
	#NO_APP
	flw	fa5, 0(t1)
	ld	a3, 704(sp)                     # 8-byte Folded Reload
	mul	a4, a3, t3
	add	s11, ra, a4
	#APP
	vfmacc.vf	v8, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (s11)
	#NO_APP
	flw	fa5, 0(t4)
	add	t0, s6, a4
	#APP
	vfmacc.vf	v9, fa5, v30
	#NO_APP
	#APP
	vle32.v	v29, (t0)
	#NO_APP
	flw	fa5, 0(t4)
	add	a4, a4, s0
	#APP
	vfmacc.vf	v10, fa5, v29
	#NO_APP
	#APP
	vle32.v	v28, (a4)
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmacc.vf	v11, fa5, v28
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v12, fa5, v30
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v13, fa5, v29
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v14, fa5, v28
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmacc.vf	v15, fa5, v30
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmacc.vf	v16, fa5, v29
	#NO_APP
	flw	fa5, 0(t1)
	ld	a3, 712(sp)                     # 8-byte Folded Reload
	mul	s10, a3, t3
	add	t5, ra, s10
	#APP
	vfmacc.vf	v17, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (t5)
	#NO_APP
	flw	fa5, 0(t4)
	add	a5, s6, s10
	#APP
	vfmacc.vf	v18, fa5, v29
	#NO_APP
	#APP
	vle32.v	v28, (a5)
	#NO_APP
	flw	fa5, 0(t4)
	add	s10, s10, s0
	#APP
	vfmacc.vf	v19, fa5, v28
	#NO_APP
	#APP
	vle32.v	v30, (s10)
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmacc.vf	v20, fa5, v30
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v21, fa5, v29
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v22, fa5, v28
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v23, fa5, v30
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmacc.vf	v24, fa5, v29
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmacc.vf	v25, fa5, v28
	#NO_APP
	flw	fa5, 0(t1)
	add	a3, a1, s5
	#APP
	vfmacc.vf	v26, fa5, v30
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v28, v27, fa5
	#NO_APP
	flw	fa5, 4(t4)
	addi	a1, a0, 4
	#APP
	vfmacc.vf	v0, fa5, v28
	#NO_APP
	#APP
	vle32.v	v30, (a1)
	#NO_APP
	flw	fa5, 4(t4)
	addi	a1, a2, 4
	#APP
	vfmacc.vf	v1, fa5, v30
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	flw	fa5, 4(t4)
	#APP
	vfmacc.vf	v2, fa5, v29
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v3, fa5, v28
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v4, fa5, v30
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v5, fa5, v29
	#NO_APP
	flw	fa5, 4(t1)
	#APP
	vfmacc.vf	v6, fa5, v28
	#NO_APP
	flw	fa5, 4(t1)
	#APP
	vfmacc.vf	v7, fa5, v30
	#NO_APP
	flw	fa5, 4(t1)
	addi	a7, s11, 4
	#APP
	vfmacc.vf	v8, fa5, v29
	#NO_APP
	#APP
	vle32.v	v27, (a7)
	#NO_APP
	flw	fa5, 4(t4)
	addi	s2, t0, 4
	#APP
	vfmacc.vf	v9, fa5, v27
	#NO_APP
	#APP
	vle32.v	v29, (s2)
	#NO_APP
	flw	fa5, 4(t4)
	addi	s9, a4, 4
	#APP
	vfmacc.vf	v10, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (s9)
	#NO_APP
	flw	fa5, 4(t4)
	#APP
	vfmacc.vf	v11, fa5, v30
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v12, fa5, v27
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v13, fa5, v29
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v14, fa5, v30
	#NO_APP
	flw	fa5, 4(t1)
	#APP
	vfmacc.vf	v15, fa5, v27
	#NO_APP
	flw	fa5, 4(t1)
	#APP
	vfmacc.vf	v16, fa5, v29
	#NO_APP
	flw	fa5, 4(t1)
	addi	a1, t5, 4
	#APP
	vfmacc.vf	v17, fa5, v30
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	flw	fa5, 4(t4)
	addi	t2, a5, 4
	#APP
	vfmacc.vf	v18, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (t2)
	#NO_APP
	flw	fa5, 4(t4)
	addi	s7, s10, 4
	#APP
	vfmacc.vf	v19, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (s7)
	#NO_APP
	flw	fa5, 4(t4)
	#APP
	vfmacc.vf	v20, fa5, v27
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v21, fa5, v29
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v22, fa5, v30
	#NO_APP
	flw	fa5, 4(a6)
	#APP
	vfmacc.vf	v23, fa5, v27
	#NO_APP
	flw	fa5, 4(t1)
	#APP
	vfmacc.vf	v24, fa5, v29
	#NO_APP
	flw	fa5, 4(t1)
	#APP
	vfmacc.vf	v25, fa5, v30
	#NO_APP
	flw	fa5, 4(t1)
	#APP
	vfmacc.vf	v26, fa5, v27
	#NO_APP
	flw	fa5, 4(a3)
	#APP
	vfslide1down.vf	v30, v28, fa5
	#NO_APP
	flw	fa5, 8(t4)
	addi	a0, a0, 8
	#APP
	vfmacc.vf	v0, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (a0)
	#NO_APP
	flw	fa5, 8(t4)
	addi	a2, a2, 8
	#APP
	vfmacc.vf	v1, fa5, v27
	#NO_APP
	#APP
	vle32.v	v29, (a2)
	#NO_APP
	flw	fa5, 8(t4)
	#APP
	vfmacc.vf	v2, fa5, v29
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v3, fa5, v30
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v4, fa5, v27
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v5, fa5, v29
	#NO_APP
	flw	fa5, 8(t1)
	#APP
	vfmacc.vf	v6, fa5, v30
	#NO_APP
	flw	fa5, 8(t1)
	#APP
	vfmacc.vf	v7, fa5, v27
	#NO_APP
	flw	fa5, 8(t1)
	addi	a0, s11, 8
	#APP
	vfmacc.vf	v8, fa5, v29
	#NO_APP
	#APP
	vle32.v	v27, (a0)
	#NO_APP
	flw	fa5, 8(t4)
	addi	t6, t0, 8
	#APP
	vfmacc.vf	v9, fa5, v27
	#NO_APP
	#APP
	vle32.v	v28, (t6)
	#NO_APP
	flw	fa5, 8(t4)
	addi	s1, a4, 8
	#APP
	vfmacc.vf	v10, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (s1)
	#NO_APP
	flw	fa5, 8(t4)
	#APP
	vfmacc.vf	v11, fa5, v29
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v12, fa5, v27
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v13, fa5, v28
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v14, fa5, v29
	#NO_APP
	flw	fa5, 8(t1)
	#APP
	vfmacc.vf	v15, fa5, v27
	#NO_APP
	flw	fa5, 8(t1)
	#APP
	vfmacc.vf	v16, fa5, v28
	#NO_APP
	flw	fa5, 8(t1)
	addi	a2, t5, 8
	#APP
	vfmacc.vf	v17, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (a2)
	#NO_APP
	flw	fa5, 8(t4)
	addi	s3, a5, 8
	#APP
	vfmacc.vf	v18, fa5, v30
	#NO_APP
	#APP
	vle32.v	v29, (s3)
	#NO_APP
	flw	fa5, 8(t4)
	addi	s8, s10, 8
	#APP
	vfmacc.vf	v19, fa5, v29
	#NO_APP
	#APP
	vle32.v	v28, (s8)
	#NO_APP
	flw	fa5, 8(t4)
	#APP
	vfmacc.vf	v20, fa5, v28
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v21, fa5, v30
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v22, fa5, v29
	#NO_APP
	flw	fa5, 8(a6)
	#APP
	vfmacc.vf	v23, fa5, v28
	#NO_APP
	flw	fa5, 8(t1)
	#APP
	vfmacc.vf	v24, fa5, v30
	#NO_APP
	flw	fa5, 8(t1)
	#APP
	vfmacc.vf	v25, fa5, v29
	#NO_APP
	flw	fa5, 8(t1)
	#APP
	vfmacc.vf	v26, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (s11)
	#NO_APP
	flw	fa5, 12(t4)
	#APP
	vfmacc.vf	v0, fa5, v29
	#NO_APP
	#APP
	vle32.v	v28, (t0)
	#NO_APP
	flw	fa5, 12(t4)
	#APP
	vfmacc.vf	v1, fa5, v28
	#NO_APP
	#APP
	vle32.v	v30, (a4)
	#NO_APP
	flw	fa5, 12(t4)
	#APP
	vfmacc.vf	v2, fa5, v30
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v3, fa5, v29
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v4, fa5, v28
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v5, fa5, v30
	#NO_APP
	flw	fa5, 12(t1)
	#APP
	vfmacc.vf	v6, fa5, v29
	#NO_APP
	flw	fa5, 12(t1)
	#APP
	vfmacc.vf	v7, fa5, v28
	#NO_APP
	flw	fa5, 12(t1)
	#APP
	vfmacc.vf	v8, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (t5)
	#NO_APP
	flw	fa5, 12(t4)
	#APP
	vfmacc.vf	v9, fa5, v27
	#NO_APP
	#APP
	vle32.v	v30, (a5)
	#NO_APP
	flw	fa5, 12(t4)
	#APP
	vfmacc.vf	v10, fa5, v30
	#NO_APP
	#APP
	vle32.v	v28, (s10)
	#NO_APP
	flw	fa5, 12(t4)
	#APP
	vfmacc.vf	v11, fa5, v28
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v12, fa5, v27
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v13, fa5, v30
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v14, fa5, v28
	#NO_APP
	flw	fa5, 12(t1)
	#APP
	vfmacc.vf	v15, fa5, v27
	#NO_APP
	flw	fa5, 12(t1)
	#APP
	vfmacc.vf	v16, fa5, v30
	#NO_APP
	flw	fa5, 12(t1)
	ld	a3, 720(sp)                     # 8-byte Folded Reload
	mul	a4, a3, t3
	add	s11, ra, a4
	#APP
	vfmacc.vf	v17, fa5, v28
	#NO_APP
	#APP
	vle32.v	v30, (s11)
	#NO_APP
	flw	fa5, 12(t4)
	add	a3, s6, a4
	#APP
	vfmacc.vf	v18, fa5, v30
	#NO_APP
	#APP
	vle32.v	v28, (a3)
	#NO_APP
	flw	fa5, 12(t4)
	add	a4, a4, s0
	#APP
	vfmacc.vf	v19, fa5, v28
	#NO_APP
	#APP
	vle32.v	v27, (a4)
	#NO_APP
	flw	fa5, 12(t4)
	#APP
	vfmacc.vf	v20, fa5, v27
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v21, fa5, v30
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v22, fa5, v28
	#NO_APP
	flw	fa5, 12(a6)
	#APP
	vfmacc.vf	v23, fa5, v27
	#NO_APP
	flw	fa5, 12(t1)
	#APP
	vfmacc.vf	v24, fa5, v30
	#NO_APP
	flw	fa5, 12(t1)
	#APP
	vfmacc.vf	v25, fa5, v28
	#NO_APP
	flw	fa5, 12(t1)
	add	a7, a7, s5
	#APP
	vfmacc.vf	v26, fa5, v27
	#NO_APP
	flw	fa5, -4(a7)
	#APP
	vfslide1down.vf	v28, v29, fa5
	#NO_APP
	flw	fa5, 16(t4)
	#APP
	vfmacc.vf	v0, fa5, v28
	#NO_APP
	#APP
	vle32.v	v27, (s2)
	#NO_APP
	flw	fa5, 16(t4)
	#APP
	vfmacc.vf	v1, fa5, v27
	#NO_APP
	#APP
	vle32.v	v30, (s9)
	#NO_APP
	flw	fa5, 16(t4)
	#APP
	vfmacc.vf	v2, fa5, v30
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v3, fa5, v28
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v4, fa5, v27
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v5, fa5, v30
	#NO_APP
	flw	fa5, 16(t1)
	#APP
	vfmacc.vf	v6, fa5, v28
	#NO_APP
	flw	fa5, 16(t1)
	#APP
	vfmacc.vf	v7, fa5, v27
	#NO_APP
	flw	fa5, 16(t1)
	#APP
	vfmacc.vf	v8, fa5, v30
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	flw	fa5, 16(t4)
	#APP
	vfmacc.vf	v9, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (t2)
	#NO_APP
	flw	fa5, 16(t4)
	#APP
	vfmacc.vf	v10, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (s7)
	#NO_APP
	flw	fa5, 16(t4)
	#APP
	vfmacc.vf	v11, fa5, v27
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v12, fa5, v29
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v13, fa5, v30
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v14, fa5, v27
	#NO_APP
	flw	fa5, 16(t1)
	#APP
	vfmacc.vf	v15, fa5, v29
	#NO_APP
	flw	fa5, 16(t1)
	#APP
	vfmacc.vf	v16, fa5, v30
	#NO_APP
	flw	fa5, 16(t1)
	addi	a7, s11, 4
	#APP
	vfmacc.vf	v17, fa5, v27
	#NO_APP
	#APP
	vle32.v	v30, (a7)
	#NO_APP
	flw	fa5, 16(t4)
	addi	t0, a3, 4
	#APP
	vfmacc.vf	v18, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (t0)
	#NO_APP
	flw	fa5, 16(t4)
	addi	s2, a4, 4
	#APP
	vfmacc.vf	v19, fa5, v27
	#NO_APP
	#APP
	vle32.v	v29, (s2)
	#NO_APP
	flw	fa5, 16(t4)
	#APP
	vfmacc.vf	v20, fa5, v29
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v21, fa5, v30
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v22, fa5, v27
	#NO_APP
	flw	fa5, 16(a6)
	#APP
	vfmacc.vf	v23, fa5, v29
	#NO_APP
	flw	fa5, 16(t1)
	#APP
	vfmacc.vf	v24, fa5, v30
	#NO_APP
	flw	fa5, 16(t1)
	#APP
	vfmacc.vf	v25, fa5, v27
	#NO_APP
	flw	fa5, 16(t1)
	add	a0, a0, s5
	#APP
	vfmacc.vf	v26, fa5, v29
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfslide1down.vf	v27, v28, fa5
	#NO_APP
	flw	fa5, 20(t4)
	#APP
	vfmacc.vf	v0, fa5, v27
	#NO_APP
	#APP
	vle32.v	v29, (t6)
	#NO_APP
	flw	fa5, 20(t4)
	#APP
	vfmacc.vf	v1, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (s1)
	#NO_APP
	flw	fa5, 20(t4)
	#APP
	vfmacc.vf	v2, fa5, v30
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v3, fa5, v27
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v4, fa5, v29
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v5, fa5, v30
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v6, fa5, v27
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v7, fa5, v29
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v8, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (a2)
	#NO_APP
	flw	fa5, 20(t4)
	#APP
	vfmacc.vf	v9, fa5, v27
	#NO_APP
	#APP
	vle32.v	v28, (s3)
	#NO_APP
	flw	fa5, 20(t4)
	#APP
	vfmacc.vf	v10, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (s8)
	#NO_APP
	flw	fa5, 20(t4)
	#APP
	vfmacc.vf	v11, fa5, v29
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v12, fa5, v27
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v13, fa5, v28
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v14, fa5, v29
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v15, fa5, v27
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v16, fa5, v28
	#NO_APP
	flw	fa5, 20(t1)
	addi	t6, s11, 8
	#APP
	vfmacc.vf	v17, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (t6)
	#NO_APP
	flw	fa5, 20(t4)
	addi	s1, a3, 8
	#APP
	vfmacc.vf	v18, fa5, v30
	#NO_APP
	#APP
	vle32.v	v29, (s1)
	#NO_APP
	flw	fa5, 20(t4)
	addi	a0, a4, 8
	#APP
	vfmacc.vf	v19, fa5, v29
	#NO_APP
	#APP
	vle32.v	v28, (a0)
	#NO_APP
	flw	fa5, 20(t4)
	#APP
	vfmacc.vf	v20, fa5, v28
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v21, fa5, v30
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v22, fa5, v29
	#NO_APP
	flw	fa5, 20(a6)
	#APP
	vfmacc.vf	v23, fa5, v28
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v24, fa5, v30
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v25, fa5, v29
	#NO_APP
	flw	fa5, 20(t1)
	#APP
	vfmacc.vf	v26, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (t5)
	#NO_APP
	flw	fa5, 24(t4)
	#APP
	vfmacc.vf	v0, fa5, v29
	#NO_APP
	#APP
	vle32.v	v28, (a5)
	#NO_APP
	flw	fa5, 24(t4)
	#APP
	vfmacc.vf	v1, fa5, v28
	#NO_APP
	#APP
	vle32.v	v30, (s10)
	#NO_APP
	ld	s10, 728(sp)                    # 8-byte Folded Reload
	flw	fa5, 24(t4)
	#APP
	vfmacc.vf	v2, fa5, v30
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v3, fa5, v29
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v4, fa5, v28
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v5, fa5, v30
	#NO_APP
	flw	fa5, 24(t1)
	#APP
	vfmacc.vf	v6, fa5, v29
	#NO_APP
	flw	fa5, 24(t1)
	#APP
	vfmacc.vf	v7, fa5, v28
	#NO_APP
	flw	fa5, 24(t1)
	#APP
	vfmacc.vf	v8, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (s11)
	#NO_APP
	ld	s11, 640(sp)                    # 8-byte Folded Reload
	flw	fa5, 24(t4)
	#APP
	vfmacc.vf	v9, fa5, v27
	#NO_APP
	#APP
	vle32.v	v30, (a3)
	#NO_APP
	flw	fa5, 24(t4)
	#APP
	vfmacc.vf	v10, fa5, v30
	#NO_APP
	#APP
	vle32.v	v28, (a4)
	#NO_APP
	flw	fa5, 24(t4)
	#APP
	vfmacc.vf	v11, fa5, v28
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v12, fa5, v27
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v13, fa5, v30
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v14, fa5, v28
	#NO_APP
	flw	fa5, 24(t1)
	#APP
	vfmacc.vf	v15, fa5, v27
	#NO_APP
	flw	fa5, 24(t1)
	#APP
	vfmacc.vf	v16, fa5, v30
	#NO_APP
	flw	fa5, 24(t1)
	ld	a3, 664(sp)                     # 8-byte Folded Reload
	add	ra, ra, a3
	#APP
	vfmacc.vf	v17, fa5, v28
	#NO_APP
	#APP
	vle32.v	v30, (ra)
	#NO_APP
	flw	fa5, 24(t4)
	add	s6, s6, a3
	#APP
	vfmacc.vf	v18, fa5, v30
	#NO_APP
	#APP
	vle32.v	v28, (s6)
	#NO_APP
	flw	fa5, 24(t4)
	add	s0, s0, a3
	#APP
	vfmacc.vf	v19, fa5, v28
	#NO_APP
	#APP
	vle32.v	v27, (s0)
	#NO_APP
	flw	fa5, 24(t4)
	#APP
	vfmacc.vf	v20, fa5, v27
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v21, fa5, v30
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v22, fa5, v28
	#NO_APP
	flw	fa5, 24(a6)
	#APP
	vfmacc.vf	v23, fa5, v27
	#NO_APP
	flw	fa5, 24(t1)
	#APP
	vfmacc.vf	v24, fa5, v30
	#NO_APP
	flw	fa5, 24(t1)
	#APP
	vfmacc.vf	v25, fa5, v28
	#NO_APP
	flw	fa5, 24(t1)
	add	a1, a1, s5
	#APP
	vfmacc.vf	v26, fa5, v27
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfslide1down.vf	v28, v29, fa5
	#NO_APP
	flw	fa5, 28(t4)
	#APP
	vfmacc.vf	v0, fa5, v28
	#NO_APP
	#APP
	vle32.v	v27, (t2)
	#NO_APP
	flw	fa5, 28(t4)
	#APP
	vfmacc.vf	v1, fa5, v27
	#NO_APP
	#APP
	vle32.v	v30, (s7)
	#NO_APP
	flw	fa5, 28(t4)
	#APP
	vfmacc.vf	v2, fa5, v30
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v3, fa5, v28
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v4, fa5, v27
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v5, fa5, v30
	#NO_APP
	flw	fa5, 28(t1)
	#APP
	vfmacc.vf	v6, fa5, v28
	#NO_APP
	flw	fa5, 28(t1)
	#APP
	vfmacc.vf	v7, fa5, v27
	#NO_APP
	flw	fa5, 28(t1)
	#APP
	vfmacc.vf	v8, fa5, v30
	#NO_APP
	#APP
	vle32.v	v29, (a7)
	#NO_APP
	flw	fa5, 28(t4)
	#APP
	vfmacc.vf	v9, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (t0)
	#NO_APP
	flw	fa5, 28(t4)
	#APP
	vfmacc.vf	v10, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (s2)
	#NO_APP
	flw	fa5, 28(t4)
	#APP
	vfmacc.vf	v11, fa5, v27
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v12, fa5, v29
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v13, fa5, v30
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v14, fa5, v27
	#NO_APP
	flw	fa5, 28(t1)
	#APP
	vfmacc.vf	v15, fa5, v29
	#NO_APP
	flw	fa5, 28(t1)
	#APP
	vfmacc.vf	v16, fa5, v30
	#NO_APP
	flw	fa5, 28(t1)
	addi	a1, ra, 4
	#APP
	vfmacc.vf	v17, fa5, v27
	#NO_APP
	#APP
	vle32.v	v30, (a1)
	#NO_APP
	flw	fa5, 28(t4)
	addi	a1, s6, 4
	#APP
	vfmacc.vf	v18, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (a1)
	#NO_APP
	flw	fa5, 28(t4)
	addi	a1, s0, 4
	#APP
	vfmacc.vf	v19, fa5, v27
	#NO_APP
	#APP
	vle32.v	v29, (a1)
	#NO_APP
	flw	fa5, 28(t4)
	#APP
	vfmacc.vf	v20, fa5, v29
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v21, fa5, v30
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v22, fa5, v27
	#NO_APP
	flw	fa5, 28(a6)
	#APP
	vfmacc.vf	v23, fa5, v29
	#NO_APP
	flw	fa5, 28(t1)
	#APP
	vfmacc.vf	v24, fa5, v30
	#NO_APP
	flw	fa5, 28(t1)
	#APP
	vfmacc.vf	v25, fa5, v27
	#NO_APP
	flw	fa5, 28(t1)
	add	a2, a2, s5
	#APP
	vfmacc.vf	v26, fa5, v29
	#NO_APP
	flw	fa5, -4(a2)
	#APP
	vfslide1down.vf	v27, v28, fa5
	#NO_APP
	flw	fa5, 32(t4)
	#APP
	vfmacc.vf	v0, fa5, v27
	#NO_APP
	#APP
	vle32.v	v29, (s3)
	#NO_APP
	flw	fa5, 32(t4)
	#APP
	vfmacc.vf	v1, fa5, v29
	#NO_APP
	#APP
	vle32.v	v30, (s8)
	#NO_APP
	flw	fa5, 32(t4)
	#APP
	vfmacc.vf	v2, fa5, v30
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v3, fa5, v27
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v4, fa5, v29
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v5, fa5, v30
	#NO_APP
	flw	fa5, 32(t1)
	#APP
	vfmacc.vf	v6, fa5, v27
	#NO_APP
	flw	fa5, 32(t1)
	#APP
	vfmacc.vf	v7, fa5, v29
	#NO_APP
	flw	fa5, 32(t1)
	#APP
	vfmacc.vf	v8, fa5, v30
	#NO_APP
	#APP
	vle32.v	v27, (t6)
	#NO_APP
	flw	fa5, 32(t4)
	#APP
	vfmacc.vf	v9, fa5, v27
	#NO_APP
	#APP
	vle32.v	v28, (s1)
	#NO_APP
	flw	fa5, 32(t4)
	#APP
	vfmacc.vf	v10, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (a0)
	#NO_APP
	flw	fa5, 32(t4)
	#APP
	vfmacc.vf	v11, fa5, v29
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v12, fa5, v27
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v13, fa5, v28
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v14, fa5, v29
	#NO_APP
	flw	fa5, 32(t1)
	#APP
	vfmacc.vf	v15, fa5, v27
	#NO_APP
	flw	fa5, 32(t1)
	#APP
	vfmacc.vf	v16, fa5, v28
	#NO_APP
	flw	fa5, 32(t1)
	addi	ra, ra, 8
	#APP
	vfmacc.vf	v17, fa5, v29
	#NO_APP
	#APP
	vle32.v	v27, (ra)
	#NO_APP
	ld	ra, 632(sp)                     # 8-byte Folded Reload
	flw	fa5, 32(t4)
	addi	s6, s6, 8
	#APP
	vfmacc.vf	v18, fa5, v27
	#NO_APP
	#APP
	vle32.v	v28, (s6)
	#NO_APP
	flw	fa5, 32(t4)
	addi	s0, s0, 8
	#APP
	vfmacc.vf	v19, fa5, v28
	#NO_APP
	#APP
	vle32.v	v29, (s0)
	#NO_APP
	flw	fa5, 32(t4)
	#APP
	vfmacc.vf	v20, fa5, v29
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v21, fa5, v27
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v22, fa5, v28
	#NO_APP
	flw	fa5, 32(a6)
	#APP
	vfmacc.vf	v23, fa5, v29
	#NO_APP
	flw	fa5, 32(t1)
	#APP
	vfmacc.vf	v24, fa5, v27
	#NO_APP
	flw	fa5, 32(t1)
	#APP
	vfmacc.vf	v25, fa5, v28
	#NO_APP
	flw	fa5, 32(t1)
	addi	s4, s4, 1
	#APP
	vfmacc.vf	v26, fa5, v29
	#NO_APP
	li	a0, 32
	bne	s4, a0, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	slli	a0, s11, 16
.Lpcrel_hi3:
	auipc	a7, %pcrel_hi(O)
	ld	t4, 696(sp)                     # 8-byte Folded Reload
	slli	t4, t4, 10
	ld	t3, 736(sp)                     # 8-byte Folded Reload
	slli	t3, t3, 6
	slli	t6, ra, 16
	ld	a3, 672(sp)                     # 8-byte Folded Reload
	slli	a3, a3, 16
	ld	s4, 688(sp)                     # 8-byte Folded Reload
	slli	s1, s4, 10
	ld	t0, 680(sp)                     # 8-byte Folded Reload
	slli	t0, t0, 10
	ld	s0, 704(sp)                     # 8-byte Folded Reload
	slli	s0, s0, 6
	ld	a4, 712(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 6
	ld	a2, 544(sp)                     # 8-byte Folded Reload
	addi	t5, a2, 3
	ld	t1, 536(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 3
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	addi	a6, a1, 216
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	addi	s9, a1, 216
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	addi	s8, a1, 216
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	addi	s7, a1, 216
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	addi	s6, a1, 216
	ld	a1, 584(sp)                     # 8-byte Folded Reload
	addi	s3, a1, 216
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	addi	s2, a1, 216
	ld	a1, 568(sp)                     # 8-byte Folded Reload
	addi	t2, a1, 216
	addi	a5, a7, %pcrel_lo(.Lpcrel_hi3)
	add	a0, a0, a5
	add	a7, a5, t6
	sd	a5, 712(sp)                     # 8-byte Folded Spill
	add	a3, a3, a5
	add	a1, a0, t4
	add	a5, a7, t4
	add	t4, t4, a3
	add	s5, a0, s1
	add	s4, a7, s1
	add	t6, a3, s1
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	add	a0, a0, t0
	sd	a7, 456(sp)                     # 8-byte Folded Spill
	add	a7, a7, t0
	sd	a3, 448(sp)                     # 8-byte Folded Spill
	add	t0, t0, a3
	add	a3, a1, t3
	#APP
	vse32.v	v0, (a3)
	#NO_APP
	add	a3, a5, t3
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	add	a3, t4, t3
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	a3, s5, t3
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	add	a3, s4, t3
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	add	a3, t6, t3
	#APP
	vse32.v	v5, (a3)
	#NO_APP
	add	a3, a0, t3
	#APP
	vse32.v	v6, (a3)
	#NO_APP
	add	a3, a7, t3
	add	t3, t3, t0
	#APP
	vse32.v	v7, (a3)
	#NO_APP
	add	a3, a1, s0
	#APP
	vse32.v	v8, (t3)
	#NO_APP
	add	s1, a5, s0
	#APP
	vse32.v	v9, (a3)
	#NO_APP
	add	a3, t4, s0
	#APP
	vse32.v	v10, (s1)
	#NO_APP
	add	s1, s5, s0
	#APP
	vse32.v	v11, (a3)
	#NO_APP
	add	a3, s4, s0
	#APP
	vse32.v	v12, (s1)
	#NO_APP
	add	s1, t6, s0
	#APP
	vse32.v	v13, (a3)
	#NO_APP
	add	a3, a0, s0
	#APP
	vse32.v	v14, (s1)
	#NO_APP
	add	s1, a7, s0
	add	s0, s0, t0
	#APP
	vse32.v	v15, (a3)
	#NO_APP
	sd	a1, 704(sp)                     # 8-byte Folded Spill
	add	a3, a1, a4
	#APP
	vse32.v	v16, (s1)
	#NO_APP
	sd	a5, 664(sp)                     # 8-byte Folded Spill
	add	s1, a5, a4
	#APP
	vse32.v	v17, (s0)
	#NO_APP
	sd	t4, 480(sp)                     # 8-byte Folded Spill
	add	s0, t4, a4
	mv	t4, s5
	mv	s5, a0
	#APP
	vse32.v	v18, (a3)
	#NO_APP
	add	a3, t4, a4
	#APP
	vse32.v	v19, (s1)
	#NO_APP
	add	s1, s4, a4
	#APP
	vse32.v	v20, (s0)
	#NO_APP
	add	s0, t6, a4
	#APP
	vse32.v	v21, (a3)
	#NO_APP
	add	a3, a0, a4
	#APP
	vse32.v	v22, (s1)
	#NO_APP
	add	s1, a7, a4
	add	a4, a4, t0
	#APP
	vse32.v	v23, (s0)
	#NO_APP
	#APP
	vse32.v	v24, (a3)
	#NO_APP
	#APP
	vse32.v	v25, (s1)
	#NO_APP
	#APP
	vse32.v	v26, (a4)
	#NO_APP
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	addi	s0, a0, 216
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	addi	s1, a0, 216
	ld	t3, 496(sp)                     # 8-byte Folded Reload
	addi	a4, t3, 216
	ld	a1, 488(sp)                     # 8-byte Folded Reload
	addi	a3, a1, 216
	ld	a0, 720(sp)                     # 8-byte Folded Reload
	sd	a0, 736(sp)                     # 8-byte Folded Spill
	ld	a5, 528(sp)                     # 8-byte Folded Reload
	bgeu	a5, a0, .LBB0_4
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_8 Depth 5
	li	a3, 0
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v6, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v7, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v8, fa5
	#NO_APP
	sd	a2, 544(sp)                     # 8-byte Folded Spill
	addi	t5, a2, 1
	ld	a4, 472(sp)                     # 8-byte Folded Reload
	ld	s0, 624(sp)                     # 8-byte Folded Reload
	mv	a6, a1
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	ld	t1, 608(sp)                     # 8-byte Folded Reload
	ld	t2, 600(sp)                     # 8-byte Folded Reload
	ld	s2, 592(sp)                     # 8-byte Folded Reload
	ld	s3, 584(sp)                     # 8-byte Folded Reload
	ld	s6, 576(sp)                     # 8-byte Folded Reload
	ld	s7, 568(sp)                     # 8-byte Folded Reload
	ld	s8, 560(sp)                     # 8-byte Folded Reload
	ld	s9, 552(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_7 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	add	a0, a1, a3
	#APP
	vle32.v	v9, (a0)
	#NO_APP
	flw	fa5, -1168(a4)
	add	a0, a6, a3
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a0)
	#NO_APP
	flw	fa5, -1168(a4)
	add	a0, t3, a3
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a0)
	#NO_APP
	flw	fa5, -1168(a4)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	flw	fa5, -16(a4)
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	flw	fa5, -16(a4)
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	flw	fa5, -16(a4)
	#APP
	vfmacc.vf	v5, fa5, v11
	#NO_APP
	flw	fa5, 1136(a4)
	#APP
	vfmacc.vf	v6, fa5, v9
	#NO_APP
	flw	fa5, 1136(a4)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 1136(a4)
	add	s1, s0, a3
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -1164(a4)
	add	a5, s8, a3
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	flw	fa5, -76(a5)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, -1164(a4)
	add	a0, t2, a3
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	flw	fa5, -148(a0)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, -1164(a4)
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	flw	fa5, -12(a4)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	flw	fa5, -12(a4)
	#APP
	vfmacc.vf	v4, fa5, v9
	#NO_APP
	flw	fa5, -12(a4)
	#APP
	vfmacc.vf	v5, fa5, v10
	#NO_APP
	flw	fa5, 1140(a4)
	#APP
	vfmacc.vf	v6, fa5, v12
	#NO_APP
	flw	fa5, 1140(a4)
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, 1140(a4)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, 4(s1)
	#APP
	vfslide1down.vf	v11, v12, fa5
	#NO_APP
	flw	fa5, -1160(a4)
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	flw	fa5, -72(a5)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -1160(a4)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	flw	fa5, -144(a0)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, -1160(a4)
	#APP
	vfmacc.vf	v2, fa5, v9
	#NO_APP
	flw	fa5, -8(a4)
	#APP
	vfmacc.vf	v3, fa5, v11
	#NO_APP
	flw	fa5, -8(a4)
	#APP
	vfmacc.vf	v4, fa5, v12
	#NO_APP
	flw	fa5, -8(a4)
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	flw	fa5, 1144(a4)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, 1144(a4)
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	flw	fa5, 1144(a4)
	add	a2, s9, a3
	#APP
	vfmacc.vf	v8, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	flw	fa5, -1156(a4)
	add	a2, s7, a3
	#APP
	vfmacc.vf	v0, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a2)
	#NO_APP
	flw	fa5, -1156(a4)
	add	a2, s6, a3
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	#APP
	vle32.v	v11, (a2)
	#NO_APP
	flw	fa5, -1156(a4)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	flw	fa5, -4(a4)
	#APP
	vfmacc.vf	v3, fa5, v10
	#NO_APP
	flw	fa5, -4(a4)
	#APP
	vfmacc.vf	v4, fa5, v9
	#NO_APP
	flw	fa5, -4(a4)
	#APP
	vfmacc.vf	v5, fa5, v11
	#NO_APP
	flw	fa5, 1148(a4)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	flw	fa5, 1148(a4)
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, 1148(a4)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, 72(s1)
	#APP
	vfslide1down.vf	v12, v10, fa5
	#NO_APP
	flw	fa5, -1152(a4)
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfslide1down.vf	v10, v9, fa5
	#NO_APP
	flw	fa5, -1152(a4)
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	flw	fa5, -76(a0)
	#APP
	vfslide1down.vf	v9, v11, fa5
	#NO_APP
	flw	fa5, -1152(a4)
	#APP
	vfmacc.vf	v2, fa5, v9
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	flw	fa5, 1152(a4)
	#APP
	vfmacc.vf	v6, fa5, v12
	#NO_APP
	flw	fa5, 1152(a4)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 1152(a4)
	#APP
	vfmacc.vf	v8, fa5, v9
	#NO_APP
	flw	fa5, 76(s1)
	#APP
	vfslide1down.vf	v11, v12, fa5
	#NO_APP
	flw	fa5, -1148(a4)
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfslide1down.vf	v12, v10, fa5
	#NO_APP
	flw	fa5, -1148(a4)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	flw	fa5, -72(a0)
	#APP
	vfslide1down.vf	v10, v9, fa5
	#NO_APP
	flw	fa5, -1148(a4)
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	flw	fa5, 4(a4)
	#APP
	vfmacc.vf	v3, fa5, v11
	#NO_APP
	flw	fa5, 4(a4)
	#APP
	vfmacc.vf	v4, fa5, v12
	#NO_APP
	flw	fa5, 4(a4)
	#APP
	vfmacc.vf	v5, fa5, v10
	#NO_APP
	flw	fa5, 1156(a4)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, 1156(a4)
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	flw	fa5, 1156(a4)
	add	a2, s3, a3
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a2)
	#NO_APP
	flw	fa5, -1144(a4)
	add	a2, s2, a3
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	flw	fa5, -1144(a4)
	add	a2, t1, a3
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a2)
	#NO_APP
	flw	fa5, -1144(a4)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	flw	fa5, 8(a4)
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	flw	fa5, 8(a4)
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	flw	fa5, 8(a4)
	#APP
	vfmacc.vf	v5, fa5, v11
	#NO_APP
	flw	fa5, 1160(a4)
	#APP
	vfmacc.vf	v6, fa5, v9
	#NO_APP
	flw	fa5, 1160(a4)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 1160(a4)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, 144(s1)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -1140(a4)
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	flw	fa5, 68(a5)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, -1140(a4)
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, -1140(a4)
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	flw	fa5, 12(a4)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	flw	fa5, 12(a4)
	#APP
	vfmacc.vf	v4, fa5, v9
	#NO_APP
	flw	fa5, 12(a4)
	#APP
	vfmacc.vf	v5, fa5, v10
	#NO_APP
	flw	fa5, 1164(a4)
	#APP
	vfmacc.vf	v6, fa5, v12
	#NO_APP
	flw	fa5, 1164(a4)
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, 1164(a4)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, 148(s1)
	#APP
	vfslide1down.vf	v11, v12, fa5
	#NO_APP
	flw	fa5, -1136(a4)
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	flw	fa5, 72(a5)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -1136(a4)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, -1136(a4)
	#APP
	vfmacc.vf	v2, fa5, v9
	#NO_APP
	flw	fa5, 16(a4)
	#APP
	vfmacc.vf	v3, fa5, v11
	#NO_APP
	flw	fa5, 16(a4)
	#APP
	vfmacc.vf	v4, fa5, v12
	#NO_APP
	flw	fa5, 16(a4)
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	flw	fa5, 1168(a4)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, 1168(a4)
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	flw	fa5, 1168(a4)
	addi	a3, a3, 1296
	#APP
	vfmacc.vf	v8, fa5, v9
	#NO_APP
	addi	a4, a4, 36
	bne	a3, s10, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=4
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 6
	addi	s0, s0, 72
	sd	s0, 624(sp)                     # 8-byte Folded Spill
	addi	a1, a1, 72
	sd	a1, 616(sp)                     # 8-byte Folded Spill
	addi	t1, t1, 72
	sd	t1, 608(sp)                     # 8-byte Folded Spill
	addi	t2, t2, 72
	sd	t2, 600(sp)                     # 8-byte Folded Spill
	addi	s2, s2, 72
	sd	s2, 592(sp)                     # 8-byte Folded Spill
	addi	s3, s3, 72
	sd	s3, 584(sp)                     # 8-byte Folded Spill
	addi	s6, s6, 72
	sd	s6, 576(sp)                     # 8-byte Folded Spill
	addi	s7, s7, 72
	sd	s7, 568(sp)                     # 8-byte Folded Spill
	ld	a2, 704(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	ld	a2, 664(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	ld	a2, 480(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	a2, t4, a0
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	add	a2, s4, a0
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	add	a2, t6, a0
	#APP
	vse32.v	v5, (a2)
	#NO_APP
	add	a2, s5, a0
	#APP
	vse32.v	v6, (a2)
	#NO_APP
	add	a2, a7, a0
	add	a0, a0, t0
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	addi	s8, s8, 72
	sd	s8, 560(sp)                     # 8-byte Folded Spill
	addi	s9, s9, 72
	sd	s9, 552(sp)                     # 8-byte Folded Spill
	addi	t3, t3, 72
	addi	a1, a6, 72
	mv	a2, t5
	ld	a0, 536(sp)                     # 8-byte Folded Reload
	bne	t5, a0, .LBB0_7
# %bb.10:                               #   in Loop: Header=BB0_3 Depth=3
	ld	a2, 696(sp)                     # 8-byte Folded Reload
	addi	a1, a2, 3
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2047
	addi	a0, a0, 1409
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	li	a0, 59
	bgeu	a2, a0, .LBB0_11
	j	.LBB0_3
.LBB0_11:                               #   in Loop: Header=BB0_2 Depth=2
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	ld	a3, 384(sp)                     # 8-byte Folded Reload
	ld	a4, 376(sp)                     # 8-byte Folded Reload
	ld	t0, 368(sp)                     # 8-byte Folded Reload
	ld	a5, 360(sp)                     # 8-byte Folded Reload
	ld	a1, 352(sp)                     # 8-byte Folded Reload
	ld	s8, 344(sp)                     # 8-byte Folded Reload
	ld	t3, 336(sp)                     # 8-byte Folded Reload
	ld	t5, 328(sp)                     # 8-byte Folded Reload
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	sd	a0, 672(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	sd	a0, 632(sp)                     # 8-byte Folded Spill
	ld	t4, 272(sp)                     # 8-byte Folded Reload
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	ld	s3, 256(sp)                     # 8-byte Folded Reload
	ld	s4, 248(sp)                     # 8-byte Folded Reload
	ld	t1, 296(sp)                     # 8-byte Folded Reload
	ld	t2, 408(sp)                     # 8-byte Folded Reload
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	ld	s9, 424(sp)                     # 8-byte Folded Reload
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s6, 0
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	flw	fa5, 252(s9)
	sd	t2, 576(sp)                     # 8-byte Folded Spill
	sd	t1, 680(sp)                     # 8-byte Folded Spill
	ld	s1, 632(sp)                     # 8-byte Folded Reload
	sd	s1, 624(sp)                     # 8-byte Folded Spill
	ld	s1, 664(sp)                     # 8-byte Folded Reload
	sd	s1, 616(sp)                     # 8-byte Folded Spill
	ld	s1, 672(sp)                     # 8-byte Folded Reload
	sd	s1, 608(sp)                     # 8-byte Folded Spill
	sd	t5, 600(sp)                     # 8-byte Folded Spill
	sd	t3, 592(sp)                     # 8-byte Folded Spill
	sd	s8, 584(sp)                     # 8-byte Folded Spill
	sd	a1, 736(sp)                     # 8-byte Folded Spill
	sd	a5, 720(sp)                     # 8-byte Folded Spill
	sd	t0, 704(sp)                     # 8-byte Folded Spill
	sd	a4, 696(sp)                     # 8-byte Folded Spill
	sd	a3, 688(sp)                     # 8-byte Folded Spill
	mv	s11, a2
	addi	a1, a0, 1
	sd	a1, 560(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.v.f	v6, fa5
	#NO_APP
	flw	fa5, 252(s9)
	addi	a1, a0, 2
	sd	a1, 632(sp)                     # 8-byte Folded Spill
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 3
	sd	a0, 568(sp)                     # 8-byte Folded Spill
	ld	s8, 648(sp)                     # 8-byte Folded Reload
	sd	s3, 672(sp)                     # 8-byte Folded Spill
	add	s8, s8, s3
	#APP
	vfmv.v.f	v7, fa5
	#NO_APP
	flw	fa5, 252(s9)
	lui	a0, 10
	addiw	s9, a0, 660
	ld	s2, 280(sp)                     # 8-byte Folded Reload
	add	s2, s2, s8
	add	s9, s9, s8
	#APP
	vfmv.v.f	v8, fa5
	#NO_APP
	ld	a6, 432(sp)                     # 8-byte Folded Reload
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a1, s8, s6
	#APP
	vle32.v	v9, (a1)
	#NO_APP
	flw	fa5, -32(a6)
	add	a4, s9, s6
	addi	a0, a4, -148
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a0)
	#NO_APP
	flw	fa5, -32(a6)
	add	a5, s2, s6
	addi	a0, a5, -292
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a0)
	#NO_APP
	flw	fa5, -32(a6)
	addi	a3, a1, 72
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a3)
	#NO_APP
	flw	fa5, -32(a6)
	addi	s1, a4, -76
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (s1)
	#NO_APP
	flw	fa5, -32(a6)
	addi	t2, a5, -220
	#APP
	vfmacc.vf	v4, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (t2)
	#NO_APP
	flw	fa5, -32(a6)
	addi	a7, a1, 144
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (a7)
	#NO_APP
	flw	fa5, -32(a6)
	addi	t0, a4, -4
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (t0)
	#NO_APP
	flw	fa5, -32(a6)
	addi	t1, a5, -148
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (t1)
	#NO_APP
	flw	fa5, -32(a6)
	add	a0, s4, s6
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -28(a6)
	add	ra, t4, s6
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	flw	fa5, -148(ra)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, -28(a6)
	addi	a2, a5, -288
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	flw	fa5, -28(a6)
	addi	a2, a1, 76
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a2)
	#NO_APP
	flw	fa5, -28(a6)
	addi	a2, a4, -72
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	flw	fa5, -28(a6)
	addi	t3, a5, -216
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (t3)
	#NO_APP
	flw	fa5, -28(a6)
	addi	t5, a1, 148
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (t5)
	#NO_APP
	flw	fa5, -28(a6)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a4)
	#NO_APP
	flw	fa5, -28(a6)
	add	s0, s7, s6
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, -148(s0)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, -28(a6)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, 4(a0)
	#APP
	vfslide1down.vf	v11, v12, fa5
	#NO_APP
	flw	fa5, -24(a6)
	addi	a2, a4, -140
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a2)
	#NO_APP
	flw	fa5, -24(a6)
	addi	a2, a5, -284
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (a2)
	#NO_APP
	flw	fa5, -24(a6)
	addi	a2, a1, 80
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a2)
	#NO_APP
	flw	fa5, -24(a6)
	addi	t6, a4, -68
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (t6)
	#NO_APP
	flw	fa5, -24(a6)
	addi	a2, a5, -212
	#APP
	vfmacc.vf	v4, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a2)
	#NO_APP
	flw	fa5, -24(a6)
	addi	s5, a1, 152
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (s5)
	#NO_APP
	flw	fa5, -24(a6)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -24(a6)
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	flw	fa5, -144(s0)
	#APP
	vfslide1down.vf	v11, v10, fa5
	#NO_APP
	flw	fa5, -24(a6)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a3)
	#NO_APP
	flw	fa5, -20(a6)
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (s1)
	#NO_APP
	flw	fa5, -20(a6)
	#APP
	vfmacc.vf	v1, fa5, v11
	#NO_APP
	#APP
	vle32.v	v10, (t2)
	#NO_APP
	flw	fa5, -20(a6)
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a7)
	#NO_APP
	flw	fa5, -20(a6)
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (t0)
	#NO_APP
	flw	fa5, -20(a6)
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (t1)
	#NO_APP
	flw	fa5, -20(a6)
	addi	s1, a1, 216
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (s1)
	#NO_APP
	flw	fa5, -20(a6)
	addi	s3, a4, 68
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (s3)
	#NO_APP
	flw	fa5, -20(a6)
	addi	s10, a5, -76
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (s10)
	#NO_APP
	flw	fa5, -20(a6)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, 72(a0)
	#APP
	vfslide1down.vf	v9, v12, fa5
	#NO_APP
	flw	fa5, -16(a6)
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	flw	fa5, -76(ra)
	#APP
	vfslide1down.vf	v12, v11, fa5
	#NO_APP
	flw	fa5, -16(a6)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (t3)
	#NO_APP
	flw	fa5, -16(a6)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (t5)
	#NO_APP
	flw	fa5, -16(a6)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (a4)
	#NO_APP
	flw	fa5, -16(a6)
	addi	t2, a5, -144
	#APP
	vfmacc.vf	v4, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (t2)
	#NO_APP
	flw	fa5, -16(a6)
	addi	t5, a1, 220
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (t5)
	#NO_APP
	flw	fa5, -16(a6)
	addi	a3, a4, 72
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a3)
	#NO_APP
	flw	fa5, -16(a6)
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	flw	fa5, -76(s0)
	#APP
	vfslide1down.vf	v11, v10, fa5
	#NO_APP
	flw	fa5, -16(a6)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, 76(a0)
	#APP
	vfslide1down.vf	v10, v9, fa5
	#NO_APP
	flw	fa5, -12(a6)
	#APP
	vfmacc.vf	v0, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (t6)
	#NO_APP
	flw	fa5, -12(a6)
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	flw	fa5, -12(a6)
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (s5)
	#NO_APP
	flw	fa5, -12(a6)
	addi	t3, a4, 4
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (t3)
	#NO_APP
	flw	fa5, -12(a6)
	addi	t6, a5, -140
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (t6)
	#NO_APP
	flw	fa5, -12(a6)
	addi	a2, a1, 224
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a2)
	#NO_APP
	flw	fa5, -12(a6)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	flw	fa5, 72(ra)
	#APP
	vfslide1down.vf	v9, v12, fa5
	#NO_APP
	flw	fa5, -12(a6)
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, -72(s0)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, -12(a6)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a7)
	#NO_APP
	flw	fa5, -8(a6)
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (t0)
	#NO_APP
	flw	fa5, -8(a6)
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (t1)
	#NO_APP
	flw	fa5, -8(a6)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (s1)
	#NO_APP
	flw	fa5, -8(a6)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (s3)
	#NO_APP
	flw	fa5, -8(a6)
	#APP
	vfmacc.vf	v4, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (s10)
	#NO_APP
	ld	s10, 728(sp)                    # 8-byte Folded Reload
	flw	fa5, -8(a6)
	addi	s1, a1, 288
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (s1)
	#NO_APP
	flw	fa5, -8(a6)
	addi	s1, a4, 140
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (s1)
	#NO_APP
	flw	fa5, -8(a6)
	addi	s1, a5, -4
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (s1)
	#NO_APP
	flw	fa5, -8(a6)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, 144(a0)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -4(a6)
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	flw	fa5, -4(ra)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, -4(a6)
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (t2)
	#NO_APP
	flw	fa5, -4(a6)
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (t5)
	#NO_APP
	flw	fa5, -4(a6)
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -4(a6)
	addi	a3, a5, -72
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a3)
	#NO_APP
	flw	fa5, -4(a6)
	addi	a3, a1, 292
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a3)
	#NO_APP
	flw	fa5, -4(a6)
	addi	a3, a4, 144
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (a3)
	#NO_APP
	flw	fa5, -4(a6)
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, -4(a6)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, 148(a0)
	#APP
	vfslide1down.vf	v11, v12, fa5
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (t3)
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (t6)
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a2)
	#NO_APP
	flw	fa5, 0(a6)
	addi	a0, a4, 76
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (a0)
	#NO_APP
	flw	fa5, 0(a6)
	addi	a0, a5, -68
	#APP
	vfmacc.vf	v4, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a0)
	#NO_APP
	flw	fa5, 0(a6)
	addi	a0, a1, 296
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (a0)
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, 144(ra)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmacc.vf	v7, fa5, v12
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, 0(a6)
	addi	s6, s6, 1296
	#APP
	vfmacc.vf	v8, fa5, v9
	#NO_APP
	addi	a6, a6, 36
	bne	s6, s10, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	ld	s1, 464(sp)                     # 8-byte Folded Reload
	add	t3, s1, a0
	ld	a1, 664(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 6
	ld	a2, 456(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a3, 448(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a4, 560(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 6
	ld	a5, 632(sp)                     # 8-byte Folded Reload
	slli	a5, a5, 6
	ld	a6, 576(sp)                     # 8-byte Folded Reload
	addi	t2, a6, 3
	ld	t1, 680(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 3
	addi	s4, s4, 216
	ld	s3, 672(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 216
	addi	s7, s7, 216
	addi	t4, t4, 216
	ld	ra, 624(sp)                     # 8-byte Folded Reload
	addi	a0, ra, 216
	sd	a0, 632(sp)                     # 8-byte Folded Spill
	ld	s5, 616(sp)                     # 8-byte Folded Reload
	addi	a0, s5, 216
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	s0, 608(sp)                     # 8-byte Folded Reload
	addi	a0, s0, 216
	sd	a0, 672(sp)                     # 8-byte Folded Spill
	add	a0, t3, a1
	add	s1, a2, a1
	add	a1, a1, a3
	add	t6, t3, a4
	add	s2, a2, a4
	add	a4, a4, a3
	add	s6, t3, a5
	add	a2, a2, a5
	add	a3, a3, a5
	ld	a5, 600(sp)                     # 8-byte Folded Reload
	addi	t5, a5, 216
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	addi	t3, a0, 216
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	ld	s1, 584(sp)                     # 8-byte Folded Reload
	addi	s8, s1, 216
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	a1, 736(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 216
	#APP
	vse32.v	v3, (t6)
	#NO_APP
	mv	t6, a5
	ld	a5, 720(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 216
	#APP
	vse32.v	v4, (s2)
	#NO_APP
	mv	s2, a0
	#APP
	vse32.v	v5, (a4)
	#NO_APP
	#APP
	vse32.v	v6, (s6)
	#NO_APP
	mv	s6, s1
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	#APP
	vse32.v	v8, (a3)
	#NO_APP
	ld	a0, 704(sp)                     # 8-byte Folded Reload
	addi	t0, a0, 216
	ld	a2, 696(sp)                     # 8-byte Folded Reload
	addi	a4, a2, 216
	ld	a2, 688(sp)                     # 8-byte Folded Reload
	addi	a3, a2, 216
	addi	a2, s11, 216
	ld	a7, 568(sp)                     # 8-byte Folded Reload
	mv	a0, a7
	ld	s1, 528(sp)                     # 8-byte Folded Reload
	ld	s9, 424(sp)                     # 8-byte Folded Reload
	bgeu	s1, a7, .LBB0_12
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_16 Depth 4
	li	a1, 0
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 252(s9)
	ld	a2, 432(sp)                     # 8-byte Folded Reload
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	addi	t3, a6, 1
	ld	a0, 736(sp)                     # 8-byte Folded Reload
	ld	a7, 720(sp)                     # 8-byte Folded Reload
	ld	t0, 704(sp)                     # 8-byte Folded Reload
	ld	t1, 696(sp)                     # 8-byte Folded Reload
	ld	t2, 688(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_15 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a3, s5, a1
	#APP
	vle32.v	v3, (a3)
	#NO_APP
	flw	fa5, -32(a2)
	add	a3, s11, a1
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -32(a2)
	add	a3, t2, a1
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v5, (a3)
	#NO_APP
	flw	fa5, -32(a2)
	add	a3, ra, a1
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v6, v3, fa5
	#NO_APP
	flw	fa5, -28(a2)
	add	a4, t0, a1
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	flw	fa5, -76(a4)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, -28(a2)
	add	a5, t6, a1
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, -148(a5)
	#APP
	vfslide1down.vf	v4, v5, fa5
	#NO_APP
	flw	fa5, -28(a2)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, 4(a3)
	#APP
	vfslide1down.vf	v5, v6, fa5
	#NO_APP
	flw	fa5, -24(a2)
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	flw	fa5, -72(a4)
	#APP
	vfslide1down.vf	v6, v3, fa5
	#NO_APP
	flw	fa5, -24(a2)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, -144(a5)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, -24(a2)
	add	s1, t1, a1
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa5, -20(a2)
	add	s1, a7, a1
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (s1)
	#NO_APP
	flw	fa5, -20(a2)
	add	s1, a0, a1
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	#APP
	vle32.v	v5, (s1)
	#NO_APP
	flw	fa5, -20(a2)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, 72(a3)
	#APP
	vfslide1down.vf	v6, v4, fa5
	#NO_APP
	flw	fa5, -16(a2)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	flw	fa5, -4(a4)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, -16(a2)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	flw	fa5, -76(a5)
	#APP
	vfslide1down.vf	v3, v5, fa5
	#NO_APP
	flw	fa5, -16(a2)
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	flw	fa5, 76(a3)
	#APP
	vfslide1down.vf	v5, v6, fa5
	#NO_APP
	flw	fa5, -12(a2)
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfslide1down.vf	v6, v4, fa5
	#NO_APP
	flw	fa5, -12(a2)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, -72(a5)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, -12(a2)
	add	s1, s6, a1
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (s1)
	#NO_APP
	flw	fa5, -8(a2)
	add	s1, s2, a1
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa5, -8(a2)
	add	s1, s0, a1
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v5, (s1)
	#NO_APP
	flw	fa5, -8(a2)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, 144(a3)
	#APP
	vfslide1down.vf	v6, v3, fa5
	#NO_APP
	flw	fa5, -4(a2)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	flw	fa5, 68(a4)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, -4(a2)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, -4(a5)
	#APP
	vfslide1down.vf	v4, v5, fa5
	#NO_APP
	flw	fa5, -4(a2)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, 148(a3)
	#APP
	vfslide1down.vf	v5, v6, fa5
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	flw	fa5, 72(a4)
	#APP
	vfslide1down.vf	v6, v3, fa5
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, 0(a2)
	addi	a1, a1, 1296
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	addi	a2, a2, 36
	bne	a1, s10, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_15 Depth=3
	slli	a1, a6, 6
	addi	ra, ra, 72
	addi	s5, s5, 72
	addi	s0, s0, 72
	addi	t6, t6, 72
	addi	s2, s2, 72
	addi	s6, s6, 72
	addi	a0, a0, 72
	sd	a0, 736(sp)                     # 8-byte Folded Spill
	addi	a7, a7, 72
	sd	a7, 720(sp)                     # 8-byte Folded Spill
	ld	a2, 464(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	ld	a4, 400(sp)                     # 8-byte Folded Reload
	add	a2, a2, a4
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	ld	a2, 456(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	ld	a3, 448(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	add	a2, a2, a4
	add	a1, a1, a4
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	addi	t0, t0, 72
	sd	t0, 704(sp)                     # 8-byte Folded Spill
	addi	t1, t1, 72
	sd	t1, 696(sp)                     # 8-byte Folded Spill
	addi	t2, t2, 72
	sd	t2, 688(sp)                     # 8-byte Folded Spill
	addi	s11, s11, 72
	mv	a6, t3
	ld	a0, 680(sp)                     # 8-byte Folded Reload
	bne	t3, a0, .LBB0_15
# %bb.18:                               #   in Loop: Header=BB0_2 Depth=2
	ld	a3, 640(sp)                     # 8-byte Folded Reload
	addi	a0, a3, 3
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 304(sp)                     # 8-byte Folded Spill
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 312(sp)                     # 8-byte Folded Spill
	ld	a2, 320(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 320(sp)                     # 8-byte Folded Spill
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	ld	a2, 336(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 336(sp)                     # 8-byte Folded Spill
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 344(sp)                     # 8-byte Folded Spill
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 352(sp)                     # 8-byte Folded Spill
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	ld	a2, 368(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 368(sp)                     # 8-byte Folded Spill
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 376(sp)                     # 8-byte Folded Spill
	ld	a2, 384(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 384(sp)                     # 8-byte Folded Spill
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	ld	a2, 248(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 248(sp)                     # 8-byte Folded Spill
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 256(sp)                     # 8-byte Folded Spill
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 264(sp)                     # 8-byte Folded Spill
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 272(sp)                     # 8-byte Folded Spill
	li	a1, 27
	bgeu	a3, a1, .LBB0_19
	j	.LBB0_2
.LBB0_19:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	li	a0, 30
	sd	a0, 688(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	sd	a0, 640(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	sd	a0, 632(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	sd	a0, 608(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	sd	a0, 600(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	sd	a0, 624(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	sd	a0, 592(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	sd	a0, 584(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	sd	a0, 616(sp)                     # 8-byte Folded Spill
	ld	s4, 656(sp)                     # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #         Child Loop BB0_22 Depth 4
                                        #           Child Loop BB0_23 Depth 5
                                        #         Child Loop BB0_26 Depth 4
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
                                        #       Child Loop BB0_35 Depth 3
                                        #       Child Loop BB0_37 Depth 3
	li	a4, 0
	li	a0, 0
	sd	a1, 568(sp)                     # 8-byte Folded Spill
	mul	a1, a1, s10
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 576(sp)                     # 8-byte Folded Spill
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 560(sp)                     # 8-byte Folded Spill
	addi	a1, s4, 1168
	sd	a1, 736(sp)                     # 8-byte Folded Spill
.LBB0_21:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_22 Depth 4
                                        #           Child Loop BB0_23 Depth 5
                                        #         Child Loop BB0_26 Depth 4
                                        #         Child Loop BB0_28 Depth 4
	li	a3, 0
	mv	a2, a0
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	addi	a0, a1, 1136
	add	a1, a1, s4
	slli	s11, a2, 2
	addi	s4, a2, 1
	sd	a2, 720(sp)                     # 8-byte Folded Spill
	addi	a2, a2, 2
	sd	a4, 680(sp)                     # 8-byte Folded Spill
	mul	a0, a4, a0
	add	s11, s11, s9
	sd	s4, 704(sp)                     # 8-byte Folded Spill
	slli	s4, s4, 2
	sd	a2, 696(sp)                     # 8-byte Folded Spill
	slli	ra, a2, 2
	add	a0, a0, a1
	sd	a0, 672(sp)                     # 8-byte Folded Spill
	add	s4, s4, s9
	add	ra, ra, s9
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	ld	a2, 640(sp)                     # 8-byte Folded Reload
	ld	s7, 632(sp)                     # 8-byte Folded Reload
	ld	t0, 608(sp)                     # 8-byte Folded Reload
	ld	t1, 600(sp)                     # 8-byte Folded Reload
	ld	t4, 624(sp)                     # 8-byte Folded Reload
	ld	t3, 592(sp)                     # 8-byte Folded Reload
	ld	t5, 584(sp)                     # 8-byte Folded Reload
	ld	s1, 616(sp)                     # 8-byte Folded Reload
	ld	s10, 408(sp)                    # 8-byte Folded Reload
	ld	t2, 416(sp)                     # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_23 Depth 5
	li	a4, 0
	flw	fa5, 0(s11)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	flw	fa5, 0(s11)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	flw	fa5, 0(s11)
	#APP
	vfmv.v.f	v6, fa5
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v7, fa5
	#NO_APP
	flw	fa5, 0(ra)
	mv	a6, s10
	mv	a5, s1
	mv	s6, s7
	mv	s8, a2
	mv	s2, a3
	mv	s9, a0
	addi	s5, t2, 1
	addi	s3, t2, 2
	#APP
	vfmv.v.f	v8, fa5
	#NO_APP
	addi	t6, t2, 3
	ld	s0, 736(sp)                     # 8-byte Folded Reload
	ld	a1, 728(sp)                     # 8-byte Folded Reload
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        #         Parent Loop BB0_22 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	add	a0, t5, a4
	#APP
	vle32.v	v9, (a0)
	#NO_APP
	flw	fa5, -1168(s0)
	add	a0, t0, a4
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a0)
	#NO_APP
	flw	fa5, -16(s0)
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	flw	fa5, 1136(s0)
	#APP
	vfmacc.vf	v2, fa5, v9
	#NO_APP
	flw	fa5, -1168(s0)
	add	s1, t1, a4
	#APP
	vfmacc.vf	v3, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (s1)
	#NO_APP
	flw	fa5, -16(s0)
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	flw	fa5, 1136(s0)
	#APP
	vfmacc.vf	v5, fa5, v10
	#NO_APP
	flw	fa5, -1168(s0)
	add	a3, t4, a4
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, -148(a3)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -16(s0)
	#APP
	vfmacc.vf	v7, fa5, v11
	#NO_APP
	flw	fa5, 1136(s0)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, -1164(s0)
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	flw	fa5, -76(a3)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	flw	fa5, 1140(s0)
	#APP
	vfmacc.vf	v2, fa5, v12
	#NO_APP
	flw	fa5, -1164(s0)
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	flw	fa5, -4(a3)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v4, fa5, v9
	#NO_APP
	flw	fa5, 1140(s0)
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	flw	fa5, -1164(s0)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	flw	fa5, -144(a3)
	#APP
	vfslide1down.vf	v11, v12, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 1140(s0)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, -1160(s0)
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	flw	fa5, -72(a3)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, -8(s0)
	#APP
	vfmacc.vf	v1, fa5, v11
	#NO_APP
	flw	fa5, 1144(s0)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	flw	fa5, -1160(s0)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v11, v10, fa5
	#NO_APP
	flw	fa5, -8(s0)
	#APP
	vfmacc.vf	v4, fa5, v12
	#NO_APP
	flw	fa5, 1144(s0)
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	flw	fa5, -1160(s0)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	#APP
	vle32.v	v12, (a0)
	#NO_APP
	flw	fa5, -8(s0)
	#APP
	vfmacc.vf	v7, fa5, v11
	#NO_APP
	flw	fa5, 1144(s0)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, -1156(s0)
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	#APP
	vle32.v	v11, (s1)
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	flw	fa5, 1148(s0)
	#APP
	vfmacc.vf	v2, fa5, v12
	#NO_APP
	flw	fa5, -1156(s0)
	add	a0, t3, a4
	#APP
	vfmacc.vf	v3, fa5, v11
	#NO_APP
	#APP
	vle32.v	v10, (a0)
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v4, fa5, v11
	#NO_APP
	flw	fa5, 1148(s0)
	#APP
	vfmacc.vf	v5, fa5, v11
	#NO_APP
	flw	fa5, -1156(s0)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 1148(s0)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, -1152(s0)
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	flw	fa5, -4(a3)
	#APP
	vfslide1down.vf	v12, v11, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	flw	fa5, 1152(s0)
	#APP
	vfmacc.vf	v2, fa5, v9
	#NO_APP
	flw	fa5, -1152(s0)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	flw	fa5, 68(a3)
	#APP
	vfslide1down.vf	v11, v10, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v4, fa5, v12
	#NO_APP
	flw	fa5, 1152(s0)
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	flw	fa5, -1152(s0)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, -72(a3)
	#APP
	vfslide1down.vf	v10, v9, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v7, fa5, v11
	#NO_APP
	flw	fa5, 1152(s0)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, -1148(s0)
	#APP
	vfmacc.vf	v0, fa5, v10
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v9, v12, fa5
	#NO_APP
	flw	fa5, 4(s0)
	#APP
	vfmacc.vf	v1, fa5, v10
	#NO_APP
	flw	fa5, 1156(s0)
	#APP
	vfmacc.vf	v2, fa5, v10
	#NO_APP
	flw	fa5, -1148(s0)
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	flw	fa5, 72(a3)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, 4(s0)
	#APP
	vfmacc.vf	v4, fa5, v9
	#NO_APP
	flw	fa5, 1156(s0)
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	flw	fa5, -1148(s0)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	#APP
	vle32.v	v9, (s1)
	#NO_APP
	flw	fa5, 4(s0)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 1156(s0)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, -1144(s0)
	#APP
	vfmacc.vf	v0, fa5, v9
	#NO_APP
	#APP
	vle32.v	v10, (a0)
	#NO_APP
	flw	fa5, 8(s0)
	#APP
	vfmacc.vf	v1, fa5, v9
	#NO_APP
	flw	fa5, 1160(s0)
	#APP
	vfmacc.vf	v2, fa5, v9
	#NO_APP
	flw	fa5, -1144(s0)
	add	a0, a5, a4
	#APP
	vfmacc.vf	v3, fa5, v10
	#NO_APP
	#APP
	vle32.v	v11, (a0)
	#NO_APP
	flw	fa5, 8(s0)
	#APP
	vfmacc.vf	v4, fa5, v10
	#NO_APP
	flw	fa5, 1160(s0)
	#APP
	vfmacc.vf	v5, fa5, v10
	#NO_APP
	flw	fa5, -1144(s0)
	#APP
	vfmacc.vf	v6, fa5, v11
	#NO_APP
	flw	fa5, 8(s0)
	#APP
	vfmacc.vf	v7, fa5, v11
	#NO_APP
	flw	fa5, 1160(s0)
	#APP
	vfmacc.vf	v8, fa5, v11
	#NO_APP
	flw	fa5, -1140(s0)
	#APP
	vfmacc.vf	v0, fa5, v12
	#NO_APP
	flw	fa5, 68(a3)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, 12(s0)
	#APP
	vfmacc.vf	v1, fa5, v12
	#NO_APP
	flw	fa5, 1164(s0)
	#APP
	vfmacc.vf	v2, fa5, v12
	#NO_APP
	flw	fa5, -1140(s0)
	#APP
	vfmacc.vf	v3, fa5, v9
	#NO_APP
	flw	fa5, 140(a3)
	#APP
	vfslide1down.vf	v10, v11, fa5
	#NO_APP
	flw	fa5, 12(s0)
	#APP
	vfmacc.vf	v4, fa5, v9
	#NO_APP
	flw	fa5, 1164(s0)
	#APP
	vfmacc.vf	v5, fa5, v9
	#NO_APP
	flw	fa5, -1140(s0)
	#APP
	vfmacc.vf	v6, fa5, v10
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v11, v12, fa5
	#NO_APP
	flw	fa5, 12(s0)
	#APP
	vfmacc.vf	v7, fa5, v10
	#NO_APP
	flw	fa5, 1164(s0)
	#APP
	vfmacc.vf	v8, fa5, v10
	#NO_APP
	flw	fa5, -1136(s0)
	#APP
	vfmacc.vf	v0, fa5, v11
	#NO_APP
	flw	fa5, 72(a3)
	#APP
	vfslide1down.vf	v12, v9, fa5
	#NO_APP
	flw	fa5, 16(s0)
	#APP
	vfmacc.vf	v1, fa5, v11
	#NO_APP
	flw	fa5, 1168(s0)
	#APP
	vfmacc.vf	v2, fa5, v11
	#NO_APP
	flw	fa5, -1136(s0)
	#APP
	vfmacc.vf	v3, fa5, v12
	#NO_APP
	flw	fa5, 144(a3)
	#APP
	vfslide1down.vf	v9, v10, fa5
	#NO_APP
	flw	fa5, 16(s0)
	#APP
	vfmacc.vf	v4, fa5, v12
	#NO_APP
	flw	fa5, 1168(s0)
	#APP
	vfmacc.vf	v5, fa5, v12
	#NO_APP
	flw	fa5, -1136(s0)
	#APP
	vfmacc.vf	v6, fa5, v9
	#NO_APP
	flw	fa5, 16(s0)
	#APP
	vfmacc.vf	v7, fa5, v9
	#NO_APP
	flw	fa5, 1168(s0)
	addi	a4, a4, 1296
	#APP
	vfmacc.vf	v8, fa5, v9
	#NO_APP
	addi	s0, s0, 36
	bne	a4, a1, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=4
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 16
	ld	a2, 720(sp)                     # 8-byte Folded Reload
	slli	a2, a2, 10
	slli	t2, t2, 6
	ld	s0, 704(sp)                     # 8-byte Folded Reload
	slli	s0, s0, 10
	ld	a4, 696(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 10
	slli	a3, s5, 6
	slli	a1, s3, 6
	addi	s10, a6, 3
	addi	s1, a5, 216
	addi	t5, t5, 216
	addi	t3, t3, 216
	addi	t4, t4, 216
	addi	t1, t1, 216
	addi	t0, t0, 216
	ld	a7, 712(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	add	s3, a7, a2
	add	s0, s0, a7
	add	s5, a7, a4
	add	a0, s3, t2
	add	a2, s0, t2
	add	t2, t2, s5
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	add	a0, s3, a3
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	add	a2, s0, a3
	add	a3, a3, s5
	#APP
	vse32.v	v2, (t2)
	#NO_APP
	add	a4, s3, a1
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, s0, a1
	add	a1, a1, s5
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	#APP
	vse32.v	v5, (a3)
	#NO_APP
	#APP
	vse32.v	v6, (a4)
	#NO_APP
	#APP
	vse32.v	v7, (a0)
	#NO_APP
	#APP
	vse32.v	v8, (a1)
	#NO_APP
	addi	s7, s6, 216
	addi	a2, s8, 216
	addi	a3, s2, 1
	addi	a0, s9, 216
	mv	t2, t6
	ld	a1, 528(sp)                     # 8-byte Folded Reload
	bgeu	a1, t6, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_21 Depth=3
	flw	fa5, 0(s11)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 0(ra)
	addi	a1, a6, 1
	li	a0, 216
	mul	a0, s2, a0
	ld	a2, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	ld	s7, 648(sp)                     # 8-byte Folded Reload
	add	a3, s7, a0
	ld	s1, 736(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a0, s6, -144
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	flw	fa5, -1168(s1)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, -76(s8)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, -16(s1)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1136(s1)
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	flw	fa5, -1164(s1)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	flw	fa5, -72(s8)
	#APP
	vfslide1down.vf	v5, v4, fa5
	#NO_APP
	flw	fa5, -12(s1)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	flw	fa5, 1140(s1)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -1160(s1)
	addi	a0, s6, -72
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a0)
	#NO_APP
	flw	fa5, -8(s1)
	#APP
	vfmacc.vf	v1, fa5, v5
	#NO_APP
	flw	fa5, 1144(s1)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, -1156(s1)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	flw	fa5, -4(s8)
	#APP
	vfslide1down.vf	v3, v6, fa5
	#NO_APP
	flw	fa5, -4(s1)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, 1148(s1)
	#APP
	vfmacc.vf	v2, fa5, v6
	#NO_APP
	flw	fa5, -1152(s1)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, 0(s8)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1152(s1)
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	flw	fa5, -1148(s1)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (s6)
	#NO_APP
	flw	fa5, 4(s1)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	flw	fa5, 1156(s1)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -1144(s1)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, 68(s8)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, 8(s1)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1160(s1)
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	flw	fa5, -1140(s1)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	flw	fa5, 72(s8)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, 12(s1)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	flw	fa5, 1164(s1)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -1136(s1)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, 16(s1)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1168(s1)
	addi	s6, s6, 1296
	addi	s8, s8, 1296
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	addi	s1, s1, 36
	bne	s8, a3, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_21 Depth=3
	slli	a6, a6, 6
	add	a0, s3, a6
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	add	a0, s0, a6
	add	a6, a6, s5
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vse32.v	v2, (a6)
	#NO_APP
	flw	fa5, 0(s11)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	ld	a0, 736(sp)                     # 8-byte Folded Reload
	ld	s10, 728(sp)                    # 8-byte Folded Reload
	ld	a4, 680(sp)                     # 8-byte Folded Reload
	ld	a3, 672(sp)                     # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        #       Parent Loop BB0_21 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	flw	fa5, -1168(a0)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, -76(s9)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, -16(a0)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1136(a0)
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	flw	fa5, -1164(a0)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	flw	fa5, -72(s9)
	#APP
	vfslide1down.vf	v5, v4, fa5
	#NO_APP
	flw	fa5, -12(a0)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	flw	fa5, 1140(a0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -1160(a0)
	addi	a2, a5, 72
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a2)
	#NO_APP
	flw	fa5, -8(a0)
	#APP
	vfmacc.vf	v1, fa5, v5
	#NO_APP
	flw	fa5, 1144(a0)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, -1156(a0)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	flw	fa5, -4(s9)
	#APP
	vfslide1down.vf	v3, v6, fa5
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, 1148(a0)
	#APP
	vfmacc.vf	v2, fa5, v6
	#NO_APP
	flw	fa5, -1152(a0)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, 0(s9)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1152(a0)
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	flw	fa5, -1148(a0)
	addi	a2, a5, 144
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a2)
	#NO_APP
	flw	fa5, 4(a0)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	flw	fa5, 1156(a0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -1144(a0)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, 68(s9)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, 8(a0)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1160(a0)
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	flw	fa5, -1140(a0)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	flw	fa5, 72(s9)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, 12(a0)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	flw	fa5, 1164(a0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -1136(a0)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, 16(a0)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 1168(a0)
	addi	a5, a5, 1296
	addi	a0, a0, 36
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	addi	s9, s9, 1296
	bne	a0, a3, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_21 Depth=3
	slli	a1, a1, 6
	add	s3, s3, a1
	add	s0, s0, a1
	add	a1, a1, s5
	#APP
	vse32.v	v0, (s3)
	#NO_APP
	#APP
	vse32.v	v1, (s0)
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	a2, 720(sp)                     # 8-byte Folded Reload
	addi	a0, a2, 3
	ld	a1, 736(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2047
	addi	a1, a1, 1409
	sd	a1, 736(sp)                     # 8-byte Folded Spill
	addi	a4, a4, 1
	li	a1, 59
	ld	s4, 656(sp)                     # 8-byte Folded Reload
	ld	s9, 424(sp)                     # 8-byte Folded Reload
	bltu	a2, a1, .LBB0_21
# %bb.30:                               #   in Loop: Header=BB0_20 Depth=2
	li	t3, 0
	ld	a3, 664(sp)                     # 8-byte Folded Reload
	ld	a5, 640(sp)                     # 8-byte Folded Reload
	ld	s1, 632(sp)                     # 8-byte Folded Reload
	ld	t4, 624(sp)                     # 8-byte Folded Reload
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	ld	a2, 408(sp)                     # 8-byte Folded Reload
	ld	t6, 416(sp)                     # 8-byte Folded Reload
	ld	s5, 400(sp)                     # 8-byte Folded Reload
	ld	s6, 560(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_32 Depth 4
	flw	fa5, 252(s9)
	mv	a6, a2
	mv	t5, a0
	mv	s2, s1
	mv	a4, a5
	mv	a1, a3
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	flw	fa5, 252(s9)
	li	a0, 216
	mul	s3, t3, a0
	addi	t1, t6, 1
	addi	t0, t6, 2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, 252(s9)
	ld	s0, 432(sp)                     # 8-byte Folded Reload
	add	s0, s0, s4
	add	s1, s6, s3
	add	s1, s1, s7
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	addi	t2, t6, 3
	mv	a3, t4
	mv	a0, t5
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a0, -288
	#APP
	vle32.v	v3, (a2)
	#NO_APP
	flw	fa5, -32(s0)
	addi	a5, a0, -216
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a5)
	#NO_APP
	flw	fa5, -32(s0)
	addi	a2, a0, -144
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v5, (a2)
	#NO_APP
	flw	fa5, -32(s0)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, -148(a3)
	#APP
	vfslide1down.vf	v6, v3, fa5
	#NO_APP
	flw	fa5, -28(s0)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	flw	fa5, -76(a3)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, -28(s0)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, -4(a3)
	#APP
	vfslide1down.vf	v4, v5, fa5
	#NO_APP
	flw	fa5, -28(s0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -144(a3)
	#APP
	vfslide1down.vf	v5, v6, fa5
	#NO_APP
	flw	fa5, -24(s0)
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	flw	fa5, -72(a3)
	#APP
	vfslide1down.vf	v6, v3, fa5
	#NO_APP
	flw	fa5, -24(s0)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v5, v4, fa5
	#NO_APP
	flw	fa5, -24(s0)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	#APP
	vle32.v	v6, (a5)
	#NO_APP
	flw	fa5, -20(s0)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	#APP
	vle32.v	v5, (a2)
	#NO_APP
	flw	fa5, -20(s0)
	addi	a5, a0, -72
	#APP
	vfmacc.vf	v1, fa5, v5
	#NO_APP
	#APP
	vle32.v	v4, (a5)
	#NO_APP
	flw	fa5, -20(s0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, -16(s0)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	flw	fa5, -4(a3)
	#APP
	vfslide1down.vf	v6, v5, fa5
	#NO_APP
	flw	fa5, -16(s0)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, 68(a3)
	#APP
	vfslide1down.vf	v5, v4, fa5
	#NO_APP
	flw	fa5, -16(s0)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, -72(a3)
	#APP
	vfslide1down.vf	v4, v3, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v3, v6, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 72(a3)
	#APP
	vfslide1down.vf	v4, v5, fa5
	#NO_APP
	flw	fa5, -12(s0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	#APP
	vle32.v	v3, (a2)
	#NO_APP
	flw	fa5, -8(s0)
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a5)
	#NO_APP
	flw	fa5, -8(s0)
	#APP
	vfmacc.vf	v1, fa5, v4
	#NO_APP
	#APP
	vle32.v	v5, (a0)
	#NO_APP
	flw	fa5, -8(s0)
	#APP
	vfmacc.vf	v2, fa5, v5
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v0, fa5, v6
	#NO_APP
	flw	fa5, 68(a3)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v1, fa5, v3
	#NO_APP
	flw	fa5, 140(a3)
	#APP
	vfslide1down.vf	v4, v5, fa5
	#NO_APP
	flw	fa5, -4(s0)
	#APP
	vfmacc.vf	v2, fa5, v4
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfslide1down.vf	v5, v6, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v0, fa5, v5
	#NO_APP
	flw	fa5, 72(a3)
	#APP
	vfslide1down.vf	v6, v3, fa5
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmacc.vf	v1, fa5, v6
	#NO_APP
	flw	fa5, 144(a3)
	#APP
	vfslide1down.vf	v3, v4, fa5
	#NO_APP
	flw	fa5, 0(s0)
	addi	a0, a0, 1296
	addi	a3, a3, 1296
	#APP
	vfmacc.vf	v2, fa5, v3
	#NO_APP
	addi	s0, s0, 36
	bne	a3, s1, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	add	a3, a7, s5
	slli	t6, t6, 6
	slli	t1, t1, 6
	slli	t0, t0, 6
	addi	a2, a6, 3
	addi	a0, t5, 216
	addi	t4, t4, 216
	add	t6, t6, a3
	add	t1, t1, a3
	add	a3, a3, t0
	#APP
	vse32.v	v0, (t6)
	#NO_APP
	#APP
	vse32.v	v1, (t1)
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	addi	t3, t3, 1
	addi	s1, s2, 216
	addi	a5, a4, 216
	addi	a3, a1, 216
	mv	t6, t2
	ld	s0, 528(sp)                     # 8-byte Folded Reload
	bgeu	s0, t2, .LBB0_31
# %bb.34:                               #   in Loop: Header=BB0_20 Depth=2
	flw	fa5, 252(s9)
	addi	a2, a6, 1
	ld	a3, 576(sp)                     # 8-byte Folded Reload
	add	a3, a3, s3
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	add	a3, a3, s7
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a5, s2, -144
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, -32(a0)
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	flw	fa5, -76(a4)
	#APP
	vfslide1down.vf	v2, v1, fa5
	#NO_APP
	flw	fa5, -28(a0)
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	flw	fa5, -72(a4)
	#APP
	vfslide1down.vf	v3, v2, fa5
	#NO_APP
	flw	fa5, -24(a0)
	addi	a5, s2, -72
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a5)
	#NO_APP
	flw	fa5, -20(a0)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	flw	fa5, -4(a4)
	#APP
	vfslide1down.vf	v1, v4, fa5
	#NO_APP
	flw	fa5, -16(a0)
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfslide1down.vf	v2, v1, fa5
	#NO_APP
	flw	fa5, -12(a0)
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	flw	fa5, -8(a0)
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	flw	fa5, 68(a4)
	#APP
	vfslide1down.vf	v2, v1, fa5
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	flw	fa5, 72(a4)
	#APP
	vfslide1down.vf	v1, v2, fa5
	#NO_APP
	flw	fa5, 0(a0)
	addi	s2, s2, 1296
	addi	a4, a4, 1296
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	addi	a0, a0, 36
	bne	a4, a3, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_20 Depth=2
	slli	a6, a6, 6
	add	a6, a6, a7
	add	a6, a6, s5
	#APP
	vse32.v	v0, (a6)
	#NO_APP
	flw	fa5, 252(s9)
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	li	a4, 32
	lui	a5, 18
.LBB0_37:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	flw	fa5, -32(a0)
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	flw	fa5, -76(a1)
	#APP
	vfslide1down.vf	v2, v1, fa5
	#NO_APP
	flw	fa5, -28(a0)
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	flw	fa5, -72(a1)
	#APP
	vfslide1down.vf	v3, v2, fa5
	#NO_APP
	flw	fa5, -24(a0)
	addi	a3, t5, 72
	#APP
	vfmacc.vf	v0, fa5, v3
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, -20(a0)
	#APP
	vfmacc.vf	v0, fa5, v4
	#NO_APP
	flw	fa5, -4(a1)
	#APP
	vfslide1down.vf	v1, v4, fa5
	#NO_APP
	flw	fa5, -16(a0)
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v2, v1, fa5
	#NO_APP
	flw	fa5, -12(a0)
	addi	a3, t5, 144
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, -8(a0)
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	flw	fa5, 68(a1)
	#APP
	vfslide1down.vf	v2, v1, fa5
	#NO_APP
	flw	fa5, -4(a0)
	#APP
	vfmacc.vf	v0, fa5, v2
	#NO_APP
	flw	fa5, 72(a1)
	addi	t5, t5, 1296
	#APP
	vfslide1down.vf	v1, v2, fa5
	#NO_APP
	flw	fa5, 0(a0)
	addiw	a3, a5, 32
	add	a3, a3, s4
	addi	a0, a0, 36
	#APP
	vfmacc.vf	v0, fa5, v1
	#NO_APP
	addi	a1, a1, 1296
	bne	a0, a3, .LBB0_37
# %bb.38:                               #   in Loop: Header=BB0_20 Depth=2
	slli	a2, a2, 6
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 616(sp)                     # 8-byte Folded Spill
	ld	a1, 584(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 584(sp)                     # 8-byte Folded Spill
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 592(sp)                     # 8-byte Folded Spill
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 624(sp)                     # 8-byte Folded Spill
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 600(sp)                     # 8-byte Folded Spill
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 608(sp)                     # 8-byte Folded Spill
	add	a2, a2, a7
	add	a2, a2, s5
	#APP
	vse32.v	v0, (a2)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 632(sp)                     # 8-byte Folded Spill
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	sd	a1, 640(sp)                     # 8-byte Folded Spill
	ld	a1, 568(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	a2, 664(sp)                     # 8-byte Folded Reload
	add	a2, a2, s10
	sd	a2, 664(sp)                     # 8-byte Folded Spill
	sd	a0, 688(sp)                     # 8-byte Folded Spill
	bne	a0, a4, .LBB0_20
# %bb.39:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 576
	ld	a6, 136(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 576
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 576
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 576
	ld	s9, 120(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 576
	ld	a5, 56(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 576
	ld	s11, 112(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 576
	ld	s6, 104(sp)                     # 8-byte Folded Reload
	addi	s6, s6, 576
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	addi	t0, t0, 576
	ld	s1, 48(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 576
	ld	s4, 96(sp)                      # 8-byte Folded Reload
	addi	s4, s4, 576
	ld	s2, 88(sp)                      # 8-byte Folded Reload
	addi	s2, s2, 576
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 576
	ld	s8, 144(sp)                     # 8-byte Folded Reload
	addi	s8, s8, 576
	ld	s3, 32(sp)                      # 8-byte Folded Reload
	addi	s3, s3, 576
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 576
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 576
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	andi	a0, a0, 1
	li	a4, 13
	sd	a4, 528(sp)                     # 8-byte Folded Spill
	li	a4, 0
	beqz	a0, .LBB0_40
	j	.LBB0_1
.LBB0_40:
	ld	ra, 840(sp)                     # 8-byte Folded Reload
	ld	s0, 832(sp)                     # 8-byte Folded Reload
	ld	s1, 824(sp)                     # 8-byte Folded Reload
	ld	s2, 816(sp)                     # 8-byte Folded Reload
	ld	s3, 808(sp)                     # 8-byte Folded Reload
	ld	s4, 800(sp)                     # 8-byte Folded Reload
	ld	s5, 792(sp)                     # 8-byte Folded Reload
	ld	s6, 784(sp)                     # 8-byte Folded Reload
	ld	s7, 776(sp)                     # 8-byte Folded Reload
	ld	s8, 768(sp)                     # 8-byte Folded Reload
	ld	s9, 760(sp)                     # 8-byte Folded Reload
	ld	s10, 752(sp)                    # 8-byte Folded Reload
	ld	s11, 744(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 848
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym O
