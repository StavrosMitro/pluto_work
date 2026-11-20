	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800100                      # float 1.00003052
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -512
	sd	ra, 504(sp)                     # 8-byte Folded Spill
	sd	s0, 496(sp)                     # 8-byte Folded Spill
	sd	s1, 488(sp)                     # 8-byte Folded Spill
	sd	s2, 480(sp)                     # 8-byte Folded Spill
	sd	s3, 472(sp)                     # 8-byte Folded Spill
	sd	s4, 464(sp)                     # 8-byte Folded Spill
	sd	s5, 456(sp)                     # 8-byte Folded Spill
	sd	s6, 448(sp)                     # 8-byte Folded Spill
	sd	s7, 440(sp)                     # 8-byte Folded Spill
	sd	s8, 432(sp)                     # 8-byte Folded Spill
	sd	s9, 424(sp)                     # 8-byte Folded Spill
	sd	s10, 416(sp)                    # 8-byte Folded Spill
	sd	s11, 408(sp)                    # 8-byte Folded Spill
	sd	a7, 104(sp)                     # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	sd	a4, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	mv	s7, a2
	mv	s8, a1
	li	a4, 0
	li	a5, 0
	ld	a1, 536(sp)
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	ld	a1, 528(sp)
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	ld	a1, 520(sp)
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	ld	a1, 512(sp)
	sd	a1, 24(sp)                      # 8-byte Folded Spill
	lui	a2, 1047584
	lui	a3, 32
	fmv.w.x	fa5, zero
	lui	a1, 229376
	fmv.w.x	fa4, a1
	lui	a1, 260096
	fmv.w.x	fa3, a1
	add	s4, a0, a2
	li	a2, 1024
	add	s11, a0, a3
	add	ra, s7, a3
	add	a3, a3, s8
	sd	a3, 0(sp)                       # 8-byte Folded Spill
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	sd	ra, 136(sp)                     # 8-byte Folded Spill
	sd	s11, 128(sp)                    # 8-byte Folded Spill
	sd	s8, 240(sp)                     # 8-byte Folded Spill
	sd	s7, 232(sp)                     # 8-byte Folded Spill
	mv	s1, a0
	sd	s7, 64(sp)                      # 8-byte Folded Spill
	sd	s8, 56(sp)                      # 8-byte Folded Spill
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	sd	s4, 168(sp)                     # 8-byte Folded Spill
	sd	s11, 16(sp)                     # 8-byte Folded Spill
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	addi	a5, s10, 1
	lui	a1, 1
	ld	s1, 248(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a4, 160(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	ld	a3, 232(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	ld	a3, 128(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	sd	a3, 128(sp)                     # 8-byte Folded Spill
	ld	a3, 136(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	li	a1, 32
	beq	a5, a1, .LBB0_36
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_10 Depth 3
                                        #     Child Loop BB0_13 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #       Child Loop BB0_19 Depth 3
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #       Child Loop BB0_26 Depth 3
                                        #     Child Loop BB0_29 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #       Child Loop BB0_35 Depth 3
	sd	a4, 160(sp)                     # 8-byte Folded Spill
	li	a4, 0
	slli	a1, a5, 2
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a3, a0, a1
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a3)
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a0)
	#APP
	vsetvli	s0, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t3, s0, 5
	slli	t2, s0, 3
	slli	s5, s0, 4
	slli	t5, s0, 2
	li	a0, 20
	mul	s8, s0, a0
	li	a0, 36
	mul	a0, s0, a0
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	li	a0, 40
	mul	t1, s0, a0
	li	a0, 44
	mul	ra, s0, a0
	slli	s2, s0, 6
	li	a0, 52
	mul	s10, s0, a0
	li	a0, 68
	mul	t6, s0, a0
	li	a0, 72
	mul	s9, s0, a0
	li	a0, 76
	mul	a0, s0, a0
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	li	a0, 80
	mul	s7, s0, a0
	li	a0, 84
	mul	t4, s0, a0
	li	a0, 88
	mul	a0, s0, a0
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	li	a0, 92
	mul	a0, s0, a0
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	slli	a3, s0, 7
	li	a1, 100
	mul	a1, s0, a1
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	li	a1, 104
	mul	a0, s0, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	sub	s3, t3, s0
	sub	a0, a3, t3
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	sub	a0, a3, s5
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	sub	a6, a3, t2
	sub	t0, s5, t5
	sub	s6, t3, t2
	sub	a1, t3, t5
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	sub	a1, s2, s5
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	sd	t2, 216(sp)                     # 8-byte Folded Spill
	sub	a0, s2, t2
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	sub	t2, s2, t5
	li	a1, 108
	mul	a7, s0, a1
	li	a3, 116
	mul	s4, s0, a3
	sd	s1, 248(sp)                     # 8-byte Folded Spill
	mv	a0, s1
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	sd	a5, 224(sp)                     # 8-byte Folded Spill
	sd	t0, 392(sp)                     # 8-byte Folded Spill
	sd	a6, 384(sp)                     # 8-byte Folded Spill
	sd	s6, 376(sp)                     # 8-byte Folded Spill
	sd	t4, 336(sp)                     # 8-byte Folded Spill
	sd	s4, 320(sp)                     # 8-byte Folded Spill
	sd	t6, 312(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	a4, a4, 1
	lui	a2, 32
	add	a0, a0, a2
	li	a2, 1024
	li	a3, 32
	beq	a4, a3, .LBB0_11
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_10 Depth 3
	slli	a1, a5, 12
	bltu	a2, s3, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	li	s1, 0
	li	a3, 0
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	mv	a5, t3
	mv	s0, s8
	ld	s8, 216(sp)                     # 8-byte Folded Reload
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	ld	t6, 264(sp)                     # 8-byte Folded Reload
	ld	s6, 208(sp)                     # 8-byte Folded Reload
	mv	s11, a7
	mv	t3, t2
	mv	t2, a4
	ld	s4, 328(sp)                     # 8-byte Folded Reload
	ld	a7, 280(sp)                     # 8-byte Folded Reload
	ld	t0, 272(sp)                     # 8-byte Folded Reload
	ld	a6, 200(sp)                     # 8-byte Folded Reload
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a4, t2, 17
	slli	t4, a3, 2
	add	a4, a4, a2
	ld	a3, 400(sp)                     # 8-byte Folded Reload
	add	a3, a3, t4
	add	a4, a4, a3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a3, a4, t5
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, a4, s8
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	ld	a3, 392(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	add	a3, a4, s5
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	add	a3, a4, s0
	#APP
	vle32.v	v5, (a3)

	#NO_APP
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	add	a3, a4, a7
	#APP
	vle32.v	v7, (a3)

	#NO_APP
	add	a3, a4, a5
	#APP
	vle32.v	v8, (a3)

	#NO_APP
	add	a3, a4, a6
	#APP
	vle32.v	v9, (a3)

	#NO_APP
	add	a3, a4, t1
	#APP
	vle32.v	v10, (a3)

	#NO_APP
	add	a3, a4, ra
	#APP
	vle32.v	v11, (a3)

	#NO_APP
	add	a3, a4, t0
	#APP
	vle32.v	v12, (a3)

	#NO_APP
	add	a3, a4, s10
	#APP
	vle32.v	v13, (a3)

	#NO_APP
	add	a3, a4, s4
	#APP
	vle32.v	v14, (a3)

	#NO_APP
	add	a3, a4, t3
	#APP
	vle32.v	v15, (a3)

	#NO_APP
	add	a3, a4, s2
	#APP
	vle32.v	v16, (a3)

	#NO_APP
	ld	a3, 312(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v17, (a3)

	#NO_APP
	add	a3, a4, s9
	#APP
	vle32.v	v18, (a3)

	#NO_APP
	ld	a3, 368(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v19, (a3)

	#NO_APP
	add	a3, a4, s7
	#APP
	vle32.v	v20, (a3)

	#NO_APP
	ld	a3, 336(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v21, (a3)

	#NO_APP
	add	a3, a4, a1
	#APP
	vle32.v	v22, (a3)

	#NO_APP
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v23, (a3)

	#NO_APP
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v24, (a3)

	#NO_APP
	add	a3, a4, s6
	#APP
	vle32.v	v25, (a3)

	#NO_APP
	add	a3, a4, t6
	#APP
	vle32.v	v26, (a3)

	#NO_APP
	add	a3, a4, s11
	#APP
	vle32.v	v27, (a3)

	#NO_APP
	ld	a3, 344(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v28, (a3)

	#NO_APP
	ld	a3, 320(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v29, (a3)

	#NO_APP
	ld	a3, 384(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	#APP
	vle32.v	v30, (a4)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v5, v31
	vfredosum.vs	v31, v6, v31
	vfredosum.vs	v31, v7, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v9, v31
	vfredosum.vs	v31, v10, v31
	vfredosum.vs	v31, v11, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v13, v31
	vfredosum.vs	v31, v14, v31
	vfredosum.vs	v31, v15, v31
	vfredosum.vs	v31, v16, v31
	vfredosum.vs	v31, v17, v31
	vfredosum.vs	v31, v18, v31
	vfredosum.vs	v31, v19, v31
	vfredosum.vs	v31, v20, v31
	vfredosum.vs	v31, v21, v31
	vfredosum.vs	v31, v22, v31
	vfredosum.vs	v31, v23, v31
	vfredosum.vs	v31, v24, v31
	vfredosum.vs	v31, v25, v31
	vfredosum.vs	v31, v26, v31
	vfredosum.vs	v31, v27, v31
	vfredosum.vs	v31, v28, v31
	vfredosum.vs	v31, v29, v31
	vfredosum.vs	v31, v30, v31

	#NO_APP
	add	s1, s1, s3
	add	a4, s3, s1
	mv	a3, s1
	li	a0, 1025
	bltu	a4, a0, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	li	a2, 1024
	li	a3, 1023
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	mv	a0, a5
	mv	s8, s0
	ld	t6, 312(sp)                     # 8-byte Folded Reload
	ld	s0, 288(sp)                     # 8-byte Folded Reload
	mv	a5, a1
	mv	a7, s11
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	mv	a4, t2
	mv	t2, t3
	mv	t3, a0
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	bltu	a3, s1, .LBB0_3
	j	.LBB0_9
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	li	s1, 0
.LBB0_9:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a3, s1, 2
	add	a3, a3, a0
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s1, s1, s0
	add	a3, a3, t5
	bltu	s1, a2, .LBB0_10
	j	.LBB0_3
.LBB0_11:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s5, 176(sp)                     # 8-byte Folded Spill
	sd	t3, 184(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa2, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a3)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a3)
	ld	a3, 104(sp)                     # 8-byte Folded Reload
	ld	a2, 152(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	flw	fa1, 0(a3)
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	fsw	fa2, 0(a4)
	ld	a4, 88(sp)                      # 8-byte Folded Reload
	add	a4, a4, a2
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a4)
	fmul.s	fa1, fa1, fa0
	fmul.s	ft1, fa2, ft0
	fadd.s	fa1, ft1, fa1
	fsw	fa1, 0(a3)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	s5, 31
	ld	s1, 248(sp)                     # 8-byte Folded Reload
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	ld	t3, 208(sp)                     # 8-byte Folded Reload
	ld	s11, 200(sp)                    # 8-byte Folded Reload
	sd	a7, 304(sp)                     # 8-byte Folded Spill
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_13 Depth=2
	addi	s5, s5, 1
	lui	a2, 32
	add	s1, s1, a2
	li	a2, 63
	beq	s5, a2, .LBB0_20
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
                                        #       Child Loop BB0_19 Depth 3
	li	a5, 1024
	bltu	a5, s3, .LBB0_17
# %bb.14:                               #   in Loop: Header=BB0_13 Depth=2
	sd	s1, 256(sp)                     # 8-byte Folded Spill
	li	a4, 0
	li	a3, 0
	mv	s0, s11
	ld	s11, 168(sp)                    # 8-byte Folded Reload
	ld	a7, 184(sp)                     # 8-byte Folded Reload
	ld	a5, 176(sp)                     # 8-byte Folded Reload
	ld	a6, 264(sp)                     # 8-byte Folded Reload
	ld	s6, 296(sp)                     # 8-byte Folded Reload
	mv	t4, s4
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	ld	s4, 272(sp)                     # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s1, s5, 17
	slli	a3, a3, 2
	add	t0, s11, s1
	ld	s1, 400(sp)                     # 8-byte Folded Reload
	add	a3, a3, s1
	add	t0, t0, a3
	#APP
	vle32.v	v0, (t0)

	#NO_APP
	add	a3, t0, t5
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, t0, a0
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	ld	a3, 392(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	add	a3, t0, a5
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	add	a3, t0, s8
	#APP
	vle32.v	v5, (a3)

	#NO_APP
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	add	a3, t0, a1
	#APP
	vle32.v	v7, (a3)

	#NO_APP
	add	a3, t0, a7
	#APP
	vle32.v	v8, (a3)

	#NO_APP
	add	a3, t0, s0
	#APP
	vle32.v	v9, (a3)

	#NO_APP
	add	a3, t0, t1
	#APP
	vle32.v	v10, (a3)

	#NO_APP
	add	a3, t0, ra
	#APP
	vle32.v	v11, (a3)

	#NO_APP
	add	a3, t0, s4
	#APP
	vle32.v	v12, (a3)

	#NO_APP
	add	a3, t0, s10
	#APP
	vle32.v	v13, (a3)

	#NO_APP
	ld	a3, 328(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v14, (a3)

	#NO_APP
	add	a3, t0, t2
	#APP
	vle32.v	v15, (a3)

	#NO_APP
	add	a3, t0, s2
	#APP
	vle32.v	v16, (a3)

	#NO_APP
	add	a3, t0, t6
	#APP
	vle32.v	v17, (a3)

	#NO_APP
	add	a3, t0, s9
	#APP
	vle32.v	v18, (a3)

	#NO_APP
	ld	a3, 368(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v19, (a3)

	#NO_APP
	add	a3, t0, s7
	#APP
	vle32.v	v20, (a3)

	#NO_APP
	ld	a3, 336(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v21, (a3)

	#NO_APP
	add	a3, t0, s6
	#APP
	vle32.v	v22, (a3)

	#NO_APP
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v23, (a3)

	#NO_APP
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v24, (a3)

	#NO_APP
	add	a3, t0, t3
	#APP
	vle32.v	v25, (a3)

	#NO_APP
	add	a3, t0, a6
	#APP
	vle32.v	v26, (a3)

	#NO_APP
	ld	a3, 304(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v27, (a3)

	#NO_APP
	ld	a3, 344(sp)                     # 8-byte Folded Reload
	add	a3, a3, t0
	#APP
	vle32.v	v28, (a3)

	#NO_APP
	add	a3, t0, t4
	#APP
	vle32.v	v29, (a3)

	#NO_APP
	ld	a3, 384(sp)                     # 8-byte Folded Reload
	add	t0, t0, a3
	#APP
	vle32.v	v30, (t0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa2
	vfmul.vv	v5, v5, v5

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa2
	vfmul.vv	v7, v7, v7

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v9, v9, fa2
	vfmul.vv	v9, v9, v9

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa2
	vfmul.vv	v10, v10, v10

	#NO_APP
	#APP
	vfsub.vf	v11, v11, fa2
	vfmul.vv	v11, v11, v11

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vv	v12, v12, v12

	#NO_APP
	#APP
	vfsub.vf	v13, v13, fa2
	vfmul.vv	v13, v13, v13

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa2
	vfmul.vv	v14, v14, v14

	#NO_APP
	#APP
	vfsub.vf	v15, v15, fa2
	vfmul.vv	v15, v15, v15

	#NO_APP
	#APP
	vfsub.vf	v16, v16, fa2
	vfmul.vv	v16, v16, v16

	#NO_APP
	#APP
	vfsub.vf	v17, v17, fa2
	vfmul.vv	v17, v17, v17

	#NO_APP
	#APP
	vfsub.vf	v18, v18, fa2
	vfmul.vv	v18, v18, v18

	#NO_APP
	#APP
	vfsub.vf	v19, v19, fa2
	vfmul.vv	v19, v19, v19

	#NO_APP
	#APP
	vfsub.vf	v20, v20, fa2
	vfmul.vv	v20, v20, v20

	#NO_APP
	#APP
	vfsub.vf	v21, v21, fa2
	vfmul.vv	v21, v21, v21

	#NO_APP
	#APP
	vfsub.vf	v22, v22, fa2
	vfmul.vv	v22, v22, v22

	#NO_APP
	#APP
	vfsub.vf	v23, v23, fa2
	vfmul.vv	v23, v23, v23

	#NO_APP
	#APP
	vfsub.vf	v24, v24, fa2
	vfmul.vv	v24, v24, v24

	#NO_APP
	#APP
	vfsub.vf	v25, v25, fa2
	vfmul.vv	v25, v25, v25

	#NO_APP
	#APP
	vfsub.vf	v26, v26, fa2
	vfmul.vv	v26, v26, v26

	#NO_APP
	#APP
	vfsub.vf	v27, v27, fa2
	vfmul.vv	v27, v27, v27

	#NO_APP
	#APP
	vfsub.vf	v28, v28, fa2
	vfmul.vv	v28, v28, v28

	#NO_APP
	#APP
	vfsub.vf	v29, v29, fa2
	vfmul.vv	v29, v29, v29

	#NO_APP
	#APP
	vfsub.vf	v30, v30, fa2
	vfmul.vv	v30, v30, v30

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v5, v31
	vfredosum.vs	v31, v6, v31
	vfredosum.vs	v31, v7, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v9, v31
	vfredosum.vs	v31, v10, v31
	vfredosum.vs	v31, v11, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v13, v31
	vfredosum.vs	v31, v14, v31
	vfredosum.vs	v31, v15, v31
	vfredosum.vs	v31, v16, v31
	vfredosum.vs	v31, v17, v31
	vfredosum.vs	v31, v18, v31
	vfredosum.vs	v31, v19, v31
	vfredosum.vs	v31, v20, v31
	vfredosum.vs	v31, v21, v31
	vfredosum.vs	v31, v22, v31
	vfredosum.vs	v31, v23, v31
	vfredosum.vs	v31, v24, v31
	vfredosum.vs	v31, v25, v31
	vfredosum.vs	v31, v26, v31
	vfredosum.vs	v31, v27, v31
	vfredosum.vs	v31, v28, v31
	vfredosum.vs	v31, v29, v31
	vfredosum.vs	v31, v30, v31

	#NO_APP
	add	a4, a4, s3
	add	s1, s3, a4
	mv	a3, a4
	li	a2, 1025
	bltu	s1, a2, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_13 Depth=2
	li	a2, 1023
	mv	s11, s0
	ld	s0, 288(sp)                     # 8-byte Folded Reload
	mv	s4, t4
	ld	s1, 256(sp)                     # 8-byte Folded Reload
	li	a5, 1024
	bltu	a2, a4, .LBB0_12
	j	.LBB0_18
.LBB0_17:                               #   in Loop: Header=BB0_13 Depth=2
	li	a4, 0
.LBB0_18:                               #   in Loop: Header=BB0_13 Depth=2
	slli	a3, a4, 2
	add	a3, a3, s1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, s0
	add	a3, a3, t5
	bltu	a4, a5, .LBB0_19
	j	.LBB0_12
.LBB0_20:                               #   in Loop: Header=BB0_2 Depth=1
	li	a6, 0
	li	a7, 0
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a5, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	ld	a3, 72(sp)                      # 8-byte Folded Reload
	add	s9, a3, a5
	ld	a4, 80(sp)                      # 8-byte Folded Reload
	add	a4, a4, a5
	fld	ft2, %pcrel_lo(.Lpcrel_hi2)(a1)
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	fsw	fa1, 0(a1)
	fmul.s	ft1, fa1, fa4
	fsw	ft1, 0(a0)
	fcvt.d.s	fa1, ft1
	fadd.d	fa1, fa1, ft2
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa3, fa1
	fsw	fa1, 0(a2)
	li	a0, 128
	#APP
	vsetvli	s6, a0, e32, m1, ta, ma
	#NO_APP
	slli	s0, s6, 2
	slli	t0, s6, 4
	slli	s2, s6, 3
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	t1, a0, s0
	add	t2, a0, s2
	sub	s5, t0, s0
	ld	s7, 64(sp)                      # 8-byte Folded Reload
	add	t3, s7, s0
	add	t4, s7, s2
	ld	s8, 56(sp)                      # 8-byte Folded Reload
	add	t5, s8, s0
	add	s2, s2, s8
	add	s3, a0, s5
	add	s4, s7, s5
	add	s5, s5, s8
	ld	t6, 160(sp)                     # 8-byte Folded Reload
	ld	s11, 16(sp)                     # 8-byte Folded Reload
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t6, t6, 512
	li	a1, 8
	beq	a7, a1, .LBB0_27
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
                                        #       Child Loop BB0_26 Depth 3
	slli	a5, a7, 7
	addi	a3, a5, 128
	add	a1, s0, a5
	mv	s1, t6
	mv	a2, a6
	bltu	a3, a1, .LBB0_25
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a1, a0, s1
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t1, s1
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t2, s1
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, s3, s1
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	flw	ft2, 0(s9)
	flw	ft3, 0(a4)
	add	a1, s7, s1
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v4, v0, ft2
	vfadd.vf	v4, v4, ft3

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1
	vfmul.vf	v5, v1, ft2
	vfadd.vf	v5, v5, ft3

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1
	vfmul.vf	v6, v2, ft2
	vfadd.vf	v6, v6, ft3

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1
	vfmul.vf	v7, v3, ft2
	vfadd.vf	v7, v7, ft3

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a1, s8, s1
	#APP
	vse32.v	v4, (a1)

	#NO_APP
	add	a1, t3, s1
	#APP
	vse32.v	v1, (a1)

	#NO_APP
	add	a1, t5, s1
	#APP
	vse32.v	v5, (a1)

	#NO_APP
	add	a1, t4, s1
	#APP
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, s2, s1
	#APP
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, s4, s1
	#APP
	vse32.v	v3, (a1)

	#NO_APP
	add	a1, s5, s1
	#APP
	vse32.v	v7, (a1)

	#NO_APP
	add	a2, a2, s0
	add	a1, s0, a2
	add	s1, s1, t0
	bgeu	a3, a1, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	mv	a5, a2
	bgeu	a2, a3, .LBB0_21
.LBB0_25:                               #   in Loop: Header=BB0_22 Depth=2
	slli	s10, a5, 2
	ld	a2, 248(sp)                     # 8-byte Folded Reload
	add	a2, a2, s10
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	add	s1, s1, s10
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	flw	ft2, 0(s9)
	flw	ft3, 0(a4)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v1, v0, ft2
	vfadd.vf	v1, v1, ft3

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	#APP
	vse32.v	v1, (a1)

	#NO_APP
	add	a5, a5, s6
	add	a2, a2, s0
	add	s1, s1, s0
	add	a1, a1, s0
	bltu	a5, a3, .LBB0_26
	j	.LBB0_21
.LBB0_27:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	ft2, 0(a2)
	flw	ft3, %pcrel_lo(.Lpcrel_hi3)(a1)
	fmul.s	fa0, ft2, fa0
	fmul.s	ft1, ft1, ft3
	fmul.s	ft0, ft1, ft0
	fadd.s	fa0, ft0, fa0
	fsw	fa0, 0(a2)
	li	a2, 1024
	#APP
	vsetvli	s2, a2, e32, m1, ta, ma
	#NO_APP
	slli	s3, s2, 4
	slli	s1, s2, 2
	slli	a6, s2, 6
	add	t4, s11, s1
	add	t5, ra, s1
	ld	s5, 0(sp)                       # 8-byte Folded Reload
	add	t6, s5, s1
	li	a7, 63
	ld	t0, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	ld	t2, 128(sp)                     # 8-byte Folded Reload
	ld	t3, 160(sp)                     # 8-byte Folded Reload
	ld	s10, 224(sp)                    # 8-byte Folded Reload
	li	s6, 1025
	j	.LBB0_29
.LBB0_28:                               #   in Loop: Header=BB0_29 Depth=2
	addi	a7, a7, 1
	lui	a1, 32
	add	t3, t3, a1
	add	t2, t2, a1
	add	t1, t1, a1
	add	t0, t0, a1
	li	a2, 1024
	li	a1, 94
	beq	a7, a1, .LBB0_1
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #       Child Loop BB0_35 Depth 3
	li	a1, 0
	bltu	a2, s3, .LBB0_33
# %bb.30:                               #   in Loop: Header=BB0_29 Depth=2
	mv	s0, t3
.LBB0_31:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, s11, s0
	add	a5, t4, s0
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a5, s1
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a2, s1
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a5, s1
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a2, s1
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a5, s1
	#APP
	vle32.v	v5, (a5)

	#NO_APP
	add	a5, a2, s1
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a5, s1
	#APP
	vle32.v	v7, (a5)

	#NO_APP
	add	a5, a2, s1
	#APP
	vle32.v	v8, (a2)

	#NO_APP
	add	a2, a5, s1
	#APP
	vle32.v	v9, (a5)

	#NO_APP
	add	a5, a2, s1
	#APP
	vle32.v	v10, (a2)

	#NO_APP
	add	a2, a5, s1
	#APP
	vle32.v	v11, (a5)

	#NO_APP
	add	a5, a2, s1
	#APP
	vle32.v	v12, (a2)

	#NO_APP
	add	a2, a5, s1
	#APP
	vle32.v	v13, (a5)

	#NO_APP
	add	a5, a2, s1
	#APP
	vle32.v	v14, (a2)

	#NO_APP
	#APP
	vle32.v	v15, (a5)

	#NO_APP
	flw	fa0, 0(s9)
	flw	ft0, 0(a4)
	add	a2, ra, s0
	add	a5, s5, s0
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v16, v0, fa0
	vfadd.vf	v16, v16, ft0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1
	vfmul.vf	v17, v1, fa0
	vfadd.vf	v17, v17, ft0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1
	vfmul.vf	v18, v2, fa0
	vfadd.vf	v18, v18, ft0

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1
	vfmul.vf	v19, v3, fa0
	vfadd.vf	v19, v19, ft0

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1
	vfmul.vf	v20, v4, fa0
	vfadd.vf	v20, v20, ft0

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa2
	vfmul.vf	v5, v5, fa1
	vfmul.vf	v21, v5, fa0
	vfadd.vf	v21, v21, ft0

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa1
	vfmul.vf	v22, v6, fa0
	vfadd.vf	v22, v22, ft0

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa2
	vfmul.vf	v7, v7, fa1
	vfmul.vf	v23, v7, fa0
	vfadd.vf	v23, v23, ft0

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa1
	vfmul.vf	v24, v8, fa0
	vfadd.vf	v24, v24, ft0

	#NO_APP
	#APP
	vfsub.vf	v9, v9, fa2
	vfmul.vf	v9, v9, fa1
	vfmul.vf	v25, v9, fa0
	vfadd.vf	v25, v25, ft0

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa1
	vfmul.vf	v26, v10, fa0
	vfadd.vf	v26, v26, ft0

	#NO_APP
	#APP
	vfsub.vf	v11, v11, fa2
	vfmul.vf	v11, v11, fa1
	vfmul.vf	v27, v11, fa0
	vfadd.vf	v27, v27, ft0

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa1
	vfmul.vf	v28, v12, fa0
	vfadd.vf	v28, v28, ft0

	#NO_APP
	#APP
	vfsub.vf	v13, v13, fa2
	vfmul.vf	v13, v13, fa1
	vfmul.vf	v29, v13, fa0
	vfadd.vf	v29, v29, ft0

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa1
	vfmul.vf	v30, v14, fa0
	vfadd.vf	v30, v30, ft0

	#NO_APP
	#APP
	vfsub.vf	v15, v15, fa2
	vfmul.vf	v15, v15, fa1
	vfmul.vf	v31, v15, fa0
	vfadd.vf	v31, v31, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t5, s0
	#APP
	vse32.v	v16, (a5)

	#NO_APP
	add	a5, t6, s0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v17, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v18, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v19, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v20, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v5, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v21, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v22, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v7, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v23, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v24, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v9, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v25, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v10, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v26, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v11, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v27, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v28, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v13, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v29, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v14, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v30, (a5)

	#NO_APP
	#APP
	vse32.v	v15, (a2)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v31, (a5)

	#NO_APP
	add	a1, a1, s3
	add	a2, s3, a1
	add	s0, s0, a6
	bltu	a2, s6, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_29 Depth=2
	li	a3, 1024
	li	a2, 1023
	bltu	a2, a1, .LBB0_28
	j	.LBB0_34
.LBB0_33:                               #   in Loop: Header=BB0_29 Depth=2
	li	a3, 1024
.LBB0_34:                               #   in Loop: Header=BB0_29 Depth=2
	slli	a5, a1, 2
	add	a2, t2, a5
	add	s0, t1, a5
	add	a5, a5, t0
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	flw	fa0, 0(s9)
	flw	ft0, 0(a4)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v1, v0, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a1, a1, s2
	add	a2, a2, s1
	add	s0, s0, s1
	add	a5, a5, s1
	bltu	a1, a3, .LBB0_35
	j	.LBB0_28
.LBB0_36:
	ld	ra, 504(sp)                     # 8-byte Folded Reload
	ld	s0, 496(sp)                     # 8-byte Folded Reload
	ld	s1, 488(sp)                     # 8-byte Folded Reload
	ld	s2, 480(sp)                     # 8-byte Folded Reload
	ld	s3, 472(sp)                     # 8-byte Folded Reload
	ld	s4, 464(sp)                     # 8-byte Folded Reload
	ld	s5, 456(sp)                     # 8-byte Folded Reload
	ld	s6, 448(sp)                     # 8-byte Folded Reload
	ld	s7, 440(sp)                     # 8-byte Folded Reload
	ld	s8, 432(sp)                     # 8-byte Folded Reload
	ld	s9, 424(sp)                     # 8-byte Folded Reload
	ld	s10, 416(sp)                    # 8-byte Folded Reload
	ld	s11, 408(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 512
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
