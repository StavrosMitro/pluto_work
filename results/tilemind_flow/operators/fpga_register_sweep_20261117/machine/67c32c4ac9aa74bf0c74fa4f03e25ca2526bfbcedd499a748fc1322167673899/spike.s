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
	addi	sp, sp, -1088
	sd	ra, 1080(sp)                    # 8-byte Folded Spill
	sd	s0, 1072(sp)                    # 8-byte Folded Spill
	sd	s1, 1064(sp)                    # 8-byte Folded Spill
	sd	s2, 1056(sp)                    # 8-byte Folded Spill
	sd	s3, 1048(sp)                    # 8-byte Folded Spill
	sd	s4, 1040(sp)                    # 8-byte Folded Spill
	sd	s5, 1032(sp)                    # 8-byte Folded Spill
	sd	s6, 1024(sp)                    # 8-byte Folded Spill
	sd	s7, 1016(sp)                    # 8-byte Folded Spill
	sd	s8, 1008(sp)                    # 8-byte Folded Spill
	sd	s9, 1000(sp)                    # 8-byte Folded Spill
	sd	s10, 992(sp)                    # 8-byte Folded Spill
	sd	s11, 984(sp)                    # 8-byte Folded Spill
	fsd	fs0, 976(sp)                    # 8-byte Folded Spill
	fsd	fs1, 968(sp)                    # 8-byte Folded Spill
	fsd	fs2, 960(sp)                    # 8-byte Folded Spill
	fsd	fs3, 952(sp)                    # 8-byte Folded Spill
	sd	zero, 528(sp)                   # 8-byte Folded Spill
	sd	zero, 80(sp)                    # 8-byte Folded Spill
	sd	zero, 792(sp)                   # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	s5, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	s9, %pcrel_hi(DY)
	lui	s8, 64
	lui	s7, 96
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(DX)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(Xnorm)
	li	a6, 17
	li	a7, 9
	li	t0, 19
	li	t1, 5
	li	t2, 21
	li	t3, 11
	li	t4, 23
	li	t5, 3
	li	t6, 25
	li	s3, 13
	li	s11, 27
	li	s2, 7
	li	s4, 29
	li	s6, 15
	li	a2, 31
	lui	ra, 260096
	fmv.w.x	fs0, zero
	li	a0, 1
	lui	s1, 290816
	addi	s10, s5, %pcrel_lo(.Lpcrel_hi0)
	addi	a3, s9, %pcrel_lo(.Lpcrel_hi1)
	addi	s0, a4, %pcrel_lo(.Lpcrel_hi2)
	addi	a1, a5, %pcrel_lo(.Lpcrel_hi3)
	slli	a6, a6, 7
	slli	a7, a7, 8
	slli	t0, t0, 7
	slli	t1, t1, 9
	slli	t2, t2, 7
	slli	t3, t3, 8
	slli	t4, t4, 7
	slli	t5, t5, 10
	slli	t6, t6, 7
	slli	s3, s3, 8
	sd	s3, 904(sp)                     # 8-byte Folded Spill
	slli	a4, s11, 7
	sd	a4, 912(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 9
	sd	s2, 920(sp)                     # 8-byte Folded Spill
	slli	s4, s4, 7
	sd	s4, 928(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 8
	sd	s6, 936(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 7
	sd	a2, 944(sp)                     # 8-byte Folded Spill
	fmv.w.x	fs1, ra
	slli	a0, a0, 11
	sd	a0, 800(sp)                     # 8-byte Folded Spill
	fmv.w.x	fs2, s1
	add	a2, s10, s8
	add	s9, a3, s8
	add	a0, s0, s8
	sd	a0, 504(sp)                     # 8-byte Folded Spill
	add	s8, s8, a1
	sd	s8, 496(sp)                     # 8-byte Folded Spill
	add	s8, s10, s7
	add	s6, a3, s7
	add	a0, s0, s7
	sd	a0, 488(sp)                     # 8-byte Folded Spill
	add	s7, s7, a1
	sd	s7, 480(sp)                     # 8-byte Folded Spill
	lui	ra, 128
	add	s7, s10, ra
	add	s5, a3, ra
	add	a0, s0, ra
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	add	ra, ra, a1
	sd	ra, 464(sp)                     # 8-byte Folded Spill
	lui	ra, 160
	add	s4, s10, ra
	add	s2, a3, ra
	add	a0, s0, ra
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	add	ra, ra, a1
	sd	ra, 448(sp)                     # 8-byte Folded Spill
	lui	ra, 192
	add	a4, s10, ra
	add	s3, a3, ra
	add	a0, s0, ra
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	add	ra, ra, a1
	sd	ra, 432(sp)                     # 8-byte Folded Spill
	lui	ra, 224
	add	s1, s10, ra
	add	s11, a3, ra
	add	a0, s0, ra
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	add	ra, ra, a1
	sd	ra, 416(sp)                     # 8-byte Folded Spill
	add	a0, s10, a6
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	add	a6, a6, a1
	sd	a6, 400(sp)                     # 8-byte Folded Spill
	add	a0, s10, a7
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	add	a7, a7, a1
	sd	a7, 384(sp)                     # 8-byte Folded Spill
	mv	a7, a2
	add	a0, s10, t0
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	add	t0, t0, a1
	sd	t0, 368(sp)                     # 8-byte Folded Spill
	add	a0, s10, t1
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	add	t1, t1, a1
	sd	t1, 352(sp)                     # 8-byte Folded Spill
	add	a0, s10, t2
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	add	t2, t2, a1
	sd	t2, 336(sp)                     # 8-byte Folded Spill
	add	a0, s10, t3
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	add	t3, t3, a1
	sd	t3, 320(sp)                     # 8-byte Folded Spill
	add	a0, s10, t4
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	add	t4, t4, a1
	sd	t4, 304(sp)                     # 8-byte Folded Spill
	mv	t3, a3
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	add	a0, s10, t5
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	add	t5, t5, a1
	sd	t5, 288(sp)                     # 8-byte Folded Spill
	add	a0, s10, t6
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	add	t6, t6, a1
	sd	t6, 272(sp)                     # 8-byte Folded Spill
	ld	a2, 904(sp)                     # 8-byte Folded Reload
	add	a0, s10, a2
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	add	a0, a1, a2
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a2, 912(sp)                     # 8-byte Folded Reload
	add	a0, s10, a2
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	a0, a1, a2
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a2, 920(sp)                     # 8-byte Folded Reload
	add	a0, s10, a2
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a0, a1, a2
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a2, 928(sp)                     # 8-byte Folded Reload
	add	a0, s10, a2
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	add	a0, a1, a2
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a2, 936(sp)                     # 8-byte Folded Reload
	add	a0, s10, a2
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	add	a0, a1, a2
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a2, 944(sp)                     # 8-byte Folded Reload
	add	a0, s10, a2
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	add	a0, a1, a2
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	addi	a0, s10, 2047
	addi	a0, a0, 1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	lui	a6, 32
	li	a0, 8
	sd	a0, 856(sp)                     # 8-byte Folded Spill
	add	t1, s10, a6
	add	t0, a3, a6
	sd	s0, 520(sp)                     # 8-byte Folded Spill
	add	s0, s0, a6
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	sd	a1, 512(sp)                     # 8-byte Folded Spill
	add	a1, a1, a6
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	sd	a1, 152(sp)                     # 8-byte Folded Spill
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
                                        #     Child Loop BB0_36 Depth 2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
                                        #     Child Loop BB0_42 Depth 2
                                        #       Child Loop BB0_43 Depth 3
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
	slli	s0, a5, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	a2, a0, %pcrel_lo(.Lpcrel_hi4)
	add	s0, s0, a2
	flw	fa5, 0(s0)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	fld	fs3, %pcrel_lo(.Lpcrel_hi5)(a0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	sd	a5, 792(sp)                     # 8-byte Folded Spill
	sd	s4, 144(sp)                     # 8-byte Folded Spill
	sd	a4, 136(sp)                     # 8-byte Folded Spill
	sd	s1, 128(sp)                     # 8-byte Folded Spill
	sd	a2, 848(sp)                     # 8-byte Folded Spill
	sd	s3, 64(sp)                      # 8-byte Folded Spill
	sd	t1, 120(sp)                     # 8-byte Folded Spill
	sd	t0, 72(sp)                      # 8-byte Folded Spill
	bnez	a0, .LBB0_2
	j	.LBB0_62
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 4(s0)
	fdiv.s	fa4, fs1, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 128(s0)
	bnez	a0, .LBB0_3
	j	.LBB0_63
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a5, 1
	flw	fa5, 8(s0)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, a2
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_4
	j	.LBB0_64
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a5, 2
	flw	fa5, 12(s0)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, a2
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_5
	j	.LBB0_65
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a5, 3
	flw	fa5, 16(s0)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, a2
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_6
	j	.LBB0_66
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a5, 4
	flw	fa5, 20(s0)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, a2
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_7
	j	.LBB0_67
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a5, 5
	flw	fa5, 24(s0)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, a2
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_8
	j	.LBB0_68
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a0, a5, 6
	flw	fa5, 28(s0)
	fdiv.s	fa4, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, a2
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs3
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a1, fa0, fa0
	fsw	fa4, 128(a0)
	bnez	a1, .LBB0_9
	j	.LBB0_69
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	addi	a0, a5, 7
	fdiv.s	fa5, fs1, fa0
	slli	a0, a0, 2
	add	a0, a0, a2
	fsw	fa5, 128(a0)
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	sd	a3, 80(sp)                      # 8-byte Folded Spill
	slli	a3, a3, 3
	sd	a3, 832(sp)                     # 8-byte Folded Spill
	sd	s11, 16(sp)                     # 8-byte Folded Spill
	mv	ra, s1
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	mv	a2, s2
	mv	s0, s4
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	sd	s7, 88(sp)                      # 8-byte Folded Spill
	sd	s6, 40(sp)                      # 8-byte Folded Spill
	sd	s8, 96(sp)                      # 8-byte Folded Spill
	mv	a6, s8
	sd	s9, 48(sp)                      # 8-byte Folded Spill
	sd	a7, 104(sp)                     # 8-byte Folded Spill
	sd	s10, 112(sp)                    # 8-byte Folded Spill
	mv	t2, s10
	sd	t3, 56(sp)                      # 8-byte Folded Spill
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
	sd	a1, 944(sp)                     # 8-byte Folded Spill
	sd	s11, 936(sp)                    # 8-byte Folded Spill
	sd	ra, 928(sp)                     # 8-byte Folded Spill
	sd	s3, 920(sp)                     # 8-byte Folded Spill
	mv	s2, s3
	sd	a4, 912(sp)                     # 8-byte Folded Spill
	mv	s3, a4
	sd	a2, 904(sp)                     # 8-byte Folded Spill
	mv	s4, a2
	sd	s0, 896(sp)                     # 8-byte Folded Spill
	sd	s5, 888(sp)                     # 8-byte Folded Spill
	mv	a1, s5
	sd	s7, 880(sp)                     # 8-byte Folded Spill
	mv	a0, s7
	sd	s6, 872(sp)                     # 8-byte Folded Spill
	mv	a2, s6
	sd	a6, 864(sp)                     # 8-byte Folded Spill
	sd	s9, 840(sp)                     # 8-byte Folded Spill
	mv	s5, s9
	mv	s6, a7
	mv	s7, t0
	mv	s8, t1
	mv	s9, t2
	mv	s10, t3
	ld	t4, 792(sp)                     # 8-byte Folded Reload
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
	ld	a3, 848(sp)                     # 8-byte Folded Reload
	add	t5, t5, a3
	li	t6, 32
	mv	a4, s9
	mv	a5, s10
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	vse32.v	v3, (a4)
	#NO_APP
	addi	a5, a5, 128
	addi	t6, t6, -1
	addi	a4, a4, 128
	bnez	t6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, s7
	mv	s1, s8
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	bnez	a4, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, s5
	mv	s1, s6
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	mv	a5, a2
	mv	a3, a6
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	bnez	a4, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=3
	li	a4, 32
	mv	a5, a1
	mv	a3, a0
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	mv	a5, s4
	mv	a3, s0
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	mv	a5, s2
	mv	a3, s3
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	mv	a3, ra
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	add	s10, s10, a3
	add	s9, s9, a3
	add	s8, s8, a3
	add	s7, s7, a3
	add	s6, s6, a3
	add	s5, s5, a3
	add	a6, a6, a3
	add	a2, a2, a3
	add	a0, a0, a3
	add	a1, a1, a3
	add	s0, s0, a3
	add	s4, s4, a3
	add	s3, s3, a3
	add	s2, s2, a3
	add	ra, ra, a3
	add	s11, s11, a3
	ld	a3, 856(sp)                     # 8-byte Folded Reload
	bne	t4, a3, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 944(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t3, t3, a0
	add	t2, t2, a0
	add	t1, t1, a0
	add	t0, t0, a0
	add	a7, a7, a0
	ld	s9, 840(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	a6, 864(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	s6, 872(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s7, 880(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s5, 888(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s0, 896(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a2, 904(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a4, 912(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s3, 920(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	ra, 928(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s11, 936(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	li	a0, 4
	bne	a1, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	ld	a0, 832(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	ld	a1, 848(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	ld	a5, 200(sp)                     # 8-byte Folded Reload
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	ld	a2, 216(sp)                     # 8-byte Folded Reload
	ld	a7, 224(sp)                     # 8-byte Folded Reload
	ld	t0, 232(sp)                     # 8-byte Folded Reload
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	ld	t2, 248(sp)                     # 8-byte Folded Reload
	ld	t3, 256(sp)                     # 8-byte Folded Reload
	ld	t4, 264(sp)                     # 8-byte Folded Reload
	ld	s5, 272(sp)                     # 8-byte Folded Reload
	ld	t5, 280(sp)                     # 8-byte Folded Reload
	ld	t6, 288(sp)                     # 8-byte Folded Reload
	ld	s2, 296(sp)                     # 8-byte Folded Reload
	ld	s4, 304(sp)                     # 8-byte Folded Reload
	ld	s6, 312(sp)                     # 8-byte Folded Reload
	ld	s7, 320(sp)                     # 8-byte Folded Reload
	ld	s8, 328(sp)                     # 8-byte Folded Reload
	ld	s9, 336(sp)                     # 8-byte Folded Reload
	ld	s10, 344(sp)                    # 8-byte Folded Reload
	ld	s11, 352(sp)                    # 8-byte Folded Reload
	ld	ra, 360(sp)                     # 8-byte Folded Reload
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	sd	a0, 784(sp)                     # 8-byte Folded Spill
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	sd	a0, 776(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	sd	a0, 768(sp)                     # 8-byte Folded Spill
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	sd	a0, 760(sp)                     # 8-byte Folded Spill
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	sd	a0, 752(sp)                     # 8-byte Folded Spill
	ld	s1, 408(sp)                     # 8-byte Folded Reload
	ld	s3, 528(sp)                     # 8-byte Folded Reload
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
	sd	s1, 744(sp)                     # 8-byte Folded Spill
	sd	a6, 736(sp)                     # 8-byte Folded Spill
	sd	a1, 728(sp)                     # 8-byte Folded Spill
	mv	a6, a1
	sd	a3, 720(sp)                     # 8-byte Folded Spill
	sd	a4, 712(sp)                     # 8-byte Folded Spill
	mv	a1, a4
	sd	a5, 704(sp)                     # 8-byte Folded Spill
	sd	s0, 696(sp)                     # 8-byte Folded Spill
	sd	a2, 688(sp)                     # 8-byte Folded Spill
	sd	a7, 680(sp)                     # 8-byte Folded Spill
	mv	a0, a7
	sd	t0, 672(sp)                     # 8-byte Folded Spill
	sd	t1, 664(sp)                     # 8-byte Folded Spill
	sd	t2, 656(sp)                     # 8-byte Folded Spill
	sd	t3, 648(sp)                     # 8-byte Folded Spill
	sd	t4, 640(sp)                     # 8-byte Folded Spill
	sd	s5, 632(sp)                     # 8-byte Folded Spill
	sd	t5, 624(sp)                     # 8-byte Folded Spill
	sd	t6, 616(sp)                     # 8-byte Folded Spill
	sd	s2, 608(sp)                     # 8-byte Folded Spill
	sd	s4, 600(sp)                     # 8-byte Folded Spill
	sd	s6, 592(sp)                     # 8-byte Folded Spill
	sd	s7, 584(sp)                     # 8-byte Folded Spill
	mv	a7, s7
	mv	s7, t0
	mv	t0, t1
	mv	t1, t2
	mv	t2, t3
	mv	t3, t4
	mv	t4, s5
	mv	a4, a0
	mv	a0, a2
	mv	s1, a6
	mv	a6, s4
	sd	s8, 576(sp)                     # 8-byte Folded Spill
	sd	s9, 568(sp)                     # 8-byte Folded Spill
	mv	a2, s9
	mv	s9, s2
	mv	s2, a7
	sd	s10, 560(sp)                    # 8-byte Folded Spill
	mv	a7, s10
	mv	s10, s8
	sd	s11, 552(sp)                    # 8-byte Folded Spill
	sd	ra, 544(sp)                     # 8-byte Folded Spill
	mv	s4, ra
	mv	ra, a2
	ld	s5, 784(sp)                     # 8-byte Folded Reload
	ld	a2, 776(sp)                     # 8-byte Folded Reload
	sd	a2, 936(sp)                     # 8-byte Folded Spill
	ld	a2, 768(sp)                     # 8-byte Folded Reload
	sd	a2, 840(sp)                     # 8-byte Folded Spill
	ld	a2, 760(sp)                     # 8-byte Folded Reload
	sd	a2, 928(sp)                     # 8-byte Folded Spill
	ld	a2, 752(sp)                     # 8-byte Folded Reload
	sd	a2, 920(sp)                     # 8-byte Folded Spill
	ld	a2, 744(sp)                     # 8-byte Folded Reload
	sd	a2, 832(sp)                     # 8-byte Folded Spill
	sd	s3, 536(sp)                     # 8-byte Folded Spill
	mv	s8, s3
	ld	s3, 792(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_32 Depth 4
	sd	a7, 896(sp)                     # 8-byte Folded Spill
	sd	s5, 944(sp)                     # 8-byte Folded Spill
	sd	s4, 904(sp)                     # 8-byte Folded Spill
	sd	s11, 912(sp)                    # 8-byte Folded Spill
	li	s4, 0
	sd	s3, 816(sp)                     # 8-byte Folded Spill
	slli	s3, s3, 2
.Lpcrel_hi6:
	auipc	s5, %pcrel_hi(DXnorm)
.Lpcrel_hi7:
	auipc	a7, %pcrel_hi(Xnorm)
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	add	a2, a2, s3
	sd	a2, 808(sp)                     # 8-byte Folded Spill
	flw	fa5, 384(a2)
	addi	s11, s5, %pcrel_lo(.Lpcrel_hi6)
	addi	a7, a7, %pcrel_lo(.Lpcrel_hi7)
	add	s11, s11, s8
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	sd	s8, 824(sp)                     # 8-byte Folded Spill
	add	a7, a7, s8
	ld	s5, 800(sp)                     # 8-byte Folded Reload
	sd	s11, 888(sp)                    # 8-byte Folded Spill
	add	s11, s11, s5
	sd	s11, 872(sp)                    # 8-byte Folded Spill
	sd	a7, 880(sp)                     # 8-byte Folded Spill
	add	a7, a7, s5
	sd	a7, 864(sp)                     # 8-byte Folded Spill
	li	s8, 8
	ld	a7, 840(sp)                     # 8-byte Folded Reload
	ld	s11, 832(sp)                    # 8-byte Folded Reload
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s5, ra
	mv	ra, t6
	mv	t6, t5
	mv	t5, t4
	mv	t4, t3
	mv	t3, t2
	mv	t2, t1
	mv	t1, t0
	mv	t0, s7
	ld	s7, 888(sp)                     # 8-byte Folded Reload
	add	s7, s7, s4
	mv	s3, s2
	mv	s2, s6
	mv	s6, a6
	mv	a6, s9
	ld	s9, 880(sp)                     # 8-byte Folded Reload
	add	s9, s9, s4
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	mv	a2, s10
	addi	s10, s7, 128
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	mv	s10, a2
	addi	a2, s9, 128
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 256
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 384
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 384
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 512
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 640
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 640
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 768
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 896
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1024
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1152
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1280
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1408
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1536
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1664
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1664
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1792
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s7, 1920
	mv	s7, t0
	mv	t0, t1
	mv	t1, t2
	mv	t2, t3
	mv	t3, t4
	mv	t4, t5
	mv	t5, t6
	mv	t6, ra
	mv	ra, s5
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s9, 1920
	mv	s9, a6
	mv	a6, s6
	mv	s6, s2
	mv	s2, s3
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 872(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a2, 864(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, s11, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a2, 920(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 928(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a7, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 936(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a2, 944(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 904(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a2, 912(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 896(sp)                     # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, s5, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, s10, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, s3, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, s6, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a6, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, s9, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, t6, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, t5, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, t4, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, t3, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, t2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, t1, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, t0, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, s7, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a4, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, a0, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, s0, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, a5, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a1, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, a3, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, s1, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s8, s8, -1
	lui	a2, 32
	add	s4, s4, a2
	bnez	s8, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a2, 808(sp)                     # 8-byte Folded Reload
	fsw	fa5, 384(a2)
	ld	s3, 816(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1
	mv	s4, a7
	lui	a7, 1
	ld	s8, 824(sp)                     # 8-byte Folded Reload
	add	s8, s8, a7
	add	s11, s11, a7
	sd	s11, 832(sp)                    # 8-byte Folded Spill
	ld	a2, 920(sp)                     # 8-byte Folded Reload
	add	a2, a2, a7
	sd	a2, 920(sp)                     # 8-byte Folded Spill
	ld	a2, 928(sp)                     # 8-byte Folded Reload
	add	a2, a2, a7
	sd	a2, 928(sp)                     # 8-byte Folded Spill
	add	s4, s4, a7
	sd	s4, 840(sp)                     # 8-byte Folded Spill
	ld	a2, 936(sp)                     # 8-byte Folded Reload
	add	a2, a2, a7
	sd	a2, 936(sp)                     # 8-byte Folded Spill
	ld	a2, 944(sp)                     # 8-byte Folded Reload
	add	a2, a2, a7
	sd	a2, 944(sp)                     # 8-byte Folded Spill
	ld	s5, 904(sp)                     # 8-byte Folded Reload
	add	s5, s5, a7
	ld	s4, 912(sp)                     # 8-byte Folded Reload
	add	s4, s4, a7
	ld	s11, 896(sp)                    # 8-byte Folded Reload
	add	s11, s11, a7
	add	ra, ra, a7
	add	s10, s10, a7
	add	s2, s2, a7
	add	s6, s6, a7
	add	a6, a6, a7
	add	s9, s9, a7
	add	t6, t6, a7
	add	t5, t5, a7
	add	t4, t4, a7
	add	t3, t3, a7
	add	t2, t2, a7
	add	t1, t1, a7
	add	t0, t0, a7
	add	s7, s7, a7
	add	a4, a4, a7
	add	a0, a0, a7
	add	s0, s0, a7
	add	a5, a5, a7
	add	a1, a1, a7
	add	a3, a3, a7
	add	s1, s1, a7
	ld	a2, 856(sp)                     # 8-byte Folded Reload
	mv	a7, s11
	mv	s11, s4
	mv	s4, s5
	ld	s5, 944(sp)                     # 8-byte Folded Reload
	bne	s3, a2, .LBB0_31
# %bb.34:                               #   in Loop: Header=BB0_30 Depth=2
	ld	a6, 736(sp)                     # 8-byte Folded Reload
	addiw	a6, a6, 1
	lui	a0, 256
	ld	s3, 536(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s1, 744(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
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
	ld	ra, 544(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s11, 552(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s10, 560(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s9, 568(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s8, 576(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s7, 584(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s6, 592(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s4, 600(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s2, 608(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	t6, 616(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 624(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	s5, 632(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	t4, 640(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t3, 648(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t2, 656(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t1, 664(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 672(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 680(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a2, 688(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s0, 696(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a5, 704(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 712(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 720(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a1, 728(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	li	a0, 4
	bne	a6, a0, .LBB0_30
# %bb.35:                               #   in Loop: Header=BB0_1 Depth=1
	li	t6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	addi	a1, a0, 512
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	s2, 168(sp)                     # 8-byte Folded Reload
	ld	s1, 792(sp)                     # 8-byte Folded Reload
	ld	a6, 112(sp)                     # 8-byte Folded Reload
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	ld	s9, 96(sp)                      # 8-byte Folded Reload
	ld	t1, 88(sp)                      # 8-byte Folded Reload
	ld	s3, 144(sp)                     # 8-byte Folded Reload
	ld	t4, 136(sp)                     # 8-byte Folded Reload
	ld	t5, 128(sp)                     # 8-byte Folded Reload
	lui	a0, 32
	ld	s4, 848(sp)                     # 8-byte Folded Reload
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
	mv	a1, s2
	mv	a3, s1
.LBB0_37:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_38 Depth 4
	slli	a4, a3, 2
	add	a4, a4, s4
	flw	fa5, 512(a4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a5, 8
	mv	a2, a1
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s0, a2, -2048
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, -128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 128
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
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s0, a2, 1920
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a5, a5, -1
	add	a2, a2, a0
	bnez	a5, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_37 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a3, a3, 1
	fsw	fa5, 512(a4)
	lui	a2, 1
	add	a1, a1, a2
	ld	a2, 856(sp)                     # 8-byte Folded Reload
	bne	a3, a2, .LBB0_37
# %bb.40:                               #   in Loop: Header=BB0_36 Depth=2
	addiw	t6, t6, 1
	lui	a1, 256
	add	s2, s2, a1
	li	a1, 4
	bne	t6, a1, .LBB0_36
# %bb.41:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	mv	a2, t5
	ld	t2, 416(sp)                     # 8-byte Folded Reload
	ld	a3, 424(sp)                     # 8-byte Folded Reload
	ld	a4, 432(sp)                     # 8-byte Folded Reload
	ld	t3, 440(sp)                     # 8-byte Folded Reload
	mv	s1, s3
	ld	t6, 448(sp)                     # 8-byte Folded Reload
	ld	s6, 456(sp)                     # 8-byte Folded Reload
	mv	s2, t1
	ld	s4, 464(sp)                     # 8-byte Folded Reload
	ld	s7, 472(sp)                     # 8-byte Folded Reload
	ld	ra, 480(sp)                     # 8-byte Folded Reload
	ld	s11, 488(sp)                    # 8-byte Folded Reload
	mv	s3, a7
	ld	s5, 496(sp)                     # 8-byte Folded Reload
	ld	s8, 504(sp)                     # 8-byte Folded Reload
	ld	s10, 120(sp)                    # 8-byte Folded Reload
	ld	t1, 152(sp)                     # 8-byte Folded Reload
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	ld	t0, 520(sp)                     # 8-byte Folded Reload
	ld	s0, 512(sp)                     # 8-byte Folded Reload
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_43 Depth 3
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
	sd	a1, 920(sp)                     # 8-byte Folded Spill
	sd	a2, 912(sp)                     # 8-byte Folded Spill
	sd	t2, 904(sp)                     # 8-byte Folded Spill
	mv	a1, t2
	sd	a3, 896(sp)                     # 8-byte Folded Spill
	mv	a0, a3
	sd	t4, 888(sp)                     # 8-byte Folded Spill
	mv	a5, t4
	sd	a4, 880(sp)                     # 8-byte Folded Spill
	sd	t3, 872(sp)                     # 8-byte Folded Spill
	sd	t3, 944(sp)                     # 8-byte Folded Spill
	sd	s1, 864(sp)                     # 8-byte Folded Spill
	sd	s1, 936(sp)                     # 8-byte Folded Spill
	mv	s1, a4
	sd	t6, 840(sp)                     # 8-byte Folded Spill
	sd	s6, 832(sp)                     # 8-byte Folded Spill
	sd	s2, 824(sp)                     # 8-byte Folded Spill
	sd	s4, 816(sp)                     # 8-byte Folded Spill
	sd	s7, 808(sp)                     # 8-byte Folded Spill
	sd	s9, 784(sp)                     # 8-byte Folded Spill
	sd	ra, 776(sp)                     # 8-byte Folded Spill
	sd	s11, 768(sp)                    # 8-byte Folded Spill
	sd	s3, 760(sp)                     # 8-byte Folded Spill
	sd	s5, 752(sp)                     # 8-byte Folded Spill
	sd	s8, 744(sp)                     # 8-byte Folded Spill
	sd	s10, 736(sp)                    # 8-byte Folded Spill
	sd	t1, 728(sp)                     # 8-byte Folded Spill
	mv	t2, t1
	sd	a7, 720(sp)                     # 8-byte Folded Spill
	mv	t5, a7
	sd	t0, 712(sp)                     # 8-byte Folded Spill
	mv	a4, a6
	mv	a6, t0
	sd	s0, 704(sp)                     # 8-byte Folded Spill
	mv	a7, s0
	sd	a4, 696(sp)                     # 8-byte Folded Spill
	mv	t0, a4
	ld	t3, 792(sp)                     # 8-byte Folded Reload
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
	sd	s1, 928(sp)                     # 8-byte Folded Spill
	slli	t4, t3, 2
	ld	a3, 848(sp)                     # 8-byte Folded Reload
	add	t4, t4, a3
	li	t1, 32
	mv	s0, a6
	mv	a3, a7
	mv	a4, t0
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (s0)
	#NO_APP
	addi	a4, a4, 128
	addi	a3, a3, 128
	addi	t1, t1, -1
	addi	s0, s0, 128
	bnez	t1, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_43 Depth=3
	li	s0, 32
	mv	s1, s10
	mv	a3, t2
	mv	a4, t5
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (a4)
	#NO_APP
	addi	s0, s0, -1
	addi	a4, a4, 128
	addi	a3, a3, 128
	addi	s1, s1, 128
	bnez	s0, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_43 Depth=3
	li	s0, 32
	mv	s1, s3
	mv	a3, s5
	mv	a4, s8
	mv	t1, a5
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (a4)
	#NO_APP
	addi	s0, s0, -1
	addi	a4, a4, 128
	addi	a3, a3, 128
	addi	s1, s1, 128
	bnez	s0, .LBB0_48
# %bb.49:                               #   in Loop: Header=BB0_43 Depth=3
	li	s0, 32
	mv	s1, s9
	mv	a3, ra
	mv	a4, s11
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (a4)
	#NO_APP
	addi	s0, s0, -1
	addi	a4, a4, 128
	addi	a3, a3, 128
	addi	s1, s1, 128
	bnez	s0, .LBB0_50
# %bb.51:                               #   in Loop: Header=BB0_43 Depth=3
	li	s0, 32
	mv	s1, s2
	mv	a3, s4
	mv	a4, s7
.LBB0_52:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (a4)
	#NO_APP
	addi	s0, s0, -1
	addi	a4, a4, 128
	addi	a3, a3, 128
	addi	s1, s1, 128
	bnez	s0, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_43 Depth=3
	li	s0, 32
	ld	s1, 936(sp)                     # 8-byte Folded Reload
	mv	a3, t6
	mv	a4, s6
.LBB0_54:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (a4)
	#NO_APP
	addi	s0, s0, -1
	addi	a4, a4, 128
	addi	a3, a3, 128
	addi	s1, s1, 128
	bnez	s0, .LBB0_54
# %bb.55:                               #   in Loop: Header=BB0_43 Depth=3
	li	s0, 32
	mv	a3, t1
	ld	s1, 928(sp)                     # 8-byte Folded Reload
	mv	a4, s1
	ld	a5, 944(sp)                     # 8-byte Folded Reload
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a4)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (a5)
	#NO_APP
	addi	s0, s0, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	addi	a3, a3, 128
	bnez	s0, .LBB0_56
# %bb.57:                               #   in Loop: Header=BB0_43 Depth=3
	li	s0, 32
	mv	a3, a2
	mv	a4, a1
	mv	a5, a0
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	flw	fa5, 512(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a4)
	#NO_APP
	flw	fa5, 384(t4)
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
	vfmv.v.f	v3, fs2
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
	vse32.v	v2, (a5)
	#NO_APP
	addi	s0, s0, -1
	addi	a5, a5, 128
	addi	a4, a4, 128
	addi	a3, a3, 128
	bnez	s0, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_43 Depth=3
	addi	t3, t3, 1
	lui	a3, 1
	add	t0, t0, a3
	add	a7, a7, a3
	add	a6, a6, a3
	add	t5, t5, a3
	add	t2, t2, a3
	add	s10, s10, a3
	add	s8, s8, a3
	add	s5, s5, a3
	add	s3, s3, a3
	add	s11, s11, a3
	add	ra, ra, a3
	add	s9, s9, a3
	add	s7, s7, a3
	add	s4, s4, a3
	add	s2, s2, a3
	add	s6, s6, a3
	add	t6, t6, a3
	ld	a4, 936(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 936(sp)                     # 8-byte Folded Spill
	ld	a4, 944(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 944(sp)                     # 8-byte Folded Spill
	add	s1, s1, a3
	add	a5, t1, a3
	add	a0, a0, a3
	add	a1, a1, a3
	add	a2, a2, a3
	ld	a3, 856(sp)                     # 8-byte Folded Reload
	bne	t3, a3, .LBB0_43
# %bb.60:                               #   in Loop: Header=BB0_42 Depth=2
	ld	a1, 920(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	ld	a6, 696(sp)                     # 8-byte Folded Reload
	add	a6, a6, a0
	ld	s0, 704(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	t0, 712(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 720(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t1, 728(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	s10, 736(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s8, 744(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s5, 752(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s3, 760(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s11, 768(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	ra, 776(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s9, 784(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s7, 808(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s4, 816(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s2, 824(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	s6, 832(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	t6, 840(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s1, 864(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	t3, 872(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	a4, 880(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	t4, 888(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	a3, 896(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	t2, 904(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	a2, 912(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	li	a0, 4
	bne	a1, a0, .LBB0_42
# %bb.61:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	addi	a5, a5, 8
	ld	a0, 856(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 856(sp)                     # 8-byte Folded Spill
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	lui	a1, 8
	add	t3, t3, a1
	ld	s10, 112(sp)                    # 8-byte Folded Reload
	add	s10, s10, a1
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	add	t1, t1, a1
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	add	t0, t0, a1
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	add	a7, a7, a1
	ld	s9, 48(sp)                      # 8-byte Folded Reload
	add	s9, s9, a1
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	add	s8, s8, a1
	ld	s6, 40(sp)                      # 8-byte Folded Reload
	add	s6, s6, a1
	ld	s7, 88(sp)                      # 8-byte Folded Reload
	add	s7, s7, a1
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	add	s5, s5, a1
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	add	s4, s4, a1
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	add	s2, s2, a1
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	add	s3, s3, a1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	ld	s11, 16(sp)                     # 8-byte Folded Reload
	add	s11, s11, a1
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 296(sp)                     # 8-byte Folded Spill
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
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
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
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 512(sp)                     # 8-byte Folded Spill
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 520(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 504(sp)                     # 8-byte Folded Spill
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 496(sp)                     # 8-byte Folded Spill
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 488(sp)                     # 8-byte Folded Spill
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 480(sp)                     # 8-byte Folded Spill
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	a3, a0, .LBB0_70
	j	.LBB0_1
.LBB0_62:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, s11
	mv	s3, a3
	mv	s4, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s4
	mv	a3, s3
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_2
.LBB0_63:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, s11
	mv	s3, a3
	mv	s4, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s4
	mv	a3, s3
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_3
.LBB0_64:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, s11
	mv	s3, a3
	mv	s4, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s4
	mv	a3, s3
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_4
.LBB0_65:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, s11
	mv	s3, a3
	mv	s4, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s4
	mv	a3, s3
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_5
.LBB0_66:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, s11
	mv	s3, a3
	mv	s4, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s4
	mv	a3, s3
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_6
.LBB0_67:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, s11
	mv	s3, a3
	mv	s4, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s4
	mv	a3, s3
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_7
.LBB0_68:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s1, s11
	mv	s3, a3
	mv	s4, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s4
	mv	a3, s3
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_8
.LBB0_69:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, s6
	mv	s1, s11
	mv	s4, a3
	mv	s6, t3
	mv	s11, a7
	call	sqrtf
	mv	a7, s11
	mv	t3, s6
	mv	a3, s4
	ld	a2, 848(sp)                     # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s11, s1
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	mv	s6, s0
	ld	a5, 792(sp)                     # 8-byte Folded Reload
	j	.LBB0_9
.LBB0_70:
	ld	ra, 1080(sp)                    # 8-byte Folded Reload
	ld	s0, 1072(sp)                    # 8-byte Folded Reload
	ld	s1, 1064(sp)                    # 8-byte Folded Reload
	ld	s2, 1056(sp)                    # 8-byte Folded Reload
	ld	s3, 1048(sp)                    # 8-byte Folded Reload
	ld	s4, 1040(sp)                    # 8-byte Folded Reload
	ld	s5, 1032(sp)                    # 8-byte Folded Reload
	ld	s6, 1024(sp)                    # 8-byte Folded Reload
	ld	s7, 1016(sp)                    # 8-byte Folded Reload
	ld	s8, 1008(sp)                    # 8-byte Folded Reload
	ld	s9, 1000(sp)                    # 8-byte Folded Reload
	ld	s10, 992(sp)                    # 8-byte Folded Reload
	ld	s11, 984(sp)                    # 8-byte Folded Reload
	fld	fs0, 976(sp)                    # 8-byte Folded Reload
	fld	fs1, 968(sp)                    # 8-byte Folded Reload
	fld	fs2, 960(sp)                    # 8-byte Folded Reload
	fld	fs3, 952(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 1088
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
