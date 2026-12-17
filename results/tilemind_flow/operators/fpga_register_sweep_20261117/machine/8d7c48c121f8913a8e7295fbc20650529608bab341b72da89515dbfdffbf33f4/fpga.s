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
	addi	sp, sp, -1376
	sd	ra, 1368(sp)                    # 8-byte Folded Spill
	sd	s0, 1360(sp)                    # 8-byte Folded Spill
	sd	s1, 1352(sp)                    # 8-byte Folded Spill
	sd	s2, 1344(sp)                    # 8-byte Folded Spill
	sd	s3, 1336(sp)                    # 8-byte Folded Spill
	sd	s4, 1328(sp)                    # 8-byte Folded Spill
	sd	s5, 1320(sp)                    # 8-byte Folded Spill
	sd	s6, 1312(sp)                    # 8-byte Folded Spill
	sd	s7, 1304(sp)                    # 8-byte Folded Spill
	sd	s8, 1296(sp)                    # 8-byte Folded Spill
	sd	s9, 1288(sp)                    # 8-byte Folded Spill
	sd	s10, 1280(sp)                   # 8-byte Folded Spill
	sd	s11, 1272(sp)                   # 8-byte Folded Spill
	sd	zero, 648(sp)                   # 8-byte Folded Spill
	li	s2, 0
	li	s4, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DY)
	lui	a6, 2
	lui	a7, 3
	lui	t0, 4
	lui	t1, 5
	lui	t2, 6
	lui	t3, 7
	lui	t4, 8
	lui	t5, 9
	lui	t6, 10
	lui	s3, 11
	lui	s1, 12
