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
	mv	s9, a4
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	li	s1, 0
	li	t0, 0
	li	a7, 0
	li	a2, 2
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	ld	a6, 480(sp)
	ld	a2, 472(sp)
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	ld	a2, 464(sp)
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	li	s5, 1024
	fmv.w.x	fa1, zero
	li	s6, 1025
	lui	a2, 260096
	fmv.w.x	fa0, a2
	lui	a2, 229376
	fmv.w.x	fa2, a2
	sd	a6, 120(sp)                     # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	mv	a2, a4
	mv	a3, a1
	mv	a5, a0
	sd	a4, 352(sp)                     # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 92(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	addiw	a7, a6, 2
	ld	t0, 56(sp)                      # 8-byte Folded Reload
	addi	t0, t0, 2
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	lui	a4, 2
	ld	a5, 24(sp)                      # 8-byte Folded Reload
	add	a5, a5, a4
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	add	a3, a3, a4
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	add	a2, a2, a4
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a4
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	li	s6, 1025
	li	a0, 29
	bltu	a0, a6, .LBB0_30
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
	sd	a7, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	slli	a0, s1, 3
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	mv	t3, a2
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	mv	a2, a5
	sd	t0, 56(sp)                      # 8-byte Folded Spill
	mv	s4, t0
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
	addi	s4, s4, 1
	lui	a5, 1
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	add	a3, a3, a5
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	t3, a0, a5
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	beq	s4, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s0, s5, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa1
	vfmv.s.f	v26, fa1
	vfmv.s.f	v28, fa1
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	a1, s0, 4
	slli	a5, s4, 2
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	sd	a5, 128(sp)                     # 8-byte Folded Spill
	add	t2, a0, a5
	slli	ra, s0, 2
	sd	t3, 152(sp)                     # 8-byte Folded Spill
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	bgeu	a1, s6, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s1, 0
	slli	s8, s0, 1
	add	t4, ra, s0
	slli	s2, s0, 3
	li	a0, 10
	mul	a4, s0, a0
	li	a0, 11
	mul	s10, s0, a0
	sub	s11, a1, ra
	li	a0, 13
	mul	a6, s0, a0
	sub	s3, a1, s0
	slli	a5, s0, 6
	add	a7, s8, s0
	sub	t0, s2, s8
	sub	t1, s2, s0
	sd	s2, 328(sp)                     # 8-byte Folded Spill
	add	s2, s2, s0
	sd	a1, 336(sp)                     # 8-byte Folded Spill
	sub	s5, a1, s8
	add	t6, t3, a5
	add	t3, a3, a5
	add	s7, a2, a5
	slli	t4, t4, 2
	sd	t4, 248(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 2
	sd	a4, 240(sp)                     # 8-byte Folded Spill
	slli	s10, s10, 2
	sd	s10, 320(sp)                    # 8-byte Folded Spill
	slli	s11, s11, 2
	sd	s11, 232(sp)                    # 8-byte Folded Spill
	slli	a6, a6, 2
	sd	a6, 224(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 216(sp)                     # 8-byte Folded Spill
	slli	t0, t0, 2
	sd	t0, 208(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	sd	t1, 200(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 2
	sd	s2, 192(sp)                     # 8-byte Folded Spill
	slli	s5, s5, 2
	sd	s5, 184(sp)                     # 8-byte Folded Spill
	slli	s3, s3, 2
	sd	s3, 312(sp)                     # 8-byte Folded Spill
	sd	s0, 256(sp)                     # 8-byte Folded Spill
	sd	t2, 304(sp)                     # 8-byte Folded Spill
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s1, s1, 1
	lui	a0, 32
	ld	t6, 280(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t3, 272(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	li	a0, 32
	beq	s1, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	t2, 0
	li	a0, 0
	sd	s7, 264(sp)                     # 8-byte Folded Spill
	sd	t3, 272(sp)                     # 8-byte Folded Spill
	sd	t6, 280(sp)                     # 8-byte Folded Spill
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	ld	a6, 240(sp)                     # 8-byte Folded Reload
	ld	t0, 232(sp)                     # 8-byte Folded Reload
	ld	t1, 224(sp)                     # 8-byte Folded Reload
	ld	s2, 216(sp)                     # 8-byte Folded Reload
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	ld	s10, 192(sp)                    # 8-byte Folded Reload
	ld	a7, 184(sp)                     # 8-byte Folded Reload
	sd	s1, 344(sp)                     # 8-byte Folded Spill
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a1, s1, 17
	slli	a3, s4, 12
	slli	s0, a0, 2
	slli	a4, s8, 2
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	add	s6, s6, a1
	add	a0, a3, s0
	mv	s1, s8
	mv	s8, s4
	ld	s4, 296(sp)                     # 8-byte Folded Reload
	add	s4, s4, a1
	add	a2, a3, s0
	add	s6, s6, a0
	add	s4, s4, a2
	#APP
	vle32.v	v0, (s6)
	vle32.v	v2, (s4)

	#NO_APP
	add	a0, s6, ra
	add	a2, s4, ra
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a2)

	#NO_APP
	add	a0, s6, a4
	add	a2, s4, a4
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a2)

	#NO_APP
	add	a0, s6, s2
	add	a2, s4, s2
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a2)

	#NO_APP
	slli	a0, ra, 2
	add	a1, a1, s9
	add	a3, a3, s0
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a2)
	add	s9, a1, a3
	add	a1, s9, ra
	add	a2, s6, a0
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
	add	a1, s4, a0
	#APP
	vle32.v	v0, (a2)
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, s6, s11
	add	a2, s4, s11
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a2)

	#NO_APP
	add	a4, a4, s9
	add	a1, s9, s2
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a4)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a2, s6, s5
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
	add	a1, s4, s5
	#APP
	vle32.v	v8, (a2)
	vle32.v	v10, (a1)

	#NO_APP
	add	a1, s6, s3
	add	a2, s4, s3
	#APP
	vle32.v	v12, (a1)
	vle32.v	v14, (a2)

	#NO_APP
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	slli	a2, a2, 2
	add	a0, a0, s9
	add	a1, s9, s11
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
	add	a0, s6, a2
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
	add	a1, s4, a2
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a1)

	#NO_APP
	add	a0, s6, s10
	add	a1, s4, s10
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a1)

	#NO_APP
	add	a0, s9, s5
	add	a1, s9, s3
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
	add	a0, s6, a6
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
	add	a1, s4, a6
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a1)

	#NO_APP
	ld	a3, 320(sp)                     # 8-byte Folded Reload
	add	a0, s6, a3
	add	a1, s4, a3
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a1)

	#NO_APP
	mv	t4, t6
	mv	a1, t3
	mv	t5, s7
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	add	t2, t2, s0
	add	a2, a2, s9
	add	a0, s9, s10
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a2, s6, t0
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
	add	a0, s4, t0
	#APP
	vle32.v	v0, (a2)
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, s6, t1
	add	a2, s4, t1
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a2)

	#NO_APP
	add	a0, s9, a6
	add	a2, s9, a3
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
	add	a0, s6, a7
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (a2)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a2, s4, a7
	ld	a4, 312(sp)                     # 8-byte Folded Reload
	add	s6, s6, a4
	add	s4, s4, a4
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a2)

	#NO_APP
	add	a0, s9, t0
	add	a2, s9, t1
	#APP
	vle32.v	v12, (s6)
	vle32.v	v14, (s4)

	#NO_APP
	mv	s4, s8
	mv	s8, s1
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	li	s6, 1025
	add	a3, s9, a7
	add	s9, s9, a4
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
	vse32.v	v4, (a2)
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
	ld	s9, 352(sp)                     # 8-byte Folded Reload
	add	a2, s0, t2
	add	t6, t6, a5
	add	t3, t3, a5
	add	s7, s7, a5
	mv	a0, t2
	bltu	a2, s6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s5, 1024
	li	a0, 1023
	ld	s0, 256(sp)                     # 8-byte Folded Reload
	bltu	a0, t2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t5)
	vle32.v	v2, (a1)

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
	add	t2, t2, s0
	add	t4, t4, ra
	add	a1, a1, ra
	add	t5, t5, ra
	bltu	t2, s5, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a7, t3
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
	flw	fa5, 0(t2)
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
	add	s1, s1, s0
	add	a3, a3, ra
	add	a2, a2, ra
	add	a1, a1, ra
	bltu	s1, s5, .LBB0_13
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
	li	s8, 1025
	ld	s2, 80(sp)                      # 8-byte Folded Reload
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 8(sp)                       # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s2)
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
	addi	s2, s2, 4
	bne	s1, s3, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a6, 72(sp)                      # 8-byte Folded Reload
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	t0, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a6, 344(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	li	s5, 1024
	beq	t1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s5, s5, e32, m4, ta, ma
	#NO_APP
	slli	s4, t1, 2
	slli	s6, s5, 3
	ld	s10, 168(sp)                    # 8-byte Folded Reload
	add	s10, s10, s4
	ld	s11, 160(sp)                    # 8-byte Folded Reload
	add	s11, s11, s4
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	slli	a4, s5, 2
	sd	a6, 344(sp)                     # 8-byte Folded Spill
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	li	t2, 0
	bgeu	s6, s8, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	slli	s7, s5, 5
	add	t3, a6, s7
	add	t4, s0, s7
	add	t5, t0, s7
	mv	t6, t0
	mv	s2, s0
	mv	s3, a6
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	t2, t2, 1
	lui	a0, 32
	add	s3, s3, a0
	add	s2, s2, a0
	add	t6, t6, a0
	add	t3, t3, a0
	add	t4, t4, a0
	add	t5, t5, a0
	ld	s9, 352(sp)                     # 8-byte Folded Reload
	li	a0, 32
	beq	t2, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	a0, 0
	mv	s1, t5
	mv	a5, t4
	mv	a2, t3
	mv	a1, t6
	mv	s0, s2
	mv	a3, s3
	li	a7, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s9, a2
	mv	ra, a5
	mv	a6, s1
	#APP
	vle32.v	v0, (a1)
	vle32.v	v4, (s0)

	#NO_APP
	add	a2, a1, a4
	add	a5, s0, a4
	add	s8, a3, a4
	#APP
	vle32.v	v8, (a2)
	vle32.v	v12, (a5)

	#NO_APP
	add	a2, a2, a4
	add	a5, a5, a4
	#APP
	vle32.v	v16, (a2)
	vle32.v	v20, (a5)

	#NO_APP
	add	a2, a2, a4
	add	a5, a5, a4
	#APP
	vle32.v	v24, (a2)
	vle32.v	v28, (a5)

	#NO_APP
	flw	fa5, 0(s10)
	flw	fa4, 0(s11)
	flw	fa3, 0(s4)
	add	a0, a0, s6
	add	s0, s0, s7
	add	s1, s8, a4
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a3)

	#NO_APP
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (s8)

	#NO_APP
	add	s8, s6, a0
	add	a2, a2, a4
	add	a5, a5, a4
	#APP
	vle32.v	v0, (a2)
	vle32.v	v4, (a5)

	#NO_APP
	add	a2, a2, a4
	add	a5, a5, a4
	#APP
	vle32.v	v8, (a2)
	vle32.v	v12, (a5)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa4
	vfadd.vf	v20, v20, fa5
	vfmul.vf	v20, v20, fa2
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (s1)

	#NO_APP
	add	s1, s1, a4
	#APP
	vfmul.vf	v28, v28, fa4
	vfadd.vf	v28, v28, fa5
	vfmul.vf	v28, v28, fa2
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa3
	vse32.v	v24, (s1)

	#NO_APP
	add	s1, s1, a4
	add	a2, a2, a4
	add	a5, a5, a4
	#APP
	vle32.v	v16, (a2)
	vle32.v	v20, (a5)

	#NO_APP
	add	a2, a2, a4
	add	a5, a5, a4
	#APP
	vle32.v	v24, (a2)
	vle32.v	v28, (a5)

	#NO_APP
	add	a2, s1, a4
	add	a5, a2, a4
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, a5, a4
	add	a3, a3, s7
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a2)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa4
	vfadd.vf	v20, v20, fa5
	vfmul.vf	v20, v20, fa2
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (a5)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa4
	vfadd.vf	v28, v28, fa5
	vfmul.vf	v28, v28, fa2
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa3
	vse32.v	v24, (s1)

	#NO_APP
	add	a1, a1, s7
	add	a2, s9, s7
	add	a5, ra, s7
	add	s1, a6, s7
	bltu	s8, a7, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	s8, 1025
	li	a1, 1024
	li	a2, 1023
	bltu	a2, a0, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a6)
	vle32.v	v4, (ra)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s9)

	#NO_APP
	add	a0, a0, s5
	add	s9, s9, a4
	add	ra, ra, a4
	add	a6, a6, a4
	bltu	a0, a1, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	mv	a0, t0
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a5, 0
	mv	a1, a6
	mv	a2, s0
	mv	a3, a0
	li	s1, 1024
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (a2)

	#NO_APP
	flw	fa5, 0(s10)
	flw	fa4, 0(s11)
	flw	fa3, 0(s4)
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a1)

	#NO_APP
	add	a5, a5, s5
	add	a3, a3, a4
	add	a2, a2, a4
	add	a1, a1, a4
	bltu	a5, s1, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	t2, t2, 1
	lui	a1, 32
	add	a0, a0, a1
	add	s0, s0, a1
	add	a6, a6, a1
	li	a1, 32
	bne	t2, a1, .LBB0_27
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
