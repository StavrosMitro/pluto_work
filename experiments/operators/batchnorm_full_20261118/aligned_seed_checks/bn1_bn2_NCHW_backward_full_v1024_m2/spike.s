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
	addi	sp, sp, -368
	sd	ra, 360(sp)                     # 8-byte Folded Spill
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	sd	s1, 344(sp)                     # 8-byte Folded Spill
	sd	s2, 336(sp)                     # 8-byte Folded Spill
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	sd	s4, 320(sp)                     # 8-byte Folded Spill
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	sd	s6, 304(sp)                     # 8-byte Folded Spill
	sd	s7, 296(sp)                     # 8-byte Folded Spill
	sd	s8, 288(sp)                     # 8-byte Folded Spill
	sd	s9, 280(sp)                     # 8-byte Folded Spill
	sd	s10, 272(sp)                    # 8-byte Folded Spill
	sd	s11, 264(sp)                    # 8-byte Folded Spill
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	mv	t0, a0
	li	a0, 0
	li	t3, 0
	li	t1, 0
	li	a2, 2
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	ld	a6, 384(sp)
	ld	a2, 376(sp)
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	ld	a2, 368(sp)
	sd	a2, 152(sp)                     # 8-byte Folded Spill
	li	s1, 1024
	fmv.w.x	fa5, zero
	li	s2, 1025
	lui	t4, 32
	li	s5, 32
	lui	a2, 260096
	fmv.w.x	fa4, a2
	lui	a2, 229376
	fmv.w.x	fa3, a2
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	a3, a1
	mv	a6, t0
	sd	a4, 224(sp)                     # 8-byte Folded Spill
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	sd	t0, 208(sp)                     # 8-byte Folded Spill
	sd	a7, 160(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	t2, 16(sp)                      # 8-byte Folded Reload
	addiw	t1, t2, 2
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	addi	t3, t3, 2
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	lui	a2, 2
	ld	a6, 24(sp)                      # 8-byte Folded Reload
	add	a6, a6, a2
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	add	a3, a3, a2
	ld	a5, 48(sp)                      # 8-byte Folded Reload
	add	a5, a5, a2
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	li	a2, 29
	bltu	a2, t2, .LBB0_30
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
	sd	t1, 16(sp)                      # 8-byte Folded Spill
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	slli	a0, a0, 3
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	addi	a0, a0, 8
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	sd	a6, 24(sp)                      # 8-byte Folded Spill
	mv	s0, a6
	sd	t3, 56(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	fsw	fa2, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	fsw	fa1, 0(a0)
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	add	a5, a7, a3
	ld	a2, 152(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	ld	t3, 256(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1
	lui	a0, 1
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a3, 136(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	fsw	fa0, 0(a5)
	fsw	ft0, 0(a2)
	ld	a5, 144(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	li	s2, 1025
	beq	t3, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	a2, s1, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	s7, a2, 4
	sd	t3, 256(sp)                     # 8-byte Folded Spill
	slli	t3, t3, 2
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	sd	t3, 120(sp)                     # 8-byte Folded Spill
	add	s4, a0, t3
	slli	s8, a2, 2
	sd	a5, 144(sp)                     # 8-byte Folded Spill
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	bgeu	s7, s2, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	slli	s1, a2, 1
	add	s3, s8, a2
	slli	t3, a2, 3
	li	a0, 10
	mul	t5, a2, a0
	li	a0, 11
	mul	s9, a2, a0
	sub	s10, s7, s8
	li	a0, 13
	mul	a7, a2, a0
	sub	t2, s7, a2
	slli	t6, a2, 6
	add	t1, s1, a2
	sub	s11, t3, s1
	sub	ra, t3, a2
	sd	t3, 240(sp)                     # 8-byte Folded Spill
	add	t3, t3, a2
	sd	s1, 248(sp)                     # 8-byte Folded Spill
	sub	s6, s7, s1
	add	a5, a5, t6
	add	s2, a3, t6
	mv	a3, a5
	add	a5, s0, t6
	li	s0, 0
	slli	s3, s3, 2
	slli	t5, t5, 2
	slli	s9, s9, 2
	slli	s10, s10, 2
	slli	a7, a7, 2
	slli	t1, t1, 2
	slli	s11, s11, 2
	slli	ra, ra, 2
	slli	t3, t3, 2
	slli	s6, s6, 2
	slli	t2, t2, 2
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	sd	s4, 232(sp)                     # 8-byte Folded Spill
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s0, s0, 1
	lui	t4, 32
	ld	a3, 200(sp)                     # 8-byte Folded Reload
	add	a3, a3, t4
	ld	s2, 192(sp)                     # 8-byte Folded Reload
	add	s2, s2, t4
	ld	a5, 184(sp)                     # 8-byte Folded Reload
	add	a5, a5, t4
	li	s5, 32
	beq	s0, s5, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	s5, 0
	li	a0, 0
	sd	a5, 184(sp)                     # 8-byte Folded Spill
	mv	t4, a5
	sd	s2, 192(sp)                     # 8-byte Folded Spill
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	mv	t0, a3
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a2, s0, 17
	ld	a5, 256(sp)                     # 8-byte Folded Reload
	slli	a5, a5, 12
	mv	a6, s0
	slli	s0, a0, 2
	ld	s1, 248(sp)                     # 8-byte Folded Reload
	slli	s1, s1, 2
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	add	a1, a5, s0
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	add	a0, a5, s0
	add	a4, a4, a1
	add	a1, a3, a0
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a1)

	#NO_APP
	add	a0, a4, s8
	add	a3, a1, s8
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a3)

	#NO_APP
	add	a0, a4, s1
	add	a3, a1, s1
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a3)

	#NO_APP
	add	a0, a4, t1
	add	a3, a1, t1
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a3)

	#NO_APP
	slli	a3, s8, 2
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	add	a5, a5, s0
	mv	s0, a6
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	flw	fa2, 0(a2)
	add	a0, a0, a5
	add	a2, a0, s8
	add	a5, a4, a3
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
	vse32.v	v4, (a2)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a2, a1, a3
	#APP
	vle32.v	v0, (a5)
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a4, s3
	add	a5, a1, s3
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (a5)

	#NO_APP
	add	s1, s1, a0
	add	a2, a0, t1
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (s1)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a5, a4, s11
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
	add	a2, a1, s11
	#APP
	vle32.v	v8, (a5)
	vle32.v	v10, (a2)

	#NO_APP
	add	a2, a4, ra
	add	a5, a1, ra
	#APP
	vle32.v	v12, (a2)
	vle32.v	v14, (a5)

	#NO_APP
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	slli	a2, a2, 2
	add	a3, a3, a0
	add	a5, a0, s3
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
	add	a3, a4, t3
	add	a5, a1, t3
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (a5)

	#NO_APP
	add	a3, a0, s11
	add	a5, a0, ra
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
	add	a3, a4, t5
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
	add	a5, a1, t5
	#APP
	vle32.v	v8, (a3)
	vle32.v	v10, (a5)

	#NO_APP
	add	a3, a4, s9
	add	a5, a1, s9
	#APP
	vle32.v	v12, (a3)
	vle32.v	v14, (a5)

	#NO_APP
	mv	a6, t0
	mv	a3, s2
	mv	s4, t4
	add	s5, s5, s7
	add	a2, a2, a0
	add	a5, a0, t3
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
	add	a2, a4, s10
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
	add	a5, a1, s10
	#APP
	vle32.v	v0, (a2)
	vle32.v	v2, (a5)

	#NO_APP
	add	a2, a4, a7
	add	a5, a1, a7
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (a5)

	#NO_APP
	add	a2, a0, t5
	add	a5, a0, s9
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
	add	a2, a4, s6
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
	add	a5, a1, s6
	add	a4, a4, t2
	add	a1, a1, t2
	#APP
	vle32.v	v8, (a2)
	vle32.v	v10, (a5)

	#NO_APP
	add	a2, a0, s10
	add	a5, a0, a7
	#APP
	vle32.v	v12, (a4)
	vle32.v	v14, (a1)

	#NO_APP
	add	a1, a0, s6
	add	a0, a0, t2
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
	add	a1, s7, s5
	add	t0, t0, t6
	add	s2, s2, t6
	add	t4, t4, t6
	mv	a0, s5
	li	a2, 1025
	bltu	a1, a2, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s1, 1024
	li	a0, 1023
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	bltu	a0, s5, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s4)
	vle32.v	v2, (a3)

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
	add	s5, s5, a2
	add	a6, a6, s8
	add	a3, a3, s8
	add	s4, s4, s8
	bltu	s5, s1, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a7, a5
	mv	t1, a3
	mv	t2, s0
	mv	a0, a2
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s0, 0
	mv	a5, a7
	mv	a2, t1
	mv	a3, t2
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a2)

	#NO_APP
	flw	fa2, 0(s4)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a5)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	s0, s0, a0
	add	a3, a3, s8
	add	a2, a2, s8
	add	a5, a5, s8
	bltu	s0, s1, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	t2, t2, t4
	add	t1, t1, t4
	add	a7, a7, t4
	bne	a6, s5, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	ld	a3, 8(sp)                       # 8-byte Folded Reload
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
	bne	a1, a3, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s10, 72(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	s11, 48(sp)                     # 8-byte Folded Reload
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	add	ra, a7, a0
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	li	s2, 1025
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	beq	t1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t0, s1, e32, m2, ta, ma
	#NO_APP
	slli	t3, t1, 2
	slli	s6, t0, 4
	add	t6, a7, t3
	ld	t5, 152(sp)                     # 8-byte Folded Reload
	add	t5, t5, t3
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	slli	a3, t0, 2
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	sd	s11, 248(sp)                    # 8-byte Folded Spill
	bgeu	s6, s2, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	t2, 0
	slli	s3, t0, 6
	add	s4, s10, s3
	add	s2, ra, s3
	add	a6, s11, s3
	mv	a7, ra
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	t2, t2, 1
	lui	t4, 32
	add	s10, s10, t4
	add	ra, ra, t4
	add	s11, s11, t4
	add	s4, s4, t4
	add	s2, s2, t4
	add	a6, a6, t4
	li	s5, 32
	beq	t2, s5, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	a5, 0
	mv	a1, a6
	mv	a4, s2
	mv	a2, s4
	mv	s1, s11
	mv	s0, ra
	mv	s9, s10
	li	s7, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a0, a2
	mv	s8, a4
	mv	s5, a1
	#APP
	vle32.v	v0, (s1)
	vle32.v	v2, (s0)

	#NO_APP
	add	a1, s1, a3
	add	a4, s0, a3
	add	t4, s9, a3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v12, (a1)
	vle32.v	v14, (a4)

	#NO_APP
	flw	fa2, 0(t6)
	flw	fa1, 0(t5)
	flw	fa0, 0(t3)
	add	a5, a5, s6
	add	s0, s0, s3
	add	a2, t4, a3
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s9)

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa1
	vfadd.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa3
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (t4)

	#NO_APP
	add	t4, s6, a5
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v0, (a1)
	vle32.v	v2, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a4)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa1
	vfadd.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa3
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, a3
	#APP
	vfmul.vf	v14, v14, fa1
	vfadd.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa3
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa0
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, a3
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v12, (a1)
	vle32.v	v14, (a4)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a3
	#APP
	vfmul.vf	v6, v6, fa1
	vfadd.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa3
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, a3
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v0, (a1)
	vle32.v	v2, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a4)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa1
	vfadd.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa3
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, a3
	#APP
	vfmul.vf	v14, v14, fa1
	vfadd.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa3
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa0
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, a3
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v12, (a1)
	vle32.v	v14, (a4)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a3
	add	s9, s9, s3
	#APP
	vfmul.vf	v6, v6, fa1
	vfadd.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa3
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, a3
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v0, (a1)
	vle32.v	v2, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a4)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa1
	vfadd.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa3
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, a3
	#APP
	vfmul.vf	v14, v14, fa1
	vfadd.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa3
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa0
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, a3
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a4)

	#NO_APP
	add	a1, a1, a3
	add	a4, a4, a3
	#APP
	vle32.v	v12, (a1)
	vle32.v	v14, (a4)

	#NO_APP
	add	a1, a2, a3
	add	a4, a1, a3
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a4, a3
	#APP
	vfmul.vf	v6, v6, fa1
	vfadd.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa3
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (a1)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa1
	vfadd.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa3
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a4)

	#NO_APP
	#APP
	vfmul.vf	v14, v14, fa1
	vfadd.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa3
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa0
	vse32.v	v12, (a2)

	#NO_APP
	add	s1, s1, s3
	add	a2, a0, s3
	add	a4, s8, s3
	add	a1, s5, s3
	bltu	t4, s7, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	s1, 1024
	li	a1, 1023
	bltu	a1, a5, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s5)
	vle32.v	v2, (s8)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a0)

	#NO_APP
	add	a5, a5, t0
	add	a0, a0, a3
	add	s8, s8, a3
	add	s5, s5, a3
	bltu	a5, s1, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	a7, ra
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a5, 0
	mv	a1, s10
	mv	a2, ra
	mv	a4, s11
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a2)

	#NO_APP
	flw	fa2, 0(t6)
	flw	fa1, 0(t5)
	flw	fa0, 0(t3)
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a1)

	#NO_APP
	add	a5, a5, t0
	add	a4, a4, a3
	add	a2, a2, a3
	add	a1, a1, a3
	bltu	a5, s1, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	s11, s11, t4
	add	ra, ra, t4
	add	s10, s10, t4
	bne	a6, s5, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 360(sp)                     # 8-byte Folded Reload
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	ld	s2, 336(sp)                     # 8-byte Folded Reload
	ld	s3, 328(sp)                     # 8-byte Folded Reload
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	ld	s6, 304(sp)                     # 8-byte Folded Reload
	ld	s7, 296(sp)                     # 8-byte Folded Reload
	ld	s8, 288(sp)                     # 8-byte Folded Reload
	ld	s9, 280(sp)                     # 8-byte Folded Reload
	ld	s10, 272(sp)                    # 8-byte Folded Reload
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 368
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