.Lpcrel_hi2:
	auipc	s0, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(DX)
	lui	a3, 260096
	fmv.w.x	fa4, zero
	lui	a4, 290816
	addi	a5, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s5, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a1, s0, %pcrel_lo(.Lpcrel_hi2)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fa3, a3
	fmv.w.x	fa2, a4
	add	a0, s5, a6
	sd	a0, 616(sp)                     # 8-byte Folded Spill
	add	a0, s5, a7
	sd	a0, 608(sp)                     # 8-byte Folded Spill
	add	a0, s5, t0
	sd	a0, 600(sp)                     # 8-byte Folded Spill
	add	a0, s5, t1
	sd	a0, 592(sp)                     # 8-byte Folded Spill
	add	a0, s5, t2
	sd	a0, 584(sp)                     # 8-byte Folded Spill
	add	a0, s5, t3
	sd	a0, 576(sp)                     # 8-byte Folded Spill
	add	a0, s5, t4
	sd	a0, 568(sp)                     # 8-byte Folded Spill
	add	a0, s5, t5
	sd	a0, 560(sp)                     # 8-byte Folded Spill
	add	a0, s5, t6
	sd	a0, 552(sp)                     # 8-byte Folded Spill
	add	a0, s5, s3
	sd	a0, 544(sp)                     # 8-byte Folded Spill
	add	a6, a6, a5
	sd	a6, 536(sp)                     # 8-byte Folded Spill
	add	a7, a7, a5
	sd	a7, 528(sp)                     # 8-byte Folded Spill
	add	t0, t0, a5
	sd	t0, 520(sp)                     # 8-byte Folded Spill
	add	t1, t1, a5
	sd	t1, 512(sp)                     # 8-byte Folded Spill
	add	t2, t2, a5
	sd	t2, 504(sp)                     # 8-byte Folded Spill
	add	t3, t3, a5
	sd	t3, 496(sp)                     # 8-byte Folded Spill
	add	t4, t4, a5
	sd	t4, 488(sp)                     # 8-byte Folded Spill
	add	t5, t5, a5
	sd	t5, 480(sp)                     # 8-byte Folded Spill
	add	t6, t6, a5
	sd	t6, 472(sp)                     # 8-byte Folded Spill
	add	s3, s3, a5
	sd	s3, 464(sp)                     # 8-byte Folded Spill
	add	a0, s5, s1
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	add	s1, s1, a5
	sd	s1, 448(sp)                     # 8-byte Folded Spill
	lui	a0, 13
	add	a3, s5, a0
	sd	a3, 440(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	lui	a0, 14
	add	a3, s5, a0
	sd	a3, 424(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	lui	a0, 15
	add	a3, s5, a0
	sd	a3, 408(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	lui	a0, 16
	add	a3, s5, a0
	sd	a3, 392(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	lui	a0, 17
	add	a3, s5, a0
	sd	a3, 376(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	lui	a0, 18
	add	a3, s5, a0
	sd	a3, 360(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	lui	a0, 19
	add	a3, s5, a0
	sd	a3, 344(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	lui	a0, 20
	add	a3, s5, a0
	sd	a3, 328(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	lui	a0, 21
	add	a3, s5, a0
	sd	a3, 312(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	lui	a0, 22
	add	a3, s5, a0
	sd	a3, 296(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	lui	a0, 23
	add	a3, s5, a0
	sd	a3, 280(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	lui	a0, 24
	add	a3, s5, a0
	sd	a3, 264(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	lui	a0, 25
	add	a3, s5, a0
	sd	a3, 248(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	lui	a0, 26
	add	a3, s5, a0
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	lui	a0, 27
	add	a3, s5, a0
	sd	a3, 216(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	lui	a0, 28
	add	a3, s5, a0
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	lui	a0, 29
	add	a3, s5, a0
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	lui	a0, 30
	add	a3, s5, a0
	sd	a3, 168(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	lui	a0, 31
	add	a3, s5, a0
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	add	a0, a0, a5
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	lui	a0, 64
	add	a3, a5, a0
	sd	a3, 760(sp)                     # 8-byte Folded Spill
	add	s6, s5, a0
	add	a3, a1, a0
	sd	a3, 752(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	lui	a0, 96
	add	a3, a5, a0
	sd	a3, 744(sp)                     # 8-byte Folded Spill
	add	s7, s5, a0
	add	a3, a1, a0
	sd	a3, 736(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	lui	a0, 128
	add	a3, a5, a0
	sd	a3, 728(sp)                     # 8-byte Folded Spill
	add	s8, s5, a0
	add	a3, a1, a0
	sd	a3, 720(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	lui	a0, 160
	add	a3, a5, a0
	sd	a3, 712(sp)                     # 8-byte Folded Spill
	add	s10, s5, a0
	add	a3, a1, a0
	sd	a3, 704(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	lui	a0, 192
	add	a3, a5, a0
	sd	a3, 696(sp)                     # 8-byte Folded Spill
	add	s11, s5, a0
	add	a3, a1, a0
	sd	a3, 688(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	lui	a0, 224
	add	a3, a5, a0
	sd	a3, 680(sp)                     # 8-byte Folded Spill
	add	a3, s5, a0
	sd	a3, 640(sp)                     # 8-byte Folded Spill
	add	a3, a1, a0
	sd	a3, 672(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	lui	a0, 32
	lui	s3, 1
	li	a3, 8
	sd	a3, 1184(sp)                    # 8-byte Folded Spill
	li	s9, 128
	add	a3, a5, a0
	sd	a3, 664(sp)                     # 8-byte Folded Spill
	add	a3, s5, a0
	sd	a3, 632(sp)                     # 8-byte Folded Spill
	add	a3, s5, s3
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	sd	a1, 768(sp)                     # 8-byte Folded Spill
	add	a1, a1, a0
	sd	a1, 656(sp)                     # 8-byte Folded Spill
	sd	a5, 776(sp)                     # 8-byte Folded Spill
	add	a5, a5, s3
	sd	a5, 80(sp)                      # 8-byte Folded Spill
	sd	a2, 624(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	fsw	fa4, 12(sp)                     # 4-byte Folded Spill
	fsw	fa3, 788(sp)                    # 4-byte Folded Spill
	fsw	fa2, 8(sp)                      # 4-byte Folded Spill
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
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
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
                                        #     Child Loop BB0_76 Depth 2
                                        #       Child Loop BB0_77 Depth 3
                                        #         Child Loop BB0_78 Depth 4
                                        #     Child Loop BB0_82 Depth 2
                                        #       Child Loop BB0_83 Depth 3
                                        #         Child Loop BB0_84 Depth 4
                                        #         Child Loop BB0_86 Depth 4
                                        #         Child Loop BB0_88 Depth 4
                                        #         Child Loop BB0_90 Depth 4
                                        #         Child Loop BB0_92 Depth 4
                                        #         Child Loop BB0_94 Depth 4
                                        #         Child Loop BB0_96 Depth 4
                                        #         Child Loop BB0_98 Depth 4
	slli	s1, s4, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi4)
	sd	a0, 1192(sp)                    # 8-byte Folded Spill
	add	s1, s1, a0
	lw	a0, 0(s1)
	call	__extendsfdf2
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s0, %pcrel_lo(.Lpcrel_hi5)(a1)
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_2
	j	.LBB0_102
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s2, 64(sp)                      # 8-byte Folded Spill
	lw	a0, 4(s1)
	flw	fa4, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 128(s1)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_3
	j	.LBB0_103
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s4, 1
	flw	fa4, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 8(s1)
	slli	a1, a1, 2
	ld	s2, 1192(sp)                    # 8-byte Folded Reload
	add	a1, a1, s2
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_4
	j	.LBB0_104
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s4, 2
	flw	fa4, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 12(s1)
	slli	a1, a1, 2
	add	a1, a1, s2
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_5
	j	.LBB0_105
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s4, 3
	flw	fa4, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 16(s1)
	slli	a1, a1, 2
	add	a1, a1, s2
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_6
	j	.LBB0_106
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s4, 4
	flw	fa4, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 20(s1)
	slli	a1, a1, 2
	add	a1, a1, s2
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_7
	j	.LBB0_107
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s4, 5
	flw	fa4, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 24(s1)
	slli	a1, a1, 2
	add	a1, a1, s2
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_8
	j	.LBB0_108
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s4, 6
	flw	fa4, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 28(s1)
	slli	a1, a1, 2
	add	a1, a1, s2
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_9
	j	.LBB0_109
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	sd	s4, 1056(sp)                    # 8-byte Folded Spill
	addi	a0, s4, 7
	flw	fa3, 788(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	slli	a0, a0, 2
	add	a0, a0, s2
	fsw	fa5, 128(a0)
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 3
	sd	a0, 1144(sp)                    # 8-byte Folded Spill
	ld	a7, 640(sp)                     # 8-byte Folded Reload
	ld	t0, 680(sp)                     # 8-byte Folded Reload
	sd	s11, 16(sp)                     # 8-byte Folded Spill
	mv	t1, s11
	ld	a5, 696(sp)                     # 8-byte Folded Reload
	sd	s10, 24(sp)                     # 8-byte Folded Spill
	mv	s1, s10
	ld	s0, 712(sp)                     # 8-byte Folded Reload
	sd	s8, 32(sp)                      # 8-byte Folded Spill
	ld	a2, 728(sp)                     # 8-byte Folded Reload
	sd	s7, 40(sp)                      # 8-byte Folded Spill
	mv	s4, s7
	ld	a3, 744(sp)                     # 8-byte Folded Reload
	sd	s6, 48(sp)                      # 8-byte Folded Spill
	ld	s7, 760(sp)                     # 8-byte Folded Reload
	ld	t2, 632(sp)                     # 8-byte Folded Reload
	ld	t3, 664(sp)                     # 8-byte Folded Reload
	ld	t4, 776(sp)                     # 8-byte Folded Reload
	sd	s5, 56(sp)                      # 8-byte Folded Spill
	mv	t5, s5
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	flw	fa2, 8(sp)                      # 4-byte Folded Reload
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
	sd	a1, 1264(sp)                    # 8-byte Folded Spill
	sd	a7, 1256(sp)                    # 8-byte Folded Spill
	sd	t0, 1248(sp)                    # 8-byte Folded Spill
	sd	t1, 1240(sp)                    # 8-byte Folded Spill
	sd	a5, 1232(sp)                    # 8-byte Folded Spill
	sd	s1, 1224(sp)                    # 8-byte Folded Spill
	sd	s0, 1216(sp)                    # 8-byte Folded Spill
	sd	s8, 1208(sp)                    # 8-byte Folded Spill
	mv	a1, s8
	sd	a2, 1200(sp)                    # 8-byte Folded Spill
	mv	a0, a2
	sd	s4, 1176(sp)                    # 8-byte Folded Spill
	sd	a3, 1168(sp)                    # 8-byte Folded Spill
	mv	s5, a3
	sd	s6, 1160(sp)                    # 8-byte Folded Spill
	sd	s7, 1152(sp)                    # 8-byte Folded Spill
	mv	s8, t2
	mv	s10, t3
	mv	s11, t4
	mv	ra, t5
	ld	t6, 1056(sp)                    # 8-byte Folded Reload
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
	ld	a2, 1192(sp)                    # 8-byte Folded Reload
	add	s2, s2, a2
	li	a6, 32
	mv	a2, s11
	mv	a3, ra
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a2), s9
	#NO_APP
	add	a3, a3, s3
	addi	a6, a6, -1
	add	a2, a2, s3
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
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s9
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, s6
	mv	a4, s7
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s9
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_11 Depth=3
	li	a2, 32
	mv	a3, s4
	mv	a4, s5
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s9
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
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
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s9
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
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
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s9
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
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
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s9
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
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
	vlse32.v	v1, (a3), s9
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a4), s9
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=3
	addi	t6, t6, 1
	addi	ra, ra, 4
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s8, s8, 4
	addi	s7, s7, 4
	addi	s6, s6, 4
	addi	s5, s5, 4
	addi	s4, s4, 4
	addi	a0, a0, 4
	addi	a1, a1, 4
	addi	s0, s0, 4
	addi	s1, s1, 4
	addi	a5, a5, 4
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	ld	a2, 1184(sp)                    # 8-byte Folded Reload
	bne	t6, a2, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 1264(sp)                    # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t5, t5, a0
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	ld	s7, 1152(sp)                    # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s6, 1160(sp)                    # 8-byte Folded Reload
	add	s6, s6, a0
	ld	a3, 1168(sp)                    # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s4, 1176(sp)                    # 8-byte Folded Reload
	add	s4, s4, a0
	ld	a2, 1200(sp)                    # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s8, 1208(sp)                    # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s0, 1216(sp)                    # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 1224(sp)                    # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 1232(sp)                    # 8-byte Folded Reload
	add	a5, a5, a0
	ld	t1, 1240(sp)                    # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 1248(sp)                    # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 1256(sp)                    # 8-byte Folded Reload
	add	a7, a7, a0
	li	a0, 4
	bne	a1, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	ld	a0, 1144(sp)                    # 8-byte Folded Reload
	slli	a0, a0, 2
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a1, 1192(sp)                    # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 808(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	ld	a3, 168(sp)                     # 8-byte Folded Reload
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	ld	a5, 200(sp)                     # 8-byte Folded Reload
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	ld	s0, 232(sp)                     # 8-byte Folded Reload
	ld	a2, 248(sp)                     # 8-byte Folded Reload
	ld	ra, 264(sp)                     # 8-byte Folded Reload
	ld	t0, 280(sp)                     # 8-byte Folded Reload
	ld	s8, 296(sp)                     # 8-byte Folded Reload
	ld	s10, 312(sp)                    # 8-byte Folded Reload
	ld	s11, 328(sp)                    # 8-byte Folded Reload
	ld	t5, 344(sp)                     # 8-byte Folded Reload
	ld	s6, 360(sp)                     # 8-byte Folded Reload
	ld	t4, 376(sp)                     # 8-byte Folded Reload
	ld	s5, 392(sp)                     # 8-byte Folded Reload
	ld	s2, 408(sp)                     # 8-byte Folded Reload
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	sd	a0, 1080(sp)                    # 8-byte Folded Spill
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	sd	a0, 1072(sp)                    # 8-byte Folded Spill
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	sd	a0, 1064(sp)                    # 8-byte Folded Spill
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	sd	a0, 1048(sp)                    # 8-byte Folded Spill
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	sd	a0, 1040(sp)                    # 8-byte Folded Spill
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	sd	a0, 1032(sp)                    # 8-byte Folded Spill
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	sd	a0, 1024(sp)                    # 8-byte Folded Spill
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	sd	a0, 1016(sp)                    # 8-byte Folded Spill
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	sd	a0, 1008(sp)                    # 8-byte Folded Spill
	ld	t6, 592(sp)                     # 8-byte Folded Reload
	ld	s4, 600(sp)                     # 8-byte Folded Reload
	ld	t3, 608(sp)                     # 8-byte Folded Reload
	ld	t2, 616(sp)                     # 8-byte Folded Reload
	ld	t1, 88(sp)                      # 8-byte Folded Reload
	ld	a7, 648(sp)                     # 8-byte Folded Reload
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
	sd	t1, 1000(sp)                    # 8-byte Folded Spill
	sd	a6, 992(sp)                     # 8-byte Folded Spill
	sd	a1, 984(sp)                     # 8-byte Folded Spill
	sd	a1, 1264(sp)                    # 8-byte Folded Spill
	sd	a3, 976(sp)                     # 8-byte Folded Spill
	sd	a3, 1256(sp)                    # 8-byte Folded Spill
	sd	a4, 968(sp)                     # 8-byte Folded Spill
	sd	a4, 1168(sp)                    # 8-byte Folded Spill
	sd	a5, 960(sp)                     # 8-byte Folded Spill
	sd	a5, 1160(sp)                    # 8-byte Folded Spill
	sd	s1, 952(sp)                     # 8-byte Folded Spill
	sd	s1, 1152(sp)                    # 8-byte Folded Spill
	sd	s0, 944(sp)                     # 8-byte Folded Spill
	mv	a6, s0
	sd	a2, 936(sp)                     # 8-byte Folded Spill
	mv	a3, a7
	mv	a7, a2
	sd	ra, 928(sp)                     # 8-byte Folded Spill
	sd	t0, 920(sp)                     # 8-byte Folded Spill
	mv	t1, t0
	sd	s8, 912(sp)                     # 8-byte Folded Spill
	mv	a2, t2
	mv	t2, s8
	sd	s10, 904(sp)                    # 8-byte Folded Spill
	mv	t0, s10
	sd	s11, 896(sp)                    # 8-byte Folded Spill
	mv	a5, t3
	mv	t3, s11
	sd	t5, 888(sp)                     # 8-byte Folded Spill
	mv	s0, t6
	sd	s6, 880(sp)                     # 8-byte Folded Spill
	mv	s11, s4
	sd	s6, 1112(sp)                    # 8-byte Folded Spill
	sd	t4, 872(sp)                     # 8-byte Folded Spill
	sd	t4, 1120(sp)                    # 8-byte Folded Spill
	sd	s5, 864(sp)                     # 8-byte Folded Spill
	sd	s5, 1128(sp)                    # 8-byte Folded Spill
	sd	s2, 856(sp)                     # 8-byte Folded Spill
	mv	s5, s2
	ld	s10, 1080(sp)                   # 8-byte Folded Reload
	ld	t6, 1072(sp)                    # 8-byte Folded Reload
	ld	a1, 1064(sp)                    # 8-byte Folded Reload
	ld	a0, 1048(sp)                    # 8-byte Folded Reload
	ld	s4, 1040(sp)                    # 8-byte Folded Reload
	ld	s8, 1032(sp)                    # 8-byte Folded Reload
	ld	t4, 1024(sp)                    # 8-byte Folded Reload
	ld	s6, 1016(sp)                    # 8-byte Folded Reload
	ld	s1, 1008(sp)                    # 8-byte Folded Reload
	sd	s0, 848(sp)                     # 8-byte Folded Spill
	sd	s11, 840(sp)                    # 8-byte Folded Spill
	sd	a5, 832(sp)                     # 8-byte Folded Spill
	sd	a2, 824(sp)                     # 8-byte Folded Spill
	sd	a2, 1144(sp)                    # 8-byte Folded Spill
	ld	a2, 1000(sp)                    # 8-byte Folded Reload
	sd	a2, 1136(sp)                    # 8-byte Folded Spill
	sd	a3, 816(sp)                     # 8-byte Folded Spill
	mv	s7, a3
	ld	a3, 1056(sp)                    # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_32 Depth 4
	sd	t5, 1200(sp)                    # 8-byte Folded Spill
	sd	a0, 1208(sp)                    # 8-byte Folded Spill
	sd	a1, 1216(sp)                    # 8-byte Folded Spill
	sd	t6, 1224(sp)                    # 8-byte Folded Spill
	sd	s10, 1232(sp)                   # 8-byte Folded Spill
	sd	s5, 1240(sp)                    # 8-byte Folded Spill
	sd	ra, 1248(sp)                    # 8-byte Folded Spill
	li	ra, 0
	sd	a3, 1176(sp)                    # 8-byte Folded Spill
	slli	a2, a3, 2
	ld	a3, 1192(sp)                    # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 1096(sp)                    # 8-byte Folded Spill
	flw	fa5, 384(a2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(DY)
	mv	a1, a5
	addi	s2, a2, %pcrel_lo(.Lpcrel_hi6)
	sd	s7, 1104(sp)                    # 8-byte Folded Spill
	add	s2, s2, s7
	li	s7, 8
	ld	t6, 1168(sp)                    # 8-byte Folded Reload
	ld	s10, 1160(sp)                   # 8-byte Folded Reload
	ld	s5, 1152(sp)                    # 8-byte Folded Reload
	ld	t5, 1112(sp)                    # 8-byte Folded Reload
	ld	a5, 1120(sp)                    # 8-byte Folded Reload
	ld	a4, 1128(sp)                    # 8-byte Folded Reload
	ld	a3, 1144(sp)                    # 8-byte Folded Reload
	ld	a0, 1136(sp)                    # 8-byte Folded Reload
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a2, s2, ra
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s11, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s6, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t4, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s8, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s4, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1208(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1216(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1224(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1232(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1240(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a4, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a5, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t5, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1200(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t0, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1248(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a7, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a6, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s5, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s10, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t6, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1256(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	ld	a2, 1264(sp)                    # 8-byte Folded Reload
	add	a2, a2, ra
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s7, s7, -1
	lui	a2, 32
	add	ra, ra, a2
	bnez	s7, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a2, 1096(sp)                    # 8-byte Folded Reload
	fsw	fa5, 384(a2)
	ld	a2, 1176(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 1
	sd	a2, 1176(sp)                    # 8-byte Folded Spill
	ld	s7, 1104(sp)                    # 8-byte Folded Reload
	addi	s7, s7, 4
	addi	a0, a0, 4
	sd	a0, 1136(sp)                    # 8-byte Folded Spill
	addi	a3, a3, 4
	sd	a3, 1144(sp)                    # 8-byte Folded Spill
	addi	a1, a1, 4
	sd	a1, 1104(sp)                    # 8-byte Folded Spill
	addi	s11, s11, 4
	addi	s0, s0, 4
	sd	s0, 1096(sp)                    # 8-byte Folded Spill
	addi	s1, s1, 4
	addi	s6, s6, 4
	sd	s6, 1088(sp)                    # 8-byte Folded Spill
	addi	s6, t4, 4
	addi	s8, s8, 4
	addi	s4, s4, 4
	ld	s2, 1208(sp)                    # 8-byte Folded Reload
	addi	a0, s2, 4
	ld	s0, 1216(sp)                    # 8-byte Folded Reload
	addi	s0, s0, 4
	ld	t4, 1224(sp)                    # 8-byte Folded Reload
	addi	t4, t4, 4
	ld	a1, 1232(sp)                    # 8-byte Folded Reload
	addi	a1, a1, 4
	ld	a3, 1240(sp)                    # 8-byte Folded Reload
	addi	a3, a3, 4
	addi	a4, a4, 4
	sd	a4, 1128(sp)                    # 8-byte Folded Spill
	addi	a5, a5, 4
	sd	a5, 1120(sp)                    # 8-byte Folded Spill
	addi	t5, t5, 4
	sd	t5, 1112(sp)                    # 8-byte Folded Spill
	ld	t5, 1200(sp)                    # 8-byte Folded Reload
	addi	t5, t5, 4
	addi	t3, t3, 4
	addi	t0, t0, 4
	addi	t2, t2, 4
	addi	t1, t1, 4
	ld	ra, 1248(sp)                    # 8-byte Folded Reload
	addi	ra, ra, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	addi	s5, s5, 4
	sd	s5, 1152(sp)                    # 8-byte Folded Spill
	addi	s10, s10, 4
	sd	s10, 1160(sp)                   # 8-byte Folded Spill
	addi	t6, t6, 4
	sd	t6, 1168(sp)                    # 8-byte Folded Spill
	ld	a2, 1256(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 1256(sp)                    # 8-byte Folded Spill
	ld	a2, 1264(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 1264(sp)                    # 8-byte Folded Spill
	ld	a2, 1184(sp)                    # 8-byte Folded Reload
	mv	s5, a3
	mv	s10, a1
	mv	t6, t4
	mv	a1, s0
	mv	t4, s6
	ld	a3, 1176(sp)                    # 8-byte Folded Reload
	ld	s6, 1088(sp)                    # 8-byte Folded Reload
	ld	s0, 1096(sp)                    # 8-byte Folded Reload
	ld	a5, 1104(sp)                    # 8-byte Folded Reload
	bne	a3, a2, .LBB0_31
# %bb.34:                               #   in Loop: Header=BB0_30 Depth=2
	ld	a6, 992(sp)                     # 8-byte Folded Reload
	addiw	a6, a6, 1
	lui	a0, 256
	ld	a7, 816(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t1, 1000(sp)                    # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t2, 824(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t3, 832(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	s4, 840(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	t6, 848(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	a1, 1008(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1008(sp)                    # 8-byte Folded Spill
	ld	a1, 1016(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1016(sp)                    # 8-byte Folded Spill
	ld	a1, 1024(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1024(sp)                    # 8-byte Folded Spill
	ld	a1, 1032(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1032(sp)                    # 8-byte Folded Spill
	ld	a1, 1040(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1040(sp)                    # 8-byte Folded Spill
	ld	a1, 1048(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1048(sp)                    # 8-byte Folded Spill
	ld	a1, 1064(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1064(sp)                    # 8-byte Folded Spill
	ld	a1, 1072(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1072(sp)                    # 8-byte Folded Spill
	ld	a1, 1080(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1080(sp)                    # 8-byte Folded Spill
	ld	s2, 856(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	s5, 864(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	t4, 872(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s6, 880(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	t5, 888(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	s11, 896(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s10, 904(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s8, 912(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	t0, 920(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	ra, 928(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	a2, 936(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s0, 944(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 952(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 960(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 968(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 976(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a1, 984(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	li	a0, 4
	bne	a6, a0, .LBB0_30
# %bb.35:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 808(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	ra, 672(sp)                     # 8-byte Folded Reload
	ld	a6, 640(sp)                     # 8-byte Folded Reload
	ld	a7, 688(sp)                     # 8-byte Folded Reload
	ld	t0, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 704(sp)                     # 8-byte Folded Reload
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 720(sp)                     # 8-byte Folded Reload
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	ld	a3, 736(sp)                     # 8-byte Folded Reload
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	ld	s5, 752(sp)                     # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 656(sp)                     # 8-byte Folded Reload
	ld	t2, 632(sp)                     # 8-byte Folded Reload
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	ld	t4, 768(sp)                     # 8-byte Folded Reload
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
	sd	a1, 1264(sp)                    # 8-byte Folded Spill
	sd	ra, 1256(sp)                    # 8-byte Folded Spill
	sd	a6, 1248(sp)                    # 8-byte Folded Spill
	sd	a7, 1240(sp)                    # 8-byte Folded Spill
	sd	t0, 1232(sp)                    # 8-byte Folded Spill
	sd	a5, 1224(sp)                    # 8-byte Folded Spill
	sd	s1, 1216(sp)                    # 8-byte Folded Spill
	sd	s0, 1208(sp)                    # 8-byte Folded Spill
	sd	a2, 1200(sp)                    # 8-byte Folded Spill
	mv	a0, a2
	sd	a3, 1176(sp)                    # 8-byte Folded Spill
	mv	a1, a3
	sd	s4, 1168(sp)                    # 8-byte Folded Spill
	sd	s5, 1160(sp)                    # 8-byte Folded Spill
	sd	s6, 1152(sp)                    # 8-byte Folded Spill
	mv	s7, t1
	mv	s8, t2
	mv	s10, t3
	mv	s11, t4
	ld	t5, 1056(sp)                    # 8-byte Folded Reload
.LBB0_37:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_38 Depth 4
                                        #         Child Loop BB0_40 Depth 4
                                        #         Child Loop BB0_42 Depth 4
                                        #         Child Loop BB0_44 Depth 4
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
                                        #         Child Loop BB0_50 Depth 4
                                        #         Child Loop BB0_52 Depth 4
	slli	t6, t5, 2
	ld	a2, 1192(sp)                    # 8-byte Folded Reload
	add	t6, t6, a2
	flw	fa5, 512(t6)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	s2, 32
	mv	a2, s10
	mv	a3, s11
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	add	a3, a3, s3
	addi	s2, s2, -1
	add	a2, a2, s3
	bnez	s2, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_37 Depth=3
	li	a2, 32
	mv	a3, s7
	mv	a4, s8
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_37 Depth=3
	li	a2, 32
	mv	a3, s5
	mv	a4, s6
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_37 Depth=3
	li	a2, 32
	mv	a3, a1
	mv	a4, s4
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_37 Depth=3
	li	a2, 32
	mv	a3, s0
	mv	a4, a0
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_37 Depth=3
	li	a2, 32
	mv	a3, a5
	mv	a4, s1
.LBB0_48:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_48
# %bb.49:                               #   in Loop: Header=BB0_37 Depth=3
	li	a2, 32
	mv	a3, a7
	mv	a4, t0
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_50
# %bb.51:                               #   in Loop: Header=BB0_37 Depth=3
	li	a2, 32
	mv	a3, ra
	mv	a4, a6
.LBB0_52:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_37 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	t5, t5, 1
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s8, s8, 4
	addi	s7, s7, 4
	addi	s6, s6, 4
	addi	s5, s5, 4
	addi	s4, s4, 4
	addi	a1, a1, 4
	addi	a0, a0, 4
	addi	s0, s0, 4
	addi	s1, s1, 4
	addi	a5, a5, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	fsw	fa5, 512(t6)
	addi	ra, ra, 4
	ld	a2, 1184(sp)                    # 8-byte Folded Reload
	bne	t5, a2, .LBB0_37
# %bb.54:                               #   in Loop: Header=BB0_36 Depth=2
	ld	a1, 1264(sp)                    # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	add	t1, t1, a0
	ld	s6, 1152(sp)                    # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s5, 1160(sp)                    # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s4, 1168(sp)                    # 8-byte Folded Reload
	add	s4, s4, a0
	ld	a3, 1176(sp)                    # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 1200(sp)                    # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s0, 1208(sp)                    # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 1216(sp)                    # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 1224(sp)                    # 8-byte Folded Reload
	add	a5, a5, a0
	ld	t0, 1232(sp)                    # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 1240(sp)                    # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a6, 1248(sp)                    # 8-byte Folded Reload
	add	a6, a6, a0
	ld	ra, 1256(sp)                    # 8-byte Folded Reload
	add	ra, ra, a0
	li	a0, 4
	bne	a1, a0, .LBB0_36
# %bb.55:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 808(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 640
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	ra, 680(sp)                     # 8-byte Folded Reload
	ld	a6, 672(sp)                     # 8-byte Folded Reload
	ld	a7, 696(sp)                     # 8-byte Folded Reload
	ld	t0, 688(sp)                     # 8-byte Folded Reload
	ld	a5, 712(sp)                     # 8-byte Folded Reload
	ld	s1, 704(sp)                     # 8-byte Folded Reload
	ld	s0, 728(sp)                     # 8-byte Folded Reload
	ld	a2, 720(sp)                     # 8-byte Folded Reload
	ld	a3, 744(sp)                     # 8-byte Folded Reload
	ld	s4, 736(sp)                     # 8-byte Folded Reload
	ld	s5, 760(sp)                     # 8-byte Folded Reload
	ld	s6, 752(sp)                     # 8-byte Folded Reload
	ld	t1, 664(sp)                     # 8-byte Folded Reload
	ld	t2, 656(sp)                     # 8-byte Folded Reload
	ld	t3, 768(sp)                     # 8-byte Folded Reload
	ld	t4, 776(sp)                     # 8-byte Folded Reload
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
	sd	a1, 1264(sp)                    # 8-byte Folded Spill
	sd	ra, 1256(sp)                    # 8-byte Folded Spill
	sd	a6, 1248(sp)                    # 8-byte Folded Spill
	sd	a7, 1240(sp)                    # 8-byte Folded Spill
	sd	t0, 1232(sp)                    # 8-byte Folded Spill
	sd	a5, 1224(sp)                    # 8-byte Folded Spill
	sd	s1, 1216(sp)                    # 8-byte Folded Spill
	sd	s0, 1208(sp)                    # 8-byte Folded Spill
	sd	a2, 1200(sp)                    # 8-byte Folded Spill
	mv	a0, a2
	sd	a3, 1176(sp)                    # 8-byte Folded Spill
	mv	a1, a3
	sd	s4, 1168(sp)                    # 8-byte Folded Spill
	sd	s5, 1160(sp)                    # 8-byte Folded Spill
	sd	s6, 1152(sp)                    # 8-byte Folded Spill
	mv	s7, t1
	mv	s8, t2
	mv	s10, t3
	mv	s11, t4
	ld	t5, 1056(sp)                    # 8-byte Folded Reload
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
	slli	t6, t5, 2
	ld	a2, 1192(sp)                    # 8-byte Folded Reload
	add	t6, t6, a2
	flw	fa5, 640(t6)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	s2, 32
	mv	a2, s10
	mv	a3, s11
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	add	a3, a3, s3
	addi	s2, s2, -1
	add	a2, a2, s3
	bnez	s2, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, s7
	mv	a4, s8
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, s5
	mv	a4, s6
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, a1
	mv	a4, s4
.LBB0_64:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_64
# %bb.65:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, s0
	mv	a4, a0
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, a5
	mv	a4, s1
.LBB0_68:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_68
# %bb.69:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, a7
	mv	a4, t0
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_70
# %bb.71:                               #   in Loop: Header=BB0_57 Depth=3
	li	a2, 32
	mv	a3, ra
	mv	a4, a6
.LBB0_72:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_56 Depth=2
                                        #       Parent Loop BB0_57 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	a2, a2, -1
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_72
# %bb.73:                               #   in Loop: Header=BB0_57 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	t5, t5, 1
	addi	s11, s11, 4
	addi	s10, s10, 4
	addi	s8, s8, 4
	addi	s7, s7, 4
	addi	s6, s6, 4
	addi	s5, s5, 4
	addi	s4, s4, 4
	addi	a1, a1, 4
	addi	a0, a0, 4
	addi	s0, s0, 4
	addi	s1, s1, 4
	addi	a5, a5, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	fsw	fa5, 640(t6)
	addi	ra, ra, 4
	ld	a2, 1184(sp)                    # 8-byte Folded Reload
	bne	t5, a2, .LBB0_57
# %bb.74:                               #   in Loop: Header=BB0_56 Depth=2
	ld	a1, 1264(sp)                    # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	add	t1, t1, a0
	ld	s6, 1152(sp)                    # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s5, 1160(sp)                    # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s4, 1168(sp)                    # 8-byte Folded Reload
	add	s4, s4, a0
	ld	a3, 1176(sp)                    # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 1200(sp)                    # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s0, 1208(sp)                    # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 1216(sp)                    # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 1224(sp)                    # 8-byte Folded Reload
	add	a5, a5, a0
	ld	t0, 1232(sp)                    # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 1240(sp)                    # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a6, 1248(sp)                    # 8-byte Folded Reload
	add	a6, a6, a0
	ld	ra, 1256(sp)                    # 8-byte Folded Reload
	add	ra, ra, a0
	li	a0, 4
	bne	a1, a0, .LBB0_56
# %bb.75:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 808(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 768
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	ld	a3, 160(sp)                     # 8-byte Folded Reload
	ld	a4, 176(sp)                     # 8-byte Folded Reload
	ld	a5, 192(sp)                     # 8-byte Folded Reload
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	ld	ra, 256(sp)                     # 8-byte Folded Reload
	ld	t0, 272(sp)                     # 8-byte Folded Reload
	ld	a7, 288(sp)                     # 8-byte Folded Reload
	ld	s11, 304(sp)                    # 8-byte Folded Reload
	ld	s7, 320(sp)                     # 8-byte Folded Reload
	ld	s10, 336(sp)                    # 8-byte Folded Reload
	ld	s2, 352(sp)                     # 8-byte Folded Reload
	ld	s5, 368(sp)                     # 8-byte Folded Reload
	ld	s8, 384(sp)                     # 8-byte Folded Reload
	ld	s4, 400(sp)                     # 8-byte Folded Reload
	ld	s6, 416(sp)                     # 8-byte Folded Reload
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	sd	a0, 1048(sp)                    # 8-byte Folded Spill
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	sd	a0, 1040(sp)                    # 8-byte Folded Spill
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	sd	a0, 1032(sp)                    # 8-byte Folded Spill
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	sd	a0, 1024(sp)                    # 8-byte Folded Spill
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	sd	a0, 1016(sp)                    # 8-byte Folded Spill
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	sd	a0, 1008(sp)                    # 8-byte Folded Spill
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	sd	a0, 1000(sp)                    # 8-byte Folded Spill
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	sd	a0, 992(sp)                     # 8-byte Folded Spill
	ld	t5, 512(sp)                     # 8-byte Folded Reload
	ld	t4, 520(sp)                     # 8-byte Folded Reload
	ld	t3, 528(sp)                     # 8-byte Folded Reload
	ld	t2, 536(sp)                     # 8-byte Folded Reload
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	t6, 648(sp)                     # 8-byte Folded Reload
.LBB0_76:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_77 Depth 3
                                        #         Child Loop BB0_78 Depth 4
	sd	a6, 984(sp)                     # 8-byte Folded Spill
	sd	a2, 976(sp)                     # 8-byte Folded Spill
	sd	a2, 1168(sp)                    # 8-byte Folded Spill
	sd	a3, 968(sp)                     # 8-byte Folded Spill
	sd	a3, 1160(sp)                    # 8-byte Folded Spill
	sd	a4, 960(sp)                     # 8-byte Folded Spill
	sd	a4, 1152(sp)                    # 8-byte Folded Spill
	sd	a5, 952(sp)                     # 8-byte Folded Spill
	sd	a5, 1144(sp)                    # 8-byte Folded Spill
	sd	s1, 944(sp)                     # 8-byte Folded Spill
	sd	s1, 1136(sp)                    # 8-byte Folded Spill
	sd	s0, 936(sp)                     # 8-byte Folded Spill
	sd	s0, 1128(sp)                    # 8-byte Folded Spill
	sd	a1, 928(sp)                     # 8-byte Folded Spill
	sd	a1, 1104(sp)                    # 8-byte Folded Spill
	sd	ra, 920(sp)                     # 8-byte Folded Spill
	mv	s1, ra
	sd	t0, 912(sp)                     # 8-byte Folded Spill
	mv	a4, t1
	mv	t1, t0
	sd	a7, 904(sp)                     # 8-byte Folded Spill
	mv	a6, a7
	sd	s11, 896(sp)                    # 8-byte Folded Spill
	mv	a3, t2
	mv	t2, s11
	sd	s7, 888(sp)                     # 8-byte Folded Spill
	mv	t0, t3
	mv	t3, s7
	sd	s10, 880(sp)                    # 8-byte Folded Spill
	mv	a1, t4
	mv	t4, s10
	sd	s2, 872(sp)                     # 8-byte Folded Spill
	mv	a5, t5
	mv	t5, s2
	sd	s5, 864(sp)                     # 8-byte Folded Spill
	mv	a2, t6
	mv	t6, s5
	sd	s8, 856(sp)                     # 8-byte Folded Spill
	mv	ra, s8
	sd	s4, 848(sp)                     # 8-byte Folded Spill
	sd	s4, 1112(sp)                    # 8-byte Folded Spill
	sd	s6, 840(sp)                     # 8-byte Folded Spill
	sd	s6, 1120(sp)                    # 8-byte Folded Spill
	ld	s11, 1048(sp)                   # 8-byte Folded Reload
	ld	s6, 1040(sp)                    # 8-byte Folded Reload
	ld	a0, 1032(sp)                    # 8-byte Folded Reload
	ld	a7, 1024(sp)                    # 8-byte Folded Reload
	ld	s5, 1016(sp)                    # 8-byte Folded Reload
	ld	s2, 1008(sp)                    # 8-byte Folded Reload
	ld	s10, 1000(sp)                   # 8-byte Folded Reload
	ld	s0, 992(sp)                     # 8-byte Folded Reload
	sd	a5, 832(sp)                     # 8-byte Folded Spill
	mv	s4, a5
	sd	a1, 824(sp)                     # 8-byte Folded Spill
	mv	a5, a1
	sd	t0, 816(sp)                     # 8-byte Folded Spill
	sd	a3, 808(sp)                     # 8-byte Folded Spill
	sd	a4, 800(sp)                     # 8-byte Folded Spill
	sd	a2, 792(sp)                     # 8-byte Folded Spill
	mv	s8, a2
	ld	a1, 1056(sp)                    # 8-byte Folded Reload
.LBB0_77:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_76 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_78 Depth 4
	sd	a3, 1176(sp)                    # 8-byte Folded Spill
	sd	t6, 1200(sp)                    # 8-byte Folded Spill
	sd	t5, 1208(sp)                    # 8-byte Folded Spill
	sd	t4, 1216(sp)                    # 8-byte Folded Spill
	sd	t3, 1224(sp)                    # 8-byte Folded Spill
	sd	t2, 1232(sp)                    # 8-byte Folded Spill
	sd	a6, 1240(sp)                    # 8-byte Folded Spill
	sd	t1, 1248(sp)                    # 8-byte Folded Spill
	sd	s1, 1256(sp)                    # 8-byte Folded Spill
	sd	a4, 1264(sp)                    # 8-byte Folded Spill
	mv	a4, s8
	li	s8, 0
	sd	a1, 1088(sp)                    # 8-byte Folded Spill
	slli	a2, a1, 2
	ld	a3, 1192(sp)                    # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 1080(sp)                    # 8-byte Folded Spill
	flw	fa5, 768(a2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
.Lpcrel_hi7:
	auipc	a2, %pcrel_hi(DXnorm)
	mv	t6, ra
	addi	ra, a2, %pcrel_lo(.Lpcrel_hi7)
	sd	a4, 1096(sp)                    # 8-byte Folded Spill
	add	ra, ra, a4
	mv	s7, s6
	mv	s6, a0
	mv	a0, s2
	mv	t3, s4
	mv	a1, a5
	li	s2, 8
	ld	t2, 1168(sp)                    # 8-byte Folded Reload
	ld	a6, 1160(sp)                    # 8-byte Folded Reload
	ld	t5, 1152(sp)                    # 8-byte Folded Reload
	ld	s4, 1144(sp)                    # 8-byte Folded Reload
	ld	t1, 1136(sp)                    # 8-byte Folded Reload
	ld	t4, 1128(sp)                    # 8-byte Folded Reload
	ld	s1, 1104(sp)                    # 8-byte Folded Reload
	ld	a5, 1112(sp)                    # 8-byte Folded Reload
	ld	a3, 1176(sp)                    # 8-byte Folded Reload
	ld	a4, 1120(sp)                    # 8-byte Folded Reload
.LBB0_78:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_76 Depth=2
                                        #       Parent Loop BB0_77 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a2, ra, s8
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1264(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s10, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a7, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s7, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s11, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1200(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1208(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1216(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1224(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1232(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1240(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1248(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	ld	a2, 1256(sp)                    # 8-byte Folded Reload
	add	a2, a2, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, s4, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, t5, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a6, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a2, t2, s8
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s2, s2, -1
	lui	a2, 32
	add	s8, s8, a2
	bnez	s2, .LBB0_78
# %bb.79:                               #   in Loop: Header=BB0_77 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a2, 1080(sp)                    # 8-byte Folded Reload
	fsw	fa5, 768(a2)
	ld	s2, 1088(sp)                    # 8-byte Folded Reload
	addi	s2, s2, 1
	ld	s8, 1096(sp)                    # 8-byte Folded Reload
	addi	s8, s8, 4
	ld	a2, 1264(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 1264(sp)                    # 8-byte Folded Spill
	addi	a3, a3, 4
	sd	a3, 1176(sp)                    # 8-byte Folded Spill
	addi	t0, t0, 4
	sd	t0, 1096(sp)                    # 8-byte Folded Spill
	addi	a1, a1, 4
	sd	a1, 1088(sp)                    # 8-byte Folded Spill
	addi	t3, t3, 4
	sd	t3, 1080(sp)                    # 8-byte Folded Spill
	addi	s0, s0, 4
	sd	s0, 1064(sp)                    # 8-byte Folded Spill
	addi	s10, s10, 4
	addi	a0, a0, 4
	sd	a0, 1072(sp)                    # 8-byte Folded Spill
	addi	s5, s5, 4
	addi	s0, a7, 4
	addi	t0, s6, 4
	addi	s6, s7, 4
	addi	s7, s11, 4
	addi	a4, a4, 4
	sd	a4, 1120(sp)                    # 8-byte Folded Spill
	addi	a5, a5, 4
	sd	a5, 1112(sp)                    # 8-byte Folded Spill
	addi	s11, t6, 4
	ld	t6, 1200(sp)                    # 8-byte Folded Reload
	addi	t6, t6, 4
	ld	a7, 1208(sp)                    # 8-byte Folded Reload
	addi	a7, a7, 4
	ld	a3, 1216(sp)                    # 8-byte Folded Reload
	addi	a3, a3, 4
	ld	t3, 1224(sp)                    # 8-byte Folded Reload
	addi	t3, t3, 4
	ld	ra, 1232(sp)                    # 8-byte Folded Reload
	addi	ra, ra, 4
	ld	a4, 1240(sp)                    # 8-byte Folded Reload
	addi	a4, a4, 4
	ld	a0, 1248(sp)                    # 8-byte Folded Reload
	addi	a0, a0, 4
	ld	a5, 1256(sp)                    # 8-byte Folded Reload
	addi	a5, a5, 4
	addi	s1, s1, 4
	sd	s1, 1104(sp)                    # 8-byte Folded Spill
	addi	t4, t4, 4
	sd	t4, 1128(sp)                    # 8-byte Folded Spill
	addi	t1, t1, 4
	sd	t1, 1136(sp)                    # 8-byte Folded Spill
	addi	s4, s4, 4
	sd	s4, 1144(sp)                    # 8-byte Folded Spill
	addi	t5, t5, 4
	sd	t5, 1152(sp)                    # 8-byte Folded Spill
	addi	a6, a6, 4
	sd	a6, 1160(sp)                    # 8-byte Folded Spill
	mv	a1, s2
	addi	t2, t2, 4
	sd	t2, 1168(sp)                    # 8-byte Folded Spill
	ld	a2, 1184(sp)                    # 8-byte Folded Reload
	mv	s1, a5
	mv	t1, a0
	mv	a6, a4
	mv	t2, ra
	mv	t4, a3
	mv	t5, a7
	mv	ra, s11
	mv	s11, s7
	mv	a0, t0
	mv	a7, s0
	ld	s2, 1072(sp)                    # 8-byte Folded Reload
	ld	s0, 1064(sp)                    # 8-byte Folded Reload
	ld	s4, 1080(sp)                    # 8-byte Folded Reload
	ld	a5, 1088(sp)                    # 8-byte Folded Reload
	ld	t0, 1096(sp)                    # 8-byte Folded Reload
	ld	a3, 1176(sp)                    # 8-byte Folded Reload
	ld	a4, 1264(sp)                    # 8-byte Folded Reload
	bne	a1, a2, .LBB0_77
# %bb.80:                               #   in Loop: Header=BB0_76 Depth=2
	ld	a6, 984(sp)                     # 8-byte Folded Reload
	addiw	a6, a6, 1
	lui	a0, 256
	ld	t6, 792(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t1, 800(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t2, 808(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t3, 816(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t4, 824(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t5, 832(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a1, 992(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 992(sp)                     # 8-byte Folded Spill
	ld	a1, 1000(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1000(sp)                    # 8-byte Folded Spill
	ld	a1, 1008(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1008(sp)                    # 8-byte Folded Spill
	ld	a1, 1016(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1016(sp)                    # 8-byte Folded Spill
	ld	a1, 1024(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1024(sp)                    # 8-byte Folded Spill
	ld	a1, 1032(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1032(sp)                    # 8-byte Folded Spill
	ld	a1, 1040(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1040(sp)                    # 8-byte Folded Spill
	ld	a1, 1048(sp)                    # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 1048(sp)                    # 8-byte Folded Spill
	ld	s6, 840(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s4, 848(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s8, 856(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s5, 864(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s2, 872(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	s10, 880(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s7, 888(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s11, 896(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	a7, 904(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t0, 912(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	ra, 920(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	a1, 928(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	s0, 936(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 944(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 952(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 960(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 968(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 976(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 4
	bne	a6, a0, .LBB0_76
# %bb.81:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	a2, 680(sp)                     # 8-byte Folded Reload
	ld	a3, 672(sp)                     # 8-byte Folded Reload
	ld	a4, 96(sp)                      # 8-byte Folded Reload
	ld	a5, 696(sp)                     # 8-byte Folded Reload
	ld	s11, 688(sp)                    # 8-byte Folded Reload
	ld	t6, 104(sp)                     # 8-byte Folded Reload
	ld	ra, 712(sp)                     # 8-byte Folded Reload
	ld	t2, 704(sp)                     # 8-byte Folded Reload
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	ld	t4, 728(sp)                     # 8-byte Folded Reload
	ld	t5, 720(sp)                     # 8-byte Folded Reload
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	ld	a6, 744(sp)                     # 8-byte Folded Reload
	ld	a7, 736(sp)                     # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	s8, 760(sp)                     # 8-byte Folded Reload
	ld	s4, 752(sp)                     # 8-byte Folded Reload
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	s5, 664(sp)                     # 8-byte Folded Reload
	ld	t1, 656(sp)                     # 8-byte Folded Reload
	ld	s2, 72(sp)                      # 8-byte Folded Reload
	ld	s7, 624(sp)                     # 8-byte Folded Reload
	ld	s10, 768(sp)                    # 8-byte Folded Reload
	ld	s1, 776(sp)                     # 8-byte Folded Reload
.LBB0_82:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_83 Depth 3
                                        #         Child Loop BB0_84 Depth 4
                                        #         Child Loop BB0_86 Depth 4
                                        #         Child Loop BB0_88 Depth 4
                                        #         Child Loop BB0_90 Depth 4
                                        #         Child Loop BB0_92 Depth 4
                                        #         Child Loop BB0_94 Depth 4
                                        #         Child Loop BB0_96 Depth 4
                                        #         Child Loop BB0_98 Depth 4
	sd	s1, 1200(sp)                    # 8-byte Folded Spill
	sd	a1, 1176(sp)                    # 8-byte Folded Spill
	sd	a2, 1168(sp)                    # 8-byte Folded Spill
	mv	s1, a2
	sd	a3, 1160(sp)                    # 8-byte Folded Spill
	mv	a0, a3
	sd	a4, 1152(sp)                    # 8-byte Folded Spill
	mv	a1, a4
	sd	a5, 1144(sp)                    # 8-byte Folded Spill
	sd	a5, 1232(sp)                    # 8-byte Folded Spill
	sd	s11, 1136(sp)                   # 8-byte Folded Spill
	sd	t6, 1128(sp)                    # 8-byte Folded Spill
	sd	ra, 1120(sp)                    # 8-byte Folded Spill
	sd	ra, 1224(sp)                    # 8-byte Folded Spill
	sd	t2, 1112(sp)                    # 8-byte Folded Spill
	sd	t2, 1216(sp)                    # 8-byte Folded Spill
	sd	t3, 1104(sp)                    # 8-byte Folded Spill
	sd	t3, 1208(sp)                    # 8-byte Folded Spill
	sd	t4, 1096(sp)                    # 8-byte Folded Spill
	sd	t4, 1264(sp)                    # 8-byte Folded Spill
	sd	t5, 1088(sp)                    # 8-byte Folded Spill
	sd	t5, 1256(sp)                    # 8-byte Folded Spill
	sd	s0, 1080(sp)                    # 8-byte Folded Spill
	sd	s0, 1248(sp)                    # 8-byte Folded Spill
	sd	a6, 1072(sp)                    # 8-byte Folded Spill
	sd	a6, 1240(sp)                    # 8-byte Folded Spill
	sd	a7, 1064(sp)                    # 8-byte Folded Spill
	mv	t2, a7
	sd	t0, 1048(sp)                    # 8-byte Folded Spill
	mv	t3, t0
	sd	s8, 1040(sp)                    # 8-byte Folded Spill
	sd	s4, 1032(sp)                    # 8-byte Folded Spill
	sd	s6, 1024(sp)                    # 8-byte Folded Spill
	sd	s5, 1016(sp)                    # 8-byte Folded Spill
	sd	t1, 1008(sp)                    # 8-byte Folded Spill
	mv	a6, t1
	sd	s2, 1000(sp)                    # 8-byte Folded Spill
	mv	a7, s2
	sd	s7, 992(sp)                     # 8-byte Folded Spill
	mv	t0, s7
	sd	s10, 984(sp)                    # 8-byte Folded Spill
	mv	s7, s10
	ld	s2, 1200(sp)                    # 8-byte Folded Reload
	ld	t4, 1056(sp)                    # 8-byte Folded Reload
.LBB0_83:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_84 Depth 4
                                        #         Child Loop BB0_86 Depth 4
                                        #         Child Loop BB0_88 Depth 4
                                        #         Child Loop BB0_90 Depth 4
                                        #         Child Loop BB0_92 Depth 4
                                        #         Child Loop BB0_94 Depth 4
                                        #         Child Loop BB0_96 Depth 4
                                        #         Child Loop BB0_98 Depth 4
	slli	s10, t4, 2
	ld	a2, 1192(sp)                    # 8-byte Folded Reload
	add	s10, s10, a2
	li	t1, 32
	mv	a2, t0
	mv	a3, s7
	mv	a4, s2
.LBB0_84:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a4), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a3), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a2), s9
	#NO_APP
	add	a4, a4, s3
	add	a3, a3, s3
	addi	t1, t1, -1
	add	a2, a2, s3
	bnez	t1, .LBB0_84
# %bb.85:                               #   in Loop: Header=BB0_83 Depth=3
	li	a2, 32
	mv	a3, s5
	mv	a4, a6
	mv	a5, a7
.LBB0_86:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a5), s9
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s3
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_86
# %bb.87:                               #   in Loop: Header=BB0_83 Depth=3
	li	a2, 32
	mv	a3, s8
	mv	a4, s4
	mv	a5, s6
	mv	t1, s1
	mv	t5, a0
.LBB0_88:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a5), s9
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s3
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_88
# %bb.89:                               #   in Loop: Header=BB0_83 Depth=3
	li	a2, 32
	ld	a3, 1240(sp)                    # 8-byte Folded Reload
	mv	a4, t2
	mv	a5, t3
	mv	ra, a1
.LBB0_90:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a5), s9
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s3
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_90
# %bb.91:                               #   in Loop: Header=BB0_83 Depth=3
	li	a2, 32
	ld	a3, 1264(sp)                    # 8-byte Folded Reload
	ld	a4, 1256(sp)                    # 8-byte Folded Reload
	ld	a5, 1248(sp)                    # 8-byte Folded Reload
	ld	a1, 1232(sp)                    # 8-byte Folded Reload
	ld	s0, 1224(sp)                    # 8-byte Folded Reload
	ld	a0, 1216(sp)                    # 8-byte Folded Reload
	ld	s1, 1208(sp)                    # 8-byte Folded Reload
.LBB0_92:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a5), s9
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s3
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_92
# %bb.93:                               #   in Loop: Header=BB0_83 Depth=3
	li	a2, 32
	mv	a3, s0
	mv	a4, a0
	mv	a5, s1
.LBB0_94:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a5), s9
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s3
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_94
# %bb.95:                               #   in Loop: Header=BB0_83 Depth=3
	li	a2, 32
	mv	a3, a1
	mv	a4, s11
	mv	a5, t6
.LBB0_96:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a5), s9
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s3
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_96
# %bb.97:                               #   in Loop: Header=BB0_83 Depth=3
	li	a2, 32
	mv	a3, t1
	mv	a4, t5
	mv	a5, ra
.LBB0_98:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a3), s9
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a4), s9
	#NO_APP
	flw	fa5, 640(s10)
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
	vsse32.v	v2, (a5), s9
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s3
	add	a4, a4, s3
	add	a3, a3, s3
	bnez	a2, .LBB0_98
# %bb.99:                               #   in Loop: Header=BB0_83 Depth=3
	addi	t4, t4, 1
	addi	s2, s2, 4
	addi	s7, s7, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	addi	s5, s5, 4
	addi	s6, s6, 4
	addi	s4, s4, 4
	addi	s8, s8, 4
	addi	t3, t3, 4
	addi	t2, t2, 4
	ld	a2, 1240(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 1240(sp)                    # 8-byte Folded Spill
	ld	a2, 1248(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 1248(sp)                    # 8-byte Folded Spill
	ld	a2, 1256(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 1256(sp)                    # 8-byte Folded Spill
	ld	a2, 1264(sp)                    # 8-byte Folded Reload
	addi	a2, a2, 4
	sd	a2, 1264(sp)                    # 8-byte Folded Spill
	addi	s1, s1, 4
	sd	s1, 1208(sp)                    # 8-byte Folded Spill
	addi	a0, a0, 4
	sd	a0, 1216(sp)                    # 8-byte Folded Spill
	addi	s0, s0, 4
	sd	s0, 1224(sp)                    # 8-byte Folded Spill
	addi	t6, t6, 4
	addi	s11, s11, 4
	addi	a1, a1, 4
	sd	a1, 1232(sp)                    # 8-byte Folded Spill
	addi	a1, ra, 4
	addi	a0, t5, 4
	addi	s1, t1, 4
	ld	a2, 1184(sp)                    # 8-byte Folded Reload
	bne	t4, a2, .LBB0_83
# %bb.100:                              #   in Loop: Header=BB0_82 Depth=2
	ld	a1, 1176(sp)                    # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	ld	s1, 1200(sp)                    # 8-byte Folded Reload
	add	s1, s1, a0
	ld	s10, 984(sp)                    # 8-byte Folded Reload
	add	s10, s10, a0
	ld	s7, 992(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s2, 1000(sp)                    # 8-byte Folded Reload
	add	s2, s2, a0
	ld	t1, 1008(sp)                    # 8-byte Folded Reload
	add	t1, t1, a0
	ld	s5, 1016(sp)                    # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s6, 1024(sp)                    # 8-byte Folded Reload
	add	s6, s6, a0
	ld	s4, 1032(sp)                    # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s8, 1040(sp)                    # 8-byte Folded Reload
	add	s8, s8, a0
	ld	t0, 1048(sp)                    # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a7, 1064(sp)                    # 8-byte Folded Reload
	add	a7, a7, a0
	ld	a6, 1072(sp)                    # 8-byte Folded Reload
	add	a6, a6, a0
	ld	s0, 1080(sp)                    # 8-byte Folded Reload
	add	s0, s0, a0
	ld	t5, 1088(sp)                    # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 1096(sp)                    # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t3, 1104(sp)                    # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t2, 1112(sp)                    # 8-byte Folded Reload
	add	t2, t2, a0
	ld	ra, 1120(sp)                    # 8-byte Folded Reload
	add	ra, ra, a0
	ld	t6, 1128(sp)                    # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s11, 1136(sp)                   # 8-byte Folded Reload
	add	s11, s11, a0
	ld	a5, 1144(sp)                    # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 1152(sp)                    # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a3, 1160(sp)                    # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a2, 1168(sp)                    # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 4
	bne	a1, a0, .LBB0_82
# %bb.101:                              #   in Loop: Header=BB0_1 Depth=1
	ld	s2, 64(sp)                      # 8-byte Folded Reload
	addi	s2, s2, 1
	ld	s4, 1056(sp)                    # 8-byte Folded Reload
	addi	s4, s4, 8
	ld	a0, 1184(sp)                    # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 1184(sp)                    # 8-byte Folded Spill
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	addi	s5, s5, 32
	ld	a0, 776(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 776(sp)                     # 8-byte Folded Spill
	ld	a0, 664(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 664(sp)                     # 8-byte Folded Spill
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 632(sp)                     # 8-byte Folded Spill
	ld	a0, 760(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 760(sp)                     # 8-byte Folded Spill
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	addi	s6, s6, 32
	ld	a0, 744(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 744(sp)                     # 8-byte Folded Spill
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	addi	s7, s7, 32
	ld	a0, 728(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 728(sp)                     # 8-byte Folded Spill
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	addi	s8, s8, 32
	ld	a0, 712(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 712(sp)                     # 8-byte Folded Spill
	ld	s10, 24(sp)                     # 8-byte Folded Reload
	addi	s10, s10, 32
	ld	a0, 696(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 696(sp)                     # 8-byte Folded Spill
	ld	s11, 16(sp)                     # 8-byte Folded Reload
	addi	s11, s11, 32
	ld	a0, 680(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 680(sp)                     # 8-byte Folded Spill
	ld	a0, 640(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 640(sp)                     # 8-byte Folded Spill
	ld	a0, 648(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 648(sp)                     # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 616(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 616(sp)                     # 8-byte Folded Spill
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 608(sp)                     # 8-byte Folded Spill
	ld	a0, 600(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 600(sp)                     # 8-byte Folded Spill
	ld	a0, 592(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 592(sp)                     # 8-byte Folded Spill
	ld	a0, 584(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 584(sp)                     # 8-byte Folded Spill
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 576(sp)                     # 8-byte Folded Spill
	ld	a0, 568(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 568(sp)                     # 8-byte Folded Spill
	ld	a0, 560(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 560(sp)                     # 8-byte Folded Spill
	ld	a0, 552(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 552(sp)                     # 8-byte Folded Spill
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 544(sp)                     # 8-byte Folded Spill
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 456(sp)                     # 8-byte Folded Spill
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	ld	a0, 376(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	ld	a0, 344(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 768(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 768(sp)                     # 8-byte Folded Spill
	ld	a0, 656(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 656(sp)                     # 8-byte Folded Spill
	ld	a0, 752(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 752(sp)                     # 8-byte Folded Spill
	ld	a0, 736(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 736(sp)                     # 8-byte Folded Spill
	ld	a0, 720(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 720(sp)                     # 8-byte Folded Spill
	ld	a0, 704(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 704(sp)                     # 8-byte Folded Spill
	ld	a0, 688(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 688(sp)                     # 8-byte Folded Spill
	ld	a0, 672(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 672(sp)                     # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 536(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 536(sp)                     # 8-byte Folded Spill
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 520(sp)                     # 8-byte Folded Spill
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 512(sp)                     # 8-byte Folded Spill
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 504(sp)                     # 8-byte Folded Spill
	ld	a0, 496(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 496(sp)                     # 8-byte Folded Spill
	ld	a0, 488(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 488(sp)                     # 8-byte Folded Spill
	ld	a0, 480(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 480(sp)                     # 8-byte Folded Spill
	ld	a0, 472(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	ld	a0, 464(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 624(sp)                     # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 72(sp)                      # 8-byte Folded Spill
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
	beq	s2, a0, .LBB0_110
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
	ld	ra, 1368(sp)                    # 8-byte Folded Reload
	ld	s0, 1360(sp)                    # 8-byte Folded Reload
	ld	s1, 1352(sp)                    # 8-byte Folded Reload
	ld	s2, 1344(sp)                    # 8-byte Folded Reload
	ld	s3, 1336(sp)                    # 8-byte Folded Reload
	ld	s4, 1328(sp)                    # 8-byte Folded Reload
	ld	s5, 1320(sp)                    # 8-byte Folded Reload
	ld	s6, 1312(sp)                    # 8-byte Folded Reload
	ld	s7, 1304(sp)                    # 8-byte Folded Reload
	ld	s8, 1296(sp)                    # 8-byte Folded Reload
	ld	s9, 1288(sp)                    # 8-byte Folded Reload
	ld	s10, 1280(sp)                   # 8-byte Folded Reload
	ld	s11, 1272(sp)                   # 8-byte Folded Reload
	addi	sp, sp, 1376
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
