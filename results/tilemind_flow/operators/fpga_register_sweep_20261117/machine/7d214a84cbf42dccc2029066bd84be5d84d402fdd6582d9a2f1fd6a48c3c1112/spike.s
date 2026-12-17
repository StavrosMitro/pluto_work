	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -800
	sd	ra, 792(sp)                     # 8-byte Folded Spill
	sd	s0, 784(sp)                     # 8-byte Folded Spill
	sd	s1, 776(sp)                     # 8-byte Folded Spill
	sd	s2, 768(sp)                     # 8-byte Folded Spill
	sd	s3, 760(sp)                     # 8-byte Folded Spill
	sd	s4, 752(sp)                     # 8-byte Folded Spill
	sd	s5, 744(sp)                     # 8-byte Folded Spill
	sd	s6, 736(sp)                     # 8-byte Folded Spill
	sd	s7, 728(sp)                     # 8-byte Folded Spill
	sd	s8, 720(sp)                     # 8-byte Folded Spill
	sd	s9, 712(sp)                     # 8-byte Folded Spill
	sd	s10, 704(sp)                    # 8-byte Folded Spill
	sd	s11, 696(sp)                    # 8-byte Folded Spill
	fsd	fs0, 688(sp)                    # 8-byte Folded Spill
	fsd	fs1, 680(sp)                    # 8-byte Folded Spill
	sd	zero, 24(sp)                    # 8-byte Folded Spill
	li	a3, 0
