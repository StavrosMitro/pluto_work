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
	mv	s9, a0
	li	a5, 0
	li	t5, 0
	li	a6, 0
	li	a2, 2
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	ld	s1, 320(sp)
	ld	a2, 312(sp)
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	ld	a2, 304(sp)
	sd	a2, 152(sp)                     # 8-byte Folded Spill
	li	s8, 1024
	fmv.w.x	fa1, zero
	li	s4, 1025
	lui	a2, 260096
	fmv.w.x	fa0, a2
	lui	a2, 229376
	fmv.w.x	fa2, a2
	sd	s1, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	mv	a2, a4
	mv	s1, a1
	mv	s0, a0
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 84(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a7, 8(sp)                       # 8-byte Folded Reload
	addiw	a6, a7, 2
	ld	t5, 48(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 2
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	lui	a3, 2
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	add	s0, s0, a3
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	add	s1, s1, a3
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a3
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a5, 24(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	li	s4, 1025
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
	sd	a6, 8(sp)                       # 8-byte Folded Spill
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	slli	a0, a5, 3
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	mv	a3, s1
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	mv	a4, s0
	sd	t5, 48(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v24
	vfmv.f.s	fa4, v26
	vfmv.f.s	fa3, v28
	vfmv.f.s	fa2, v30

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t5, t5, 1
	lui	a2, 1
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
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
	vsetvli	t0, s8, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa1
	vfmv.s.f	v26, fa1
	vfmv.s.f	v28, fa1
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	s10, t0, 2
	slli	a0, t5, 2
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	s3, s3, a0
	sd	a2, 184(sp)                     # 8-byte Folded Spill
	sd	a3, 144(sp)                     # 8-byte Folded Spill
	sd	a4, 136(sp)                     # 8-byte Folded Spill
	bgeu	s10, s4, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s2, 0
	slli	t1, t0, 1
	slli	s5, t0, 4
	add	s11, t1, t0
	add	a5, a2, s5
	add	t3, a3, s5
	add	t4, a4, s5
	slli	s11, s11, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s2, s2, 1
	lui	a0, 32
	ld	a5, 192(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	add	t3, t3, a0
	add	t4, t4, a0
	li	a0, 32
	beq	s2, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a1, 0
	li	a2, 0
	mv	a3, t4
	mv	s0, t3
	sd	a5, 192(sp)                     # 8-byte Folded Spill
	ld	t2, 176(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	ra, a5
	mv	t6, s0
	mv	a0, a3
	add	a1, a1, s10
	slli	a3, s2, 17
	slli	a5, t5, 12
	slli	a2, a2, 2
	slli	s0, t1, 2
	add	s4, s9, a3
	add	a6, a5, a2
	add	s6, s7, a3
	add	a7, a5, a2
	add	a3, a3, t2
	add	a2, a2, a5
	add	a6, a6, s4
	li	s4, 1025
	add	a7, a7, s6
	add	a2, a2, a3
	#APP
	vle32.v	v0, (a6)
	vle32.v	v2, (a7)

	#NO_APP
	add	a3, a6, s10
	add	a5, a7, s10
	add	s1, a6, s0
	add	a4, a7, s0
	add	a6, a6, s11
	add	a7, a7, s11
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (a5)

	#NO_APP
	#APP
	vle32.v	v8, (s1)
	vle32.v	v10, (a4)

	#NO_APP
	#APP
	vle32.v	v12, (a6)
	vle32.v	v14, (a7)

	#NO_APP
	flw	fa5, 0(s3)
	add	a3, a2, s10
	add	s0, s0, a2
	add	a4, a2, s11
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
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (s0)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (a4)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a4, s10, a1
	add	a5, ra, s5
	add	s0, t6, s5
	add	a3, a0, s5
	mv	a2, a1
	bltu	a4, s4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a2, 1023
	bltu	a2, a1, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (t6)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (ra)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a1, a1, t0
	add	ra, ra, s10
	add	t6, t6, s10
	add	a0, a0, s10
	bltu	a1, s8, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	t2, 0
	mv	s1, a2
	mv	s0, a3
	mv	a1, a4
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a5, 0
	mv	a2, s1
	mv	a3, s0
	mv	a4, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a3)

	#NO_APP
	flw	fa5, 0(s3)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a2)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a5, a5, t0
	add	a4, a4, s10
	add	a3, a3, s10
	add	a2, a2, s10
	bltu	a5, s8, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	t2, t2, 1
	lui	a0, 32
	add	a1, a1, a0
	add	s0, s0, a0
	add	s1, s1, a0
	li	a0, 32
	bne	t2, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	li	s10, 1025
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s2, 120(sp)                     # 8-byte Folded Reload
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
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s5, 144(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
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
	vsetvli	t4, s8, e32, m4, ta, ma
	#NO_APP
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 2
	slli	a0, t4, 1
	ld	s4, 160(sp)                     # 8-byte Folded Reload
	add	s4, s4, a1
	ld	s6, 152(sp)                     # 8-byte Folded Reload
	add	s6, s6, a1
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	slli	t1, t4, 2
	sd	s5, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	s1, 128(sp)                     # 8-byte Folded Spill
	bgeu	a0, s10, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a5, 0
	slli	s0, t4, 3
	add	a3, s5, s0
	add	t2, s3, s0
	add	t5, s1, s0
	mv	t0, s1
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a5, 192(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	lui	a2, 32
	add	s5, s5, a2
	add	s3, s3, a2
	add	t0, t0, a2
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	add	t2, t2, a2
	add	t5, t5, a2
	li	a2, 32
	beq	a5, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a5, 192(sp)                     # 8-byte Folded Spill
	li	a2, 0
	mv	s11, t5
	mv	s1, t2
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	mv	a4, a3
	mv	t6, t0
	mv	ra, s3
	mv	s10, s5
	li	t3, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a7, a4
	mv	a6, s1
	mv	s2, s11
	#APP
	vle32.v	v0, (t6)
	vle32.v	v4, (ra)

	#NO_APP
	add	a4, t6, t1
	add	s1, ra, t1
	add	a5, s10, t1
	#APP
	vle32.v	v8, (a4)
	vle32.v	v12, (s1)

	#NO_APP
	flw	fa5, 0(s4)
	flw	fa4, 0(s6)
	flw	fa3, 0(a1)
	add	a2, a2, a0
	add	ra, ra, s0
	add	a3, a0, a2
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s10)

	#NO_APP
	add	s10, s10, s0
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a5)

	#NO_APP
	add	t6, t6, s0
	add	a4, a7, s0
	add	s1, a6, s0
	add	s11, s11, s0
	bltu	a3, t3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	s10, 1025
	li	a3, 1023
	bltu	a3, a2, .LBB0_21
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
	add	a2, a2, t4
	add	a7, a7, t1
	add	a6, a6, t1
	add	s2, s2, t1
	bltu	a2, s8, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	t0, 0
	mv	a2, s1
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a3, s5
	mv	a0, s3
	mv	s1, a2
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a0)

	#NO_APP
	flw	fa5, 0(s4)
	flw	fa4, 0(s6)
	flw	fa3, 0(a1)
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a3)

	#NO_APP
	add	s0, s0, t4
	add	s1, s1, t1
	add	a0, a0, t1
	add	a3, a3, t1
	bltu	s0, s8, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	t0, t0, 1
	lui	a0, 32
	add	a2, a2, a0
	add	s3, s3, a0
	add	s5, s5, a0
	li	a0, 32
	bne	t0, a0, .LBB0_27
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
