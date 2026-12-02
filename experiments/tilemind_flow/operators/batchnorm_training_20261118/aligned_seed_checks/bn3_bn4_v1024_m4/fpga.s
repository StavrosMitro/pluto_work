	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800400                      # float 1.00012207
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -480
	sd	ra, 472(sp)                     # 8-byte Folded Spill
	sd	s0, 464(sp)                     # 8-byte Folded Spill
	sd	s1, 456(sp)                     # 8-byte Folded Spill
	sd	s2, 448(sp)                     # 8-byte Folded Spill
	sd	s3, 440(sp)                     # 8-byte Folded Spill
	sd	s4, 432(sp)                     # 8-byte Folded Spill
	sd	s5, 424(sp)                     # 8-byte Folded Spill
	sd	s6, 416(sp)                     # 8-byte Folded Spill
	sd	s7, 408(sp)                     # 8-byte Folded Spill
	sd	s8, 400(sp)                     # 8-byte Folded Spill
	sd	s9, 392(sp)                     # 8-byte Folded Spill
	sd	s10, 384(sp)                    # 8-byte Folded Spill
	sd	s11, 376(sp)                    # 8-byte Folded Spill
	mv	s5, a5
	mv	s8, a3
	mv	s7, a2
	mv	s10, a1
	mv	s11, a0
	sd	zero, 168(sp)                   # 8-byte Folded Spill
	li	s4, 0
	li	a3, 0
	ld	s0, 504(sp)
	ld	ra, 496(sp)
	ld	a5, 488(sp)
	ld	a0, 480(sp)
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	a0, 1048080
	lui	s1, 16
	li	a1, 2
	sd	a1, 320(sp)                     # 8-byte Folded Spill
	li	s9, 256
	li	s2, 257
	lui	a1, 233472
	lui	a2, 260096
	add	t4, s11, a0
	add	a0, s11, s1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	a0, s7, s1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	lui	s6, 16
	add	s1, s1, s10
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa1, a1
	fmv.w.x	fa0, a2
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	s10, 128(sp)                    # 8-byte Folded Spill
	sd	s7, 120(sp)                     # 8-byte Folded Spill
	sd	s0, 304(sp)                     # 8-byte Folded Spill
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	ra, 104(sp)                     # 8-byte Folded Spill
	sd	a6, 56(sp)                      # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 216(sp)                     # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	mv	a2, s5
	mv	t1, s11
	sd	s5, 208(sp)                     # 8-byte Folded Spill
	sd	a4, 312(sp)                     # 8-byte Folded Spill
	sd	s8, 200(sp)                     # 8-byte Folded Spill
	sd	s7, 48(sp)                      # 8-byte Folded Spill
	sd	s10, 40(sp)                     # 8-byte Folded Spill
	sd	s11, 32(sp)                     # 8-byte Folded Spill
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	t4, 16(sp)                      # 8-byte Folded Spill
	fsw	fa1, 12(sp)                     # 4-byte Folded Spill
	fsw	fa0, 196(sp)                    # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	s4, 184(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 2
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	ld	t1, 176(sp)                     # 8-byte Folded Reload
	add	t1, t1, a1
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a7, 72(sp)                      # 8-byte Folded Reload
	addi	a7, a7, 8
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	s7, 48(sp)                      # 8-byte Folded Reload
	ld	s10, 40(sp)                     # 8-byte Folded Reload
	ld	s11, 32(sp)                     # 8-byte Folded Reload
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	li	a0, 32
	beq	a3, a0, .LBB0_59
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
                                        #     Child Loop BB0_16 Depth 2
                                        #     Child Loop BB0_18 Depth 2
                                        #     Child Loop BB0_21 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
                                        #     Child Loop BB0_33 Depth 2
                                        #     Child Loop BB0_35 Depth 2
                                        #     Child Loop BB0_38 Depth 2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_43 Depth 3
                                        #     Child Loop BB0_45 Depth 2
                                        #     Child Loop BB0_48 Depth 2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	addi	a6, a0, 8
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	add	a0, a0, ra
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 368(sp)                     # 8-byte Folded Spill
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	add	a6, a6, s5
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	t4, s9, e32, m4, ta, ma
	#NO_APP
	slli	t6, t4, 1
	slli	a5, t4, 2
	slli	t2, t4, 3
	add	t0, t1, t2
	sd	t1, 176(sp)                     # 8-byte Folded Spill
	mv	t5, s4
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v28

	#NO_APP
	addi	t5, t5, 1
	addi	t1, t1, 1024
	fsw	fa5, 0(s3)
	addi	t0, t0, 1024
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	beq	t5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	s3, t5, 2
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	flw	fa5, 0(s3)
	#APP
	vfmv.s.f	v28, fa5

	#NO_APP
	bgeu	t6, s2, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a4, 0
	mv	t3, t0
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	a4, a4, 1
	add	t3, t3, s6
	li	a0, 32
	beq	a4, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a1, 0
	li	a0, 0
	mv	s1, t3
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a2, s1
	slli	s0, a4, 16
	slli	s1, t5, 10
	slli	a0, a0, 2
	add	s0, s0, s11
	add	a0, a0, s1
	add	a0, a0, s0
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	#APP
	vfredosum.vs	v28, v4, v28

	#NO_APP
	add	a1, a1, t6
	add	a3, t6, a1
	add	s1, a2, t2
	mv	a0, a1
	bltu	a3, s2, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 255
	bltu	a0, a1, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	add	a1, a1, t4
	add	a2, a2, a5
	bltu	a1, s9, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
	mv	s1, t1
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a2, 0
	mv	a1, s1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	add	a2, a2, t4
	add	a1, a1, a5
	bltu	a2, s9, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a0, a0, 1
	add	s1, s1, s6
	li	a1, 32
	bne	a0, a1, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	mv	a1, a2
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa1
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	mv	a0, a7
	mv	a1, a2
	ld	t0, 176(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	flw	fa4, 0(a1)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a2)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a2)
	addi	a1, a1, 4
	fmul.s	fa5, fa5, fa3
	fmul.s	fa4, fa4, fa2
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	t5, t0, t2
	mv	t3, s4
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa5, v28

	#NO_APP
	addi	t3, t3, 1
	addi	t0, t0, 1024
	fsw	fa5, 0(a6)
	addi	t5, t5, 1024
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	beq	t3, a0, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	a4, t3, 2
	add	a6, ra, a4
	flw	fa5, 0(a6)
	#APP
	vfmv.s.f	v28, fa5

	#NO_APP
	add	a4, a4, s5
	bgeu	t6, s2, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s0, 31
	mv	t1, t5
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s0, s0, 1
	add	t1, t1, s6
	li	a0, 63
	beq	s0, a0, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	a0, 0
	li	s1, 0
	mv	a1, t1
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a2, s0, 16
	slli	a3, t3, 10
	slli	s1, s1, 2
	add	a2, a2, s3
	add	a3, a3, s1
	add	a2, a2, a3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a5
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	flw	fa5, 0(a4)
	mv	a2, a1
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfredosum.vs	v28, v4, v28

	#NO_APP
	add	a0, a0, t6
	add	a3, t6, a0
	add	a1, a1, t2
	mv	s1, a0
	bltu	a3, s2, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	a1, 255
	bltu	a1, a0, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	add	a0, a0, t4
	add	a2, a2, a5
	bltu	a0, s9, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a0, 31
	mv	s1, t0
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a1, 0
	mv	a2, s1
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v28, v0, v28

	#NO_APP
	add	a1, a1, t4
	add	a2, a2, a5
	bltu	a1, s9, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a0, a0, 1
	add	s1, s1, s6
	li	a1, 63
	bne	a0, a1, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	fsw	fa2, 344(sp)                    # 4-byte Folded Spill
	fsw	fa3, 352(sp)                    # 4-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	ld	s6, 96(sp)                      # 8-byte Folded Reload
	mv	a1, s6
	ld	a2, 368(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa1
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a2, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s4, 184(sp)                     # 8-byte Folded Spill
	sd	a7, 72(sp)                      # 8-byte Folded Spill
	mv	s0, s6
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	s3, 360(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 196(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s3, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	ra, s9, e32, m4, ta, ma
	#NO_APP
	slli	s4, ra, 1
	slli	t1, ra, 3
	slli	a5, ra, 2
	add	t4, s11, a5
	add	t5, s7, a5
	add	t6, s10, a5
	ld	a6, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	ld	s3, 176(sp)                     # 8-byte Folded Reload
	ld	t0, 168(sp)                     # 8-byte Folded Reload
	ld	t2, 184(sp)                     # 8-byte Folded Reload
	flw	fa1, 352(sp)                    # 4-byte Folded Reload
	flw	ft0, 344(sp)                    # 4-byte Folded Reload
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	addi	t2, t2, 1
	addi	t0, t0, 1024
	addi	s3, s3, 1024
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	beq	t2, a0, .LBB0_44
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_43 Depth 3
	slli	t3, t2, 2
	li	a1, 0
	bltu	s9, s4, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	add	s1, s5, t3
	ld	s0, 304(sp)                     # 8-byte Folded Reload
	add	s0, s0, t3
	add	a0, s8, t3
	ld	a3, 312(sp)                     # 8-byte Folded Reload
	add	a3, a3, t3
	mv	a4, t0
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, s11, a4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, t4, a4
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	flw	fa5, 0(s1)
	flw	fa4, 0(s0)
	add	a2, s7, a4
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	flw	fa3, 0(a0)
	flw	fa2, 0(a3)
	add	a2, s10, a4
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t5, a4
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4

	#NO_APP
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa3
	vfadd.vf	v4, v4, fa2

	#NO_APP
	add	a2, t6, a4
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a1, a1, s4
	add	a2, s4, a1
	add	a4, a4, t1
	bltu	a2, s2, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	a0, 255
	bltu	a0, a1, .LBB0_37
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	add	a0, s5, t3
	ld	a3, 304(sp)                     # 8-byte Folded Reload
	add	a3, a3, t3
	add	a4, s8, t3
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	add	t3, t3, a2
	slli	a2, a1, 2
	add	s1, s3, a2
	add	s0, a7, a2
	add	a2, a2, a6
.LBB0_43:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	flw	fa5, 0(a0)
	flw	fa4, 0(a3)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	flw	fa5, 0(a4)
	flw	fa4, 0(t3)
	#APP
	vfmul.vf	v0, v0, fa5
	vfadd.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a1, a1, ra
	add	s1, s1, a5
	add	s0, s0, a5
	add	a2, a2, a5
	bltu	a1, s9, .LBB0_43
	j	.LBB0_37
.LBB0_44:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	mv	a1, s6
	ld	a3, 368(sp)                     # 8-byte Folded Reload
.LBB0_45:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	flw	fa4, 0(a1)
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a2)
	addi	a1, a1, 4
	fmul.s	fa5, fa5, fa1
	fmul.s	fa4, fa4, fa3
	fmul.s	fa4, fa4, ft0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a1, a3, .LBB0_45
# %bb.46:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s10, 136(sp)                    # 8-byte Folded Reload
	add	t3, s10, a5
	ld	s11, 144(sp)                    # 8-byte Folded Reload
	add	t0, s11, a5
	ld	a3, 152(sp)                     # 8-byte Folded Reload
	add	t5, a3, a5
	add	t2, s10, t1
	add	s3, s11, t1
	add	a2, a3, t1
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	flw	fa1, 12(sp)                     # 4-byte Folded Reload
	ld	a4, 312(sp)                     # 8-byte Folded Reload
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=2
	ld	s1, 224(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	a3, 232(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1024
	ld	s11, 240(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 1024
	ld	s10, 248(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 1024
	ld	t3, 296(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	t0, 288(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 1024
	ld	t5, 280(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	t2, 272(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1024
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	ld	a4, 312(sp)                     # 8-byte Folded Reload
	ld	s8, 200(sp)                     # 8-byte Folded Reload
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	beq	s1, a0, .LBB0_1
.LBB0_48:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	s1, 224(sp)                     # 8-byte Folded Spill
	slli	s7, s1, 2
	add	a6, s5, s7
	ld	s1, 304(sp)                     # 8-byte Folded Reload
	add	s1, s1, s7
	add	a7, s8, s7
	add	s7, s7, a4
	sd	t3, 296(sp)                     # 8-byte Folded Spill
	sd	t0, 288(sp)                     # 8-byte Folded Spill
	sd	t5, 280(sp)                     # 8-byte Folded Spill
	sd	t2, 272(sp)                     # 8-byte Folded Spill
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	sd	a2, 256(sp)                     # 8-byte Folded Spill
	sd	s10, 248(sp)                    # 8-byte Folded Spill
	sd	s11, 240(sp)                    # 8-byte Folded Spill
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	bgeu	s4, s2, .LBB0_55
# %bb.49:                               #   in Loop: Header=BB0_48 Depth=2
	li	a4, 63
	mv	s0, t0
	j	.LBB0_51
.LBB0_50:                               #   in Loop: Header=BB0_51 Depth=3
	ld	a4, 368(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	lui	a0, 16
	add	t3, t3, a0
	add	s10, s10, a0
	add	s0, s0, a0
	add	s11, s11, a0
	ld	t5, 328(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a3, 336(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	t2, 344(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	s3, 352(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	lui	s6, 16
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 94
	beq	a4, a0, .LBB0_47
.LBB0_51:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a4, 368(sp)                     # 8-byte Folded Spill
	li	a0, 0
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	sd	s3, 352(sp)                     # 8-byte Folded Spill
	sd	t2, 344(sp)                     # 8-byte Folded Spill
	sd	a3, 336(sp)                     # 8-byte Folded Spill
	mv	t6, a3
	sd	t5, 328(sp)                     # 8-byte Folded Spill
	mv	t0, t5
	mv	t5, s11
	mv	s8, s0
	mv	t4, s10
	mv	s6, t3
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t6)

	#NO_APP
	#APP
	vle32.v	v4, (t0)

	#NO_APP
	flw	fa5, 0(a6)
	flw	fa4, 0(s1)
	mv	a1, t2
	mv	a3, s3
	mv	a4, a2
	add	a0, a0, s4
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (t5)

	#NO_APP
	flw	fa3, 0(a7)
	flw	fa2, 0(s7)
	add	s5, s4, a0
	add	t0, t0, t1
	add	t5, t5, t1
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (t4)

	#NO_APP
	add	t4, t4, t1
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4

	#NO_APP
	#APP
	vse32.v	v4, (s8)

	#NO_APP
	add	s8, s8, t1
	#APP
	vfmul.vf	v4, v4, fa3
	vfadd.vf	v4, v4, fa2

	#NO_APP
	#APP
	vse32.v	v4, (s6)

	#NO_APP
	add	s6, s6, t1
	add	t6, t6, t1
	add	t2, t2, t1
	add	s3, s3, t1
	add	a2, a2, t1
	bltu	s5, s2, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 255
	bltu	a2, a0, .LBB0_50
.LBB0_54:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a0, a0, ra
	add	a1, a1, a5
	add	a3, a3, a5
	add	a4, a4, a5
	bltu	a0, s9, .LBB0_54
	j	.LBB0_50
.LBB0_55:                               #   in Loop: Header=BB0_48 Depth=2
	li	t0, 63
	mv	s0, a3
.LBB0_56:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_57 Depth 4
	li	a2, 0
	mv	a1, s10
	mv	a3, s11
	mv	a4, s0
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	fa5, 0(a6)
	flw	fa4, 0(s1)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	flw	fa5, 0(a7)
	flw	fa4, 0(s7)
	#APP
	vfmul.vf	v0, v0, fa5
	vfadd.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a2, a2, ra
	add	a4, a4, a5
	add	a3, a3, a5
	add	a1, a1, a5
	bltu	a2, s9, .LBB0_57
# %bb.58:                               #   in Loop: Header=BB0_56 Depth=3
	addi	t0, t0, 1
	lui	a1, 16
	add	s0, s0, a1
	add	s11, s11, a1
	lui	s6, 16
	add	s10, s10, a1
	li	a1, 94
	bne	t0, a1, .LBB0_56
	j	.LBB0_47
.LBB0_59:
	ld	ra, 472(sp)                     # 8-byte Folded Reload
	ld	s0, 464(sp)                     # 8-byte Folded Reload
	ld	s1, 456(sp)                     # 8-byte Folded Reload
	ld	s2, 448(sp)                     # 8-byte Folded Reload
	ld	s3, 440(sp)                     # 8-byte Folded Reload
	ld	s4, 432(sp)                     # 8-byte Folded Reload
	ld	s5, 424(sp)                     # 8-byte Folded Reload
	ld	s6, 416(sp)                     # 8-byte Folded Reload
	ld	s7, 408(sp)                     # 8-byte Folded Reload
	ld	s8, 400(sp)                     # 8-byte Folded Reload
	ld	s9, 392(sp)                     # 8-byte Folded Reload
	ld	s10, 384(sp)                    # 8-byte Folded Reload
	ld	s11, 376(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 480
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
