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
	addi	sp, sp, -336
	sd	ra, 328(sp)                     # 8-byte Folded Spill
	sd	s0, 320(sp)                     # 8-byte Folded Spill
	sd	s1, 312(sp)                     # 8-byte Folded Spill
	sd	s2, 304(sp)                     # 8-byte Folded Spill
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	sd	s4, 288(sp)                     # 8-byte Folded Spill
	sd	s5, 280(sp)                     # 8-byte Folded Spill
	sd	s6, 272(sp)                     # 8-byte Folded Spill
	sd	s7, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	sd	s9, 248(sp)                     # 8-byte Folded Spill
	sd	s10, 240(sp)                    # 8-byte Folded Spill
	sd	s11, 232(sp)                    # 8-byte Folded Spill
	sd	a6, 128(sp)                     # 8-byte Folded Spill
	sd	a5, 120(sp)                     # 8-byte Folded Spill
	sd	a3, 96(sp)                      # 8-byte Folded Spill
	sd	a2, 112(sp)                     # 8-byte Folded Spill
	mv	s10, a1
	mv	s9, a0
	li	a2, 0
	li	t4, 0
	li	a6, 0
	li	a1, 2
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	ld	a3, 352(sp)
	ld	a1, 344(sp)
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	ld	a1, 336(sp)
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	li	s8, 1024
	fmv.w.x	fa1, zero
	li	s1, 1025
	lui	s2, 32
	lui	a1, 260096
	fmv.w.x	fa0, a1
	lui	a1, 229376
	fmv.w.x	fa2, a1
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	mv	a5, a4
	mv	a3, s10
	mv	s0, a0
	sd	a7, 184(sp)                     # 8-byte Folded Spill
	sd	a4, 200(sp)                     # 8-byte Folded Spill
	fsw	fa1, 20(sp)                     # 4-byte Folded Spill
	fsw	fa0, 108(sp)                    # 4-byte Folded Spill
	fsw	fa2, 16(sp)                     # 4-byte Folded Spill
	sd	s10, 8(sp)                      # 8-byte Folded Spill
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	addiw	a6, a0, 2
	ld	t4, 72(sp)                      # 8-byte Folded Reload
	addi	t4, t4, 2
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	lui	s1, 2
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	add	s0, s0, s1
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	a3, a3, s1
	ld	a5, 64(sp)                      # 8-byte Folded Reload
	add	a5, a5, s1
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, s1
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	li	s1, 1025
	li	a1, 29
	ld	s10, 8(sp)                      # 8-byte Folded Reload
	ld	s9, 0(sp)                       # 8-byte Folded Reload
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
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	slli	a0, a2, 3
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	mv	a1, a5
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	a4, a3
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	sd	t4, 72(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v28
	vfmv.f.s	fa4, v29
	vfmv.f.s	fa3, v30
	vfmv.f.s	fa2, v31

	#NO_APP
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	s3, 184(sp)                     # 8-byte Folded Reload
	add	a0, s3, a2
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t4, t4, 1
	lui	a2, 1
	ld	s0, 152(sp)                     # 8-byte Folded Reload
	add	s0, s0, a2
	ld	a4, 160(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	beq	t4, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	t0, s8, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa1
	vfmv.s.f	v29, fa1
	vfmv.s.f	v30, fa1
	vfmv.s.f	v31, fa1

	#NO_APP
	slli	ra, t0, 3
	slli	a0, t4, 2
	ld	s3, 112(sp)                     # 8-byte Folded Reload
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	add	s3, s3, a0
	slli	a7, t0, 2
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	sd	a4, 160(sp)                     # 8-byte Folded Spill
	sd	s0, 152(sp)                     # 8-byte Folded Spill
	bgeu	ra, s1, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	t3, 0
	slli	t1, t0, 1
	add	a3, a7, t0
	sub	s6, ra, t0
	slli	s5, t0, 5
	add	s1, t1, t0
	sub	a2, ra, t1
	add	a5, a1, s5
	add	a1, a4, s5
	add	s0, s0, s5
	slli	s7, a3, 2
	slli	s4, s1, 2
	slli	a2, a2, 2
	slli	s6, s6, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	t3, t3, 1
	lui	s2, 32
	ld	a5, 224(sp)                     # 8-byte Folded Reload
	add	a5, a5, s2
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, s2
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	add	s0, s0, s2
	li	a0, 32
	beq	t3, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a0, 0
	li	a4, 0
	sd	s0, 208(sp)                     # 8-byte Folded Spill
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	sd	a5, 224(sp)                     # 8-byte Folded Spill
	ld	s8, 200(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a6, a5
	mv	s11, a1
	mv	t6, s0
	add	a0, a0, ra
	slli	s2, t3, 17
	slli	t5, t4, 12
	slli	t2, a4, 2
	add	a4, s9, s2
	add	s0, t5, t2
	add	a1, s10, s2
	add	a5, t5, t2
	add	a4, a4, s0
	add	s0, a1, a5
	#APP
	vle32.v	v0, (a4)
	vle32.v	v4, (s0)

	#NO_APP
	add	a1, a4, a7
	add	a5, s0, a7
	#APP
	vle32.v	v8, (a1)
	vle32.v	v12, (a5)

	#NO_APP
	slli	a1, t1, 2
	slli	a5, a7, 2
	add	s2, s2, s8
	add	t2, t2, t5
	flw	fa5, 0(s3)
	add	t2, t2, s2
	add	a3, a4, a1
	add	s1, s0, a1
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (t2)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (s1)

	#NO_APP
	add	a3, t2, a7
	add	s1, a4, s4
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a3)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a3, s0, s4
	add	a1, a1, t2
	#APP
	vle32.v	v8, (s1)
	vle32.v	v12, (a3)

	#NO_APP
	add	a3, a4, a5
	add	s1, s0, a5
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
	add	a1, t2, s4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (s1)

	#NO_APP
	add	a3, a4, s7
	add	s1, s0, s7
	add	a5, a5, t2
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
	add	a1, a4, a2
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (s1)

	#NO_APP
	add	a3, s0, a2
	add	s1, t2, s7
	add	a4, a4, s6
	add	s0, s0, s6
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a5)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a5, t2, a2
	add	t2, t2, s6
	#APP
	vle32.v	v0, (a1)
	vle32.v	v4, (a3)

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (s1)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vle32.v	v8, (a4)
	vle32.v	v12, (s0)

	#NO_APP
	#APP
	vfmul.vv	v16, v4, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a5)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v4
	vfredosum.vs	v31, v16, v31

	#NO_APP
	#APP
	vfmul.vv	v16, v12, v8
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v8, v29
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (t2)
	vfredosum.vs	v30, v8, v30
	vfmul.vv	v16, v8, v12
	vfredosum.vs	v31, v16, v31

	#NO_APP
	li	s1, 1025
	add	a3, ra, a0
	add	a5, a6, s5
	add	a1, s11, s5
	add	s0, t6, s5
	mv	a4, a0
	bltu	a3, s1, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s8, 1024
	li	a1, 1023
	bltu	a1, a0, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t6)
	vle32.v	v4, (s11)

	#NO_APP
	#APP
	vfmul.vv	v8, v4, v0
	vfredosum.vs	v28, v8, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a6)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v8, v0, v4
	vfredosum.vs	v31, v8, v31

	#NO_APP
	add	a0, a0, t0
	add	a6, a6, a7
	add	s11, s11, a7
	add	t6, t6, a7
	bltu	a0, s8, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a0, a4
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a4, 0
	mv	a5, a1
	mv	a2, a0
	mv	a3, s0
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (a2)

	#NO_APP
	flw	fa5, 0(s3)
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
	add	a4, a4, t0
	add	a3, a3, a7
	add	a2, a2, a7
	add	a5, a5, a7
	bltu	a4, s8, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	s0, s0, s2
	add	a0, a0, s2
	add	a1, a1, s2
	li	a2, 32
	bne	a6, a2, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	li	s6, 1025
	ld	s0, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 80(sp)                      # 8-byte Folded Reload
	ld	s4, 24(sp)                      # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	a1, %pcrel_lo(.Lpcrel_hi0)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 108(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	flw	fa1, 20(sp)                     # 4-byte Folded Reload
	flw	fa2, 16(sp)                     # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	t2, 208(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s5, 224(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	ld	s3, 184(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	s11, s8, e32, m4, ta, ma
	#NO_APP
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 2
	slli	a0, s11, 3
	add	t1, s3, a1
	ld	s4, 176(sp)                     # 8-byte Folded Reload
	add	s4, s4, a1
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	slli	a6, s11, 2
	sd	s5, 224(sp)                     # 8-byte Folded Spill
	sd	a3, 216(sp)                     # 8-byte Folded Spill
	sd	t2, 208(sp)                     # 8-byte Folded Spill
	bgeu	a0, s6, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s10, 0
	slli	t3, s11, 5
	add	s0, s5, t3
	add	t4, a3, t3
	add	t5, t2, t3
	mv	t0, t2
	mv	s3, a3
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	s10, s10, 1
	lui	s2, 32
	add	s5, s5, s2
	add	s3, s3, s2
	add	t0, t0, s2
	add	s0, s9, s2
	add	t4, t4, s2
	add	t5, t5, s2
	li	a2, 32
	beq	s10, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	s1, 0
	mv	a3, t5
	mv	a5, t4
	mv	s9, s0
	mv	t6, t0
	mv	s6, s3
	mv	ra, s5
	li	s7, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t2, s0
	mv	s2, a5
	mv	a4, a3
	#APP
	vle32.v	v0, (t6)
	vle32.v	v4, (s6)

	#NO_APP
	add	a3, t6, a6
	add	a5, s6, a6
	add	a7, ra, a6
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (a5)

	#NO_APP
	add	a3, a3, a6
	add	a5, a5, a6
	#APP
	vle32.v	v16, (a3)
	vle32.v	v20, (a5)

	#NO_APP
	add	a3, a3, a6
	add	a5, a5, a6
	#APP
	vle32.v	v24, (a3)
	vle32.v	v28, (a5)

	#NO_APP
	flw	fa5, 0(t1)
	flw	fa4, 0(s4)
	flw	fa3, 0(a1)
	add	s1, s1, a0
	add	s6, s6, t3
	add	s0, a7, a6
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (ra)

	#NO_APP
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a7)

	#NO_APP
	add	a2, a0, s1
	add	a3, a3, a6
	add	a5, a5, a6
	#APP
	vle32.v	v0, (a3)
	vle32.v	v4, (a5)

	#NO_APP
	add	a3, a3, a6
	add	a5, a5, a6
	#APP
	vle32.v	v8, (a3)
	vle32.v	v12, (a5)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa4
	vfadd.vf	v20, v20, fa5
	vfmul.vf	v20, v20, fa2
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (s0)

	#NO_APP
	add	s0, s0, a6
	#APP
	vfmul.vf	v28, v28, fa4
	vfadd.vf	v28, v28, fa5
	vfmul.vf	v28, v28, fa2
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa3
	vse32.v	v24, (s0)

	#NO_APP
	add	s0, s0, a6
	add	a3, a3, a6
	add	a5, a5, a6
	#APP
	vle32.v	v16, (a3)
	vle32.v	v20, (a5)

	#NO_APP
	add	a3, a3, a6
	add	a5, a5, a6
	#APP
	vle32.v	v24, (a3)
	vle32.v	v28, (a5)

	#NO_APP
	add	a3, s0, a6
	add	a5, a3, a6
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s0)

	#NO_APP
	add	s0, a5, a6
	add	ra, ra, t3
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (a3)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa4
	vfadd.vf	v20, v20, fa5
	vfmul.vf	v20, v20, fa2
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (a5)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa4
	vfadd.vf	v28, v28, fa5
	vfmul.vf	v28, v28, fa2
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa3
	vse32.v	v24, (s0)

	#NO_APP
	add	t6, t6, t3
	add	s0, t2, t3
	add	a5, s2, t3
	add	a3, a4, t3
	bltu	a2, s7, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	s6, 1025
	li	a2, 1023
	bltu	a2, s1, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v4, (s2)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (t2)

	#NO_APP
	add	s1, s1, s11
	add	t2, t2, a6
	add	s2, s2, a6
	add	a4, a4, a6
	bltu	s1, s8, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a0, 0
	mv	t0, a3
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a2, 0
	mv	a3, s5
	mv	s1, t0
	mv	s0, t2
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)
	vle32.v	v4, (s1)

	#NO_APP
	flw	fa5, 0(t1)
	flw	fa4, 0(s4)
	flw	fa3, 0(a1)
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a3)

	#NO_APP
	add	a2, a2, s11
	add	s0, s0, a6
	add	s1, s1, a6
	add	a3, a3, a6
	bltu	a2, s8, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a0, a0, 1
	add	t2, t2, s2
	add	t0, t0, s2
	add	s5, s5, s2
	li	a2, 32
	bne	a0, a2, .LBB0_27
	j	.LBB0_18
.LBB0_30:
	ld	ra, 328(sp)                     # 8-byte Folded Reload
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	ld	s2, 304(sp)                     # 8-byte Folded Reload
	ld	s3, 296(sp)                     # 8-byte Folded Reload
	ld	s4, 288(sp)                     # 8-byte Folded Reload
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	ld	s6, 272(sp)                     # 8-byte Folded Reload
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	ld	s9, 248(sp)                     # 8-byte Folded Reload
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s11, 232(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 336
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
