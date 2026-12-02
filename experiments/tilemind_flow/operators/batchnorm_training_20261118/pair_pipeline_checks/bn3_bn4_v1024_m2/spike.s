	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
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
	sd	a4, 336(sp)                     # 8-byte Folded Spill
	sd	a3, 328(sp)                     # 8-byte Folded Spill
	mv	ra, a0
	li	a4, 0
	li	s5, 0
	li	s1, 0
	ld	s0, 584(sp)
	ld	s6, 576(sp)
	ld	s7, 568(sp)
	ld	a0, 560(sp)
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	lui	a0, 1048080
	lui	s8, 16
	li	s9, 2
	li	s10, 257
	li	s11, 255
	li	a7, 32
	lui	t1, 233472
	lui	a3, 260096
	add	t0, ra, a0
	add	a0, ra, s8
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	a0, a2, s8
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	a0, a1, s8
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, t1
	fmv.w.x	fa4, a3
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	sd	a2, 184(sp)                     # 8-byte Folded Spill
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	sd	s0, 344(sp)                     # 8-byte Folded Spill
	sd	s0, 88(sp)                      # 8-byte Folded Spill
	li	s0, 256
	sd	s6, 80(sp)                      # 8-byte Folded Spill
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	sd	a6, 160(sp)                     # 8-byte Folded Spill
	sd	s7, 72(sp)                      # 8-byte Folded Spill
	mv	a2, a5
	mv	t1, ra
	sd	a5, 352(sp)                     # 8-byte Folded Spill
	sd	ra, 168(sp)                     # 8-byte Folded Spill
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	sd	s7, 16(sp)                      # 8-byte Folded Spill
	sd	t0, 360(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	addi	s5, s5, 2
	ld	s9, 320(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 2
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	ld	t1, 152(sp)                     # 8-byte Folded Reload
	add	t1, t1, a1
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	add	a4, a4, a1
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
	ld	ra, 168(sp)                     # 8-byte Folded Reload
	ld	s6, 24(sp)                      # 8-byte Folded Reload
	ld	s7, 16(sp)                      # 8-byte Folded Reload
	lui	s8, 16
	li	s11, 255
	li	a7, 32
	beq	s1, a7, .LBB0_60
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
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	slli	a0, s1, 3
	addi	a6, a0, 8
	add	a1, s7, a0
	add	a0, a0, s6
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 448(sp)                     # 8-byte Folded Spill
	ld	t0, 344(sp)                     # 8-byte Folded Reload
	add	t0, t0, a6
	add	a6, a6, a5
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	s3, s0, e32, m2, ta, ma
	#NO_APP
	slli	a2, s3, 2
	slli	t2, s3, 3
	slli	t5, s3, 4
	sub	s2, t5, a2
	add	t3, t1, t5
	sd	t1, 152(sp)                     # 8-byte Folded Spill
	mv	s4, s5
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa3, v31

	#NO_APP
	addi	s4, s4, 1
	addi	t1, t1, 1024
	fsw	fa3, 0(t4)
	addi	t3, t3, 1024
	beq	s4, s9, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	t4, s4, 2
	add	t4, t4, s7
	flw	fa3, 0(t4)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	bgeu	a2, s10, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s1, 0
	mv	t6, t3
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s1, s1, 1
	add	t6, t6, s8
	beq	s1, a7, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a3, 0
	li	a0, 0
	mv	a4, t6
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a1, a4
	slli	a4, s1, 16
	slli	s0, s4, 10
	slli	a0, a0, 2
	add	a4, a4, ra
	add	a0, a0, s0
	add	a0, a0, a4
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a4, a0, a2
	add	s0, a0, t2
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vle32.v	v4, (s0)

	#NO_APP
	add	a0, a0, s2
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a3, a3, a2
	add	s0, a2, a3
	add	a4, a1, t5
	mv	a0, a3
	bltu	s0, s10, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	s0, 256
	bltu	s11, a3, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s3
	add	a1, a1, a2
	bltu	a3, s0, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
	mv	a1, t1
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a3, 0
	mv	a4, a1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s3
	add	a4, a4, a2
	bltu	a3, s0, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a0, a0, 1
	add	a1, a1, s8
	bne	a0, a7, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	mv	a1, a3
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa3, 0(a0)
	fmul.s	fa3, fa3, fa5
	fsw	fa3, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	li	a5, 63
	ld	t3, 152(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa0, 0(a3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a1)
	addi	a3, a3, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a0)
	addi	a0, a0, 4
	bne	a3, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	a6, t3, t5
	mv	t6, s5
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	addi	t6, t6, 1
	addi	t3, t3, 1024
	fsw	fa1, 0(t1)
	addi	a6, a6, 1024
	beq	t6, s9, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	s1, t6, 2
	add	t1, s6, s1
	flw	fa1, 0(t1)
	#APP
	vfmv.s.f	v31, fa1

	#NO_APP
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	bgeu	a2, s10, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s4, 31
	mv	t4, a6
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s4, s4, 1
	add	t4, t4, s8
	beq	s4, a5, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	a3, 0
	li	s0, 0
	mv	a0, t4
	ld	a7, 360(sp)                     # 8-byte Folded Reload
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a1, s4, 16
	slli	a4, t6, 10
	slli	s0, s0, 2
	add	a1, a1, a7
	add	a4, a4, s0
	add	a1, a1, a4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a4, a1, a2
	add	s0, a1, t2
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vle32.v	v4, (s0)

	#NO_APP
	add	a1, a1, s2
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	flw	fa1, 0(s1)
	mv	a4, a0
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a3, a3, a2
	add	a1, a2, a3
	add	a0, a0, t5
	mv	s0, a3
	bltu	a1, s10, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	s0, 256
	bltu	s11, a3, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s3
	add	a4, a4, a2
	bltu	a3, s0, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a0, 31
	mv	a1, t3
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a3, 0
	mv	a4, a1
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	fa1, 0(s1)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s3
	add	a4, a4, a2
	bltu	a3, s0, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a0, a0, 1
	add	a1, a1, s8
	bne	a0, a5, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	ld	a2, 448(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	fmul.s	fa1, fa1, fa5
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a2, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s9, 320(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	ld	a5, 352(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a2)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa4, fa1
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, t0, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	t2, s0, e32, m2, ta, ma
	#NO_APP
	slli	s9, t2, 2
	slli	a0, t2, 4
	slli	s8, t2, 3
	add	t3, ra, s9
	add	t1, ra, s8
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	sub	s10, a0, s9
	add	s11, a4, s9
	add	t5, a4, s8
	add	t0, s1, s9
	sd	s8, 440(sp)                     # 8-byte Folded Spill
	add	s8, s8, s1
	add	ra, ra, s10
	add	t6, a4, s10
	sd	s10, 432(sp)                    # 8-byte Folded Spill
	add	s10, s10, s1
	ld	s2, 104(sp)                     # 8-byte Folded Reload
	ld	s3, 96(sp)                      # 8-byte Folded Reload
	ld	s4, 152(sp)                     # 8-byte Folded Reload
	ld	s7, 64(sp)                      # 8-byte Folded Reload
	sd	s5, 56(sp)                      # 8-byte Folded Spill
	mv	t4, s5
	sd	t2, 368(sp)                     # 8-byte Folded Spill
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	addi	t4, t4, 1
	addi	s7, s7, 1024
	addi	s4, s4, 1024
	addi	s3, s3, 1024
	addi	s2, s2, 1024
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	li	s0, 256
	beq	t4, a0, .LBB0_45
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_44 Depth 3
	slli	s6, t4, 2
	bltu	s0, s9, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	li	s0, 0
	add	a2, a5, s6
	ld	a3, 344(sp)                     # 8-byte Folded Reload
	add	a3, a3, s6
	ld	a1, 328(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	ld	t2, 336(sp)                     # 8-byte Folded Reload
	add	t2, t2, s6
	mv	s5, s7
	ld	a6, 168(sp)                     # 8-byte Folded Reload
	li	a7, 257
	ld	a5, 376(sp)                     # 8-byte Folded Reload
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, a6, s5
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, t3, s5
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, t1, s5
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, ra, s5
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	flw	fa1, 0(a2)
	flw	fa0, 0(a3)
	add	a0, a4, s5
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s11, s5
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	flw	ft0, 0(a1)
	flw	ft1, 0(t2)
	add	a0, s1, s5
	#APP
	vfmul.vf	v0, v0, ft0
	vfadd.vf	v0, v0, ft1

	#NO_APP
	#APP
	vfmul.vf	v2, v2, ft0
	vfadd.vf	v2, v2, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, t0, s5
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, t5, s5
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vf	v4, v4, fa0

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vf	v6, v6, fa0

	#NO_APP
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, t6, s5
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	a0, s8, s5
	#APP
	vfmul.vf	v4, v4, ft0
	vfadd.vf	v4, v4, ft1

	#NO_APP
	#APP
	vfmul.vf	v6, v6, ft0
	vfadd.vf	v6, v6, ft1

	#NO_APP
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, s10, s5
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	s0, s0, s9
	add	a0, s9, s0
	add	s5, s5, a5
	bltu	a0, a7, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	a6, 256
	li	a0, 255
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	ld	t2, 368(sp)                     # 8-byte Folded Reload
	bltu	a0, s0, .LBB0_37
	j	.LBB0_43
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	li	s0, 0
	li	a6, 256
.LBB0_43:                               #   in Loop: Header=BB0_38 Depth=2
	add	a1, a5, s6
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	add	a2, a2, s6
	ld	a3, 328(sp)                     # 8-byte Folded Reload
	add	a3, a3, s6
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	slli	s1, s0, 2
	add	a0, s4, s1
	add	a4, s3, s1
	add	s1, s1, s2
.LBB0_44:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	flw	fa1, 0(a1)
	flw	fa0, 0(a2)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	flw	fa1, 0(a3)
	flw	fa0, 0(s6)
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s0, s0, t2
	add	a0, a0, s9
	add	a4, a4, s9
	add	s1, s1, s9
	bltu	s0, a6, .LBB0_44
	j	.LBB0_37
.LBB0_45:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	ld	a3, 448(sp)                     # 8-byte Folded Reload
.LBB0_46:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	flw	fa0, 0(a1)
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	ft0, %pcrel_lo(.Lpcrel_hi3)(a2)
	addi	a1, a1, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, ft0
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a0)
	addi	a0, a0, 4
	bne	a1, a3, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s2, 112(sp)                     # 8-byte Folded Reload
	ld	s3, 432(sp)                     # 8-byte Folded Reload
	add	s7, s2, s3
	ld	t4, 440(sp)                     # 8-byte Folded Reload
	add	t1, s2, t4
	add	s8, s2, s9
	ld	t3, 120(sp)                     # 8-byte Folded Reload
	add	a6, t3, s3
	add	s5, t3, t4
	add	s4, t3, s9
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	add	s3, s3, a4
	add	t4, t4, a4
	add	t5, a4, s9
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	add	ra, s2, a2
	add	s1, t3, a2
	add	a2, a2, a4
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	li	s10, 257
	j	.LBB0_49
.LBB0_48:                               #   in Loop: Header=BB0_49 Depth=2
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1024
	ld	t3, 208(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	s2, 216(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 1024
	ld	s7, 312(sp)                     # 8-byte Folded Reload
	addi	s7, s7, 1024
	ld	t1, 304(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 1024
	ld	s8, 296(sp)                     # 8-byte Folded Reload
	addi	s8, s8, 1024
	ld	a6, 288(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 1024
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	addi	s5, s5, 1024
	ld	s4, 272(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 1024
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	t4, 256(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t5, 248(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	ra, 240(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 1024
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1024
	ld	a2, 224(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	li	s10, 257
	beq	a1, a0, .LBB0_1
.LBB0_49:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_57 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #       Child Loop BB0_52 Depth 3
                                        #         Child Loop BB0_53 Depth 4
                                        #         Child Loop BB0_55 Depth 4
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	slli	t6, a1, 2
	add	a5, a5, t6
	sd	a5, 416(sp)                     # 8-byte Folded Spill
	ld	s6, 344(sp)                     # 8-byte Folded Reload
	add	s6, s6, t6
	ld	s11, 328(sp)                    # 8-byte Folded Reload
	add	s11, s11, t6
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	sd	s7, 312(sp)                     # 8-byte Folded Spill
	sd	t1, 304(sp)                     # 8-byte Folded Spill
	sd	s8, 296(sp)                     # 8-byte Folded Spill
	sd	a6, 288(sp)                     # 8-byte Folded Spill
	sd	s5, 280(sp)                     # 8-byte Folded Spill
	sd	s4, 272(sp)                     # 8-byte Folded Spill
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	sd	t4, 256(sp)                     # 8-byte Folded Spill
	sd	t5, 248(sp)                     # 8-byte Folded Spill
	sd	ra, 240(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	sd	s2, 216(sp)                     # 8-byte Folded Spill
	sd	t3, 208(sp)                     # 8-byte Folded Spill
	sd	a4, 200(sp)                     # 8-byte Folded Spill
	bgeu	s9, s10, .LBB0_56
# %bb.50:                               #   in Loop: Header=BB0_49 Depth=2
	li	a5, 63
	mv	s10, a4
	mv	a4, t5
	mv	a7, s3
	sd	t3, 440(sp)                     # 8-byte Folded Spill
	mv	a3, s4
	sd	s5, 432(sp)                     # 8-byte Folded Spill
	sd	s8, 424(sp)                     # 8-byte Folded Spill
	mv	a1, s7
	j	.LBB0_52
.LBB0_51:                               #   in Loop: Header=BB0_52 Depth=3
	ld	a5, 408(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	lui	a0, 16
	add	a1, a1, a0
	add	t1, s4, a0
	ld	a2, 424(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 424(sp)                     # 8-byte Folded Spill
	add	s2, s8, a0
	add	a6, a6, a0
	ld	a2, 432(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 432(sp)                     # 8-byte Folded Spill
	add	a3, s5, a0
	ld	a2, 440(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 440(sp)                     # 8-byte Folded Spill
	add	a7, t3, a0
	add	t4, t4, a0
	add	a4, s3, a0
	add	s10, t5, a0
	ld	ra, 384(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s1, 392(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a2, 400(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 94
	beq	a5, a0, .LBB0_48
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_53 Depth 4
                                        #         Child Loop BB0_55 Depth 4
	sd	t4, 448(sp)                     # 8-byte Folded Spill
	sd	a5, 408(sp)                     # 8-byte Folded Spill
	li	t2, 0
	li	t0, 0
	sd	a2, 400(sp)                     # 8-byte Folded Spill
	mv	a0, a2
	sd	s1, 392(sp)                     # 8-byte Folded Spill
	mv	s3, a4
	mv	a4, s1
	sd	ra, 384(sp)                     # 8-byte Folded Spill
	mv	t5, s10
	mv	t3, a7
	mv	s5, a3
	ld	s10, 440(sp)                    # 8-byte Folded Reload
	mv	s8, s2
	mv	s2, a6
	ld	a6, 432(sp)                     # 8-byte Folded Reload
	mv	s4, t1
	ld	t1, 424(sp)                     # 8-byte Folded Reload
	ld	s7, 416(sp)                     # 8-byte Folded Reload
	ld	t4, 376(sp)                     # 8-byte Folded Reload
.LBB0_53:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_52 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a7, ra
	mv	a2, a4
	mv	a3, a0
	add	a0, t5, t2
	add	a4, s3, t2
	ld	a5, 448(sp)                     # 8-byte Folded Reload
	add	a5, a5, t2
	add	s1, t3, t2
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vle32.v	v4, (a5)

	#NO_APP
	#APP
	vle32.v	v6, (s1)

	#NO_APP
	flw	fa3, 0(s7)
	flw	fa2, 0(s6)
	add	a0, s10, t2
	add	a4, s5, t2
	add	a5, s8, t2
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa3
	vfmul.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	flw	fa1, 0(s11)
	flw	fa0, 0(t6)
	add	a0, t1, t2
	add	a4, a6, t2
	add	s1, s2, t2
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s4, t2
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, a1, t2
	add	t0, t0, s9
	#APP
	vfsub.vf	v4, v4, fa3
	vfmul.vf	v4, v4, fa2

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa3
	vfmul.vf	v6, v6, fa2

	#NO_APP
	#APP
	vse32.v	v4, (a4)

	#NO_APP
	add	s0, s9, t0
	#APP
	vse32.v	v6, (s1)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa1
	vfadd.vf	v4, v4, fa0

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa1
	vfadd.vf	v6, v6, fa0

	#NO_APP
	#APP
	vse32.v	v4, (a5)

	#NO_APP
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	t2, t2, t4
	add	ra, ra, t4
	add	a4, a2, t4
	add	a0, a3, t4
	li	a5, 257
	bltu	s0, a5, .LBB0_53
# %bb.54:                               #   in Loop: Header=BB0_52 Depth=3
	mv	a6, s2
	ld	t4, 448(sp)                     # 8-byte Folded Reload
	li	s0, 256
	li	a0, 255
	ld	t2, 368(sp)                     # 8-byte Folded Reload
	bltu	a0, t0, .LBB0_51
.LBB0_55:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_52 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a7)

	#NO_APP
	add	t0, t0, t2
	add	a7, a7, s9
	add	a2, a2, s9
	add	a3, a3, s9
	bltu	t0, s0, .LBB0_55
	j	.LBB0_51
.LBB0_56:                               #   in Loop: Header=BB0_49 Depth=2
	li	a6, 63
	mv	a3, t3
	mv	a2, a4
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_58 Depth 4
	li	a4, 0
	mv	a0, s2
	mv	a5, a3
	mv	s1, a2
	ld	a1, 416(sp)                     # 8-byte Folded Reload
.LBB0_58:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	flw	fa3, 0(a1)
	flw	fa2, 0(s6)
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	flw	fa3, 0(s11)
	flw	fa2, 0(t6)
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a4, a4, t2
	add	s1, s1, s9
	add	a5, a5, s9
	add	a0, a0, s9
	bltu	a4, s0, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_57 Depth=3
	addi	a6, a6, 1
	lui	a0, 16
	add	a2, a2, a0
	add	a3, a3, a0
	add	s2, s2, a0
	li	a0, 94
	bne	a6, a0, .LBB0_57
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
