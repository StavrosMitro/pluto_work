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
	addi	sp, sp, -752
	sd	ra, 744(sp)                     # 8-byte Folded Spill
	sd	s0, 736(sp)                     # 8-byte Folded Spill
	sd	s1, 728(sp)                     # 8-byte Folded Spill
	sd	s2, 720(sp)                     # 8-byte Folded Spill
	sd	s3, 712(sp)                     # 8-byte Folded Spill
	sd	s4, 704(sp)                     # 8-byte Folded Spill
	sd	s5, 696(sp)                     # 8-byte Folded Spill
	sd	s6, 688(sp)                     # 8-byte Folded Spill
	sd	s7, 680(sp)                     # 8-byte Folded Spill
	sd	s8, 672(sp)                     # 8-byte Folded Spill
	sd	s9, 664(sp)                     # 8-byte Folded Spill
	sd	s10, 656(sp)                    # 8-byte Folded Spill
	sd	s11, 648(sp)                    # 8-byte Folded Spill
	sd	zero, 16(sp)                    # 8-byte Folded Spill
	sd	zero, 296(sp)                   # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	s7, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	s10, %pcrel_hi(DY)
	lui	a5, 64
	lui	a0, 96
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
	li	t5, 11
	li	s9, 23
	li	s11, 3
	li	ra, 25
	li	s0, 13
	li	t2, 27
	li	a1, 7
	fmv.w.x	fa3, s1
	li	s1, 29
	addi	s8, s7, %pcrel_lo(.Lpcrel_hi0)
	addi	s10, s10, %pcrel_lo(.Lpcrel_hi1)
	addiw	a5, a5, 64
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
	slli	s2, s2, 7
	sd	s2, 584(sp)                     # 8-byte Folded Spill
	slli	t3, s3, 8
	slli	s4, s4, 7
	slli	s5, s5, 9
	sd	s5, 544(sp)                     # 8-byte Folded Spill
	slli	s6, s6, 7
	sd	s6, 576(sp)                     # 8-byte Folded Spill
	slli	s7, t5, 8
	slli	s9, s9, 7
	slli	s11, s11, 10
	ld	s2, 296(sp)                     # 8-byte Folded Reload
	slli	ra, ra, 7
	slli	s0, s0, 8
	sd	s0, 592(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 7
	sd	t2, 560(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 9
	sd	a1, 632(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 7
	sd	s1, 624(sp)                     # 8-byte Folded Spill
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	li	a1, 15
	slli	t5, a1, 8
	li	s5, 31
	slli	s5, s5, 7
	sd	s5, 608(sp)                     # 8-byte Folded Spill
	lui	a1, 32
	addiw	s0, a1, 64
	add	a1, s8, s0
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	add	a1, s10, s0
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	add	s0, s0, a2
	sd	s0, 200(sp)                     # 8-byte Folded Spill
	add	a1, s8, a5
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	add	a1, s10, a5
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	add	a5, a5, a2
	sd	a5, 184(sp)                     # 8-byte Folded Spill
	add	a1, s8, a0
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	add	a1, s10, a0
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	add	a0, s8, a6
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	a0, s10, a6
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	add	a6, a6, a2
	sd	a6, 152(sp)                     # 8-byte Folded Spill
	add	a0, s8, a7
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a0, s10, a7
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	add	a7, a7, a2
	sd	a7, 136(sp)                     # 8-byte Folded Spill
	add	a0, s8, t0
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	add	a0, s10, t0
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	add	t0, t0, a2
	sd	t0, 120(sp)                     # 8-byte Folded Spill
	add	a0, s8, t1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	add	a0, s10, t1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	t1, t1, a2
	sd	t1, 104(sp)                     # 8-byte Folded Spill
	lui	a0, 256
	addiw	a0, a0, 64
	add	a1, a3, a0
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	add	a1, a2, a0
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	add	a0, a0, s8
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	add	a0, a3, a4
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	add	a0, a2, a4
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	add	a4, a4, s8
	sd	a4, 56(sp)                      # 8-byte Folded Spill
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	add	a3, a3, t4
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	sd	a2, 272(sp)                     # 8-byte Folded Spill
	add	a2, a2, t4
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	add	t4, t4, s8
	sd	t4, 32(sp)                      # 8-byte Folded Spill
	li	a2, 8
	fsw	fa3, 284(sp)                    # 4-byte Folded Spill
	sd	t6, 416(sp)                     # 8-byte Folded Spill
	sd	t3, 496(sp)                     # 8-byte Folded Spill
	sd	s4, 640(sp)                     # 8-byte Folded Spill
	sd	s7, 568(sp)                     # 8-byte Folded Spill
	sd	s9, 488(sp)                     # 8-byte Folded Spill
	sd	s11, 408(sp)                    # 8-byte Folded Spill
	sd	ra, 600(sp)                     # 8-byte Folded Spill
	sd	t5, 616(sp)                     # 8-byte Folded Spill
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
	sd	a2, 504(sp)                     # 8-byte Folded Spill
	slli	s0, s2, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi4)
	sd	a0, 512(sp)                     # 8-byte Folded Spill
	add	s0, s0, a0
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s1, %pcrel_lo(.Lpcrel_hi5)(a1)
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_2
	j	.LBB0_78
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 4(s0)
	flw	fa4, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 128(s0)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_3
	j	.LBB0_79
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 1
	flw	fa4, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 8(s0)
	slli	a1, a1, 2
	ld	s11, 512(sp)                    # 8-byte Folded Reload
	add	a1, a1, s11
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_4
	j	.LBB0_80
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 2
	flw	fa4, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 12(s0)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_5
	j	.LBB0_81
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 3
	flw	fa4, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 16(s0)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_6
	j	.LBB0_82
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 4
	flw	fa4, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 20(s0)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_7
	j	.LBB0_83
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 5
	flw	fa4, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 24(s0)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_8
	j	.LBB0_84
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s2, 6
	flw	fa4, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 28(s0)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	bnez	a0, .LBB0_9
	j	.LBB0_85
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	s5, 0
	sd	s2, 296(sp)                     # 8-byte Folded Spill
	addi	a0, s2, 7
	flw	fa3, 284(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	slli	a0, a0, 2
	add	a0, a0, s11
	fsw	fa5, 128(a0)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	slli	s1, s3, 3
	sd	s1, 400(sp)                     # 8-byte Folded Spill
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	ld	a5, 224(sp)                     # 8-byte Folded Reload
	ld	s1, 144(sp)                     # 8-byte Folded Reload
	ld	s0, 232(sp)                     # 8-byte Folded Reload
	ld	t6, 160(sp)                     # 8-byte Folded Reload
	ld	s2, 240(sp)                     # 8-byte Folded Reload
	ld	s4, 176(sp)                     # 8-byte Folded Reload
	ld	s7, 248(sp)                     # 8-byte Folded Reload
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	ld	s9, 256(sp)                     # 8-byte Folded Reload
	ld	a6, 208(sp)                     # 8-byte Folded Reload
	ld	t5, 264(sp)                     # 8-byte Folded Reload
	sd	s8, 24(sp)                      # 8-byte Folded Spill
	mv	t2, s8
	sd	s10, 0(sp)                      # 8-byte Folded Spill
	mv	t3, s10
	mv	a1, s11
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
	sd	a2, 552(sp)                     # 8-byte Folded Spill
	mv	s11, a2
	sd	s3, 536(sp)                     # 8-byte Folded Spill
	sd	a4, 528(sp)                     # 8-byte Folded Spill
	sd	a5, 520(sp)                     # 8-byte Folded Spill
	sd	s1, 480(sp)                     # 8-byte Folded Spill
	sd	s0, 472(sp)                     # 8-byte Folded Spill
	sd	t6, 464(sp)                     # 8-byte Folded Spill
	sd	s2, 456(sp)                     # 8-byte Folded Spill
	sd	s4, 448(sp)                     # 8-byte Folded Spill
	sd	s7, 440(sp)                     # 8-byte Folded Spill
	sd	a3, 432(sp)                     # 8-byte Folded Spill
	mv	s8, a3
	sd	s9, 424(sp)                     # 8-byte Folded Spill
	mv	s6, a6
	mv	s10, a6
	mv	ra, t5
	mv	a6, t2
	mv	a7, t3
	ld	t0, 296(sp)                     # 8-byte Folded Reload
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
	add	t1, t1, a1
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
	mv	a1, s10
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
	mv	a1, s8
	mv	a2, s9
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
	mv	a1, s4
	mv	a2, s7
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
	mv	a2, s2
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
	mv	a1, s11
	mv	a2, s3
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
	lui	a0, 1
	add	a7, a7, a0
	add	a6, a6, a0
	add	ra, ra, a0
	add	s10, s10, a0
	add	s9, s9, a0
	add	s8, s8, a0
	add	s7, s7, a0
	add	s4, s4, a0
	add	s2, s2, a0
	add	t6, t6, a0
	add	s0, s0, a0
	add	s1, s1, a0
	add	a5, a5, a0
	add	a4, a4, a0
	add	s3, s3, a0
	add	s11, s11, a0
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	ld	a1, 512(sp)                     # 8-byte Folded Reload
	bne	t0, a0, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	addiw	s5, s5, 1
	lui	a0, 256
	add	t3, t3, a0
	add	t2, t2, a0
	add	t5, t5, a0
	add	a6, s6, a0
	ld	s9, 424(sp)                     # 8-byte Folded Reload
	add	s9, s9, a0
	ld	a3, 432(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s7, 440(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s4, 448(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s2, 456(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	t6, 464(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s0, 472(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 480(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 520(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 528(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s3, 536(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a2, 552(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	li	a0, 4
	bne	s5, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	s5, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, zero
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	add	a0, a0, a1
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	s11, 216(sp)                    # 8-byte Folded Reload
	ld	s3, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 224(sp)                     # 8-byte Folded Reload
	ld	a5, 120(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	ld	s0, 136(sp)                     # 8-byte Folded Reload
	ld	t6, 240(sp)                     # 8-byte Folded Reload
	ld	s2, 152(sp)                     # 8-byte Folded Reload
	ld	s4, 248(sp)                     # 8-byte Folded Reload
	ld	s7, 168(sp)                     # 8-byte Folded Reload
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	ld	s9, 184(sp)                     # 8-byte Folded Reload
	ld	t4, 264(sp)                     # 8-byte Folded Reload
	ld	t5, 200(sp)                     # 8-byte Folded Reload
	ld	t2, 272(sp)                     # 8-byte Folded Reload
	ld	t3, 24(sp)                      # 8-byte Folded Reload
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
	sd	s11, 552(sp)                    # 8-byte Folded Spill
	sd	s3, 536(sp)                     # 8-byte Folded Spill
	sd	a4, 528(sp)                     # 8-byte Folded Spill
	sd	a5, 520(sp)                     # 8-byte Folded Spill
	sd	s1, 480(sp)                     # 8-byte Folded Spill
	sd	s0, 472(sp)                     # 8-byte Folded Spill
	sd	t6, 464(sp)                     # 8-byte Folded Spill
	sd	s2, 456(sp)                     # 8-byte Folded Spill
	sd	s4, 448(sp)                     # 8-byte Folded Spill
	sd	s7, 440(sp)                     # 8-byte Folded Spill
	sd	s8, 432(sp)                     # 8-byte Folded Spill
	mv	s6, s9
	mv	s10, t4
	mv	ra, t5
	mv	a6, t2
	mv	a7, t3
	ld	t0, 296(sp)                     # 8-byte Folded Reload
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
	add	t1, t1, a1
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
	mv	a1, s10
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
	mv	a1, s8
	mv	a2, s9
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
	mv	a1, s4
	mv	a2, s7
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
	mv	a2, s2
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
	mv	a1, s11
	mv	a2, s3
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
	lui	a0, 1
	add	a7, a7, a0
	add	a6, a6, a0
	add	ra, ra, a0
	add	s10, s10, a0
	add	s9, s9, a0
	add	s8, s8, a0
	add	s7, s7, a0
	add	s4, s4, a0
	add	s2, s2, a0
	add	t6, t6, a0
	add	s0, s0, a0
	add	s1, s1, a0
	add	a5, a5, a0
	add	a4, a4, a0
	add	s3, s3, a0
	fsw	fa4, 384(t1)
	add	s11, s11, a0
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	ld	a1, 512(sp)                     # 8-byte Folded Reload
	bne	t0, a0, .LBB0_31
# %bb.48:                               #   in Loop: Header=BB0_30 Depth=2
	addiw	s5, s5, 1
	lui	a0, 256
	add	t3, t3, a0
	add	t2, t2, a0
	add	t5, t5, a0
	add	t4, t4, a0
	add	s9, s6, a0
	ld	s8, 432(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	ld	s7, 440(sp)                     # 8-byte Folded Reload
	add	s7, s7, a0
	ld	s4, 448(sp)                     # 8-byte Folded Reload
	add	s4, s4, a0
	ld	s2, 456(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	t6, 464(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s0, 472(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	s1, 480(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a5, 520(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 528(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s3, 536(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s11, 552(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	li	a0, 4
	bne	s5, a0, .LBB0_30
# %bb.49:                               #   in Loop: Header=BB0_1 Depth=1
	sd	zero, 360(sp)                   # 8-byte Folded Spill
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	li	a1, 0
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_51 Depth 3
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	ld	s1, 360(sp)                     # 8-byte Folded Reload
	addi	a0, s1, 1
	addi	a1, s1, 2
	addi	a2, s1, 3
	addi	a3, s1, 4
	addi	a4, s1, 5
	addi	a5, s1, 6
	addi	s1, s1, 7
	slli	a0, a0, 17
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 17
	sd	a1, 344(sp)                     # 8-byte Folded Spill
	slli	a2, a2, 17
	sd	a2, 336(sp)                     # 8-byte Folded Spill
	slli	a3, a3, 17
	sd	a3, 328(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 17
	sd	a4, 320(sp)                     # 8-byte Folded Spill
	slli	a5, a5, 17
	sd	a5, 312(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 17
	sd	s1, 304(sp)                     # 8-byte Folded Spill
	ld	a4, 296(sp)                     # 8-byte Folded Reload
.LBB0_51:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	sd	a4, 536(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a4, 536(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 2
	ld	s0, 360(sp)                     # 8-byte Folded Reload
	slli	s0, s0, 17
.Lpcrel_hi6:
	auipc	s1, %pcrel_hi(DXnorm)
	ld	s10, 536(sp)                    # 8-byte Folded Reload
	slli	s10, s10, 12
	lui	a1, 1
	addiw	t3, a1, -1984
	addiw	t5, a1, -1856
	addiw	t4, a1, -1728
	addiw	t2, a1, -1600
	addiw	t1, a1, -1472
	addiw	a6, a1, -1344
	addiw	a5, a1, -1216
	addiw	a2, a1, -1088
	addiw	a0, a1, -960
	sd	a0, 480(sp)                     # 8-byte Folded Spill
	addiw	a3, a1, -832
	addiw	a0, a1, -704
	sd	a0, 528(sp)                     # 8-byte Folded Spill
	addiw	s5, a1, -576
	addiw	s6, a1, -448
	addiw	a0, a1, -320
	sd	a0, 472(sp)                     # 8-byte Folded Spill
	addiw	a0, a1, -192
	sd	a0, 552(sp)                     # 8-byte Folded Spill
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	add	a0, a0, a4
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	addi	s2, s1, %pcrel_lo(.Lpcrel_hi6)
	flw	fa5, 512(a0)
	add	s9, s2, s0
	ld	a1, 352(sp)                     # 8-byte Folded Reload
	add	s8, s2, a1
	ld	a4, 344(sp)                     # 8-byte Folded Reload
	add	a4, a4, s2
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	add	s0, s0, s2
	ld	s1, 328(sp)                     # 8-byte Folded Reload
	add	s1, s1, s2
	ld	ra, 320(sp)                     # 8-byte Folded Reload
	add	ra, ra, s2
	ld	s7, 312(sp)                     # 8-byte Folded Reload
	add	s7, s7, s2
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	add	s2, s2, a1
	add	s9, s9, s10
	add	s8, s8, s10
	add	a4, a4, s10
	add	s0, s0, s10
	add	s1, s1, s10
	add	ra, ra, s10
	add	s7, s7, s10
	add	s10, s10, s2
	addi	a1, s9, 64
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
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
	ld	t0, 416(sp)                     # 8-byte Folded Reload
	add	a1, s9, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s9, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 584(sp)                     # 8-byte Folded Reload
	add	a1, s9, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s9, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 496(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s9, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s9, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 544(sp)                     # 8-byte Folded Reload
	add	a1, s9, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	t1, 448(sp)                     # 8-byte Folded Spill
	add	a1, s9, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a7, a6
	add	a1, s9, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 568(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a6, a5
	sd	a5, 456(sp)                     # 8-byte Folded Spill
	add	a1, s9, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 488(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a5, a2
	add	a1, s9, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 408(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a2, 480(sp)                     # 8-byte Folded Reload
	add	a1, s9, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a3, 520(sp)                     # 8-byte Folded Spill
	add	a1, s9, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s11, 528(sp)                    # 8-byte Folded Reload
	add	a1, s9, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 560(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	lui	s2, 1
	sd	s5, 432(sp)                     # 8-byte Folded Spill
	add	a1, s9, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s9, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s3, 472(sp)                     # 8-byte Folded Reload
	add	a1, s9, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 552(sp)                     # 8-byte Folded Reload
	add	a1, a1, s9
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
	addiw	s2, s2, -64
	add	s9, s9, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	addi	a1, s8, 64
	#APP
	vfredosum.vs	v31, v1, v31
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
	add	a1, s8, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s4, 496(sp)                     # 8-byte Folded Reload
	add	a1, s8, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, t4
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
	add	a1, s8, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 576(sp)                     # 8-byte Folded Reload
	add	a1, s8, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, a7
	mv	s9, a7
	sd	a7, 464(sp)                     # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 568(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 488(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, a5
	mv	a7, a5
	sd	a5, 440(sp)                     # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 408(sp)                     # 8-byte Folded Reload
	add	a1, s8, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, a2
	mv	t1, a2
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
	add	a1, s8, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s8, s11
	mv	a6, s11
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
	add	a1, s8, s5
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
	add	a1, s8, s6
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
	add	a1, s8, s3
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
	ld	a2, 552(sp)                     # 8-byte Folded Reload
	add	a1, s8, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	s8, s8, s2
	mv	s3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s8)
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
	mv	s2, t0
	add	a1, a4, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	s8, t3
	add	a1, a4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a3, 584(sp)                     # 8-byte Folded Reload
	add	a1, a4, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	t5, 376(sp)                     # 8-byte Folded Spill
	add	a1, a4, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	t4, 384(sp)                     # 8-byte Folded Spill
	add	a1, a4, t4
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
	add	a1, a4, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t3, 544(sp)                     # 8-byte Folded Reload
	add	a1, a4, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t0, 448(sp)                     # 8-byte Folded Reload
	add	a1, a4, t0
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
	add	a1, a4, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 568(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a5, 456(sp)                     # 8-byte Folded Reload
	add	a1, a4, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s11, 488(sp)                    # 8-byte Folded Reload
	add	a1, a4, s11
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
	mv	s5, t6
	add	a1, a4, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a4, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 520(sp)                     # 8-byte Folded Reload
	add	a1, a4, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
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
	ld	a1, 560(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a6, 432(sp)                     # 8-byte Folded Reload
	add	a1, a4, a6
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
	add	a1, a4, s6
	mv	t6, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s6, 472(sp)                     # 8-byte Folded Reload
	add	a1, a4, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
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
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a4, a4, s3
	mv	a7, s3
	sd	s3, 424(sp)                     # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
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
	add	a1, s0, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s8
	mv	t1, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s4
	mv	a3, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, t4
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
	mv	a2, t2
	add	a1, s0, t2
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
	add	a1, s0, t0
	mv	s9, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s3, 576(sp)                     # 8-byte Folded Reload
	add	a1, s0, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t0, 464(sp)                     # 8-byte Folded Reload
	add	a1, s0, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a4, 568(sp)                     # 8-byte Folded Reload
	add	a1, s0, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, a5
	mv	t3, a5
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
	ld	t5, 440(sp)                     # 8-byte Folded Reload
	add	a1, s0, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	t2, s5
	add	a1, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s8, 480(sp)                     # 8-byte Folded Reload
	add	a1, s0, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 528(sp)                     # 8-byte Folded Reload
	add	a1, s0, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 560(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, a6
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
	add	a1, s0, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s0, s6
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
	ld	s5, 552(sp)                     # 8-byte Folded Reload
	add	a1, s0, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	s0, s0, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	a7, 560(sp)                     # 8-byte Folded Reload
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
	mv	s4, s2
	add	a1, s1, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t1
	mv	s2, t1
	sd	t1, 368(sp)                     # 8-byte Folded Spill
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s0, 584(sp)                     # 8-byte Folded Reload
	add	a1, s1, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t1, 376(sp)                     # 8-byte Folded Reload
	add	a1, s1, t1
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
	ld	a3, 384(sp)                     # 8-byte Folded Reload
	add	a1, s1, a3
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
	add	a1, s1, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a6, 544(sp)                     # 8-byte Folded Reload
	add	a1, s1, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, s9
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
	mv	a5, t0
	add	a1, s1, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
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
	add	a1, s1, s11
	mv	a4, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s1, t2
	mv	t0, t2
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
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s11, 520(sp)                    # 8-byte Folded Reload
	add	a1, s1, s11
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
	add	a1, s1, a0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	s3, a7
	add	a1, s1, a7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	a1, s1, a0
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
	mv	t4, t6
	add	a1, s1, t6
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
	add	a1, s1, s6
	mv	s9, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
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
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s6, 424(sp)                     # 8-byte Folded Reload
	add	s1, s1, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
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
	add	a1, ra, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	t2, t1
	add	a1, ra, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t1, 496(sp)                     # 8-byte Folded Reload
	add	a1, ra, t1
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
	ld	a1, 640(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	add	a1, ra, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	s2, a6
	add	a1, ra, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t3, 448(sp)                     # 8-byte Folded Reload
	add	a1, ra, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t6, 576(sp)                     # 8-byte Folded Reload
	add	a1, ra, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, a5
	mv	s4, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t5, 568(sp)                     # 8-byte Folded Reload
	add	a1, ra, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a6, 456(sp)                     # 8-byte Folded Reload
	add	a1, ra, a6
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
	ld	s5, 440(sp)                     # 8-byte Folded Reload
	add	a1, ra, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a5, t0
	add	a1, ra, t0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	a7, s8
	add	a1, ra, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 600(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s11
	mv	t0, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s0, 592(sp)                     # 8-byte Folded Reload
	add	a1, ra, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s8, 528(sp)                     # 8-byte Folded Reload
	add	a1, ra, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s3
	mv	s11, s3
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
	ld	a1, 632(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, t4
	mv	s3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, ra, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 616(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s1, 552(sp)                     # 8-byte Folded Reload
	add	a1, ra, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	ra, ra, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	ld	t4, 600(sp)                     # 8-byte Folded Reload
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
	ld	s6, 416(sp)                     # 8-byte Folded Reload
	add	a1, s7, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	ra, 368(sp)                     # 8-byte Folded Reload
	add	a1, s7, ra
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
	add	a1, s7, a3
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
	add	a1, s7, a2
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
	add	a1, s7, t3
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
	add	a1, s7, s4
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
	add	a1, s7, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, a4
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
	add	a1, s7, a5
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
	add	a1, s7, t4
	mv	a2, t4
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
	add	a1, s7, s0
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, s8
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
	add	a1, s7, a0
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
	add	a1, s7, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 624(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s7, s9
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
	add	a1, s7, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 608(sp)                     # 8-byte Folded Reload
	add	a1, a1, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s2, 424(sp)                     # 8-byte Folded Reload
	add	s7, s7, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	addi	a1, s10, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 960
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1088
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1216
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1344
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1472
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1600
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1728
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1856
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s10, 1984
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s10, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	s4, s10, ra
	mv	s7, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	ld	s4, 640(sp)                     # 8-byte Folded Reload
	ld	a1, 584(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t6, s10, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	add	a1, s10, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t5, s10, a3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	ld	t5, 616(sp)                     # 8-byte Folded Reload
	add	a1, s10, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t4, 392(sp)                     # 8-byte Folded Reload
	add	t4, t4, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	ld	a1, 544(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t3, t3, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	ld	a1, 576(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	t2, 464(sp)                     # 8-byte Folded Reload
	add	t2, t2, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	add	a1, s10, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t1, s10, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	add	a1, s10, a4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	t0, s10, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	add	a1, s10, a5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a7, a7, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	add	a1, s10, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a6, 520(sp)                     # 8-byte Folded Reload
	add	a6, a6, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	ld	a1, 592(sp)                     # 8-byte Folded Reload
	add	a1, a1, s10
	ld	a4, 536(sp)                     # 8-byte Folded Reload
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a5, s10, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a1, s10, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a0, a0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 632(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a3, s10, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	ld	a0, 624(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a2, s10, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a0, s10, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	s3, s10, s1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	ld	a0, 608(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	s2, s2, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a4, a4, 1
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	fsw	fa5, 512(a0)
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	beq	a4, a0, .LBB0_52
	j	.LBB0_51
.LBB0_52:                               #   in Loop: Header=BB0_50 Depth=2
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	ld	a0, 360(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	li	a0, 4
	beq	a1, a0, .LBB0_53
	j	.LBB0_50
.LBB0_53:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	t4, 8(sp)                       # 8-byte Folded Reload
	mv	a6, t4
	ld	a7, 272(sp)                     # 8-byte Folded Reload
	ld	s8, 24(sp)                      # 8-byte Folded Reload
	mv	t0, s8
	ld	s2, 296(sp)                     # 8-byte Folded Reload
	mv	t1, s2
	ld	s10, 0(sp)                      # 8-byte Folded Reload
	lui	a3, 290816
.LBB0_54:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_55 Depth 3
                                        #         Child Loop BB0_56 Depth 4
	li	t2, 0
	slli	a5, t1, 2
	ld	a0, 512(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	mv	t3, a6
	mv	s6, a7
	mv	a4, t0
.LBB0_55:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_54 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_56 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, s6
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
	lui	a0, 32
	add	a4, a4, a0
	add	s6, s6, a0
	add	t3, t3, a0
	li	a0, 8
	bne	t2, a0, .LBB0_55
# %bb.58:                               #   in Loop: Header=BB0_54 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_54
# %bb.59:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	t0, 96(sp)                      # 8-byte Folded Reload
	mv	t1, s2
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_61 Depth 3
                                        #         Child Loop BB0_62 Depth 4
	slli	a4, t1, 2
	ld	a0, 512(sp)                     # 8-byte Folded Reload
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
	lui	a0, 32
	add	a5, a5, a0
	add	a3, a3, a0
	add	t3, t3, a0
	li	a0, 16
	bne	t2, a0, .LBB0_61
# %bb.64:                               #   in Loop: Header=BB0_60 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_60
# %bb.65:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 56(sp)                      # 8-byte Folded Reload
	ld	a7, 64(sp)                      # 8-byte Folded Reload
	ld	t0, 72(sp)                      # 8-byte Folded Reload
	mv	t1, s2
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_67 Depth 3
                                        #         Child Loop BB0_68 Depth 4
	slli	a4, t1, 2
	ld	a0, 512(sp)                     # 8-byte Folded Reload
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
	lui	a0, 32
	add	a5, a5, a0
	add	a3, a3, a0
	add	t3, t3, a0
	li	a0, 24
	bne	t2, a0, .LBB0_67
# %bb.70:                               #   in Loop: Header=BB0_66 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a0, 504(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_66
# %bb.71:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 32(sp)                      # 8-byte Folded Reload
	ld	a7, 40(sp)                      # 8-byte Folded Reload
	ld	t0, 48(sp)                      # 8-byte Folded Reload
	mv	t1, s2
.LBB0_72:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_73 Depth 3
                                        #         Child Loop BB0_74 Depth 4
	slli	a4, t1, 2
	ld	a0, 512(sp)                     # 8-byte Folded Reload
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
	lui	a0, 32
	add	a5, a5, a0
	add	a3, a3, a0
	add	t3, t3, a0
	li	a0, 32
	bne	t2, a0, .LBB0_73
# %bb.76:                               #   in Loop: Header=BB0_72 Depth=2
	addi	t1, t1, 1
	lui	a0, 1
	add	t0, t0, a0
	add	a7, a7, a0
	add	a6, a6, a0
	ld	a2, 504(sp)                     # 8-byte Folded Reload
	bne	t1, a2, .LBB0_72
# %bb.77:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	addi	s3, s3, 1
	addi	s2, s2, 8
	addi	a2, a2, 8
	lui	a1, 8
	add	s10, s10, a1
	add	s8, s8, a1
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 272(sp)                     # 8-byte Folded Spill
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
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	t4, t4, a1
	sd	t4, 8(sp)                       # 8-byte Folded Spill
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
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	li	a0, 4
	beq	s3, a0, .LBB0_86
	j	.LBB0_1
.LBB0_78:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_2
.LBB0_79:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_3
.LBB0_80:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_4
.LBB0_81:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_5
.LBB0_82:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_6
.LBB0_83:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_7
.LBB0_84:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_8
.LBB0_85:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_9
.LBB0_86:
	ld	ra, 744(sp)                     # 8-byte Folded Reload
	ld	s0, 736(sp)                     # 8-byte Folded Reload
	ld	s1, 728(sp)                     # 8-byte Folded Reload
	ld	s2, 720(sp)                     # 8-byte Folded Reload
	ld	s3, 712(sp)                     # 8-byte Folded Reload
	ld	s4, 704(sp)                     # 8-byte Folded Reload
	ld	s5, 696(sp)                     # 8-byte Folded Reload
	ld	s6, 688(sp)                     # 8-byte Folded Reload
	ld	s7, 680(sp)                     # 8-byte Folded Reload
	ld	s8, 672(sp)                     # 8-byte Folded Reload
	ld	s9, 664(sp)                     # 8-byte Folded Reload
	ld	s10, 656(sp)                    # 8-byte Folded Reload
	ld	s11, 648(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 752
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
