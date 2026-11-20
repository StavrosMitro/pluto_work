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
	sd	a7, 152(sp)                     # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	li	a2, 0
	li	t0, 0
	li	a7, 0
	li	a5, 2
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	ld	a6, 336(sp)
	ld	a5, 328(sp)
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	ld	a5, 320(sp)
	sd	a5, 144(sp)                     # 8-byte Folded Spill
	li	s8, 1024
	fmv.w.x	fa5, zero
	li	t1, 1025
	lui	s4, 32
	li	t4, 32
	lui	a5, 260096
	fmv.w.x	fa4, a5
	lui	a5, 229376
	fmv.w.x	fa3, a5
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	mv	s1, a4
	mv	s0, a1
	mv	a6, a0
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	t2, 8(sp)                       # 8-byte Folded Reload
	addiw	a7, t2, 2
	ld	t0, 48(sp)                      # 8-byte Folded Reload
	addi	t0, t0, 2
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 2
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	lui	a1, 2
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	add	a6, a6, a1
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	add	s0, s0, a1
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 8
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a5, 72(sp)                      # 8-byte Folded Reload
	add	a5, a5, a1
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	li	a1, 29
	bltu	a1, t2, .LBB0_30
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
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	sd	a7, 8(sp)                       # 8-byte Folded Spill
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	slli	a2, a2, 3
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	addi	a2, a2, 8
	sd	a2, 0(sp)                       # 8-byte Folded Spill
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	mv	a3, a6
	sd	t0, 48(sp)                      # 8-byte Folded Spill
	mv	s2, t0
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	s2, s2, 1
	lui	a2, 1
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	add	s0, s0, a2
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	beq	s2, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s10, s8, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	s11, s10, 3
	slli	a0, s2, 2
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	a2, a2, a0
	slli	s9, s10, 2
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	bgeu	s11, t1, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s5, 0
	slli	a6, s10, 1
	add	ra, s9, s10
	sub	t2, s11, s10
	slli	t0, s10, 5
	add	t5, a6, s10
	sub	a7, s11, a6
	add	a0, s1, t0
	add	s0, s0, t0
	add	s1, a3, t0
	slli	ra, ra, 2
	slli	t5, t5, 2
	slli	a7, a7, 2
	slli	t2, t2, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s5, s5, 1
	lui	s4, 32
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	ld	s0, 200(sp)                     # 8-byte Folded Reload
	add	s0, s0, s4
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	add	s1, s1, s4
	li	t4, 32
	beq	s5, t4, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	s6, 0
	li	a5, 0
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	sd	s0, 200(sp)                     # 8-byte Folded Spill
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	mv	a3, a0
	ld	t3, 184(sp)                     # 8-byte Folded Reload
	ld	t6, 176(sp)                     # 8-byte Folded Reload
	ld	s3, 168(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t4, a3
	mv	s7, s0
	mv	s4, s1
	add	s6, s6, s11
	slli	a3, s5, 17
	slli	t1, s2, 12
	mv	a1, s2
	slli	s2, a5, 2
	slli	s1, a6, 2
	slli	s8, s9, 2
	add	a0, s3, a3
	add	a5, t1, s2
	add	s0, t1, s2
	add	t1, t1, s2
	mv	s2, a1
	add	a4, t6, a3
	add	a3, a3, t3
	add	a0, a0, a5
	add	a4, a4, s0
	add	a3, a3, t1
	li	t1, 1025
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a4)

	#NO_APP
	add	a5, a0, s9
	add	s0, a4, s9
	add	a1, a0, s1
	#APP
	vle32.v	v4, (a5)
	vle32.v	v6, (s0)

	#NO_APP
	add	a5, a4, s1
	add	s0, a0, t5
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a5)

	#NO_APP
	add	a1, a4, t5
	#APP
	vle32.v	v12, (s0)
	vle32.v	v14, (a1)

	#NO_APP
	flw	fa2, 0(a2)
	add	a1, a3, s9
	add	a5, a0, s8
	add	s0, a4, s8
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
	add	a1, a0, ra
	#APP
	vle32.v	v0, (a5)
	vle32.v	v2, (s0)

	#NO_APP
	add	a5, a4, ra
	add	s1, s1, a3
	add	s0, a3, t5
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a5)

	#NO_APP
	add	a1, a0, a7
	add	a5, a4, a7
	add	a0, a0, t2
	add	a4, a4, t2
	add	s8, s8, a3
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
	add	s1, a3, ra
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
	add	s0, a3, a7
	add	a3, a3, t2
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a5)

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
	vse32.v	v0, (s8)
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
	vse32.v	v12, (a3)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a0, s11, s6
	add	a3, t4, t0
	add	s0, s7, t0
	add	s1, s4, t0
	mv	a5, s6
	bltu	a0, t1, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s8, 1024
	li	a0, 1023
	bltu	a0, s6, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s4)
	vle32.v	v2, (s7)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (t4)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	s6, s6, s10
	add	t4, t4, s9
	add	s7, s7, s9
	add	s4, s4, s9
	bltu	s6, s8, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a7, s1
	mv	t0, s0
	mv	t2, a3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a3, 0
	mv	a5, a7
	mv	s1, t0
	mv	s0, t2
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (s1)

	#NO_APP
	flw	fa2, 0(a2)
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
	add	a3, a3, s10
	add	s0, s0, s9
	add	s1, s1, s9
	add	a5, a5, s9
	bltu	a3, s8, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	t2, t2, s4
	add	t0, t0, s4
	add	a7, a7, s4
	bne	a6, t4, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	ld	a5, 0(sp)                       # 8-byte Folded Reload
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
	fsw	fa2, 0(a1)
	addi	a1, a1, 4
	addi	a2, a2, 4
	bne	a1, a5, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	t3, 72(sp)                      # 8-byte Folded Reload
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	ld	s1, 48(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	lui	a1, 1
	ld	a3, 208(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	add	a5, a0, a1
	add	t3, a4, a1
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	li	t1, 1025
	beq	s1, a2, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t2, s8, e32, m8, ta, ma
	#NO_APP
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	slli	ra, s1, 2
	slli	t6, t2, 1
	ld	t5, 152(sp)                     # 8-byte Folded Reload
	add	t5, t5, ra
	ld	s11, 144(sp)                    # 8-byte Folded Reload
	add	s11, s11, ra
	ld	a2, 104(sp)                     # 8-byte Folded Reload
	add	ra, ra, a2
	slli	s5, t2, 2
	sd	a3, 208(sp)                     # 8-byte Folded Spill
	bgeu	t6, t1, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	slli	s3, t2, 3
	add	a1, t3, s3
	add	s6, a5, s3
	add	s7, a3, s3
	mv	t0, a3
	li	a3, 0
	mv	a0, a5
	mv	a6, a5
	mv	a4, t3
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	a3, a3, 1
	lui	s4, 32
	add	t3, t3, s4
	add	a6, a6, s4
	add	t0, t0, s4
	add	a1, a1, s4
	add	s6, s6, s4
	add	s7, s7, s4
	li	t4, 32
	beq	a3, t4, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	s0, 0
	mv	a7, s7
	mv	a5, s6
	mv	a2, a1
	mv	s8, t0
	mv	s9, a6
	mv	s10, t3
	li	s4, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t4, a2
	mv	t1, a5
	mv	s2, a7
	#APP
	vle32.v	v0, (s8)
	vle32.v	v8, (s9)

	#NO_APP
	add	s1, s8, s5
	add	a2, s9, s5
	add	a5, s10, s5
	#APP
	vle32.v	v16, (s1)
	vle32.v	v24, (a2)

	#NO_APP
	flw	fa2, 0(t5)
	flw	fa1, 0(s11)
	flw	fa0, 0(ra)
	add	s0, s0, t6
	add	s9, s9, s3
	add	s1, t6, s0
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s10)

	#NO_APP
	add	s10, s10, s3
	#APP
	vfmul.vf	v24, v24, fa1
	vfadd.vf	v24, v24, fa2
	vfmul.vf	v24, v24, fa3
	vfsub.vv	v16, v16, v24
	vfmul.vf	v16, v16, fa0
	vse32.v	v16, (a5)

	#NO_APP
	add	s8, s8, s3
	add	a2, t4, s3
	add	a5, t1, s3
	add	a7, a7, s3
	bltu	s1, s4, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	s8, 1024
	li	a2, 1023
	bltu	a2, s0, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s2)
	vle32.v	v8, (t1)

	#NO_APP
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t4)

	#NO_APP
	add	s0, s0, t2
	add	t4, t4, s5
	add	t1, t1, s5
	add	s2, s2, s5
	bltu	s0, s8, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	a4, t3
	mv	a0, a5
	mv	t0, a5
	mv	t1, a3
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a2, t3
	mv	a5, t0
	mv	s1, t1
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v8, (a5)

	#NO_APP
	flw	fa2, 0(t5)
	flw	fa1, 0(s11)
	flw	fa0, 0(ra)
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a2)

	#NO_APP
	add	s0, s0, t2
	add	s1, s1, s5
	add	a5, a5, s5
	add	a2, a2, s5
	bltu	s0, s8, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	t1, t1, s4
	add	t0, t0, s4
	add	t3, t3, s4
	bne	a6, t4, .LBB0_27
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
