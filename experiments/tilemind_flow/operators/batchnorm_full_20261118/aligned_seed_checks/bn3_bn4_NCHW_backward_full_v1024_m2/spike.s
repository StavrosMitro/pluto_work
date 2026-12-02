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
	sd	a7, 144(sp)                     # 8-byte Folded Spill
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	sd	a5, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	li	s0, 0
	li	s7, 0
	li	s1, 0
	li	a3, 8
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	ld	a2, 336(sp)
	ld	a3, 328(sp)
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	ld	a3, 320(sp)
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	li	t6, 256
	fmv.w.x	fa5, zero
	li	a5, 257
	lui	s10, 16
	lui	a3, 260096
	fmv.w.x	fa4, a3
	lui	a3, 233472
	fmv.w.x	fa3, a3
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	mv	a3, a4
	mv	t0, a1
	mv	t3, a0
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 0(sp)                       # 8-byte Folded Reload
	addiw	s1, a2, 8
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	addi	s7, s7, 8
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	lui	a1, 2
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	add	t3, t3, a1
	ld	t0, 24(sp)                      # 8-byte Folded Reload
	add	t0, t0, a1
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, a1
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	li	a0, 55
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
	sd	s1, 0(sp)                       # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	slli	a1, s0, 5
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	addi	a0, a1, 32
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	mv	t2, a3
	sd	t0, 24(sp)                      # 8-byte Folded Spill
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	sd	s7, 40(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v24
	vfmv.f.s	fa1, v26
	vfmv.f.s	fa0, v28
	vfmv.f.s	ft0, v30

	#NO_APP
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	s7, s7, 1
	addi	t3, t3, 1024
	addi	t0, t0, 1024
	fsw	fa0, 0(a0)
	fsw	ft0, 0(a1)
	ld	t2, 184(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1024
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	beq	s7, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	t5, t6, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5
	vfmv.s.f	v26, fa5
	vfmv.s.f	v28, fa5
	vfmv.s.f	v30, fa5

	#NO_APP
	slli	t1, t5, 2
	slli	a0, s7, 2
	ld	s6, 72(sp)                      # 8-byte Folded Reload
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	add	s6, s6, a0
	sd	t2, 184(sp)                     # 8-byte Folded Spill
	bgeu	t1, a5, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s3, 0
	slli	a7, t5, 1
	slli	s8, t5, 4
	add	s9, a7, t5
	add	t2, t2, s8
	add	t4, t0, s8
	add	s2, t3, s8
	slli	s9, s9, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s3, s3, 1
	lui	s10, 16
	add	t2, t2, s10
	add	t4, t4, s10
	add	s2, s2, s10
	li	a0, 32
	beq	s3, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a2, 0
	li	s1, 0
	mv	s0, s2
	mv	a3, t4
	mv	a1, t2
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s11, a1
	mv	s10, a3
	mv	s5, s0
	add	a2, a2, t1
	slli	a1, s3, 16
	slli	a3, s7, 10
	slli	s1, s1, 2
	slli	s0, a7, 2
	ld	s4, 192(sp)                     # 8-byte Folded Reload
	add	s4, s4, a1
	add	a0, a3, s1
	ld	ra, 200(sp)                     # 8-byte Folded Reload
	add	ra, ra, a1
	add	a6, a3, s1
	add	a1, a1, a4
	add	a3, a3, s1
	add	a0, a0, s4
	add	a6, a6, ra
	add	a1, a1, a3
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a6)

	#NO_APP
	add	a3, a0, t1
	add	s1, a6, t1
	add	a4, a0, s0
	add	a5, a6, s0
	add	a0, a0, s9
	add	a6, a6, s9
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (s1)

	#NO_APP
	#APP
	vle32.v	v8, (a4)
	vle32.v	v10, (a5)

	#NO_APP
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a6)

	#NO_APP
	li	a5, 257
	flw	fa2, 0(s6)
	add	a0, a1, t1
	add	s0, s0, a1
	add	a3, a1, s9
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
	vse32.v	v4, (a0)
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
	add	a0, t1, a2
	add	a1, s11, s8
	add	a3, s10, s8
	add	s0, s5, s8
	mv	s1, a2
	bltu	a0, a5, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 255
	bltu	a0, a2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s5)
	vle32.v	v2, (s10)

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
	add	a2, a2, t5
	add	s11, s11, t1
	add	s10, s10, t1
	add	s5, s5, t1
	bltu	a2, t6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
	mv	t4, t0
	mv	a1, t3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a3, 0
	mv	a2, t2
	mv	s1, t4
	mv	s0, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (s1)

	#NO_APP
	flw	fa2, 0(s6)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a3, a3, t5
	add	s0, s0, t1
	add	s1, s1, t1
	add	a2, a2, t1
	bltu	a3, t6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a0, a0, 1
	add	a1, a1, s10
	add	t4, t4, s10
	add	t2, t2, s10
	li	a2, 32
	bne	a0, a2, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	ld	a1, 168(sp)                     # 8-byte Folded Reload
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
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	ld	s6, 32(sp)                      # 8-byte Folded Reload
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	s6, 112(sp)                     # 8-byte Folded Reload
	addi	s6, s6, 1024
	ld	s11, 120(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 1024
	ld	ra, 128(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 1024
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	li	a5, 257
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s3, t6, e32, m2, ta, ma
	#NO_APP
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	slli	t3, a1, 2
	slli	t4, s3, 2
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	add	a7, a7, t3
	ld	t5, 136(sp)                     # 8-byte Folded Reload
	add	t5, t5, t3
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	t3, t3, a0
	sd	ra, 128(sp)                     # 8-byte Folded Spill
	sd	s11, 120(sp)                    # 8-byte Folded Spill
	sd	s6, 112(sp)                     # 8-byte Folded Spill
	bgeu	t4, a5, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a1, 0
	slli	t1, s3, 4
	slli	a5, s3, 3
	add	s4, ra, t4
	add	s5, s11, t4
	add	s7, s6, t4
	sub	s2, t1, t4
	add	s8, ra, a5
	add	a6, s11, a5
	add	a5, a5, s6
	add	a2, ra, t1
	add	s1, s11, t1
	add	s9, ra, s2
	add	t2, s11, s2
	add	s2, s2, s6
	add	a3, s6, t1
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	s10, 16
	add	s9, s9, s10
	add	s8, s8, s10
	add	s4, s4, s10
	add	ra, ra, s10
	add	t2, t2, s10
	add	a6, a6, s10
	add	s5, s5, s10
	add	s11, s11, s10
	add	s2, s2, s10
	add	a5, a5, s10
	add	s7, s7, s10
	add	s6, s6, s10
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	add	a2, a2, s10
	ld	s1, 168(sp)                     # 8-byte Folded Reload
	add	s1, s1, s10
	ld	a3, 160(sp)                     # 8-byte Folded Reload
	add	a3, a3, s10
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	li	a0, 32
	beq	a1, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	li	s0, 0
	li	t0, 0
	sd	a3, 160(sp)                     # 8-byte Folded Spill
	sd	s1, 168(sp)                     # 8-byte Folded Spill
	mv	a4, s1
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	mv	a1, a2
	li	t6, 257
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s10, a1
	mv	s1, a4
	mv	a2, a3
	add	a0, s6, s0
	add	a1, s11, s0
	add	a3, s7, s0
	add	a4, s5, s0
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a1)

	#NO_APP
	add	a0, a5, s0
	add	a1, a6, s0
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (a4)

	#NO_APP
	add	a3, s2, s0
	add	a4, t2, s0
	#APP
	vle32.v	v8, (a0)
	vle32.v	v10, (a1)

	#NO_APP
	add	a0, ra, s0
	add	a1, s4, s0
	#APP
	vle32.v	v12, (a3)
	vle32.v	v14, (a4)

	#NO_APP
	flw	fa2, 0(a7)
	flw	fa1, 0(t5)
	flw	fa0, 0(t3)
	add	a3, s8, s0
	add	a4, s9, s0
	add	t0, t0, t4
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, t4, t0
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
	vse32.v	v8, (a3)

	#NO_APP
	#APP
	vfmul.vf	v14, v14, fa1
	vfadd.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa3
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa0
	vse32.v	v12, (a4)

	#NO_APP
	add	s0, s0, t1
	add	a1, s10, t1
	add	a4, s1, t1
	add	a3, a2, t1
	bltu	a0, t6, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	t6, 256
	li	a0, 255
	bltu	a0, t0, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)
	vle32.v	v2, (s1)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s10)

	#NO_APP
	add	t0, t0, s3
	add	s10, s10, t4
	add	s1, s1, t4
	add	a2, a2, t4
	bltu	t0, t6, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a3, 0
	mv	a5, ra
	mv	s1, s11
	mv	s0, s6
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (s1)

	#NO_APP
	flw	fa2, 0(a7)
	flw	fa1, 0(t5)
	flw	fa0, 0(t3)
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa3
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a5)

	#NO_APP
	add	a3, a3, s3
	add	s0, s0, t4
	add	s1, s1, t4
	add	a5, a5, t4
	bltu	a3, t6, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	s6, s6, s10
	add	s11, s11, s10
	add	ra, ra, s10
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
