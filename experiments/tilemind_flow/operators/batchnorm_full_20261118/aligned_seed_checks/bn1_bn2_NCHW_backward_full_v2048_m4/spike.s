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
	addi	sp, sp, -336
	sd	ra, 328(sp)                     # 8-byte Folded Spill
	sd	s0, 320(sp)                     # 8-byte Folded Spill
	sd	s1, 312(sp)                     # 8-byte Folded Spill
	sd	s2, 304(sp)                     # 8-byte Folded Spill
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	sd	s4, 288(sp)                     # 8-byte Folded Spill
	sd	s5, 280(sp)                     # 8-byte Folded Spill
	sd	s6, 272(sp)                     # 8-byte Folded Spill
	sd	s7, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	sd	s9, 248(sp)                     # 8-byte Folded Spill
	sd	s10, 240(sp)                    # 8-byte Folded Spill
	sd	s11, 232(sp)                    # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	sd	a4, 216(sp)                     # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	li	a5, 0
	li	t5, 0
	li	a6, 0
	li	a3, 2
	sd	a3, 160(sp)                     # 8-byte Folded Spill
	ld	s1, 352(sp)
	ld	a3, 344(sp)
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	ld	a3, 336(sp)
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, zero
	li	t1, 1025
	lui	t3, 32
	li	s9, 32
	lui	a3, 260096
	fmv.w.x	fa4, a3
	lui	a3, 229376
	fmv.w.x	fa3, a3
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	mv	a3, a4
	mv	a4, a0
	mv	s1, a1
	mv	s0, a0
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	sd	a7, 152(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 8(sp)                       # 8-byte Folded Reload
	addiw	a6, a2, 2
	ld	t5, 48(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 2
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	a1, 2
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	add	s0, s0, a1
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	add	a3, a3, a1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a5, 24(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	li	a0, 29
	bltu	a0, a2, .LBB0_30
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
	sd	a6, 8(sp)                       # 8-byte Folded Spill
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	slli	a1, a5, 3
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	addi	a1, a1, 8
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	t5, 48(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a7, 152(sp)                     # 8-byte Folded Reload
	add	a0, a7, a2
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t5, t5, 1
	lui	a2, 1
	ld	s0, 176(sp)                     # 8-byte Folded Reload
	add	s0, s0, a2
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	beq	t5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a1, 1024
	#APP
	vsetvli	s7, a1, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	s10, s7, 3
	slli	a0, t5, 2
	ld	s8, 80(sp)                      # 8-byte Folded Reload
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	add	s8, s8, a0
	slli	t4, s7, 2
	sd	a3, 192(sp)                     # 8-byte Folded Spill
	sd	s1, 184(sp)                     # 8-byte Folded Spill
	sd	s0, 176(sp)                     # 8-byte Folded Spill
	bgeu	s10, t1, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s5, 0
	slli	s4, s7, 1
	add	s3, t4, s7
	sub	t2, s10, s7
	slli	t0, s7, 5
	add	t6, s4, s7
	sub	ra, s10, s4
	add	a0, a3, t0
	add	s1, s1, t0
	add	a6, s0, t0
	slli	s3, s3, 2
	slli	t6, t6, 2
	slli	ra, ra, 2
	slli	t2, t2, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s5, s5, 1
	lui	t3, 32
	add	a0, a7, t3
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	add	s1, s1, t3
	add	a6, a6, t3
	li	s9, 32
	beq	s5, s9, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	s2, 0
	li	a3, 0
	mv	a5, a6
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	mv	s0, s1
	mv	a7, a0
	mv	s1, a0
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s11, s1
	mv	t3, s0
	mv	s6, a5
	add	s2, s2, s10
	slli	a1, s5, 17
	slli	t1, t5, 12
	slli	s9, a3, 2
	slli	s1, s4, 2
	slli	a0, t4, 2
	add	a5, a4, a1
	add	a3, t1, s9
	add	s0, t1, s9
	add	t1, t1, s9
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	ld	a2, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	add	a3, a3, a5
	add	a4, a4, s0
	add	a1, a1, t1
	li	t1, 1025
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a4)

	#NO_APP
	add	a5, a3, t4
	add	s0, a4, t4
	add	a2, a3, s1
	#APP
	vle32.v	v4, (a5)
	vle32.v	v6, (s0)

	#NO_APP
	add	a5, a4, s1
	add	s0, a3, t6
	#APP
	vle32.v	v8, (a2)
	vle32.v	v10, (a5)

	#NO_APP
	add	a2, a4, t6
	#APP
	vle32.v	v12, (s0)
	vle32.v	v14, (a2)

	#NO_APP
	flw	fa2, 0(s8)
	add	a2, a1, t4
	add	a5, a3, a0
	add	s0, a4, a0
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a1)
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
	add	a2, a3, s3
	#APP
	vle32.v	v0, (a5)
	vle32.v	v2, (s0)

	#NO_APP
	add	a5, a4, s3
	add	s1, s1, a1
	add	s0, a1, t6
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (a5)

	#NO_APP
	add	a2, a3, ra
	add	a5, a4, ra
	add	a3, a3, t2
	add	a4, a4, t2
	add	a0, a0, a1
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
	add	s1, a1, s3
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (s0)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	s0, a1, ra
	add	a1, a1, t2
	#APP
	vle32.v	v8, (a2)
	vle32.v	v10, (a5)

	#NO_APP
	#APP
	vle32.v	v12, (a3)
	vle32.v	v14, (a4)

	#NO_APP
	ld	a4, 224(sp)                     # 8-byte Folded Reload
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
	vse32.v	v4, (s1)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (s0)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa2
	vse32.v	v12, (a1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s10, s2
	add	s1, s11, t0
	add	s0, t3, t0
	add	a5, s6, t0
	mv	a3, s2
	bltu	a0, t1, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 1024
	li	a1, 1023
	bltu	a1, s2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s6)
	vle32.v	v2, (t3)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s11)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	s2, s2, s7
	add	s11, s11, t4
	add	t3, t3, t4
	add	s6, s6, t4
	bltu	s2, a0, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a0, a3
	mv	t0, s1
	mv	a2, s0
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s0, 0
	mv	a3, a0
	mv	a5, t0
	mv	s1, a2
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v2, (a5)

	#NO_APP
	flw	fa2, 0(s8)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a3)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	s0, s0, s7
	add	s1, s1, t4
	add	a5, a5, t4
	add	a3, a3, t4
	bltu	s0, a1, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	a2, a2, t3
	add	t0, t0, t3
	add	a0, a0, t3
	bne	a6, s9, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	li	a1, 1024
	ld	a5, 136(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a2)
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a0)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(a3)
	addi	a3, a3, 4
	addi	a2, a2, 4
	bne	a3, a5, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s8, 64(sp)                      # 8-byte Folded Reload
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1
	lui	a0, 1
	ld	s4, 120(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s10, 128(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s8, 136(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	a7, 152(sp)                     # 8-byte Folded Reload
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	li	t1, 1025
	beq	a2, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s0, a1, e32, m4, ta, ma
	#NO_APP
	sd	a2, 112(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 2
	slli	s3, s0, 2
	add	ra, a7, a2
	ld	s5, 144(sp)                     # 8-byte Folded Reload
	add	s5, s5, a2
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	s7, a0, a2
	sd	s8, 136(sp)                     # 8-byte Folded Spill
	sd	s10, 128(sp)                    # 8-byte Folded Spill
	sd	s4, 120(sp)                     # 8-byte Folded Spill
	bgeu	s3, t1, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s1, 0
	slli	t2, s0, 4
	slli	a5, s0, 3
	add	s11, s8, s3
	add	a3, s10, s3
	add	s6, s4, s3
	sub	s2, t2, s3
	add	a7, s8, a5
	add	t6, s10, a5
	add	a5, a5, s4
	add	a6, s8, t2
	add	t4, s10, t2
	add	t1, s8, s2
	add	t5, s10, s2
	add	s2, s2, s4
	add	t0, s4, t2
	sd	s0, 168(sp)                     # 8-byte Folded Spill
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	lui	t3, 32
	add	t1, t1, t3
	add	a7, a7, t3
	add	s11, s11, t3
	add	s8, s8, t3
	add	t5, t5, t3
	add	t6, t6, t3
	add	a3, s9, t3
	add	s10, s10, t3
	add	s2, s2, t3
	add	a5, a5, t3
	add	s6, s6, t3
	add	s4, s4, t3
	ld	a6, 192(sp)                     # 8-byte Folded Reload
	add	a6, a6, t3
	ld	t4, 184(sp)                     # 8-byte Folded Reload
	add	t4, t4, t3
	ld	t0, 176(sp)                     # 8-byte Folded Reload
	add	t0, t0, t3
	ld	a4, 224(sp)                     # 8-byte Folded Reload
	li	s9, 32
	beq	s1, s9, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	li	s1, 0
	mv	s9, a3
	li	a3, 0
	sd	t0, 176(sp)                     # 8-byte Folded Spill
	sd	t4, 184(sp)                     # 8-byte Folded Spill
	mv	a4, t4
	sd	a6, 192(sp)                     # 8-byte Folded Spill
	mv	a1, a6
	li	s0, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a6, a1
	mv	t3, a4
	mv	t4, t0
	add	a0, s4, s1
	add	a1, s10, s1
	add	a4, s6, s1
	add	a2, s9, s1
	#APP
	vle32.v	v0, (a0)
	vle32.v	v4, (a1)

	#NO_APP
	add	a0, a5, s1
	add	a1, t6, s1
	#APP
	vle32.v	v8, (a4)
	vle32.v	v12, (a2)

	#NO_APP
	add	a2, s2, s1
	add	a4, t5, s1
	#APP
	vle32.v	v16, (a0)
	vle32.v	v20, (a1)

	#NO_APP
	add	a0, s8, s1
	add	a1, s11, s1
	#APP
	vle32.v	v24, (a2)
	vle32.v	v28, (a4)

	#NO_APP
	flw	fa2, 0(ra)
	flw	fa1, 0(s5)
	flw	fa0, 0(s7)
	add	a2, a7, s1
	add	a4, t1, s1
	add	a3, a3, s3
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s3, a3
	#APP
	vfmul.vf	v12, v12, fa1
	vfadd.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa3
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a1)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa1
	vfadd.vf	v20, v20, fa2
	vfmul.vf	v20, v20, fa3
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (a2)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa1
	vfadd.vf	v28, v28, fa2
	vfmul.vf	v28, v28, fa3
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa0
	vse32.v	v24, (a4)

	#NO_APP
	add	s1, s1, t2
	add	a1, a6, t2
	add	a4, t3, t2
	add	t0, t0, t2
	bltu	a0, s0, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a1, 1024
	li	a0, 1023
	ld	s0, 168(sp)                     # 8-byte Folded Reload
	bltu	a0, a3, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t4)
	vle32.v	v4, (t3)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a6)

	#NO_APP
	add	a3, a3, s0
	add	a6, a6, s3
	add	t3, t3, s3
	add	t4, t4, s3
	bltu	a3, a1, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a2, 0
	mv	a3, s8
	mv	a5, s10
	mv	s1, s4
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a5)

	#NO_APP
	flw	fa2, 0(ra)
	flw	fa1, 0(s5)
	flw	fa0, 0(s7)
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a3)

	#NO_APP
	add	a2, a2, s0
	add	s1, s1, s3
	add	a5, a5, s3
	add	a3, a3, s3
	bltu	a2, a1, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	s4, s4, t3
	add	s10, s10, t3
	add	s8, s8, t3
	bne	a6, s9, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 328(sp)                     # 8-byte Folded Reload
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	ld	s2, 304(sp)                     # 8-byte Folded Reload
	ld	s3, 296(sp)                     # 8-byte Folded Reload
	ld	s4, 288(sp)                     # 8-byte Folded Reload
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	ld	s6, 272(sp)                     # 8-byte Folded Reload
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	ld	s9, 248(sp)                     # 8-byte Folded Reload
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s11, 232(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 336
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
