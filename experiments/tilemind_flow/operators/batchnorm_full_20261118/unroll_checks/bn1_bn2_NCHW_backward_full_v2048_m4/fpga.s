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
	mv	s5, a7
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	mv	t2, a1
	mv	s6, a0
	li	a2, 0
	li	t5, 0
	li	a0, 0
	li	a1, 2
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	ld	a3, 368(sp)
	ld	a1, 360(sp)
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 352(sp)
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	li	s0, 1024
	fmv.w.x	fa1, zero
	li	s3, 1025
	lui	a1, 260096
	fmv.w.x	fa0, a1
	lui	a1, 229376
	fmv.w.x	fa2, a1
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	a7, a4
	mv	t0, t2
	mv	t1, s6
	sd	s6, 232(sp)                     # 8-byte Folded Spill
	sd	s5, 160(sp)                     # 8-byte Folded Spill
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	sd	t2, 176(sp)                     # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 84(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	addiw	a0, a5, 2
	ld	t5, 48(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 2
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	lui	a3, 2
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	add	t1, t1, a3
	ld	t0, 32(sp)                      # 8-byte Folded Reload
	add	t0, t0, a3
	ld	a7, 40(sp)                      # 8-byte Folded Reload
	add	a7, a7, a3
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	s6, 232(sp)                     # 8-byte Folded Reload
	li	a1, 29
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
	slli	a0, a2, 3
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 224(sp)                     # 8-byte Folded Spill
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
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	fsw	fa5, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	fsw	fa4, 0(a0)
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	add	a0, s5, a1
	ld	s9, 152(sp)                     # 8-byte Folded Reload
	add	s9, s9, a1
	addi	t5, t5, 1
	lui	a1, 1
	add	t1, t1, a1
	add	t0, t0, a1
	fsw	fa3, 0(a0)
	fsw	fa2, 0(s9)
	add	a7, a7, a1
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	li	s3, 1025
	beq	t5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	s2, s0, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa1
	vfmv.s.f	v29, fa1
	vfmv.s.f	v30, fa1
	vfmv.s.f	v31, fa1

	#NO_APP
	slli	s11, s2, 2
	slli	a0, t5, 2
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	s5, s5, a0
	bgeu	s11, s3, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s3, 0
	slli	t6, s2, 1
	slli	s7, s2, 4
	add	s4, t6, s2
	add	t2, a7, s7
	add	t3, t0, s7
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
	li	a5, 0
	mv	a3, t4
	mv	a1, t3
	mv	s0, t2
	ld	s8, 184(sp)                     # 8-byte Folded Reload
	ld	s9, 176(sp)                     # 8-byte Folded Reload
	li	a6, 1025
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s10, s0
	mv	ra, a1
	mv	a0, a3
	add	s1, s1, s11
	slli	a1, s3, 17
	slli	a3, t5, 12
	slli	a5, a5, 2
	slli	s0, t6, 2
	add	a2, s6, a1
	add	a4, a3, a5
	add	s6, a3, a5
	add	a3, a3, a5
	add	a5, s9, a1
	add	a1, a1, s8
	add	a2, a2, a4
	add	a5, a5, s6
	add	a1, a1, a3
	#APP
	vle32.v	v0, (a2)
	vle32.v	v4, (a5)

	#NO_APP
	add	a3, a2, s11
	add	a4, a5, s11
	add	s6, a2, s0
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (a4)

	#NO_APP
	add	a3, a5, s0
	add	a4, a1, s11
	flw	fa5, 0(s5)
	add	a2, a2, s4
	add	a5, a5, s4
	add	s0, s0, a1
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a1)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a1, a1, s4
	#APP
	vle32.v	v0, (s6)
	vle32.v	v4, (a3)

	#NO_APP
	ld	s6, 232(sp)                     # 8-byte Folded Reload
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
	#APP
	vle32.v	v8, (a2)
	vle32.v	v12, (a5)

	#NO_APP
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a1)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a2, s11, s1
	add	s0, s10, s7
	add	a1, ra, s7
	add	a3, a0, s7
	mv	a5, s1
	bltu	a2, a6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s0, 1024
	li	a1, 1023
	bltu	a1, s1, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a0)
	vle32.v	v4, (ra)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s10)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	s1, s1, s2
	add	s10, s10, s11
	add	ra, ra, s11
	add	a0, a0, s11
	bltu	s1, s0, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	t2, 0
	mv	s1, a7
	mv	a0, t0
	mv	a1, t1
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a5, 0
	mv	a2, s1
	mv	a3, a0
	mv	a4, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v4, (a3)

	#NO_APP
	flw	fa5, 0(s5)
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a2)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a5, a5, s2
	add	a4, a4, s11
	add	a3, a3, s11
	add	a2, a2, s11
	bltu	a5, s0, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	t2, t2, 1
	lui	a2, 32
	add	a1, a1, a2
	add	a0, a0, a2
	add	s1, s1, a2
	li	a2, 32
	bne	t2, a2, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s2, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s4, 224(sp)                     # 8-byte Folded Reload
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
	bne	s1, s4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	ld	t4, 32(sp)                      # 8-byte Folded Reload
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
	ld	t4, 136(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s6, 144(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	li	s0, 1024
	li	s3, 1025
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t3, s0, e32, m4, ta, ma
	#NO_APP
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	slli	a3, a1, 2
	slli	s4, t3, 2
	add	a1, s5, a3
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	s2, a2, a3
	sd	s6, 144(sp)                     # 8-byte Folded Spill
	sd	t4, 136(sp)                     # 8-byte Folded Spill
	sd	s11, 128(sp)                    # 8-byte Folded Spill
	bgeu	s4, s3, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a5, 0
	slli	a6, t3, 4
	slli	a2, t3, 3
	add	ra, s6, s4
	add	s7, t4, s4
	add	s0, s11, s4
	sub	t1, a6, s4
	add	t5, s6, a2
	add	t6, t4, a2
	add	a7, s11, a2
	add	s5, s6, a6
	add	s8, t4, a6
	add	s9, s6, t1
	add	t0, t4, t1
	add	t1, t1, s11
	add	a3, s11, a6
	mv	s3, s11
	sd	t3, 192(sp)                     # 8-byte Folded Spill
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a5, 224(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	lui	a2, 32
	add	s9, t0, a2
	add	t5, s8, a2
	add	ra, ra, a2
	add	s6, s6, a2
	add	t0, t1, a2
	add	t6, s10, a2
	add	s7, s7, a2
	add	t4, t4, a2
	add	t1, s11, a2
	add	a7, a7, a2
	add	s0, s0, a2
	add	s3, s3, a2
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	add	s5, s5, a2
	ld	s8, 208(sp)                     # 8-byte Folded Reload
	add	s8, s8, a2
	ld	a3, 200(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	li	a2, 32
	beq	a5, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	t4, 240(sp)                     # 8-byte Folded Spill
	sd	a5, 224(sp)                     # 8-byte Folded Spill
	li	a4, 0
	li	a5, 0
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	mv	t2, a3
	sd	s8, 208(sp)                     # 8-byte Folded Spill
	mv	t4, s8
	sd	s5, 216(sp)                     # 8-byte Folded Spill
	mv	t3, s5
	mv	s11, t1
	mv	t1, t0
	mv	t0, s9
	mv	s9, s0
	mv	s8, t5
	mv	s10, t6
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s5, t3
	mv	t6, t4
	mv	t5, t2
	add	s0, s3, a4
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	add	a2, s9, a4
	add	a3, s7, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, a7, a4
	add	s0, s10, a4
	#APP
	vle32.v	v8, (a2)
	vle32.v	v12, (a3)

	#NO_APP
	add	a2, s11, a4
	add	a3, t1, a4
	#APP
	vle32.v	v16, (s1)
	vle32.v	v20, (s0)

	#NO_APP
	add	s1, s6, a4
	add	s0, ra, a4
	#APP
	vle32.v	v24, (a2)
	vle32.v	v28, (a3)

	#NO_APP
	flw	fa5, 0(a1)
	flw	fa4, 0(a0)
	flw	fa3, 0(s2)
	add	a2, s8, a4
	add	a3, t0, a4
	add	a5, a5, s4
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, s4, a5
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (s0)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa4
	vfadd.vf	v20, v20, fa5
	vfmul.vf	v20, v20, fa2
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (a2)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa4
	vfadd.vf	v28, v28, fa5
	vfmul.vf	v28, v28, fa2
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa3
	vse32.v	v24, (a3)

	#NO_APP
	add	a4, a4, a6
	add	t3, t3, a6
	add	t4, t4, a6
	add	t2, t2, a6
	li	a2, 1025
	bltu	s1, a2, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	ld	t4, 240(sp)                     # 8-byte Folded Reload
	mv	s0, s9
	li	a2, 1024
	li	a3, 1023
	ld	t3, 192(sp)                     # 8-byte Folded Reload
	bltu	a3, a5, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t5)
	vle32.v	v4, (t6)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s5)

	#NO_APP
	add	a5, a5, t3
	add	s5, s5, s4
	add	t6, t6, s4
	add	t5, t5, s4
	bltu	a5, a2, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	t0, t4
	mv	t1, s11
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a3, s6
	mv	a5, t0
	mv	s1, t1
	li	a2, 1024
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a5)

	#NO_APP
	flw	fa5, 0(a1)
	flw	fa4, 0(a0)
	flw	fa3, 0(s2)
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a3)

	#NO_APP
	add	s0, s0, t3
	add	s1, s1, s4
	add	a5, a5, s4
	add	a3, a3, s4
	bltu	s0, a2, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a2, 32
	add	t1, t1, a2
	add	t0, t0, a2
	add	s6, s6, a2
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
