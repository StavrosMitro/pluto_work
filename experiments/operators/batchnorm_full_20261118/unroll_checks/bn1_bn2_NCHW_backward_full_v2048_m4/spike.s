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
	mv	t0, a0
	li	a3, 0
	li	t5, 0
	li	a6, 0
	li	a0, 2
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a5, 336(sp)
	ld	a0, 328(sp)
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 320(sp)
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	li	t6, 1024
	fmv.w.x	fa5, zero
	li	s1, 1025
	lui	a0, 260096
	fmv.w.x	fa4, a0
	lui	a0, 229376
	fmv.w.x	fa3, a0
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	s0, a1
	mv	t3, t0
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	sd	t0, 168(sp)                     # 8-byte Folded Spill
	sd	a4, 160(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 0(sp)                       # 8-byte Folded Reload
	addiw	a6, a2, 2
	ld	t5, 40(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 2
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	lui	a1, 2
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	add	t3, t3, a1
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	add	s0, s0, a1
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	add	a5, a5, a1
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	ld	t0, 168(sp)                     # 8-byte Folded Reload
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
	sd	a6, 0(sp)                       # 8-byte Folded Spill
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	ld	a2, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	addi	a0, a0, 8
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	sd	a5, 32(sp)                      # 8-byte Folded Spill
	mv	t2, a5
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	mv	s2, s0
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	sd	t5, 40(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v28
	vfmv.f.s	fa1, v29
	vfmv.f.s	fa0, v30
	vfmv.f.s	ft0, v31

	#NO_APP
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa2, 0(a0)
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa1, 0(a0)
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	t4, 136(sp)                     # 8-byte Folded Reload
	add	t4, t4, a2
	addi	t5, t5, 1
	lui	a2, 1
	add	t3, t3, a2
	ld	s2, 200(sp)                     # 8-byte Folded Reload
	add	s2, s2, a2
	fsw	fa0, 0(a0)
	fsw	ft0, 0(t4)
	ld	t2, 208(sp)                     # 8-byte Folded Reload
	add	t2, t2, a2
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	li	s1, 1025
	beq	t5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s6, t6, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	s10, s6, 2
	slli	a0, t5, 2
	ld	s7, 72(sp)                      # 8-byte Folded Reload
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	add	s7, s7, a0
	sd	t2, 208(sp)                     # 8-byte Folded Spill
	sd	s2, 200(sp)                     # 8-byte Folded Spill
	bgeu	s10, s1, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s3, 0
	slli	t1, s6, 1
	slli	s8, s6, 4
	add	s9, t1, s6
	add	t2, t2, s8
	add	s2, s2, s8
	add	s4, t3, s8
	slli	s9, s9, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s3, s3, 1
	lui	a0, 32
	add	t2, t2, a0
	add	s2, s2, a0
	add	s4, s4, a0
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	ld	t0, 168(sp)                     # 8-byte Folded Reload
	li	a0, 32
	beq	s3, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a2, 0
	li	s1, 0
	mv	s0, s4
	mv	a3, s2
	mv	a4, t2
	mv	t4, a1
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	li	a6, 1025
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s11, a4
	mv	s5, a3
	mv	ra, s0
	add	a2, a2, s10
	slli	a1, s3, 17
	slli	a3, t5, 12
	slli	s1, s1, 2
	slli	s0, t1, 2
	add	a0, t0, a1
	add	a4, a3, s1
	add	a5, a3, s1
	add	a3, a3, s1
	add	s1, t4, a1
	add	a1, a1, a7
	add	a0, a0, a4
	add	a5, a5, s1
	add	a1, a1, a3
	#APP
	vle32.v	v0, (a0)
	vle32.v	v4, (a5)

	#NO_APP
	add	a3, a0, s10
	add	a4, a5, s10
	add	s1, a0, s0
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (a4)

	#NO_APP
	add	a3, a5, s0
	add	a4, a1, s10
	flw	fa2, 0(s7)
	add	a0, a0, s9
	add	a5, a5, s9
	add	s0, s0, a1
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a1, a1, s9
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a3)

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a4)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v8, (a0)
	vle32.v	v12, (a5)

	#NO_APP
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa2
	vse32.v	v8, (a1)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a0, s10, a2
	add	a4, s11, s8
	add	a3, s5, s8
	add	s0, ra, s8
	mv	s1, a2
	bltu	a0, a6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 1023
	bltu	a0, a2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (ra)
	vle32.v	v4, (s5)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s11)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, a2, s6
	add	s11, s11, s10
	add	s5, s5, s10
	add	ra, ra, s10
	bltu	a2, t6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	t1, 0
	mv	a5, t3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a3, 0
	mv	a2, t2
	mv	s1, s2
	mv	s0, a5
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v4, (s1)

	#NO_APP
	flw	fa2, 0(s7)
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a3, a3, s6
	add	s0, s0, s10
	add	s1, s1, s10
	add	a2, a2, s10
	bltu	a3, t6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	t1, t1, 1
	lui	a0, 32
	add	a5, a5, a0
	add	s2, s2, a0
	add	t2, t2, a0
	li	a0, 32
	bne	t1, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	ld	a1, 184(sp)                     # 8-byte Folded Reload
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
	ld	s2, 56(sp)                      # 8-byte Folded Reload
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s4, 32(sp)                      # 8-byte Folded Reload
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	s4, 112(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	li	s1, 1025
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s9, t6, e32, m4, ta, ma
	#NO_APP
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	slli	t3, a1, 2
	slli	s6, s9, 2
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	add	a7, a7, t3
	ld	t5, 136(sp)                     # 8-byte Folded Reload
	add	t5, t5, t3
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	t3, t3, a0
	sd	s2, 128(sp)                     # 8-byte Folded Spill
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	s4, 112(sp)                     # 8-byte Folded Spill
	bgeu	s6, s1, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s0, 0
	slli	t1, s9, 4
	slli	a2, s9, 3
	add	s7, s2, s6
	add	s5, ra, s6
	add	s8, s4, s6
	sub	t2, t1, s6
	add	s10, s2, a2
	add	a5, ra, a2
	add	a2, a2, s4
	add	a1, s2, t1
	add	s1, ra, t1
	add	s11, s2, t2
	add	a6, ra, t2
	add	t2, t2, s4
	add	a3, s4, t1
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 1
	lui	a0, 32
	add	s11, s11, a0
	add	s10, s10, a0
	add	s7, s7, a0
	add	s2, s2, a0
	add	a6, a6, a0
	add	a5, a5, a0
	add	s5, s5, a0
	add	ra, ra, a0
	add	t2, t2, a0
	add	a2, a2, a0
	add	s8, s8, a0
	add	s4, s4, a0
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	li	a0, 32
	beq	s0, a0, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	s0, 208(sp)                     # 8-byte Folded Spill
	li	s0, 0
	li	t0, 0
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	mv	a4, s1
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	li	t6, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t4, a1
	mv	s1, a4
	mv	s3, a3
	add	a0, s4, s0
	add	a1, ra, s0
	add	a3, s8, s0
	add	a4, s5, s0
	#APP
	vle32.v	v0, (a0)
	vle32.v	v4, (a1)

	#NO_APP
	add	a0, a2, s0
	add	a1, a5, s0
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (a4)

	#NO_APP
	add	a3, t2, s0
	add	a4, a6, s0
	#APP
	vle32.v	v16, (a0)
	vle32.v	v20, (a1)

	#NO_APP
	add	a0, s2, s0
	add	a1, s7, s0
	#APP
	vle32.v	v24, (a3)
	vle32.v	v28, (a4)

	#NO_APP
	flw	fa2, 0(a7)
	flw	fa1, 0(t5)
	flw	fa0, 0(t3)
	add	a3, s10, s0
	add	a4, s11, s0
	add	t0, t0, s6
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s6, t0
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
	vse32.v	v16, (a3)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa1
	vfadd.vf	v28, v28, fa2
	vfmul.vf	v28, v28, fa3
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa0
	vse32.v	v24, (a4)

	#NO_APP
	add	s0, s0, t1
	add	a1, t4, t1
	add	a4, s1, t1
	add	a3, s3, t1
	bltu	a0, t6, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	t6, 1024
	li	a0, 1023
	bltu	a0, t0, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s3)
	vle32.v	v4, (s1)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (t4)

	#NO_APP
	add	t0, t0, s9
	add	t4, t4, s6
	add	s1, s1, s6
	add	s3, s3, s6
	bltu	t0, t6, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a3, s2
	mv	a5, ra
	mv	s1, s4
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a5)

	#NO_APP
	flw	fa2, 0(a7)
	flw	fa1, 0(t5)
	flw	fa0, 0(t3)
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a3)

	#NO_APP
	add	s0, s0, s9
	add	s1, s1, s6
	add	a5, a5, s6
	add	a3, a3, s6
	bltu	s0, t6, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a0, 32
	add	s4, s4, a0
	add	ra, ra, a0
	add	s2, s2, a0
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
