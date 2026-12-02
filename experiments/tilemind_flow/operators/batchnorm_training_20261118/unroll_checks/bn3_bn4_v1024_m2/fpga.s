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
	addi	sp, sp, -560
	sd	ra, 552(sp)                     # 8-byte Folded Spill
	sd	s0, 544(sp)                     # 8-byte Folded Spill
	sd	s1, 536(sp)                     # 8-byte Folded Spill
	sd	s2, 528(sp)                     # 8-byte Folded Spill
	sd	s3, 520(sp)                     # 8-byte Folded Spill
	sd	s4, 512(sp)                     # 8-byte Folded Spill
	sd	s5, 504(sp)                     # 8-byte Folded Spill
	sd	s6, 496(sp)                     # 8-byte Folded Spill
	sd	s7, 488(sp)                     # 8-byte Folded Spill
	sd	s8, 480(sp)                     # 8-byte Folded Spill
	sd	s9, 472(sp)                     # 8-byte Folded Spill
	sd	s10, 464(sp)                    # 8-byte Folded Spill
	sd	s11, 456(sp)                    # 8-byte Folded Spill
	sd	a7, 144(sp)                     # 8-byte Folded Spill
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	sd	a3, 352(sp)                     # 8-byte Folded Spill
	mv	s5, a0
	li	s0, 0
	li	s7, 0
	li	a3, 0
	ld	s1, 584(sp)
	ld	s8, 576(sp)
	ld	s2, 568(sp)
	ld	a0, 560(sp)
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	lui	a0, 1048080
	lui	s10, 16
	li	s6, 2
	li	ra, 256
	li	s9, 257
	li	a4, 32
	lui	a7, 233472
	lui	t0, 260096
	add	t2, s5, a0
	add	a0, s5, s10
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	a0, a2, s10
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	a0, a1, s10
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa3, a7
	fmv.w.x	fa1, t0
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 360(sp)                     # 8-byte Folded Spill
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	sd	s8, 80(sp)                      # 8-byte Folded Spill
	sd	a6, 40(sp)                      # 8-byte Folded Spill
	sd	a6, 168(sp)                     # 8-byte Folded Spill
	sd	s2, 72(sp)                      # 8-byte Folded Spill
	sd	a5, 368(sp)                     # 8-byte Folded Spill
	mv	t1, s5
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	sd	s5, 176(sp)                     # 8-byte Folded Spill
	sd	s8, 32(sp)                      # 8-byte Folded Spill
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	sd	t2, 376(sp)                     # 8-byte Folded Spill
	fsw	fa3, 20(sp)                     # 4-byte Folded Spill
	fsw	fa1, 204(sp)                    # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	s7, 160(sp)                     # 8-byte Folded Reload
	addi	s7, s7, 2
	addi	s6, s6, 2
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	ld	t1, 152(sp)                     # 8-byte Folded Reload
	add	t1, t1, a1
	ld	a5, 56(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 8
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	s0, 64(sp)                      # 8-byte Folded Reload
	add	s0, s0, a1
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	s5, 176(sp)                     # 8-byte Folded Reload
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	lui	s10, 16
	li	ra, 256
	li	a4, 32
	flw	fa3, 20(sp)                     # 4-byte Folded Reload
	beq	a3, a4, .LBB0_60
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
                                        #       Child Loop BB0_44 Depth 3
                                        #     Child Loop BB0_46 Depth 2
                                        #     Child Loop BB0_49 Depth 2
                                        #       Child Loop BB0_57 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #       Child Loop BB0_52 Depth 3
                                        #         Child Loop BB0_53 Depth 4
                                        #         Child Loop BB0_55 Depth 4
	sd	s0, 64(sp)                      # 8-byte Folded Spill
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	addi	a6, a0, 8
	add	a1, s2, a0
	add	a0, a0, s8
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 448(sp)                     # 8-byte Folded Spill
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 424(sp)                     # 8-byte Folded Spill
	ld	a2, 368(sp)                     # 8-byte Folded Reload
	add	a6, a6, a2
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	t6, ra, e32, m2, ta, ma
	#NO_APP
	slli	a3, t6, 2
	slli	t2, t6, 3
	slli	t3, t6, 4
	sub	t4, t3, a3
	add	a7, t1, t3
	sd	t1, 152(sp)                     # 8-byte Folded Spill
	mv	t5, s7
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	addi	t5, t5, 1
	addi	t1, t1, 1024
	fsw	fa5, 0(t0)
	addi	a7, a7, 1024
	beq	t5, s6, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	t0, t5, 2
	add	t0, t0, s2
	flw	fa5, 0(t0)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	bgeu	a3, s9, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s0, 0
	mv	s3, a7
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s0, s0, 1
	add	s3, s3, s10
	beq	s0, a4, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a0, 0
	li	a5, 0
	mv	a1, s3
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a2, a1
	slli	a1, s0, 16
	slli	s1, t5, 10
	slli	a5, a5, 2
	add	a1, a1, s5
	add	a5, a5, s1
	add	a1, a1, a5
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a5, a1, a3
	add	s1, a1, t2
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	a1, a1, t4
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a0, a0, a3
	add	s1, a3, a0
	add	a1, a2, t3
	mv	a5, a0
	bltu	s1, s9, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a1, 255
	bltu	a1, a0, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a0, a0, t6
	add	a2, a2, a3
	bltu	a0, ra, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
	mv	a1, t1
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a2, 0
	mv	a5, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a2, a2, t6
	add	a5, a5, a3
	bltu	a2, ra, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a0, a0, 1
	add	a1, a1, s10
	bne	a0, a4, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	mv	a1, a2
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa3
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	mv	a1, a2
	li	s3, 63
	ld	t0, 152(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	flw	fa4, 0(a1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi0)(a2)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	fa0, %pcrel_lo(.Lpcrel_hi1)(a2)
	addi	a1, a1, 4
	fmul.s	fa5, fa5, fa2
	fmul.s	fa4, fa4, fa0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	a6, t0, t3
	mv	t5, s7
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	addi	t5, t5, 1
	addi	t0, t0, 1024
	fsw	fa5, 0(a7)
	addi	a6, a6, 1024
	beq	t5, s6, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	s1, t5, 2
	add	a7, s8, s1
	flw	fa5, 0(a7)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	bgeu	a3, s9, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s0, 31
	mv	t1, a6
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s0, s0, 1
	add	t1, t1, s10
	beq	s0, s3, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	a0, 0
	li	a5, 0
	mv	a4, t1
	ld	s4, 376(sp)                     # 8-byte Folded Reload
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a1, s0, 16
	slli	a2, t5, 10
	slli	a5, a5, 2
	add	a1, a1, s4
	add	a2, a2, a5
	add	a1, a1, a2
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a2, a1, a3
	add	a5, a1, t2
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	#APP
	vle32.v	v4, (a5)

	#NO_APP
	add	a1, a1, t4
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	flw	fa5, 0(s1)
	mv	a1, a4
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa5
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a0, a0, a3
	add	a2, a3, a0
	add	a4, a4, t3
	mv	a5, a0
	bltu	a2, s9, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	a2, 255
	bltu	a2, a0, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a0, a0, t6
	add	a1, a1, a3
	bltu	a0, ra, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a0, 31
	mv	a1, t0
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a4, 0
	mv	a5, a1
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, t6
	add	a5, a5, a3
	bltu	a4, ra, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a0, a0, 1
	add	a1, a1, s10
	bne	a0, s3, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	fsw	fa0, 432(sp)                    # 4-byte Folded Spill
	fsw	fa2, 440(sp)                    # 4-byte Folded Spill
	li	s9, 256
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	ld	a2, 448(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa3
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a2, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s6, 344(sp)                     # 8-byte Folded Spill
	sd	s7, 160(sp)                     # 8-byte Folded Spill
	ld	s0, 168(sp)                     # 8-byte Folded Reload
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	ld	s3, 424(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa1, 204(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa1, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s3, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	a4, s9, e32, m2, ta, ma
	#NO_APP
	slli	s7, a4, 2
	slli	a0, a4, 4
	slli	s8, a4, 3
	add	t2, s5, s7
	add	t1, s5, s8
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	sub	a0, a0, s7
	ld	s4, 192(sp)                     # 8-byte Folded Reload
	add	ra, s4, s7
	add	t3, s4, s8
	ld	t4, 184(sp)                     # 8-byte Folded Reload
	add	a7, t4, s7
	sd	s8, 416(sp)                     # 8-byte Folded Spill
	add	s8, s8, t4
	add	s10, s5, a0
	add	s11, s4, a0
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	add	t4, t4, a0
	ld	a6, 104(sp)                     # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	s3, 152(sp)                     # 8-byte Folded Reload
	ld	s2, 64(sp)                      # 8-byte Folded Reload
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	ld	s4, 368(sp)                     # 8-byte Folded Reload
	sd	a4, 424(sp)                     # 8-byte Folded Spill
	flw	fa0, 432(sp)                    # 4-byte Folded Reload
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	li	s9, 256
	addi	s5, s5, 1
	addi	s2, s2, 1024
	addi	s3, s3, 1024
	addi	t6, t6, 1024
	addi	a6, a6, 1024
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	beq	s5, a0, .LBB0_45
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_44 Depth 3
	slli	s6, s5, 2
	li	s0, 0
	bltu	s9, s7, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	add	t5, s4, s6
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	add	a3, a3, s6
	ld	a1, 352(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	add	a5, s1, s6
	mv	a0, s2
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	ld	t0, 184(sp)                     # 8-byte Folded Reload
	ld	s9, 176(sp)                     # 8-byte Folded Reload
	li	s4, 257
	ld	s1, 384(sp)                     # 8-byte Folded Reload
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, s9, a0
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, t2, a0
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, t1, a0
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, s10, a0
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	flw	fa5, 0(t5)
	flw	fa4, 0(a3)
	flw	fa3, 0(a1)
	flw	fa2, 0(a5)
	add	a2, a4, a0
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vfmul.vf	v8, v0, fa3
	vfadd.vf	v8, v8, fa2

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4
	vfmul.vf	v10, v2, fa3
	vfadd.vf	v10, v10, fa2

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4
	vfmul.vf	v12, v4, fa3
	vfadd.vf	v12, v12, fa2

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa4
	vfmul.vf	v14, v6, fa3
	vfadd.vf	v14, v14, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t0, a0
	#APP
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, ra, a0
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, a7, a0
	#APP
	vse32.v	v10, (a2)

	#NO_APP
	add	a2, t3, a0
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, s8, a0
	#APP
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, s11, a0
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	add	a2, t4, a0
	#APP
	vse32.v	v14, (a2)

	#NO_APP
	add	s0, s0, s7
	add	a2, s7, s0
	add	a0, a0, s1
	bltu	a2, s4, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	t0, 256
	li	a0, 255
	ld	s4, 368(sp)                     # 8-byte Folded Reload
	ld	a4, 424(sp)                     # 8-byte Folded Reload
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	bltu	a0, s0, .LBB0_37
	j	.LBB0_43
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	li	t0, 256
.LBB0_43:                               #   in Loop: Header=BB0_38 Depth=2
	add	t5, s4, s6
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	add	a2, a2, s6
	add	s6, s6, s1
	slli	a0, s0, 2
	add	a3, s3, a0
	add	a5, t6, a0
	add	a0, a0, a6
.LBB0_44:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa5, 0(t5)
	flw	fa4, 0(a1)
	flw	fa3, 0(a2)
	flw	fa2, 0(s6)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vfmul.vf	v2, v0, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	s0, s0, a4
	add	a3, a3, s7
	add	a5, a5, s7
	add	a0, a0, s7
	bltu	s0, t0, .LBB0_44
	j	.LBB0_37
.LBB0_45:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	ld	a3, 448(sp)                     # 8-byte Folded Reload
	flw	fa2, 440(sp)                    # 4-byte Folded Reload
.LBB0_46:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	flw	fa4, 0(a1)
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a2)
	addi	a1, a1, 4
	fmul.s	fa5, fa5, fa2
	fmul.s	fa4, fa4, fa3
	fmul.s	fa4, fa4, fa0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a1, a3, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_2 Depth=1
	ld	ra, 112(sp)                     # 8-byte Folded Reload
	ld	s8, 408(sp)                     # 8-byte Folded Reload
	add	t3, ra, s8
	ld	t4, 416(sp)                     # 8-byte Folded Reload
	add	t6, ra, t4
	add	t0, ra, s7
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	add	t1, s0, s8
	add	s10, s0, t4
	add	s3, s0, s7
	ld	s11, 128(sp)                    # 8-byte Folded Reload
	add	s8, s8, s11
	add	t4, t4, s11
	add	t5, s11, s7
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	add	a2, ra, a0
	add	a1, s0, a0
	add	a0, a0, s11
	ld	a4, 160(sp)                     # 8-byte Folded Reload
	li	s9, 257
	j	.LBB0_49
.LBB0_48:                               #   in Loop: Header=BB0_49 Depth=2
	ld	a4, 216(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	ld	s11, 224(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 1024
	ld	s0, 232(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 1024
	ld	ra, 240(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 1024
	ld	t3, 336(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	t6, 328(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 1024
	ld	t0, 320(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 1024
	ld	t1, 312(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 1024
	ld	s10, 304(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 1024
	ld	s3, 296(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	s8, 288(sp)                     # 8-byte Folded Reload
	addi	s8, s8, 1024
	ld	t4, 280(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t5, 272(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1024
	ld	s4, 368(sp)                     # 8-byte Folded Reload
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	ld	s6, 344(sp)                     # 8-byte Folded Reload
	li	s9, 257
	beq	a4, s6, .LBB0_1
.LBB0_49:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_57 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #       Child Loop BB0_52 Depth 3
                                        #         Child Loop BB0_53 Depth 4
                                        #         Child Loop BB0_55 Depth 4
	sd	a4, 216(sp)                     # 8-byte Folded Spill
	slli	a6, a4, 2
	add	s4, s4, a6
	sd	s4, 432(sp)                     # 8-byte Folded Spill
	ld	s5, 360(sp)                     # 8-byte Folded Reload
	add	s5, s5, a6
	ld	s6, 352(sp)                     # 8-byte Folded Reload
	add	s6, s6, a6
	add	a6, a6, s1
	sd	t3, 336(sp)                     # 8-byte Folded Spill
	sd	t6, 328(sp)                     # 8-byte Folded Spill
	sd	t0, 320(sp)                     # 8-byte Folded Spill
	sd	t1, 312(sp)                     # 8-byte Folded Spill
	sd	s10, 304(sp)                    # 8-byte Folded Spill
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	sd	s8, 288(sp)                     # 8-byte Folded Spill
	sd	t4, 280(sp)                     # 8-byte Folded Spill
	sd	t5, 272(sp)                     # 8-byte Folded Spill
	sd	a2, 264(sp)                     # 8-byte Folded Spill
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	sd	ra, 240(sp)                     # 8-byte Folded Spill
	sd	s0, 232(sp)                     # 8-byte Folded Spill
	sd	s11, 224(sp)                    # 8-byte Folded Spill
	bgeu	s7, s9, .LBB0_56
# %bb.50:                               #   in Loop: Header=BB0_49 Depth=2
	li	a4, 63
	mv	a5, a0
	mv	a3, a2
	mv	s1, t5
	mv	s9, s8
	mv	a2, s0
	mv	s0, s11
	mv	a7, s3
	mv	t5, s10
	sd	t1, 440(sp)                     # 8-byte Folded Spill
	mv	s11, ra
	mv	s4, t3
	j	.LBB0_52
.LBB0_51:                               #   in Loop: Header=BB0_52 Depth=3
	ld	a4, 416(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	lui	a0, 16
	add	s4, s4, a0
	add	t6, t3, a0
	add	t0, t0, a0
	add	s11, s11, a0
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 440(sp)                     # 8-byte Folded Spill
	add	t5, t1, a0
	add	a7, s10, a0
	add	a2, s3, a0
	add	s9, s9, a0
	add	t4, s8, a0
	add	s1, s1, a0
	add	s0, s0, a0
	ld	a3, 392(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a5, 408(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	li	a0, 94
	beq	a4, a0, .LBB0_48
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_53 Depth 4
                                        #         Child Loop BB0_55 Depth 4
	sd	t4, 448(sp)                     # 8-byte Folded Spill
	sd	a4, 416(sp)                     # 8-byte Folded Spill
	mv	s3, a2
	li	a2, 0
	li	a0, 0
	sd	a5, 408(sp)                     # 8-byte Folded Spill
	mv	t2, a5
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	mv	t3, t6
	mv	s8, t0
	mv	t0, a1
	sd	a3, 392(sp)                     # 8-byte Folded Spill
	mv	a1, a3
	mv	s10, a7
	mv	t1, t5
	ld	ra, 440(sp)                     # 8-byte Folded Reload
	ld	s2, 432(sp)                     # 8-byte Folded Reload
	ld	t6, 384(sp)                     # 8-byte Folded Reload
.LBB0_53:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_52 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t5, a1
	mv	t4, t0
	mv	a7, t2
	add	a1, s0, a2
	add	a4, s1, a2
	ld	a3, 448(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	mv	t0, s1
	mv	s1, s0
	add	s0, s9, a2
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, s3, a2
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	#APP
	vle32.v	v6, (s0)

	#NO_APP
	flw	fa5, 0(s2)
	flw	fa4, 0(s5)
	flw	fa3, 0(s6)
	flw	fa2, 0(a6)
	add	a3, s11, a2
	add	a4, s10, a2
	add	s0, s8, a2
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vfmul.vf	v8, v0, fa3
	vfadd.vf	v8, v8, fa2

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4
	vfmul.vf	v10, v2, fa3
	vfadd.vf	v10, v10, fa2

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4
	vfmul.vf	v12, v4, fa3
	vfadd.vf	v12, v12, fa2

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa4
	vfmul.vf	v14, v6, fa3
	vfadd.vf	v14, v14, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a1, t1, a2
	#APP
	vse32.v	v8, (a3)

	#NO_APP
	add	a3, t3, a2
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	add	a4, ra, a2
	#APP
	vse32.v	v10, (s0)

	#NO_APP
	add	s0, s4, a2
	add	a0, a0, s7
	#APP
	vse32.v	v4, (a1)

	#NO_APP
	add	a5, s7, a0
	#APP
	vse32.v	v12, (a3)

	#NO_APP
	#APP
	vse32.v	v6, (a4)

	#NO_APP
	#APP
	vse32.v	v14, (s0)

	#NO_APP
	mv	s0, s1
	mv	s1, t0
	add	a2, a2, t6
	add	a1, t5, t6
	add	t0, t4, t6
	add	t2, t2, t6
	li	a3, 257
	bltu	a5, a3, .LBB0_53
# %bb.54:                               #   in Loop: Header=BB0_52 Depth=3
	mv	t0, s8
	ld	s8, 448(sp)                     # 8-byte Folded Reload
	li	a1, 256
	li	a2, 255
	ld	a3, 424(sp)                     # 8-byte Folded Reload
	bltu	a2, a0, .LBB0_51
.LBB0_55:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_52 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a7)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vfmul.vf	v2, v0, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (t4)

	#NO_APP
	#APP
	vse32.v	v2, (t5)

	#NO_APP
	add	a0, a0, a3
	add	t5, t5, s7
	add	t4, t4, s7
	add	a7, a7, s7
	bltu	a0, a1, .LBB0_55
	j	.LBB0_51
.LBB0_56:                               #   in Loop: Header=BB0_49 Depth=2
	li	t0, 63
	mv	a7, ra
	mv	t1, s0
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_58 Depth 4
	li	a4, 0
	mv	a1, a7
	mv	a2, t1
	mv	a3, s11
	li	a5, 256
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	ld	s1, 432(sp)                     # 8-byte Folded Reload
.LBB0_58:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa5, 0(s1)
	flw	fa4, 0(s5)
	flw	fa3, 0(s6)
	flw	fa2, 0(a6)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vfmul.vf	v2, v0, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vse32.v	v2, (a1)

	#NO_APP
	add	a4, a4, a0
	add	a3, a3, s7
	add	a2, a2, s7
	add	a1, a1, s7
	bltu	a4, a5, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_57 Depth=3
	addi	t0, t0, 1
	lui	a1, 16
	add	s11, s11, a1
	add	t1, t1, a1
	add	a7, a7, a1
	li	a1, 94
	bne	t0, a1, .LBB0_57
	j	.LBB0_48
.LBB0_60:
	ld	ra, 552(sp)                     # 8-byte Folded Reload
	ld	s0, 544(sp)                     # 8-byte Folded Reload
	ld	s1, 536(sp)                     # 8-byte Folded Reload
	ld	s2, 528(sp)                     # 8-byte Folded Reload
	ld	s3, 520(sp)                     # 8-byte Folded Reload
	ld	s4, 512(sp)                     # 8-byte Folded Reload
	ld	s5, 504(sp)                     # 8-byte Folded Reload
	ld	s6, 496(sp)                     # 8-byte Folded Reload
	ld	s7, 488(sp)                     # 8-byte Folded Reload
	ld	s8, 480(sp)                     # 8-byte Folded Reload
	ld	s9, 472(sp)                     # 8-byte Folded Reload
	ld	s10, 464(sp)                    # 8-byte Folded Reload
	ld	s11, 456(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 560
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
