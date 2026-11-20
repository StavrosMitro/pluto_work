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
	addi	sp, sp, -368
	sd	ra, 360(sp)                     # 8-byte Folded Spill
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	sd	s1, 344(sp)                     # 8-byte Folded Spill
	sd	s2, 336(sp)                     # 8-byte Folded Spill
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	sd	s4, 320(sp)                     # 8-byte Folded Spill
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	sd	s6, 304(sp)                     # 8-byte Folded Spill
	sd	s7, 296(sp)                     # 8-byte Folded Spill
	sd	s8, 288(sp)                     # 8-byte Folded Spill
	sd	s9, 280(sp)                     # 8-byte Folded Spill
	sd	s10, 272(sp)                    # 8-byte Folded Spill
	sd	s11, 264(sp)                    # 8-byte Folded Spill
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	mv	s0, a0
	li	a3, 0
	li	t1, 0
	li	a6, 0
	li	a2, 2
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	ld	a5, 384(sp)
	ld	a2, 376(sp)
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	ld	a2, 368(sp)
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	li	t3, 1024
	fmv.w.x	fa1, zero
	li	t5, 1025
	lui	a2, 260096
	fmv.w.x	fa0, a2
	lui	a2, 229376
	fmv.w.x	fa2, a2
	sd	a5, 120(sp)                     # 8-byte Folded Spill
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	a2, a1
	mv	s1, a0
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	sd	a7, 168(sp)                     # 8-byte Folded Spill
	fsw	fa1, 12(sp)                     # 4-byte Folded Spill
	fsw	fa0, 92(sp)                     # 4-byte Folded Spill
	fsw	fa2, 8(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	li	t5, 1025
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	addiw	a6, a0, 2
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	addi	t1, t1, 2
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	lui	a4, 2
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a4
	ld	a5, 48(sp)                      # 8-byte Folded Reload
	add	a5, a5, a4
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, a4
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	ld	s0, 248(sp)                     # 8-byte Folded Reload
	li	a1, 29
	bltu	a1, a0, .LBB0_30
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
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	mv	a7, a5
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	mv	a3, a2
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	mv	a5, s1
	sd	t1, 56(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v28
	vfmv.f.s	fa4, v29
	vfmv.f.s	fa3, v30
	vfmv.f.s	fa2, v31

	#NO_APP
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	s2, 168(sp)                     # 8-byte Folded Reload
	add	a0, s2, a2
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t1, t1, 1
	lui	a2, 1
	ld	a5, 208(sp)                     # 8-byte Folded Reload
	add	a5, a5, a2
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a7, 224(sp)                     # 8-byte Folded Reload
	add	a7, a7, a2
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	beq	t1, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	t2, t3, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa1
	vfmv.s.f	v29, fa1
	vfmv.s.f	v30, fa1
	vfmv.s.f	v31, fa1

	#NO_APP
	slli	s11, t2, 3
	slli	a0, t1, 2
	ld	s2, 96(sp)                      # 8-byte Folded Reload
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	add	s2, s2, a0
	slli	t0, t2, 2
	sd	a7, 224(sp)                     # 8-byte Folded Spill
	sd	a3, 216(sp)                     # 8-byte Folded Spill
	sd	a5, 208(sp)                     # 8-byte Folded Spill
	bgeu	s11, t5, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s10, 0
	slli	s8, t2, 1
	add	s5, t0, t2
	sub	a2, s11, t2
	slli	ra, t2, 5
	add	s7, s8, t2
	sub	s4, s11, s8
	add	a7, a7, ra
	add	s1, a3, ra
	add	t4, a5, ra
	slli	s5, s5, 2
	slli	s7, s7, 2
	slli	s4, s4, 2
	slli	s6, a2, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s10, s10, 1
	lui	a0, 32
	ld	a7, 256(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	add	t4, t4, a0
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	li	a0, 32
	beq	s10, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a0, 0
	li	a3, 0
	mv	a1, t4
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	a7, 256(sp)                     # 8-byte Folded Spill
	mv	a5, a7
	mv	t3, a4
	li	a6, 1025
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t6, a5
	mv	s9, s1
	mv	s3, a1
	add	a0, a0, s11
	slli	a2, s10, 17
	slli	t5, t1, 12
	slli	a5, a3, 2
	add	a1, s0, a2
	add	a3, t5, a5
	ld	a7, 240(sp)                     # 8-byte Folded Reload
	add	a7, a7, a2
	add	a4, t5, a5
	add	a3, a3, a1
	add	a7, a7, a4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (a7)

	#NO_APP
	add	a1, a3, t0
	add	a4, a7, t0
	#APP
	vle32.v	v8, (a1)
	vle32.v	v12, (a4)

	#NO_APP
	slli	a1, s8, 2
	slli	a4, t0, 2
	add	a2, a2, t3
	add	a5, a5, t5
	flw	fa5, 0(s2)
	add	a2, a2, a5
	add	a5, a3, a1
	add	s0, a7, a1
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a2)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v0, (a5)
	vle32.v	v4, (s0)

	#NO_APP
	add	a5, a2, t0
	add	s0, a3, s7
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a5)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a5, a7, s7
	add	a1, a1, a2
	#APP
	vle32.v	v8, (s0)
	vle32.v	v12, (a5)

	#NO_APP
	add	a5, a3, a4
	add	s0, a7, a4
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
	add	a1, a2, s7
	#APP
	vle32.v	v0, (a5)
	vle32.v	v4, (s0)

	#NO_APP
	add	a5, a3, s5
	add	s0, a7, s5
	add	a4, a4, a2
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
	add	a1, a3, s4
	#APP
	vle32.v	v8, (a5)
	vle32.v	v12, (s0)

	#NO_APP
	add	a5, a7, s4
	add	s0, a2, s5
	add	a3, a3, s6
	add	a7, a7, s6
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a4)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a4, a2, s4
	add	a2, a2, s6
	#APP
	vle32.v	v0, (a1)
	vle32.v	v4, (a5)

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (s0)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (a7)

	#NO_APP
	ld	s0, 248(sp)                     # 8-byte Folded Reload
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a4)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a2)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a2, s11, a0
	add	a5, t6, ra
	add	s1, s1, ra
	add	a1, s3, ra
	mv	a3, a0
	bltu	a2, a6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	t5, 1025
	li	t3, 1024
	li	a1, 1023
	bltu	a1, a0, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s3)
	vle32.v	v4, (s9)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (t6)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, a0, t2
	add	t6, t6, t0
	add	s9, s9, t0
	add	s3, s3, t0
	bltu	a0, t3, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	s1, a3
	mv	a1, a5
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a0, 0
	mv	a5, a7
	mv	a2, s1
	mv	a3, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (a2)

	#NO_APP
	flw	fa5, 0(s2)
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a5)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, a0, t2
	add	a3, a3, t0
	add	a2, a2, t0
	add	a5, a5, t0
	bltu	a0, t3, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	lui	a0, 32
	add	a1, a1, a0
	add	s1, s1, a0
	add	a7, a7, a0
	li	a0, 32
	bne	a6, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s0, 80(sp)                      # 8-byte Folded Reload
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 192(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	a1, %pcrel_lo(.Lpcrel_hi0)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 92(sp)                     # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s3, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	ra, 72(sp)                      # 8-byte Folded Reload
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	li	t3, 1024
	flw	fa1, 12(sp)                     # 4-byte Folded Reload
	li	a3, 1025
	flw	fa2, 8(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	s10, 136(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	ra, 152(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s2, 168(sp)                     # 8-byte Folded Reload
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t2, t3, e32, m8, ta, ma
	#NO_APP
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	slli	a5, a1, 2
	slli	s4, t2, 2
	add	a1, s2, a5
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	s11, a2, a5
	sd	ra, 152(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	s10, 136(sp)                    # 8-byte Folded Spill
	bgeu	s4, a3, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a5, 0
	slli	a6, t2, 4
	slli	a2, t2, 3
	add	s1, ra, s4
	add	s0, a4, s4
	add	s9, s10, s4
	sub	t1, a6, s4
	add	t4, ra, a2
	add	t5, a4, a2
	add	t6, s10, a2
	add	a7, ra, a6
	add	s5, a4, a6
	add	s6, ra, t1
	add	s3, a4, t1
	add	t1, t1, s10
	add	s7, s10, a6
	mv	s2, s10
	sd	t2, 200(sp)                     # 8-byte Folded Spill
	sd	s11, 192(sp)                    # 8-byte Folded Spill
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a5, 232(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	lui	a2, 32
	add	s6, s3, a2
	add	t4, s8, a2
	add	s1, s7, a2
	add	ra, ra, a2
	add	s3, t1, a2
	add	t5, s5, a2
	add	s0, s0, a2
	add	a4, s11, a2
	add	t1, s10, a2
	add	t6, a7, a2
	add	s9, s9, a2
	add	s2, s2, a2
	ld	a7, 224(sp)                     # 8-byte Folded Reload
	add	a7, a7, a2
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	add	s5, s5, a2
	ld	s7, 208(sp)                     # 8-byte Folded Reload
	add	s7, s7, a2
	li	a2, 32
	ld	s11, 192(sp)                    # 8-byte Folded Reload
	beq	a5, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	a4, 256(sp)                     # 8-byte Folded Spill
	sd	a5, 232(sp)                     # 8-byte Folded Spill
	li	a4, 0
	li	a5, 0
	sd	s7, 208(sp)                     # 8-byte Folded Spill
	mv	t2, s7
	mv	s8, t4
	sd	s5, 216(sp)                     # 8-byte Folded Spill
	mv	t4, s5
	sd	a7, 224(sp)                     # 8-byte Folded Spill
	mv	t3, a7
	mv	s7, s1
	mv	s10, t1
	mv	t1, s3
	mv	s3, s6
	mv	s6, s0
	mv	s5, t5
	mv	a7, t6
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t6, t3
	mv	t0, t4
	mv	t5, t2
	add	s0, s2, a4
	ld	s1, 256(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	add	a2, s9, a4
	add	a3, s6, a4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v8, (s1)

	#NO_APP
	add	s1, ra, a4
	#APP
	vle32.v	v16, (a2)
	vle32.v	v24, (a3)

	#NO_APP
	flw	fa5, 0(a1)
	flw	fa4, 0(a0)
	flw	fa3, 0(s11)
	add	a2, a7, a4
	add	a3, s5, a4
	add	s0, s7, a4
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, s10, a4
	#APP
	vle32.v	v0, (a2)
	vle32.v	v8, (a3)

	#NO_APP
	add	a2, t1, a4
	add	a3, s8, a4
	#APP
	vfmul.vf	v24, v24, fa4
	vfadd.vf	v24, v24, fa5
	vfmul.vf	v24, v24, fa2
	vfsub.vv	v16, v16, v24
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (s0)

	#NO_APP
	add	s0, s3, a4
	add	a5, a5, s4
	#APP
	vle32.v	v16, (s1)
	vle32.v	v24, (a2)

	#NO_APP
	add	a2, s4, a5
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a3)

	#NO_APP
	li	a3, 1025
	#APP
	vfmul.vf	v24, v24, fa4
	vfadd.vf	v24, v24, fa5
	vfmul.vf	v24, v24, fa2
	vfsub.vv	v16, v16, v24
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (s0)

	#NO_APP
	add	a4, a4, a6
	add	t3, t3, a6
	add	t4, t4, a6
	add	t2, t2, a6
	bltu	a2, a3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	ld	s11, 256(sp)                    # 8-byte Folded Reload
	mv	s0, s6
	li	t3, 1024
	li	a2, 1023
	ld	t2, 200(sp)                     # 8-byte Folded Reload
	bltu	a2, a5, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t5)
	vle32.v	v8, (t0)

	#NO_APP
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (t6)

	#NO_APP
	add	a5, a5, t2
	add	t6, t6, s4
	add	t0, t0, s4
	add	t5, t5, s4
	bltu	a5, t3, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	t1, a4
	mv	a2, s10
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a4, ra
	mv	a5, t1
	mv	s1, a2
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v8, (a5)

	#NO_APP
	flw	fa5, 0(a1)
	flw	fa4, 0(a0)
	flw	fa3, 0(s11)
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a4)

	#NO_APP
	add	s0, s0, t2
	add	s1, s1, s4
	add	a5, a5, s4
	add	a4, a4, s4
	bltu	s0, t3, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a4, 32
	add	a2, a2, a4
	add	t1, t1, a4
	add	ra, ra, a4
	li	a4, 32
	bne	a6, a4, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 360(sp)                     # 8-byte Folded Reload
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	ld	s2, 336(sp)                     # 8-byte Folded Reload
	ld	s3, 328(sp)                     # 8-byte Folded Reload
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	ld	s6, 304(sp)                     # 8-byte Folded Reload
	ld	s7, 296(sp)                     # 8-byte Folded Reload
	ld	s8, 288(sp)                     # 8-byte Folded Reload
	ld	s9, 280(sp)                     # 8-byte Folded Reload
	ld	s10, 272(sp)                    # 8-byte Folded Reload
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 368
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
