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
	li	s8, 0
	li	s11, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
	li	a6, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(DXnorm)
	lui	a7, 33
	lui	t0, 65
	lui	t1, 97
	lui	t2, 129
	lui	t3, 161
	lui	t4, 193
	lui	t5, 225
.Lpcrel_hi2:
	auipc	s5, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	s6, %pcrel_hi(DX)
	lui	t6, 257
	lui	s2, 513
	lui	s3, 769
	lui	s4, 260096
	addi	a3, a0, %pcrel_lo(.Lpcrel_hi0)
	slli	a6, a6, 11
	addi	a1, a2, %pcrel_lo(.Lpcrel_hi1)
	addiw	s1, a7, -2048
	addiw	s0, t0, -2048
	addiw	s7, t1, -2048
	addiw	s9, t2, -2048
	addiw	t1, t3, -2048
	addiw	t0, t4, -2048
	addiw	a7, t5, -2048
	addi	a5, s5, %pcrel_lo(.Lpcrel_hi2)
	addi	a4, s6, %pcrel_lo(.Lpcrel_hi3)
	addiw	t2, t6, -2048
	addiw	t3, s2, -2048
	addiw	t4, s3, -2048
	fmv.w.x	fa3, s4
	add	s2, a3, a6
	add	a2, a1, s1
	sd	a2, 280(sp)                     # 8-byte Folded Spill
	add	s3, a3, s1
	add	a2, a1, s0
	sd	a2, 272(sp)                     # 8-byte Folded Spill
	add	s5, a3, s0
	add	a2, a1, s7
	sd	a2, 264(sp)                     # 8-byte Folded Spill
	add	s6, a3, s7
	add	a2, a1, s9
	sd	a2, 256(sp)                     # 8-byte Folded Spill
	add	a2, a3, s9
	add	a0, a3, t1
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	add	a0, a3, t0
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	add	a3, a3, a7
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	add	s1, s1, a5
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	add	s0, s0, a5
	sd	s0, 184(sp)                     # 8-byte Folded Spill
	mv	s0, a2
	add	s7, s7, a5
	sd	s7, 176(sp)                     # 8-byte Folded Spill
	add	s9, s9, a5
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	add	a0, a1, t1
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	t1, t1, a5
	sd	t1, 160(sp)                     # 8-byte Folded Spill
	add	a0, a1, t0
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	t0, t0, a5
	sd	t0, 152(sp)                     # 8-byte Folded Spill
	add	a0, a1, a7
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a7, a7, a5
	sd	a7, 144(sp)                     # 8-byte Folded Spill
	add	ra, a1, a6
	add	t5, a5, a6
	add	t6, a4, a6
	add	a0, a4, t2
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	add	a0, a5, t2
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	add	t2, t2, a1
	sd	t2, 128(sp)                     # 8-byte Folded Spill
	add	a0, a4, t3
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	add	a0, a5, t3
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	t3, t3, a1
	sd	t3, 104(sp)                     # 8-byte Folded Spill
	add	a4, a4, t4
	sd	a4, 96(sp)                      # 8-byte Folded Spill
	add	a5, a5, t4
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	add	a1, a1, t4
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	li	s9, 128
	lui	s4, 1
	lui	s10, 290816
	lui	s7, 32
	li	a0, 8
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	fsw	fa3, 292(sp)                    # 4-byte Folded Spill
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
                                        #         Child Loop BB0_54 Depth 4
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
                                        #     Child Loop BB0_70 Depth 2
                                        #       Child Loop BB0_71 Depth 3
                                        #         Child Loop BB0_72 Depth 4
                                        #     Child Loop BB0_76 Depth 2
                                        #       Child Loop BB0_77 Depth 3
                                        #         Child Loop BB0_78 Depth 4
                                        #     Child Loop BB0_82 Depth 2
                                        #       Child Loop BB0_83 Depth 3
                                        #         Child Loop BB0_84 Depth 4
                                        #     Child Loop BB0_88 Depth 2
                                        #       Child Loop BB0_89 Depth 3
                                        #         Child Loop BB0_90 Depth 4
	sd	s2, 64(sp)                      # 8-byte Folded Spill
	sd	t6, 8(sp)                       # 8-byte Folded Spill
	sd	t5, 56(sp)                      # 8-byte Folded Spill
	sd	ra, 224(sp)                     # 8-byte Folded Spill
	slli	s1, s11, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi4)
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	add	s1, s1, a0
	lw	a0, 0(s1)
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
	beqz	a0, .LBB0_94
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s8, 72(sp)                      # 8-byte Folded Spill
	lw	a0, 4(s1)
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 128(s1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_95
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s11, 1
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 8(s1)
	slli	a1, a1, 2
	ld	s8, 448(sp)                     # 8-byte Folded Reload
	add	a1, a1, s8
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_96
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s11, 2
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 12(s1)
	slli	a1, a1, 2
	add	a1, a1, s8
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_97
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s11, 3
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 16(s1)
	slli	a1, a1, 2
	add	a1, a1, s8
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_98
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s11, 4
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 20(s1)
	slli	a1, a1, 2
	add	a1, a1, s8
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_99
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s11, 5
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 24(s1)
	slli	a1, a1, 2
	add	a1, a1, s8
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_100
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s11, 6
	flw	fa4, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 28(s1)
	slli	a1, a1, 2
	add	a1, a1, s8
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_101
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	sd	s11, 432(sp)                    # 8-byte Folded Spill
	addi	a0, s11, 7
	flw	fa3, 292(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	slli	a0, a0, 2
	add	a0, a0, s8
	fsw	fa5, 128(a0)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 3
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	ld	t1, 232(sp)                     # 8-byte Folded Reload
	ld	t2, 208(sp)                     # 8-byte Folded Reload
	ld	t3, 240(sp)                     # 8-byte Folded Reload
	ld	t4, 216(sp)                     # 8-byte Folded Reload
	ld	t5, 248(sp)                     # 8-byte Folded Reload
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	mv	t6, s0
	ld	ra, 256(sp)                     # 8-byte Folded Reload
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	mv	s2, s6
	ld	a4, 264(sp)                     # 8-byte Folded Reload
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	sd	s3, 40(sp)                      # 8-byte Folded Spill
	mv	s11, s3
	ld	a3, 280(sp)                     # 8-byte Folded Reload
	ld	a5, 224(sp)                     # 8-byte Folded Reload
	ld	s6, 64(sp)                      # 8-byte Folded Reload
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
	sd	a1, 424(sp)                     # 8-byte Folded Spill
	sd	t0, 416(sp)                     # 8-byte Folded Spill
	sd	t1, 408(sp)                     # 8-byte Folded Spill
	sd	t2, 400(sp)                     # 8-byte Folded Spill
	sd	t3, 392(sp)                     # 8-byte Folded Spill
	sd	t4, 384(sp)                     # 8-byte Folded Spill
	sd	t5, 376(sp)                     # 8-byte Folded Spill
	sd	t6, 368(sp)                     # 8-byte Folded Spill
	sd	ra, 360(sp)                     # 8-byte Folded Spill
	sd	s2, 352(sp)                     # 8-byte Folded Spill
	sd	a4, 344(sp)                     # 8-byte Folded Spill
	sd	s5, 336(sp)                     # 8-byte Folded Spill
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	mv	s3, a2
	sd	s11, 320(sp)                    # 8-byte Folded Spill
	sd	a3, 312(sp)                     # 8-byte Folded Spill
	mv	a0, a3
	sd	a5, 304(sp)                     # 8-byte Folded Spill
	mv	a2, a5
	sd	s6, 296(sp)                     # 8-byte Folded Spill
	ld	a6, 432(sp)                     # 8-byte Folded Reload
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
	slli	s0, a6, 2
	add	s0, s0, s8
	li	a7, 32
	mv	a3, a2
	mv	a5, s6
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a1, a5, -2048
	#APP
	vlse32.v	v1, (a1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a1, a3, -2048
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a3), s9
	#NO_APP
	add	a5, a5, s4
	addi	a7, a7, -1
	add	a3, a3, s4
	bnez	a7, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	li	a3, 32
	mv	s1, s11
	mv	a5, a0
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a1, s1, -2048
	#APP
	vlse32.v	v1, (a1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a1, a5, -2048
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (s1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a5), s9
	#NO_APP
	addi	a3, a3, -1
	add	a5, a5, s4
	add	s1, s1, s4
	bnez	a3, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=3
	li	a3, 32
	mv	a5, s5
	mv	a1, s3
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -2048
	#APP
	vlse32.v	v1, (s1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a1, -2048
	#APP
	vsse32.v	v3, (s1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	addi	a3, a3, -1
	add	a1, a1, s4
	add	a5, a5, s4
	bnez	a3, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_11 Depth=3
	li	a3, 32
	mv	a5, s2
	mv	a1, a4
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -2048
	#APP
	vlse32.v	v1, (s1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a1, -2048
	#APP
	vsse32.v	v3, (s1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	addi	a3, a3, -1
	add	a1, a1, s4
	add	a5, a5, s4
	bnez	a3, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=3
	li	a3, 32
	mv	a5, t6
	mv	a1, ra
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -2048
	#APP
	vlse32.v	v1, (s1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a1, -2048
	#APP
	vsse32.v	v3, (s1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	addi	a3, a3, -1
	add	a1, a1, s4
	add	a5, a5, s4
	bnez	a3, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_11 Depth=3
	li	a3, 32
	mv	a5, t4
	mv	a1, t5
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -2048
	#APP
	vlse32.v	v1, (s1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a1, -2048
	#APP
	vsse32.v	v3, (s1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	addi	a3, a3, -1
	add	a1, a1, s4
	add	a5, a5, s4
	bnez	a3, .LBB0_22
# %bb.23:                               #   in Loop: Header=BB0_11 Depth=3
	li	a3, 32
	mv	a5, t2
	mv	a1, t3
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -2048
	#APP
	vlse32.v	v1, (s1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a1, -2048
	#APP
	vsse32.v	v3, (s1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	addi	a3, a3, -1
	add	a1, a1, s4
	add	a5, a5, s4
	bnez	a3, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_11 Depth=3
	li	a3, 32
	mv	a5, t0
	mv	a1, t1
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	s1, a5, -2048
	#APP
	vlse32.v	v1, (s1), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a1, -2048
	#APP
	vsse32.v	v3, (s1), s9
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 256(s0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s9
	#NO_APP
	addi	a3, a3, -1
	add	a1, a1, s4
	add	a5, a5, s4
	bnez	a3, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=3
	addi	a6, a6, 1
	addi	s6, s6, 4
	addi	a2, a2, 4
	addi	a0, a0, 4
	addi	s11, s11, 4
	addi	s3, s3, 4
	addi	s5, s5, 4
	addi	a4, a4, 4
	addi	s2, s2, 4
	addi	ra, ra, 4
	addi	t6, t6, 4
	addi	t5, t5, 4
	addi	t4, t4, 4
	addi	t3, t3, 4
	addi	t2, t2, 4
	addi	t1, t1, 4
	addi	t0, t0, 4
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	ld	s8, 448(sp)                     # 8-byte Folded Reload
	bne	a6, a1, .LBB0_11
# %bb.28:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	ld	s6, 296(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	a5, 304(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a3, 312(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s11, 320(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s5, 336(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a4, 344(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s2, 352(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	ra, 360(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	t6, 368(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 376(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 384(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	t3, 392(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	ld	t2, 400(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t1, 408(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 416(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	li	a0, 4
	bne	a1, a0, .LBB0_10
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, zero
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	slli	a0, a0, 2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	add	a0, a0, s8
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	t0, 232(sp)                     # 8-byte Folded Reload
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	ld	a2, 152(sp)                     # 8-byte Folded Reload
	ld	t4, 248(sp)                     # 8-byte Folded Reload
	ld	t5, 160(sp)                     # 8-byte Folded Reload
	ld	t6, 256(sp)                     # 8-byte Folded Reload
	ld	s6, 168(sp)                     # 8-byte Folded Reload
	ld	ra, 264(sp)                     # 8-byte Folded Reload
	ld	s2, 176(sp)                     # 8-byte Folded Reload
	ld	s3, 272(sp)                     # 8-byte Folded Reload
	ld	s5, 184(sp)                     # 8-byte Folded Reload
	ld	s11, 280(sp)                    # 8-byte Folded Reload
	ld	t1, 192(sp)                     # 8-byte Folded Reload
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	ld	t3, 224(sp)                     # 8-byte Folded Reload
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
	sd	a1, 424(sp)                     # 8-byte Folded Spill
	sd	t0, 416(sp)                     # 8-byte Folded Spill
	sd	t2, 408(sp)                     # 8-byte Folded Spill
	sd	s1, 400(sp)                     # 8-byte Folded Spill
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	mv	a1, a2
	sd	t4, 384(sp)                     # 8-byte Folded Spill
	sd	t5, 376(sp)                     # 8-byte Folded Spill
	sd	t6, 368(sp)                     # 8-byte Folded Spill
	sd	s6, 360(sp)                     # 8-byte Folded Spill
	sd	ra, 352(sp)                     # 8-byte Folded Spill
	sd	s2, 344(sp)                     # 8-byte Folded Spill
	sd	s3, 336(sp)                     # 8-byte Folded Spill
	sd	s5, 328(sp)                     # 8-byte Folded Spill
	sd	s11, 320(sp)                    # 8-byte Folded Spill
	sd	t1, 312(sp)                     # 8-byte Folded Spill
	sd	a3, 304(sp)                     # 8-byte Folded Spill
	mv	a2, a3
	mv	a3, t3
	ld	a6, 432(sp)                     # 8-byte Folded Reload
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
	slli	s8, a6, 2
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	add	s8, s8, a0
	flw	fa4, 384(s8)
	#APP
	vfmv.s.f	v31, fa4
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a7, 32
	mv	s0, a2
	mv	a4, a3
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a0, a4, -2048
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	addi	a0, s0, -2048
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (s0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	add	a4, a4, s4
	addi	a7, a7, -1
	add	s0, s0, s4
	bnez	a7, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	li	s0, 32
	mv	a4, s11
	mv	a0, t1
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, a4, -2048
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	addi	a5, a0, -2048
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s0, s0, -1
	add	a0, a0, s4
	add	a4, a4, s4
	bnez	s0, .LBB0_34
# %bb.35:                               #   in Loop: Header=BB0_31 Depth=3
	li	s0, 32
	mv	a4, s3
	mv	a0, s5
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, a4, -2048
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	addi	a5, a0, -2048
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s0, s0, -1
	add	a0, a0, s4
	add	a4, a4, s4
	bnez	s0, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_31 Depth=3
	li	s0, 32
	mv	a4, ra
	mv	a0, s2
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, a4, -2048
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	addi	a5, a0, -2048
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s0, s0, -1
	add	a0, a0, s4
	add	a4, a4, s4
	bnez	s0, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_31 Depth=3
	li	s0, 32
	mv	a4, t6
	mv	a0, s6
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, a4, -2048
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	addi	a5, a0, -2048
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s0, s0, -1
	add	a0, a0, s4
	add	a4, a4, s4
	bnez	s0, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_31 Depth=3
	li	s0, 32
	mv	a4, t4
	mv	a0, t5
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, a4, -2048
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	addi	a5, a0, -2048
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s0, s0, -1
	add	a0, a0, s4
	add	a4, a4, s4
	bnez	s0, .LBB0_42
# %bb.43:                               #   in Loop: Header=BB0_31 Depth=3
	li	s0, 32
	mv	a4, s1
	mv	a0, a1
.LBB0_44:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, a4, -2048
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	addi	a5, a0, -2048
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s0, s0, -1
	add	a0, a0, s4
	add	a4, a4, s4
	bnez	s0, .LBB0_44
# %bb.45:                               #   in Loop: Header=BB0_31 Depth=3
	li	s0, 32
	mv	a4, t0
	mv	a0, t2
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a5, a4, -2048
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	addi	a5, a0, -2048
	#APP
	vlse32.v	v2, (a5), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v3, v31
	#NO_APP
	addi	s0, s0, -1
	add	a0, a0, s4
	add	a4, a4, s4
	bnez	s0, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_31 Depth=3
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	addi	a6, a6, 1
	addi	a3, a3, 4
	addi	a2, a2, 4
	addi	t1, t1, 4
	addi	s11, s11, 4
	addi	s5, s5, 4
	addi	s3, s3, 4
	addi	s2, s2, 4
	addi	ra, ra, 4
	addi	s6, s6, 4
	addi	t6, t6, 4
	addi	t5, t5, 4
	addi	t4, t4, 4
	addi	a1, a1, 4
	addi	s1, s1, 4
	addi	t2, t2, 4
	fsw	fa4, 384(s8)
	addi	t0, t0, 4
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	bne	a6, a0, .LBB0_31
# %bb.48:                               #   in Loop: Header=BB0_30 Depth=2
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	addiw	a1, a1, 1
	lui	a0, 256
	add	t3, t3, a0
	ld	a3, 304(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	t1, 312(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	s11, 320(sp)                    # 8-byte Folded Reload
	add	s11, s11, a0
	ld	s5, 328(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s3, 336(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s2, 344(sp)                     # 8-byte Folded Reload
	add	s2, s2, a0
	ld	ra, 352(sp)                     # 8-byte Folded Reload
	add	ra, ra, a0
	ld	s6, 360(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	t6, 368(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	t5, 376(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 384(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s1, 400(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	t2, 408(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t0, 416(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	li	a0, 4
	bne	a1, a0, .LBB0_30
# %bb.49:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 512
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a7, 232(sp)                     # 8-byte Folded Reload
	ld	t0, 240(sp)                     # 8-byte Folded Reload
	ld	t1, 248(sp)                     # 8-byte Folded Reload
	ld	t2, 256(sp)                     # 8-byte Folded Reload
	ld	t3, 264(sp)                     # 8-byte Folded Reload
	ld	t4, 272(sp)                     # 8-byte Folded Reload
	ld	t5, 280(sp)                     # 8-byte Folded Reload
	ld	ra, 224(sp)                     # 8-byte Folded Reload
	mv	t6, ra
	ld	s11, 432(sp)                    # 8-byte Folded Reload
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
	mv	s2, a7
	mv	s5, t0
	mv	s6, t1
	mv	s8, t2
	mv	a5, t3
	mv	s1, t4
	mv	s0, t5
	mv	a3, t6
	mv	a1, s11
.LBB0_51:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
                                        #         Child Loop BB0_56 Depth 4
                                        #         Child Loop BB0_58 Depth 4
                                        #         Child Loop BB0_60 Depth 4
                                        #         Child Loop BB0_62 Depth 4
                                        #         Child Loop BB0_64 Depth 4
                                        #         Child Loop BB0_66 Depth 4
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	s3, a1, 2
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	flw	fa5, 512(s3)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a2, 32
	mv	a0, a3
.LBB0_52:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 32
	mv	a0, s0
.LBB0_54:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_54
# %bb.55:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 32
	mv	a0, s1
.LBB0_56:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_56
# %bb.57:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 32
	mv	a0, a5
.LBB0_58:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_58
# %bb.59:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 32
	mv	a0, s8
.LBB0_60:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_60
# %bb.61:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 32
	mv	a0, s6
.LBB0_62:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 32
	mv	a0, s5
.LBB0_64:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_64
# %bb.65:                               #   in Loop: Header=BB0_51 Depth=3
	li	a2, 32
	mv	a0, s2
.LBB0_66:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	addi	a4, a0, -2048
	#APP
	vlse32.v	v1, (a4), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a0, a0, s4
	bnez	a2, .LBB0_66
# %bb.67:                               #   in Loop: Header=BB0_51 Depth=3
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a1, a1, 1
	addi	a3, a3, 4
	addi	s0, s0, 4
	addi	s1, s1, 4
	addi	a5, a5, 4
	addi	s8, s8, 4
	addi	s6, s6, 4
	addi	s5, s5, 4
	fsw	fa5, 512(s3)
	addi	s2, s2, 4
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	bne	a1, a0, .LBB0_51
# %bb.68:                               #   in Loop: Header=BB0_50 Depth=2
	addiw	a6, a6, 1
	lui	a0, 256
	add	t6, t6, a0
	add	t5, t5, a0
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	add	t1, t1, a0
	add	t0, t0, a0
	add	a7, a7, a0
	li	a0, 4
	bne	a6, a0, .LBB0_50
# %bb.69:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	t6, 8(sp)                       # 8-byte Folded Reload
	mv	a6, t6
	ld	t5, 56(sp)                      # 8-byte Folded Reload
	mv	a7, t5
	mv	t0, ra
	mv	t1, s11
	ld	s2, 64(sp)                      # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 24(sp)                      # 8-byte Folded Reload
	ld	t4, 48(sp)                      # 8-byte Folded Reload
	li	s8, 8
.LBB0_70:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_71 Depth 3
                                        #         Child Loop BB0_72 Depth 4
	li	t2, 0
	slli	a5, t1, 2
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	mv	t3, a6
	mv	a3, a7
	mv	a4, t0
.LBB0_71:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_70 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_72 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a4
.LBB0_72:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_70 Depth=2
                                        #       Parent Loop BB0_71 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 128(a5)
	addi	s1, a2, -2048
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (s1), s9
	#NO_APP
	flw	fa5, 512(a5)
	addi	s1, a1, -2048
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (s1), s9
	#NO_APP
	flw	fa4, 384(a5)
	fmv.w.x	fa5, s10
	addi	s1, a0, -2048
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
	vsse32.v	v2, (s1), s9
	#NO_APP
	flw	fa4, 128(a5)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s9
	#NO_APP
	flw	fa4, 512(a5)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (a1), s9
	#NO_APP
	flw	fa4, 384(a5)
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
	vsse32.v	v2, (a0), s9
	#NO_APP
	add	a2, a2, s4
	add	a1, a1, s4
	addi	s0, s0, -1
	add	a0, a0, s4
	bnez	s0, .LBB0_72
# %bb.73:                               #   in Loop: Header=BB0_71 Depth=3
	addi	t2, t2, 1
	add	a4, a4, s7
	add	a3, a3, s7
	add	t3, t3, s7
	bne	t2, s8, .LBB0_71
# %bb.74:                               #   in Loop: Header=BB0_70 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_70
# %bb.75:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 136(sp)                     # 8-byte Folded Reload
	mv	t0, t4
	mv	t1, s11
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	ld	a1, 448(sp)                     # 8-byte Folded Reload
.LBB0_76:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_77 Depth 3
                                        #         Child Loop BB0_78 Depth 4
	slli	a4, t1, 2
	add	a4, a4, a1
	li	t2, 8
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_77:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_76 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_78 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_78:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_76 Depth=2
                                        #       Parent Loop BB0_77 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -2048
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s1), s9
	#NO_APP
	flw	fa4, 512(a4)
	addi	s1, a1, -2048
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s1), s9
	#NO_APP
	flw	fa4, 384(a4)
	addi	s1, a2, -2048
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
	vsse32.v	v2, (s1), s9
	#NO_APP
	flw	fa4, 128(a4)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	flw	fa4, 512(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (a1), s9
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
	vsse32.v	v2, (a2), s9
	#NO_APP
	addi	s0, s0, -1
	add	a2, a2, s4
	add	a1, a1, s4
	add	a0, a0, s4
	bnez	s0, .LBB0_78
# %bb.79:                               #   in Loop: Header=BB0_77 Depth=3
	addi	t2, t2, 1
	add	a5, a5, s7
	add	a3, a3, s7
	add	t3, t3, s7
	li	a0, 16
	bne	t2, a0, .LBB0_77
# %bb.80:                               #   in Loop: Header=BB0_76 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	ld	a1, 448(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_76
# %bb.81:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 104(sp)                     # 8-byte Folded Reload
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 120(sp)                     # 8-byte Folded Reload
	mv	t1, s11
.LBB0_82:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_83 Depth 3
                                        #         Child Loop BB0_84 Depth 4
	slli	a4, t1, 2
	add	a4, a4, a1
	li	t2, 16
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_83:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_84 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_84:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_82 Depth=2
                                        #       Parent Loop BB0_83 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -2048
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s1), s9
	#NO_APP
	flw	fa4, 512(a4)
	addi	s1, a1, -2048
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s1), s9
	#NO_APP
	flw	fa4, 384(a4)
	addi	s1, a2, -2048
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
	vsse32.v	v2, (s1), s9
	#NO_APP
	flw	fa4, 128(a4)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	flw	fa4, 512(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (a1), s9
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
	vsse32.v	v2, (a2), s9
	#NO_APP
	addi	s0, s0, -1
	add	a2, a2, s4
	add	a1, a1, s4
	add	a0, a0, s4
	bnez	s0, .LBB0_84
# %bb.85:                               #   in Loop: Header=BB0_83 Depth=3
	addi	t2, t2, 1
	add	a5, a5, s7
	add	a3, a3, s7
	add	t3, t3, s7
	li	a0, 24
	bne	t2, a0, .LBB0_83
# %bb.86:                               #   in Loop: Header=BB0_82 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	ld	a1, 448(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_82
# %bb.87:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 80(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	t0, 96(sp)                      # 8-byte Folded Reload
	mv	t1, s11
.LBB0_88:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_89 Depth 3
                                        #         Child Loop BB0_90 Depth 4
	slli	a4, t1, 2
	add	a4, a4, a1
	li	t2, 24
	mv	t3, a6
	mv	a3, a7
	mv	a5, t0
.LBB0_89:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_88 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_90 Depth 4
	li	s0, 32
	mv	a0, t3
	mv	a1, a3
	mv	a2, a5
.LBB0_90:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_88 Depth=2
                                        #       Parent Loop BB0_89 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa4, 128(a4)
	addi	s1, a0, -2048
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s1), s9
	#NO_APP
	flw	fa4, 512(a4)
	addi	s1, a1, -2048
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s1), s9
	#NO_APP
	flw	fa4, 384(a4)
	addi	s1, a2, -2048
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
	vsse32.v	v2, (s1), s9
	#NO_APP
	flw	fa4, 128(a4)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (a0), s9
	#NO_APP
	flw	fa4, 512(a4)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (a1), s9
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
	vsse32.v	v2, (a2), s9
	#NO_APP
	addi	s0, s0, -1
	add	a2, a2, s4
	add	a1, a1, s4
	add	a0, a0, s4
	bnez	s0, .LBB0_90
# %bb.91:                               #   in Loop: Header=BB0_89 Depth=3
	addi	t2, t2, 1
	add	a5, a5, s7
	add	a3, a3, s7
	add	t3, t3, s7
	li	a0, 32
	bne	t2, a0, .LBB0_89
# %bb.92:                               #   in Loop: Header=BB0_88 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	ld	a1, 448(sp)                     # 8-byte Folded Reload
	bne	t1, a0, .LBB0_88
# %bb.93:                               #   in Loop: Header=BB0_1 Depth=1
	addi	s8, s8, 1
	addi	s11, s11, 8
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	addi	s2, s2, 32
	addi	ra, ra, 32
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	addi	s3, s3, 32
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	addi	s5, s5, 32
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	addi	s6, s6, 32
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 32
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	addi	t5, t5, 32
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
	addi	t6, t6, 32
	addi	t4, t4, 32
	sd	t4, 48(sp)                      # 8-byte Folded Spill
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
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	li	a0, 4
	bne	s8, a0, .LBB0_1
	j	.LBB0_102
.LBB0_94:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_2
.LBB0_95:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_3
.LBB0_96:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_4
.LBB0_97:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_5
.LBB0_98:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_6
.LBB0_99:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_7
.LBB0_100:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_8
.LBB0_101:                              #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_9
.LBB0_102:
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
