	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -592
	sd	ra, 584(sp)                     # 8-byte Folded Spill
	sd	s0, 576(sp)                     # 8-byte Folded Spill
	sd	s1, 568(sp)                     # 8-byte Folded Spill
	sd	s2, 560(sp)                     # 8-byte Folded Spill
	sd	s3, 552(sp)                     # 8-byte Folded Spill
	sd	s4, 544(sp)                     # 8-byte Folded Spill
	sd	s5, 536(sp)                     # 8-byte Folded Spill
	sd	s6, 528(sp)                     # 8-byte Folded Spill
	sd	s7, 520(sp)                     # 8-byte Folded Spill
	sd	s8, 512(sp)                     # 8-byte Folded Spill
	sd	s9, 504(sp)                     # 8-byte Folded Spill
	sd	s10, 496(sp)                    # 8-byte Folded Spill
	sd	s11, 488(sp)                    # 8-byte Folded Spill
	sd	a7, 128(sp)                     # 8-byte Folded Spill
	sd	a6, 120(sp)                     # 8-byte Folded Spill
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	sd	a4, 104(sp)                     # 8-byte Folded Spill
	sd	a3, 96(sp)                      # 8-byte Folded Spill
	li	s1, 0
	li	a6, 0
	ld	a3, 616(sp)
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	ld	a3, 608(sp)
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	ld	a3, 600(sp)
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	ld	a3, 592(sp)
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	lui	a4, 1047584
	lui	a5, 32
	li	s0, 1024
	fmv.w.x	fa3, zero
	lui	a3, 229376
	fmv.w.x	fa2, a3
	lui	a3, 260096
	fmv.w.x	fa5, a3
	fsw	fa5, 36(sp)                     # 4-byte Folded Spill
	add	s5, a0, a4
	add	s9, a0, a5
	add	s11, a2, a5
	add	ra, a1, a5
	sd	ra, 176(sp)                     # 8-byte Folded Spill
	sd	s11, 168(sp)                    # 8-byte Folded Spill
	sd	s9, 160(sp)                     # 8-byte Folded Spill
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	sd	a2, 272(sp)                     # 8-byte Folded Spill
	mv	a5, a0
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	fsw	fa3, 44(sp)                     # 4-byte Folded Spill
	fsw	fa2, 40(sp)                     # 4-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	sd	s11, 16(sp)                     # 8-byte Folded Spill
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a6, 264(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 1
	lui	a3, 1
	ld	a5, 288(sp)                     # 8-byte Folded Reload
	add	a5, a5, a3
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	add	s1, s1, a3
	ld	a4, 272(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 272(sp)                     # 8-byte Folded Spill
	ld	a4, 280(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 280(sp)                     # 8-byte Folded Spill
	ld	a4, 160(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 160(sp)                     # 8-byte Folded Spill
	ld	a4, 168(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 168(sp)                     # 8-byte Folded Spill
	ld	a4, 176(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	flw	fa3, 44(sp)                     # 4-byte Folded Reload
	li	a3, 32
	beq	a6, a3, .LBB0_36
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
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	sd	zero, 344(sp)                   # 8-byte Folded Spill
	slli	a1, a6, 2
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a2, a0, a1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a2, 152(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a2)
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a0)
	#APP
	vsetvli	s1, s0, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	slli	t0, s1, 5
	slli	t4, s1, 3
	slli	t1, s1, 4
	slli	t6, s1, 2
	li	a0, 20
	mul	a0, s1, a0
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	li	a0, 36
	mul	s8, s1, a0
	li	a0, 40
	mul	s6, s1, a0
	li	a0, 44
	mul	s9, s1, a0
	slli	s11, s1, 6
	li	a0, 52
	mul	s7, s1, a0
	li	a0, 68
	mul	s5, s1, a0
	li	a0, 72
	mul	s4, s1, a0
	li	a0, 76
	mul	s10, s1, a0
	li	a0, 80
	mul	s3, s1, a0
	li	a0, 84
	mul	a7, s1, a0
	li	a0, 88
	mv	a2, a6
	mul	a6, s1, a0
	li	a0, 92
	mul	a3, s1, a0
	slli	a0, s1, 7
	li	a1, 100
	mul	t2, s1, a1
	li	a1, 104
	mul	t3, s1, a1
	sub	s2, t0, s1
	sub	a4, a0, t0
	sub	a1, a0, t1
	sd	a1, 424(sp)                     # 8-byte Folded Spill
	mv	a1, t4
	sub	t4, a0, t4
	sub	ra, t1, t6
	sub	t5, t0, a1
	sd	t0, 240(sp)                     # 8-byte Folded Spill
	sub	a0, t0, t6
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	sd	t1, 248(sp)                     # 8-byte Folded Spill
	sub	a0, s11, t1
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	sub	a0, s11, a1
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	sub	a0, s11, t6
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	li	a0, 108
	mul	a0, s1, a0
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	li	a0, 116
	sd	s1, 336(sp)                     # 8-byte Folded Spill
	mul	t0, s1, a0
	sd	a5, 288(sp)                     # 8-byte Folded Spill
	sd	a5, 352(sp)                     # 8-byte Folded Spill
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	mv	s1, a2
	sd	a2, 264(sp)                     # 8-byte Folded Spill
	sd	t4, 416(sp)                     # 8-byte Folded Spill
	sd	ra, 408(sp)                     # 8-byte Folded Spill
	sd	t3, 480(sp)                     # 8-byte Folded Spill
	sd	a3, 472(sp)                     # 8-byte Folded Spill
	sd	a7, 464(sp)                     # 8-byte Folded Spill
	sd	t2, 456(sp)                     # 8-byte Folded Spill
	sd	a6, 448(sp)                     # 8-byte Folded Spill
	sd	a4, 440(sp)                     # 8-byte Folded Spill
	sd	s3, 432(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 32
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	sd	a5, 352(sp)                     # 8-byte Folded Spill
	li	a0, 32
	beq	a1, a0, .LBB0_11
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_10 Depth 3
	sd	a1, 344(sp)                     # 8-byte Folded Spill
	slli	t1, s1, 12
	li	a1, 0
	bltu	s0, s2, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	ld	s3, 232(sp)                     # 8-byte Folded Reload
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	ld	a3, 256(sp)                     # 8-byte Folded Reload
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	ld	a6, 328(sp)                     # 8-byte Folded Reload
	ld	t4, 320(sp)                     # 8-byte Folded Reload
	ld	ra, 312(sp)                     # 8-byte Folded Reload
	ld	s1, 304(sp)                     # 8-byte Folded Reload
	ld	a7, 296(sp)                     # 8-byte Folded Reload
	ld	t2, 344(sp)                     # 8-byte Folded Reload
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a5, t2, 17
	slli	a0, a0, 2
	add	a5, a5, s0
	add	a0, a0, t1
	add	a0, a0, a5
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a5, a0, t6
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a0, a3
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	ld	a5, 408(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a0, a4
	#APP
	vle32.v	v4, (a5)

	#NO_APP
	add	a5, a0, s3
	#APP
	vle32.v	v5, (a5)

	#NO_APP
	add	a5, a0, t5
	#APP
	vle32.v	v6, (a5)

	#NO_APP
	add	a5, a0, a6
	#APP
	vle32.v	v7, (a5)

	#NO_APP
	add	a5, a0, a2
	#APP
	vle32.v	v8, (a5)

	#NO_APP
	add	a5, a0, s8
	#APP
	vle32.v	v9, (a5)

	#NO_APP
	add	a5, a0, s6
	#APP
	vle32.v	v10, (a5)

	#NO_APP
	add	a5, a0, s9
	#APP
	vle32.v	v11, (a5)

	#NO_APP
	add	a5, a0, t4
	#APP
	vle32.v	v12, (a5)

	#NO_APP
	add	a5, a0, s7
	#APP
	vle32.v	v13, (a5)

	#NO_APP
	add	a5, a0, ra
	#APP
	vle32.v	v14, (a5)

	#NO_APP
	add	a5, a0, s1
	#APP
	vle32.v	v15, (a5)

	#NO_APP
	add	a5, a0, s11
	#APP
	vle32.v	v16, (a5)

	#NO_APP
	add	a5, a0, s5
	#APP
	vle32.v	v17, (a5)

	#NO_APP
	add	a5, a0, s4
	#APP
	vle32.v	v18, (a5)

	#NO_APP
	add	a5, a0, s10
	#APP
	vle32.v	v19, (a5)

	#NO_APP
	ld	a5, 432(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v20, (a5)

	#NO_APP
	ld	a5, 464(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v21, (a5)

	#NO_APP
	ld	a5, 448(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v22, (a5)

	#NO_APP
	ld	a5, 472(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v23, (a5)

	#NO_APP
	ld	a5, 440(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v24, (a5)

	#NO_APP
	ld	a5, 456(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v25, (a5)

	#NO_APP
	ld	a5, 480(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v26, (a5)

	#NO_APP
	add	a5, a0, a7
	#APP
	vle32.v	v27, (a5)

	#NO_APP
	ld	a5, 424(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	#APP
	vle32.v	v28, (a5)

	#NO_APP
	add	a5, a0, t0
	#APP
	vle32.v	v29, (a5)

	#NO_APP
	ld	a5, 416(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	#APP
	vle32.v	v30, (a0)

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
	add	a1, a1, s2
	add	a5, s2, a1
	mv	a0, a1
	li	t3, 1025
	bltu	a5, t3, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	li	s0, 1024
	li	a0, 1023
	ld	a5, 336(sp)                     # 8-byte Folded Reload
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	bltu	a0, a1, .LBB0_3
	j	.LBB0_9
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	ld	a5, 336(sp)                     # 8-byte Folded Reload
.LBB0_9:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a0, a1, 2
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, a5
	add	a0, a0, t6
	bltu	a1, s0, .LBB0_10
	j	.LBB0_3
.LBB0_11:                               #   in Loop: Header=BB0_2 Depth=1
	sd	t1, 208(sp)                     # 8-byte Folded Spill
	sd	t0, 216(sp)                     # 8-byte Folded Spill
	sd	t5, 344(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a0)
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	ld	a5, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	flw	fa4, 0(a0)
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a1)
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a5
	fmul.s	fa1, fa5, fa2
	fsw	fa1, 0(a1)
	fsw	fa0, 144(sp)                    # 4-byte Folded Spill
	fmul.s	fa5, fa4, fa0
	fsw	ft0, 140(sp)                    # 4-byte Folded Spill
	fmul.s	fa4, fa1, ft0
	fadd.s	fa5, fa4, fa5
	fsw	fa5, 0(a0)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	li	t5, 31
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	ld	s1, 336(sp)                     # 8-byte Folded Reload
	ld	t0, 256(sp)                     # 8-byte Folded Reload
	ld	t1, 248(sp)                     # 8-byte Folded Reload
	ld	t4, 240(sp)                     # 8-byte Folded Reload
	ld	ra, 232(sp)                     # 8-byte Folded Reload
	sd	s11, 400(sp)                    # 8-byte Folded Spill
	sd	s7, 392(sp)                     # 8-byte Folded Spill
	sd	s10, 384(sp)                    # 8-byte Folded Spill
	sd	s5, 376(sp)                     # 8-byte Folded Spill
	sd	s4, 368(sp)                     # 8-byte Folded Spill
	sd	s9, 360(sp)                     # 8-byte Folded Spill
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_13 Depth=2
	addi	t5, t5, 1
	lui	a0, 32
	add	a2, a2, a0
	li	a0, 63
	beq	t5, a0, .LBB0_20
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
                                        #       Child Loop BB0_19 Depth 3
	bltu	s0, s2, .LBB0_17
# %bb.14:                               #   in Loop: Header=BB0_13 Depth=2
	sd	a2, 352(sp)                     # 8-byte Folded Spill
	li	a1, 0
	li	a5, 0
	mv	a4, t4
	mv	s11, t0
	mv	a3, t1
	ld	s9, 200(sp)                     # 8-byte Folded Reload
	ld	a6, 424(sp)                     # 8-byte Folded Reload
	ld	t0, 416(sp)                     # 8-byte Folded Reload
	ld	t2, 408(sp)                     # 8-byte Folded Reload
	ld	s3, 344(sp)                     # 8-byte Folded Reload
	ld	s4, 328(sp)                     # 8-byte Folded Reload
	ld	a7, 320(sp)                     # 8-byte Folded Reload
	ld	t1, 312(sp)                     # 8-byte Folded Reload
	ld	t3, 304(sp)                     # 8-byte Folded Reload
	ld	s10, 296(sp)                    # 8-byte Folded Reload
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	ld	s7, 208(sp)                     # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a0, t5, 17
	slli	a5, a5, 2
	add	a0, a0, s9
	add	a5, a5, s7
	add	t4, a0, a5
	#APP
	vle32.v	v0, (t4)

	#NO_APP
	add	a0, t4, t6
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, t4, s11
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, t4, t2
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, t4, a3
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, t4, ra
	#APP
	vle32.v	v5, (a0)

	#NO_APP
	add	a0, t4, s3
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	add	a0, t4, s4
	#APP
	vle32.v	v7, (a0)

	#NO_APP
	add	a0, t4, a4
	#APP
	vle32.v	v8, (a0)

	#NO_APP
	add	a0, t4, s8
	#APP
	vle32.v	v9, (a0)

	#NO_APP
	add	a0, t4, s6
	#APP
	vle32.v	v10, (a0)

	#NO_APP
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v11, (a0)

	#NO_APP
	add	a0, t4, a7
	#APP
	vle32.v	v12, (a0)

	#NO_APP
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v13, (a0)

	#NO_APP
	add	a0, t4, t1
	#APP
	vle32.v	v14, (a0)

	#NO_APP
	add	a0, t4, t3
	#APP
	vle32.v	v15, (a0)

	#NO_APP
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v16, (a0)

	#NO_APP
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v17, (a0)

	#NO_APP
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v18, (a0)

	#NO_APP
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v19, (a0)

	#NO_APP
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v20, (a0)

	#NO_APP
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v21, (a0)

	#NO_APP
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v22, (a0)

	#NO_APP
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v23, (a0)

	#NO_APP
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v24, (a0)

	#NO_APP
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v25, (a0)

	#NO_APP
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v26, (a0)

	#NO_APP
	add	a0, t4, s10
	#APP
	vle32.v	v27, (a0)

	#NO_APP
	add	a0, t4, a6
	#APP
	vle32.v	v28, (a0)

	#NO_APP
	add	a0, t4, s5
	#APP
	vle32.v	v29, (a0)

	#NO_APP
	add	t4, t4, t0
	#APP
	vle32.v	v30, (t4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa1
	vfmul.vv	v5, v5, v5

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa1
	vfmul.vv	v7, v7, v7

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa1
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v9, v9, fa1
	vfmul.vv	v9, v9, v9

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa1
	vfmul.vv	v10, v10, v10

	#NO_APP
	#APP
	vfsub.vf	v11, v11, fa1
	vfmul.vv	v11, v11, v11

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa1
	vfmul.vv	v12, v12, v12

	#NO_APP
	#APP
	vfsub.vf	v13, v13, fa1
	vfmul.vv	v13, v13, v13

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa1
	vfmul.vv	v14, v14, v14

	#NO_APP
	#APP
	vfsub.vf	v15, v15, fa1
	vfmul.vv	v15, v15, v15

	#NO_APP
	#APP
	vfsub.vf	v16, v16, fa1
	vfmul.vv	v16, v16, v16

	#NO_APP
	#APP
	vfsub.vf	v17, v17, fa1
	vfmul.vv	v17, v17, v17

	#NO_APP
	#APP
	vfsub.vf	v18, v18, fa1
	vfmul.vv	v18, v18, v18

	#NO_APP
	#APP
	vfsub.vf	v19, v19, fa1
	vfmul.vv	v19, v19, v19

	#NO_APP
	#APP
	vfsub.vf	v20, v20, fa1
	vfmul.vv	v20, v20, v20

	#NO_APP
	#APP
	vfsub.vf	v21, v21, fa1
	vfmul.vv	v21, v21, v21

	#NO_APP
	#APP
	vfsub.vf	v22, v22, fa1
	vfmul.vv	v22, v22, v22

	#NO_APP
	#APP
	vfsub.vf	v23, v23, fa1
	vfmul.vv	v23, v23, v23

	#NO_APP
	#APP
	vfsub.vf	v24, v24, fa1
	vfmul.vv	v24, v24, v24

	#NO_APP
	#APP
	vfsub.vf	v25, v25, fa1
	vfmul.vv	v25, v25, v25

	#NO_APP
	#APP
	vfsub.vf	v26, v26, fa1
	vfmul.vv	v26, v26, v26

	#NO_APP
	#APP
	vfsub.vf	v27, v27, fa1
	vfmul.vv	v27, v27, v27

	#NO_APP
	#APP
	vfsub.vf	v28, v28, fa1
	vfmul.vv	v28, v28, v28

	#NO_APP
	#APP
	vfsub.vf	v29, v29, fa1
	vfmul.vv	v29, v29, v29

	#NO_APP
	#APP
	vfsub.vf	v30, v30, fa1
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
	add	a1, a1, s2
	add	a0, s2, a1
	mv	a5, a1
	li	a2, 1025
	bltu	a0, a2, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_13 Depth=2
	li	a0, 1023
	mv	t4, a4
	mv	t0, s11
	mv	t1, a3
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	bltu	a0, a1, .LBB0_12
	j	.LBB0_18
.LBB0_17:                               #   in Loop: Header=BB0_13 Depth=2
	li	a1, 0
.LBB0_18:                               #   in Loop: Header=BB0_13 Depth=2
	slli	a5, a1, 2
	add	a5, a5, a2
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, s1
	add	a5, a5, t6
	bltu	a1, s0, .LBB0_19
	j	.LBB0_12
.LBB0_20:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a0)
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	ld	s8, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, s8
	fmul.s	fa5, fa5, fa2
	fsw	fa5, 0(a0)
	fsw	fa5, 472(sp)                    # 4-byte Folded Spill
	fmv.x.w	a0, fa5
	fsw	fa1, 480(sp)                    # 4-byte Folded Spill
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa1, 480(sp)                    # 4-byte Folded Reload
	li	a6, 0
	li	a7, 0
	fmv.w.x	fa5, a0
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	add	a2, a2, s8
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	s7, a0, s8
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	s8, s8, a1
	fsqrt.s	fa5, fa5
	flw	fa4, 36(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(a2)
	li	a0, 128
	#APP
	vsetvli	s6, a0, e32, m1, ta, ma
	#NO_APP
	slli	s0, s6, 2
	slli	t0, s6, 4
	slli	s2, s6, 3
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	t1, a0, s0
	add	t2, a0, s2
	sub	s5, t0, s0
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	add	t3, a2, s0
	add	t4, a2, s2
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	add	t5, a1, s0
	add	s2, s2, a1
	add	s3, a0, s5
	add	s4, a2, s5
	add	s5, s5, a1
	ld	t6, 192(sp)                     # 8-byte Folded Reload
	ld	s11, 16(sp)                     # 8-byte Folded Reload
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t6, t6, 512
	li	a3, 8
	beq	a7, a3, .LBB0_27
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
                                        #       Child Loop BB0_26 Depth 3
	slli	a5, a7, 7
	addi	s9, a5, 128
	add	a3, s0, a5
	mv	s1, t6
	mv	a4, a6
	bltu	s9, a3, .LBB0_25
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a3, a0, s1
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a3, t1, s1
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, t2, s1
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	add	a3, s3, s1
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	flw	fa4, 0(s7)
	flw	fa3, 0(s8)
	add	a3, a2, s1
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v4, v0, fa4
	vfadd.vf	v4, v4, fa3

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5
	vfmul.vf	v5, v1, fa4
	vfadd.vf	v5, v5, fa3

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5
	vfmul.vf	v6, v2, fa4
	vfadd.vf	v6, v6, fa3

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5
	vfmul.vf	v7, v3, fa4
	vfadd.vf	v7, v7, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, a1, s1
	#APP
	vse32.v	v4, (a3)

	#NO_APP
	add	a3, t3, s1
	#APP
	vse32.v	v1, (a3)

	#NO_APP
	add	a3, t5, s1
	#APP
	vse32.v	v5, (a3)

	#NO_APP
	add	a3, t4, s1
	#APP
	vse32.v	v2, (a3)

	#NO_APP
	add	a3, s2, s1
	#APP
	vse32.v	v6, (a3)

	#NO_APP
	add	a3, s4, s1
	#APP
	vse32.v	v3, (a3)

	#NO_APP
	add	a3, s5, s1
	#APP
	vse32.v	v7, (a3)

	#NO_APP
	add	a4, a4, s0
	add	a3, s0, a4
	add	s1, s1, t0
	bgeu	s9, a3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	mv	a5, a4
	bgeu	a4, s9, .LBB0_21
.LBB0_25:                               #   in Loop: Header=BB0_22 Depth=2
	slli	s10, a5, 2
	ld	a4, 288(sp)                     # 8-byte Folded Reload
	add	a4, a4, s10
	ld	s1, 272(sp)                     # 8-byte Folded Reload
	add	s1, s1, s10
	ld	a3, 280(sp)                     # 8-byte Folded Reload
	add	a3, a3, s10
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	fa4, 0(s7)
	flw	fa3, 0(s8)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v1, v0, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	#APP
	vse32.v	v1, (a3)

	#NO_APP
	add	a5, a5, s6
	add	a4, a4, s0
	add	s1, s1, s0
	add	a3, a3, s0
	bltu	a5, s9, .LBB0_26
	j	.LBB0_21
.LBB0_27:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	flw	fa4, 0(a4)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a3)
	flw	fa2, 144(sp)                    # 4-byte Folded Reload
	fmul.s	fa4, fa4, fa2
	flw	fa2, 472(sp)                    # 4-byte Folded Reload
	fmul.s	fa3, fa2, fa3
	flw	fa2, 140(sp)                    # 4-byte Folded Reload
	fmul.s	fa3, fa3, fa2
	fadd.s	fa4, fa3, fa4
	fsw	fa4, 0(a4)
	li	s0, 1024
	#APP
	vsetvli	s2, s0, e32, m1, ta, ma
	#NO_APP
	slli	s3, s2, 4
	slli	s1, s2, 2
	slli	a6, s2, 6
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	add	t4, s9, s1
	add	t5, s11, s1
	add	t6, ra, s1
	li	a7, 63
	ld	t0, 176(sp)                     # 8-byte Folded Reload
	ld	t1, 168(sp)                     # 8-byte Folded Reload
	ld	t2, 160(sp)                     # 8-byte Folded Reload
	ld	t3, 192(sp)                     # 8-byte Folded Reload
	flw	fa2, 40(sp)                     # 4-byte Folded Reload
	li	s6, 1025
	j	.LBB0_29
.LBB0_28:                               #   in Loop: Header=BB0_29 Depth=2
	addi	a7, a7, 1
	lui	a3, 32
	add	t3, t3, a3
	add	t2, t2, a3
	add	t1, t1, a3
	add	t0, t0, a3
	li	s0, 1024
	li	a3, 94
	beq	a7, a3, .LBB0_1
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #       Child Loop BB0_35 Depth 3
	li	a3, 0
	bltu	s0, s3, .LBB0_33
# %bb.30:                               #   in Loop: Header=BB0_29 Depth=2
	mv	s0, t3
.LBB0_31:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a4, s9, s0
	add	a5, t4, s0
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a4, a5, s1
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a4, a5, s1
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vle32.v	v4, (a4)

	#NO_APP
	add	a4, a5, s1
	#APP
	vle32.v	v5, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	add	a4, a5, s1
	#APP
	vle32.v	v7, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vle32.v	v8, (a4)

	#NO_APP
	add	a4, a5, s1
	#APP
	vle32.v	v9, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vle32.v	v10, (a4)

	#NO_APP
	add	a4, a5, s1
	#APP
	vle32.v	v11, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vle32.v	v12, (a4)

	#NO_APP
	add	a4, a5, s1
	#APP
	vle32.v	v13, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vle32.v	v14, (a4)

	#NO_APP
	#APP
	vle32.v	v15, (a5)

	#NO_APP
	flw	fa4, 0(s7)
	flw	fa3, 0(s8)
	add	a4, s11, s0
	add	a5, ra, s0
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v16, v0, fa4
	vfadd.vf	v16, v16, fa3

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5
	vfmul.vf	v17, v1, fa4
	vfadd.vf	v17, v17, fa3

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5
	vfmul.vf	v18, v2, fa4
	vfadd.vf	v18, v18, fa3

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5
	vfmul.vf	v19, v3, fa4
	vfadd.vf	v19, v19, fa3

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vf	v4, v4, fa5
	vfmul.vf	v20, v4, fa4
	vfadd.vf	v20, v20, fa3

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa1
	vfmul.vf	v5, v5, fa5
	vfmul.vf	v21, v5, fa4
	vfadd.vf	v21, v21, fa3

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vf	v6, v6, fa5
	vfmul.vf	v22, v6, fa4
	vfadd.vf	v22, v22, fa3

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa1
	vfmul.vf	v7, v7, fa5
	vfmul.vf	v23, v7, fa4
	vfadd.vf	v23, v23, fa3

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa1
	vfmul.vf	v8, v8, fa5
	vfmul.vf	v24, v8, fa4
	vfadd.vf	v24, v24, fa3

	#NO_APP
	#APP
	vfsub.vf	v9, v9, fa1
	vfmul.vf	v9, v9, fa5
	vfmul.vf	v25, v9, fa4
	vfadd.vf	v25, v25, fa3

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa1
	vfmul.vf	v10, v10, fa5
	vfmul.vf	v26, v10, fa4
	vfadd.vf	v26, v26, fa3

	#NO_APP
	#APP
	vfsub.vf	v11, v11, fa1
	vfmul.vf	v11, v11, fa5
	vfmul.vf	v27, v11, fa4
	vfadd.vf	v27, v27, fa3

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa1
	vfmul.vf	v12, v12, fa5
	vfmul.vf	v28, v12, fa4
	vfadd.vf	v28, v28, fa3

	#NO_APP
	#APP
	vfsub.vf	v13, v13, fa1
	vfmul.vf	v13, v13, fa5
	vfmul.vf	v29, v13, fa4
	vfadd.vf	v29, v29, fa3

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa1
	vfmul.vf	v14, v14, fa5
	vfmul.vf	v30, v14, fa4
	vfadd.vf	v30, v30, fa3

	#NO_APP
	#APP
	vfsub.vf	v15, v15, fa1
	vfmul.vf	v15, v15, fa5
	vfmul.vf	v31, v15, fa4
	vfadd.vf	v31, v31, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	add	a4, t5, s0
	#APP
	vse32.v	v16, (a5)

	#NO_APP
	add	a5, t6, s0
	#APP
	vse32.v	v1, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v17, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v18, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v3, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v19, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v4, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v20, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v5, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v21, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v6, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v22, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v7, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v23, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v8, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v24, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v9, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v25, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v10, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v26, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v11, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v27, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v12, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v28, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v13, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v29, (a5)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v14, (a4)

	#NO_APP
	add	a4, a4, s1
	#APP
	vse32.v	v30, (a5)

	#NO_APP
	#APP
	vse32.v	v15, (a4)

	#NO_APP
	add	a5, a5, s1
	#APP
	vse32.v	v31, (a5)

	#NO_APP
	add	a3, a3, s3
	add	a4, s3, a3
	add	s0, s0, a6
	bltu	a4, s6, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_29 Depth=2
	li	s4, 1024
	li	a4, 1023
	bltu	a4, a3, .LBB0_28
	j	.LBB0_34
.LBB0_33:                               #   in Loop: Header=BB0_29 Depth=2
	li	s4, 1024
.LBB0_34:                               #   in Loop: Header=BB0_29 Depth=2
	slli	a5, a3, 2
	add	a4, t2, a5
	add	s0, t1, a5
	add	a5, a5, t0
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	fa4, 0(s7)
	flw	fa3, 0(s8)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v1, v0, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a3, a3, s2
	add	a4, a4, s1
	add	s0, s0, s1
	add	a5, a5, s1
	bltu	a3, s4, .LBB0_35
	j	.LBB0_28
.LBB0_36:
	ld	ra, 584(sp)                     # 8-byte Folded Reload
	ld	s0, 576(sp)                     # 8-byte Folded Reload
	ld	s1, 568(sp)                     # 8-byte Folded Reload
	ld	s2, 560(sp)                     # 8-byte Folded Reload
	ld	s3, 552(sp)                     # 8-byte Folded Reload
	ld	s4, 544(sp)                     # 8-byte Folded Reload
	ld	s5, 536(sp)                     # 8-byte Folded Reload
	ld	s6, 528(sp)                     # 8-byte Folded Reload
	ld	s7, 520(sp)                     # 8-byte Folded Reload
	ld	s8, 512(sp)                     # 8-byte Folded Reload
	ld	s9, 504(sp)                     # 8-byte Folded Reload
	ld	s10, 496(sp)                    # 8-byte Folded Reload
	ld	s11, 488(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 592
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