.Lpcrel_hi0:
	auipc	s7, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	s10, %pcrel_hi(DY)
	lui	a7, 64
	lui	a0, 96
	lui	a6, 128
	lui	t4, 160
	lui	t1, 192
	lui	s2, 224
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	t5, %pcrel_hi(DX)
	lui	s1, 260096
	li	t6, 1
	li	t3, 17
	li	s3, 9
	li	s4, 19
	li	s6, 21
	li	t2, 11
	li	s9, 23
	li	s11, 3
	li	ra, 25
	li	s0, 13
	li	a4, 27
	li	a1, 7
	fmv.w.x	fs0, s1
	li	s1, 29
	addi	s8, s7, %pcrel_lo(.Lpcrel_hi0)
	addi	s5, s10, %pcrel_lo(.Lpcrel_hi1)
	addiw	a5, a7, 64
	addiw	a0, a0, 64
	addiw	a7, a6, 64
	addiw	t0, t4, 64
	addiw	t1, t1, 64
	addiw	t4, s2, 64
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	s2, t5, %pcrel_lo(.Lpcrel_hi3)
	lui	a2, 512
	addiw	t5, a2, 64
	lui	a2, 768
	addiw	a2, a2, 64
	sd	a2, 576(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 11
	sd	t6, 632(sp)                     # 8-byte Folded Spill
	slli	t3, t3, 7
	sd	t3, 624(sp)                     # 8-byte Folded Spill
	slli	s3, s3, 8
	sd	s3, 616(sp)                     # 8-byte Folded Spill
	mv	s3, s2
	slli	s4, s4, 7
	sd	s4, 568(sp)                     # 8-byte Folded Spill
	li	a2, 5
	slli	a2, a2, 9
	sd	a2, 672(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 7
	sd	s6, 664(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 8
	sd	t2, 656(sp)                     # 8-byte Folded Spill
	slli	s9, s9, 7
	sd	s9, 648(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 10
	sd	s11, 608(sp)                    # 8-byte Folded Spill
	slli	ra, ra, 7
	sd	ra, 528(sp)                     # 8-byte Folded Spill
	slli	s0, s0, 8
	sd	s0, 424(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 7
	sd	a4, 640(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 9
	sd	a1, 600(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 7
	sd	s1, 592(sp)                     # 8-byte Folded Spill
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	li	a1, 15
	slli	a1, a1, 8
	sd	a1, 584(sp)                     # 8-byte Folded Spill
	li	a1, 31
	slli	s4, a1, 7
	lui	a1, 32
	addiw	a1, a1, 64
	add	s7, s8, a1
	add	s10, s5, a1
	add	a1, a1, a6
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	add	s9, s8, a5
	add	s11, s5, a5
	add	a5, a5, a6
	sd	a5, 272(sp)                     # 8-byte Folded Spill
	add	t3, s8, a0
	add	t2, s5, a0
	add	a0, a0, a6
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	add	ra, s8, a7
	add	t6, s5, a7
	add	a7, a7, a6
	sd	a7, 256(sp)                     # 8-byte Folded Spill
	add	s6, s8, t0
	add	a7, s5, t0
	add	t0, t0, a6
	sd	t0, 248(sp)                     # 8-byte Folded Spill
	add	a4, s8, t1
	add	a2, s5, t1
	add	t1, t1, a6
	sd	t1, 240(sp)                     # 8-byte Folded Spill
	add	s1, s8, t4
	add	a5, s5, t4
	add	t4, t4, a6
	sd	t4, 232(sp)                     # 8-byte Folded Spill
	lui	a0, 256
	addiw	a1, a0, 64
	add	s0, s3, a1
	add	a0, a6, a1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	add	a1, a1, s8
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	add	a0, s3, t5
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	add	a0, a6, t5
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	add	t5, t5, s8
	sd	t5, 184(sp)                     # 8-byte Folded Spill
	mv	t5, s0
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	add	a0, s3, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	sd	a6, 288(sp)                     # 8-byte Folded Spill
	add	a6, a6, a1
	sd	a6, 168(sp)                     # 8-byte Folded Spill
	add	a0, s8, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	li	a0, 8
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	sd	s4, 560(sp)                     # 8-byte Folded Spill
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
	sd	t5, 8(sp)                       # 8-byte Folded Spill
	slli	s0, a3, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi4)
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	add	s0, s0, a0
	flw	fa5, 0(s0)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	fld	fs1, %pcrel_lo(.Lpcrel_hi5)(a0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	mv	s4, s3
	sd	t3, 152(sp)                     # 8-byte Folded Spill
	sd	t2, 88(sp)                      # 8-byte Folded Spill
	sd	ra, 144(sp)                     # 8-byte Folded Spill
	sd	t6, 104(sp)                     # 8-byte Folded Spill
	sd	s6, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 128(sp)                     # 8-byte Folded Spill
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	sd	s1, 112(sp)                     # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	bnez	a0, .LBB0_2
	j	.LBB0_102
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 4(s0)
	fdiv.s	fa4, fs0, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 128(s0)
	bnez	a0, .LBB0_3
	j	.LBB0_103
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a3, 1
	flw	fa5, 8(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	ld	s3, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	sd	a7, 80(sp)                      # 8-byte Folded Spill
	bnez	a1, .LBB0_4
	j	.LBB0_104
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a3, 2
	flw	fa5, 12(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, s3
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_5
	j	.LBB0_105
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a3, 3
	flw	fa5, 16(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, s3
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_6
	j	.LBB0_106
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a3, 4
	flw	fa5, 20(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, s3
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_7
	j	.LBB0_107
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a3, 5
	flw	fa5, 24(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, s3
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	sd	s8, 72(sp)                      # 8-byte Folded Spill
	bnez	a1, .LBB0_8
	j	.LBB0_108
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s4, 16(sp)                      # 8-byte Folded Spill
	addi	a0, a3, 6
	flw	fa5, 28(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, s3
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_9
	j	.LBB0_109
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	sd	a3, 320(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 7
	fdiv.s	fa5, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, s3
	fsw	fa5, 128(a0)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	slli	s2, s2, 3
	sd	s2, 448(sp)                     # 8-byte Folded Spill
	mv	s2, s1
	mv	s1, a4
	mv	a3, a7
	mv	t1, ra
	mv	s3, t2
	mv	s4, t3
	sd	s11, 32(sp)                     # 8-byte Folded Spill
	mv	a4, s11
	sd	s9, 40(sp)                      # 8-byte Folded Spill
	mv	s0, s9
	sd	s10, 48(sp)                     # 8-byte Folded Spill
	mv	t2, s10
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	mv	t0, s7
	mv	s9, s8
	sd	s5, 64(sp)                      # 8-byte Folded Spill
	mv	a6, s5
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
	sd	a1, 576(sp)                     # 8-byte Folded Spill
	sd	a5, 552(sp)                     # 8-byte Folded Spill
	mv	s11, a5
	sd	s2, 544(sp)                     # 8-byte Folded Spill
	sd	a2, 536(sp)                     # 8-byte Folded Spill
	mv	a7, a2
	sd	s1, 520(sp)                     # 8-byte Folded Spill
	sd	a3, 512(sp)                     # 8-byte Folded Spill
	mv	a1, a3
	sd	s6, 504(sp)                     # 8-byte Folded Spill
	mv	a0, s6
	sd	t6, 496(sp)                     # 8-byte Folded Spill
	mv	a2, t6
	sd	t1, 488(sp)                     # 8-byte Folded Spill
	sd	s3, 480(sp)                     # 8-byte Folded Spill
	sd	s4, 472(sp)                     # 8-byte Folded Spill
	sd	a4, 464(sp)                     # 8-byte Folded Spill
	mv	s6, a4
	sd	s0, 456(sp)                     # 8-byte Folded Spill
	mv	s7, s0
	mv	s8, t2
	mv	s5, t0
	mv	t3, s9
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
	ld	a3, 432(sp)                     # 8-byte Folded Reload
	add	t5, t5, a3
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
	mv	a5, s8
	mv	s0, s5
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
	mv	a5, s6
	mv	s0, s7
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
	bnez	a4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, s3
	mv	s0, s4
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
	bnez	a4, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, a2
	mv	a3, t1
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a5, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a3, -64
	#APP
	vse32.v	v3, (s0)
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
	addi	s0, a5, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a3, -64
	#APP
	vse32.v	v3, (s0)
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
	mv	a3, s1
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a5, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a3, -64
	#APP
	vse32.v	v3, (s0)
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
	mv	a5, s11
	mv	a3, s2
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a5, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 256(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a3, -64
	#APP
	vse32.v	v3, (s0)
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
	add	s5, s5, a3
	add	s8, s8, a3
	add	s7, s7, a3
	add	s6, s6, a3
	add	s4, s4, a3
	add	s3, s3, a3
	add	t1, t1, a3
	add	a2, a2, a3
	add	a0, a0, a3
	add	a1, a1, a3
	add	s1, s1, a3
	add	a7, a7, a3
	add	s2, s2, a3
	add	s11, s11, a3
	ld	a3, 408(sp)                     # 8-byte Folded Reload
	bne	t4, a3, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	a6, a6, a0
	add	s9, s9, a0
	add	t0, t0, a0
	add	t2, t2, a0
	ld	s0, 456(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a4, 464(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s4, 472(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s3, 480(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	t1, 488(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t6, 496(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s6, 504(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	a3, 512(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s1, 520(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a2, 536(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s2, 544(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	a5, 552(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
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
	ld	a1, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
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
	ld	a1, 320(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	slli	a0, a1, 2
	ld	s0, 384(sp)                     # 8-byte Folded Reload
	slli	s0, s0, 17
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(DY)
	slli	a7, a1, 12
	lui	a1, 1
	addiw	s11, a1, -1984
	addiw	a6, a1, -1856
	addiw	t3, a1, -1728
	addiw	t1, a1, -1600
	addiw	s2, a1, -1472
	addiw	t2, a1, -1344
	addiw	t6, a1, -1216
	addiw	s6, a1, -1088
	addiw	s10, a1, -960
	addiw	t4, a1, -832
	addiw	s9, a1, -704
	addiw	s5, a1, -576
	addiw	t5, a1, -448
	addiw	s8, a1, -320
	addiw	a1, a1, -192
	sd	a1, 536(sp)                     # 8-byte Folded Spill
	ld	a1, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi6)
	flw	fa4, 384(a0)
	add	s0, s0, a2
	ld	s3, 376(sp)                     # 8-byte Folded Reload
	add	s3, s3, a2
	ld	s4, 368(sp)                     # 8-byte Folded Reload
	add	s4, s4, a2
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
	add	s0, s0, a7
	add	s3, s3, a7
	add	s1, s4, a7
	add	a3, a3, a7
	add	a4, a4, a7
	add	a5, a5, a7
	add	a2, a0, a7
	add	a7, a7, a1
	addi	a0, s0, 64
	#APP
	vfmv.s.f	v31, fa4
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
	ld	ra, 632(sp)                     # 8-byte Folded Reload
	add	a0, s0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s11
	sd	s11, 520(sp)                    # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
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
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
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
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	t1, 504(sp)                     # 8-byte Folded Spill
	add	a0, s0, t1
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
	sd	s2, 552(sp)                     # 8-byte Folded Spill
	add	a0, s0, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 664(sp)                     # 8-byte Folded Reload
	add	a0, s0, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, t2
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
	sd	t6, 576(sp)                     # 8-byte Folded Spill
	add	a0, s0, t6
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
	sd	s6, 496(sp)                     # 8-byte Folded Spill
	add	a0, s0, s6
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
	add	a0, s0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s4, t4
	add	a0, s0, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	s9, 488(sp)                     # 8-byte Folded Spill
	add	a0, s0, s9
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
	add	a0, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	t5, 472(sp)                     # 8-byte Folded Spill
	add	a0, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 536(sp)                     # 8-byte Folded Reload
	add	a0, s0, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 560(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	lui	a0, 1
	addiw	t0, a0, -64
	add	s0, s0, t0
	sd	t0, 440(sp)                     # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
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
	add	a0, s3, ra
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
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a0, s3, a1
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
	ld	ra, 616(sp)                     # 8-byte Folded Reload
	add	a0, s3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 568(sp)                     # 8-byte Folded Reload
	add	a0, s3, t5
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
	ld	s11, 672(sp)                    # 8-byte Folded Reload
	add	a0, s3, s11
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
	add	a0, s3, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s2, t2
	sd	t2, 544(sp)                     # 8-byte Folded Spill
	add	a0, s3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 656(sp)                     # 8-byte Folded Reload
	add	a0, s3, s7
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
	ld	t2, 648(sp)                     # 8-byte Folded Reload
	add	a0, s3, t2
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
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s6, s10
	sd	s10, 456(sp)                    # 8-byte Folded Spill
	add	a0, s3, s10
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
	mv	s10, s4
	sd	s4, 416(sp)                     # 8-byte Folded Spill
	add	a0, s3, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 424(sp)                     # 8-byte Folded Reload
	add	a0, s3, s4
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
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s9, s5
	add	a0, s3, s5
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
	ld	t6, 472(sp)                     # 8-byte Folded Reload
	add	a0, s3, t6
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
	mv	s5, s8
	sd	s8, 480(sp)                     # 8-byte Folded Spill
	add	a0, s3, s8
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
	add	a0, s3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	add	a0, a0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	s3, s3, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	sd	t3, 464(sp)                     # 8-byte Folded Spill
	mv	s0, a6
	sd	a6, 512(sp)                     # 8-byte Folded Spill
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
	ld	t1, 632(sp)                     # 8-byte Folded Reload
	add	a0, s1, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 520(sp)                     # 8-byte Folded Reload
	add	a0, s1, a6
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
	add	a0, s1, s0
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
	add	a0, s1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s0, t5
	add	a0, s1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 504(sp)                     # 8-byte Folded Reload
	add	a0, s1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 552(sp)                     # 8-byte Folded Reload
	add	a0, s1, a1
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
	add	a0, s1, s2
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
	ld	t0, 576(sp)                     # 8-byte Folded Reload
	add	a0, s1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s2, t2
	add	a0, s1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 496(sp)                     # 8-byte Folded Reload
	add	a0, s1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 608(sp)                     # 8-byte Folded Reload
	add	a0, s1, s3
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
	ld	t4, 528(sp)                     # 8-byte Folded Reload
	add	a0, s1, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s6, s4
	add	a0, s1, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 488(sp)                     # 8-byte Folded Reload
	add	a0, s1, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 640(sp)                     # 8-byte Folded Reload
	add	a0, s1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s10, s9
	add	a0, s1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s11, 600(sp)                    # 8-byte Folded Reload
	add	a0, s1, s11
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
	ld	s8, 592(sp)                     # 8-byte Folded Reload
	add	a0, s1, s8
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
	ld	t6, 584(sp)                     # 8-byte Folded Reload
	add	a0, s1, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 536(sp)                     # 8-byte Folded Reload
	add	a0, s1, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	ra, 560(sp)                     # 8-byte Folded Reload
	add	a0, s1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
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
	add	a0, a3, t1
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
	ld	s9, 624(sp)                     # 8-byte Folded Reload
	add	a0, a3, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 512(sp)                     # 8-byte Folded Reload
	add	a0, a3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 616(sp)                     # 8-byte Folded Reload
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
	add	a0, a3, s0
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
	ld	a0, 672(sp)                     # 8-byte Folded Reload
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
	ld	t1, 664(sp)                     # 8-byte Folded Reload
	add	a0, a3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 544(sp)                     # 8-byte Folded Reload
	add	a0, a3, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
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
	add	a0, a3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t2
	mv	s2, t2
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
	ld	t0, 456(sp)                     # 8-byte Folded Reload
	add	a0, a3, t0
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
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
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
	add	a0, a3, s4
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
	add	a0, a3, s10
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
	ld	t5, 472(sp)                     # 8-byte Folded Reload
	add	a0, a3, t5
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
	ld	s1, 480(sp)                     # 8-byte Folded Reload
	add	a0, a3, s1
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
	add	a0, a3, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 440(sp)                     # 8-byte Folded Reload
	add	a3, a3, s6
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
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a3, 520(sp)                     # 8-byte Folded Reload
	add	a0, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s9
	mv	t4, s9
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
	add	a0, a4, s7
	mv	t2, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 464(sp)                     # 8-byte Folded Reload
	add	a0, a4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s0
	mv	s5, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 504(sp)                     # 8-byte Folded Reload
	add	a0, a4, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s11, 672(sp)                    # 8-byte Folded Reload
	add	a0, a4, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s9, t1
	add	a0, a4, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s8, 656(sp)                     # 8-byte Folded Reload
	add	a0, a4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 648(sp)                     # 8-byte Folded Reload
	add	a0, a4, s7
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
	ld	s2, 608(sp)                     # 8-byte Folded Reload
	add	a0, a4, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t6, 528(sp)                     # 8-byte Folded Reload
	add	a0, a4, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 416(sp)                     # 8-byte Folded Reload
	add	a0, a4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	add	a0, a4, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a4, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	s10, 448(sp)                    # 8-byte Folded Spill
	add	a0, a4, s10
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
	add	a0, a4, t5
	mv	a6, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s1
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
	ld	s1, 536(sp)                     # 8-byte Folded Reload
	add	a0, a4, s1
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
	add	a4, a4, s6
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
	ld	t5, 632(sp)                     # 8-byte Folded Reload
	add	a0, a5, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a3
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
	ld	a3, 512(sp)                     # 8-byte Folded Reload
	add	a0, a5, a3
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
	mv	t1, t3
	add	a0, a5, t3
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
	add	a0, a5, s3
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
	ld	s5, 552(sp)                     # 8-byte Folded Reload
	add	a0, a5, s5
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
	ld	a4, 544(sp)                     # 8-byte Folded Reload
	add	a0, a5, a4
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
	ld	s9, 576(sp)                     # 8-byte Folded Reload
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
	ld	s11, 496(sp)                    # 8-byte Folded Reload
	add	a0, a5, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s2
	mv	ra, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 456(sp)                     # 8-byte Folded Reload
	add	a0, a5, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, t6
	mv	s3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s8, t0
	add	a0, a5, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a1
	mv	t4, a1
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
	add	a0, a5, s0
	mv	t3, s0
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
	ld	t2, 600(sp)                     # 8-byte Folded Reload
	add	a0, a5, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a6
	mv	s0, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a5, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s10, 480(sp)                    # 8-byte Folded Reload
	add	a0, a5, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 584(sp)                     # 8-byte Folded Reload
	add	a0, a5, a6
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
	ld	s2, 560(sp)                     # 8-byte Folded Reload
	add	a0, a5, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a5, a5, s6
	mv	s4, s6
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
	add	a0, a2, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s1, 520(sp)                     # 8-byte Folded Reload
	add	a0, a2, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a3, 616(sp)                     # 8-byte Folded Reload
	add	a0, a2, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a1, t1
	add	a0, a2, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t1, 568(sp)                     # 8-byte Folded Reload
	add	a0, a2, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 504(sp)                     # 8-byte Folded Reload
	add	a0, a2, t5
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
	mv	t6, s5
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
	mv	a5, a4
	add	a0, a2, a4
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
	mv	s5, s9
	add	a0, a2, s9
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
	mv	s6, s11
	add	a0, a2, s11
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
	add	a0, a2, s7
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
	add	a0, a2, s8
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
	ld	s9, 488(sp)                     # 8-byte Folded Reload
	add	a0, a2, s9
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
	ld	s11, 448(sp)                    # 8-byte Folded Reload
	add	a0, a2, s11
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
	add	a0, a2, s0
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
	mv	a4, s10
	add	a0, a2, s10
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
	ld	s0, 536(sp)                     # 8-byte Folded Reload
	add	a0, a2, s0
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
	add	a2, a2, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a0, a7, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a7, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	mv	ra, a4
	ld	a4, 512(sp)                     # 8-byte Folded Reload
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a7, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	add	a0, a0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a1, a7, s4
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	a1, a1, 1
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	fsw	fa4, 384(a0)
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	beq	a1, a0, .LBB0_32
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
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	t0, 232(sp)                     # 8-byte Folded Reload
	ld	s4, 96(sp)                      # 8-byte Folded Reload
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s9, 120(sp)                     # 8-byte Folded Reload
	ld	a3, 248(sp)                     # 8-byte Folded Reload
	ld	s2, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 256(sp)                     # 8-byte Folded Reload
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 264(sp)                     # 8-byte Folded Reload
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	ld	s1, 272(sp)                     # 8-byte Folded Reload
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 280(sp)                     # 8-byte Folded Reload
	ld	a7, 48(sp)                      # 8-byte Folded Reload
	ld	t5, 64(sp)                      # 8-byte Folded Reload
	ld	t6, 288(sp)                     # 8-byte Folded Reload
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
	mv	s7, t0
	mv	s11, s4
	mv	s5, s10
	sd	s9, 400(sp)                     # 8-byte Folded Spill
	sd	a3, 392(sp)                     # 8-byte Folded Spill
	sd	s2, 384(sp)                     # 8-byte Folded Spill
	sd	s3, 376(sp)                     # 8-byte Folded Spill
	sd	ra, 368(sp)                     # 8-byte Folded Spill
	sd	a4, 360(sp)                     # 8-byte Folded Spill
	sd	a5, 352(sp)                     # 8-byte Folded Spill
	sd	s1, 344(sp)                     # 8-byte Folded Spill
	sd	s8, 336(sp)                     # 8-byte Folded Spill
	sd	s6, 328(sp)                     # 8-byte Folded Spill
	sd	a7, 312(sp)                     # 8-byte Folded Spill
	sd	t5, 304(sp)                     # 8-byte Folded Spill
	sd	t6, 296(sp)                     # 8-byte Folded Spill
	ld	t2, 320(sp)                     # 8-byte Folded Reload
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
	slli	t3, t2, 2
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	flw	fa4, 512(t3)
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	li	t4, 32
	mv	a0, t5
	mv	t1, t6
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	a1, t1, 64
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 64
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	t1, t1, 128
	addi	t4, t4, -1
	addi	a0, a0, 128
	bnez	t4, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_35 Depth=3
	li	a0, 32
	mv	a2, s6
	mv	s0, a7
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a1, a2, -64
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, -64
	#APP
	vle32.v	v2, (a1)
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
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	s0, s0, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_35 Depth=3
	li	a0, 32
	mv	a2, s1
	mv	a1, s8
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a1, -64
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
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_35 Depth=3
	li	a0, 32
	mv	a2, a4
	mv	a1, a5
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a1, -64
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
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_35 Depth=3
	li	a0, 32
	mv	a2, s3
	mv	a1, ra
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a1, -64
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
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_35 Depth=3
	li	a0, 32
	mv	a2, a3
	mv	a1, s2
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a1, -64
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
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_35 Depth=3
	li	a0, 32
	mv	a2, s5
	mv	a1, s9
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a1, -64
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
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_48
# %bb.49:                               #   in Loop: Header=BB0_35 Depth=3
	li	a0, 32
	mv	a2, s7
	mv	a1, s11
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a1, -64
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
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 128
	addi	a2, a2, 128
	bnez	a0, .LBB0_50
# %bb.51:                               #   in Loop: Header=BB0_35 Depth=3
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	t2, t2, 1
	lui	a0, 1
	add	t6, t6, a0
	add	t5, t5, a0
	add	a7, a7, a0
	add	s6, s6, a0
	add	s8, s8, a0
	add	s1, s1, a0
	add	a5, a5, a0
	add	a4, a4, a0
	add	ra, ra, a0
	add	s3, s3, a0
	add	s2, s2, a0
	add	a3, a3, a0
	add	s9, s9, a0
	add	s5, s5, a0
	add	s11, s11, a0
	fsw	fa4, 512(t3)
	add	s7, s7, a0
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	bne	t2, a0, .LBB0_35
# %bb.52:                               #   in Loop: Header=BB0_34 Depth=2
	addiw	a6, a6, 1
	lui	a0, 256
	ld	t6, 296(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 304(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a7, 312(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	s6, 328(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s8, 336(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 352(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 360(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	ra, 368(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s3, 376(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s2, 384(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	a3, 392(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s9, 400(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	add	s10, s10, a0
	add	s4, s4, a0
	add	t0, t0, a0
	li	a0, 4
	bne	a6, a0, .LBB0_34
# %bb.53:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 640
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	t0, 112(sp)                     # 8-byte Folded Reload
	ld	s4, 232(sp)                     # 8-byte Folded Reload
	ld	s10, 128(sp)                    # 8-byte Folded Reload
	ld	s2, 240(sp)                     # 8-byte Folded Reload
	ld	s11, 136(sp)                    # 8-byte Folded Reload
	ld	s9, 248(sp)                     # 8-byte Folded Reload
	ld	s3, 144(sp)                     # 8-byte Folded Reload
	ld	ra, 256(sp)                     # 8-byte Folded Reload
	ld	s5, 152(sp)                     # 8-byte Folded Reload
	ld	t4, 264(sp)                     # 8-byte Folded Reload
	ld	t5, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 272(sp)                     # 8-byte Folded Reload
	ld	s6, 56(sp)                      # 8-byte Folded Reload
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	ld	s1, 288(sp)                     # 8-byte Folded Reload
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	lui	s7, 1
	ld	s8, 408(sp)                     # 8-byte Folded Reload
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
	mv	a7, t0
	mv	t1, s4
	mv	t2, s10
	sd	s2, 400(sp)                     # 8-byte Folded Spill
	sd	s11, 392(sp)                    # 8-byte Folded Spill
	sd	s9, 384(sp)                     # 8-byte Folded Spill
	sd	s3, 376(sp)                     # 8-byte Folded Spill
	sd	ra, 368(sp)                     # 8-byte Folded Spill
	sd	s5, 360(sp)                     # 8-byte Folded Spill
	sd	t4, 352(sp)                     # 8-byte Folded Spill
	sd	t5, 344(sp)                     # 8-byte Folded Spill
	sd	t6, 336(sp)                     # 8-byte Folded Spill
	sd	s6, 328(sp)                     # 8-byte Folded Spill
	sd	a1, 312(sp)                     # 8-byte Folded Spill
	mv	a0, a1
	sd	s1, 304(sp)                     # 8-byte Folded Spill
	sd	a2, 296(sp)                     # 8-byte Folded Spill
	mv	a1, a2
	ld	a4, 320(sp)                     # 8-byte Folded Reload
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
	slli	t3, a4, 2
	ld	a2, 432(sp)                     # 8-byte Folded Reload
	add	t3, t3, a2
	flw	fa4, 640(t3)
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	li	a5, 32
	mv	s0, s1
	mv	a3, a1
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a2, a3, 64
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
	addi	a2, s0, 64
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, 128
	addi	a5, a5, -1
	addi	s0, s0, 128
	bnez	a5, .LBB0_56
# %bb.57:                               #   in Loop: Header=BB0_55 Depth=3
	li	a3, 32
	mv	a5, s6
	mv	s0, a0
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a5, -64
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, -64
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
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a3, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_55 Depth=3
	li	a3, 32
	mv	a5, t5
	mv	s0, t6
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a5, -64
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, -64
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
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a3, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_55 Depth=3
	li	a3, 32
	mv	a5, s5
	mv	s0, t4
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a5, -64
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, -64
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
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a3, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_55 Depth=3
	li	a3, 32
	mv	a5, s3
	mv	s0, ra
.LBB0_64:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a5, -64
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, -64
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
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a3, .LBB0_64
# %bb.65:                               #   in Loop: Header=BB0_55 Depth=3
	li	a3, 32
	mv	a5, s11
	mv	s0, s9
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a5, -64
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, -64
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
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a3, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_55 Depth=3
	li	a3, 32
	mv	a5, t2
	mv	s0, s2
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a5, -64
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, -64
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
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a3, .LBB0_68
# %bb.69:                               #   in Loop: Header=BB0_55 Depth=3
	li	a3, 32
	mv	a5, a7
	mv	s0, t1
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a2, a5, -64
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, -64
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
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a3, a3, -1
	addi	s0, s0, 128
	addi	a5, a5, 128
	bnez	a3, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_55 Depth=3
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	a4, a4, 1
	add	a1, a1, s7
	add	s1, s1, s7
	add	a0, a0, s7
	add	s6, s6, s7
	add	t6, t6, s7
	add	t5, t5, s7
	add	t4, t4, s7
	add	s5, s5, s7
	add	ra, ra, s7
	add	s3, s3, s7
	add	s9, s9, s7
	add	s11, s11, s7
	add	s2, s2, s7
	add	t2, t2, s7
	add	t1, t1, s7
	fsw	fa4, 640(t3)
	add	a7, a7, s7
	bne	a4, s8, .LBB0_55
# %bb.72:                               #   in Loop: Header=BB0_54 Depth=2
	addiw	a6, a6, 1
	lui	a0, 256
	ld	a2, 296(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s1, 304(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	s6, 328(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	t6, 336(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 344(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 352(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s5, 360(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	ra, 368(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s3, 376(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s9, 384(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s11, 392(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s2, 400(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	add	s10, s10, a0
	add	s4, s4, a0
	add	t0, t0, a0
	li	a0, 4
	bne	a6, a0, .LBB0_54
# %bb.73:                               #   in Loop: Header=BB0_1 Depth=1
	sd	zero, 384(sp)                   # 8-byte Folded Spill
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 768
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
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
	ld	a1, 320(sp)                     # 8-byte Folded Reload
.LBB0_75:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_74 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	slli	a0, a1, 2
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 17
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(DXnorm)
	ld	ra, 400(sp)                     # 8-byte Folded Reload
	slli	ra, ra, 12
	ld	a3, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	addi	s3, a2, %pcrel_lo(.Lpcrel_hi7)
	flw	fa5, 768(a0)
	add	a6, s3, a1
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	add	a1, a1, s3
	ld	s1, 368(sp)                     # 8-byte Folded Reload
	add	s1, s1, s3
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
	ld	t5, 632(sp)                     # 8-byte Folded Reload
	ld	t4, 616(sp)                     # 8-byte Folded Reload
	ld	t3, 624(sp)                     # 8-byte Folded Reload
	ld	t2, 568(sp)                     # 8-byte Folded Reload
	add	s0, a6, ra
	add	a1, a1, ra
	add	s1, s1, ra
	add	a5, a3, ra
	add	a3, a4, ra
	add	a2, a2, ra
	add	a4, a0, ra
	add	ra, ra, s3
	ld	s2, 656(sp)                     # 8-byte Folded Reload
	addi	a0, s0, 64
	#APP
	vfmv.s.f	v31, fa5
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
	add	a0, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t6, 520(sp)                     # 8-byte Folded Reload
	add	a6, s0, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	a0, s0, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t1, 512(sp)                     # 8-byte Folded Reload
	add	a6, s0, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	a0, s0, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 464(sp)                     # 8-byte Folded Reload
	add	a6, s0, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	a0, s0, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 504(sp)                     # 8-byte Folded Reload
	add	a6, s0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s8, 672(sp)                     # 8-byte Folded Reload
	add	a6, s0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s7, 552(sp)                     # 8-byte Folded Reload
	add	a6, s0, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s6, 664(sp)                     # 8-byte Folded Reload
	add	a6, s0, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s5, 544(sp)                     # 8-byte Folded Reload
	add	a6, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	a0, s0, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 576(sp)                     # 8-byte Folded Reload
	add	a6, s0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s3, 648(sp)                     # 8-byte Folded Reload
	add	a6, s0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 496(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 608(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 456(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 528(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s11, 416(sp)                    # 8-byte Folded Reload
	add	a6, s0, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s10, 424(sp)                    # 8-byte Folded Reload
	add	a6, s0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 488(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 640(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 448(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 600(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	s9, 472(sp)                     # 8-byte Folded Reload
	add	a6, s0, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 592(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 480(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 584(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 536(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 560(sp)                     # 8-byte Folded Reload
	add	a6, a6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a6, 440(sp)                     # 8-byte Folded Reload
	add	s0, s0, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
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
	add	a0, a1, t5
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
	add	a0, a1, t3
	mv	s0, t3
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
	add	a0, a1, t4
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
	add	a0, a1, t2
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
	add	a0, a1, s2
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
	add	a0, a1, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 496(sp)                     # 8-byte Folded Reload
	add	a0, a1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 608(sp)                     # 8-byte Folded Reload
	add	a0, a1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 456(sp)                     # 8-byte Folded Reload
	add	a0, a1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 528(sp)                     # 8-byte Folded Reload
	add	a0, a1, t4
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
	ld	s4, 488(sp)                     # 8-byte Folded Reload
	add	a0, a1, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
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
	ld	s9, 592(sp)                     # 8-byte Folded Reload
	add	a0, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s8, 480(sp)                     # 8-byte Folded Reload
	add	a0, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 584(sp)                     # 8-byte Folded Reload
	add	a0, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 536(sp)                     # 8-byte Folded Reload
	add	a0, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 560(sp)                     # 8-byte Folded Reload
	add	a0, a1, s5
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
	ld	s3, 632(sp)                     # 8-byte Folded Reload
	add	a0, s1, s3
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
	add	a0, s1, s0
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
	ld	t1, 616(sp)                     # 8-byte Folded Reload
	add	a0, s1, t1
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
	ld	a1, 568(sp)                     # 8-byte Folded Reload
	add	a0, s1, a1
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
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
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
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 544(sp)                     # 8-byte Folded Reload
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
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, s1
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
	add	a0, s1, t3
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
	add	a0, s1, t5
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
	add	a0, s1, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s10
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
	ld	t6, 640(sp)                     # 8-byte Folded Reload
	add	a0, s1, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 448(sp)                     # 8-byte Folded Reload
	add	a0, s1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 600(sp)                     # 8-byte Folded Reload
	add	a0, s1, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s2, 472(sp)                     # 8-byte Folded Reload
	add	a0, s1, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s1, s8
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
	add	a0, s1, s6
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
	add	s1, s1, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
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
	add	a0, a5, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 520(sp)                     # 8-byte Folded Reload
	add	a0, a5, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 512(sp)                     # 8-byte Folded Reload
	add	a0, a5, t4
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
	ld	t3, 464(sp)                     # 8-byte Folded Reload
	add	a0, a5, t3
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
	ld	t2, 504(sp)                     # 8-byte Folded Reload
	add	a0, a5, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s1, 672(sp)                     # 8-byte Folded Reload
	add	a0, a5, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s0, 552(sp)                     # 8-byte Folded Reload
	add	a0, a5, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 664(sp)                     # 8-byte Folded Reload
	add	a0, a5, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 544(sp)                     # 8-byte Folded Reload
	add	a0, a5, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s11, 576(sp)                    # 8-byte Folded Reload
	add	a0, a5, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s10, 648(sp)                    # 8-byte Folded Reload
	add	a0, a5, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s9, 496(sp)                     # 8-byte Folded Reload
	add	a0, a5, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s8, 608(sp)                     # 8-byte Folded Reload
	add	a0, a5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s7, 456(sp)                     # 8-byte Folded Reload
	add	a0, a5, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 528(sp)                     # 8-byte Folded Reload
	add	a0, a5, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 416(sp)                     # 8-byte Folded Reload
	add	a0, a5, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 424(sp)                     # 8-byte Folded Reload
	add	a0, a5, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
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
	add	a0, a5, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a7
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
	ld	s2, 592(sp)                     # 8-byte Folded Reload
	add	a0, a5, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t6, 480(sp)                     # 8-byte Folded Reload
	add	a0, a5, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t1, 584(sp)                     # 8-byte Folded Reload
	add	a0, a5, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 536(sp)                     # 8-byte Folded Reload
	add	a0, a5, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a7, 560(sp)                     # 8-byte Folded Reload
	add	a0, a5, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 440(sp)                     # 8-byte Folded Reload
	add	a5, a5, s3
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
	ld	a5, 632(sp)                     # 8-byte Folded Reload
	add	a0, a3, a5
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
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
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
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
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
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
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
	add	a0, a3, s1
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
	add	a0, a3, a1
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
	ld	a6, 656(sp)                     # 8-byte Folded Reload
	add	a0, a3, a6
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
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s9
	mv	s11, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s8
	mv	s10, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s7
	mv	s9, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s6
	mv	s8, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s5
	mv	s1, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, s4
	mv	s0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 488(sp)                     # 8-byte Folded Reload
	add	a0, a3, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 448(sp)                     # 8-byte Folded Reload
	add	a0, a3, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 600(sp)                     # 8-byte Folded Reload
	add	a0, a3, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 472(sp)                     # 8-byte Folded Reload
	add	a0, a3, s4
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
	add	a0, a3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, t0
	mv	s2, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a3, a7
	mv	t6, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a3, a3, s3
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
	add	a0, a2, a5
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
	ld	t1, 624(sp)                     # 8-byte Folded Reload
	add	a0, a2, t1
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
	ld	t0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a2, t0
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
	ld	a7, 568(sp)                     # 8-byte Folded Reload
	add	a0, a2, a7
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
	ld	s7, 672(sp)                     # 8-byte Folded Reload
	add	a0, a2, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t5, 552(sp)                     # 8-byte Folded Reload
	add	a0, a2, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 664(sp)                     # 8-byte Folded Reload
	add	a0, a2, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t3, 544(sp)                     # 8-byte Folded Reload
	add	a0, a2, t3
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
	ld	t2, 576(sp)                     # 8-byte Folded Reload
	add	a0, a2, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a6, 648(sp)                     # 8-byte Folded Reload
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
	add	a0, a2, s9
	mv	s11, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s8
	mv	s10, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s1
	mv	s9, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a2, s0
	mv	s8, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a5, a1
	add	a0, a2, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a0, a2, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s0, s6
	add	a0, a2, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	s1, s5
	add	a0, a2, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	mv	a3, s4
	add	a0, a2, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s6, 592(sp)                     # 8-byte Folded Reload
	add	a0, a2, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s5, 480(sp)                     # 8-byte Folded Reload
	add	a0, a2, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 584(sp)                     # 8-byte Folded Reload
	add	a0, a2, s4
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
	add	a2, a2, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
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
	ld	a2, 632(sp)                     # 8-byte Folded Reload
	add	a0, a4, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 520(sp)                     # 8-byte Folded Reload
	add	a0, a4, s3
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
	ld	t1, 512(sp)                     # 8-byte Folded Reload
	add	a0, a4, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t0, 464(sp)                     # 8-byte Folded Reload
	add	a0, a4, t0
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
	ld	a7, 504(sp)                     # 8-byte Folded Reload
	add	a0, a4, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, t4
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
	ld	t3, 656(sp)                     # 8-byte Folded Reload
	add	a0, a4, t3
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
	add	a0, a4, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t2, 496(sp)                     # 8-byte Folded Reload
	add	a0, a4, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	t4, 608(sp)                     # 8-byte Folded Reload
	add	a0, a4, t4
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
	add	a0, a4, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s9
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
	add	a0, a4, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, a1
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
	add	a0, a4, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a4, s4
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
	add	a0, a4, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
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
	add	a0, ra, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, s3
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
	add	a0, ra, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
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
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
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
	add	a0, ra, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, t5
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
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, t3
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
	ld	a0, 648(sp)                     # 8-byte Folded Reload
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
	add	a0, ra, t4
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
	add	a0, ra, s9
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
	add	a0, ra, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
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
	add	a0, ra, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, ra, a3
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
	add	a0, ra, s5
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
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	ra, ra, a1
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
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	mv	a6, s3
	ld	a7, 288(sp)                     # 8-byte Folded Reload
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	mv	t0, s8
	ld	t1, 320(sp)                     # 8-byte Folded Reload
	ld	s5, 64(sp)                      # 8-byte Folded Reload
	lui	t4, 32
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	ld	s11, 32(sp)                     # 8-byte Folded Reload
	ld	t5, 8(sp)                       # 8-byte Folded Reload
	li	t6, 8
	lui	s2, 1
	lui	a3, 290816
	ld	ra, 432(sp)                     # 8-byte Folded Reload
.LBB0_78:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_79 Depth 3
                                        #         Child Loop BB0_80 Depth 4
	li	t2, 0
	slli	a5, t1, 2
	add	a5, a5, ra
	mv	t3, a6
	mv	s7, a7
	mv	a4, t0
.LBB0_79:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_78 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_80 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, s7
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
	add	s7, s7, t4
	add	t3, t3, t4
	bne	t2, t6, .LBB0_79
# %bb.82:                               #   in Loop: Header=BB0_78 Depth=2
	addi	t1, t1, 1
	add	t0, t0, s2
	add	a7, a7, s2
	add	a6, a6, s2
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_78
# %bb.83:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 208(sp)                     # 8-byte Folded Reload
	ld	a7, 216(sp)                     # 8-byte Folded Reload
	mv	t0, t5
	ld	t1, 320(sp)                     # 8-byte Folded Reload
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	ld	s9, 40(sp)                      # 8-byte Folded Reload
	li	t6, 16
.LBB0_84:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_85 Depth 3
                                        #         Child Loop BB0_86 Depth 4
	slli	a4, t1, 2
	add	a4, a4, ra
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
	bne	t2, t6, .LBB0_85
# %bb.88:                               #   in Loop: Header=BB0_84 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_84
# %bb.89:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 184(sp)                     # 8-byte Folded Reload
	ld	a7, 192(sp)                     # 8-byte Folded Reload
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	ld	t1, 320(sp)                     # 8-byte Folded Reload
	li	t6, 24
.LBB0_90:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_91 Depth 3
                                        #         Child Loop BB0_92 Depth 4
	slli	a4, t1, 2
	add	a4, a4, ra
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
	bne	t2, t6, .LBB0_91
# %bb.94:                               #   in Loop: Header=BB0_90 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_90
# %bb.95:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 160(sp)                     # 8-byte Folded Reload
	ld	a7, 168(sp)                     # 8-byte Folded Reload
	ld	t0, 176(sp)                     # 8-byte Folded Reload
	ld	t1, 320(sp)                     # 8-byte Folded Reload
	li	t6, 32
.LBB0_96:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_97 Depth 3
                                        #         Child Loop BB0_98 Depth 4
	slli	a4, t1, 2
	add	a4, a4, ra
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
	bne	t2, t6, .LBB0_97
# %bb.100:                              #   in Loop: Header=BB0_96 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_96
# %bb.101:                              #   in Loop: Header=BB0_1 Depth=1
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	addi	s2, s2, 1
	ld	a3, 320(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 8
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	lui	a1, 8
	add	s5, s5, a1
	add	s8, s8, a1
	add	s7, s7, a1
	add	s10, s10, a1
	add	s9, s9, a1
	add	s11, s11, a1
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	add	t3, t3, a1
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	add	t2, t2, a1
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	add	ra, ra, a1
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	add	t6, t6, a1
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	add	s6, s6, a1
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	add	a7, a7, a1
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	add	a5, a5, a1
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	s3, s3, a1
	add	t5, t5, a1
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	s2, a0, .LBB0_110
	j	.LBB0_1
.LBB0_102:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s3, a7
	mv	s1, a3
	call	sqrtf
	mv	a3, s1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	mv	a7, s3
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_2
.LBB0_103:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s3, a7
	mv	s1, a3
	call	sqrtf
	mv	a3, s1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	mv	a7, s3
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_104:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, a3
	call	sqrtf
	mv	a3, s1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_4
.LBB0_105:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, a3
	call	sqrtf
	mv	a3, s1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_5
.LBB0_106:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, a3
	call	sqrtf
	mv	a3, s1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_107:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, a3
	call	sqrtf
	mv	a3, s1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 88(sp)                      # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_7
.LBB0_108:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s8, t2
	mv	s1, a3
	call	sqrtf
	mv	a3, s1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	mv	t2, s8
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_8
.LBB0_109:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t2
	mv	s4, t6
	mv	s6, a7
	mv	s1, a5
	mv	s8, a3
	call	sqrtf
	mv	a3, s8
	mv	a5, s1
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	mv	a7, s6
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	mv	t6, s4
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	mv	t2, s0
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_9
.LBB0_110:
	ld	ra, 792(sp)                     # 8-byte Folded Reload
	ld	s0, 784(sp)                     # 8-byte Folded Reload
	ld	s1, 776(sp)                     # 8-byte Folded Reload
	ld	s2, 768(sp)                     # 8-byte Folded Reload
	ld	s3, 760(sp)                     # 8-byte Folded Reload
	ld	s4, 752(sp)                     # 8-byte Folded Reload
	ld	s5, 744(sp)                     # 8-byte Folded Reload
	ld	s6, 736(sp)                     # 8-byte Folded Reload
	ld	s7, 728(sp)                     # 8-byte Folded Reload
	ld	s8, 720(sp)                     # 8-byte Folded Reload
	ld	s9, 712(sp)                     # 8-byte Folded Reload
	ld	s10, 704(sp)                    # 8-byte Folded Reload
	ld	s11, 696(sp)                    # 8-byte Folded Reload
	fld	fs0, 688(sp)                    # 8-byte Folded Reload
	fld	fs1, 680(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 800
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
