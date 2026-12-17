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
	addi	sp, sp, -1072
	sd	ra, 1064(sp)                    # 8-byte Folded Spill
	sd	s0, 1056(sp)                    # 8-byte Folded Spill
	sd	s1, 1048(sp)                    # 8-byte Folded Spill
	sd	s2, 1040(sp)                    # 8-byte Folded Spill
	sd	s3, 1032(sp)                    # 8-byte Folded Spill
	sd	s4, 1024(sp)                    # 8-byte Folded Spill
	sd	s5, 1016(sp)                    # 8-byte Folded Spill
	sd	s6, 1008(sp)                    # 8-byte Folded Spill
	sd	s7, 1000(sp)                    # 8-byte Folded Spill
	sd	s8, 992(sp)                     # 8-byte Folded Spill
	sd	s9, 984(sp)                     # 8-byte Folded Spill
	sd	s10, 976(sp)                    # 8-byte Folded Spill
	sd	s11, 968(sp)                    # 8-byte Folded Spill
	fsd	fs0, 960(sp)                    # 8-byte Folded Spill
	fsd	fs1, 952(sp)                    # 8-byte Folded Spill
	fsd	fs2, 944(sp)                    # 8-byte Folded Spill
	fsd	fs3, 936(sp)                    # 8-byte Folded Spill
	sd	zero, 392(sp)                   # 8-byte Folded Spill
	li	s2, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DY)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Xnorm)
	lui	a6, 2
	lui	a7, 3
	lui	t0, 4
	lui	t1, 5
	lui	t2, 6
	lui	t3, 7
	lui	t4, 8
	lui	t5, 9
	lui	t6, 10
	lui	s1, 11
	lui	s3, 12
	lui	s4, 13
	lui	s5, 14
	lui	s6, 15
	lui	s7, 16
	lui	s8, 17
	lui	s9, 18
	lui	s10, 19
	lui	s11, 20
	lui	ra, 21
	lui	a4, 260096
	fmv.w.x	fs0, a4
	lui	a4, 290816
	fmv.w.x	fs1, a4
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(DX)
	fmv.w.x	fs2, zero
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a0, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a1, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi3)
	add	a6, a6, s0
	sd	a6, 376(sp)                     # 8-byte Folded Spill
	add	a7, a7, s0
	sd	a7, 368(sp)                     # 8-byte Folded Spill
	add	t0, t0, s0
	sd	t0, 360(sp)                     # 8-byte Folded Spill
	add	t1, t1, s0
	sd	t1, 352(sp)                     # 8-byte Folded Spill
	add	t2, t2, s0
	sd	t2, 344(sp)                     # 8-byte Folded Spill
	add	t3, t3, s0
	sd	t3, 336(sp)                     # 8-byte Folded Spill
	add	t4, t4, s0
	sd	t4, 328(sp)                     # 8-byte Folded Spill
	add	t5, t5, s0
	sd	t5, 320(sp)                     # 8-byte Folded Spill
	add	t6, t6, s0
	sd	t6, 312(sp)                     # 8-byte Folded Spill
	add	s1, s1, s0
	sd	s1, 304(sp)                     # 8-byte Folded Spill
	mv	t5, a0
	add	s3, s3, s0
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	add	s4, s4, s0
	sd	s4, 288(sp)                     # 8-byte Folded Spill
	add	s5, s5, s0
	sd	s5, 280(sp)                     # 8-byte Folded Spill
	add	s6, s6, s0
	sd	s6, 272(sp)                     # 8-byte Folded Spill
	add	s7, s7, s0
	sd	s7, 264(sp)                     # 8-byte Folded Spill
	add	s8, s8, s0
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	add	s9, s9, s0
	sd	s9, 248(sp)                     # 8-byte Folded Spill
	add	s10, s10, s0
	sd	s10, 240(sp)                    # 8-byte Folded Spill
	add	s11, s11, s0
	sd	s11, 232(sp)                    # 8-byte Folded Spill
	li	s11, 0
	add	ra, ra, s0
	sd	ra, 224(sp)                     # 8-byte Folded Spill
	lui	a3, 22
	add	a3, a3, s0
	sd	a3, 216(sp)                     # 8-byte Folded Spill
	lui	a0, 23
	add	a0, a0, s0
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	lui	a0, 24
	add	a0, a0, s0
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	lui	a0, 25
	add	a0, a0, s0
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	lui	a0, 26
	add	a0, a0, s0
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	lui	a0, 27
	add	a0, a0, s0
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	lui	a0, 28
	add	a0, a0, s0
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	lui	a0, 29
	add	a0, a0, s0
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	a0, 30
	add	a0, a0, s0
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	lui	a0, 31
	add	a0, a0, s0
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	lui	a0, 64
	add	a3, s0, a0
	sd	a3, 512(sp)                     # 8-byte Folded Spill
	add	s3, t5, a0
	add	a3, a1, a0
	sd	a3, 448(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	lui	a0, 96
	add	a3, s0, a0
	sd	a3, 504(sp)                     # 8-byte Folded Spill
	add	s4, t5, a0
	add	a3, a1, a0
	sd	a3, 440(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	lui	a0, 128
	add	a3, s0, a0
	sd	a3, 496(sp)                     # 8-byte Folded Spill
	add	s5, t5, a0
	add	a3, a1, a0
	sd	a3, 432(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	lui	a0, 160
	add	a3, s0, a0
	sd	a3, 488(sp)                     # 8-byte Folded Spill
	add	s6, t5, a0
	add	a3, a1, a0
	sd	a3, 424(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	lui	a0, 192
	add	a3, s0, a0
	sd	a3, 480(sp)                     # 8-byte Folded Spill
	add	s8, t5, a0
	add	a3, a1, a0
	sd	a3, 416(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	lui	a0, 224
	add	a3, s0, a0
	sd	a3, 472(sp)                     # 8-byte Folded Spill
	add	s1, t5, a0
	add	a3, a1, a0
	sd	a3, 408(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	lui	a0, 32
	lui	s9, 1
	li	a3, 8
	sd	a3, 856(sp)                     # 8-byte Folded Spill
	li	s7, 128
	add	a3, s0, a0
	sd	a3, 464(sp)                     # 8-byte Folded Spill
	add	s10, t5, a0
	sd	a1, 456(sp)                     # 8-byte Folded Spill
	add	a1, a1, a0
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	sd	s0, 520(sp)                     # 8-byte Folded Spill
	add	s0, s0, s9
	sd	s0, 88(sp)                      # 8-byte Folded Spill
	sd	a4, 384(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 80(sp)                      # 8-byte Folded Spill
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
                                        #         Child Loop BB0_52 Depth 4
                                        #     Child Loop BB0_56 Depth 2
                                        #       Child Loop BB0_57 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
                                        #         Child Loop BB0_72 Depth 4
	slli	s0, s2, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	a6, a0, %pcrel_lo(.Lpcrel_hi4)
	add	s0, s0, a6
	flw	fa5, 0(s0)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	fld	fs3, %pcrel_lo(.Lpcrel_hi5)(a0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	sd	s2, 792(sp)                     # 8-byte Folded Spill
	sd	a6, 848(sp)                     # 8-byte Folded Spill
	bnez	a0, .LBB0_2
	j	.LBB0_76
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 4(s0)
	fdiv.s	fa4, fs0, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 128(s0)
	bnez	a0, .LBB0_3
	j	.LBB0_77
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s2, 1
	flw	fa5, 8(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, a6
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_4
	j	.LBB0_78
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s2, 2
	flw	fa5, 12(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, a6
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_5
	j	.LBB0_79
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s2, 3
	flw	fa5, 16(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, a6
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_6
	j	.LBB0_80
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s2, 4
	flw	fa5, 20(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, a6
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_7
	j	.LBB0_81
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s2, 5
	flw	fa5, 24(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, a6
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_8
	j	.LBB0_82
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s2, 6
	flw	fa5, 28(s0)
	fdiv.s	fa4, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, a6
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_9
	j	.LBB0_83
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	addi	a0, s2, 7
	fdiv.s	fa5, fs0, fa0
	slli	a0, a0, 2
	add	a0, a0, a6
	fsw	fa5, 128(a0)
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	sd	s11, 72(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 3
	sd	s11, 808(sp)                    # 8-byte Folded Spill
	sd	s1, 16(sp)                      # 8-byte Folded Spill
	mv	a7, s1
	ld	t0, 472(sp)                     # 8-byte Folded Reload
	sd	s8, 24(sp)                      # 8-byte Folded Spill
	mv	t1, s8
	ld	a5, 480(sp)                     # 8-byte Folded Reload
	sd	s6, 32(sp)                      # 8-byte Folded Spill
	mv	s1, s6
	ld	s0, 488(sp)                     # 8-byte Folded Reload
	sd	s5, 40(sp)                      # 8-byte Folded Spill
	ld	a3, 496(sp)                     # 8-byte Folded Reload
	sd	s4, 48(sp)                      # 8-byte Folded Spill
	ld	a4, 504(sp)                     # 8-byte Folded Reload
	sd	s3, 56(sp)                      # 8-byte Folded Spill
	mv	a2, s3
	ld	s6, 512(sp)                     # 8-byte Folded Reload
	sd	s10, 8(sp)                      # 8-byte Folded Spill
	mv	t2, s10
	ld	t3, 464(sp)                     # 8-byte Folded Reload
	ld	t4, 520(sp)                     # 8-byte Folded Reload
	sd	t5, 64(sp)                      # 8-byte Folded Spill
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
	sd	a1, 928(sp)                     # 8-byte Folded Spill
	sd	a7, 920(sp)                     # 8-byte Folded Spill
	sd	t0, 912(sp)                     # 8-byte Folded Spill
	sd	t1, 904(sp)                     # 8-byte Folded Spill
	sd	a5, 896(sp)                     # 8-byte Folded Spill
	sd	s1, 888(sp)                     # 8-byte Folded Spill
	sd	s0, 880(sp)                     # 8-byte Folded Spill
	sd	s5, 872(sp)                     # 8-byte Folded Spill
	mv	a1, s5
	sd	a3, 864(sp)                     # 8-byte Folded Spill
	mv	a0, a3
	sd	s4, 840(sp)                     # 8-byte Folded Spill
	mv	s3, s4
	sd	a4, 832(sp)                     # 8-byte Folded Spill
	mv	s4, a4
	sd	a2, 824(sp)                     # 8-byte Folded Spill
	mv	s5, a2
	sd	s6, 816(sp)                     # 8-byte Folded Spill
	mv	s8, t2
	mv	s10, t3
	mv	s11, t4
	mv	ra, t5
	mv	t6, s2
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
	slli	s2, t6, 2
	add	s2, s2, a6
	li	a6, 32
	mv	a2, s11
	mv	a3, ra
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a2), s7
	#NO_APP
	add	a3, a3, s9
	addi	a6, a6, -1
	add	a2, a2, s9
	bnez	a6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, s8
	mv	a4, s10
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s7
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, s5
	mv	a4, s6
	ld	a6, 848(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s7
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, s3
	mv	a4, s4
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s7
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, a1
	mv	a4, a0
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s7
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, s1
	mv	a4, s0
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s7
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_22
# %bb.23:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, t1
	mv	a4, a5
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s7
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, a7
	mv	a4, t0
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s7
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=3
	addi	t6, t6, 1
	addi	ra, ra, 4
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s8, s8, 4
	addi	s6, s6, 4
	addi	s5, s5, 4
	addi	s4, s4, 4
	addi	s3, s3, 4
	addi	a0, a0, 4
	addi	a1, a1, 4
	addi	s0, s0, 4
	addi	s1, s1, 4
	addi	a5, a5, 4
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	ld	a2, 856(sp)                     # 8-byte Folded Reload
	bne	t6, a2, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 928(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t5, t5, a0
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	ld	s6, 816(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	a2, 824(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a4, 832(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s4, 840(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	a3, 864(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s5, 872(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s0, 880(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 888(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 896(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	t1, 904(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 912(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 920(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	li	a0, 4
	bne	a1, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	ld	a0, 808(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	#APP
	vfmv.v.f	v1, fs2
	#NO_APP
	add	a0, a0, a6
	sd	a0, 808(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a7, 472(sp)                     # 8-byte Folded Reload
	ld	t0, 408(sp)                     # 8-byte Folded Reload
	ld	t1, 480(sp)                     # 8-byte Folded Reload
	ld	a5, 416(sp)                     # 8-byte Folded Reload
	ld	s1, 488(sp)                     # 8-byte Folded Reload
	ld	s0, 424(sp)                     # 8-byte Folded Reload
	ld	a3, 496(sp)                     # 8-byte Folded Reload
	ld	a4, 432(sp)                     # 8-byte Folded Reload
	ld	s3, 504(sp)                     # 8-byte Folded Reload
	ld	s4, 440(sp)                     # 8-byte Folded Reload
	ld	s5, 512(sp)                     # 8-byte Folded Reload
	ld	s6, 448(sp)                     # 8-byte Folded Reload
	ld	t2, 464(sp)                     # 8-byte Folded Reload
	ld	t3, 400(sp)                     # 8-byte Folded Reload
	ld	t4, 456(sp)                     # 8-byte Folded Reload
	ld	t5, 520(sp)                     # 8-byte Folded Reload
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
	sd	a1, 928(sp)                     # 8-byte Folded Spill
	sd	a7, 920(sp)                     # 8-byte Folded Spill
	sd	t0, 912(sp)                     # 8-byte Folded Spill
	sd	t1, 904(sp)                     # 8-byte Folded Spill
	sd	a5, 896(sp)                     # 8-byte Folded Spill
	sd	s1, 888(sp)                     # 8-byte Folded Spill
	sd	s0, 880(sp)                     # 8-byte Folded Spill
	sd	a3, 872(sp)                     # 8-byte Folded Spill
	mv	a1, a3
	sd	a4, 864(sp)                     # 8-byte Folded Spill
	mv	a0, a4
	sd	s3, 840(sp)                     # 8-byte Folded Spill
	sd	s4, 832(sp)                     # 8-byte Folded Spill
	sd	s5, 824(sp)                     # 8-byte Folded Spill
	sd	s6, 816(sp)                     # 8-byte Folded Spill
	mv	s8, t2
	mv	s10, t3
	mv	s11, t4
	mv	ra, t5
	mv	t6, s2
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
	slli	s2, t6, 2
	add	s2, s2, a6
	flw	fa5, 384(s2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a6, 32
	#APP
	vsetvli	zero, a6, e32, m1, ta, ma
	#NO_APP
	mv	a2, s11
	mv	a3, ra
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	add	a3, a3, s9
	addi	a6, a6, -1
	add	a2, a2, s9
	bnez	a6, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	li	a2, 32
	mv	a3, s8
	mv	a4, s10
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_34
# %bb.35:                               #   in Loop: Header=BB0_31 Depth=3
	li	a2, 32
	mv	a3, s5
	mv	a4, s6
	ld	a6, 848(sp)                     # 8-byte Folded Reload
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_31 Depth=3
	li	a2, 32
	mv	a3, s3
	mv	a4, s4
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_31 Depth=3
	li	a2, 32
	mv	a3, a1
	mv	a4, a0
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_31 Depth=3
	li	a2, 32
	mv	a3, s1
	mv	a4, s0
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_31 Depth=3
	li	a2, 32
	mv	a3, t1
	mv	a4, a5
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_31 Depth=3
	li	a2, 32
	mv	a3, a7
	mv	a4, t0
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s7
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_31 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	t6, t6, 1
	addi	ra, ra, 4
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s8, s8, 4
	addi	s6, s6, 4
	addi	s5, s5, 4
	addi	s4, s4, 4
	addi	s3, s3, 4
	addi	a0, a0, 4
	addi	a1, a1, 4
	addi	s0, s0, 4
	addi	s1, s1, 4
	addi	a5, a5, 4
	addi	t1, t1, 4
	addi	t0, t0, 4
	fsw	fa5, 384(s2)
	addi	a7, a7, 4
	ld	a2, 856(sp)                     # 8-byte Folded Reload
	bne	t6, a2, .LBB0_31
# %bb.48:                               #   in Loop: Header=BB0_30 Depth=2
	ld	a1, 928(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t5, t5, a0
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	ld	s6, 816(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s5, 824(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s4, 832(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s3, 840(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a4, 864(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 872(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s0, 880(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 888(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 896(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	t1, 904(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 912(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 920(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	li	a0, 4
	bne	a1, a0, .LBB0_30
# %bb.49:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fs2
	#NO_APP
	ld	a0, 808(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	ld	a4, 152(sp)                     # 8-byte Folded Reload
	ld	a5, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 168(sp)                     # 8-byte Folded Reload
	ld	s0, 176(sp)                     # 8-byte Folded Reload
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	ld	a7, 200(sp)                     # 8-byte Folded Reload
	ld	t0, 208(sp)                     # 8-byte Folded Reload
	ld	t1, 216(sp)                     # 8-byte Folded Reload
	ld	s11, 224(sp)                    # 8-byte Folded Reload
	ld	s5, 232(sp)                     # 8-byte Folded Reload
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s3, 248(sp)                     # 8-byte Folded Reload
	ld	ra, 256(sp)                     # 8-byte Folded Reload
	ld	t4, 264(sp)                     # 8-byte Folded Reload
	ld	t5, 272(sp)                     # 8-byte Folded Reload
	ld	s8, 280(sp)                     # 8-byte Folded Reload
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	sd	a0, 784(sp)                     # 8-byte Folded Spill
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	sd	a0, 776(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	sd	a0, 768(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	sd	a0, 760(sp)                     # 8-byte Folded Spill
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	sd	a0, 752(sp)                     # 8-byte Folded Spill
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	sd	a0, 744(sp)                     # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	sd	a0, 736(sp)                     # 8-byte Folded Spill
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	sd	a0, 728(sp)                     # 8-byte Folded Spill
	ld	s4, 360(sp)                     # 8-byte Folded Reload
	ld	s2, 368(sp)                     # 8-byte Folded Reload
	ld	t6, 376(sp)                     # 8-byte Folded Reload
	ld	t3, 88(sp)                      # 8-byte Folded Reload
	ld	t2, 392(sp)                     # 8-byte Folded Reload
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
	sd	a6, 720(sp)                     # 8-byte Folded Spill
	sd	a3, 712(sp)                     # 8-byte Folded Spill
	sd	a3, 888(sp)                     # 8-byte Folded Spill
	sd	a4, 704(sp)                     # 8-byte Folded Spill
	sd	a4, 928(sp)                     # 8-byte Folded Spill
	sd	a5, 696(sp)                     # 8-byte Folded Spill
	sd	a5, 920(sp)                     # 8-byte Folded Spill
	sd	s1, 688(sp)                     # 8-byte Folded Spill
	sd	s1, 912(sp)                     # 8-byte Folded Spill
	sd	s0, 680(sp)                     # 8-byte Folded Spill
	sd	s0, 904(sp)                     # 8-byte Folded Spill
	sd	a2, 672(sp)                     # 8-byte Folded Spill
	sd	a2, 896(sp)                     # 8-byte Folded Spill
	sd	a1, 664(sp)                     # 8-byte Folded Spill
	sd	a1, 840(sp)                     # 8-byte Folded Spill
	sd	a7, 656(sp)                     # 8-byte Folded Spill
	sd	t0, 648(sp)                     # 8-byte Folded Spill
	sd	t1, 640(sp)                     # 8-byte Folded Spill
	sd	s11, 632(sp)                    # 8-byte Folded Spill
	mv	a6, s11
	sd	s5, 624(sp)                     # 8-byte Folded Spill
	mv	a0, t2
	mv	t2, s5
	sd	s10, 616(sp)                    # 8-byte Folded Spill
	mv	a2, t3
	mv	t3, s10
	sd	s3, 608(sp)                     # 8-byte Folded Spill
	sd	ra, 600(sp)                     # 8-byte Folded Spill
	mv	s0, ra
	sd	t4, 592(sp)                     # 8-byte Folded Spill
	mv	s1, t6
	mv	t6, t4
	sd	t5, 584(sp)                     # 8-byte Folded Spill
	mv	a3, s2
	mv	s2, t5
	sd	s8, 576(sp)                     # 8-byte Folded Spill
	sd	s6, 568(sp)                     # 8-byte Folded Spill
	mv	a5, s4
	mv	s4, s6
	ld	s11, 784(sp)                    # 8-byte Folded Reload
	ld	s5, 776(sp)                     # 8-byte Folded Reload
	ld	s10, 768(sp)                    # 8-byte Folded Reload
	ld	a1, 760(sp)                     # 8-byte Folded Reload
	ld	s6, 752(sp)                     # 8-byte Folded Reload
	ld	t5, 744(sp)                     # 8-byte Folded Reload
	ld	t4, 736(sp)                     # 8-byte Folded Reload
	ld	a4, 728(sp)                     # 8-byte Folded Reload
	sd	a5, 560(sp)                     # 8-byte Folded Spill
	sd	a3, 552(sp)                     # 8-byte Folded Spill
	sd	a3, 832(sp)                     # 8-byte Folded Spill
	sd	s1, 544(sp)                     # 8-byte Folded Spill
	sd	a2, 536(sp)                     # 8-byte Folded Spill
	sd	a2, 824(sp)                     # 8-byte Folded Spill
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	ld	ra, 792(sp)                     # 8-byte Folded Reload
.LBB0_51:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_52 Depth 4
	sd	s3, 864(sp)                     # 8-byte Folded Spill
	sd	s0, 872(sp)                     # 8-byte Folded Spill
	sd	s8, 880(sp)                     # 8-byte Folded Spill
	li	s8, 0
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	sd	ra, 808(sp)                     # 8-byte Folded Spill
	slli	a2, ra, 2
	ld	a3, 848(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 800(sp)                     # 8-byte Folded Spill
	flw	fa5, 512(a2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a2, 32
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(DXnorm)
	addi	ra, a2, %pcrel_lo(.Lpcrel_hi6)
	sd	a0, 816(sp)                     # 8-byte Folded Spill
	add	ra, ra, a0
	li	s3, 8
	ld	a0, 840(sp)                     # 8-byte Folded Reload
	ld	a3, 832(sp)                     # 8-byte Folded Reload
	ld	s0, 824(sp)                     # 8-byte Folded Reload
.LBB0_52:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a2, ra, s8
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, a5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, a4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, t4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, t5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s10, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s11, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 880(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, s2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, t6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 872(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 864(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, t3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, t2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, a6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, t1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, t0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, a7, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	add	a2, a0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 896(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 904(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 912(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 920(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	ld	a2, 928(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	ld	a2, 888(sp)                     # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vlse32.v	v1, (a2), s7
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s3, s3, -1
	lui	a2, 32
	add	s8, s8, a2
	bnez	s3, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a2, 800(sp)                     # 8-byte Folded Reload
	fsw	fa5, 512(a2)
	ld	ra, 808(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 1
	ld	s3, 816(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 4
	addi	s0, s0, 4
	sd	s0, 824(sp)                     # 8-byte Folded Spill
	addi	s1, s1, 4
	addi	a3, a3, 4
	sd	a3, 832(sp)                     # 8-byte Folded Spill
	addi	a5, a5, 4
	addi	a4, a4, 4
	addi	t4, t4, 4
	addi	t5, t5, 4
	addi	s6, s6, 4
	addi	a1, a1, 4
	addi	s10, s10, 4
	addi	s5, s5, 4
	addi	s11, s11, 4
	addi	s4, s4, 4
	ld	s8, 880(sp)                     # 8-byte Folded Reload
	addi	s8, s8, 4
	addi	s2, s2, 4
	addi	t6, t6, 4
	ld	s0, 872(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 4
	ld	a3, 864(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 4
	addi	t3, t3, 4
	addi	t2, t2, 4
	addi	a6, a6, 4
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a0, a0, 4
	sd	a0, 840(sp)                     # 8-byte Folded Spill
	ld	a0, 896(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 896(sp)                     # 8-byte Folded Spill
	ld	a0, 904(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 904(sp)                     # 8-byte Folded Spill
	ld	a0, 912(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 912(sp)                     # 8-byte Folded Spill
	ld	a0, 920(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 920(sp)                     # 8-byte Folded Spill
	ld	a0, 928(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 928(sp)                     # 8-byte Folded Spill
	ld	a0, 888(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 888(sp)                     # 8-byte Folded Spill
	mv	a0, s3
	ld	a2, 856(sp)                     # 8-byte Folded Reload
	mv	s3, a3
	bne	ra, a2, .LBB0_51
# %bb.54:                               #   in Loop: Header=BB0_50 Depth=2
	ld	a6, 720(sp)                     # 8-byte Folded Reload
	addiw	a6, a6, 1
	lui	a0, 256
	ld	t2, 528(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t3, 536(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t6, 544(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s2, 552(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	s4, 560(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	a1, 728(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 728(sp)                     # 8-byte Folded Spill
	ld	a1, 736(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 736(sp)                     # 8-byte Folded Spill
	ld	a1, 744(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 744(sp)                     # 8-byte Folded Spill
	ld	a1, 752(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 752(sp)                     # 8-byte Folded Spill
	ld	a1, 760(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 760(sp)                     # 8-byte Folded Spill
	ld	a1, 768(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 768(sp)                     # 8-byte Folded Spill
	ld	a1, 776(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 776(sp)                     # 8-byte Folded Spill
	ld	a1, 784(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 784(sp)                     # 8-byte Folded Spill
	ld	s6, 568(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s8, 576(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	t5, 584(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 592(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	ra, 600(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s3, 608(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s10, 616(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s5, 624(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s11, 632(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	t1, 640(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 648(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 656(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a1, 664(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a2, 672(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s0, 680(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 688(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 696(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 704(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 712(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	li	a0, 4
	bne	a6, a0, .LBB0_50
# %bb.55:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a3, 472(sp)                     # 8-byte Folded Reload
	ld	a4, 408(sp)                     # 8-byte Folded Reload
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	ld	t1, 480(sp)                     # 8-byte Folded Reload
	ld	s11, 416(sp)                    # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 488(sp)                     # 8-byte Folded Reload
	ld	t2, 424(sp)                     # 8-byte Folded Reload
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	ld	t4, 496(sp)                     # 8-byte Folded Reload
	ld	t5, 432(sp)                     # 8-byte Folded Reload
	ld	s0, 792(sp)                     # 8-byte Folded Reload
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	ld	a6, 504(sp)                     # 8-byte Folded Reload
	ld	a7, 440(sp)                     # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	s2, 512(sp)                     # 8-byte Folded Reload
	ld	s4, 448(sp)                     # 8-byte Folded Reload
	ld	s8, 136(sp)                     # 8-byte Folded Reload
	ld	s6, 464(sp)                     # 8-byte Folded Reload
	ld	s3, 400(sp)                     # 8-byte Folded Reload
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	ld	s10, 384(sp)                    # 8-byte Folded Reload
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	sd	a0, 888(sp)                     # 8-byte Folded Spill
	ld	s1, 520(sp)                     # 8-byte Folded Reload
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_57 Depth 3
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
                                        #         Child Loop BB0_72 Depth 4
	sd	s1, 880(sp)                     # 8-byte Folded Spill
	sd	a1, 872(sp)                     # 8-byte Folded Spill
	sd	a3, 864(sp)                     # 8-byte Folded Spill
	mv	s1, a3
	sd	a4, 840(sp)                     # 8-byte Folded Spill
	mv	a3, s0
	mv	s0, a4
	sd	a5, 832(sp)                     # 8-byte Folded Spill
	mv	a0, a5
	sd	t1, 824(sp)                     # 8-byte Folded Spill
	sd	s11, 816(sp)                    # 8-byte Folded Spill
	sd	s11, 928(sp)                    # 8-byte Folded Spill
	sd	t6, 808(sp)                     # 8-byte Folded Spill
	sd	t6, 920(sp)                     # 8-byte Folded Spill
	sd	ra, 800(sp)                     # 8-byte Folded Spill
	sd	ra, 912(sp)                     # 8-byte Folded Spill
	sd	t2, 784(sp)                     # 8-byte Folded Spill
	sd	t2, 904(sp)                     # 8-byte Folded Spill
	sd	t3, 776(sp)                     # 8-byte Folded Spill
	sd	t4, 768(sp)                     # 8-byte Folded Spill
	sd	t5, 760(sp)                     # 8-byte Folded Spill
	sd	a2, 752(sp)                     # 8-byte Folded Spill
	mv	t6, a2
	sd	a6, 744(sp)                     # 8-byte Folded Spill
	mv	ra, a6
	sd	a7, 736(sp)                     # 8-byte Folded Spill
	mv	t2, a7
	sd	t0, 728(sp)                     # 8-byte Folded Spill
	mv	a1, t0
	sd	s2, 720(sp)                     # 8-byte Folded Spill
	sd	s4, 712(sp)                     # 8-byte Folded Spill
	sd	s8, 704(sp)                     # 8-byte Folded Spill
	sd	s6, 696(sp)                     # 8-byte Folded Spill
	sd	s3, 688(sp)                     # 8-byte Folded Spill
	mv	a6, s3
	sd	s5, 680(sp)                     # 8-byte Folded Spill
	mv	a7, s5
	sd	s10, 672(sp)                    # 8-byte Folded Spill
	mv	t0, s10
	ld	s11, 888(sp)                    # 8-byte Folded Reload
	ld	s5, 880(sp)                     # 8-byte Folded Reload
	mv	s3, a3
.LBB0_57:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #         Child Loop BB0_68 Depth 4
                                        #         Child Loop BB0_70 Depth 4
                                        #         Child Loop BB0_72 Depth 4
	sd	t1, 896(sp)                     # 8-byte Folded Spill
	slli	s10, s3, 2
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	add	s10, s10, a2
	li	t1, 32
	mv	a2, t0
	mv	a3, s11
	mv	a4, s5
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a3), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a2), s7
	#NO_APP
	add	a4, a4, s9
	add	a3, a3, s9
	addi	t1, t1, -1
	add	a2, a2, s9
	bnez	t1, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, s6
	mv	a4, a6
	mv	a5, a7
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a5), s7
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s9
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, s2
	mv	a4, s4
	mv	a5, s8
	ld	t1, 896(sp)                     # 8-byte Folded Reload
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a5), s7
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s9
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, ra
	mv	a4, t2
	mv	a5, a1
.LBB0_64:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a5), s7
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s9
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_64
# %bb.65:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, t4
	mv	a4, t5
	mv	a5, t6
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a5), s7
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s9
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	ld	a3, 912(sp)                     # 8-byte Folded Reload
	ld	a4, 904(sp)                     # 8-byte Folded Reload
	mv	a5, t3
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a5), s7
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s9
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_68
# %bb.69:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, t1
	ld	a4, 928(sp)                     # 8-byte Folded Reload
	ld	a5, 920(sp)                     # 8-byte Folded Reload
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a5), s7
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s9
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, s1
	mv	a4, s0
	mv	a5, a0
.LBB0_72:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s7
	#NO_APP
	flw	fa5, 512(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s7
	#NO_APP
	flw	fa5, 384(s10)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fs1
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
	vsse32.v	v2, (a5), s7
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s9
	add	a4, a4, s9
	add	a3, a3, s9
	bnez	a2, .LBB0_72
# %bb.73:                               #   in Loop: Header=BB0_57 Depth=3
	addi	s3, s3, 1
	addi	s5, s5, 4
	addi	s11, s11, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	addi	s6, s6, 4
	addi	s8, s8, 4
	addi	s4, s4, 4
	addi	s2, s2, 4
	addi	a1, a1, 4
	addi	t2, t2, 4
	addi	ra, ra, 4
	addi	t6, t6, 4
	addi	t5, t5, 4
	addi	t4, t4, 4
	addi	t3, t3, 4
	ld	a2, 904(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 904(sp)                     # 8-byte Folded Spill
	ld	a2, 912(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 912(sp)                     # 8-byte Folded Spill
	ld	a2, 920(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 920(sp)                     # 8-byte Folded Spill
	ld	a2, 928(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 928(sp)                     # 8-byte Folded Spill
	addi	t1, t1, 4
	addi	a0, a0, 4
	addi	s0, s0, 4
	addi	s1, s1, 4
	ld	a2, 856(sp)                     # 8-byte Folded Reload
	bne	s3, a2, .LBB0_57
# %bb.74:                               #   in Loop: Header=BB0_56 Depth=2
	ld	a1, 872(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	ld	s1, 880(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a2, 888(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 888(sp)                     # 8-byte Folded Spill
	ld	s10, 672(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s5, 680(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s3, 688(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s6, 696(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s8, 704(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s4, 712(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s2, 720(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	t0, 728(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 736(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a6, 744(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	a2, 752(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	t5, 760(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 768(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t3, 776(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t2, 784(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	ra, 800(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	t6, 808(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s11, 816(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	t1, 824(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	a5, 832(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 840(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 864(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s0, 792(sp)                     # 8-byte Folded Reload
	li	a0, 4
	bne	a1, a0, .LBB0_56
# %bb.75:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s11, 72(sp)                     # 8-byte Folded Reload
	addi	s11, s11, 1
	addi	s2, s0, 8
	ld	a0, 856(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 856(sp)                     # 8-byte Folded Spill
	ld	t5, 64(sp)                      # 8-byte Folded Reload
	addi	t5, t5, 32
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 520(sp)                     # 8-byte Folded Spill
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	ld	s10, 8(sp)                      # 8-byte Folded Reload
	addi	s10, s10, 32
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 512(sp)                     # 8-byte Folded Spill
	ld	s3, 56(sp)                      # 8-byte Folded Reload
	addi	s3, s3, 32
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 504(sp)                     # 8-byte Folded Spill
	ld	s4, 48(sp)                      # 8-byte Folded Reload
	addi	s4, s4, 32
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 496(sp)                     # 8-byte Folded Spill
	ld	s5, 40(sp)                      # 8-byte Folded Reload
	addi	s5, s5, 32
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 488(sp)                     # 8-byte Folded Spill
	ld	s6, 32(sp)                      # 8-byte Folded Reload
	addi	s6, s6, 32
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 480(sp)                     # 8-byte Folded Spill
	ld	s8, 24(sp)                      # 8-byte Folded Reload
	addi	s8, s8, 32
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 32
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	li	a0, 4
	beq	s11, a0, .LBB0_84
	j	.LBB0_1
.LBB0_76:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s2, t5
	call	sqrtf
	mv	t5, s2
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_2
.LBB0_77:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s2, t5
	call	sqrtf
	mv	t5, s2
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_78:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s2, t5
	call	sqrtf
	mv	t5, s2
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_4
.LBB0_79:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s2, t5
	call	sqrtf
	mv	t5, s2
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_5
.LBB0_80:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s2, t5
	call	sqrtf
	mv	t5, s2
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_81:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s2, t5
	call	sqrtf
	mv	t5, s2
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_7
.LBB0_82:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s2, t5
	call	sqrtf
	mv	t5, s2
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_8
.LBB0_83:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t5
	call	sqrtf
	mv	t5, s0
	ld	a6, 848(sp)                     # 8-byte Folded Reload
	ld	s2, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_9
.LBB0_84:
	ld	ra, 1064(sp)                    # 8-byte Folded Reload
	ld	s0, 1056(sp)                    # 8-byte Folded Reload
	ld	s1, 1048(sp)                    # 8-byte Folded Reload
	ld	s2, 1040(sp)                    # 8-byte Folded Reload
	ld	s3, 1032(sp)                    # 8-byte Folded Reload
	ld	s4, 1024(sp)                    # 8-byte Folded Reload
	ld	s5, 1016(sp)                    # 8-byte Folded Reload
	ld	s6, 1008(sp)                    # 8-byte Folded Reload
	ld	s7, 1000(sp)                    # 8-byte Folded Reload
	ld	s8, 992(sp)                     # 8-byte Folded Reload
	ld	s9, 984(sp)                     # 8-byte Folded Reload
	ld	s10, 976(sp)                    # 8-byte Folded Reload
	ld	s11, 968(sp)                    # 8-byte Folded Reload
	fld	fs0, 960(sp)                    # 8-byte Folded Reload
	fld	fs1, 952(sp)                    # 8-byte Folded Reload
	fld	fs2, 944(sp)                    # 8-byte Folded Reload
	fld	fs3, 936(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 1072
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
