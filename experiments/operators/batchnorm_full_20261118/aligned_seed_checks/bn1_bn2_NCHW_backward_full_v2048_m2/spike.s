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
	addi	sp, sp, -320
	sd	ra, 312(sp)                     # 8-byte Folded Spill
	sd	s0, 304(sp)                     # 8-byte Folded Spill
	sd	s1, 296(sp)                     # 8-byte Folded Spill
	sd	s2, 288(sp)                     # 8-byte Folded Spill
	sd	s3, 280(sp)                     # 8-byte Folded Spill
	sd	s4, 272(sp)                     # 8-byte Folded Spill
	sd	s5, 264(sp)                     # 8-byte Folded Spill
	sd	s6, 256(sp)                     # 8-byte Folded Spill
	sd	s7, 248(sp)                     # 8-byte Folded Spill
	sd	s8, 240(sp)                     # 8-byte Folded Spill
	sd	s9, 232(sp)                     # 8-byte Folded Spill
	sd	s10, 224(sp)                    # 8-byte Folded Spill
	sd	s11, 216(sp)                    # 8-byte Folded Spill
	sd	a7, 160(sp)                     # 8-byte Folded Spill
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	mv	t4, a0
	li	a0, 0
	li	s11, 0
	li	s0, 0
	li	a3, 2
	sd	a3, 168(sp)                     # 8-byte Folded Spill
	ld	a5, 336(sp)
	ld	a3, 328(sp)
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	ld	a3, 320(sp)
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	li	t6, 1024
	fmv.w.x	fa5, zero
	li	s9, 1025
	lui	s4, 32
	lui	a3, 260096
	fmv.w.x	fa4, a3
	lui	a3, 229376
	fmv.w.x	fa3, a3
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	mv	a5, a1
	mv	a3, t4
	mv	s7, t4
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	addiw	s0, a2, 2
	ld	s11, 56(sp)                     # 8-byte Folded Reload
	addi	s11, s11, 2
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	lui	s1, 2
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a3, a3, s1
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, s1
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, s1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	li	a1, 29
	bltu	a1, a2, .LBB0_30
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
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	slli	a2, a0, 3
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	addi	a2, a2, 8
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	mv	a7, a5
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	sd	s11, 56(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	s11, s11, 1
	lui	a2, 1
	ld	a3, 128(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	ld	a7, 136(sp)                     # 8-byte Folded Reload
	add	a7, a7, a2
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	beq	s11, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s8, t6, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	t0, s8, 3
	slli	a0, s11, 2
	ld	s6, 88(sp)                      # 8-byte Folded Reload
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	s6, s6, a0
	slli	t1, s8, 2
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a7, 136(sp)                     # 8-byte Folded Spill
	sd	a3, 128(sp)                     # 8-byte Folded Spill
	bgeu	t0, s9, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s5, 0
	slli	t5, s8, 1
	add	t3, t1, s8
	sub	t2, t0, s8
	slli	s2, s8, 5
	add	s3, t5, s8
	sub	ra, t0, t5
	add	s0, a4, s2
	add	a5, a7, s2
	add	s1, a3, s2
	slli	t3, t3, 2
	slli	s3, s3, 2
	slli	ra, ra, 2
	slli	t2, t2, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s5, s5, 1
	lui	s4, 32
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, s4
	ld	a5, 184(sp)                     # 8-byte Folded Reload
	add	a5, a5, s4
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	add	s1, s1, s4
	li	a0, 32
	beq	s5, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a2, 0
	li	a3, 0
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	sd	a5, 184(sp)                     # 8-byte Folded Spill
	sd	s0, 192(sp)                     # 8-byte Folded Spill
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s10, s0
	mv	a7, a5
	mv	a6, s1
	add	a2, a2, t0
	slli	a5, s5, 17
	slli	s0, s11, 12
	slli	s4, a3, 2
	slli	s1, t5, 2
	slli	s9, t1, 2
	add	a0, t4, a5
	add	a3, s0, s4
	add	t4, s0, s4
	add	s0, s0, s4
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	add	a4, a4, a5
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a5, a5, a1
	add	a0, a0, a3
	add	a4, a4, t4
	mv	t4, s7
	add	a5, a5, s0
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a4)

	#NO_APP
	add	a3, a0, t1
	add	s0, a4, t1
	add	a1, a0, s1
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (s0)

	#NO_APP
	add	a3, a4, s1
	add	s0, a0, s3
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a3)

	#NO_APP
	add	a1, a4, s3
	#APP
	vle32.v	v12, (s0)
	vle32.v	v14, (a1)

	#NO_APP
	flw	fa2, 0(s6)
	add	a1, a5, t1
	add	a3, a0, s9
	add	s0, a4, s9
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a5)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa2
	vse32.v	v4, (a1)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, a0, t3
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (s0)

	#NO_APP
	add	a3, a4, t3
	add	s1, s1, a5
	add	s0, a5, s3
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a3)

	#NO_APP
	add	a1, a0, ra
	add	a3, a4, ra
	add	a0, a0, t2
	add	a4, a4, t2
	add	s9, s9, a5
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
	add	s1, a5, t3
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
	add	s0, a5, ra
	add	a5, a5, t2
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a3)

	#NO_APP
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a4)

	#NO_APP
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s9)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	li	s9, 1025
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
	vse32.v	v12, (a5)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, t0, a2
	add	s0, s10, s2
	add	a5, a7, s2
	add	s1, a6, s2
	mv	a3, a2
	bltu	a0, s9, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 1023
	bltu	a0, a2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a6)
	vle32.v	v2, (a7)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s10)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a2, a2, s8
	add	s10, s10, t1
	add	a7, a7, t1
	add	a6, a6, t1
	bltu	a2, t6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	t0, a4
	mv	a2, a3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s0, 0
	mv	a3, t0
	mv	a5, a7
	mv	s1, a2
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v2, (a5)

	#NO_APP
	flw	fa2, 0(s6)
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
	add	s0, s0, s8
	add	s1, s1, t1
	add	a5, a5, t1
	add	a3, a3, t1
	bltu	s0, t6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	a2, a2, s4
	add	a7, a7, s4
	add	t0, t0, s4
	li	a0, 32
	bne	a6, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	ld	a1, 8(sp)                       # 8-byte Folded Reload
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
	bne	a3, a1, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	ld	t5, 40(sp)                      # 8-byte Folded Reload
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	s8, 136(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	t5, 144(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a7, 176(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s5, t6, e32, m2, ta, ma
	#NO_APP
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	slli	s1, a1, 2
	slli	s10, s5, 3
	ld	s3, 160(sp)                     # 8-byte Folded Reload
	add	s3, s3, s1
	ld	s6, 152(sp)                     # 8-byte Folded Reload
	add	s6, s6, s1
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	slli	s11, s5, 2
	sd	a7, 176(sp)                     # 8-byte Folded Spill
	sd	t5, 144(sp)                     # 8-byte Folded Spill
	sd	s8, 136(sp)                     # 8-byte Folded Spill
	bgeu	s10, s9, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a1, 0
	slli	t0, s5, 5
	add	a5, a7, t0
	add	t3, t5, t0
	add	a6, s8, t0
	mv	t1, a7
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	s4, 32
	add	t1, t1, s4
	add	t5, t5, s4
	add	s8, s8, s4
	ld	a5, 184(sp)                     # 8-byte Folded Reload
	add	a5, a5, s4
	add	t3, t3, s4
	add	a6, a6, s4
	mv	t4, s7
	li	a0, 32
	beq	a1, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	li	a2, 0
	mv	s0, a6
	mv	a3, t3
	sd	a5, 184(sp)                     # 8-byte Folded Spill
	mv	t2, s8
	mv	a7, t5
	mv	ra, t1
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t4, a5
	mv	s2, a3
	mv	s4, s0
	#APP
	vle32.v	v0, (t2)
	vle32.v	v2, (a7)

	#NO_APP
	add	a0, t2, s11
	add	a1, a7, s11
	add	s9, ra, s11
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a1)

	#NO_APP
	add	a0, a0, s11
	add	a1, a1, s11
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a1)

	#NO_APP
	add	a0, a0, s11
	add	a1, a1, s11
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a1)

	#NO_APP
	flw	fa2, 0(s3)
	flw	fa1, 0(s6)
	flw	fa0, 0(s1)
	add	a2, a2, s10
	add	a7, a7, t0
	add	a3, s9, s11
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (ra)

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa1
	vfadd.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa3
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (s9)

	#NO_APP
	li	s9, 1025
	add	a4, s10, a2
	add	a0, a0, s11
	add	a1, a1, s11
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a1)

	#NO_APP
	add	a0, a0, s11
	add	a1, a1, s11
	#APP
	vle32.v	v4, (a0)
	vle32.v	v6, (a1)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa1
	vfadd.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa3
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a3)

	#NO_APP
	add	a3, a3, s11
	#APP
	vfmul.vf	v14, v14, fa1
	vfadd.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa3
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa0
	vse32.v	v12, (a3)

	#NO_APP
	add	a3, a3, s11
	add	a0, a0, s11
	add	a1, a1, s11
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a1)

	#NO_APP
	add	a0, a0, s11
	add	a1, a1, s11
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a1)

	#NO_APP
	add	a0, a3, s11
	add	a1, a0, s11
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, a1, s11
	add	ra, ra, t0
	#APP
	vfmul.vf	v6, v6, fa1
	vfadd.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa3
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa0
	vse32.v	v4, (a0)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa1
	vfadd.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa3
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a1)

	#NO_APP
	#APP
	vfmul.vf	v14, v14, fa1
	vfadd.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa3
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa0
	vse32.v	v12, (a3)

	#NO_APP
	add	t2, t2, t0
	add	a5, a5, t0
	add	a3, s2, t0
	add	s0, s0, t0
	bltu	a4, s9, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a0, 1023
	bltu	a0, a2, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s4)
	vle32.v	v2, (s2)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t4)

	#NO_APP
	add	a2, a2, s5
	add	t4, t4, s11
	add	s2, s2, s11
	add	s4, s4, s11
	bltu	a2, t6, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a2, 0
	mv	a5, a7
	mv	a3, t5
	mv	s0, s8
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (a3)

	#NO_APP
	flw	fa2, 0(s3)
	flw	fa1, 0(s6)
	flw	fa0, 0(s1)
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a5)

	#NO_APP
	add	a2, a2, s5
	add	s0, s0, s11
	add	a3, a3, s11
	add	a5, a5, s11
	bltu	a2, t6, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	s8, s8, s4
	add	t5, t5, s4
	add	a7, a7, s4
	li	a0, 32
	bne	a6, a0, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 312(sp)                     # 8-byte Folded Reload
	ld	s0, 304(sp)                     # 8-byte Folded Reload
	ld	s1, 296(sp)                     # 8-byte Folded Reload
	ld	s2, 288(sp)                     # 8-byte Folded Reload
	ld	s3, 280(sp)                     # 8-byte Folded Reload
	ld	s4, 272(sp)                     # 8-byte Folded Reload
	ld	s5, 264(sp)                     # 8-byte Folded Reload
	ld	s6, 256(sp)                     # 8-byte Folded Reload
	ld	s7, 248(sp)                     # 8-byte Folded Reload
	ld	s8, 240(sp)                     # 8-byte Folded Reload
	ld	s9, 232(sp)                     # 8-byte Folded Reload
	ld	s10, 224(sp)                    # 8-byte Folded Reload
	ld	s11, 216(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 320
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
