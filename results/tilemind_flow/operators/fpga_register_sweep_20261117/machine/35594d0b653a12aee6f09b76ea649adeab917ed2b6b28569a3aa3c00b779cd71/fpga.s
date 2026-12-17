	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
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
	addi	sp, sp, -784
	sd	ra, 776(sp)                     # 8-byte Folded Spill
	sd	s0, 768(sp)                     # 8-byte Folded Spill
	sd	s1, 760(sp)                     # 8-byte Folded Spill
	sd	s2, 752(sp)                     # 8-byte Folded Spill
	sd	s3, 744(sp)                     # 8-byte Folded Spill
	sd	s4, 736(sp)                     # 8-byte Folded Spill
	sd	s5, 728(sp)                     # 8-byte Folded Spill
	sd	s6, 720(sp)                     # 8-byte Folded Spill
	sd	s7, 712(sp)                     # 8-byte Folded Spill
	sd	s8, 704(sp)                     # 8-byte Folded Spill
	sd	s9, 696(sp)                     # 8-byte Folded Spill
	sd	s10, 688(sp)                    # 8-byte Folded Spill
	sd	s11, 680(sp)                    # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	s7, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	s10, %pcrel_hi(DY)
	lui	a6, 128
	lui	a7, 160
	lui	t0, 192
	lui	t1, 224
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(DX)
	lui	a4, 512
	lui	t4, 768
	lui	s1, 260096
	li	t6, 1
	li	s2, 17
	li	s3, 9
	li	s4, 19
	li	s5, 5
	li	s6, 21
	li	s8, 11
	li	t3, 23
	li	s11, 3
	li	ra, 25
	li	s0, 13
	li	t2, 27
	li	a1, 7
	fmv.w.x	fa3, s1
	li	s1, 29
	addi	s9, s7, %pcrel_lo(.Lpcrel_hi0)
	addi	a5, s10, %pcrel_lo(.Lpcrel_hi1)
	lui	a0, 64
	addiw	s10, a0, 64
	lui	a0, 96
	addiw	a0, a0, 64
	addiw	a6, a6, 64
	addiw	a7, a7, 64
	addiw	t0, t0, 64
	addiw	t1, t1, 64
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi3)
	addiw	a4, a4, 64
	addiw	t4, t4, 64
	slli	t6, t6, 11
	sd	t6, 672(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 7
	sd	s2, 664(sp)                     # 8-byte Folded Spill
	li	t6, 0
	li	t5, 0
	slli	s3, s3, 8
	sd	s3, 656(sp)                     # 8-byte Folded Spill
	slli	s4, s4, 7
	sd	s4, 616(sp)                     # 8-byte Folded Spill
	slli	s2, s5, 9
	slli	s5, s6, 7
	slli	s4, s8, 8
	slli	t3, t3, 7
	sd	t3, 544(sp)                     # 8-byte Folded Spill
	mv	t3, s9
	slli	s11, s11, 10
	sd	s11, 536(sp)                    # 8-byte Folded Spill
	slli	ra, ra, 7
	sd	ra, 600(sp)                     # 8-byte Folded Spill
	slli	s0, s0, 8
	sd	s0, 592(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 7
	sd	t2, 584(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 9
	sd	a1, 424(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 7
	sd	s1, 576(sp)                     # 8-byte Folded Spill
	li	a1, 15
	slli	a1, a1, 8
	sd	a1, 528(sp)                     # 8-byte Folded Spill
	li	a1, 31
	slli	a1, a1, 7
	sd	a1, 520(sp)                     # 8-byte Folded Spill
	lui	a1, 32
	addiw	a1, a1, 64
	add	s7, s9, a1
	add	s8, a5, a1
	add	a1, a1, a2
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	add	s9, s9, s10
	add	s11, a5, s10
	add	s10, s10, a2
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	mv	s10, t3
	add	s3, t3, a0
	add	a1, a5, a0
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	a0, t3, a6
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a0, a5, a6
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	add	a6, a6, a2
	sd	a6, 216(sp)                     # 8-byte Folded Spill
	add	a0, t3, a7
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	add	a0, a5, a7
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	add	a7, a7, a2
	sd	a7, 192(sp)                     # 8-byte Folded Spill
	add	a0, t3, t0
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	add	a0, a5, t0
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	add	t0, t0, a2
	sd	t0, 168(sp)                     # 8-byte Folded Spill
	add	a0, t3, t1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	sd	a5, 272(sp)                     # 8-byte Folded Spill
	add	a5, a5, t1
	sd	a5, 152(sp)                     # 8-byte Folded Spill
	add	t1, t1, a2
	sd	t1, 144(sp)                     # 8-byte Folded Spill
	lui	a0, 256
	addiw	a0, a0, 64
	add	ra, a3, a0
	add	a1, a2, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	add	a0, a0, t3
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	a0, a3, a4
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	a0, a2, a4
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	a4, a4, t3
	sd	a4, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	add	a3, a3, t4
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	sd	a2, 280(sp)                     # 8-byte Folded Spill
	add	a2, a2, t4
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	add	t4, t4, t3
	sd	t4, 72(sp)                      # 8-byte Folded Spill
	li	a0, 8
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	fsw	fa3, 292(sp)                    # 4-byte Folded Spill
	sd	s2, 648(sp)                     # 8-byte Folded Spill
	sd	s5, 552(sp)                     # 8-byte Folded Spill
	sd	s4, 432(sp)                     # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #         Child Loop BB0_14 Depth 4
                                        #         Child Loop BB0_16 Depth 4
                                        #         Child Loop BB0_18 Depth 4
                                        #         Child Loop BB0_20 Depth 4
                                        #         Child Loop BB0_22 Depth 4
                                        #         Child Loop BB0_24 Depth 4
                                        #         Child Loop BB0_26 Depth 4
                                        #     Child Loop BB0_30 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #     Child Loop BB0_34 Depth 2
                                        #       Child Loop BB0_35 Depth 3
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
                                        #     Child Loop BB0_54 Depth 2
                                        #       Child Loop BB0_55 Depth 3
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
                                        #     Child Loop BB0_74 Depth 2
                                        #       Child Loop BB0_75 Depth 3
                                        #     Child Loop BB0_78 Depth 2
                                        #       Child Loop BB0_79 Depth 3
                                        #         Child Loop BB0_80 Depth 4
                                        #     Child Loop BB0_84 Depth 2
                                        #       Child Loop BB0_85 Depth 3
                                        #         Child Loop BB0_86 Depth 4
                                        #     Child Loop BB0_90 Depth 2
                                        #       Child Loop BB0_91 Depth 3
                                        #         Child Loop BB0_92 Depth 4
                                        #     Child Loop BB0_96 Depth 2
                                        #       Child Loop BB0_97 Depth 3
                                        #         Child Loop BB0_98 Depth 4
	sd	t6, 64(sp)                      # 8-byte Folded Spill
	sd	ra, 0(sp)                       # 8-byte Folded Spill
	mv	s2, t5
	slli	s0, t5, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi4)
	add	s0, s0, s1
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s6, %pcrel_lo(.Lpcrel_hi5)(a1)
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_2
	j	.LBB0_102
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 4(s0)
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 128(s0)
	call	__extendsfdf2
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_3
	j	.LBB0_103
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 1
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 8(s0)
	slli	a1, a1, 2
	add	a1, a1, s1
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_4
	j	.LBB0_104
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 2
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 12(s0)
	slli	a1, a1, 2
	add	a1, a1, s1
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_5
	j	.LBB0_105
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 3
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 16(s0)
	slli	a1, a1, 2
	add	a1, a1, s1
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_6
	j	.LBB0_106
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 4
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 20(s0)
	slli	a1, a1, 2
	add	a1, a1, s1
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_7
	j	.LBB0_107
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 5
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 24(s0)
	slli	a1, a1, 2
	add	a1, a1, s1
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_8
	j	.LBB0_108
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 6
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 28(s0)
	slli	a1, a1, 2
	add	a1, a1, s1
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s6
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_9
	j	.LBB0_109
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	sd	s2, 320(sp)                     # 8-byte Folded Spill
	addi	a0, s2, 7
	flw	fa3, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	slli	a0, a0, 2
	add	a0, a0, s1
	fsw	fa5, 128(a0)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 3
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	ld	s2, 152(sp)                     # 8-byte Folded Reload
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	ld	a7, 176(sp)                     # 8-byte Folded Reload
	ld	t0, 184(sp)                     # 8-byte Folded Reload
	ld	a3, 200(sp)                     # 8-byte Folded Reload
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	ld	a5, 224(sp)                     # 8-byte Folded Reload
	ld	t1, 232(sp)                     # 8-byte Folded Reload
	ld	s4, 248(sp)                     # 8-byte Folded Reload
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	mv	s5, s3
	sd	s11, 24(sp)                     # 8-byte Folded Spill
	mv	s0, s11
	sd	s9, 32(sp)                      # 8-byte Folded Spill
	mv	s6, s9
	sd	s8, 40(sp)                      # 8-byte Folded Spill
	mv	s9, s8
	sd	s7, 48(sp)                      # 8-byte Folded Spill
	mv	t2, s7
	sd	s10, 56(sp)                     # 8-byte Folded Spill
	mv	s3, s10
	ld	a6, 272(sp)                     # 8-byte Folded Reload
	sd	s1, 440(sp)                     # 8-byte Folded Spill
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #         Child Loop BB0_14 Depth 4
                                        #         Child Loop BB0_16 Depth 4
                                        #         Child Loop BB0_18 Depth 4
                                        #         Child Loop BB0_20 Depth 4
                                        #         Child Loop BB0_22 Depth 4
                                        #         Child Loop BB0_24 Depth 4
                                        #         Child Loop BB0_26 Depth 4
	sd	a1, 640(sp)                     # 8-byte Folded Spill
	sd	s2, 632(sp)                     # 8-byte Folded Spill
	sd	a2, 624(sp)                     # 8-byte Folded Spill
	mv	s11, a2
	sd	a7, 608(sp)                     # 8-byte Folded Spill
	sd	t0, 568(sp)                     # 8-byte Folded Spill
	sd	a3, 560(sp)                     # 8-byte Folded Spill
	mv	a1, a3
	sd	a4, 512(sp)                     # 8-byte Folded Spill
	mv	a0, a4
	sd	a5, 504(sp)                     # 8-byte Folded Spill
	mv	a2, a5
	sd	t1, 496(sp)                     # 8-byte Folded Spill
	sd	s4, 488(sp)                     # 8-byte Folded Spill
	sd	s5, 480(sp)                     # 8-byte Folded Spill
	sd	s0, 472(sp)                     # 8-byte Folded Spill
	mv	s7, s0
	sd	s6, 464(sp)                     # 8-byte Folded Spill
	sd	s9, 456(sp)                     # 8-byte Folded Spill
	mv	s8, t2
	mv	t3, s3
	mv	ra, a6
	ld	t4, 320(sp)                     # 8-byte Folded Reload
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
                                        #         Child Loop BB0_14 Depth 4
                                        #         Child Loop BB0_16 Depth 4
                                        #         Child Loop BB0_18 Depth 4
                                        #         Child Loop BB0_20 Depth 4
                                        #         Child Loop BB0_22 Depth 4
                                        #         Child Loop BB0_24 Depth 4
                                        #         Child Loop BB0_26 Depth 4
	slli	t5, t4, 2
	add	t5, t5, s1
	li	t6, 32
	mv	s10, t3
	mv	a4, ra
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 256(t5)
	addi	a3, a4, 64
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s10)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, s10, 64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	a4, a4, 128
	addi	t6, t6, -1
	addi	s10, s10, 128
	bnez	t6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, s9
	mv	s0, s8
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a5, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, s0, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	a4, a4, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, s7
	mv	s1, s6
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a5, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, s1, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	a4, a4, -1
	addi	s1, s1, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, s4
	mv	s1, s5
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a5, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, s1, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	a4, a4, -1
	addi	s1, s1, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, a2
	mv	a3, t1
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -64
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a3, -64
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, a1
	mv	a3, a0
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -64
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a3, -64
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_22
# %bb.23:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, a7
	mv	a3, t0
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -64
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a3, -64
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, s2
	mv	a3, s11
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -64
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a3, -64
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=3
	addi	t4, t4, 1
	lui	a3, 1
	add	ra, ra, a3
	add	t3, t3, a3
	add	s8, s8, a3
	add	s9, s9, a3
	add	s6, s6, a3
	add	s7, s7, a3
	add	s5, s5, a3
	add	s4, s4, a3
	add	t1, t1, a3
	add	a2, a2, a3
	add	a0, a0, a3
	add	a1, a1, a3
	add	t0, t0, a3
	add	a7, a7, a3
	add	s11, s11, a3
	add	s2, s2, a3
	ld	a3, 408(sp)                     # 8-byte Folded Reload
	ld	s1, 440(sp)                     # 8-byte Folded Reload
	bne	t4, a3, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	a6, a6, a0
	add	s3, s3, a0
	add	t2, t2, a0
	ld	s9, 456(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s6, 464(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s0, 472(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s5, 480(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s4, 488(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	t1, 496(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	a5, 504(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 512(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 560(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	t0, 568(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 608(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a2, 624(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s2, 632(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	li	a0, 4
	bne	a1, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	sd	zero, 384(sp)                   # 8-byte Folded Spill
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, zero
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	add	a0, a0, s1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a1, 0
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	sd	a1, 312(sp)                     # 8-byte Folded Spill
	ld	s1, 384(sp)                     # 8-byte Folded Reload
	addi	a0, s1, 1
	addi	a1, s1, 2
	addi	a2, s1, 3
	addi	a3, s1, 4
	addi	a4, s1, 5
	addi	a5, s1, 6
	addi	s1, s1, 7
	slli	a0, a0, 17
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 17
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 17
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	slli	a3, a3, 17
	sd	a3, 352(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 17
	sd	a4, 344(sp)                     # 8-byte Folded Spill
	slli	a5, a5, 17
	sd	a5, 336(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 17
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	ld	s3, 384(sp)                     # 8-byte Folded Reload
	slli	s3, s3, 17
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(DY)
	ld	s1, 400(sp)                     # 8-byte Folded Reload
	slli	s1, s1, 12
	lui	a3, 1
	addiw	a7, a3, -1984
	addiw	a6, a3, -1856
	addiw	s7, a3, -1728
	addiw	t5, a3, -1600
	addiw	ra, a3, -1472
	addiw	a1, a3, -1344
	sd	a1, 480(sp)                     # 8-byte Folded Spill
	addiw	a1, a3, -1216
	sd	a1, 512(sp)                     # 8-byte Folded Spill
	addiw	a1, a3, -1088
	sd	a1, 472(sp)                     # 8-byte Folded Spill
	addiw	t4, a3, -960
	addiw	s9, a3, -832
	addiw	s11, a3, -704
	addiw	s2, a3, -576
	addiw	a1, a3, -448
	sd	a1, 560(sp)                     # 8-byte Folded Spill
	addiw	t6, a3, -320
	addiw	a1, a3, -192
	sd	a1, 488(sp)                     # 8-byte Folded Spill
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi6)
	flw	fa4, 384(a0)
	add	s3, s3, a2
	ld	s4, 376(sp)                     # 8-byte Folded Reload
	add	s4, s4, a2
	ld	s5, 368(sp)                     # 8-byte Folded Reload
	add	s5, s5, a2
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	ld	a4, 352(sp)                     # 8-byte Folded Reload
	add	a4, a4, a2
	ld	a5, 344(sp)                     # 8-byte Folded Reload
	add	a5, a5, a2
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 328(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	add	s3, s3, s1
	add	s4, s4, s1
	add	s0, s5, s1
	add	a3, a3, s1
	add	a4, a4, s1
	add	a5, a5, s1
	add	a2, a0, s1
	add	s1, s1, a1
	addi	a0, s3, 64
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	ra, 568(sp)                     # 8-byte Folded Spill
	add	a0, s3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 480(sp)                     # 8-byte Folded Reload
	add	a0, s3, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s8, 432(sp)                     # 8-byte Folded Reload
	add	a0, s3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t1, 512(sp)                     # 8-byte Folded Reload
	add	a0, s3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 472(sp)                     # 8-byte Folded Reload
	add	a0, s3, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 536(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s10, 424(sp)                    # 8-byte Folded Reload
	add	a0, s3, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 560(sp)                     # 8-byte Folded Reload
	add	a0, s3, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 488(sp)                     # 8-byte Folded Reload
	add	a0, s3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 520(sp)                     # 8-byte Folded Reload
	add	a1, a1, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	lui	a0, 1
	addiw	a0, a0, -64
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	add	s3, s3, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	sd	a6, 632(sp)                     # 8-byte Folded Spill
	sd	a7, 640(sp)                     # 8-byte Folded Spill
	addi	a0, s4, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s4, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a1, s7
	add	a0, s4, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 552(sp)                     # 8-byte Folded Reload
	add	a0, s4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a6, s6
	add	a0, s4, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a7, t1
	add	a0, s4, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	t1, t3
	add	a0, s4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 536(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	ra, t4
	add	a0, s4, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 600(sp)                     # 8-byte Folded Reload
	add	a0, s4, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	t3, s9
	sd	s9, 416(sp)                     # 8-byte Folded Spill
	add	a0, s4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	s11, 496(sp)                    # 8-byte Folded Spill
	add	a0, s4, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 584(sp)                     # 8-byte Folded Reload
	add	a0, s4, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	t4, s2
	sd	s2, 464(sp)                     # 8-byte Folded Spill
	add	a0, s4, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 576(sp)                     # 8-byte Folded Reload
	add	a0, s4, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, t6
	mv	s5, t6
	sd	t6, 456(sp)                     # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s10, 528(sp)                    # 8-byte Folded Reload
	add	a0, s4, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s9, 520(sp)                     # 8-byte Folded Reload
	add	a0, s4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	sd	t5, 624(sp)                     # 8-byte Folded Spill
	sd	a1, 608(sp)                     # 8-byte Folded Spill
	addi	a0, s0, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t6, 568(sp)                     # 8-byte Folded Reload
	add	a0, s0, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s8
	mv	s2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 544(sp)                     # 8-byte Folded Reload
	add	a0, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 536(sp)                     # 8-byte Folded Reload
	add	a0, s0, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s4, s3
	add	a0, s0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 592(sp)                     # 8-byte Folded Reload
	add	a0, s0, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	add	a0, s0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 560(sp)                     # 8-byte Folded Reload
	add	a0, s0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 488(sp)                     # 8-byte Folded Reload
	add	a0, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s9
	mv	t4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s9, 448(sp)                     # 8-byte Folded Reload
	add	s0, s0, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s10, 664(sp)                    # 8-byte Folded Reload
	ld	t1, 656(sp)                     # 8-byte Folded Reload
	ld	a7, 616(sp)                     # 8-byte Folded Reload
	ld	a6, 648(sp)                     # 8-byte Folded Reload
	addi	a0, a3, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s0, 640(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	a0, a3, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 632(sp)                     # 8-byte Folded Reload
	add	a0, a3, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 624(sp)                     # 8-byte Folded Reload
	add	a0, a3, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s8, 552(sp)                     # 8-byte Folded Reload
	add	a0, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t6, 512(sp)                     # 8-byte Folded Reload
	add	a0, a3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s2, 472(sp)                     # 8-byte Folded Reload
	add	a0, a3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	ra, 504(sp)                     # 8-byte Folded Spill
	add	a0, a3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s11, 416(sp)                    # 8-byte Folded Reload
	add	a0, a3, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 496(sp)                     # 8-byte Folded Reload
	add	a0, a3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s0, 456(sp)                     # 8-byte Folded Reload
	add	a0, a3, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a3, a3, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a0, a4, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 672(sp)                     # 8-byte Folded Reload
	add	a0, a4, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	t5, s6
	add	a0, a4, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 608(sp)                     # 8-byte Folded Reload
	add	a0, a4, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 568(sp)                     # 8-byte Folded Reload
	add	a0, a4, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 480(sp)                     # 8-byte Folded Reload
	add	a0, a4, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 544(sp)                     # 8-byte Folded Reload
	add	a0, a4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 536(sp)                     # 8-byte Folded Reload
	add	a0, a4, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 592(sp)                     # 8-byte Folded Reload
	add	a0, a4, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 464(sp)                     # 8-byte Folded Reload
	add	a0, a4, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, a1
	mv	t6, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a3, 576(sp)                     # 8-byte Folded Reload
	add	a0, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s8, 528(sp)                     # 8-byte Folded Reload
	add	a0, a4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 520(sp)                     # 8-byte Folded Reload
	add	a0, a4, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a4, a4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a0, a5, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a7
	mv	t5, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s2, 552(sp)                     # 8-byte Folded Reload
	add	a0, a5, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	t1, s6
	add	a0, a5, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 432(sp)                     # 8-byte Folded Reload
	add	a0, a5, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 512(sp)                     # 8-byte Folded Reload
	add	a0, a5, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a4, t3
	add	a0, a5, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 472(sp)                     # 8-byte Folded Reload
	add	a0, a5, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s4
	mv	ra, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 600(sp)                     # 8-byte Folded Reload
	add	a0, a5, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s0, s11
	add	a0, a5, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s7
	mv	s11, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 496(sp)                     # 8-byte Folded Reload
	add	a0, a5, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s10, 584(sp)                    # 8-byte Folded Reload
	add	a0, a5, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t6
	mv	t3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 560(sp)                     # 8-byte Folded Reload
	add	a0, a5, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a3
	mv	t0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 488(sp)                     # 8-byte Folded Reload
	add	a0, a5, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a1
	mv	s8, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a5, a5, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a0, a2, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 640(sp)                     # 8-byte Folded Reload
	add	a0, a2, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 632(sp)                     # 8-byte Folded Reload
	add	a0, a2, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a0, a2, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 624(sp)                     # 8-byte Folded Reload
	add	a0, a2, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t6, 568(sp)                     # 8-byte Folded Reload
	add	a0, a2, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s2, t1
	add	a0, a2, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a4
	mv	t1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a4, t4
	add	a0, a2, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a5, 504(sp)                     # 8-byte Folded Reload
	add	a0, a2, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a3, s7
	add	a0, a2, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 464(sp)                     # 8-byte Folded Reload
	add	a0, a2, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	ra, 456(sp)                     # 8-byte Folded Reload
	add	a0, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 528(sp)                     # 8-byte Folded Reload
	add	a0, a2, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a2, a2, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a0, s1, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 536(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a1, s1, s9
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	a0, a0, 1
	ld	a1, 392(sp)                     # 8-byte Folded Reload
	fsw	fa4, 384(a1)
	ld	a1, 408(sp)                     # 8-byte Folded Reload
	beq	a0, a1, .LBB0_32
	j	.LBB0_31
.LBB0_32:                               #   in Loop: Header=BB0_30 Depth=2
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	a1, a0, .LBB0_33
	j	.LBB0_30
.LBB0_33:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	t0, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 152(sp)                     # 8-byte Folded Reload
	ld	s5, 168(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s10, 192(sp)                    # 8-byte Folded Reload
	ld	s11, 200(sp)                    # 8-byte Folded Reload
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	ld	s3, 224(sp)                     # 8-byte Folded Reload
	ld	s4, 240(sp)                     # 8-byte Folded Reload
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	a6, 256(sp)                     # 8-byte Folded Reload
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	ld	t5, 272(sp)                     # 8-byte Folded Reload
	ld	t6, 280(sp)                     # 8-byte Folded Reload
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_35 Depth 3
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
	mv	s1, t0
	mv	s2, t2
	mv	s6, s5
	sd	s8, 400(sp)                     # 8-byte Folded Spill
	sd	s10, 392(sp)                    # 8-byte Folded Spill
	sd	s11, 384(sp)                    # 8-byte Folded Spill
	sd	a3, 376(sp)                     # 8-byte Folded Spill
	sd	s3, 368(sp)                     # 8-byte Folded Spill
	sd	s4, 360(sp)                     # 8-byte Folded Spill
	sd	ra, 352(sp)                     # 8-byte Folded Spill
	sd	a6, 344(sp)                     # 8-byte Folded Spill
	sd	s9, 336(sp)                     # 8-byte Folded Spill
	sd	s7, 328(sp)                     # 8-byte Folded Spill
	sd	a1, 312(sp)                     # 8-byte Folded Spill
	sd	t5, 304(sp)                     # 8-byte Folded Spill
	sd	t6, 296(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	t3, a0, 2
	ld	a2, 440(sp)                     # 8-byte Folded Reload
	add	t3, t3, a2
	flw	fa4, 512(t3)
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	t4, 32
	mv	a2, t5
	mv	t1, t6
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	a4, t1, 64
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a2, 64
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	t1, t1, 128
	addi	t4, t4, -1
	addi	a2, a2, 128
	bnez	t4, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_35 Depth=3
	li	a2, 32
	mv	s0, s7
	mv	a4, a1
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, s0, -64
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a4, -64
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	addi	a4, a4, 128
	addi	s0, s0, 128
	bnez	a2, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_35 Depth=3
	li	a2, 32
	mv	a4, a6
	mv	a5, s9
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a4, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	bnez	a2, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_35 Depth=3
	li	a2, 32
	mv	a4, s4
	mv	a5, ra
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a4, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	bnez	a2, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_35 Depth=3
	li	a2, 32
	mv	a4, a3
	mv	a5, s3
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a4, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	bnez	a2, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_35 Depth=3
	li	a2, 32
	mv	a4, s10
	mv	a5, s11
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a4, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	bnez	a2, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_35 Depth=3
	li	a2, 32
	mv	a4, s6
	mv	a5, s8
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a4, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	bnez	a2, .LBB0_48
# %bb.49:                               #   in Loop: Header=BB0_35 Depth=3
	li	a2, 32
	mv	a4, s1
	mv	a5, s2
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a4, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a5, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	bnez	a2, .LBB0_50
# %bb.51:                               #   in Loop: Header=BB0_35 Depth=3
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	a0, a0, 1
	lui	a2, 1
	add	t6, t6, a2
	add	t5, t5, a2
	add	a1, a1, a2
	add	s7, s7, a2
	add	s9, s9, a2
	add	a6, a6, a2
	add	ra, ra, a2
	add	s4, s4, a2
	add	s3, s3, a2
	add	a3, a3, a2
	add	s11, s11, a2
	add	s10, s10, a2
	add	s8, s8, a2
	add	s6, s6, a2
	add	s2, s2, a2
	fsw	fa4, 512(t3)
	add	s1, s1, a2
	ld	a2, 408(sp)                     # 8-byte Folded Reload
	bne	a0, a2, .LBB0_35
# %bb.52:                               #   in Loop: Header=BB0_34 Depth=2
	addiw	a7, a7, 1
	lui	a0, 256
	ld	t6, 296(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 304(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	s7, 328(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s9, 336(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	a6, 344(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	ra, 352(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s4, 360(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s3, 368(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s11, 384(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s10, 392(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s8, 400(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	add	s5, s5, a0
	add	t2, t2, a0
	add	t0, t0, a0
	li	a0, 4
	bne	a7, a0, .LBB0_34
# %bb.53:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 640
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	t0, 160(sp)                     # 8-byte Folded Reload
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	ld	s5, 184(sp)                     # 8-byte Folded Reload
	ld	t6, 168(sp)                     # 8-byte Folded Reload
	ld	a6, 208(sp)                     # 8-byte Folded Reload
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	ld	s2, 232(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	s4, 16(sp)                      # 8-byte Folded Reload
	ld	ra, 240(sp)                     # 8-byte Folded Reload
	ld	s6, 32(sp)                      # 8-byte Folded Reload
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	ld	a4, 280(sp)                     # 8-byte Folded Reload
	ld	a5, 56(sp)                      # 8-byte Folded Reload
	lui	s7, 1
	ld	s9, 408(sp)                     # 8-byte Folded Reload
.LBB0_54:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_55 Depth 3
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
	mv	t1, t0
	mv	t4, t2
	mv	t5, s5
	sd	t6, 400(sp)                     # 8-byte Folded Spill
	sd	a6, 392(sp)                     # 8-byte Folded Spill
	sd	a1, 384(sp)                     # 8-byte Folded Spill
	sd	s2, 376(sp)                     # 8-byte Folded Spill
	sd	s3, 368(sp)                     # 8-byte Folded Spill
	sd	s4, 360(sp)                     # 8-byte Folded Spill
	sd	ra, 352(sp)                     # 8-byte Folded Spill
	sd	s6, 344(sp)                     # 8-byte Folded Spill
	sd	s8, 336(sp)                     # 8-byte Folded Spill
	sd	s10, 328(sp)                    # 8-byte Folded Spill
	sd	s11, 312(sp)                    # 8-byte Folded Spill
	sd	a4, 304(sp)                     # 8-byte Folded Spill
	sd	a5, 296(sp)                     # 8-byte Folded Spill
	ld	s1, 320(sp)                     # 8-byte Folded Reload
.LBB0_55:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	t3, s1, 2
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	flw	fa4, 640(t3)
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a3, 32
	mv	a2, a4
	mv	a0, a5
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	s0, a0, 64
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, 128
	addi	a3, a3, -1
	addi	a2, a2, 128
	bnez	a3, .LBB0_56
# %bb.57:                               #   in Loop: Header=BB0_55 Depth=3
	li	a0, 32
	mv	a2, s10
	mv	a3, s11
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_55 Depth=3
	li	a0, 32
	mv	a2, s6
	mv	a3, s8
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_55 Depth=3
	li	a0, 32
	mv	a2, s4
	mv	a3, ra
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_55 Depth=3
	li	a0, 32
	mv	a2, s2
	mv	a3, s3
.LBB0_64:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_64
# %bb.65:                               #   in Loop: Header=BB0_55 Depth=3
	li	a0, 32
	mv	a2, a6
	mv	a3, a1
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_55 Depth=3
	li	a0, 32
	mv	a2, t5
	mv	a3, t6
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_68
# %bb.69:                               #   in Loop: Header=BB0_55 Depth=3
	li	a0, 32
	mv	a2, t1
	mv	a3, t4
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a3, -64
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_55 Depth=3
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	s1, s1, 1
	add	a5, a5, s7
	add	a4, a4, s7
	add	s11, s11, s7
	add	s10, s10, s7
	add	s8, s8, s7
	add	s6, s6, s7
	add	ra, ra, s7
	add	s4, s4, s7
	add	s3, s3, s7
	add	s2, s2, s7
	add	a1, a1, s7
	add	a6, a6, s7
	add	t6, t6, s7
	add	t5, t5, s7
	add	t4, t4, s7
	fsw	fa4, 640(t3)
	add	t1, t1, s7
	bne	s1, s9, .LBB0_55
# %bb.72:                               #   in Loop: Header=BB0_54 Depth=2
	addiw	a7, a7, 1
	lui	a0, 256
	ld	a5, 296(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 304(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s11, 312(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s10, 328(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s8, 336(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s6, 344(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	ra, 352(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s4, 360(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s3, 368(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s2, 376(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a6, 392(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	t6, 400(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	add	s5, s5, a0
	add	t2, t2, a0
	add	t0, t0, a0
	li	a0, 4
	bne	a7, a0, .LBB0_54
# %bb.73:                               #   in Loop: Header=BB0_1 Depth=1
	sd	zero, 384(sp)                   # 8-byte Folded Spill
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 768
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a1, 0
.LBB0_74:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_75 Depth 3
	sd	a1, 312(sp)                     # 8-byte Folded Spill
	ld	s1, 384(sp)                     # 8-byte Folded Reload
	addi	a0, s1, 1
	addi	a1, s1, 2
	addi	a2, s1, 3
	addi	a3, s1, 4
	addi	a6, s1, 5
	addi	a5, s1, 6
	addi	s1, s1, 7
	slli	a0, a0, 17
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 17
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 17
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	slli	a3, a3, 17
	sd	a3, 352(sp)                     # 8-byte Folded Spill
	slli	a4, a6, 17
	sd	a4, 344(sp)                     # 8-byte Folded Spill
	slli	a5, a5, 17
	sd	a5, 336(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 17
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	ld	a1, 320(sp)                     # 8-byte Folded Reload
.LBB0_75:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a0, a1, 2
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 17
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(DXnorm)
	ld	ra, 400(sp)                     # 8-byte Folded Reload
	slli	a6, ra, 12
	ld	a3, 440(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	addi	s3, a2, %pcrel_lo(.Lpcrel_hi7)
	flw	fa5, 768(a0)
	add	s1, s3, a1
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	add	a1, a1, s3
	ld	s0, 368(sp)                     # 8-byte Folded Reload
	add	s0, s0, s3
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	add	a3, a3, s3
	ld	a4, 352(sp)                     # 8-byte Folded Reload
	add	a4, a4, s3
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	add	a2, a2, s3
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	ld	a5, 328(sp)                     # 8-byte Folded Reload
	add	s3, s3, a5
	add	s1, s1, a6
	add	a1, a1, a6
	add	s0, s0, a6
	add	a5, a3, a6
	add	a3, a4, a6
	add	a2, a2, a6
	add	ra, a0, a6
	add	s3, s3, a6
	ld	a7, 616(sp)                     # 8-byte Folded Reload
	addi	a0, s1, 64
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s1, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 640(sp)                     # 8-byte Folded Reload
	add	a6, s1, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	t3, 664(sp)                     # 8-byte Folded Reload
	add	a6, s1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	t2, 632(sp)                     # 8-byte Folded Reload
	add	a6, s1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	t1, 656(sp)                     # 8-byte Folded Reload
	add	a6, s1, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	t0, 608(sp)                     # 8-byte Folded Reload
	add	a6, s1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	a0, s1, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 624(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s11, 648(sp)                    # 8-byte Folded Reload
	add	a6, s1, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s10, 568(sp)                    # 8-byte Folded Reload
	add	a6, s1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s9, 552(sp)                     # 8-byte Folded Reload
	add	a6, s1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s8, 480(sp)                     # 8-byte Folded Reload
	add	a6, s1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s7, 432(sp)                     # 8-byte Folded Reload
	add	a6, s1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s6, 512(sp)                     # 8-byte Folded Reload
	add	a6, s1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s5, 544(sp)                     # 8-byte Folded Reload
	add	a6, s1, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s4, 472(sp)                     # 8-byte Folded Reload
	add	a6, s1, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a4, 536(sp)                     # 8-byte Folded Reload
	add	a6, s1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 504(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	t6, 600(sp)                     # 8-byte Folded Reload
	add	a6, s1, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	t5, 416(sp)                     # 8-byte Folded Reload
	add	a6, s1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s2, 592(sp)                     # 8-byte Folded Reload
	add	a6, s1, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 496(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 584(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 464(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 424(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 560(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 576(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 456(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 528(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 488(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 520(sp)                     # 8-byte Folded Reload
	add	a6, a6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 448(sp)                     # 8-byte Folded Reload
	add	s1, s1, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a0, a1, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s1, 624(sp)                     # 8-byte Folded Reload
	add	a0, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a1, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s2, 584(sp)                     # 8-byte Folded Reload
	add	a0, a1, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t6, 464(sp)                     # 8-byte Folded Reload
	add	a0, a1, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 424(sp)                     # 8-byte Folded Reload
	add	a0, a1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 560(sp)                     # 8-byte Folded Reload
	add	a0, a1, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 576(sp)                     # 8-byte Folded Reload
	add	a0, a1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 456(sp)                     # 8-byte Folded Reload
	add	a0, a1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t1, 528(sp)                     # 8-byte Folded Reload
	add	a0, a1, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 488(sp)                     # 8-byte Folded Reload
	add	a0, a1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 520(sp)                     # 8-byte Folded Reload
	add	a0, a1, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a1, a1, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a0, s0, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s10
	mv	s11, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s9
	mv	s10, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s8
	mv	s9, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 504(sp)                     # 8-byte Folded Reload
	add	a0, s0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s1, 600(sp)                     # 8-byte Folded Reload
	add	a0, s0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 416(sp)                     # 8-byte Folded Reload
	add	a0, s0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a4, 592(sp)                     # 8-byte Folded Reload
	add	a0, s0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 496(sp)                     # 8-byte Folded Reload
	add	a0, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t6
	mv	s6, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t3
	mv	t4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t2
	mv	s2, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t1
	mv	t6, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t0
	mv	t5, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	s0, s0, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s8, 672(sp)                     # 8-byte Folded Reload
	addi	a0, a5, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a5, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 640(sp)                     # 8-byte Folded Reload
	add	a0, a5, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t1, 664(sp)                     # 8-byte Folded Reload
	add	a0, a5, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a5, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 656(sp)                     # 8-byte Folded Reload
	add	a0, a5, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 608(sp)                     # 8-byte Folded Reload
	add	a0, a5, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 616(sp)                     # 8-byte Folded Reload
	add	a0, a5, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s0, 512(sp)                     # 8-byte Folded Reload
	add	a0, a5, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s11, 544(sp)                    # 8-byte Folded Reload
	add	a0, a5, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s10, 472(sp)                    # 8-byte Folded Reload
	add	a0, a5, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s9, 536(sp)                     # 8-byte Folded Reload
	add	a0, a5, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s4, s5
	add	a0, a5, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 584(sp)                     # 8-byte Folded Reload
	add	a0, a5, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 424(sp)                     # 8-byte Folded Reload
	add	a0, a5, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a4, 560(sp)                     # 8-byte Folded Reload
	add	a0, a5, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s1, 520(sp)                     # 8-byte Folded Reload
	add	a0, a5, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 448(sp)                     # 8-byte Folded Reload
	add	a5, a5, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a0, a3, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 624(sp)                     # 8-byte Folded Reload
	add	a0, a3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t1, 648(sp)                     # 8-byte Folded Reload
	add	a0, a3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a3, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 552(sp)                     # 8-byte Folded Reload
	add	a0, a3, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 480(sp)                     # 8-byte Folded Reload
	add	a0, a3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s8, 432(sp)                     # 8-byte Folded Reload
	add	a0, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s10
	mv	s11, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s9
	mv	s10, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a5, 504(sp)                     # 8-byte Folded Reload
	add	a0, a3, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s9, 416(sp)                     # 8-byte Folded Reload
	add	a0, a3, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a3, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s5
	mv	s4, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, a4
	mv	s5, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t4
	mv	a4, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t5
	mv	t4, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s1
	mv	t5, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a3, a3, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a0, a2, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a3, 608(sp)                     # 8-byte Folded Reload
	add	a0, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a7
	mv	t2, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a6
	mv	t1, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 512(sp)                     # 8-byte Folded Reload
	add	a0, a2, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 544(sp)                     # 8-byte Folded Reload
	add	a0, a2, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s1, 600(sp)                     # 8-byte Folded Reload
	add	a0, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a1, s9
	add	a0, a2, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s9, 496(sp)                     # 8-byte Folded Reload
	add	a0, a2, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, t5
	mv	t0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 448(sp)                     # 8-byte Folded Reload
	add	a2, a2, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a0, ra, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, ra, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 672(sp)                     # 8-byte Folded Reload
	add	a0, ra, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a2, 640(sp)                     # 8-byte Folded Reload
	add	a0, ra, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a4, 656(sp)                     # 8-byte Folded Reload
	add	a4, a4, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a0, ra, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a3, 616(sp)                     # 8-byte Folded Reload
	add	a0, ra, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a4, ra, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a0, s3, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s3, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	ra, s3, t3
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a1, a1, 1
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	fsw	fa5, 768(a0)
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_76
	j	.LBB0_75
.LBB0_76:                               #   in Loop: Header=BB0_74 Depth=2
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	a1, a0, .LBB0_77
	j	.LBB0_74
.LBB0_77:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	s6, 8(sp)                       # 8-byte Folded Reload
	mv	a6, s6
	ld	a7, 280(sp)                     # 8-byte Folded Reload
	ld	s10, 56(sp)                     # 8-byte Folded Reload
	mv	t0, s10
	ld	t5, 320(sp)                     # 8-byte Folded Reload
	mv	t1, t5
	lui	t4, 32
	ld	s8, 40(sp)                      # 8-byte Folded Reload
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	ld	ra, 0(sp)                       # 8-byte Folded Reload
	li	s3, 8
	lui	s7, 1
	lui	a3, 290816
.LBB0_78:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_79 Depth 3
                                        #         Child Loop BB0_80 Depth 4
	li	t2, 0
	slli	a5, t1, 2
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	mv	t3, a6
	mv	s9, a7
	mv	a4, t0
.LBB0_79:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_78 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_80 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, s9
	mv	a2, a4
.LBB0_80:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_78 Depth=2
                                        #       Parent Loop BB0_79 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(a5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 768(a5)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 640(a5)
	fmv.w.x	fa5, a3
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	flw	fa4, 128(a5)
	addi	s1, a2, 64
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa4, 768(a5)
	addi	s1, a1, 64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 640(a5)
	addi	s1, a0, 64
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a2, a2, 128
	addi	a1, a1, 128
	addi	s0, s0, -1
	addi	a0, a0, 128
	bnez	s0, .LBB0_80
# %bb.81:                               #   in Loop: Header=BB0_79 Depth=3
	addi	t2, t2, 1
	add	a4, a4, t4
	add	s9, s9, t4
	add	t3, t3, t4
	bne	t2, s3, .LBB0_79
# %bb.82:                               #   in Loop: Header=BB0_78 Depth=2
	addi	t1, t1, 1
	add	t0, t0, s7
	add	a7, a7, s7
	add	a6, a6, s7
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_78
# %bb.83:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 120(sp)                     # 8-byte Folded Reload
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	mv	t0, ra
	mv	t1, t5
	ld	s7, 48(sp)                      # 8-byte Folded Reload
	ld	s9, 32(sp)                      # 8-byte Folded Reload
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	ld	a1, 440(sp)                     # 8-byte Folded Reload
.LBB0_84:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_85 Depth 3
                                        #         Child Loop BB0_86 Depth 4
	slli	a4, t1, 2
	add	a4, a4, a1
	li	t2, 8
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_85:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_84 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_86 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_86:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_84 Depth=2
                                        #       Parent Loop BB0_85 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -64
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa4, 768(a4)
	addi	s1, a1, -64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 640(a4)
	addi	s1, a2, -64
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	flw	fa4, 128(a4)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	flw	fa4, 768(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 640(a4)
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	addi	s0, s0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	addi	a0, a0, 128
	bnez	s0, .LBB0_86
# %bb.87:                               #   in Loop: Header=BB0_85 Depth=3
	addi	t2, t2, 1
	add	a5, a5, t4
	add	a3, a3, t4
	add	t3, t3, t4
	li	a0, 16
	bne	t2, a0, .LBB0_85
# %bb.88:                               #   in Loop: Header=BB0_84 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_84
# %bb.89:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 96(sp)                      # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	ld	t0, 112(sp)                     # 8-byte Folded Reload
	mv	t1, t5
	ld	t6, 64(sp)                      # 8-byte Folded Reload
.LBB0_90:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_91 Depth 3
                                        #         Child Loop BB0_92 Depth 4
	slli	a4, t1, 2
	add	a4, a4, a1
	li	t2, 16
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_91:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_90 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_92 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_92:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_90 Depth=2
                                        #       Parent Loop BB0_91 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -64
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa4, 768(a4)
	addi	s1, a1, -64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 640(a4)
	addi	s1, a2, -64
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	flw	fa4, 128(a4)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	flw	fa4, 768(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 640(a4)
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	addi	s0, s0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	addi	a0, a0, 128
	bnez	s0, .LBB0_92
# %bb.93:                               #   in Loop: Header=BB0_91 Depth=3
	addi	t2, t2, 1
	add	a5, a5, t4
	add	a3, a3, t4
	add	t3, t3, t4
	li	a0, 24
	bne	t2, a0, .LBB0_91
# %bb.94:                               #   in Loop: Header=BB0_90 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_90
# %bb.95:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 72(sp)                      # 8-byte Folded Reload
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	ld	t0, 88(sp)                      # 8-byte Folded Reload
	mv	t1, t5
.LBB0_96:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_97 Depth 3
                                        #         Child Loop BB0_98 Depth 4
	slli	a4, t1, 2
	add	a4, a4, a1
	li	t2, 24
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_97:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_96 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_98 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_98:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_96 Depth=2
                                        #       Parent Loop BB0_97 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -64
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa4, 768(a4)
	addi	s1, a1, -64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 640(a4)
	addi	s1, a2, -64
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	flw	fa4, 128(a4)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	flw	fa4, 768(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 640(a4)
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	addi	s0, s0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	addi	a0, a0, 128
	bnez	s0, .LBB0_98
# %bb.99:                               #   in Loop: Header=BB0_97 Depth=3
	addi	t2, t2, 1
	add	a5, a5, t4
	add	a3, a3, t4
	add	t3, t3, t4
	li	a0, 32
	bne	t2, a0, .LBB0_97
# %bb.100:                              #   in Loop: Header=BB0_96 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_96
# %bb.101:                              #   in Loop: Header=BB0_1 Depth=1
	addi	t6, t6, 1
	addi	t5, t5, 8
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	lui	a1, 8
	add	a0, a0, a1
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	add	s10, s10, a1
	add	s7, s7, a1
	add	s8, s8, a1
	add	s9, s9, a1
	add	s11, s11, a1
	add	s3, s3, a1
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	add	s6, s6, a1
	sd	s6, 8(sp)                       # 8-byte Folded Spill
	add	ra, ra, a1
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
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
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	li	a0, 4
	beq	t6, a0, .LBB0_110
	j	.LBB0_1
.LBB0_102:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_2
.LBB0_103:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_3
.LBB0_104:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_4
.LBB0_105:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_5
.LBB0_106:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_6
.LBB0_107:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_7
.LBB0_108:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_8
.LBB0_109:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_9
.LBB0_110:
	ld	ra, 776(sp)                     # 8-byte Folded Reload
	ld	s0, 768(sp)                     # 8-byte Folded Reload
	ld	s1, 760(sp)                     # 8-byte Folded Reload
	ld	s2, 752(sp)                     # 8-byte Folded Reload
	ld	s3, 744(sp)                     # 8-byte Folded Reload
	ld	s4, 736(sp)                     # 8-byte Folded Reload
	ld	s5, 728(sp)                     # 8-byte Folded Reload
	ld	s6, 720(sp)                     # 8-byte Folded Reload
	ld	s7, 712(sp)                     # 8-byte Folded Reload
	ld	s8, 704(sp)                     # 8-byte Folded Reload
	ld	s9, 696(sp)                     # 8-byte Folded Reload
	ld	s10, 688(sp)                    # 8-byte Folded Reload
	ld	s11, 680(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 784
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	4194304
	.size	DY, 4194304

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	4194304
	.size	DXnorm, 4194304

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	4194304
	.size	I, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	4194304
	.size	Y, 4194304

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	128
	.size	bn_beta, 128

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	128
	.size	bn_mean, 128

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	128
	.size	running_mean, 128

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	128
	.size	running_var, 128

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	128
	.size	bn_sum, 128

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	128
	.size	bn_sqsum, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	896
	.size	.L_MergedGlobals, 896

	.globl	bn_var
.set bn_var, .L_MergedGlobals
	.size	bn_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+128
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+256
	.size	bn_gamma, 128
	.globl	DB
.set DB, .L_MergedGlobals+384
	.size	DB, 128
	.globl	DG
.set DG, .L_MergedGlobals+512
	.size	DG, 128
	.globl	S2
.set S2, .L_MergedGlobals+640
	.size	S2, 128
	.globl	S1
.set S1, .L_MergedGlobals+768
	.size	S1, 128
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym DY
	.addrsig_sym DXnorm
	.addrsig_sym Xnorm
	.addrsig_sym DX
	.addrsig_sym .L_MergedGlobals
