	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -464
	sd	ra, 456(sp)                     # 8-byte Folded Spill
	sd	s0, 448(sp)                     # 8-byte Folded Spill
	sd	s1, 440(sp)                     # 8-byte Folded Spill
	sd	s2, 432(sp)                     # 8-byte Folded Spill
	sd	s3, 424(sp)                     # 8-byte Folded Spill
	sd	s4, 416(sp)                     # 8-byte Folded Spill
	sd	s5, 408(sp)                     # 8-byte Folded Spill
	sd	s6, 400(sp)                     # 8-byte Folded Spill
	sd	s7, 392(sp)                     # 8-byte Folded Spill
	sd	s8, 384(sp)                     # 8-byte Folded Spill
	sd	s9, 376(sp)                     # 8-byte Folded Spill
	sd	s10, 368(sp)                    # 8-byte Folded Spill
	sd	s11, 360(sp)                    # 8-byte Folded Spill
	sd	a7, 168(sp)                     # 8-byte Folded Spill
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	mv	s10, a1
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	li	a3, 0
	li	a5, 0
	li	a6, 0
	li	a1, 2
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	ld	s1, 480(sp)
	ld	a1, 472(sp)
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a1, 464(sp)
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	li	ra, 1024
	fmv.w.x	fa1, zero
	li	s9, 1025
	lui	a1, 260096
	fmv.w.x	fa0, a1
	lui	a1, 229376
	fmv.w.x	fa2, a1
	sd	s1, 120(sp)                     # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	mv	s1, a4
	mv	s0, s10
	mv	a2, a0
	sd	a4, 288(sp)                     # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 92(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a7, 16(sp)                      # 8-byte Folded Reload
	addiw	a6, a7, 2
	ld	a5, 56(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 2
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	lui	a4, 2
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	add	a2, a2, a4
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	add	s0, s0, a4
	ld	s1, 48(sp)                      # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a4
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a4, 288(sp)                     # 8-byte Folded Reload
	li	a0, 29
	bltu	a0, a7, .LBB0_30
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
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	s1, 48(sp)                      # 8-byte Folded Spill
	mv	t6, s1
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	mv	a3, s0
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	sd	a5, 344(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v24
	vfmv.f.s	fa4, v26
	vfmv.f.s	fa3, v28
	vfmv.f.s	fa2, v30

	#NO_APP
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	ld	a5, 344(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	lui	s0, 1
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a2, a2, s0
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	add	a3, a3, s0
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	t6, 152(sp)                     # 8-byte Folded Reload
	add	t6, t6, s0
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	sd	a5, 344(sp)                     # 8-byte Folded Spill
	beq	a5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	t3, ra, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa1
	vfmv.s.f	v26, fa1
	vfmv.s.f	v28, fa1
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	t4, t3, 4
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	add	s0, a0, a1
	slli	s8, t3, 2
	sd	t6, 152(sp)                     # 8-byte Folded Spill
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	bgeu	t4, s9, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s1, 0
	slli	a1, t3, 1
	add	t2, s8, t3
	slli	t1, t3, 3
	li	a0, 10
	mul	s2, t3, a0
	li	a0, 11
	mul	s6, t3, a0
	sub	s11, t4, s8
	li	a0, 13
	mul	a6, t3, a0
	sub	s3, t4, t3
	slli	a0, t3, 6
	add	a7, a1, t3
	sub	t0, t1, a1
	sub	t5, t1, t3
	sd	t1, 320(sp)                     # 8-byte Folded Spill
	add	t1, t1, t3
	sd	t4, 336(sp)                     # 8-byte Folded Spill
	sd	a1, 328(sp)                     # 8-byte Folded Spill
	sub	s5, t4, a1
	add	t6, t6, a0
	add	a1, a3, a0
	add	s7, a2, a0
	slli	t2, t2, 2
	sd	t2, 240(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 2
	sd	s2, 232(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 2
	sd	s6, 224(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 2
	sd	s11, 216(sp)                    # 8-byte Folded Spill
	slli	a6, a6, 2
	sd	a6, 304(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 208(sp)                     # 8-byte Folded Spill
	slli	t0, t0, 2
	sd	t0, 200(sp)                     # 8-byte Folded Spill
	slli	t5, t5, 2
	sd	t5, 192(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	sd	t1, 184(sp)                     # 8-byte Folded Spill
	slli	a6, s5, 2
	slli	t0, s3, 2
	sd	t3, 248(sp)                     # 8-byte Folded Spill
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	sd	s0, 296(sp)                     # 8-byte Folded Spill
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s1, s1, 1
	lui	a0, 32
	ld	t6, 272(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	s7, 256(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	li	a0, 32
	beq	s1, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a2, 0
	li	a0, 0
	sd	s7, 256(sp)                     # 8-byte Folded Spill
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	mv	t3, a1
	sd	t6, 272(sp)                     # 8-byte Folded Spill
	ld	s6, 240(sp)                     # 8-byte Folded Reload
	ld	s11, 232(sp)                    # 8-byte Folded Reload
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	ld	a7, 216(sp)                     # 8-byte Folded Reload
	ld	t2, 208(sp)                     # 8-byte Folded Reload
	ld	t1, 200(sp)                     # 8-byte Folded Reload
	ld	s5, 192(sp)                     # 8-byte Folded Reload
	ld	s3, 184(sp)                     # 8-byte Folded Reload
	sd	s1, 352(sp)                     # 8-byte Folded Spill
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	s0, s1, 17
	ld	a5, 344(sp)                     # 8-byte Folded Reload
	slli	a5, a5, 12
	slli	s1, a0, 2
	ld	a3, 328(sp)                     # 8-byte Folded Reload
	slli	a3, a3, 2
	ld	s4, 280(sp)                     # 8-byte Folded Reload
	add	s4, s4, s0
	add	a0, a5, s1
	mv	ra, s10
	add	s10, s10, s0
	add	a1, a5, s1
	add	s4, s4, a0
	add	s10, s10, a1
	#APP
	vle32.v	v0, (s4)
	vle32.v	v2, (s10)

	#NO_APP
	add	a0, s4, s8
	add	a1, s10, s8
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a1)

	#NO_APP
	add	a0, s4, a3
	add	a1, s10, a3
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a1)

	#NO_APP
	add	a0, s4, t2
	add	a1, s10, t2
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a1)

	#NO_APP
	slli	a0, s8, 2
	add	s0, s0, a4
	add	a1, a5, s1
	ld	a4, 296(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a4)
	add	s9, s0, a1
	add	a1, s9, s8
	add	a4, s4, a0
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s9)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a1)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, s10, a0
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, s4, s6
	add	a4, s10, s6
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a4)

	#NO_APP
	add	a3, a3, s9
	add	a1, s9, t2
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a3)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, s4, t1
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (a1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, s10, t1
	#APP
	vle32.v	v8, (a3)
	vle32.v	v10, (a1)

	#NO_APP
	add	a1, s4, s5
	add	a3, s10, s5
	#APP
	vle32.v	v12, (a1)
	vle32.v	v14, (a3)

	#NO_APP
	ld	a1, 320(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	add	a0, a0, s9
	add	a3, s9, s6
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a0)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s4, a1
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a3)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, s10, a1
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a3)

	#NO_APP
	add	a0, s4, s3
	add	a3, s10, s3
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a3)

	#NO_APP
	add	a0, s9, t1
	add	a3, s9, s5
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a0)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s4, s11
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (a3)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, s10, s11
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a3)

	#NO_APP
	add	a0, s4, s2
	add	a3, s10, s2
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a3)

	#NO_APP
	mv	t4, t6
	mv	s0, t3
	mv	t5, s7
	ld	a5, 336(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	add	a1, a1, s9
	add	a0, s9, s3
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a1)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, s4, a7
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a0)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s10, a7
	#APP
	vle32.v	v0, (a1)
	vle32.v	v2, (a0)

	#NO_APP
	ld	a3, 304(sp)                     # 8-byte Folded Reload
	add	a0, s4, a3
	add	a1, s10, a3
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a1)

	#NO_APP
	add	a0, s9, s11
	add	a1, s9, s2
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a0)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s4, a6
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (a1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, s10, a6
	add	s4, s4, t0
	add	s10, s10, t0
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a1)

	#NO_APP
	add	a0, s9, a7
	add	a1, s9, a3
	#APP
	vle32.v	v12, (s4)
	vle32.v	v14, (s10)

	#NO_APP
	ld	s1, 352(sp)                     # 8-byte Folded Reload
	mv	s10, ra
	add	a3, s9, a6
	add	s9, s9, t0
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a0)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a1)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a3)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	ld	a3, 312(sp)                     # 8-byte Folded Reload
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (s9)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	li	s9, 1025
	ld	a4, 288(sp)                     # 8-byte Folded Reload
	add	a1, a5, a2
	add	t6, t6, a3
	add	t3, t3, a3
	add	s7, s7, a3
	mv	a0, a2
	bltu	a1, s9, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	ra, 1024
	li	a0, 1023
	ld	t3, 248(sp)                     # 8-byte Folded Reload
	bltu	a0, a2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t5)
	vle32.v	v2, (s0)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (t4)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a2, a2, t3
	add	t4, t4, s8
	add	s0, s0, s8
	add	t5, t5, s8
	bltu	a2, ra, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a7, t6
	mv	t0, a3
	mv	a0, a2
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s1, 0
	mv	a1, a7
	mv	a2, t0
	mv	a3, a0
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a2)

	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a1)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	s1, s1, t3
	add	a3, a3, s8
	add	a2, a2, s8
	add	a1, a1, s8
	bltu	s1, ra, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	lui	a1, 32
	add	a0, a0, a1
	add	t0, t0, a1
	add	a7, a7, a1
	li	a1, 32
	bne	a6, a1, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s0, 80(sp)                      # 8-byte Folded Reload
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	ld	s2, 8(sp)                       # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	a1, %pcrel_lo(.Lpcrel_hi0)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 92(sp)                     # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s2, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	li	ra, 1024
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	ld	t6, 336(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s0, 344(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a7, 352(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	li	s9, 1025
	beq	t1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s11, ra, e32, m2, ta, ma
	#NO_APP
	slli	s4, t1, 2
	slli	s7, s11, 4
	ld	s3, 168(sp)                     # 8-byte Folded Reload
	add	s3, s3, s4
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	add	s5, s5, s4
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	slli	a4, s11, 2
	sd	a7, 352(sp)                     # 8-byte Folded Spill
	sd	s0, 344(sp)                     # 8-byte Folded Spill
	sd	t6, 336(sp)                     # 8-byte Folded Spill
	bgeu	s7, s9, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	t2, 0
	slli	s9, s11, 6
	add	t3, a7, s9
	add	t4, s0, s9
	add	t5, t6, s9
	mv	s6, s0
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	t2, t2, 1
	lui	a0, 32
	add	a7, a7, a0
	add	s6, s6, a0
	add	t6, t6, a0
	add	t3, t3, a0
	add	t4, t4, a0
	add	t5, t5, a0
	li	a0, 32
	beq	t2, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	s1, 0
	mv	a0, t5
	mv	a2, t4
	mv	s0, t3
	mv	a3, t6
	mv	a5, s6
	mv	ra, a7
	li	t0, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a1, s0
	mv	s2, a2
	mv	a6, a0
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a5)

	#NO_APP
	add	a0, a3, a4
	add	a2, a5, a4
	add	s8, ra, a4
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a2)

	#NO_APP
	add	a0, a0, a4
	add	a2, a2, a4
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a2)

	#NO_APP
	add	s0, a0, a4
	add	a0, a2, a4
	#APP
	vle32.v	v12, (s0)
	vle32.v	v14, (a0)

	#NO_APP
	flw	fa5, 0(s3)
	flw	fa4, 0(s5)
	flw	fa3, 0(s4)
	add	s1, s1, s7
	add	a5, a5, s9
	add	a2, s8, a4
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (ra)

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa4
	vfadd.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa3
	vse32.v	v4, (s8)

	#NO_APP
	add	s8, s7, s1
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (a0)

	#NO_APP
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v4, (s0)
	vle32.v	v6, (a0)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa4
	vfadd.vf	v10, v10, fa5
	vfmul.vf	v10, v10, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, a4
	#APP
	vfmul.vf	v14, v14, fa4
	vfadd.vf	v14, v14, fa5
	vfmul.vf	v14, v14, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa3
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, a4
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v8, (s0)
	vle32.v	v10, (a0)

	#NO_APP
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v12, (s0)
	vle32.v	v14, (a0)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a4
	#APP
	vfmul.vf	v6, v6, fa4
	vfadd.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa3
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, a4
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (a0)

	#NO_APP
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v4, (s0)
	vle32.v	v6, (a0)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa4
	vfadd.vf	v10, v10, fa5
	vfmul.vf	v10, v10, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, a4
	#APP
	vfmul.vf	v14, v14, fa4
	vfadd.vf	v14, v14, fa5
	vfmul.vf	v14, v14, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa3
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, a4
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v8, (s0)
	vle32.v	v10, (a0)

	#NO_APP
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v12, (s0)
	vle32.v	v14, (a0)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a4
	add	ra, ra, s9
	#APP
	vfmul.vf	v6, v6, fa4
	vfadd.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa3
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, a4
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (a0)

	#NO_APP
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v4, (s0)
	vle32.v	v6, (a0)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa4
	vfadd.vf	v10, v10, fa5
	vfmul.vf	v10, v10, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, a4
	#APP
	vfmul.vf	v14, v14, fa4
	vfadd.vf	v14, v14, fa5
	vfmul.vf	v14, v14, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa3
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, a4
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v8, (s0)
	vle32.v	v10, (a0)

	#NO_APP
	add	s0, s0, a4
	add	a0, a0, a4
	#APP
	vle32.v	v12, (s0)
	vle32.v	v14, (a0)

	#NO_APP
	add	a0, a2, a4
	add	s0, a0, a4
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s0, a4
	#APP
	vfmul.vf	v6, v6, fa4
	vfadd.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa3
	vse32.v	v4, (a0)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa4
	vfadd.vf	v10, v10, fa5
	vfmul.vf	v10, v10, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (s0)

	#NO_APP
	#APP
	vfmul.vf	v14, v14, fa4
	vfadd.vf	v14, v14, fa5
	vfmul.vf	v14, v14, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa3
	vse32.v	v12, (a2)

	#NO_APP
	add	a3, a3, s9
	add	s0, a1, s9
	add	a2, s2, s9
	add	a0, a6, s9
	bltu	s8, t0, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	ra, 1024
	li	a0, 1023
	bltu	a0, s1, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a6)
	vle32.v	v2, (s2)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a1)

	#NO_APP
	add	s1, s1, s11
	add	a1, a1, a4
	add	s2, s2, a4
	add	a6, a6, a4
	bltu	s1, ra, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	a0, t6
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a5, 0
	mv	a1, a7
	mv	a2, s0
	mv	a3, a0
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a2)

	#NO_APP
	flw	fa5, 0(s3)
	flw	fa4, 0(s5)
	flw	fa3, 0(s4)
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a1)

	#NO_APP
	add	a5, a5, s11
	add	a3, a3, a4
	add	a2, a2, a4
	add	a1, a1, a4
	bltu	a5, ra, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a1, 32
	add	a0, a0, a1
	add	s0, s0, a1
	add	a7, a7, a1
	li	a1, 32
	bne	a6, a1, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 456(sp)                     # 8-byte Folded Reload
	ld	s0, 448(sp)                     # 8-byte Folded Reload
	ld	s1, 440(sp)                     # 8-byte Folded Reload
	ld	s2, 432(sp)                     # 8-byte Folded Reload
	ld	s3, 424(sp)                     # 8-byte Folded Reload
	ld	s4, 416(sp)                     # 8-byte Folded Reload
	ld	s5, 408(sp)                     # 8-byte Folded Reload
	ld	s6, 400(sp)                     # 8-byte Folded Reload
	ld	s7, 392(sp)                     # 8-byte Folded Reload
	ld	s8, 384(sp)                     # 8-byte Folded Reload
	ld	s9, 376(sp)                     # 8-byte Folded Reload
	ld	s10, 368(sp)                    # 8-byte Folded Reload
	ld	s11, 360(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 464
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
