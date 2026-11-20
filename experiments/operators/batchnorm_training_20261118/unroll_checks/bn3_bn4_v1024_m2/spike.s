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
	addi	sp, sp, -544
	sd	ra, 536(sp)                     # 8-byte Folded Spill
	sd	s0, 528(sp)                     # 8-byte Folded Spill
	sd	s1, 520(sp)                     # 8-byte Folded Spill
	sd	s2, 512(sp)                     # 8-byte Folded Spill
	sd	s3, 504(sp)                     # 8-byte Folded Spill
	sd	s4, 496(sp)                     # 8-byte Folded Spill
	sd	s5, 488(sp)                     # 8-byte Folded Spill
	sd	s6, 480(sp)                     # 8-byte Folded Spill
	sd	s7, 472(sp)                     # 8-byte Folded Spill
	sd	s8, 464(sp)                     # 8-byte Folded Spill
	sd	s9, 456(sp)                     # 8-byte Folded Spill
	sd	s10, 448(sp)                    # 8-byte Folded Spill
	sd	s11, 440(sp)                    # 8-byte Folded Spill
	sd	a7, 128(sp)                     # 8-byte Folded Spill
	mv	a7, a0
	sd	zero, 120(sp)                   # 8-byte Folded Spill
	li	s7, 0
	li	s0, 0
	ld	t3, 568(sp)
	ld	s8, 560(sp)
	ld	s9, 552(sp)
	ld	a0, 544(sp)
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	lui	t0, 1048080
	lui	t4, 16
	li	s11, 2
	li	s1, 256
	li	s6, 257
	li	s10, 255
	lui	t1, 233472
	lui	t2, 260096
	add	t0, t0, a7
	sd	t0, 352(sp)                     # 8-byte Folded Spill
	add	a0, a7, t4
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	a0, a2, t4
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	add	a0, a1, t4
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	fmv.w.x	fa5, t1
	fmv.w.x	fa4, t2
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 176(sp)                     # 8-byte Folded Spill
	sd	a2, 72(sp)                      # 8-byte Folded Spill
	sd	t3, 336(sp)                     # 8-byte Folded Spill
	sd	t3, 64(sp)                      # 8-byte Folded Spill
	sd	s8, 56(sp)                      # 8-byte Folded Spill
	sd	a6, 24(sp)                      # 8-byte Folded Spill
	sd	a6, 152(sp)                     # 8-byte Folded Spill
	sd	s9, 48(sp)                      # 8-byte Folded Spill
	mv	a2, a5
	mv	t3, a7
	sd	a5, 344(sp)                     # 8-byte Folded Spill
	sd	a4, 192(sp)                     # 8-byte Folded Spill
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	sd	a7, 160(sp)                     # 8-byte Folded Spill
	sd	s8, 16(sp)                      # 8-byte Folded Spill
	sd	s9, 8(sp)                       # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	li	s1, 256
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	s7, 144(sp)                     # 8-byte Folded Reload
	addi	s7, s7, 2
	addi	s11, s11, 2
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	ld	t3, 136(sp)                     # 8-byte Folded Reload
	add	t3, t3, a1
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	ld	s8, 16(sp)                      # 8-byte Folded Reload
	ld	s9, 8(sp)                       # 8-byte Folded Reload
	li	s6, 257
	li	s10, 255
	li	a0, 32
	beq	s0, a0, .LBB0_60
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
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	slli	a0, s0, 3
	addi	a6, a0, 8
	add	a1, s9, a0
	add	a0, a0, s8
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	add	a2, a2, a6
	sd	a2, 424(sp)                     # 8-byte Folded Spill
	ld	t0, 336(sp)                     # 8-byte Folded Reload
	add	t0, t0, a6
	add	a6, a6, a5
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	s4, s1, e32, m2, ta, ma
	#NO_APP
	slli	s5, s4, 2
	slli	t2, s4, 3
	slli	t4, s4, 4
	sub	t5, t4, s5
	add	s2, t3, t4
	sd	t3, 136(sp)                     # 8-byte Folded Spill
	mv	s3, s7
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	lui	a4, 16
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa3, v31

	#NO_APP
	addi	s3, s3, 1
	addi	t3, t3, 1024
	fsw	fa3, 0(t1)
	addi	s2, s2, 1024
	beq	s3, s11, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	t1, s3, 2
	add	t1, t1, s9
	flw	fa3, 0(t1)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	bgeu	s5, s6, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s0, 0
	mv	t6, s2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s0, s0, 1
	add	t6, t6, a4
	li	a0, 32
	beq	s0, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a3, 0
	li	a1, 0
	mv	a0, t6
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s1, a0
	slli	a0, s0, 16
	slli	a2, s3, 10
	slli	a1, a1, 2
	add	a0, a0, a7
	add	a1, a1, a2
	add	a0, a0, a1
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a1, a0, s5
	add	a2, a0, t2
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a0, a0, t5
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a3, a3, s5
	add	a2, s5, a3
	add	a0, s1, t4
	mv	a1, a3
	bltu	a2, s6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 256
	bltu	s10, a3, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s4
	add	s1, s1, s5
	bltu	a3, a0, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a1, 0
	mv	a3, t3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a2, 0
	mv	a0, a3
	li	a5, 256
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a2, a2, s4
	add	a0, a0, s5
	bltu	a2, a5, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a1, a1, 1
	add	a3, a3, a4
	li	a0, 32
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	bne	a1, a0, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	mv	a1, a2
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa3, 0(a0)
	fmul.s	fa3, fa3, fa5
	fsw	fa3, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	li	s0, 256
	ld	t1, 136(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa0, 0(a2)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a0)
	addi	a2, a2, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	bne	a2, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	a6, t1, t4
	mv	s3, s7
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	addi	s3, s3, 1
	addi	t1, t1, 1024
	fsw	fa1, 0(t6)
	addi	a6, a6, 1024
	beq	s3, s11, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	a2, s3, 2
	add	t6, s8, a2
	flw	fa1, 0(t6)
	#APP
	vfmv.s.f	v31, fa1

	#NO_APP
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	bgeu	s5, s6, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s2, 31
	mv	t3, a6
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s2, s2, 1
	add	t3, t3, a4
	li	a0, 63
	beq	s2, a0, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	a3, 0
	li	s0, 0
	mv	a1, t3
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a0, s2, 16
	slli	s1, s3, 10
	slli	s0, s0, 2
	add	a0, a0, a5
	add	s0, s0, s1
	add	a0, a0, s0
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	s1, a0, s5
	add	s0, a0, t2
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	#APP
	vle32.v	v4, (s0)

	#NO_APP
	add	a0, a0, t5
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	flw	fa1, 0(a2)
	mv	s1, a1
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vv	v2, v2, v2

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
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a3, a3, s5
	add	a0, s5, a3
	add	a1, a1, t4
	mv	s0, a3
	bltu	a0, s6, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	s0, 256
	bltu	s10, a3, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s4
	add	s1, s1, s5
	bltu	a3, s0, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a1, 31
	mv	a3, t1
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	s1, 0
	mv	a0, a3
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	flw	fa1, 0(a2)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s1, s1, s4
	add	a0, a0, s5
	bltu	s1, s0, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a1, a1, 1
	add	a3, a3, a4
	li	a0, 63
	bne	a1, a0, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	ld	a2, 424(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	fmul.s	fa1, fa1, fa5
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a2, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s11, 328(sp)                    # 8-byte Folded Spill
	sd	s7, 144(sp)                     # 8-byte Folded Spill
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	ld	s5, 176(sp)                     # 8-byte Folded Reload
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	ld	a5, 344(sp)                     # 8-byte Folded Reload
	ld	s2, 168(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a0)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa4, fa1
	fsw	fa1, 0(a2)
	addi	a2, a2, 4
	addi	a1, a1, 4
	bne	a2, t0, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	a0, s0, e32, m2, ta, ma
	#NO_APP
	slli	t3, a0, 2
	slli	a1, a0, 4
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	slli	a0, a0, 3
	add	t1, a7, t3
	add	t6, a7, a0
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	sub	a1, a1, t3
	add	t0, s5, t3
	add	s7, s5, a0
	add	t2, s2, t3
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	add	s9, s2, a0
	add	s11, a7, a1
	add	ra, s5, a1
	sd	a1, 408(sp)                     # 8-byte Folded Spill
	add	s2, s2, a1
	ld	s10, 80(sp)                     # 8-byte Folded Reload
	ld	t5, 72(sp)                      # 8-byte Folded Reload
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 120(sp)                     # 8-byte Folded Reload
	ld	a6, 144(sp)                     # 8-byte Folded Reload
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	addi	a6, a6, 1
	ld	s4, 432(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 1024
	addi	s3, s3, 1024
	addi	t5, t5, 1024
	addi	s10, s10, 1024
	ld	s5, 176(sp)                     # 8-byte Folded Reload
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	li	s0, 256
	beq	a6, a0, .LBB0_45
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_44 Depth 3
	slli	s6, a6, 2
	sd	s4, 432(sp)                     # 8-byte Folded Spill
	bltu	s0, t3, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	li	s0, 0
	add	s1, a5, s6
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	a0, a0, s6
	add	a1, a3, s6
	add	s8, a4, s6
	ld	t4, 168(sp)                     # 8-byte Folded Reload
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	li	a4, 257
	ld	a3, 368(sp)                     # 8-byte Folded Reload
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, a7, s4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, t1, s4
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, t6, s4
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, s11, s4
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	flw	fa1, 0(s1)
	flw	fa0, 0(a0)
	flw	ft0, 0(a1)
	flw	ft1, 0(s8)
	add	a2, s5, s4
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0
	vfmul.vf	v8, v0, ft0
	vfadd.vf	v8, v8, ft1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa0
	vfmul.vf	v10, v2, ft0
	vfadd.vf	v10, v10, ft1

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vf	v4, v4, fa0
	vfmul.vf	v12, v4, ft0
	vfadd.vf	v12, v12, ft1

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vf	v6, v6, fa0
	vfmul.vf	v14, v6, ft0
	vfadd.vf	v14, v14, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t4, s4
	#APP
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, t0, s4
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, t2, s4
	#APP
	vse32.v	v10, (a2)

	#NO_APP
	add	a2, s7, s4
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, s9, s4
	#APP
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, ra, s4
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	add	a2, s2, s4
	#APP
	vse32.v	v14, (a2)

	#NO_APP
	add	s0, s0, t3
	add	a2, t3, s0
	add	s4, s4, a3
	bltu	a2, a4, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	a7, 256
	li	a0, 255
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	ld	a5, 344(sp)                     # 8-byte Folded Reload
	ld	t4, 376(sp)                     # 8-byte Folded Reload
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	bltu	a0, s0, .LBB0_37
	j	.LBB0_43
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	li	s0, 0
	li	a7, 256
	ld	t4, 376(sp)                     # 8-byte Folded Reload
.LBB0_43:                               #   in Loop: Header=BB0_38 Depth=2
	add	s4, a5, s6
	ld	s5, 336(sp)                     # 8-byte Folded Reload
	add	s5, s5, s6
	add	s1, a3, s6
	add	s6, s6, a4
	slli	a1, s0, 2
	add	a0, s3, a1
	add	a2, t5, a1
	add	a1, a1, s10
.LBB0_44:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	flw	fa1, 0(s4)
	flw	fa0, 0(s5)
	flw	ft0, 0(s1)
	flw	ft1, 0(s6)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0
	vfmul.vf	v2, v0, ft0
	vfadd.vf	v2, v2, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vse32.v	v2, (a1)

	#NO_APP
	add	s0, s0, t4
	add	a0, a0, t3
	add	a2, a2, t3
	add	a1, a1, t3
	bltu	s0, a7, .LBB0_44
	j	.LBB0_37
.LBB0_45:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	ld	s1, 424(sp)                     # 8-byte Folded Reload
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
	bne	a1, s1, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s8, 88(sp)                      # 8-byte Folded Reload
	ld	s3, 408(sp)                     # 8-byte Folded Reload
	add	t2, s8, s3
	ld	t4, 416(sp)                     # 8-byte Folded Reload
	add	s4, s8, t4
	add	s10, s8, t3
	ld	t0, 96(sp)                      # 8-byte Folded Reload
	add	a6, t0, s3
	add	s9, t0, t4
	add	a7, t0, t3
	ld	s2, 104(sp)                     # 8-byte Folded Reload
	add	s3, s3, s2
	add	t4, t4, s2
	add	t5, s2, t3
	ld	s1, 368(sp)                     # 8-byte Folded Reload
	add	s5, s8, s1
	add	a1, t0, s1
	add	ra, s2, s1
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 376(sp)                     # 8-byte Folded Reload
	j	.LBB0_49
.LBB0_48:                               #   in Loop: Header=BB0_49 Depth=2
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 1024
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 1024
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	addi	s8, s8, 1024
	ld	t2, 320(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1024
	ld	s4, 312(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 1024
	ld	s10, 304(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 1024
	ld	a6, 296(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 1024
	ld	s9, 288(sp)                     # 8-byte Folded Reload
	addi	s9, s9, 1024
	ld	a7, 280(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 1024
	ld	s3, 272(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	t4, 264(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t5, 256(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	s5, 248(sp)                     # 8-byte Folded Reload
	addi	s5, s5, 1024
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	ld	ra, 232(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 1024
	ld	a5, 344(sp)                     # 8-byte Folded Reload
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	ld	s11, 328(sp)                    # 8-byte Folded Reload
	beq	a0, s11, .LBB0_1
.LBB0_49:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_57 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #       Child Loop BB0_52 Depth 3
                                        #         Child Loop BB0_53 Depth 4
                                        #         Child Loop BB0_55 Depth 4
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	slli	t6, a0, 2
	add	a5, a5, t6
	sd	a5, 416(sp)                     # 8-byte Folded Spill
	ld	s6, 336(sp)                     # 8-byte Folded Reload
	add	s6, s6, t6
	add	a2, a3, t6
	add	t6, t6, a4
	li	a0, 257
	sd	t2, 320(sp)                     # 8-byte Folded Spill
	sd	s4, 312(sp)                     # 8-byte Folded Spill
	sd	s10, 304(sp)                    # 8-byte Folded Spill
	sd	a6, 296(sp)                     # 8-byte Folded Spill
	sd	s9, 288(sp)                     # 8-byte Folded Spill
	sd	a7, 280(sp)                     # 8-byte Folded Spill
	sd	s3, 272(sp)                     # 8-byte Folded Spill
	sd	t4, 264(sp)                     # 8-byte Folded Spill
	sd	t5, 256(sp)                     # 8-byte Folded Spill
	sd	s5, 248(sp)                     # 8-byte Folded Spill
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	sd	ra, 232(sp)                     # 8-byte Folded Spill
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	sd	t0, 216(sp)                     # 8-byte Folded Spill
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	bgeu	t3, a0, .LBB0_56
# %bb.50:                               #   in Loop: Header=BB0_49 Depth=2
	mv	s0, t2
	li	t2, 63
	mv	a5, a1
	mv	a4, t5
	mv	s11, a7
	mv	s1, s9
	mv	a3, a6
	mv	a1, s8
	sd	s0, 424(sp)                     # 8-byte Folded Spill
	sd	t6, 360(sp)                     # 8-byte Folded Spill
	j	.LBB0_52
.LBB0_51:                               #   in Loop: Header=BB0_52 Depth=3
	ld	t2, 408(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1
	lui	a0, 16
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 424(sp)                     # 8-byte Folded Spill
	add	s4, t5, a0
	add	s10, s10, a0
	add	a1, s7, a0
	add	a3, s8, a0
	add	s1, a6, a0
	add	s11, s9, a0
	add	t0, a7, a0
	add	s3, s5, a0
	add	t4, a5, a0
	add	a4, a4, a0
	add	s2, s2, a0
	ld	s5, 384(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a5, 392(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	ra, 400(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	li	s0, 256
	li	a0, 94
	mv	a2, t6
	ld	t6, 360(sp)                     # 8-byte Folded Reload
	beq	t2, a0, .LBB0_48
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_53 Depth 4
                                        #         Child Loop BB0_55 Depth 4
	sd	s3, 432(sp)                     # 8-byte Folded Spill
	sd	t2, 408(sp)                     # 8-byte Folded Spill
	li	t2, 0
	mv	a7, t0
	mv	s9, s11
	mv	a6, s1
	mv	s8, a3
	mv	s7, a1
	li	t0, 0
	sd	ra, 400(sp)                     # 8-byte Folded Spill
	mv	t1, ra
	sd	a5, 392(sp)                     # 8-byte Folded Spill
	sd	s5, 384(sp)                     # 8-byte Folded Spill
	mv	ra, s5
	mv	t5, s4
	mv	s4, s10
	ld	s5, 416(sp)                     # 8-byte Folded Reload
	mv	s3, t4
	mv	s10, t6
	mv	t6, a2
	ld	s11, 424(sp)                    # 8-byte Folded Reload
	ld	t4, 368(sp)                     # 8-byte Folded Reload
.LBB0_53:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_52 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a2, ra
	mv	a1, a5
	mv	s0, t1
	add	a5, s2, t2
	add	a0, a4, t2
	add	s1, s3, t2
	ld	a3, 432(sp)                     # 8-byte Folded Reload
	add	a3, a3, t2
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	add	a5, a7, t2
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	flw	fa3, 0(s5)
	flw	fa2, 0(s6)
	flw	fa1, 0(t6)
	flw	fa0, 0(s10)
	add	a0, s7, t2
	add	a3, s9, t2
	mv	t1, a4
	add	a4, s4, t2
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2
	vfmul.vf	v8, v0, fa1
	vfadd.vf	v8, v8, fa0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa3
	vfmul.vf	v2, v2, fa2
	vfmul.vf	v10, v2, fa1
	vfadd.vf	v10, v10, fa0

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa3
	vfmul.vf	v4, v4, fa2
	vfmul.vf	v12, v4, fa1
	vfadd.vf	v12, v12, fa0

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa3
	vfmul.vf	v6, v6, fa2
	vfmul.vf	v14, v6, fa1
	vfadd.vf	v14, v14, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	s1, a6, t2
	#APP
	vse32.v	v8, (a0)

	#NO_APP
	add	a0, t5, t2
	#APP
	vse32.v	v2, (a3)

	#NO_APP
	add	a3, s8, t2
	#APP
	vse32.v	v10, (a4)

	#NO_APP
	add	a4, s11, t2
	add	t0, t0, t3
	#APP
	vse32.v	v4, (s1)

	#NO_APP
	add	s1, t3, t0
	#APP
	vse32.v	v12, (a0)

	#NO_APP
	#APP
	vse32.v	v6, (a3)

	#NO_APP
	#APP
	vse32.v	v14, (a4)

	#NO_APP
	mv	a4, t1
	add	t2, t2, t4
	add	ra, ra, t4
	add	a5, a1, t4
	add	t1, s0, t4
	li	a0, 257
	bltu	s1, a0, .LBB0_53
# %bb.54:                               #   in Loop: Header=BB0_52 Depth=3
	mv	s10, s4
	ld	s5, 432(sp)                     # 8-byte Folded Reload
	mv	a5, s3
	li	a0, 256
	li	a3, 255
	ld	t1, 376(sp)                     # 8-byte Folded Reload
	bltu	a3, t0, .LBB0_51
.LBB0_55:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_52 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2
	vfmul.vf	v2, v0, fa1
	vfadd.vf	v2, v2, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	t0, t0, t1
	add	a2, a2, t3
	add	a1, a1, t3
	add	s0, s0, t3
	bltu	t0, a0, .LBB0_55
	j	.LBB0_51
.LBB0_56:                               #   in Loop: Header=BB0_49 Depth=2
	li	a6, 63
	mv	a7, s8
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_58 Depth 4
	li	a4, 0
	mv	a3, a7
	mv	a5, t0
	mv	s1, s2
	ld	a0, 416(sp)                     # 8-byte Folded Reload
.LBB0_58:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_49 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	flw	fa3, 0(a0)
	flw	fa2, 0(s6)
	flw	fa1, 0(a2)
	flw	fa0, 0(t6)
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2
	vfmul.vf	v2, v0, fa1
	vfadd.vf	v2, v2, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	#APP
	vse32.v	v2, (a3)

	#NO_APP
	add	a4, a4, t1
	add	s1, s1, t3
	add	a5, a5, t3
	add	a3, a3, t3
	bltu	a4, s0, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_57 Depth=3
	addi	a6, a6, 1
	lui	a0, 16
	add	s2, s2, a0
	add	t0, t0, a0
	add	a7, a7, a0
	li	a0, 94
	bne	a6, a0, .LBB0_57
	j	.LBB0_48
.LBB0_60:
	ld	ra, 536(sp)                     # 8-byte Folded Reload
	ld	s0, 528(sp)                     # 8-byte Folded Reload
	ld	s1, 520(sp)                     # 8-byte Folded Reload
	ld	s2, 512(sp)                     # 8-byte Folded Reload
	ld	s3, 504(sp)                     # 8-byte Folded Reload
	ld	s4, 496(sp)                     # 8-byte Folded Reload
	ld	s5, 488(sp)                     # 8-byte Folded Reload
	ld	s6, 480(sp)                     # 8-byte Folded Reload
	ld	s7, 472(sp)                     # 8-byte Folded Reload
	ld	s8, 464(sp)                     # 8-byte Folded Reload
	ld	s9, 456(sp)                     # 8-byte Folded Reload
	ld	s10, 448(sp)                    # 8-byte Folded Reload
	ld	s11, 440(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 544
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
