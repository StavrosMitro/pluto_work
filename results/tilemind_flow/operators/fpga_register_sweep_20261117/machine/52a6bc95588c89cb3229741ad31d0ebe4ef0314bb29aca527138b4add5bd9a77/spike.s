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
	addi	sp, sp, -768
	sd	ra, 760(sp)                     # 8-byte Folded Spill
	sd	s0, 752(sp)                     # 8-byte Folded Spill
	sd	s1, 744(sp)                     # 8-byte Folded Spill
	sd	s2, 736(sp)                     # 8-byte Folded Spill
	sd	s3, 728(sp)                     # 8-byte Folded Spill
	sd	s4, 720(sp)                     # 8-byte Folded Spill
	sd	s5, 712(sp)                     # 8-byte Folded Spill
	sd	s6, 704(sp)                     # 8-byte Folded Spill
	sd	s7, 696(sp)                     # 8-byte Folded Spill
	sd	s8, 688(sp)                     # 8-byte Folded Spill
	sd	s9, 680(sp)                     # 8-byte Folded Spill
	sd	s10, 672(sp)                    # 8-byte Folded Spill
	sd	s11, 664(sp)                    # 8-byte Folded Spill
	fsd	fs0, 656(sp)                    # 8-byte Folded Spill
	fsd	fs1, 648(sp)                    # 8-byte Folded Spill
	sd	zero, 72(sp)                    # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	s7, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	s10, %pcrel_hi(DY)
	lui	a7, 64
	lui	a6, 96
	lui	a3, 128
	lui	t4, 160
	lui	ra, 192
	lui	s4, 224
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(DX)
	lui	s1, 260096
	li	t6, 1
	li	s2, 17
	li	t3, 9
	li	t2, 19
	li	s5, 5
	li	s6, 21
	li	s8, 11
	li	s9, 23
	li	s11, 3
	li	t5, 25
	li	s0, 13
	li	a4, 27
	li	a1, 7
	fmv.w.x	fs0, s1
	li	s1, 29
	addi	s3, s7, %pcrel_lo(.Lpcrel_hi0)
	addi	s10, s10, %pcrel_lo(.Lpcrel_hi1)
	li	s7, 0
	addiw	a0, a7, 64
	addiw	a7, a6, 64
	addiw	t0, a3, 64
	addiw	t1, t4, 64
	addiw	t4, ra, 64
	addiw	ra, s4, 64
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	s4, a5, %pcrel_lo(.Lpcrel_hi3)
	lui	a2, 512
	addiw	a2, a2, 64
	sd	a2, 576(sp)                     # 8-byte Folded Spill
	lui	a2, 768
	addiw	a2, a2, 64
	sd	a2, 616(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 11
	sd	t6, 608(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 7
	sd	s2, 600(sp)                     # 8-byte Folded Spill
	slli	t3, t3, 8
	sd	t3, 592(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 7
	sd	t2, 624(sp)                     # 8-byte Folded Spill
	slli	s5, s5, 9
	sd	s5, 560(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 7
	sd	s6, 368(sp)                     # 8-byte Folded Spill
	slli	a2, s8, 8
	slli	s2, s9, 7
	slli	s5, s11, 10
	slli	s6, t5, 7
	slli	s0, s0, 8
	sd	s0, 448(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 7
	sd	a4, 440(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 9
	sd	a1, 584(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 7
	sd	s1, 432(sp)                     # 8-byte Folded Spill
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	li	a1, 15
	slli	a1, a1, 8
	sd	a1, 536(sp)                     # 8-byte Folded Spill
	li	s11, 31
	slli	s11, s11, 7
	sd	s11, 528(sp)                    # 8-byte Folded Spill
	lui	a1, 32
	addiw	a1, a1, 64
	add	t5, s3, a1
	add	a4, s10, a1
	add	a1, a1, a6
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	add	a5, s3, a0
	add	a3, s10, a0
	add	a0, a0, a6
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	s8, s3, a7
	add	s1, s10, a7
	add	a7, a7, a6
	sd	a7, 240(sp)                     # 8-byte Folded Spill
	add	a7, s3, t0
	add	t2, s10, t0
	add	t0, t0, a6
	sd	t0, 232(sp)                     # 8-byte Folded Spill
	add	t0, s3, t1
	add	t3, s10, t1
	add	t1, t1, a6
	sd	t1, 224(sp)                     # 8-byte Folded Spill
	add	t1, s3, t4
	add	t6, s10, t4
	add	t4, t4, a6
	sd	t4, 216(sp)                     # 8-byte Folded Spill
	add	a0, s3, ra
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	add	a0, s10, ra
	add	ra, ra, a6
	sd	ra, 208(sp)                     # 8-byte Folded Spill
	mv	ra, a0
	lui	a0, 256
	addiw	a0, a0, 64
	add	a1, s4, a0
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	add	a1, a6, a0
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	add	a0, a0, s3
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	add	a0, s4, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	add	a0, a6, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	add	a0, s3, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a0, s4, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	sd	a6, 272(sp)                     # 8-byte Folded Spill
	add	a6, a6, a1
	sd	a6, 144(sp)                     # 8-byte Folded Spill
	add	a0, s3, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	lui	s11, 1
	li	s0, 8
	sd	a2, 552(sp)                     # 8-byte Folded Spill
	sd	s2, 544(sp)                     # 8-byte Folded Spill
	sd	s5, 640(sp)                     # 8-byte Folded Spill
	sd	s6, 632(sp)                     # 8-byte Folded Spill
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
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #     Child Loop BB0_50 Depth 2
                                        #       Child Loop BB0_51 Depth 3
                                        #     Child Loop BB0_54 Depth 2
                                        #       Child Loop BB0_55 Depth 3
                                        #         Child Loop BB0_56 Depth 4
                                        #     Child Loop BB0_60 Depth 2
                                        #       Child Loop BB0_61 Depth 3
                                        #         Child Loop BB0_62 Depth 4
                                        #     Child Loop BB0_66 Depth 2
                                        #       Child Loop BB0_67 Depth 3
                                        #         Child Loop BB0_68 Depth 4
                                        #     Child Loop BB0_72 Depth 2
                                        #       Child Loop BB0_73 Depth 3
                                        #         Child Loop BB0_74 Depth 4
	sd	s0, 464(sp)                     # 8-byte Folded Spill
	slli	s0, s7, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	t4, a0, %pcrel_lo(.Lpcrel_hi4)
	add	s0, s0, t4
	flw	fa5, 0(s0)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	fld	fs1, %pcrel_lo(.Lpcrel_hi5)(a0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	sd	t4, 456(sp)                     # 8-byte Folded Spill
	sd	t5, 112(sp)                     # 8-byte Folded Spill
	sd	a4, 32(sp)                      # 8-byte Folded Spill
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	sd	s8, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 16(sp)                      # 8-byte Folded Spill
	sd	t2, 64(sp)                      # 8-byte Folded Spill
	sd	t0, 128(sp)                     # 8-byte Folded Spill
	sd	t3, 56(sp)                      # 8-byte Folded Spill
	sd	t1, 120(sp)                     # 8-byte Folded Spill
	sd	t6, 48(sp)                      # 8-byte Folded Spill
	sd	ra, 40(sp)                      # 8-byte Folded Spill
	bnez	a0, .LBB0_2
	j	.LBB0_78
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 4(s0)
	fdiv.s	fa4, fs0, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 128(s0)
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	bnez	a0, .LBB0_3
	j	.LBB0_79
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s7, 1
	flw	fa5, 8(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, t4
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_4
	j	.LBB0_80
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s7, 2
	flw	fa5, 12(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, t4
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_5
	j	.LBB0_81
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s7, 3
	flw	fa5, 16(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, t4
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_6
	j	.LBB0_82
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s7, 4
	flw	fa5, 20(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, t4
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_7
	j	.LBB0_83
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s7, 5
	flw	fa5, 24(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, t4
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_8
	j	.LBB0_84
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s4, 0(sp)                       # 8-byte Folded Spill
	addi	a0, s7, 6
	flw	fa5, 28(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, t4
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs1
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_9
	j	.LBB0_85
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	s2, 0
	sd	s7, 288(sp)                     # 8-byte Folded Spill
	addi	a0, s7, 7
	fdiv.s	fa5, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, t4
	fsw	fa5, 128(a0)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	s9, 72(sp)                      # 8-byte Folded Spill
	slli	s9, s9, 3
	sd	s9, 400(sp)                     # 8-byte Folded Spill
	ld	s4, 264(sp)                     # 8-byte Folded Reload
	mv	a1, t3
	mv	s0, t0
	mv	a2, t2
	mv	s5, s1
	mv	s6, s8
	mv	s7, a3
	mv	s8, a5
	mv	s9, a4
	sd	s3, 80(sp)                      # 8-byte Folded Spill
	mv	t2, s3
	sd	s10, 8(sp)                      # 8-byte Folded Spill
	mv	t3, s10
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
	sd	ra, 616(sp)                     # 8-byte Folded Spill
	mv	s10, ra
	sd	s4, 576(sp)                     # 8-byte Folded Spill
	sd	t6, 568(sp)                     # 8-byte Folded Spill
	mv	a4, t6
	sd	t1, 520(sp)                     # 8-byte Folded Spill
	mv	a5, t1
	sd	a1, 512(sp)                     # 8-byte Folded Spill
	mv	s1, a1
	sd	s0, 504(sp)                     # 8-byte Folded Spill
	sd	a2, 496(sp)                     # 8-byte Folded Spill
	mv	t6, a2
	sd	a7, 488(sp)                     # 8-byte Folded Spill
	mv	s3, a7
	sd	s5, 480(sp)                     # 8-byte Folded Spill
	sd	s6, 472(sp)                     # 8-byte Folded Spill
	sd	s7, 424(sp)                     # 8-byte Folded Spill
	sd	s8, 416(sp)                     # 8-byte Folded Spill
	sd	s9, 408(sp)                     # 8-byte Folded Spill
	mv	ra, t5
	mv	a6, t2
	mv	a7, t3
	ld	t0, 288(sp)                     # 8-byte Folded Reload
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
	slli	t1, t0, 2
	add	t1, t1, t4
	li	a2, 32
	mv	a1, a6
	mv	a0, a7
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 256(t1)
	addi	t4, a0, 64
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a1, 64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	a0, a0, 128
	addi	a2, a2, -1
	addi	a1, a1, 128
	bnez	a2, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	li	a0, 32
	mv	a1, s9
	mv	a2, ra
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a2, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	li	a0, 32
	mv	a1, s7
	mv	a2, s8
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a2, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_11 Depth=3
	li	a0, 32
	mv	a1, s5
	mv	a2, s6
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a2, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=3
	li	a0, 32
	mv	a1, t6
	mv	a2, s3
	ld	t4, 456(sp)                     # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a2, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_11 Depth=3
	li	a0, 32
	mv	a1, s1
	mv	a2, s0
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a2, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_22
# %bb.23:                               #   in Loop: Header=BB0_11 Depth=3
	li	a0, 32
	mv	a1, a4
	mv	a2, a5
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a2, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_11 Depth=3
	li	a0, 32
	mv	a1, s10
	mv	a2, s4
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a3, a2, -64
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 256(t1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=3
	addi	t0, t0, 1
	add	a7, a7, s11
	add	a6, a6, s11
	add	ra, ra, s11
	add	s9, s9, s11
	add	s8, s8, s11
	add	s7, s7, s11
	add	s6, s6, s11
	add	s5, s5, s11
	add	s3, s3, s11
	add	t6, t6, s11
	add	s0, s0, s11
	add	s1, s1, s11
	add	a5, a5, s11
	add	a4, a4, s11
	add	s4, s4, s11
	add	s10, s10, s11
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	bne	t0, a0, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	addiw	s2, s2, 1
	lui	a0, 256
	add	t3, t3, a0
	add	t2, t2, a0
	add	t5, t5, a0
	ld	s9, 408(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s8, 416(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s7, 424(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s6, 472(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s5, 480(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a7, 488(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a2, 496(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s0, 504(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a1, 512(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	t1, 520(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t6, 568(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s4, 576(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	ra, 616(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	li	a0, 4
	bne	s2, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	s2, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, zero
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	add	a0, a0, t4
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	s10, 264(sp)                    # 8-byte Folded Reload
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	ld	a4, 120(sp)                     # 8-byte Folded Reload
	ld	a5, 216(sp)                     # 8-byte Folded Reload
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	ld	t6, 88(sp)                      # 8-byte Folded Reload
	ld	s3, 232(sp)                     # 8-byte Folded Reload
	ld	s5, 96(sp)                      # 8-byte Folded Reload
	ld	s6, 240(sp)                     # 8-byte Folded Reload
	ld	s7, 104(sp)                     # 8-byte Folded Reload
	ld	s8, 248(sp)                     # 8-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	ld	t5, 256(sp)                     # 8-byte Folded Reload
	ld	t2, 272(sp)                     # 8-byte Folded Reload
	ld	t3, 80(sp)                      # 8-byte Folded Reload
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
	sd	s10, 616(sp)                    # 8-byte Folded Spill
	sd	s4, 576(sp)                     # 8-byte Folded Spill
	sd	a4, 568(sp)                     # 8-byte Folded Spill
	sd	a5, 520(sp)                     # 8-byte Folded Spill
	sd	s1, 512(sp)                     # 8-byte Folded Spill
	sd	s0, 504(sp)                     # 8-byte Folded Spill
	sd	t6, 496(sp)                     # 8-byte Folded Spill
	sd	s3, 488(sp)                     # 8-byte Folded Spill
	sd	s5, 480(sp)                     # 8-byte Folded Spill
	sd	s6, 472(sp)                     # 8-byte Folded Spill
	sd	s7, 424(sp)                     # 8-byte Folded Spill
	sd	s8, 416(sp)                     # 8-byte Folded Spill
	mv	s9, t4
	mv	ra, t5
	mv	a6, t2
	mv	a7, t3
	ld	t0, 288(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_32 Depth 4
                                        #         Child Loop BB0_34 Depth 4
                                        #         Child Loop BB0_36 Depth 4
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	t1, t0, 2
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	flw	fa4, 384(t1)
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a2, 32
	mv	a1, a6
	mv	a0, a7
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a3, a0, 64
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
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 64
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, 128
	addi	a2, a2, -1
	addi	a1, a1, 128
	bnez	a2, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	li	a0, 32
	mv	a1, s9
	mv	a2, ra
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a2, -64
	#APP
	vle32.v	v2, (a3)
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
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_34
# %bb.35:                               #   in Loop: Header=BB0_31 Depth=3
	li	a0, 32
	mv	a1, s7
	mv	a2, s8
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a2, -64
	#APP
	vle32.v	v2, (a3)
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
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_31 Depth=3
	li	a0, 32
	mv	a1, s5
	mv	a2, s6
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a2, -64
	#APP
	vle32.v	v2, (a3)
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
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_31 Depth=3
	li	a0, 32
	mv	a1, t6
	mv	a2, s3
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a2, -64
	#APP
	vle32.v	v2, (a3)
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
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_31 Depth=3
	li	a0, 32
	mv	a1, s1
	mv	a2, s0
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a2, -64
	#APP
	vle32.v	v2, (a3)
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
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_31 Depth=3
	li	a0, 32
	mv	a1, a4
	mv	a2, a5
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a2, -64
	#APP
	vle32.v	v2, (a3)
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
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_31 Depth=3
	li	a0, 32
	mv	a1, s10
	mv	a2, s4
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a3, a1, -64
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a2, -64
	#APP
	vle32.v	v2, (a3)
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
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 128
	addi	a1, a1, 128
	bnez	a0, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_31 Depth=3
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	t0, t0, 1
	add	a7, a7, s11
	add	a6, a6, s11
	add	ra, ra, s11
	add	s9, s9, s11
	add	s8, s8, s11
	add	s7, s7, s11
	add	s6, s6, s11
	add	s5, s5, s11
	add	s3, s3, s11
	add	t6, t6, s11
	add	s0, s0, s11
	add	s1, s1, s11
	add	a5, a5, s11
	add	a4, a4, s11
	add	s4, s4, s11
	fsw	fa4, 384(t1)
	add	s10, s10, s11
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	bne	t0, a0, .LBB0_31
# %bb.48:                               #   in Loop: Header=BB0_30 Depth=2
	addiw	s2, s2, 1
	lui	a0, 256
	add	t3, t3, a0
	add	t2, t2, a0
	add	t5, t5, a0
	add	t4, t4, a0
	ld	s8, 416(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s7, 424(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s6, 472(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s5, 480(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s3, 488(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	t6, 496(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s0, 504(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 512(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 520(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 568(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s4, 576(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s10, 616(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	li	a0, 4
	bne	s2, a0, .LBB0_30
# %bb.49:                               #   in Loop: Header=BB0_1 Depth=1
	sd	zero, 352(sp)                   # 8-byte Folded Spill
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a1, 0
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_51 Depth 3
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	ld	s1, 352(sp)                     # 8-byte Folded Reload
	addi	a0, s1, 1
	addi	a1, s1, 2
	addi	a2, s1, 3
	addi	a3, s1, 4
	addi	a4, s1, 5
	addi	a5, s1, 6
	addi	s1, s1, 7
	slli	a0, a0, 17
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 17
	sd	a1, 336(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 17
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	slli	a3, a3, 17
	sd	a3, 320(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 17
	sd	a4, 312(sp)                     # 8-byte Folded Spill
	slli	a5, a5, 17
	sd	a5, 304(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 17
	sd	s1, 296(sp)                     # 8-byte Folded Spill
	ld	a1, 288(sp)                     # 8-byte Folded Reload
.LBB0_51:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	sd	a1, 520(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a4, 520(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 2
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	slli	s0, s0, 17
.Lpcrel_hi6:
	auipc	s1, %pcrel_hi(DXnorm)
	ld	s9, 520(sp)                     # 8-byte Folded Reload
	slli	s9, s9, 12
	addiw	s10, s11, -1984
	addiw	a2, s11, -1856
	addiw	t2, s11, -1728
	addiw	t0, s11, -1600
	addiw	a6, s11, -1472
	addiw	t6, s11, -1344
	addiw	a5, s11, -1216
	addiw	a3, s11, -1088
	addiw	s2, s11, -960
	addiw	a7, s11, -832
	addiw	s4, s11, -704
	addiw	t1, s11, -576
	addiw	a0, s11, -448
	sd	a0, 616(sp)                     # 8-byte Folded Spill
	addiw	a0, s11, -320
	sd	a0, 576(sp)                     # 8-byte Folded Spill
	addiw	t3, s11, -192
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	addi	s3, s1, %pcrel_lo(.Lpcrel_hi6)
	flw	fa5, 512(a0)
	add	s8, s3, s0
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	add	s7, s3, a1
	ld	a4, 336(sp)                     # 8-byte Folded Reload
	add	a4, a4, s3
	ld	s1, 328(sp)                     # 8-byte Folded Reload
	add	s1, s1, s3
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	add	s0, s0, s3
	ld	ra, 312(sp)                     # 8-byte Folded Reload
	add	ra, ra, s3
	ld	s6, 304(sp)                     # 8-byte Folded Reload
	add	s6, s6, s3
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	add	s3, s3, a1
	add	s8, s8, s9
	add	s7, s7, s9
	add	a4, a4, s9
	add	s1, s1, s9
	add	s0, s0, s9
	add	ra, ra, s9
	add	s6, s6, s9
	add	s9, s9, s3
	addi	a1, s8, 64
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s8, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s5, 608(sp)                     # 8-byte Folded Reload
	add	a1, s8, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a2, 480(sp)                     # 8-byte Folded Spill
	add	a1, s8, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t5, 592(sp)                     # 8-byte Folded Reload
	add	a1, s8, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	t4, t2
	sd	t2, 472(sp)                     # 8-byte Folded Spill
	add	a1, s8, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	t2, t0
	sd	t0, 392(sp)                     # 8-byte Folded Spill
	add	a1, s8, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 560(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	t0, a6
	sd	a6, 376(sp)                     # 8-byte Folded Spill
	add	a1, s8, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s11, 368(sp)                    # 8-byte Folded Reload
	add	a1, s8, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a6, t6
	sd	t6, 488(sp)                     # 8-byte Folded Spill
	add	a1, s8, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 552(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a5, 384(sp)                     # 8-byte Folded Spill
	add	a1, s8, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 544(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a3, 400(sp)                     # 8-byte Folded Spill
	add	a1, s8, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	s2, 504(sp)                     # 8-byte Folded Spill
	add	a1, s8, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a7, 512(sp)                     # 8-byte Folded Spill
	add	a1, s8, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 448(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	lui	s3, 1
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	t1, 568(sp)                     # 8-byte Folded Spill
	add	a1, s8, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 584(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 432(sp)                     # 8-byte Folded Reload
	add	t6, t6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 536(sp)                     # 8-byte Folded Reload
	add	t6, t6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	sd	t3, 408(sp)                     # 8-byte Folded Spill
	add	a1, s8, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 528(sp)                     # 8-byte Folded Reload
	add	t6, t6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	addiw	s3, s3, -64
	add	s8, s8, s3
	sd	s3, 416(sp)                     # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	ld	t6, 552(sp)                     # 8-byte Folded Reload
	addi	a1, s7, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s7, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, s10
	mv	s8, s10
	sd	s10, 496(sp)                    # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a3, 600(sp)                     # 8-byte Folded Reload
	add	a1, s7, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a2, 624(sp)                     # 8-byte Folded Reload
	add	a1, s7, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	add	a1, s7, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s10, 544(sp)                    # 8-byte Folded Reload
	add	a1, s7, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t0, 448(sp)                     # 8-byte Folded Reload
	add	a1, s7, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, s4
	mv	t4, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t2, 440(sp)                     # 8-byte Folded Reload
	add	a1, s7, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 584(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a7, 432(sp)                     # 8-byte Folded Reload
	add	a1, s7, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a6, 536(sp)                     # 8-byte Folded Reload
	add	a1, s7, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 528(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	s7, s7, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	addi	a1, a4, 64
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t3, 480(sp)                     # 8-byte Folded Reload
	add	a1, a4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s8, 472(sp)                     # 8-byte Folded Reload
	add	a1, a4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	add	a1, a4, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t1, 376(sp)                     # 8-byte Folded Reload
	add	a1, a4, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a5, 488(sp)                     # 8-byte Folded Reload
	add	a1, a4, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s3, 384(sp)                     # 8-byte Folded Reload
	add	a1, a4, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s2, 400(sp)                     # 8-byte Folded Reload
	add	a1, a4, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 504(sp)                     # 8-byte Folded Reload
	add	a1, a4, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s4, 512(sp)                     # 8-byte Folded Reload
	add	a1, a4, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	s5, t0
	add	a1, a4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	t4, 424(sp)                     # 8-byte Folded Spill
	add	a1, a4, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a1, a4, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s11, 584(sp)                    # 8-byte Folded Reload
	add	a1, a4, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a3, 616(sp)                     # 8-byte Folded Reload
	add	a1, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t0, 576(sp)                     # 8-byte Folded Reload
	add	a1, a4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s7, 408(sp)                     # 8-byte Folded Reload
	add	a1, a4, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t5, 528(sp)                     # 8-byte Folded Reload
	add	a1, a4, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s10, 416(sp)                    # 8-byte Folded Reload
	add	a4, a4, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a1, s1, 64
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s1, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 496(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a4, 600(sp)                     # 8-byte Folded Reload
	add	a1, s1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 560(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t1, 368(sp)                     # 8-byte Folded Reload
	add	a1, s1, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a2, 552(sp)                     # 8-byte Folded Reload
	add	a1, s1, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s3, 544(sp)                     # 8-byte Folded Reload
	add	a1, s1, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, a7
	mv	s4, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s7
	mv	t6, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t5
	mv	s8, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	s5, s10
	add	s1, s1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a1, s0, 64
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s7, 608(sp)                     # 8-byte Folded Reload
	add	a1, s0, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a3, 496(sp)                     # 8-byte Folded Reload
	mv	s1, a2
	add	a1, s0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	add	a1, s0, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a2, 472(sp)                     # 8-byte Folded Reload
	add	a1, s0, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t4, 624(sp)                     # 8-byte Folded Reload
	add	a1, s0, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a7, 392(sp)                     # 8-byte Folded Reload
	add	a1, s0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t2, 560(sp)                     # 8-byte Folded Reload
	add	a1, s0, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a5, 376(sp)                     # 8-byte Folded Reload
	add	a1, s0, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t3, 488(sp)                     # 8-byte Folded Reload
	add	a1, s0, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t0, 384(sp)                     # 8-byte Folded Reload
	add	a1, s0, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 504(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 512(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t5, 448(sp)                     # 8-byte Folded Reload
	add	a1, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a6, 440(sp)                     # 8-byte Folded Reload
	add	a1, s0, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 568(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s1, 576(sp)                     # 8-byte Folded Reload
	add	a1, s0, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s10, 536(sp)                    # 8-byte Folded Reload
	add	a1, s0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	s0, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a1, ra, 64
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s7, 480(sp)                     # 8-byte Folded Reload
	add	a1, ra, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, a7
	mv	t4, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, t2
	mv	s8, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, a5
	mv	s3, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, t1
	mv	t2, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a4, 552(sp)                     # 8-byte Folded Reload
	add	a1, ra, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, t0
	mv	t1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s11, 544(sp)                    # 8-byte Folded Reload
	add	a1, ra, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s2
	mv	t0, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a7, 504(sp)                     # 8-byte Folded Reload
	add	a1, ra, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	add	a1, ra, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	s0, t5
	add	a1, ra, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a5, 424(sp)                     # 8-byte Folded Reload
	add	a1, ra, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a2, a6
	add	a1, ra, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a6, 568(sp)                     # 8-byte Folded Reload
	add	a1, ra, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t5, 584(sp)                     # 8-byte Folded Reload
	add	a1, ra, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s4, 616(sp)                     # 8-byte Folded Reload
	add	a1, ra, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s2, 432(sp)                     # 8-byte Folded Reload
	add	a1, ra, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a3, s10
	add	a1, ra, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s10, 528(sp)                    # 8-byte Folded Reload
	add	a1, ra, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	ra, ra, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	addi	a1, s6, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s6, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	ra, 496(sp)                     # 8-byte Folded Reload
	add	a1, s6, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s7, 472(sp)                     # 8-byte Folded Reload
	add	a1, s6, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	s6, s6, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	ld	s6, 632(sp)                     # 8-byte Folded Reload
	addi	a1, s9, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s9, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	s5, s9, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	ld	s5, 640(sp)                     # 8-byte Folded Reload
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 480(sp)                     # 8-byte Folded Reload
	add	t6, t6, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t5, s9, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t4, t4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	add	a1, s9, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t3, s9, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	add	a1, s9, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t2, 488(sp)                     # 8-byte Folded Reload
	add	t2, t2, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	add	a1, s9, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t1, t1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	add	a1, s9, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t0, t0, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	add	a1, s9, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a7, a7, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	add	a1, s9, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a6, s9, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	a1, s9, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a5, a5, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a1, s9, a2
	lui	s11, 1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a0, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	add	a0, a0, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a3, s9, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	add	a0, s9, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a2, s9, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a0, 536(sp)                     # 8-byte Folded Reload
	add	a0, a0, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s4, 408(sp)                     # 8-byte Folded Reload
	add	s4, s4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	add	a0, s9, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	s3, 416(sp)                     # 8-byte Folded Reload
	add	s3, s3, s9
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
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a2, 520(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	fsw	fa5, 512(a0)
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	mv	a1, a2
	beq	a2, a0, .LBB0_52
	j	.LBB0_51
.LBB0_52:                               #   in Loop: Header=BB0_50 Depth=2
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	a1, a0, .LBB0_53
	j	.LBB0_50
.LBB0_53:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	s4, 0(sp)                       # 8-byte Folded Reload
	mv	a6, s4
	ld	a7, 272(sp)                     # 8-byte Folded Reload
	ld	s3, 80(sp)                      # 8-byte Folded Reload
	mv	t0, s3
	ld	s7, 288(sp)                     # 8-byte Folded Reload
	mv	t1, s7
	ld	s10, 8(sp)                      # 8-byte Folded Reload
	lui	t4, 32
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	li	s9, 8
	lui	a3, 290816
.LBB0_54:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_55 Depth 3
                                        #         Child Loop BB0_56 Depth 4
	li	t2, 0
	slli	a5, t1, 2
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	mv	t3, a6
	mv	s2, a7
	mv	a4, t0
.LBB0_55:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_56 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, s2
	mv	a2, a4
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(a5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 512(a5)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 384(a5)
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
	flw	fa4, 512(a5)
	addi	s1, a1, 64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 384(a5)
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
	bnez	s0, .LBB0_56
# %bb.57:                               #   in Loop: Header=BB0_55 Depth=3
	addi	t2, t2, 1
	add	a4, a4, t4
	add	s2, s2, t4
	add	t3, t3, t4
	bne	t2, s9, .LBB0_55
# %bb.58:                               #   in Loop: Header=BB0_54 Depth=2
	addi	t1, t1, 1
	add	t0, t0, s11
	add	a7, a7, s11
	add	a6, a6, s11
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_54
# %bb.59:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 184(sp)                     # 8-byte Folded Reload
	ld	a7, 192(sp)                     # 8-byte Folded Reload
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	mv	t1, s7
	li	s9, 16
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_61 Depth 3
                                        #         Child Loop BB0_62 Depth 4
	slli	a4, t1, 2
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	li	t2, 8
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_61:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_60 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_62 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_60 Depth=2
                                        #       Parent Loop BB0_61 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -64
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa4, 512(a4)
	addi	s1, a1, -64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 384(a4)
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
	flw	fa4, 512(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 384(a4)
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
	bnez	s0, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_61 Depth=3
	addi	t2, t2, 1
	add	a5, a5, t4
	add	a3, a3, t4
	add	t3, t3, t4
	bne	t2, s9, .LBB0_61
# %bb.64:                               #   in Loop: Header=BB0_60 Depth=2
	addi	t1, t1, 1
	add	t0, t0, s11
	add	a7, a7, s11
	add	a6, a6, s11
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_60
# %bb.65:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 160(sp)                     # 8-byte Folded Reload
	ld	a7, 168(sp)                     # 8-byte Folded Reload
	ld	t0, 176(sp)                     # 8-byte Folded Reload
	mv	t1, s7
	li	s9, 24
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_67 Depth 3
                                        #         Child Loop BB0_68 Depth 4
	slli	a4, t1, 2
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	li	t2, 16
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_67:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_66 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_68 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_66 Depth=2
                                        #       Parent Loop BB0_67 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -64
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa4, 512(a4)
	addi	s1, a1, -64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 384(a4)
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
	flw	fa4, 512(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 384(a4)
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
	bnez	s0, .LBB0_68
# %bb.69:                               #   in Loop: Header=BB0_67 Depth=3
	addi	t2, t2, 1
	add	a5, a5, t4
	add	a3, a3, t4
	add	t3, t3, t4
	bne	t2, s9, .LBB0_67
# %bb.70:                               #   in Loop: Header=BB0_66 Depth=2
	addi	t1, t1, 1
	add	t0, t0, s11
	add	a7, a7, s11
	add	a6, a6, s11
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_66
# %bb.71:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 136(sp)                     # 8-byte Folded Reload
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	ld	t0, 152(sp)                     # 8-byte Folded Reload
	mv	t1, s7
	li	s9, 32
.LBB0_72:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_73 Depth 3
                                        #         Child Loop BB0_74 Depth 4
	slli	a4, t1, 2
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	li	t2, 24
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_73:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_72 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_74 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_74:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_72 Depth=2
                                        #       Parent Loop BB0_73 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -64
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa4, 512(a4)
	addi	s1, a1, -64
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	flw	fa4, 384(a4)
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
	flw	fa4, 512(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa4, 384(a4)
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
	bnez	s0, .LBB0_74
# %bb.75:                               #   in Loop: Header=BB0_73 Depth=3
	addi	t2, t2, 1
	add	a5, a5, t4
	add	a3, a3, t4
	add	t3, t3, t4
	bne	t2, s9, .LBB0_73
# %bb.76:                               #   in Loop: Header=BB0_72 Depth=2
	addi	t1, t1, 1
	add	t0, t0, s11
	add	a7, a7, s11
	add	a6, a6, s11
	ld	s0, 464(sp)                     # 8-byte Folded Reload
	bne	t1, s0, .LBB0_72
# %bb.77:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	addi	s9, s9, 1
	addi	s7, s7, 8
	addi	s0, s0, 8
	lui	a1, 8
	add	s10, s10, a1
	add	s3, s3, a1
	add	t5, t5, a1
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	add	a4, a4, a1
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	add	a5, a5, a1
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a3, a3, a1
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	add	s8, s8, a1
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	add	a7, a7, a1
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	add	t2, t2, a1
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	add	t0, t0, a1
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	add	t3, t3, a1
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	add	t1, t1, a1
	add	t6, t6, a1
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	add	ra, ra, a1
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 272(sp)                     # 8-byte Folded Spill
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
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	add	s4, s4, a1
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
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	s9, a0, .LBB0_86
	j	.LBB0_1
.LBB0_78:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, a7
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	mv	a7, s1
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_2
.LBB0_79:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_80:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_4
.LBB0_81:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_5
.LBB0_82:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_83:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_7
.LBB0_84:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_8
.LBB0_85:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t5
	mv	s4, a4
	mv	s5, a5
	mv	s6, a3
	call	sqrtf
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	t6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t2, 64(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	mv	a3, s6
	mv	a5, s5
	mv	a4, s4
	mv	t5, s0
	j	.LBB0_9
.LBB0_86:
	ld	ra, 760(sp)                     # 8-byte Folded Reload
	ld	s0, 752(sp)                     # 8-byte Folded Reload
	ld	s1, 744(sp)                     # 8-byte Folded Reload
	ld	s2, 736(sp)                     # 8-byte Folded Reload
	ld	s3, 728(sp)                     # 8-byte Folded Reload
	ld	s4, 720(sp)                     # 8-byte Folded Reload
	ld	s5, 712(sp)                     # 8-byte Folded Reload
	ld	s6, 704(sp)                     # 8-byte Folded Reload
	ld	s7, 696(sp)                     # 8-byte Folded Reload
	ld	s8, 688(sp)                     # 8-byte Folded Reload
	ld	s9, 680(sp)                     # 8-byte Folded Reload
	ld	s10, 672(sp)                    # 8-byte Folded Reload
	ld	s11, 664(sp)                    # 8-byte Folded Reload
	fld	fs0, 656(sp)                    # 8-byte Folded Reload
	fld	fs1, 648(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 768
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

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	128
	.size	DG, 128

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	128
	.size	DB, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	640
	.size	.L_MergedGlobals, 640

	.globl	bn_var
.set bn_var, .L_MergedGlobals
	.size	bn_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+128
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+256
	.size	bn_gamma, 128
	.globl	S2
.set S2, .L_MergedGlobals+384
	.size	S2, 128
	.globl	S1
.set S1, .L_MergedGlobals+512
	.size	S1, 128
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym DY
	.addrsig_sym DXnorm
	.addrsig_sym Xnorm
	.addrsig_sym DX
	.addrsig_sym .L_MergedGlobals
