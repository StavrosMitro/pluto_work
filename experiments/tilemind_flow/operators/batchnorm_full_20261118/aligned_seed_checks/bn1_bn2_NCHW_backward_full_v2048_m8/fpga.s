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
	mv	s4, a7
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	sd	a4, 224(sp)                     # 8-byte Folded Spill
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	li	s0, 0
	li	s7, 0
	li	a7, 0
	li	a2, 2
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	ld	a6, 352(sp)
	ld	a2, 344(sp)
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	ld	a2, 336(sp)
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	li	s8, 1024
	fmv.w.x	fa1, zero
	li	s1, 1025
	lui	s2, 32
	li	s11, 32
	lui	a2, 260096
	fmv.w.x	fa0, a2
	lui	a2, 229376
	fmv.w.x	fa2, a2
	sd	a6, 120(sp)                     # 8-byte Folded Spill
	sd	a6, 72(sp)                      # 8-byte Folded Spill
	mv	a2, a1
	mv	a5, a0
	sd	s4, 168(sp)                     # 8-byte Folded Spill
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 92(sp)                     # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	addiw	a7, a6, 2
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	addi	s7, s7, 2
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	lui	a1, 2
	ld	a5, 24(sp)                      # 8-byte Folded Reload
	add	a5, a5, a1
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, a1
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 8
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	li	s1, 1025
	li	a1, 29
	bltu	a1, a6, .LBB0_30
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
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	sd	a7, 16(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	slli	a0, s0, 3
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	addi	a0, a0, 8
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	mv	s0, a2
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	mv	a2, a5
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v24
	vfmv.f.s	fa4, v26
	vfmv.f.s	fa3, v28
	vfmv.f.s	fa2, v30

	#NO_APP
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa5, 0(a0)
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	fsw	fa4, 0(a0)
	ld	s4, 168(sp)                     # 8-byte Folded Reload
	add	a0, s4, a2
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	addi	s7, s7, 1
	lui	a3, 1
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	fsw	fa3, 0(a0)
	fsw	fa2, 0(a1)
	ld	a4, 152(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	beq	s7, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetvli	t1, s8, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa1
	vfmv.s.f	v26, fa1
	vfmv.s.f	v28, fa1
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	ra, t1, 3
	slli	a0, s7, 2
	ld	s3, 96(sp)                      # 8-byte Folded Reload
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	s3, s3, a0
	slli	t0, t1, 2
	sd	a4, 152(sp)                     # 8-byte Folded Spill
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	bgeu	ra, s1, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	t3, 0
	slli	t2, t1, 1
	add	a3, t0, t1
	sub	s10, ra, t1
	slli	s5, t1, 5
	add	s1, t2, t1
	sub	s9, ra, t2
	add	a5, a4, s5
	add	a4, s0, s5
	add	a1, a2, s5
	slli	s6, a3, 2
	slli	s4, s1, 2
	slli	s9, s9, 2
	slli	s10, s10, 2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	t3, t3, 1
	lui	s2, 32
	ld	a5, 208(sp)                     # 8-byte Folded Reload
	add	a5, a5, s2
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	add	a4, a4, s2
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, s2
	li	s11, 32
	beq	t3, s11, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a2, 0
	li	a0, 0
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	sd	a4, 200(sp)                     # 8-byte Folded Spill
	sd	a5, 208(sp)                     # 8-byte Folded Spill
	ld	s8, 184(sp)                     # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a6, a5
	mv	t6, a4
	mv	s11, a1
	add	a2, a2, ra
	slli	s2, t3, 17
	slli	t5, s7, 12
	slli	t4, a0, 2
	slli	a5, t2, 2
	slli	a7, t0, 2
	add	a1, s8, s2
	add	a0, t5, t4
	add	a4, t5, t4
	add	t4, t4, t5
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	add	a3, a3, s2
	ld	s1, 224(sp)                     # 8-byte Folded Reload
	add	s2, s2, s1
	add	a0, a0, a1
	add	a3, a3, a4
	add	t4, t4, s2
	#APP
	vle32.v	v0, (a0)
	vle32.v	v2, (a3)

	#NO_APP
	add	a1, a0, t0
	add	a4, a3, t0
	add	s1, a0, a5
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a4)

	#NO_APP
	add	a1, a3, a5
	add	a4, a0, s4
	#APP
	vle32.v	v8, (s1)
	vle32.v	v10, (a1)

	#NO_APP
	add	a1, a3, s4
	#APP
	vle32.v	v12, (a4)
	vle32.v	v14, (a1)

	#NO_APP
	flw	fa5, 0(s3)
	add	a1, t4, t0
	add	a4, a0, a7
	add	s1, a3, a7
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (t4)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v16, v0, v2
	vfredosum.vs	v30, v16, v30

	#NO_APP
	#APP
	vfmul.vv	v16, v6, v4
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v4, v26
	vfmul.vf	v4, v4, fa5
	vse32.v	v4, (a1)
	vfredosum.vs	v28, v4, v28
	vfmul.vv	v16, v4, v6
	vfredosum.vs	v30, v16, v30

	#NO_APP
	add	a1, a0, s6
	#APP
	vle32.v	v0, (a4)
	vle32.v	v2, (s1)

	#NO_APP
	add	a4, a3, s6
	add	a5, a5, t4
	add	s1, t4, s4
	#APP
	vle32.v	v4, (a1)
	vle32.v	v6, (a4)

	#NO_APP
	add	a1, a0, s9
	add	a4, a3, s9
	add	a0, a0, s10
	add	a3, a3, s10
	add	a7, a7, t4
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
	add	a5, t4, s6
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
	add	s0, t4, s9
	add	t4, t4, s10
	#APP
	vle32.v	v8, (a1)
	vle32.v	v10, (a4)

	#NO_APP
	#APP
	vle32.v	v12, (a0)
	vle32.v	v14, (a3)

	#NO_APP
	#APP
	vfmul.vv	v16, v2, v0
	vfredosum.vs	v24, v16, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a7)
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
	vse32.v	v12, (t4)
	vfredosum.vs	v28, v12, v28
	vfmul.vv	v16, v12, v14
	vfredosum.vs	v30, v16, v30

	#NO_APP
	li	s1, 1025
	add	a3, ra, a2
	add	a5, a6, s5
	add	a4, t6, s5
	add	a1, s11, s5
	mv	a0, a2
	bltu	a3, s1, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s8, 1024
	li	a0, 1023
	bltu	a0, a2, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s11)
	vle32.v	v2, (t6)

	#NO_APP
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a6)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a2, a2, t1
	add	a6, a6, t0
	add	t6, t6, t0
	add	s11, s11, t0
	bltu	a2, s8, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a6, 0
	mv	a0, a2
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a5, 0
	mv	a1, a4
	mv	a2, s0
	mv	a3, a0
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v2, (a2)

	#NO_APP
	flw	fa5, 0(s3)
	#APP
	vfmul.vv	v4, v2, v0
	vfredosum.vs	v24, v4, v24
	vfredosum.vs	v26, v0, v26
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a1)
	vfredosum.vs	v28, v0, v28
	vfmul.vv	v4, v0, v2
	vfredosum.vs	v30, v4, v30

	#NO_APP
	add	a5, a5, t1
	add	a3, a3, t0
	add	a2, a2, t0
	add	a1, a1, t0
	bltu	a5, s8, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a6, a6, 1
	add	a0, a0, s2
	add	s0, s0, s2
	add	a4, a4, s2
	bne	a6, s11, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	li	s10, 1025
	ld	s0, 64(sp)                      # 8-byte Folded Reload
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	ld	s3, 8(sp)                       # 8-byte Folded Reload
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
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
	j	.LBB0_19
