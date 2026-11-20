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
	mv	s2, a7
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	mv	s8, a4
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	mv	s11, a1
	mv	t1, a0
	li	a2, 0
	li	a6, 0
	li	a7, 0
	li	a1, 2
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	ld	s1, 368(sp)
	ld	a1, 360(sp)
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 352(sp)
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	li	t2, 1024
	fmv.w.x	fa1, zero
	li	s3, 1025
	lui	a1, 260096
	fmv.w.x	fa0, a1
	lui	a1, 229376
	fmv.w.x	fa2, a1
	sd	s1, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	mv	s1, a4
	mv	s0, s11
	mv	a5, a0
	sd	a4, 192(sp)                     # 8-byte Folded Spill
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	sd	s2, 160(sp)                     # 8-byte Folded Spill
	sd	s11, 176(sp)                    # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 84(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	addiw	a7, a0, 2
	ld	a6, 48(sp)                      # 8-byte Folded Reload
	addi	a6, a6, 2
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	lui	a4, 2
	ld	a5, 16(sp)                      # 8-byte Folded Reload
	add	a5, a5, a4
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	add	s0, s0, a4
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	add	s1, s1, a4
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, a4
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	s8, 192(sp)                     # 8-byte Folded Reload
	ld	t1, 184(sp)                     # 8-byte Folded Reload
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
	sd	a7, 8(sp)                       # 8-byte Folded Spill
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	slli	a0, a2, 3
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	mv	a1, s1
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	mv	s1, s0
	sd	a5, 16(sp)                      # 8-byte Folded Spill
	sd	a6, 48(sp)                      # 8-byte Folded Spill
	mv	t5, a6
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v24
	vfmv.f.s	fa4, v26
	vfmv.f.s	fa3, v28
	vfmv.f.s	fa2, v30

	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	s2, 160(sp)                     # 8-byte Folded Reload
	add	a0, s2, a2
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	t5, t5, 1
	lui	a2, 1
	ld	a5, 200(sp)                     # 8-byte Folded Reload
	add	a5, a5, a2
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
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
	vsetvli	t3, t2, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa1
	vfmv.s.f	v26, fa1
	vfmv.s.f	v28, fa1
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	s11, t3, 3
	slli	a0, t5, 2
	ld	s2, 88(sp)                      # 8-byte Folded Reload
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	add	s2, s2, a0
	slli	a7, t3, 2
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	sd	s1, 208(sp)                     # 8-byte Folded Spill
	sd	a5, 200(sp)                     # 8-byte Folded Spill
	li	t0, 0
	bgeu	s11, s3, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	slli	t4, t3, 1
	add	s7, a7, t3
	sub	s10, s11, t3
	slli	s5, t3, 5
	add	s4, t4, t3
	sub	s0, s11, t4
	add	a3, a1, s5
	add	s1, s1, s5
	add	a2, a5, s5
	slli	s7, s7, 2
	slli	s4, s4, 2
	slli	s6, s0, 2
	slli	s10, s10, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	t0, t0, 1
	lui	a0, 32
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a2, 224(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s8, 192(sp)                     # 8-byte Folded Reload
	ld	t1, 184(sp)                     # 8-byte Folded Reload
	li	a0, 32
	beq	t0, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a1, 0
	li	a0, 0
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	mv	a5, a3
	ld	t2, 176(sp)                     # 8-byte Folded Reload
	mv	a6, t1
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t6, a5
	mv	s9, s1
	mv	ra, a2
	add	a1, a1, s11
	slli	s3, t0, 17
	mv	a3, t5
	slli	t5, t5, 12
	slli	t1, a0, 2
	slli	a5, t4, 2
	slli	s0, a7, 2
	add	a2, a6, s3
	add	a0, t5, t1
	add	a4, t5, t1
	add	t1, t1, t5
	mv	t5, a3
	add	s1, t2, s3
	add	s3, s3, s8
	add	a0, a0, a2
	add	a4, a4, s1
	add	t1, t1, s3
	li	s3, 1025
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a4)

	#NO_APP
	add	a2, a0, a7
	add	s1, a4, a7
	add	a3, a0, a5
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (s1)

	#NO_APP
	add	a2, a4, a5
	add	s1, a0, s4
	#APP
	vle32.v	v8, (a3)
	vle32.v	v10, (a2)

	#NO_APP
	add	a2, a4, s4
	#APP
	vle32.v	v12, (s1)
	vle32.v	v14, (a2)

	#NO_APP
	flw	fa5, 0(s2)
	add	a2, t1, a7
	add	a3, a0, s0
	add	s1, a4, s0
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (t1)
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
	add	a2, a0, s7
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (s1)

	#NO_APP
	add	a3, a4, s7
	add	a5, a5, t1
	add	s1, t1, s4
	#APP
	vle32.v	v4, (a2)
	vle32.v	v6, (a3)

	#NO_APP
	add	a2, a0, s6
	add	a3, a4, s6
	add	a0, a0, s10
	add	a4, a4, s10
	add	s0, s0, t1
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (a5)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a5, t1, s7
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (s1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	s1, t1, s6
	add	t1, t1, s10
	#APP
	vle32.v	v8, (a2)
	vle32.v	v10, (a3)

	#NO_APP
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a4)

	#NO_APP
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (s0)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a5)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v10, v8
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v8, v26
	vfmul.vf	v8, v8, fa5
	vse32.v	v8, (s1)
	vfredosum.vs	v28, v8, v28
	vfmul.vv	v16, v8, v10
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v14, v12
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v12, v26
	vfmul.vf	v12, v12, fa5
	vse32.v	v12, (t1)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a3, s11, a1
	add	a5, t6, s5
	add	s1, s9, s5
	add	a2, ra, s5
	mv	a0, a1
	bltu	a3, s3, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	t2, 1024
	li	a0, 1023
	bltu	a0, a1, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (ra)
	vle32.v	v2, (s9)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (t6)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a1, a1, t3
	add	t6, t6, a7
	add	s9, s9, a7
	add	ra, ra, a7
	bltu	a1, t2, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	mv	s0, a5
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a0, 0
	mv	a5, a1
	mv	a2, s1
	mv	a3, s0
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a2)

	#NO_APP
	flw	fa5, 0(s2)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a5)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a0, a0, t3
	add	a3, a3, a7
	add	a2, a2, a7
	add	a5, a5, a7
	bltu	a0, t2, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	t0, t0, 1
	lui	a0, 32
	add	s0, s0, a0
	add	s1, s1, a0
	add	a1, a1, a0
	li	a0, 32
	bne	t0, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	ld	s4, 136(sp)                     # 8-byte Folded Reload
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
	bne	s1, s4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	ra, 64(sp)                      # 8-byte Folded Reload
	ld	t3, 32(sp)                      # 8-byte Folded Reload
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	li	t2, 1024
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	t3, 136(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s2, 160(sp)                     # 8-byte Folded Reload
	ld	a0, 168(sp)                     # 8-byte Folded Reload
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
	vsetvli	a3, t2, e32, m4, ta, ma
	#NO_APP
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	slli	a4, a1, 2
	slli	s4, a3, 2
	add	a1, s2, a4
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	s10, a2, a4
	sd	ra, 144(sp)                     # 8-byte Folded Spill
	sd	t3, 136(sp)                     # 8-byte Folded Spill
	sd	a5, 128(sp)                     # 8-byte Folded Spill
	bgeu	s4, s3, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	a4, 0
	slli	a6, a3, 4
	slli	s6, a3, 3
	add	s0, ra, s4
	add	t4, t3, s4
	add	t5, a5, s4
	sub	t1, a6, s4
	add	t6, ra, s6
	add	s5, t3, s6
	add	s6, s6, a5
	add	s8, ra, a6
	add	s9, t3, a6
	add	t0, ra, t1
	add	s7, t3, t1
	add	t1, t1, a5
	add	s1, a5, a6
	mv	s3, a5
	mv	s2, t3
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	ld	a4, 232(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	lui	a2, 32
	add	t0, t0, a2
	add	t6, s8, a2
	add	s0, s10, a2
	add	ra, ra, a2
	add	s7, t1, a2
	add	s5, s6, a2
	add	t4, t4, a2
	add	s2, s2, a2
	add	t1, s11, a2
	add	s6, a7, a2
	add	t5, s9, a2
	add	s3, s3, a2
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	add	s8, s8, a2
	ld	s9, 216(sp)                     # 8-byte Folded Reload
	add	s9, s9, a2
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	li	a2, 32
	mv	s10, t3
	beq	a4, a2, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	sd	s2, 240(sp)                     # 8-byte Folded Spill
	sd	a4, 232(sp)                     # 8-byte Folded Spill
	li	a4, 0
	li	a5, 0
	sd	s1, 208(sp)                     # 8-byte Folded Spill
	mv	t2, s1
	mv	s2, s10
	mv	s10, s0
	mv	s11, t1
	mv	t1, s7
	mv	s7, t4
	sd	s9, 216(sp)                     # 8-byte Folded Spill
	mv	t4, s9
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	mv	t3, s8
	mv	s9, t5
	mv	s8, t6
	mv	a7, s6
	mv	s6, s5
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s5, t3
	mv	t6, t4
	mv	t5, t2
	add	s1, s3, a4
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	add	a2, a2, a4
	add	s0, s9, a4
	add	a3, s7, a4
	#APP
	vle32.v	v0, (s1)
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a7, a4
	add	s1, s6, a4
	#APP
	vle32.v	v8, (s0)
	vle32.v	v12, (a3)

	#NO_APP
	add	a3, s11, a4
	add	s0, t1, a4
	#APP
	vle32.v	v16, (a2)
	vle32.v	v20, (s1)

	#NO_APP
	add	a2, ra, a4
	add	s1, s10, a4
	#APP
	vle32.v	v24, (a3)
	vle32.v	v28, (s0)

	#NO_APP
	flw	fa5, 0(a1)
	flw	fa4, 0(a0)
	flw	fa3, 0(s2)
	add	a3, s8, a4
	add	s0, t0, a4
	add	a5, a5, s4
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s4, a5
	#APP
	vfmul.vf	v12, v12, fa4
	vfadd.vf	v12, v12, fa5
	vfmul.vf	v12, v12, fa2
	vfsub.vv	v8, v8, v12
	vfmul.vf	v8, v8, fa3
	vse32.v	v8, (s1)

	#NO_APP
	#APP
	vfmul.vf	v20, v20, fa4
	vfadd.vf	v20, v20, fa5
	vfmul.vf	v20, v20, fa2
	vfsub.vv	v16, v16, v20
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (a3)

	#NO_APP
	#APP
	vfmul.vf	v28, v28, fa4
	vfadd.vf	v28, v28, fa5
	vfmul.vf	v28, v28, fa2
	vfsub.vv	v24, v24, v28
	vfmul.vf	v24, v24, fa3
	vse32.v	v24, (s0)

	#NO_APP
	add	a4, a4, a6
	add	t3, t3, a6
	add	t4, t4, a6
	add	t2, t2, a6
	li	a3, 1025
	bltu	a2, a3, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	mv	t3, s2
	ld	s2, 240(sp)                     # 8-byte Folded Reload
	mv	t4, s7
	li	t2, 1024
	li	a2, 1023
	ld	a3, 200(sp)                     # 8-byte Folded Reload
	bltu	a2, a5, .LBB0_21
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
	add	a5, a5, a3
	add	s5, s5, s4
	add	t6, t6, s4
	add	t5, t5, s4
	bltu	a5, t2, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	a6, 0
	mv	t0, t3
	mv	a2, a5
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s0, 0
	mv	a4, ra
	mv	a5, t0
	mv	s1, a2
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
	flw	fa3, 0(s10)
	#APP
	vfmul.vf	v4, v4, fa4
	vfadd.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa2
	vfsub.vv	v0, v0, v4
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a4)

	#NO_APP
	add	s0, s0, a3
	add	s1, s1, s4
	add	a5, a5, s4
	add	a4, a4, s4
	bltu	s0, t2, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	a6, a6, 1
	lui	a4, 32
	add	a2, a2, a4
	add	t0, t0, a4
	add	ra, ra, a4
	li	a4, 32
	bne	a6, a4, .LBB0_27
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
