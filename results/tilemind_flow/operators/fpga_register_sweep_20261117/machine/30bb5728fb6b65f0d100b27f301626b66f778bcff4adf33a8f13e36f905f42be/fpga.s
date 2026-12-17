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
	li	s3, 0
	li	s1, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
	lui	a6, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(I)
	lui	a7, 2
	lui	t0, 3
	lui	t1, 4
	lui	t3, 5
	lui	s0, 6
	lui	a1, 7
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.LCPI0_0)
	lui	a5, 260096
	li	t2, 1
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	s6, a3, %pcrel_lo(.Lpcrel_hi2)
	ld	s9, %pcrel_lo(.Lpcrel_hi3)(a4)
	fmv.w.x	fa4, a5
	add	a3, a0, a6
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	add	a6, a6, a2
	sd	a6, 128(sp)                     # 8-byte Folded Spill
	add	a3, a0, a7
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	add	a7, a7, a2
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	add	a3, a0, t0
	sd	a3, 104(sp)                     # 8-byte Folded Spill
	add	t0, t0, a2
	sd	t0, 96(sp)                      # 8-byte Folded Spill
	add	a3, a0, t1
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	add	t1, t1, a2
	sd	t1, 80(sp)                      # 8-byte Folded Spill
	add	a3, a0, t3
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	add	t3, t3, a2
	sd	t3, 64(sp)                      # 8-byte Folded Spill
	add	a3, a0, s0
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	add	s0, s0, a2
	sd	s0, 48(sp)                      # 8-byte Folded Spill
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	add	a1, a1, a2
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	slli	t2, t2, 11
	sd	t2, 168(sp)                     # 8-byte Folded Spill
	sd	s6, 8(sp)                       # 8-byte Folded Spill
	sd	s9, 0(sp)                       # 8-byte Folded Spill
	fsw	fa4, 164(sp)                    # 4-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #       Child Loop BB0_15 Depth 3
                                        #         Child Loop BB0_16 Depth 4
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
                                        #       Child Loop BB0_23 Depth 3
                                        #         Child Loop BB0_24 Depth 4
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
                                        #       Child Loop BB0_35 Depth 3
                                        #         Child Loop BB0_36 Depth 4
                                        #       Child Loop BB0_39 Depth 3
                                        #         Child Loop BB0_40 Depth 4
	sd	s1, 16(sp)                      # 8-byte Folded Spill
	slli	s2, s3, 2
	add	s10, s6, s2
	lw	a0, 0(s10)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_44
.LBB0_2:                                #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 4(s10)
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 128(s10)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_45
.LBB0_3:                                #   in Loop: Header=BB0_1 Depth=1
	addi	s4, s3, 1
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 8(s10)
	slli	s4, s4, 2
	add	s0, s6, s4
	fsw	fa5, 128(s0)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_46
