	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -448
	sd	ra, 440(sp)                     # 8-byte Folded Spill
	sd	s0, 432(sp)                     # 8-byte Folded Spill
	sd	s1, 424(sp)                     # 8-byte Folded Spill
	sd	s2, 416(sp)                     # 8-byte Folded Spill
	sd	s3, 408(sp)                     # 8-byte Folded Spill
	sd	s4, 400(sp)                     # 8-byte Folded Spill
	sd	s5, 392(sp)                     # 8-byte Folded Spill
	sd	s6, 384(sp)                     # 8-byte Folded Spill
	sd	s7, 376(sp)                     # 8-byte Folded Spill
	sd	s8, 368(sp)                     # 8-byte Folded Spill
	sd	s9, 360(sp)                     # 8-byte Folded Spill
	sd	s10, 352(sp)                    # 8-byte Folded Spill
	sd	s11, 344(sp)                    # 8-byte Folded Spill
	sd	a7, 152(sp)                     # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	li	t1, 0
	li	t0, 0
	li	a7, 0
	li	a2, 2
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	ld	a6, 464(sp)
	ld	a2, 456(sp)
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	ld	a2, 448(sp)
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	li	s0, 1024
	fmv.w.x	fa5, zero
	li	t4, 1025
	lui	t5, 32
	li	t6, 32
	lui	a2, 260096
	fmv.w.x	fa4, a2
	lui	a2, 229376
	fmv.w.x	fa3, a2
	mv	a2, a0
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a6, 56(sp)                      # 8-byte Folded Spill
	mv	s1, a4
	mv	a5, a1
	mv	a6, a0
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	sd	a4, 280(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	t2, 8(sp)                       # 8-byte Folded Reload
	addiw	a7, t2, 2
	ld	t0, 48(sp)                      # 8-byte Folded Reload
	addi	t0, t0, 2
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	a2, 2
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	add	a6, a6, a2
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	add	a5, a5, a2
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	add	s1, s1, a2
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	t1, 24(sp)                      # 8-byte Folded Reload
	addi	t1, t1, 1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	li	a0, 29
	bltu	a0, t2, .LBB0_30
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
                                        #     Child Loop BB0_16 Depth 2
                                        #     Child Loop BB0_19 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a7, 8(sp)                       # 8-byte Folded Spill
	sd	t1, 24(sp)                      # 8-byte Folded Spill
	slli	a0, t1, 3
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	mv	a1, s1
	sd	a5, 32(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	mv	a4, a6
	sd	t0, 48(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	a3, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	fsw	fa2, 0(a0)
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	fsw	fa1, 0(a0)
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	ld	t0, 336(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 1
	lui	a3, 1
	ld	a4, 120(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	add	a5, a5, a3
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	li	t4, 1025
	beq	t0, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s1, s0, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	a3, s1, 4
	sd	t0, 336(sp)                     # 8-byte Folded Spill
	slli	t0, t0, 2
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	sd	t0, 112(sp)                     # 8-byte Folded Spill
	add	t3, a0, t0
	slli	s10, s1, 2
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	sd	a5, 128(sp)                     # 8-byte Folded Spill
	sd	a4, 120(sp)                     # 8-byte Folded Spill
	bgeu	a3, t4, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s3, 0
	slli	s11, s1, 1
	add	t0, s10, s1
	slli	s5, s1, 3
	li	a0, 10
	mul	a7, s1, a0
	li	a0, 11
	mul	t2, s1, a0
	sub	s7, a3, s10
	li	a0, 13
	mul	t1, s1, a0
	sub	s9, a3, s1
	slli	a0, s1, 6
	add	a6, s11, s1
	sub	ra, s5, s11
	sub	s8, s5, s1
	sd	s5, 320(sp)                     # 8-byte Folded Spill
	add	s5, s5, s1
	sd	a3, 328(sp)                     # 8-byte Folded Spill
	sub	s6, a3, s11
	add	s2, a1, a0
	add	a5, a5, a0
	add	a1, a4, a0
	slli	t0, t0, 2
	sd	t0, 232(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 224(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 2
	sd	t2, 216(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
	sd	s7, 208(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	sd	t1, 200(sp)                     # 8-byte Folded Spill
	slli	a3, a6, 2
	slli	ra, ra, 2
	sd	ra, 192(sp)                     # 8-byte Folded Spill
	slli	s8, s8, 2
	sd	s8, 184(sp)                     # 8-byte Folded Spill
	slli	s5, s5, 2
	sd	s5, 176(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 2
	sd	s6, 304(sp)                     # 8-byte Folded Spill
	slli	s9, s9, 2
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s1, 240(sp)                     # 8-byte Folded Spill
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	sd	t3, 296(sp)                     # 8-byte Folded Spill
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s3, s3, 1
	lui	t5, 32
	ld	s2, 264(sp)                     # 8-byte Folded Reload
	add	s2, s2, t5
	ld	a5, 256(sp)                     # 8-byte Folded Reload
	add	a5, a5, t5
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	li	t6, 32
	beq	s3, t6, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	t4, 0
	li	a0, 0
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	mv	t5, a1
	sd	a5, 256(sp)                     # 8-byte Folded Spill
	mv	t6, a5
	sd	s2, 264(sp)                     # 8-byte Folded Spill
	ld	t2, 232(sp)                     # 8-byte Folded Reload
	ld	s7, 224(sp)                     # 8-byte Folded Reload
	ld	t1, 216(sp)                     # 8-byte Folded Reload
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	ld	ra, 200(sp)                     # 8-byte Folded Reload
	ld	s6, 192(sp)                     # 8-byte Folded Reload
	ld	s9, 184(sp)                     # 8-byte Folded Reload
	ld	a7, 176(sp)                     # 8-byte Folded Reload
	ld	t0, 168(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	s0, s3, 17
	ld	s1, 336(sp)                     # 8-byte Folded Reload
	slli	s1, s1, 12
	slli	a5, a0, 2
	slli	a6, s11, 2
	add	a4, a2, s0
	add	a1, s1, a5
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	add	a2, a2, s0
	add	a0, s1, a5
	add	a4, a4, a1
	add	a1, a2, a0
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a1)

	#NO_APP
	add	a0, a4, s10
	add	a2, a1, s10
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a2)

	#NO_APP
	add	a0, a4, a6
	add	a2, a1, a6
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a2)

	#NO_APP
	add	a0, a4, a3
	add	a2, a1, a3
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a2)

	#NO_APP
	mv	s8, a3
	slli	a3, s10, 2
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	add	a5, a5, s1
	ld	a2, 296(sp)                     # 8-byte Folded Reload
	flw	fa2, 0(a2)
	add	a0, a0, a5
	add	a5, a0, s10
	add	a2, a4, a3
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a0)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a5)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a5, a1, a3
	#APP
	vle32.v	v0, (a2)
	vle32.v	v2, (a5)

	#NO_APP
	add	a2, a4, t2
	add	a5, a1, t2
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (a5)

	#NO_APP
	add	a6, a6, a0
	add	a2, a0, s8
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a6)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a5, a4, s6
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (a2)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a2, a1, s6
	#APP
	vle32.v	v8, (a5)
	vle32.v	v10, (a2)

	#NO_APP
	add	a2, a4, s9
	add	a5, a1, s9
	#APP
	vle32.v	v12, (a2)
	vle32.v	v14, (a5)

	#NO_APP
	ld	a2, 320(sp)                     # 8-byte Folded Reload
	slli	a2, a2, 2
	add	a3, a3, a0
	add	a5, a0, t2
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a3)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, a4, a2
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a5)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a5, a1, a2
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a5)

	#NO_APP
	add	a3, a4, a7
	add	a5, a1, a7
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (a5)

	#NO_APP
	add	a3, a0, s6
	add	a5, a0, s9
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a3)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, a4, s7
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (a5)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a5, a1, s7
	#APP
	vle32.v	v8, (a3)
	vle32.v	v10, (a5)

	#NO_APP
	add	a3, a4, t1
	add	a5, a1, t1
	#APP
	vle32.v	v12, (a3)
	vle32.v	v14, (a5)

	#NO_APP
	mv	a6, s2
	mv	s4, t6
	mv	t3, t5
	ld	a5, 328(sp)                     # 8-byte Folded Reload
	add	t4, t4, a5
	add	a2, a2, a0
	add	a3, a0, a7
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a2, a4, s5
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a3)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, a1, s5
	#APP
	vle32.v	v0, (a2)
	vle32.v	v2, (a3)

	#NO_APP
	add	a2, a4, ra
	add	a3, a1, ra
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (a3)

	#NO_APP
	add	a2, a0, s7
	add	a3, a0, t1
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a2)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	add	s1, a4, a2
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (a3)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, a1, a2
	add	a4, a4, t0
	add	a1, a1, t0
	#APP
	vle32.v	v8, (s1)
	vle32.v	v10, (a3)

	#NO_APP
	add	s1, a0, s5
	add	a3, a0, ra
	#APP
	vle32.v	v12, (a4)
	vle32.v	v14, (a1)

	#NO_APP
	ld	a4, 312(sp)                     # 8-byte Folded Reload
	add	a1, a0, a2
	add	a0, a0, t0
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s1)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a3)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	mv	a3, s8
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a1)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (a0)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, a5, t4
	add	s2, s2, a4
	add	t6, t6, a4
	add	t5, t5, a4
	mv	a0, t4
	li	a5, 1025
	bltu	a1, a5, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s0, 1024
	li	a0, 1023
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	bltu	a0, t4, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t3)
	vle32.v	v2, (s4)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a6)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	t4, t4, s1
	add	a6, a6, s10
	add	s4, s4, s10
	add	t3, t3, s10
	bltu	t4, s0, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a7, a1
	mv	t0, a5
	mv	a0, a4
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a5, 0
	mv	a1, a7
	mv	a3, t0
	mv	a4, a0
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a3)

	#NO_APP
	flw	fa2, 0(t3)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a1)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a5, a5, s1
	add	a4, a4, s10
	add	a3, a3, s10
	add	a1, a1, s10
	bltu	a5, s0, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	a0, a0, t5
	add	t0, t0, t5
	add	a7, a7, t5
	bne	a6, t6, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	ld	a4, 0(sp)                       # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a0)
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a2)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	t1, 64(sp)                      # 8-byte Folded Reload
	ld	s6, 32(sp)                      # 8-byte Folded Reload
	ld	a6, 40(sp)                      # 8-byte Folded Reload
	ld	t0, 48(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	addi	t0, t0, 1
	lui	a0, 1
	add	a6, a6, a0
	ld	s6, 328(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	t1, 336(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	li	t4, 1025
	beq	t0, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	a7, s0, e32, m4, ta, ma
	#NO_APP
	slli	s9, t0, 2
	slli	s10, a7, 3
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	add	t3, t3, s9
	ld	s8, 144(sp)                     # 8-byte Folded Reload
	add	s8, s8, s9
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	slli	a5, a7, 2
	sd	t1, 336(sp)                     # 8-byte Folded Spill
	sd	s6, 328(sp)                     # 8-byte Folded Spill
	li	t2, 0
	bgeu	s10, t4, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	slli	s11, a7, 5
	add	t4, t1, s11
	add	s2, s6, s11
	add	s4, a6, s11
	mv	s5, a6
	mv	s7, t1
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	t2, t2, 1
	lui	t5, 32
	add	s7, s7, t5
	add	s6, s6, t5
	add	s5, s5, t5
	add	t4, t4, t5
	add	s2, s2, t5
	add	s4, s4, t5
	li	t6, 32
	beq	t2, t6, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	s1, 0
	mv	a2, s4
	mv	a3, s2
	mv	s0, t4
	mv	a1, s5
	mv	a4, s6
	mv	a0, s7
	li	s3, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t6, s0
	mv	ra, a3
	mv	t1, a2
	#APP
	vle32.v	v0, (a1)
	vle32.v	v4, (a4)

	#NO_APP
	add	a2, a1, a5
	add	a3, a4, a5
	add	t5, a0, a5
	#APP
	vle32.v	v8, (a2)
	vle32.v	v12, (a3)

	#NO_APP
	add	a2, a2, a5
	add	a3, a3, a5
	#APP
	vle32.v	v16, (a2)
	vle32.v	v20, (a3)

	#NO_APP
	add	a2, a2, a5
	add	a3, a3, a5
	#APP
	vle32.v	v24, (a2)
	vle32.v	v28, (a3)

	#NO_APP
	flw	fa2, 0(t3)
	flw	fa1, 0(s8)
	flw	fa0, 0(s9)
	add	s1, s1, s10
	add	a4, a4, s11
	add	s0, t5, a5
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a0)

	#NO_APP
	#APP
	vfmul.vf	v12, v12, fa1
	vfadd.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa3
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (t5)

	#NO_APP
	add	t5, s10, s1
	add	a2, a2, a5
	add	a3, a3, a5
	#APP
	vle32.v	v0, (a2)
	vle32.v	v4, (a3)

	#NO_APP
	add	a2, a2, a5
	add	a3, a3, a5
	#APP
	vle32.v	v8, (a2)
	vle32.v	v12, (a3)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa1
	vfadd.vf	v20, v20, fa2
	vfmul.vf	v20, v20, fa3
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (s0)

	#NO_APP
	add	s0, s0, a5
	#APP
	vfmul.vf	v28, v28, fa1
	vfadd.vf	v28, v28, fa2
	vfmul.vf	v28, v28, fa3
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa0
	vse32.v	v24, (s0)

	#NO_APP
	add	s0, s0, a5
	add	a2, a2, a5
	add	a3, a3, a5
	#APP
	vle32.v	v16, (a2)
	vle32.v	v20, (a3)

	#NO_APP
	add	a2, a2, a5
	add	a3, a3, a5
	#APP
	vle32.v	v24, (a2)
	vle32.v	v28, (a3)

	#NO_APP
	add	a2, s0, a5
	add	a3, a2, a5
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s0)

	#NO_APP
	add	s0, a3, a5
	add	a0, a0, s11
	#APP
	vfmul.vf	v12, v12, fa1
	vfadd.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa3
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a2)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa1
	vfadd.vf	v20, v20, fa2
	vfmul.vf	v20, v20, fa3
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (a3)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa1
	vfadd.vf	v28, v28, fa2
	vfmul.vf	v28, v28, fa3
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa0
	vse32.v	v24, (s0)

	#NO_APP
	add	a1, a1, s11
	add	s0, t6, s11
	add	a3, ra, s11
	add	a2, t1, s11
	bltu	t5, s3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	s0, 1024
	li	a0, 1023
	bltu	a0, s1, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t1)
	vle32.v	v4, (ra)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t6)

	#NO_APP
	add	s1, s1, a7
	add	t6, t6, a5
	add	ra, ra, a5
	add	t1, t1, a5
	bltu	s1, s0, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	mv	t4, s6
	mv	a0, a6
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s1, 0
	mv	a1, t1
	mv	a2, t4
	mv	a3, a0
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (a2)

	#NO_APP
	flw	fa2, 0(t3)
	flw	fa1, 0(s8)
	flw	fa0, 0(s9)
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a1)

	#NO_APP
	add	s1, s1, a7
	add	a3, a3, a5
	add	a2, a2, a5
	add	a1, a1, a5
	bltu	s1, s0, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	t2, t2, 1
	add	a0, a0, t5
	add	t4, t4, t5
	add	t1, t1, t5
	bne	t2, t6, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 440(sp)                     # 8-byte Folded Reload
	ld	s0, 432(sp)                     # 8-byte Folded Reload
	ld	s1, 424(sp)                     # 8-byte Folded Reload
	ld	s2, 416(sp)                     # 8-byte Folded Reload
	ld	s3, 408(sp)                     # 8-byte Folded Reload
	ld	s4, 400(sp)                     # 8-byte Folded Reload
	ld	s5, 392(sp)                     # 8-byte Folded Reload
	ld	s6, 384(sp)                     # 8-byte Folded Reload
	ld	s7, 376(sp)                     # 8-byte Folded Reload
	ld	s8, 368(sp)                     # 8-byte Folded Reload
	ld	s9, 360(sp)                     # 8-byte Folded Reload
	ld	s10, 352(sp)                    # 8-byte Folded Reload
	ld	s11, 344(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 448
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
