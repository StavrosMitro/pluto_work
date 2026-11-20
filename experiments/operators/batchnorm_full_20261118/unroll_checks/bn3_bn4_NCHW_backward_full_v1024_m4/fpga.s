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
	addi	sp, sp, -304
	sd	ra, 296(sp)                     # 8-byte Folded Spill
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	sd	s2, 272(sp)                     # 8-byte Folded Spill
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	sd	s4, 256(sp)                     # 8-byte Folded Spill
	sd	s5, 248(sp)                     # 8-byte Folded Spill
	sd	s6, 240(sp)                     # 8-byte Folded Spill
	sd	s7, 232(sp)                     # 8-byte Folded Spill
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	sd	s9, 216(sp)                     # 8-byte Folded Spill
	sd	s10, 208(sp)                    # 8-byte Folded Spill
	sd	s11, 200(sp)                    # 8-byte Folded Spill
	sd	a7, 160(sp)                     # 8-byte Folded Spill
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	mv	s7, a1
	mv	s10, a0
	li	a2, 0
	li	t5, 0
	li	a0, 0
	li	a1, 8
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	ld	a3, 320(sp)
	ld	a1, 312(sp)
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 304(sp)
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	li	s8, 256
	fmv.w.x	fa1, zero
	li	s9, 257
	lui	s11, 16
	lui	a1, 260096
	fmv.w.x	fa0, a1
	lui	a1, 233472
	fmv.w.x	fa2, a1
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	a7, a4
	mv	t0, s7
	mv	t1, s10
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 84(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	addiw	a0, a5, 8
	ld	t5, 48(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 8
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	lui	a3, 2
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	add	t1, t1, a3
	ld	t0, 32(sp)                      # 8-byte Folded Reload
	add	t0, t0, a3
	ld	a7, 40(sp)                      # 8-byte Folded Reload
	add	a7, a7, a3
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 32
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 32
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	li	a1, 55
	bltu	a1, a5, .LBB0_30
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
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	slli	a0, a2, 5
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 32
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	sd	a7, 40(sp)                      # 8-byte Folded Spill
	sd	t0, 32(sp)                      # 8-byte Folded Spill
	sd	t1, 16(sp)                      # 8-byte Folded Spill
	sd	t5, 48(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v28
	vfmv.f.s	fa4, v29
	vfmv.f.s	fa3, v30
	vfmv.f.s	fa2, v31

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	fsw	fa5, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	fsw	fa4, 0(a0)
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	ld	a6, 152(sp)                     # 8-byte Folded Reload
	add	a6, a6, a1
	addi	t5, t5, 1
	addi	t1, t1, 1024
	addi	t0, t0, 1024
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a6)
	addi	a7, a7, 1024
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	beq	t5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	t6, s8, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa1
	vfmv.s.f	v29, fa1
	vfmv.s.f	v30, fa1
	vfmv.s.f	v31, fa1

	#NO_APP
	slli	s4, t6, 1
	slli	a0, t5, 2
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	add	s3, s3, a0
	slli	ra, t6, 2
	bgeu	s4, s9, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s2, 0
	slli	s5, t6, 3
	add	t2, a7, s5
	add	t3, t0, s5
	add	t4, t1, s5
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s2, s2, 1
	lui	s11, 16
	add	t2, t2, s11
	add	t3, t3, s11
	add	t4, t4, s11
	li	a0, 32
	beq	s2, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a0, 0
	li	a4, 0
	mv	a3, t4
	mv	s1, t3
	mv	a5, t2
	ld	a6, 176(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s0, a5
	mv	a2, s1
	mv	a1, a3
	add	a0, a0, s4
	slli	a3, s2, 16
	slli	a5, t5, 10
	slli	a4, a4, 2
	add	s1, s10, a3
	add	s11, a5, a4
	add	s6, s7, a3
	add	s1, s1, s11
	add	s11, a5, a4
	add	a3, a3, a6
	add	s6, s6, s11
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (s6)

	#NO_APP
	add	s1, s1, ra
	add	s6, s6, ra
	#APP
	vle32.v	v8, (s1)
	vle32.v	v12, (s6)

	#NO_APP
	flw	fa5, 0(s3)
	add	a4, a4, a5
	add	a3, a3, a4
	add	a4, a3, ra
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a3)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a4)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	s6, s4, a0
	add	a5, s0, s5
	add	s1, a2, s5
	add	a3, a1, s5
	mv	a4, a0
	bltu	s6, s9, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a3, 255
	bltu	a3, a0, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a1)
	vle32.v	v4, (a2)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, a0, t6
	add	s0, s0, ra
	add	a2, a2, ra
	add	a1, a1, ra
	bltu	a0, s8, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	t2, 0
	mv	a1, a7
	mv	a2, t0
	mv	a0, t1
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	s1, 0
	mv	a4, a1
	mv	a3, a2
	mv	a5, a0
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)
	vle32.v	v4, (a3)

	#NO_APP
	flw	fa5, 0(s3)
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a4)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	s1, s1, t6
	add	a5, a5, ra
	add	a3, a3, ra
	add	a4, a4, ra
	bltu	s1, s8, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	t2, t2, 1
	add	a0, a0, s11
	add	a2, a2, s11
	add	a1, a1, s11
	li	a3, 32
	bne	t2, a3, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s2, 184(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	a1, %pcrel_lo(.Lpcrel_hi0)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 84(sp)                     # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s2, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s5, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 32(sp)                      # 8-byte Folded Reload
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1024
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	s5, 144(sp)                     # 8-byte Folded Reload
	addi	s5, s5, 1024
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
	vsetvli	t5, s8, e32, m4, ta, ma
	#NO_APP
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 2
	slli	t4, t5, 1
	ld	s6, 160(sp)                     # 8-byte Folded Reload
	add	s6, s6, a1
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	slli	t1, t5, 2
	sd	s5, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	a5, 128(sp)                     # 8-byte Folded Spill
	bgeu	t4, s9, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s1, 0
	slli	a3, t5, 3
	add	s0, s5, a3
	add	t2, s3, a3
	add	t3, a5, a3
	mv	t0, a5
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	lui	s11, 16
	add	s5, s5, s11
	add	s3, s3, s11
	add	t0, t0, s11
	ld	s0, 184(sp)                     # 8-byte Folded Reload
	add	s0, s0, s11
	add	t2, t2, s11
	add	t3, t3, s11
	li	a2, 32
	beq	s1, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	li	a2, 0
	mv	s4, t3
	mv	a4, t2
	sd	s0, 184(sp)                     # 8-byte Folded Spill
	mv	s1, s0
	mv	t6, t0
	mv	s11, s3
	mv	ra, s5
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a7, s1
	mv	a6, a4
	mv	s2, s4
	#APP
	vle32.v	v0, (t6)
	vle32.v	v4, (s11)

	#NO_APP
	add	a4, t6, t1
	add	s1, s11, t1
	add	a5, ra, t1
	#APP
	vle32.v	v8, (a4)
	vle32.v	v12, (s1)

	#NO_APP
	flw	fa5, 0(s6)
	flw	fa4, 0(a0)
	flw	fa3, 0(a1)
	add	a2, a2, t4
	add	s11, s11, a3
	add	s0, t4, a2
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (ra)

	#NO_APP
	add	ra, ra, a3
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a5)

	#NO_APP
	add	t6, t6, a3
	add	s1, a7, a3
	add	a4, a6, a3
	add	s4, s4, a3
	bltu	s0, s9, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	a4, 255
	bltu	a4, a2, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s2)
	vle32.v	v4, (a6)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a7)

	#NO_APP
	add	a2, a2, t5
	add	a7, a7, t1
	add	a6, a6, t1
	add	s2, s2, t1
	bltu	a2, s8, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	t0, 0
	mv	a2, a5
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a3, s5
	mv	a5, s3
	mv	s1, a2
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a5)

	#NO_APP
	flw	fa5, 0(s6)
	flw	fa4, 0(a0)
	flw	fa3, 0(a1)
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a3)

	#NO_APP
	add	s0, s0, t5
	add	s1, s1, t1
	add	a5, a5, t1
	add	a3, a3, t1
	bltu	s0, s8, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	t0, t0, 1
	add	a2, a2, s11
	add	s3, s3, s11
	add	s5, s5, s11
	li	a3, 32
	bne	t0, a3, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 296(sp)                     # 8-byte Folded Reload
	ld	s0, 288(sp)                     # 8-byte Folded Reload
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	s2, 272(sp)                     # 8-byte Folded Reload
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	ld	s4, 256(sp)                     # 8-byte Folded Reload
	ld	s5, 248(sp)                     # 8-byte Folded Reload
	ld	s6, 240(sp)                     # 8-byte Folded Reload
	ld	s7, 232(sp)                     # 8-byte Folded Reload
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	ld	s9, 216(sp)                     # 8-byte Folded Reload
	ld	s10, 208(sp)                    # 8-byte Folded Reload
	ld	s11, 200(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 304
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
