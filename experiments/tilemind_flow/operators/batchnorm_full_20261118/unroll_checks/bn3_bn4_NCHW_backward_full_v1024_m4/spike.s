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
	addi	sp, sp, -288
	sd	ra, 280(sp)                     # 8-byte Folded Spill
	sd	s0, 272(sp)                     # 8-byte Folded Spill
	sd	s1, 264(sp)                     # 8-byte Folded Spill
	sd	s2, 256(sp)                     # 8-byte Folded Spill
	sd	s3, 248(sp)                     # 8-byte Folded Spill
	sd	s4, 240(sp)                     # 8-byte Folded Spill
	sd	s5, 232(sp)                     # 8-byte Folded Spill
	sd	s6, 224(sp)                     # 8-byte Folded Spill
	sd	s7, 216(sp)                     # 8-byte Folded Spill
	sd	s8, 208(sp)                     # 8-byte Folded Spill
	sd	s9, 200(sp)                     # 8-byte Folded Spill
	sd	s10, 192(sp)                    # 8-byte Folded Spill
	sd	s11, 184(sp)                    # 8-byte Folded Spill
	sd	a7, 144(sp)                     # 8-byte Folded Spill
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	sd	a5, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	mv	s7, a1
	li	a1, 0
	li	s5, 0
	li	s1, 0
	li	a3, 8
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	ld	a5, 304(sp)
	ld	a3, 296(sp)
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	ld	a3, 288(sp)
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	li	t6, 256
	fmv.w.x	fa5, zero
	li	t4, 257
	lui	s11, 16
	lui	a3, 260096
	fmv.w.x	fa4, a3
	lui	a3, 233472
	fmv.w.x	fa3, a3
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	mv	a6, a4
	mv	s6, s7
	mv	ra, a0
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 0(sp)                       # 8-byte Folded Reload
	addiw	s1, a2, 8
	ld	s5, 40(sp)                      # 8-byte Folded Reload
	addi	s5, s5, 8
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	lui	a5, 2
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	add	ra, ra, a5
	ld	s6, 24(sp)                      # 8-byte Folded Reload
	add	s6, s6, a5
	ld	a6, 32(sp)                      # 8-byte Folded Reload
	add	a6, a6, a5
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 32
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 32
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	a3, a3, a5
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	li	a3, 55
	bltu	a3, a2, .LBB0_30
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
	sd	a1, 16(sp)                      # 8-byte Folded Spill
	slli	a2, a1, 5
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	addi	a1, a2, 32
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	sd	s5, 40(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa2, v28
	vfmv.f.s	fa1, v29
	vfmv.f.s	fa0, v30
	vfmv.f.s	ft0, v31

	#NO_APP
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	fsw	fa2, 0(a1)
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	fsw	fa1, 0(a1)
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	addi	s5, s5, 1
	addi	ra, ra, 1024
	addi	s6, s6, 1024
	fsw	fa0, 0(a1)
	fsw	ft0, 0(a2)
	addi	a6, a6, 1024
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	beq	s5, a1, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	t0, t6, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t2, t0, 1
	slli	a1, s5, 2
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	add	s8, s8, a1
	slli	t1, t0, 2
	li	a7, 0
	bgeu	t2, t4, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	slli	s2, t0, 3
	add	t3, a6, s2
	add	t5, s6, s2
	add	s4, ra, s2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	a7, a7, 1
	lui	s11, 16
	add	t3, t3, s11
	add	t5, t5, s11
	add	s4, s4, s11
	li	a1, 32
	beq	a7, a1, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a3, 0
	li	a5, 0
	mv	a2, s4
	mv	s1, t5
	mv	s0, t3
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s3, s0
	mv	s9, s1
	mv	s10, a2
	add	a3, a3, t2
	slli	a2, a7, 16
	slli	s0, s5, 10
	slli	a5, a5, 2
	add	s1, a0, a2
	add	s11, s0, a5
	add	a1, s7, a2
	add	s1, s1, s11
	add	s11, s0, a5
	add	a2, a2, a4
	add	a1, a1, s11
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a1)

	#NO_APP
	add	s1, s1, t1
	add	a1, a1, t1
	#APP
	vle32.v	v8, (s1)
	vle32.v	v12, (a1)

	#NO_APP
	flw	fa2, 0(s8)
	add	a5, a5, s0
	add	a2, a2, a5
	add	a1, a2, t1
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a2)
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
	add	a1, t2, a3
	add	s0, s3, s2
	add	s1, s9, s2
	add	a2, s10, s2
	mv	a5, a3
	bltu	a1, t4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a1, 255
	bltu	a1, a3, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s10)
	vle32.v	v4, (s9)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s3)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a3, a3, t0
	add	s3, s3, t1
	add	s9, s9, t1
	add	s10, s10, t1
	bltu	a3, t6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	mv	t2, a6
	mv	t3, s6
	mv	a3, ra
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a2, 0
	mv	a5, t2
	mv	s1, t3
	mv	s0, a3
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v4, (s1)

	#NO_APP
	flw	fa2, 0(s8)
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (a5)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a2, a2, t0
	add	s0, s0, t1
	add	s1, s1, t1
	add	a5, a5, t1
	bltu	a2, t6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a7, a7, 1
	add	a3, a3, s11
	add	t3, t3, s11
	add	t2, t2, s11
	li	a1, 32
	bne	a7, a1, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	ld	a5, 168(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a2)
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a1)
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
	ld	a7, 56(sp)                      # 8-byte Folded Reload
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	ld	t1, 32(sp)                      # 8-byte Folded Reload
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a3, 104(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	t1, 112(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 1024
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 1024
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	beq	a3, a1, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t3, t6, e32, m4, ta, ma
	#NO_APP
	sd	a3, 104(sp)                     # 8-byte Folded Spill
	slli	s1, a3, 2
	slli	s8, t3, 1
	ld	s3, 144(sp)                     # 8-byte Folded Reload
	add	s3, s3, s1
	ld	s10, 136(sp)                    # 8-byte Folded Reload
	add	s10, s10, s1
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	s1, s1, a1
	slli	t5, t3, 2
	sd	a7, 128(sp)                     # 8-byte Folded Spill
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	sd	t1, 112(sp)                     # 8-byte Folded Spill
	bgeu	s8, t4, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a3, 0
	slli	s9, t3, 3
	add	s5, a7, s9
	add	s0, a2, s9
	add	t0, t1, s9
	mv	a1, t1
	mv	a6, a2
	mv	t1, a7
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1
	lui	s11, 16
	add	t1, t1, s11
	add	a6, a6, s11
	add	a1, a1, s11
	ld	s5, 168(sp)                     # 8-byte Folded Reload
	add	s5, s5, s11
	ld	s0, 160(sp)                     # 8-byte Folded Reload
	add	s0, s0, s11
	add	t0, t0, s11
	li	a2, 32
	beq	a3, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a3, 176(sp)                     # 8-byte Folded Spill
	li	s4, 0
	mv	a3, t0
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	sd	s5, 168(sp)                     # 8-byte Folded Spill
	mv	a5, a1
	mv	ra, a6
	mv	s11, t1
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s2, s5
	mv	a7, s0
	mv	t2, a3
	#APP
	vle32.v	v0, (a5)
	vle32.v	v4, (ra)

	#NO_APP
	add	a3, a5, t5
	add	s0, ra, t5
	add	a2, s11, t5
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (s0)

	#NO_APP
	flw	fa2, 0(s3)
	flw	fa1, 0(s10)
	flw	fa0, 0(s1)
	add	s4, s4, s8
	add	ra, ra, s9
	add	s6, s8, s4
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s11)

	#NO_APP
	add	s11, s11, s9
	#APP
	vfmul.vf	v12, v12, fa1
	vfadd.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa3
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa0
	vse32.v	v8, (a2)

	#NO_APP
	add	a5, a5, s9
	add	s5, s5, s9
	add	s0, a7, s9
	add	a3, t2, s9
	bltu	s6, t4, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a2, 255
	bltu	a2, s4, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t2)
	vle32.v	v4, (a7)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s2)

	#NO_APP
	add	s4, s4, t3
	add	s2, s2, t5
	add	a7, a7, t5
	add	t2, t2, t5
	bltu	s4, t6, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	t0, a2
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a5, 0
	mv	a2, a7
	mv	s0, t0
	mv	a3, t1
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (s0)

	#NO_APP
	flw	fa2, 0(s3)
	flw	fa1, 0(s10)
	flw	fa0, 0(s1)
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa3
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a2)

	#NO_APP
	add	a5, a5, t3
	add	a3, a3, t5
	add	s0, s0, t5
	add	a2, a2, t5
	bltu	a5, t6, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	add	t1, t1, s11
	add	t0, t0, s11
	add	a7, a7, s11
	li	a1, 32
	bne	a6, a1, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 280(sp)                     # 8-byte Folded Reload
	ld	s0, 272(sp)                     # 8-byte Folded Reload
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	ld	s2, 256(sp)                     # 8-byte Folded Reload
	ld	s3, 248(sp)                     # 8-byte Folded Reload
	ld	s4, 240(sp)                     # 8-byte Folded Reload
	ld	s5, 232(sp)                     # 8-byte Folded Reload
	ld	s6, 224(sp)                     # 8-byte Folded Reload
	ld	s7, 216(sp)                     # 8-byte Folded Reload
	ld	s8, 208(sp)                     # 8-byte Folded Reload
	ld	s9, 200(sp)                     # 8-byte Folded Reload
	ld	s10, 192(sp)                    # 8-byte Folded Reload
	ld	s11, 184(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 288
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
