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
	addi	sp, sp, -1216
	sd	ra, 1208(sp)                    # 8-byte Folded Spill
	sd	s0, 1200(sp)                    # 8-byte Folded Spill
	sd	s1, 1192(sp)                    # 8-byte Folded Spill
	sd	s2, 1184(sp)                    # 8-byte Folded Spill
	sd	s3, 1176(sp)                    # 8-byte Folded Spill
	sd	s4, 1168(sp)                    # 8-byte Folded Spill
	sd	s5, 1160(sp)                    # 8-byte Folded Spill
	sd	s6, 1152(sp)                    # 8-byte Folded Spill
	sd	s7, 1144(sp)                    # 8-byte Folded Spill
	sd	s8, 1136(sp)                    # 8-byte Folded Spill
	sd	s9, 1128(sp)                    # 8-byte Folded Spill
	sd	s10, 1120(sp)                   # 8-byte Folded Spill
	sd	s11, 1112(sp)                   # 8-byte Folded Spill
	sd	zero, 672(sp)                   # 8-byte Folded Spill
	li	s10, 0
	li	s1, 0
.Lpcrel_hi0:
	auipc	s0, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(DY)
	lui	s7, 64
	lui	s5, 96
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(DX)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(Xnorm)
	li	s2, 1
	li	a7, 17
	li	t0, 9
	li	t1, 19
	li	t2, 5
	li	t3, 21
	li	t4, 11
	li	t5, 23
	li	t6, 3
	li	a6, 25
	li	s9, 13
	li	a0, 27
	li	s3, 7
	li	s4, 29
	li	s6, 15
	li	a2, 31
	lui	s8, 260096
	fmv.w.x	fa4, zero
	lui	a1, 290816
	addi	s11, s0, %pcrel_lo(.Lpcrel_hi0)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi1)
	addi	ra, a4, %pcrel_lo(.Lpcrel_hi2)
	addi	a4, a5, %pcrel_lo(.Lpcrel_hi3)
	slli	s2, s2, 11
	sd	s2, 984(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 7
	slli	t0, t0, 8
	slli	t1, t1, 7
	slli	t2, t2, 9
	slli	t3, t3, 7
	slli	t4, t4, 8
	slli	t5, t5, 7
	slli	t6, t6, 10
	slli	s0, a6, 7
	slli	s9, s9, 8
	slli	a5, a0, 7
	slli	a6, s3, 9
	mv	s3, a3
	slli	s4, s4, 7
	slli	a3, s6, 8
	slli	s2, a2, 7
	fmv.w.x	fa3, s8
	fmv.w.x	fa2, a1
	add	s6, s11, s7
	add	s8, s3, s7
	add	a1, ra, s7
	sd	a1, 480(sp)                     # 8-byte Folded Spill
	add	s7, s7, a4
	sd	s7, 472(sp)                     # 8-byte Folded Spill
	add	s7, s11, s5
	add	a1, s3, s5
	add	a2, ra, s5
	sd	a2, 464(sp)                     # 8-byte Folded Spill
	add	s5, s5, a4
	sd	s5, 456(sp)                     # 8-byte Folded Spill
	mv	s5, a1
	lui	a0, 128
	add	a2, s11, a0
	sd	a2, 664(sp)                     # 8-byte Folded Spill
	add	a1, s3, a0
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	add	a1, ra, a0
	sd	a1, 448(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	lui	a2, 160
	add	a0, s11, a2
	sd	a0, 656(sp)                     # 8-byte Folded Spill
	add	a0, s3, a2
	add	a1, ra, a2
	sd	a1, 432(sp)                     # 8-byte Folded Spill
	add	a2, a2, a4
	sd	a2, 424(sp)                     # 8-byte Folded Spill
	lui	a1, 192
	add	a2, s11, a1
	sd	a2, 648(sp)                     # 8-byte Folded Spill
	add	a2, s3, a1
	sd	a2, 416(sp)                     # 8-byte Folded Spill
	add	a2, ra, a1
	sd	a2, 408(sp)                     # 8-byte Folded Spill
	add	a1, a1, a4
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	lui	a1, 224
	add	a2, s11, a1
	sd	a2, 640(sp)                     # 8-byte Folded Spill
	add	a2, s3, a1
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	add	a2, ra, a1
	sd	a2, 384(sp)                     # 8-byte Folded Spill
	add	a1, a1, a4
	sd	a1, 376(sp)                     # 8-byte Folded Spill
	add	a1, a4, a7
	sd	a1, 632(sp)                     # 8-byte Folded Spill
	add	a1, s3, a7
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	add	a7, a7, s11
	sd	a7, 360(sp)                     # 8-byte Folded Spill
	add	a1, a4, t0
	sd	a1, 624(sp)                     # 8-byte Folded Spill
	add	a1, s3, t0
	sd	a1, 352(sp)                     # 8-byte Folded Spill
	add	t0, t0, s11
	sd	t0, 344(sp)                     # 8-byte Folded Spill
	add	a1, a4, t1
	sd	a1, 616(sp)                     # 8-byte Folded Spill
	add	a1, s3, t1
	sd	a1, 336(sp)                     # 8-byte Folded Spill
	add	t1, t1, s11
	sd	t1, 328(sp)                     # 8-byte Folded Spill
	add	a1, a4, t2
	sd	a1, 608(sp)                     # 8-byte Folded Spill
	add	a1, s3, t2
	sd	a1, 320(sp)                     # 8-byte Folded Spill
	add	t2, t2, s11
	sd	t2, 312(sp)                     # 8-byte Folded Spill
	add	a1, a4, t3
	sd	a1, 600(sp)                     # 8-byte Folded Spill
	add	a1, s3, t3
	sd	a1, 304(sp)                     # 8-byte Folded Spill
	add	t3, t3, s11
	sd	t3, 296(sp)                     # 8-byte Folded Spill
	add	a1, a4, t4
	sd	a1, 592(sp)                     # 8-byte Folded Spill
	add	a1, s3, t4
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	add	t4, t4, s11
	sd	t4, 280(sp)                     # 8-byte Folded Spill
	add	a1, a4, t5
	sd	a1, 584(sp)                     # 8-byte Folded Spill
	add	a1, s3, t5
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	add	t5, t5, s11
	sd	t5, 264(sp)                     # 8-byte Folded Spill
	add	a1, a4, t6
	sd	a1, 576(sp)                     # 8-byte Folded Spill
	add	a1, s3, t6
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	add	t6, t6, s11
	sd	t6, 248(sp)                     # 8-byte Folded Spill
	add	a1, a4, s0
	sd	a1, 568(sp)                     # 8-byte Folded Spill
	add	a1, s3, s0
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	add	s0, s0, s11
	sd	s0, 232(sp)                     # 8-byte Folded Spill
	add	a1, a4, s9
	sd	a1, 560(sp)                     # 8-byte Folded Spill
	add	a1, s3, s9
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	add	s9, s9, s11
	sd	s9, 216(sp)                     # 8-byte Folded Spill
	mv	s9, a0
	add	a0, a4, a5
	sd	a0, 552(sp)                     # 8-byte Folded Spill
	add	a0, s3, a5
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	add	a5, a5, s11
	sd	a5, 200(sp)                     # 8-byte Folded Spill
	add	a0, a4, a6
	sd	a0, 544(sp)                     # 8-byte Folded Spill
	add	a0, s3, a6
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	add	a6, a6, s11
	sd	a6, 184(sp)                     # 8-byte Folded Spill
	add	a0, a4, s4
	sd	a0, 536(sp)                     # 8-byte Folded Spill
	add	a0, s3, s4
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	add	s4, s4, s11
	sd	s4, 168(sp)                     # 8-byte Folded Spill
	ld	s4, 56(sp)                      # 8-byte Folded Reload
	add	a0, a4, a3
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	add	a0, s3, a3
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	add	a3, a3, s11
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	add	a0, a4, s2
	sd	a0, 520(sp)                     # 8-byte Folded Spill
	add	a0, s3, s2
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	add	s2, s2, s11
	sd	s2, 136(sp)                     # 8-byte Folded Spill
	lui	a0, 32
	li	a1, 8
	sd	a1, 1008(sp)                    # 8-byte Folded Spill
	add	a1, s11, a0
	sd	a1, 512(sp)                     # 8-byte Folded Spill
	add	a1, s3, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	sd	ra, 496(sp)                     # 8-byte Folded Spill
	add	ra, ra, a0
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	a4, 488(sp)                     # 8-byte Folded Spill
	add	a0, a0, a4
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a1, 984(sp)                     # 8-byte Folded Reload
	add	a0, s3, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	a0, s11, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	fsw	fa4, 20(sp)                     # 4-byte Folded Spill
	fsw	fa3, 684(sp)                    # 4-byte Folded Spill
	fsw	fa2, 16(sp)                     # 4-byte Folded Spill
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
                                        #     Child Loop BB0_48 Depth 2
                                        #       Child Loop BB0_49 Depth 3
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
	slli	s0, s1, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi4)
	sd	a0, 1000(sp)                    # 8-byte Folded Spill
	add	s0, s0, a0
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s2, %pcrel_lo(.Lpcrel_hi5)(a1)
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_2
	j	.LBB0_74
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s10, 88(sp)                     # 8-byte Folded Spill
	lw	a0, 4(s0)
	flw	fa4, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 128(s0)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_3
	j	.LBB0_75
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s1, 1
	flw	fa4, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 8(s0)
	slli	a1, a1, 2
	ld	s10, 1000(sp)                   # 8-byte Folded Reload
	add	a1, a1, s10
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_4
	j	.LBB0_76
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s1, 2
	flw	fa4, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 12(s0)
	slli	a1, a1, 2
	add	a1, a1, s10
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_5
	j	.LBB0_77
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s1, 3
	flw	fa4, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 16(s0)
	slli	a1, a1, 2
	add	a1, a1, s10
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_6
	j	.LBB0_78
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s1, 4
	flw	fa4, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 20(s0)
	slli	a1, a1, 2
	add	a1, a1, s10
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_7
	j	.LBB0_79
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s1, 5
	flw	fa4, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 24(s0)
	slli	a1, a1, 2
	add	a1, a1, s10
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_8
	j	.LBB0_80
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s1, 6
	flw	fa4, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 28(s0)
	slli	a1, a1, 2
	add	a1, a1, s10
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_9
	j	.LBB0_81
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	sd	s1, 944(sp)                     # 8-byte Folded Spill
	addi	a0, s1, 7
	flw	fa3, 684(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	slli	a0, a0, 2
	add	a0, a0, s10
	fsw	fa5, 128(a0)
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 3
	sd	a0, 992(sp)                     # 8-byte Folded Spill
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	ld	ra, 640(sp)                     # 8-byte Folded Reload
	ld	s2, 416(sp)                     # 8-byte Folded Reload
	ld	a3, 648(sp)                     # 8-byte Folded Reload
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	ld	s0, 656(sp)                     # 8-byte Folded Reload
	sd	s4, 56(sp)                      # 8-byte Folded Spill
	mv	a4, s4
	ld	a5, 664(sp)                     # 8-byte Folded Reload
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	sd	s7, 64(sp)                      # 8-byte Folded Spill
	mv	a6, s7
	sd	s8, 40(sp)                      # 8-byte Folded Spill
	sd	s6, 72(sp)                      # 8-byte Folded Spill
	mv	a7, s6
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t1, 512(sp)                     # 8-byte Folded Reload
	sd	s11, 80(sp)                     # 8-byte Folded Spill
	mv	t2, s11
	sd	s3, 48(sp)                      # 8-byte Folded Spill
	mv	t3, s3
	flw	fa4, 20(sp)                     # 4-byte Folded Reload
	flw	fa2, 16(sp)                     # 4-byte Folded Reload
	mv	t6, s10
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
	sd	a1, 1104(sp)                    # 8-byte Folded Spill
	sd	a2, 1096(sp)                    # 8-byte Folded Spill
	mv	s11, a2
	sd	ra, 1088(sp)                    # 8-byte Folded Spill
	sd	s2, 1080(sp)                    # 8-byte Folded Spill
	sd	a3, 1072(sp)                    # 8-byte Folded Spill
	mv	s3, a3
	sd	s9, 1064(sp)                    # 8-byte Folded Spill
	mv	s4, s9
	sd	s0, 1056(sp)                    # 8-byte Folded Spill
	sd	a4, 1048(sp)                    # 8-byte Folded Spill
	mv	a1, a4
	sd	a5, 1040(sp)                    # 8-byte Folded Spill
	mv	a0, a5
	sd	s5, 1032(sp)                    # 8-byte Folded Spill
	mv	a2, s5
	sd	a6, 1024(sp)                    # 8-byte Folded Spill
	sd	s8, 1016(sp)                    # 8-byte Folded Spill
	mv	s5, s8
	mv	s6, a7
	mv	s7, t0
	mv	s8, t1
	mv	s9, t2
	mv	s10, t3
	ld	t4, 944(sp)                     # 8-byte Folded Reload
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
	add	t5, t5, t6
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
	ld	t6, 1000(sp)                    # 8-byte Folded Reload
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
	lui	s1, 1
	add	s11, s11, a3
	ld	a3, 1008(sp)                    # 8-byte Folded Reload
	bne	t4, a3, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 1104(sp)                    # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t3, t3, a0
	add	t2, t2, a0
	add	t1, t1, a0
	add	t0, t0, a0
	add	a7, a7, a0
	ld	s8, 1016(sp)                    # 8-byte Folded Reload
	add	s8, s8, a0
	ld	a6, 1024(sp)                    # 8-byte Folded Reload
	add	a6, a6, a0
	ld	s5, 1032(sp)                    # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a5, 1040(sp)                    # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 1048(sp)                    # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s0, 1056(sp)                    # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s9, 1064(sp)                    # 8-byte Folded Reload
	add	s9, s9, a0
	ld	a3, 1072(sp)                    # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s2, 1080(sp)                    # 8-byte Folded Reload
	add	s2, s2, a0
	ld	ra, 1088(sp)                    # 8-byte Folded Reload
	add	ra, ra, a0
	lui	t4, 256
	ld	a2, 1096(sp)                    # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 4
	bne	a1, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	ld	a1, 992(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	add	a1, a1, t6
	sd	a1, 504(sp)                     # 8-byte Folded Spill
	addi	a1, a1, 384
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	ld	s4, 944(sp)                     # 8-byte Folded Reload
	lui	a0, 32
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
	mv	a1, a7
	mv	a3, s4
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_32 Depth 4
	slli	a4, a3, 2
	add	a4, a4, t6
	flw	fa5, 384(a4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a5, 8
	mv	a2, a1
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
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
	bnez	a5, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a3, a3, 1
	fsw	fa5, 384(a4)
	add	a1, a1, s1
	ld	a2, 1008(sp)                    # 8-byte Folded Reload
	bne	a3, a2, .LBB0_31
# %bb.34:                               #   in Loop: Header=BB0_30 Depth=2
	addiw	a6, a6, 1
	add	a7, a7, t4
	li	a1, 4
	bne	a6, a1, .LBB0_30
# %bb.35:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	ld	a3, 520(sp)                     # 8-byte Folded Reload
	ld	a4, 160(sp)                     # 8-byte Folded Reload
	ld	a5, 528(sp)                     # 8-byte Folded Reload
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	ld	s0, 536(sp)                     # 8-byte Folded Reload
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	ld	a7, 544(sp)                     # 8-byte Folded Reload
	ld	t0, 208(sp)                     # 8-byte Folded Reload
	ld	t1, 552(sp)                     # 8-byte Folded Reload
	ld	t2, 224(sp)                     # 8-byte Folded Reload
	ld	t3, 560(sp)                     # 8-byte Folded Reload
	ld	t4, 240(sp)                     # 8-byte Folded Reload
	ld	t5, 568(sp)                     # 8-byte Folded Reload
	ld	t6, 256(sp)                     # 8-byte Folded Reload
	ld	s2, 576(sp)                     # 8-byte Folded Reload
	ld	s3, 272(sp)                     # 8-byte Folded Reload
	ld	s5, 584(sp)                     # 8-byte Folded Reload
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	s7, 592(sp)                     # 8-byte Folded Reload
	ld	s8, 304(sp)                     # 8-byte Folded Reload
	ld	s9, 600(sp)                     # 8-byte Folded Reload
	ld	s10, 320(sp)                    # 8-byte Folded Reload
	ld	s11, 608(sp)                    # 8-byte Folded Reload
	ld	ra, 336(sp)                     # 8-byte Folded Reload
	ld	s4, 616(sp)                     # 8-byte Folded Reload
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	sd	a0, 952(sp)                     # 8-byte Folded Spill
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	sd	a0, 936(sp)                     # 8-byte Folded Spill
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	sd	a0, 928(sp)                     # 8-byte Folded Spill
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	sd	a0, 920(sp)                     # 8-byte Folded Spill
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	sd	a0, 912(sp)                     # 8-byte Folded Spill
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
	sd	a6, 904(sp)                     # 8-byte Folded Spill
	sd	a2, 896(sp)                     # 8-byte Folded Spill
	sd	a2, 1104(sp)                    # 8-byte Folded Spill
	sd	a3, 888(sp)                     # 8-byte Folded Spill
	sd	a4, 880(sp)                     # 8-byte Folded Spill
	mv	a6, a4
	sd	a5, 872(sp)                     # 8-byte Folded Spill
	sd	s1, 864(sp)                     # 8-byte Folded Spill
	sd	s0, 856(sp)                     # 8-byte Folded Spill
	sd	a1, 848(sp)                     # 8-byte Folded Spill
	sd	a7, 840(sp)                     # 8-byte Folded Spill
	sd	t0, 832(sp)                     # 8-byte Folded Spill
	sd	t1, 824(sp)                     # 8-byte Folded Spill
	sd	t2, 816(sp)                     # 8-byte Folded Spill
	sd	t3, 808(sp)                     # 8-byte Folded Spill
	mv	a4, t3
	mv	t3, t1
	sd	t4, 800(sp)                     # 8-byte Folded Spill
	mv	a0, t4
	mv	t4, t2
	sd	t5, 792(sp)                     # 8-byte Folded Spill
	mv	t1, t5
	mv	t5, a4
	sd	t6, 784(sp)                     # 8-byte Folded Spill
	mv	t2, t6
	mv	t6, a0
	sd	s2, 776(sp)                     # 8-byte Folded Spill
	sd	s3, 768(sp)                     # 8-byte Folded Spill
	sd	s5, 760(sp)                     # 8-byte Folded Spill
	sd	s6, 752(sp)                     # 8-byte Folded Spill
	mv	a2, s6
	mv	s6, a7
	mv	a7, s2
	mv	a4, a5
	mv	a0, a6
	mv	a6, t1
	ld	a5, 1104(sp)                    # 8-byte Folded Reload
	sd	s7, 744(sp)                     # 8-byte Folded Spill
	mv	s2, s7
	sd	s8, 736(sp)                     # 8-byte Folded Spill
	mv	t1, s8
	mv	s8, t0
	sd	s9, 728(sp)                     # 8-byte Folded Spill
	sd	s9, 1064(sp)                    # 8-byte Folded Spill
	sd	s10, 720(sp)                    # 8-byte Folded Spill
	sd	s10, 1056(sp)                   # 8-byte Folded Spill
	mv	s10, t2
	mv	t2, s3
	mv	s3, s5
	mv	s5, a2
	sd	s11, 712(sp)                    # 8-byte Folded Spill
	sd	ra, 704(sp)                     # 8-byte Folded Spill
	mv	t0, ra
	mv	ra, t1
	sd	s4, 696(sp)                     # 8-byte Folded Spill
	mv	t1, s4
	ld	s9, 952(sp)                     # 8-byte Folded Reload
	ld	a2, 936(sp)                     # 8-byte Folded Reload
	sd	a2, 1080(sp)                    # 8-byte Folded Spill
	ld	a2, 928(sp)                     # 8-byte Folded Reload
	sd	a2, 1072(sp)                    # 8-byte Folded Spill
	ld	a2, 920(sp)                     # 8-byte Folded Reload
	sd	a2, 1016(sp)                    # 8-byte Folded Spill
	ld	s4, 912(sp)                     # 8-byte Folded Reload
	ld	s7, 944(sp)                     # 8-byte Folded Reload
.LBB0_37:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_38 Depth 4
	sd	t1, 1088(sp)                    # 8-byte Folded Spill
	sd	t0, 1096(sp)                    # 8-byte Folded Spill
	sd	s11, 1048(sp)                   # 8-byte Folded Spill
	sd	s9, 1104(sp)                    # 8-byte Folded Spill
	mv	s9, s4
	li	s4, 0
	sd	s7, 968(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
.Lpcrel_hi6:
	auipc	t0, %pcrel_hi(Xnorm)
.Lpcrel_hi7:
	auipc	t1, %pcrel_hi(DY)
	ld	a2, 1000(sp)                    # 8-byte Folded Reload
	add	a2, a2, s7
	sd	a2, 960(sp)                     # 8-byte Folded Spill
	flw	fa5, 512(a2)
	addi	s11, t0, %pcrel_lo(.Lpcrel_hi6)
	addi	t0, t1, %pcrel_lo(.Lpcrel_hi7)
	sd	s11, 976(sp)                    # 8-byte Folded Spill
	add	s11, s11, s9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	sd	s9, 992(sp)                     # 8-byte Folded Spill
	add	t0, t0, s9
	ld	t1, 984(sp)                     # 8-byte Folded Reload
	sd	s11, 1040(sp)                   # 8-byte Folded Spill
	add	s11, s11, t1
	sd	t0, 1032(sp)                    # 8-byte Folded Spill
	add	t0, t0, t1
	sd	t0, 1024(sp)                    # 8-byte Folded Spill
	mv	t0, s11
	li	s9, 8
	ld	s11, 1016(sp)                   # 8-byte Folded Reload
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	t1, ra
	mv	ra, a6
	mv	a6, t6
	mv	t6, t5
	mv	t5, t4
	mv	t4, t3
	mv	t3, s8
	ld	s8, 1040(sp)                    # 8-byte Folded Reload
	add	s8, s8, s4
	mv	s7, s2
	mv	s2, s5
	mv	s5, s3
	mv	s3, t2
	mv	t2, a7
	mv	a7, s10
	ld	s10, 1032(sp)                   # 8-byte Folded Reload
	add	s10, s10, s4
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	mv	a2, s6
	addi	s6, s8, 128
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	mv	s6, a2
	addi	a2, s10, 128
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 256
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 384
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 384
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 512
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 640
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 640
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 768
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 896
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1024
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1152
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1280
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1408
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1536
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1664
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1664
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1792
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s8, 1920
	mv	s8, t3
	mv	t3, t4
	mv	t4, t5
	mv	t5, t6
	mv	t6, a6
	mv	a6, ra
	mv	ra, t1
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s10, 1920
	mv	s10, a7
	mv	a7, t2
	mv	t2, s3
	mv	s3, s5
	mv	s5, s2
	mv	s2, s7
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, t0, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a2, 1024(sp)                    # 8-byte Folded Reload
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
	ld	a2, 1072(sp)                    # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 1080(sp)                    # 8-byte Folded Reload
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
	ld	a2, 1104(sp)                    # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 1088(sp)                    # 8-byte Folded Reload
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
	ld	a2, 1096(sp)                    # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 1048(sp)                    # 8-byte Folded Reload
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
	ld	a2, 1056(sp)                    # 8-byte Folded Reload
	add	a2, a2, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 1064(sp)                    # 8-byte Folded Reload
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
	add	a2, t1, s4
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
	add	a2, s5, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, s3, s4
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
	add	a2, a7, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, s10, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, a6, s4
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
	add	a2, s8, s4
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
	add	a2, a1, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	a2, s0, s4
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
	add	a2, a4, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a0, s4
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
	add	a2, a5, s4
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s9, s9, -1
	lui	a2, 32
	add	s4, s4, a2
	bnez	s9, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_37 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a2, 960(sp)                     # 8-byte Folded Reload
	fsw	fa5, 512(a2)
	ld	s7, 968(sp)                     # 8-byte Folded Reload
	addi	s7, s7, 1
	lui	t0, 1
	ld	s4, 992(sp)                     # 8-byte Folded Reload
	add	s4, s4, t0
	add	s11, s11, t0
	sd	s11, 1016(sp)                   # 8-byte Folded Spill
	ld	a2, 1072(sp)                    # 8-byte Folded Reload
	add	a2, a2, t0
	sd	a2, 1072(sp)                    # 8-byte Folded Spill
	ld	a2, 1080(sp)                    # 8-byte Folded Reload
	add	a2, a2, t0
	sd	a2, 1080(sp)                    # 8-byte Folded Spill
	ld	a2, 1104(sp)                    # 8-byte Folded Reload
	add	a2, a2, t0
	sd	a2, 1104(sp)                    # 8-byte Folded Spill
	ld	a2, 1088(sp)                    # 8-byte Folded Reload
	add	a2, a2, t0
	sd	a2, 1088(sp)                    # 8-byte Folded Spill
	ld	a2, 1096(sp)                    # 8-byte Folded Reload
	add	a2, a2, t0
	sd	a2, 1096(sp)                    # 8-byte Folded Spill
	ld	s9, 1048(sp)                    # 8-byte Folded Reload
	add	s11, s9, t0
	ld	a2, 1056(sp)                    # 8-byte Folded Reload
	add	a2, a2, t0
	sd	a2, 1056(sp)                    # 8-byte Folded Spill
	ld	a2, 1064(sp)                    # 8-byte Folded Reload
	add	a2, a2, t0
	sd	a2, 1064(sp)                    # 8-byte Folded Spill
	add	ra, ra, t0
	add	s2, s2, t0
	add	s5, s5, t0
	add	s3, s3, t0
	add	t2, t2, t0
	add	a7, a7, t0
	add	s10, s10, t0
	add	a6, a6, t0
	add	t6, t6, t0
	add	t5, t5, t0
	add	t4, t4, t0
	add	t3, t3, t0
	add	s8, s8, t0
	add	s6, s6, t0
	add	a1, a1, t0
	add	s0, s0, t0
	add	s1, s1, t0
	add	a4, a4, t0
	add	a0, a0, t0
	add	a3, a3, t0
	add	a5, a5, t0
	ld	a2, 1008(sp)                    # 8-byte Folded Reload
	ld	t0, 1096(sp)                    # 8-byte Folded Reload
	ld	t1, 1088(sp)                    # 8-byte Folded Reload
	ld	s9, 1104(sp)                    # 8-byte Folded Reload
	bne	s7, a2, .LBB0_37
# %bb.40:                               #   in Loop: Header=BB0_36 Depth=2
	ld	a6, 904(sp)                     # 8-byte Folded Reload
	addiw	a6, a6, 1
	lui	a0, 256
	ld	a1, 912(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 912(sp)                     # 8-byte Folded Spill
	ld	a1, 920(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 920(sp)                     # 8-byte Folded Spill
	ld	a1, 928(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 928(sp)                     # 8-byte Folded Spill
	ld	a1, 936(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 936(sp)                     # 8-byte Folded Spill
	ld	a1, 952(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 952(sp)                     # 8-byte Folded Spill
	ld	s4, 696(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	ra, 704(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s11, 712(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s10, 720(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s9, 728(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s8, 736(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s7, 744(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s6, 752(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s5, 760(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s3, 768(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s2, 776(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	t6, 784(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 792(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 800(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t3, 808(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t2, 816(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t1, 824(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 832(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 840(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a1, 848(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	s0, 856(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 864(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 872(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 880(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 888(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 896(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 4
	bne	a6, a0, .LBB0_36
# %bb.41:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 640
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a2, 520(sp)                     # 8-byte Folded Reload
	ld	a3, 136(sp)                     # 8-byte Folded Reload
	ld	a4, 528(sp)                     # 8-byte Folded Reload
	ld	a5, 152(sp)                     # 8-byte Folded Reload
	ld	s1, 536(sp)                     # 8-byte Folded Reload
	ld	s0, 168(sp)                     # 8-byte Folded Reload
	ld	a1, 544(sp)                     # 8-byte Folded Reload
	ld	a7, 184(sp)                     # 8-byte Folded Reload
	ld	t0, 552(sp)                     # 8-byte Folded Reload
	ld	t1, 200(sp)                     # 8-byte Folded Reload
	ld	t3, 560(sp)                     # 8-byte Folded Reload
	ld	t4, 216(sp)                     # 8-byte Folded Reload
	ld	s9, 568(sp)                     # 8-byte Folded Reload
	ld	s7, 232(sp)                     # 8-byte Folded Reload
	ld	s6, 576(sp)                     # 8-byte Folded Reload
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	s10, 584(sp)                    # 8-byte Folded Reload
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	ld	s5, 592(sp)                     # 8-byte Folded Reload
	ld	s8, 280(sp)                     # 8-byte Folded Reload
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	sd	a0, 936(sp)                     # 8-byte Folded Spill
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	sd	a0, 928(sp)                     # 8-byte Folded Spill
	ld	s3, 608(sp)                     # 8-byte Folded Reload
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	sd	a0, 920(sp)                     # 8-byte Folded Spill
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	sd	a0, 912(sp)                     # 8-byte Folded Spill
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	sd	a0, 904(sp)                     # 8-byte Folded Spill
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	sd	a0, 896(sp)                     # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	sd	a0, 888(sp)                     # 8-byte Folded Spill
	ld	s2, 632(sp)                     # 8-byte Folded Reload
	ld	t6, 360(sp)                     # 8-byte Folded Reload
	ld	s4, 672(sp)                     # 8-byte Folded Reload
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_43 Depth 3
                                        #         Child Loop BB0_44 Depth 4
	sd	s4, 872(sp)                     # 8-byte Folded Spill
	sd	s2, 880(sp)                     # 8-byte Folded Spill
	sd	a6, 864(sp)                     # 8-byte Folded Spill
	sd	a2, 856(sp)                     # 8-byte Folded Spill
	mv	s2, a2
	sd	a3, 848(sp)                     # 8-byte Folded Spill
	sd	a4, 840(sp)                     # 8-byte Folded Spill
	sd	a5, 832(sp)                     # 8-byte Folded Spill
	sd	s1, 824(sp)                     # 8-byte Folded Spill
	sd	s0, 816(sp)                     # 8-byte Folded Spill
	sd	a1, 808(sp)                     # 8-byte Folded Spill
	mv	t2, a1
	sd	a7, 800(sp)                     # 8-byte Folded Spill
	sd	t0, 792(sp)                     # 8-byte Folded Spill
	sd	t1, 784(sp)                     # 8-byte Folded Spill
	sd	t3, 776(sp)                     # 8-byte Folded Spill
	mv	a1, t3
	mv	t3, t0
	sd	t4, 768(sp)                     # 8-byte Folded Spill
	sd	s9, 760(sp)                     # 8-byte Folded Spill
	mv	t5, s9
	mv	s9, t1
	mv	t1, s0
	mv	s0, s1
	mv	s1, a5
	mv	a5, a4
	mv	a4, a3
	sd	s7, 752(sp)                     # 8-byte Folded Spill
	mv	a2, s7
	mv	s7, a1
	sd	s6, 744(sp)                     # 8-byte Folded Spill
	sd	ra, 736(sp)                     # 8-byte Folded Spill
	mv	s4, t6
	mv	t6, a2
	sd	s10, 728(sp)                    # 8-byte Folded Spill
	mv	a6, s10
	mv	a2, s3
	mv	s3, s6
	sd	s11, 720(sp)                    # 8-byte Folded Spill
	mv	t0, s11
	mv	s6, ra
	sd	s5, 712(sp)                     # 8-byte Folded Spill
	sd	s8, 704(sp)                     # 8-byte Folded Spill
	mv	a3, s8
	ld	s11, 936(sp)                    # 8-byte Folded Reload
	ld	a1, 928(sp)                     # 8-byte Folded Reload
	sd	a2, 696(sp)                     # 8-byte Folded Spill
	ld	s8, 920(sp)                     # 8-byte Folded Reload
	ld	s10, 912(sp)                    # 8-byte Folded Reload
	ld	a0, 904(sp)                     # 8-byte Folded Reload
	sd	a0, 1104(sp)                    # 8-byte Folded Spill
	ld	a0, 896(sp)                     # 8-byte Folded Reload
	sd	a0, 1096(sp)                    # 8-byte Folded Spill
	ld	a0, 888(sp)                     # 8-byte Folded Reload
	sd	a0, 1088(sp)                    # 8-byte Folded Spill
	ld	a0, 880(sp)                     # 8-byte Folded Reload
	sd	a0, 1080(sp)                    # 8-byte Folded Spill
	sd	s4, 688(sp)                     # 8-byte Folded Spill
	sd	s4, 992(sp)                     # 8-byte Folded Spill
	ld	ra, 872(sp)                     # 8-byte Folded Reload
	ld	s4, 944(sp)                     # 8-byte Folded Reload
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_44 Depth 4
	sd	s10, 1048(sp)                   # 8-byte Folded Spill
	sd	s8, 1056(sp)                    # 8-byte Folded Spill
	sd	a1, 1064(sp)                    # 8-byte Folded Spill
	sd	a2, 1072(sp)                    # 8-byte Folded Spill
	li	a2, 0
	sd	s4, 960(sp)                     # 8-byte Folded Spill
	slli	a0, s4, 2
	ld	a1, 1000(sp)                    # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 952(sp)                     # 8-byte Folded Spill
	flw	fa5, 640(a0)
.Lpcrel_hi8:
	auipc	a0, %pcrel_hi(DXnorm)
	addi	s4, a0, %pcrel_lo(.Lpcrel_hi8)
	add	s4, s4, ra
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	s8, 976(sp)                     # 8-byte Folded Reload
	sd	ra, 968(sp)                     # 8-byte Folded Spill
	add	s8, s8, ra
	ld	ra, 984(sp)                     # 8-byte Folded Reload
	sd	s4, 1040(sp)                    # 8-byte Folded Spill
	add	s4, s4, ra
	sd	s4, 1024(sp)                    # 8-byte Folded Spill
	sd	s8, 1032(sp)                    # 8-byte Folded Spill
	add	s8, s8, ra
	sd	s8, 1016(sp)                    # 8-byte Folded Spill
	li	s10, 8
	ld	s8, 992(sp)                     # 8-byte Folded Reload
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        #       Parent Loop BB0_43 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	ld	a0, 1040(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	mv	s4, s11
	mv	s11, t3
	mv	t3, a7
	mv	a7, s7
	mv	ra, a3
	mv	s7, s2
	ld	a3, 1032(sp)                    # 8-byte Folded Reload
	add	a3, a3, a2
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	s2, a0, 128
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
	vle32.v	v1, (s2)
	#NO_APP
	addi	a1, a3, 128
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 256
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 384
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 384
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 512
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 640
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 640
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 768
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 896
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 1024
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 1152
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 1280
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 1408
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 1536
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 1664
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 1664
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 1792
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a0, a0, 1920
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 1920
	mv	s2, s7
	mv	a3, ra
	mv	s7, a7
	mv	a7, t3
	mv	t3, s11
	mv	s11, s4
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	ld	a0, 1024(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 1016(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, s8, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 1080(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	ld	a0, 1088(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 1096(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	ld	a0, 1104(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 1048(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	ld	a0, 1056(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 1072(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	ld	a0, 1064(sp)                    # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s4, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, ra, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s5, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, t0, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a6, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, s6, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s3, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, t6, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, t5, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, t4, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s7, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, s9, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, t3, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, a7, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, t2, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, t1, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s0, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, s1, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a5, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	add	a0, a4, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, s2, a2
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s10, s10, -1
	lui	a0, 32
	add	a2, a2, a0
	bnez	s10, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_43 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a0, 952(sp)                     # 8-byte Folded Reload
	fsw	fa5, 640(a0)
	ld	s4, 960(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 1
	lui	a0, 1
	ld	ra, 968(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	add	s8, s8, a0
	sd	s8, 992(sp)                     # 8-byte Folded Spill
	ld	a1, 1080(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1080(sp)                    # 8-byte Folded Spill
	ld	a1, 1088(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1088(sp)                    # 8-byte Folded Spill
	ld	a1, 1096(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1096(sp)                    # 8-byte Folded Spill
	ld	a1, 1104(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1104(sp)                    # 8-byte Folded Spill
	ld	s10, 1048(sp)                   # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s8, 1056(sp)                    # 8-byte Folded Reload
	add	s8, s8, a0
	ld	a2, 1072(sp)                    # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a1, 1064(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	add	s11, s11, a0
	add	a3, a3, a0
	add	s5, s5, a0
	add	t0, t0, a0
	add	a6, a6, a0
	add	s6, s6, a0
	add	s3, s3, a0
	add	t6, t6, a0
	add	t5, t5, a0
	add	t4, t4, a0
	add	s7, s7, a0
	add	s9, s9, a0
	add	t3, t3, a0
	add	a7, a7, a0
	add	t2, t2, a0
	add	t1, t1, a0
	add	s0, s0, a0
	add	s1, s1, a0
	add	a5, a5, a0
	add	a4, a4, a0
	add	s2, s2, a0
	ld	a0, 1008(sp)                    # 8-byte Folded Reload
	bne	s4, a0, .LBB0_43
# %bb.46:                               #   in Loop: Header=BB0_42 Depth=2
	ld	a6, 864(sp)                     # 8-byte Folded Reload
	addiw	a6, a6, 1
	lui	a0, 256
	ld	s4, 872(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	t6, 688(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s2, 880(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	a1, 888(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 888(sp)                     # 8-byte Folded Spill
	ld	a1, 896(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 896(sp)                     # 8-byte Folded Spill
	ld	a1, 904(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 904(sp)                     # 8-byte Folded Spill
	ld	a1, 912(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 912(sp)                     # 8-byte Folded Spill
	ld	a1, 920(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 920(sp)                     # 8-byte Folded Spill
	ld	s3, 696(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a1, 928(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 928(sp)                     # 8-byte Folded Spill
	ld	a1, 936(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 936(sp)                     # 8-byte Folded Spill
	ld	s8, 704(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s5, 712(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s11, 720(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s10, 728(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	ra, 736(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s6, 744(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s7, 752(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s9, 760(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	t4, 768(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t3, 776(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t1, 784(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 792(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 800(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a1, 808(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	s0, 816(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 824(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 832(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 840(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 848(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	lui	t2, 256
	ld	a2, 856(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	t5, 944(sp)                     # 8-byte Folded Reload
	li	a0, 4
	bne	a6, a0, .LBB0_42
# %bb.47:                               #   in Loop: Header=BB0_1 Depth=1
	li	t1, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	addi	a1, a0, 768
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	t3, 96(sp)                      # 8-byte Folded Reload
	ld	a6, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 72(sp)                      # 8-byte Folded Reload
	ld	s10, 64(sp)                     # 8-byte Folded Reload
	lui	a0, 32
	ld	s1, 1000(sp)                    # 8-byte Folded Reload
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_49 Depth 3
                                        #         Child Loop BB0_50 Depth 4
	mv	a1, t3
	mv	a3, t5
.LBB0_49:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_50 Depth 4
	slli	a4, a3, 2
	add	a4, a4, s1
	flw	fa5, 768(a4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a5, 8
	mv	a2, a1
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_49 Depth=3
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
	bnez	a5, .LBB0_50
# %bb.51:                               #   in Loop: Header=BB0_49 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a3, a3, 1
	fsw	fa5, 768(a4)
	lui	a2, 1
	add	a1, a1, a2
	ld	a2, 1008(sp)                    # 8-byte Folded Reload
	bne	a3, a2, .LBB0_49
# %bb.52:                               #   in Loop: Header=BB0_48 Depth=2
	addiw	t1, t1, 1
	add	t3, t3, t2
	li	a1, 4
	bne	t1, a1, .LBB0_48
# %bb.53:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a2, 640(sp)                     # 8-byte Folded Reload
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	ld	a4, 384(sp)                     # 8-byte Folded Reload
	ld	a5, 648(sp)                     # 8-byte Folded Reload
	ld	s1, 400(sp)                     # 8-byte Folded Reload
	ld	t2, 408(sp)                     # 8-byte Folded Reload
	ld	t5, 656(sp)                     # 8-byte Folded Reload
	ld	t6, 424(sp)                     # 8-byte Folded Reload
	ld	s5, 432(sp)                     # 8-byte Folded Reload
	ld	s2, 664(sp)                     # 8-byte Folded Reload
	ld	s4, 440(sp)                     # 8-byte Folded Reload
	ld	s8, 448(sp)                     # 8-byte Folded Reload
	ld	ra, 456(sp)                     # 8-byte Folded Reload
	ld	s11, 464(sp)                    # 8-byte Folded Reload
	ld	s6, 472(sp)                     # 8-byte Folded Reload
	ld	s7, 480(sp)                     # 8-byte Folded Reload
	ld	s9, 512(sp)                     # 8-byte Folded Reload
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	ld	t0, 496(sp)                     # 8-byte Folded Reload
	ld	t1, 488(sp)                     # 8-byte Folded Reload
	mv	t3, a6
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
	sd	a1, 1080(sp)                    # 8-byte Folded Spill
	sd	a2, 1072(sp)                    # 8-byte Folded Spill
	sd	a3, 1064(sp)                    # 8-byte Folded Spill
	mv	a1, a3
	sd	a4, 1056(sp)                    # 8-byte Folded Spill
	mv	a0, a4
	sd	a5, 1048(sp)                    # 8-byte Folded Spill
	sd	s1, 1040(sp)                    # 8-byte Folded Spill
	mv	a6, s1
	sd	t2, 1032(sp)                    # 8-byte Folded Spill
	sd	t5, 1024(sp)                    # 8-byte Folded Spill
	sd	t5, 1088(sp)                    # 8-byte Folded Spill
	sd	t6, 1016(sp)                    # 8-byte Folded Spill
	sd	t6, 1104(sp)                    # 8-byte Folded Spill
	sd	s5, 992(sp)                     # 8-byte Folded Spill
	sd	s5, 1096(sp)                    # 8-byte Folded Spill
	sd	s2, 976(sp)                     # 8-byte Folded Spill
	sd	s4, 968(sp)                     # 8-byte Folded Spill
	sd	s8, 960(sp)                     # 8-byte Folded Spill
	sd	s10, 952(sp)                    # 8-byte Folded Spill
	sd	ra, 936(sp)                     # 8-byte Folded Spill
	sd	s11, 928(sp)                    # 8-byte Folded Spill
	sd	s3, 920(sp)                     # 8-byte Folded Spill
	sd	s6, 912(sp)                     # 8-byte Folded Spill
	sd	s7, 904(sp)                     # 8-byte Folded Spill
	sd	s9, 896(sp)                     # 8-byte Folded Spill
	sd	s0, 888(sp)                     # 8-byte Folded Spill
	mv	s5, s0
	sd	a7, 880(sp)                     # 8-byte Folded Spill
	mv	t5, a7
	sd	t0, 872(sp)                     # 8-byte Folded Spill
	mv	t6, t0
	sd	t1, 864(sp)                     # 8-byte Folded Spill
	mv	a7, t1
	sd	t3, 856(sp)                     # 8-byte Folded Spill
	mv	t0, t3
	ld	t3, 944(sp)                     # 8-byte Folded Reload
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
	slli	t4, t3, 2
	ld	a3, 1000(sp)                    # 8-byte Folded Reload
	add	t4, t4, a3
	li	t1, 32
	mv	s0, t6
	mv	a3, a7
	mv	a4, t0
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	t1, .LBB0_56
# %bb.57:                               #   in Loop: Header=BB0_55 Depth=3
	li	s0, 32
	mv	s1, s9
	mv	a3, s5
	mv	a4, t5
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	s0, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_55 Depth=3
	li	s0, 32
	mv	s1, s3
	mv	a3, s6
	mv	a4, s7
	mv	t1, a6
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	s0, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_55 Depth=3
	li	s0, 32
	mv	s1, s10
	mv	a3, ra
	mv	a4, s11
	mv	a6, t2
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	s0, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_55 Depth=3
	li	s0, 32
	mv	s1, s2
	mv	a3, s4
	mv	a4, s8
	ld	t2, 1088(sp)                    # 8-byte Folded Reload
.LBB0_64:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	s0, .LBB0_64
# %bb.65:                               #   in Loop: Header=BB0_55 Depth=3
	li	s0, 32
	mv	s1, t2
	ld	a3, 1104(sp)                    # 8-byte Folded Reload
	ld	a4, 1096(sp)                    # 8-byte Folded Reload
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a3)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	s0, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_55 Depth=3
	li	s0, 32
	mv	s1, a5
	mv	a3, a5
	mv	a4, t1
	mv	a5, a6
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a4)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	s0, .LBB0_68
# %bb.69:                               #   in Loop: Header=BB0_55 Depth=3
	li	s0, 32
	mv	a3, a2
	mv	a4, a1
	mv	a5, a0
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        #       Parent Loop BB0_55 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	flw	fa5, 768(t4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a4)
	#NO_APP
	flw	fa5, 640(t4)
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
	vfmv.v.f	v3, fa2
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
	bnez	s0, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_55 Depth=3
	addi	t3, t3, 1
	lui	a3, 1
	add	t0, t0, a3
	add	a7, a7, a3
	add	t6, t6, a3
	add	t5, t5, a3
	add	s5, s5, a3
	add	s9, s9, a3
	add	s7, s7, a3
	add	s6, s6, a3
	add	s3, s3, a3
	add	s11, s11, a3
	add	ra, ra, a3
	add	s10, s10, a3
	add	s8, s8, a3
	add	s4, s4, a3
	add	s2, s2, a3
	ld	a4, 1096(sp)                    # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 1096(sp)                    # 8-byte Folded Spill
	ld	a4, 1104(sp)                    # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 1104(sp)                    # 8-byte Folded Spill
	add	t2, t2, a3
	sd	t2, 1088(sp)                    # 8-byte Folded Spill
	add	t2, a6, a3
	add	a6, t1, a3
	add	a5, s1, a3
	add	a0, a0, a3
	add	a1, a1, a3
	add	a2, a2, a3
	ld	a3, 1008(sp)                    # 8-byte Folded Reload
	bne	t3, a3, .LBB0_55
# %bb.72:                               #   in Loop: Header=BB0_54 Depth=2
	ld	a1, 1080(sp)                    # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	ld	t3, 856(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t1, 864(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 872(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 880(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	s0, 888(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s9, 896(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s7, 904(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s6, 912(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s3, 920(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s11, 928(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	ra, 936(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s10, 952(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s8, 960(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s4, 968(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s2, 976(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	s5, 992(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	t6, 1016(sp)                    # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 1024(sp)                    # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t2, 1032(sp)                    # 8-byte Folded Reload
	add	t2, t2, a0
	ld	s1, 1040(sp)                    # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 1048(sp)                    # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 1056(sp)                    # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 1064(sp)                    # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 1072(sp)                    # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 4
	bne	a1, a0, .LBB0_54
# %bb.73:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s10, 88(sp)                     # 8-byte Folded Reload
	addi	s10, s10, 1
	ld	s1, 944(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 8
	ld	a0, 1008(sp)                    # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 1008(sp)                    # 8-byte Folded Spill
	ld	s3, 48(sp)                      # 8-byte Folded Reload
	lui	a1, 8
	add	s3, s3, a1
	ld	s11, 80(sp)                     # 8-byte Folded Reload
	add	s11, s11, a1
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 512(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	s6, 72(sp)                      # 8-byte Folded Reload
	add	s6, s6, a1
	ld	s8, 40(sp)                      # 8-byte Folded Reload
	add	s8, s8, a1
	ld	s7, 64(sp)                      # 8-byte Folded Reload
	add	s7, s7, a1
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	add	s5, s5, a1
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	s4, 56(sp)                      # 8-byte Folded Reload
	add	s4, s4, a1
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 656(sp)                     # 8-byte Folded Spill
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	add	s9, s9, a1
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 648(sp)                     # 8-byte Folded Spill
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 640(sp)                     # 8-byte Folded Spill
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 672(sp)                     # 8-byte Folded Spill
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 632(sp)                     # 8-byte Folded Spill
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 624(sp)                     # 8-byte Folded Spill
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 616(sp)                     # 8-byte Folded Spill
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 608(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 600(sp)                     # 8-byte Folded Spill
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 592(sp)                     # 8-byte Folded Spill
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 584(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 576(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 568(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 560(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 552(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 544(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 536(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 536(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 520(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 488(sp)                     # 8-byte Folded Spill
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 496(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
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
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	s10, a0, .LBB0_82
	j	.LBB0_1
.LBB0_74:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_2
.LBB0_75:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_3
.LBB0_76:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_4
.LBB0_77:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_5
.LBB0_78:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_6
.LBB0_79:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_7
.LBB0_80:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_8
.LBB0_81:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_9
.LBB0_82:
	ld	ra, 1208(sp)                    # 8-byte Folded Reload
	ld	s0, 1200(sp)                    # 8-byte Folded Reload
	ld	s1, 1192(sp)                    # 8-byte Folded Reload
	ld	s2, 1184(sp)                    # 8-byte Folded Reload
	ld	s3, 1176(sp)                    # 8-byte Folded Reload
	ld	s4, 1168(sp)                    # 8-byte Folded Reload
	ld	s5, 1160(sp)                    # 8-byte Folded Reload
	ld	s6, 1152(sp)                    # 8-byte Folded Reload
	ld	s7, 1144(sp)                    # 8-byte Folded Reload
	ld	s8, 1136(sp)                    # 8-byte Folded Reload
	ld	s9, 1128(sp)                    # 8-byte Folded Reload
	ld	s10, 1120(sp)                   # 8-byte Folded Reload
	ld	s11, 1112(sp)                   # 8-byte Folded Reload
	addi	sp, sp, 1216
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
