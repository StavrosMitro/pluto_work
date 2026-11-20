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
	addi	sp, sp, -352
	sd	ra, 344(sp)                     # 8-byte Folded Spill
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	sd	s2, 320(sp)                     # 8-byte Folded Spill
	sd	s3, 312(sp)                     # 8-byte Folded Spill
	sd	s4, 304(sp)                     # 8-byte Folded Spill
	sd	s5, 296(sp)                     # 8-byte Folded Spill
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	sd	s7, 280(sp)                     # 8-byte Folded Spill
	sd	s8, 272(sp)                     # 8-byte Folded Spill
	sd	s9, 264(sp)                     # 8-byte Folded Spill
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	sd	s11, 248(sp)                    # 8-byte Folded Spill
	mv	s6, a7
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	li	s1, 0
	li	t5, 0
	li	t0, 0
	li	a2, 2
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	ld	a7, 368(sp)
	ld	a2, 360(sp)
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	ld	a2, 352(sp)
	sd	a2, 152(sp)                     # 8-byte Folded Spill
	li	s0, 1024
	fmv.w.x	fa1, zero
	li	s10, 1025
	lui	a2, 260096
	fmv.w.x	fa0, a2
	lui	a2, 229376
	fmv.w.x	fa2, a2
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	sd	a7, 56(sp)                      # 8-byte Folded Spill
	mv	a2, a4
	mv	a3, a1
	mv	t1, a0
	sd	s6, 160(sp)                     # 8-byte Folded Spill
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 84(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a7, 8(sp)                       # 8-byte Folded Reload
	addiw	t0, a7, 2
	ld	t5, 48(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 2
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	lui	a5, 2
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	add	t1, t1, a5
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, a5
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a5
	sd	a0, 64(sp)                      # 8-byte Folded Spill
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
	sd	t0, 8(sp)                       # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	slli	a0, s1, 3
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	mv	s1, a3
	sd	t1, 16(sp)                      # 8-byte Folded Spill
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
	add	a0, a0, a6
	fsw	fa5, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a6
	fsw	fa4, 0(a0)
	ld	s6, 160(sp)                     # 8-byte Folded Reload
	add	a0, s6, a6
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a6
	addi	t5, t5, 1
	lui	a2, 1
	add	t1, t1, a2
	add	s1, a5, a2
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a6, 240(sp)                     # 8-byte Folded Reload
	add	a2, a2, a6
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
	vsetvli	a7, s0, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa1
	vfmv.s.f	v26, fa1
	vfmv.s.f	v28, fa1
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	t6, a7, 2
	slli	a0, t5, 2
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	mv	a6, a0
	add	s5, s5, a0
	sd	a2, 240(sp)                     # 8-byte Folded Spill
	bgeu	t6, s10, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s3, 0
	slli	t0, a7, 1
	slli	s7, a7, 4
	add	s4, t0, a7
	add	t2, a2, s7
	mv	a5, s1
	add	t3, s1, s7
	add	t4, t1, s7
	slli	s4, s4, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s3, s3, 1
	lui	a0, 32
	add	t2, t2, a0
	add	t3, t3, a0
	add	t4, t4, a0
	li	a0, 32
	beq	s3, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	s1, 0
	li	a4, 0
	mv	a3, t4
	mv	a1, t3
	mv	s0, t2
	ld	s8, 176(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s11, s0
	mv	s2, a1
	mv	s9, a3
	add	s1, s1, t6
	slli	a1, s3, 17
	slli	a3, t5, 12
	slli	a4, a4, 2
	slli	s0, t0, 2
	ld	s10, 224(sp)                    # 8-byte Folded Reload
	add	s10, s10, a1
	add	ra, a3, a4
	ld	s6, 232(sp)                     # 8-byte Folded Reload
	add	s6, s6, a1
	add	a2, a3, a4
	add	a1, a1, s8
	add	a3, a3, a4
	add	s10, s10, ra
	add	s6, s6, a2
	add	a1, a1, a3
	#APP
	vle32.v	v0, (s10)
	vle32.v	v2, (s6)

	#NO_APP
	add	a3, s10, t6
	add	a0, s6, t6
	add	a2, s10, s0
	add	a4, s6, s0
	add	s10, s10, s4
	add	s6, s6, s4
	#APP
	vle32.v	v4, (a3)
	vle32.v	v6, (a0)

	#NO_APP
	#APP
	vle32.v	v8, (a2)
	vle32.v	v10, (a4)

	#NO_APP
	#APP
	vle32.v	v12, (s10)
	vle32.v	v14, (s6)

	#NO_APP
	li	s10, 1025
	flw	fa5, 0(s5)
	add	a2, a1, t6
	add	s0, s0, a1
	add	a3, a1, s4
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a1)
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
	vse32.v	v12, (a3)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a2, t6, s1
	add	s0, s11, s7
	add	a1, s2, s7
	add	a3, s9, s7
	mv	a4, s1
	bltu	a2, s10, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s0, 1024
	li	a0, 1023
	bltu	a0, s1, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s9)
	vle32.v	v2, (s2)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s11)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	s1, s1, a7
	add	s11, s11, t6
	add	s2, s2, t6
	add	s9, s9, t6
	bltu	s1, s0, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	t2, 0
	mv	t0, a2
	mv	a5, s1
	mv	a1, t1
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a0, 0
	mv	a2, t0
	mv	a3, s1
	mv	a4, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (a3)

	#NO_APP
	flw	fa5, 0(s5)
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
	add	a0, a0, a7
	add	a4, a4, t6
	add	a3, a3, t6
	add	a2, a2, t6
	bltu	a0, s0, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	t2, t2, 1
	lui	a0, 32
	add	a1, a1, a0
	add	s1, s1, a0
	add	t0, t0, a0
	li	a0, 32
	bne	t2, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s2, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s2)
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
	addi	s2, s2, 4
	bne	s1, s3, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 32(sp)                      # 8-byte Folded Reload
	ld	s11, 40(sp)                     # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	s11, 128(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s6, 160(sp)                     # 8-byte Folded Reload
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	li	s0, 1024
	li	s10, 1025
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t2, s0, e32, m2, ta, ma
	#NO_APP
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	slli	a3, a1, 2
	slli	s4, t2, 2
	add	a1, s6, a3
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	ra, a2, a3
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	s11, 128(sp)                    # 8-byte Folded Spill
	bgeu	s4, s10, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	t5, 0
	slli	a6, t2, 4
	slli	a2, t2, 3
	add	s1, a4, s4
	add	s7, s3, s4
	add	s9, s11, s4
	sub	t1, a6, s4
	add	s8, a4, a2
	add	s10, s3, a2
	add	a7, s11, a2
	add	t3, a4, a6
	add	t4, s3, a6
	add	t0, a4, t1
	add	a5, s3, t1
	add	t1, t1, s11
	add	a3, s11, a6
	mv	t6, s11
	mv	s5, s3
	mv	s6, a4
	sd	t2, 184(sp)                     # 8-byte Folded Spill
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	t5, 216(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1
	lui	a2, 32
	add	t0, t0, a2
	add	s8, s8, a2
	add	s1, ra, a2
	add	s6, s6, a2
	add	a5, t1, a2
	add	s10, s10, a2
	add	s7, s7, a2
	add	s5, s2, a2
	add	t1, s11, a2
	add	a7, a7, a2
	add	s9, s9, a2
	add	t6, s3, a2
	ld	t3, 208(sp)                     # 8-byte Folded Reload
	add	t3, t3, a2
	ld	t4, 200(sp)                     # 8-byte Folded Reload
	add	t4, t4, a2
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	li	a2, 32
	mv	ra, a4
	beq	t5, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	s7, 240(sp)                     # 8-byte Folded Spill
	sd	t5, 216(sp)                     # 8-byte Folded Spill
	li	a4, 0
	mv	s11, t1
	mv	t1, a5
	li	a5, 0
	sd	a3, 192(sp)                     # 8-byte Folded Spill
	mv	t2, a3
	sd	t4, 200(sp)                     # 8-byte Folded Spill
	sd	t3, 208(sp)                     # 8-byte Folded Spill
	mv	s7, ra
	mv	ra, s1
	mv	s3, t6
	mv	s2, s5
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s5, t3
	mv	t6, t4
	mv	t5, t2
	add	s0, s3, a4
	add	s1, s2, a4
	add	a2, s9, a4
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	add	a3, a3, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, a7, a4
	add	s0, s10, a4
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (a3)

	#NO_APP
	add	a2, s11, a4
	add	a3, t1, a4
	#APP
	vle32.v	v8, (s1)
	vle32.v	v10, (s0)

	#NO_APP
	add	s1, s6, a4
	add	s0, ra, a4
	#APP
	vle32.v	v12, (a2)
	vle32.v	v14, (a3)

	#NO_APP
	flw	fa5, 0(a1)
	flw	fa4, 0(a0)
	flw	fa3, 0(s7)
	add	a2, s8, a4
	add	a3, t0, a4
	add	a5, a5, s4
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, s4, a5
	#APP
	vfmul.vf	v6, v6, fa4
	vfadd.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vf	v4, v4, fa3
	vse32.v	v4, (s0)

	#NO_APP
	#APP
	vfmul.vf	v10, v10, fa4
	vfadd.vf	v10, v10, fa5
	vfmul.vf	v10, v10, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a2)

	#NO_APP
	#APP
	vfmul.vf	v14, v14, fa4
	vfadd.vf	v14, v14, fa5
	vfmul.vf	v14, v14, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vf	v12, v12, fa3
	vse32.v	v12, (a3)

	#NO_APP
	add	a4, a4, a6
	add	t3, t3, a6
	add	t4, t4, a6
	add	t2, t2, a6
	li	a2, 1025
	bltu	s1, a2, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	mv	a4, s7
	ld	s7, 240(sp)                     # 8-byte Folded Reload
	li	a2, 1024
	li	a3, 1023
	ld	t2, 184(sp)                     # 8-byte Folded Reload
	bltu	a3, a5, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t5)
	vle32.v	v2, (t6)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s5)

	#NO_APP
	add	a5, a5, t2
	add	s5, s5, s4
	add	t6, t6, s4
	add	t5, t5, s4
	bltu	a5, a2, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	a7, a4
	mv	t0, s3
	mv	t1, s11
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a3, a7
	mv	a5, t0
	mv	s1, t1
	li	a2, 1024
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v2, (a5)

	#NO_APP
	flw	fa5, 0(a1)
	flw	fa4, 0(a0)
	flw	fa3, 0(ra)
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa2
	vfsub.vv	v0, v0, v2
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a3)

	#NO_APP
	add	s0, s0, t2
	add	s1, s1, s4
	add	a5, a5, s4
	add	a3, a3, s4
	bltu	s0, a2, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a2, 32
	add	t1, t1, a2
	add	t0, t0, a2
	add	a7, a7, a2
	li	a2, 32
	bne	a6, a2, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 344(sp)                     # 8-byte Folded Reload
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	ld	s1, 328(sp)                     # 8-byte Folded Reload
	ld	s2, 320(sp)                     # 8-byte Folded Reload
	ld	s3, 312(sp)                     # 8-byte Folded Reload
	ld	s4, 304(sp)                     # 8-byte Folded Reload
	ld	s5, 296(sp)                     # 8-byte Folded Reload
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	s7, 280(sp)                     # 8-byte Folded Reload
	ld	s8, 272(sp)                     # 8-byte Folded Reload
	ld	s9, 264(sp)                     # 8-byte Folded Reload
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 352
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