.LBB0_4:                                #   in Loop: Header=BB0_1 Depth=1
	addi	s5, s3, 2
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 12(s10)
	slli	s5, s5, 2
	add	a1, s6, s5
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_47
.LBB0_5:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s0, 432(sp)                     # 8-byte Folded Spill
	addi	s1, s3, 3
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 16(s10)
	slli	s1, s1, 2
	add	a1, s6, s1
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_48
.LBB0_6:                                #   in Loop: Header=BB0_1 Depth=1
	addi	s0, s3, 4
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 20(s10)
	slli	s0, s0, 2
	add	a1, s6, s0
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_49
.LBB0_7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	s7, s3, 5
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 24(s10)
	slli	s7, s7, 2
	add	a1, s6, s7
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_50
.LBB0_8:                                #   in Loop: Header=BB0_1 Depth=1
	addi	s8, s3, 6
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	lw	a0, 28(s10)
	slli	s8, s8, 2
	add	a1, s6, s8
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	fsw	fa5, 128(a1)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_51
.LBB0_9:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s3, 24(sp)                      # 8-byte Folded Spill
	addi	a0, s3, 7
	flw	fa4, 164(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	addi	s9, s6, 256
	addi	s10, s6, 384
	addi	s11, s6, 512
	slli	a2, a0, 2
	add	a0, s9, s2
	add	a1, s10, s2
	add	s3, s11, s2
	add	a3, s9, s4
	sd	a3, 416(sp)                     # 8-byte Folded Spill
	add	a3, s10, s4
	sd	a3, 408(sp)                     # 8-byte Folded Spill
	add	t5, s11, s4
	add	t6, s9, s5
	add	a3, s10, s5
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	add	s5, s5, s11
	sd	s5, 176(sp)                     # 8-byte Folded Spill
	add	ra, s9, s1
	mv	a3, s6
	add	s6, s10, s1
	add	a6, s11, s1
	add	a7, s9, s0
	add	t0, s10, s0
	add	t1, s11, s0
	add	t2, s9, s7
	add	t3, s10, s7
	add	t4, s11, s7
	add	s2, s9, s8
	add	s5, s10, s8
	add	s4, s11, s8
	add	s7, a3, a2
	fsw	fa5, 128(s7)
	li	a3, 32
	#APP
	vsetvli	zero, a3, e32, m1, ta, ma
	#NO_APP
	add	s9, s9, a2
	add	s10, s10, a2
	add	s11, s11, a2
	li	a3, 1
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	sd	a2, 384(sp)                     # 8-byte Folded Spill
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	sd	a2, 376(sp)                     # 8-byte Folded Spill
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	sd	a2, 368(sp)                     # 8-byte Folded Spill
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	sd	a2, 352(sp)                     # 8-byte Folded Spill
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	sd	a2, 344(sp)                     # 8-byte Folded Spill
	ld	a2, 96(sp)                      # 8-byte Folded Reload
	sd	a2, 336(sp)                     # 8-byte Folded Spill
	ld	a2, 104(sp)                     # 8-byte Folded Reload
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	sd	a2, 320(sp)                     # 8-byte Folded Spill
	ld	a2, 120(sp)                     # 8-byte Folded Reload
	sd	a2, 312(sp)                     # 8-byte Folded Spill
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	sd	a2, 304(sp)                     # 8-byte Folded Spill
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	sd	a2, 296(sp)                     # 8-byte Folded Spill
	ld	a4, 152(sp)                     # 8-byte Folded Reload
	ld	a5, 144(sp)                     # 8-byte Folded Reload
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	sd	s3, 424(sp)                     # 8-byte Folded Spill
	sd	t5, 400(sp)                     # 8-byte Folded Spill
	sd	t6, 192(sp)                     # 8-byte Folded Spill
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
                                        #       Child Loop BB0_15 Depth 3
                                        #         Child Loop BB0_16 Depth 4
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
                                        #       Child Loop BB0_23 Depth 3
                                        #         Child Loop BB0_24 Depth 4
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
                                        #       Child Loop BB0_31 Depth 3
                                        #         Child Loop BB0_32 Depth 4
                                        #       Child Loop BB0_35 Depth 3
                                        #         Child Loop BB0_36 Depth 4
                                        #       Child Loop BB0_39 Depth 3
                                        #         Child Loop BB0_40 Depth 4
	sd	a3, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 288(sp)                     # 8-byte Folded Spill
	li	s8, 0
	sd	a4, 280(sp)                     # 8-byte Folded Spill
	mv	a2, a4
	sd	a5, 272(sp)                     # 8-byte Folded Spill
	mv	s3, a5
	ld	s1, 256(sp)                     # 8-byte Folded Reload
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a3, 16
	mv	a4, a2
	mv	a5, s3
	ld	s0, 424(sp)                     # 8-byte Folded Reload
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(s1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	addi	a5, a5, 128
	addi	a3, a3, -1
	addi	a4, a4, 128
	bnez	a3, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	s8, s8, 1
	lui	a3, 32
	add	s3, s3, a3
	add	a2, a2, a3
	li	a3, 32
	bne	s8, a3, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	li	a2, 0
	ld	s0, 304(sp)                     # 8-byte Folded Reload
	ld	s1, 296(sp)                     # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_16 Depth 4
	li	a5, 16
	mv	a3, s0
	mv	a4, s1
	ld	s3, 432(sp)                     # 8-byte Folded Reload
	ld	s8, 416(sp)                     # 8-byte Folded Reload
	ld	t5, 408(sp)                     # 8-byte Folded Reload
	ld	t6, 400(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_15 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	addi	a5, a5, -1
	addi	a4, a4, 128
	addi	a3, a3, 128
	bnez	a5, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_15 Depth=3
	addi	a2, a2, 1
	lui	a3, 32
	add	s1, s1, a3
	add	s0, s0, a3
	li	a3, 32
	bne	a2, a3, .LBB0_15
# %bb.18:                               #   in Loop: Header=BB0_10 Depth=2
	li	s3, 0
	ld	t5, 320(sp)                     # 8-byte Folded Reload
	ld	s8, 312(sp)                     # 8-byte Folded Reload
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	ld	t6, 192(sp)                     # 8-byte Folded Reload
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	ld	a4, 176(sp)                     # 8-byte Folded Reload
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_20 Depth 4
	li	a5, 16
	mv	s0, t5
	mv	s1, s8
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	s1, s1, 128
	addi	s0, s0, 128
	bnez	a5, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=3
	addi	s3, s3, 1
	lui	a5, 32
	add	s8, s8, a5
	add	t5, t5, a5
	li	a5, 32
	bne	s3, a5, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_10 Depth=2
	li	s3, 0
	ld	a3, 336(sp)                     # 8-byte Folded Reload
	ld	a4, 328(sp)                     # 8-byte Folded Reload
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	ld	s8, 288(sp)                     # 8-byte Folded Reload
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_24 Depth 4
	li	a5, 16
	mv	s0, a3
	mv	s1, a4
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_23 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	flw	fa5, 0(s6)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	s1, s1, 128
	addi	s0, s0, 128
	bnez	a5, .LBB0_24
# %bb.25:                               #   in Loop: Header=BB0_23 Depth=3
	addi	s3, s3, 1
	lui	a5, 32
	add	a4, a4, a5
	add	a3, a3, a5
	li	a5, 32
	bne	s3, a5, .LBB0_23
# %bb.26:                               #   in Loop: Header=BB0_10 Depth=2
	li	s3, 0
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	ld	a4, 344(sp)                     # 8-byte Folded Reload
	ld	a1, 216(sp)                     # 8-byte Folded Reload
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	a5, 16
	mv	s0, a3
	mv	s1, a4
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	s1, s1, 128
	addi	s0, s0, 128
	bnez	a5, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	s3, s3, 1
	lui	a5, 32
	add	a4, a4, a5
	add	a3, a3, a5
	li	a5, 32
	bne	s3, a5, .LBB0_27
# %bb.30:                               #   in Loop: Header=BB0_10 Depth=2
	li	a2, 0
	ld	a3, 368(sp)                     # 8-byte Folded Reload
	ld	a4, 360(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_32 Depth 4
	li	a5, 16
	mv	s0, a3
	mv	s1, a4
.LBB0_32:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_31 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	s1, s1, 128
	addi	s0, s0, 128
	bnez	a5, .LBB0_32
# %bb.33:                               #   in Loop: Header=BB0_31 Depth=3
	addi	a2, a2, 1
	lui	a5, 32
	add	a4, a4, a5
	add	a3, a3, a5
	li	a5, 32
	bne	a2, a5, .LBB0_31
# %bb.34:                               #   in Loop: Header=BB0_10 Depth=2
	li	a2, 0
	ld	a3, 384(sp)                     # 8-byte Folded Reload
	ld	a4, 376(sp)                     # 8-byte Folded Reload
	ld	a0, 208(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_36 Depth 4
	li	a5, 16
	mv	s0, a3
	mv	s1, a4
.LBB0_36:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_35 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	flw	fa5, 0(s5)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	s1, s1, 128
	addi	s0, s0, 128
	bnez	a5, .LBB0_36
# %bb.37:                               #   in Loop: Header=BB0_35 Depth=3
	addi	a2, a2, 1
	lui	a5, 32
	add	a4, a4, a5
	add	a3, a3, a5
	li	a5, 32
	bne	a2, a5, .LBB0_35
# %bb.38:                               #   in Loop: Header=BB0_10 Depth=2
	li	a2, 0
	mv	a3, s8
	ld	a4, 392(sp)                     # 8-byte Folded Reload
	ld	a1, 200(sp)                     # 8-byte Folded Reload
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_40 Depth 4
	li	a5, 16
	mv	s0, a3
	mv	s1, a4
.LBB0_40:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_39 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 0(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	flw	fa5, 0(s10)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfsub.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v4
	#NO_APP
	flw	fa5, 128(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v2, v1
	#NO_APP
	flw	fa5, 0(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a5, a5, -1
	addi	s1, s1, 128
	addi	s0, s0, 128
	bnez	a5, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_39 Depth=3
	addi	a2, a2, 1
	lui	a5, 32
	add	a4, a4, a5
	add	a3, a3, a5
	li	a5, 32
	bne	a2, a5, .LBB0_39
# %bb.42:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a3, 168(sp)                     # 8-byte Folded Reload
	ld	a5, 272(sp)                     # 8-byte Folded Reload
	add	a5, a5, a3
	ld	a4, 280(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	ld	a2, 296(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 296(sp)                     # 8-byte Folded Spill
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 304(sp)                     # 8-byte Folded Spill
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 312(sp)                     # 8-byte Folded Spill
	ld	a2, 320(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 320(sp)                     # 8-byte Folded Spill
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	ld	a2, 336(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 336(sp)                     # 8-byte Folded Spill
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 344(sp)                     # 8-byte Folded Spill
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 352(sp)                     # 8-byte Folded Spill
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	ld	a2, 368(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 368(sp)                     # 8-byte Folded Spill
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 376(sp)                     # 8-byte Folded Spill
	ld	a2, 384(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 384(sp)                     # 8-byte Folded Spill
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	andi	a2, a2, 1
	add	s8, s8, a3
	li	a3, 0
	bnez	a2, .LBB0_10
# %bb.43:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	addiw	s1, s1, 1
	ld	s3, 24(sp)                      # 8-byte Folded Reload
	addi	s3, s3, 8
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	lui	a1, 8
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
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
	ld	s6, 8(sp)                       # 8-byte Folded Reload
	ld	s9, 0(sp)                       # 8-byte Folded Reload
	li	a0, 4
	bne	s1, a0, .LBB0_1
	j	.LBB0_52
.LBB0_44:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_2
.LBB0_45:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_3
.LBB0_46:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_4
.LBB0_47:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_5
.LBB0_48:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_6
.LBB0_49:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_7
.LBB0_50:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_8
.LBB0_51:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_9
.LBB0_52:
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

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	4194304
	.size	DY, 4194304

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	4194304
	.size	DXnorm, 4194304

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	128
	.size	bn_mean, 128

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	128
	.size	bn_var, 128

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

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	128
	.size	S1, 128

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	128
	.size	S2, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	640
	.size	.L_MergedGlobals, 640

	.globl	running_var
.set running_var, .L_MergedGlobals
	.size	running_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+128
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+256
	.size	bn_gamma, 128
	.globl	running_mean
.set running_mean, .L_MergedGlobals+384
	.size	running_mean, 128
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+512
	.size	bn_beta, 128
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