.LBB0_18:                               #   in Loop: Header=BB0_19 Depth=2
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 1
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	ld	s4, 168(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_22 Depth 3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	#APP
	vsetvli	t4, s8, e32, m8, ta, ma
	#NO_APP
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	slli	s0, a1, 2
	slli	s1, t4, 1
	add	s4, s4, s0
	ld	s6, 160(sp)                     # 8-byte Folded Reload
	add	s6, s6, s0
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	slli	t1, t4, 2
	sd	s5, 208(sp)                     # 8-byte Folded Spill
	sd	s3, 200(sp)                     # 8-byte Folded Spill
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	bgeu	s1, s10, .LBB0_26
# %bb.20:                               #   in Loop: Header=BB0_19 Depth=2
	li	s9, 0
	slli	a1, t4, 3
	add	t3, s5, a1
	add	t2, s3, a1
	add	t5, a2, a1
	mv	t0, a2
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=3
	addi	s9, s9, 1
	lui	s2, 32
	add	s5, s5, s2
	add	s3, s3, s2
	add	t0, t0, s2
	add	t3, t3, s2
	add	t2, t2, s2
	add	t5, t5, s2
	li	s11, 32
	beq	s9, s11, .LBB0_18
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_23 Depth 4
                                        #         Child Loop BB0_25 Depth 4
	li	a0, 0
	mv	ra, t5
	mv	a2, t2
	mv	a4, t3
	mv	t6, t0
	mv	s10, s3
	mv	s11, s5
	li	s7, 1025
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a7, a4
	mv	a6, a2
	mv	s2, ra
	#APP
	vle32.v	v0, (t6)
	vle32.v	v8, (s10)

	#NO_APP
	add	a2, t6, t1
	add	a4, s10, t1
	add	a5, s11, t1
	#APP
	vle32.v	v16, (a2)
	vle32.v	v24, (a4)

	#NO_APP
	flw	fa5, 0(s4)
	flw	fa4, 0(s6)
	flw	fa3, 0(s0)
	add	a0, a0, s1
	add	s10, s10, a1
	add	a3, s1, a0
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (s11)

	#NO_APP
	add	s11, s11, a1
	#APP
	vfmul.vf	v24, v24, fa4
	vfadd.vf	v24, v24, fa5
	vfmul.vf	v24, v24, fa2
	vfsub.vv	v16, v16, v24
	vfmul.vf	v16, v16, fa3
	vse32.v	v16, (a5)

	#NO_APP
	add	t6, t6, a1
	add	a4, a7, a1
	add	a2, a6, a1
	add	ra, ra, a1
	bltu	a3, s7, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=3
	li	s10, 1025
	li	a2, 1023
	bltu	a2, a0, .LBB0_21
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_22 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s2)
	vle32.v	v8, (a6)

	#NO_APP
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a7)

	#NO_APP
	add	a0, a0, t4
	add	a7, a7, t1
	add	a6, a6, t1
	add	s2, s2, t1
	bltu	a0, s8, .LBB0_25
	j	.LBB0_21
.LBB0_26:                               #   in Loop: Header=BB0_19 Depth=2
	li	t0, 0
	mv	a0, a2
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a4, 0
	mv	a1, s5
	mv	a2, s3
	mv	a3, a0
.LBB0_28:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)
	vle32.v	v8, (a2)

	#NO_APP
	flw	fa5, 0(s4)
	flw	fa4, 0(s6)
	flw	fa3, 0(s0)
	#APP
	vfmul.vf	v8, v8, fa4
	vfadd.vf	v8, v8, fa5
	vfmul.vf	v8, v8, fa2
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a1)

	#NO_APP
	add	a4, a4, t4
	add	a3, a3, t1
	add	a2, a2, t1
	add	a1, a1, t1
	bltu	a4, s8, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	t0, t0, 1
	add	a0, a0, s2
	add	s3, s3, s2
	add	s5, s5, s2
	bne	t0, s11, .LBB0_27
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
