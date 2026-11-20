	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800100                      # float 1.00003052
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -336
	sd	ra, 328(sp)                     # 8-byte Folded Spill
	sd	s0, 320(sp)                     # 8-byte Folded Spill
	sd	s1, 312(sp)                     # 8-byte Folded Spill
	sd	s2, 304(sp)                     # 8-byte Folded Spill
	sd	s3, 296(sp)                     # 8-byte Folded Spill
	sd	s4, 288(sp)                     # 8-byte Folded Spill
	sd	s5, 280(sp)                     # 8-byte Folded Spill
	sd	s6, 272(sp)                     # 8-byte Folded Spill
	sd	s7, 264(sp)                     # 8-byte Folded Spill
	sd	s8, 256(sp)                     # 8-byte Folded Spill
	sd	s9, 248(sp)                     # 8-byte Folded Spill
	sd	s10, 240(sp)                    # 8-byte Folded Spill
	sd	s11, 232(sp)                    # 8-byte Folded Spill
	sd	a7, 104(sp)                     # 8-byte Folded Spill
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	sd	a4, 80(sp)                      # 8-byte Folded Spill
	sd	a3, 72(sp)                      # 8-byte Folded Spill
	mv	s8, a2
	mv	ra, a1
	mv	s3, a0
	sd	zero, 160(sp)                   # 8-byte Folded Spill
	li	s10, 0
	ld	a0, 360(sp)
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 352(sp)
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 344(sp)
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 336(sp)
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	lui	a0, 1047584
	lui	s5, 32
	li	s11, 1024
	fmv.w.x	fa1, zero
	li	s4, 1025
	lui	a1, 229376
	lui	a2, 260096
	fmv.w.x	fa0, a1
	add	a0, a0, s3
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, a2
	fsw	fa5, 12(sp)                     # 4-byte Folded Spill
	add	s7, s3, s5
	add	a2, s8, s5
	add	s5, s5, ra
	sd	s5, 184(sp)                     # 8-byte Folded Spill
	sd	s5, 152(sp)                     # 8-byte Folded Spill
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	sd	s7, 136(sp)                     # 8-byte Folded Spill
	sd	ra, 200(sp)                     # 8-byte Folded Spill
	sd	s8, 192(sp)                     # 8-byte Folded Spill
	mv	s2, s3
	sd	s8, 64(sp)                      # 8-byte Folded Spill
	sd	ra, 56(sp)                      # 8-byte Folded Spill
	fsw	fa1, 20(sp)                     # 4-byte Folded Spill
	fsw	fa0, 16(sp)                     # 4-byte Folded Spill
	sd	s7, 168(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s10, 128(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 1
	lui	a1, 1
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	add	s2, s2, a1
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	li	a0, 32
	beq	s10, a0, .LBB0_34
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
                                        #     Child Loop BB0_20 Depth 2
                                        #       Child Loop BB0_21 Depth 3
                                        #       Child Loop BB0_24 Depth 3
                                        #     Child Loop BB0_27 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #       Child Loop BB0_33 Depth 3
	mv	s5, a2
	li	a3, 0
	slli	a1, s10, 2
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a2, a0, a1
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a2)
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a0)
	#APP
	vsetvli	t1, s11, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v30, fa1

	#NO_APP
	slli	a7, t1, 4
	slli	s9, t1, 3
	slli	a4, t1, 2
	li	a0, 20
	mul	t0, t1, a0
	slli	s6, t1, 5
	li	a0, 36
	mul	t2, t1, a0
	li	a0, 40
	mul	t3, t1, a0
	li	a0, 44
	mul	t4, t1, a0
	slli	s1, t1, 6
	li	a0, 52
	mul	t5, t1, a0
	sub	t6, a7, a4
	sub	ra, s6, s9
	sub	a6, s6, a4
	sub	s8, s1, a7
	sub	a5, s1, s9
	sub	s1, s1, a4
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	a3, a3, 1
	lui	a0, 32
	add	s2, s2, a0
	li	a0, 32
	beq	a3, a0, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	s0, s10, 12
	li	a2, 0
	bltu	s11, a7, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a1, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a0, a3, 17
	slli	a1, a1, 2
	add	a0, a0, s3
	add	a1, a1, s0
	add	a1, a1, a0
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a0, a1, a4
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, a1, s9
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, a1, t6
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	add	a0, a1, a7
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, a1, t0
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, a1, ra
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, a1, a6
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	add	a0, a1, s6
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, a1, t2
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, a1, t3
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, a1, t4
	#APP
	vle32.v	v6, (a0)

	#NO_APP
	add	a0, a1, s8
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, a1, t5
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, a1, a5
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a1, a1, s1
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	add	a2, a2, a7
	add	a0, a7, a2
	mv	a1, a2
	bltu	a0, s4, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	li	a0, 1023
	bltu	a0, a2, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a1, a2, 2
	add	a1, a1, s2
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfredosum.vs	v30, v0, v30

	#NO_APP
	add	a2, a2, t1
	add	a1, a1, a4
	bltu	a2, s11, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s10, 128(sp)                    # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa5, v30

	#NO_APP
	ld	s2, 88(sp)                      # 8-byte Folded Reload
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	add	s2, s2, a1
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a0)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	flw	fa4, 0(a0)
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a1)
	fmul.s	ft0, fa5, fa0
	fsw	ft0, 0(s2)
	fsw	fa3, 120(sp)                    # 4-byte Folded Spill
	fmul.s	fa5, fa4, fa3
	fsw	fa2, 116(sp)                    # 4-byte Folded Spill
	fmul.s	fa4, ft0, fa2
	fadd.s	fa5, fa4, fa5
	fsw	fa5, 0(a0)
	#APP
	vfmv.s.f	v30, fa1

	#NO_APP
	li	a0, 31
	ld	s10, 208(sp)                    # 8-byte Folded Reload
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	a0, a0, 1
	lui	a1, 32
	add	s10, s10, a1
	li	a1, 63
	beq	a0, a1, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a1, 0
	bltu	s11, a7, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a2, 0
	ld	s7, 176(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a3, a0, 17
	slli	a2, a2, 2
	add	a3, a3, s7
	add	a2, a2, s0
	add	a2, a2, a3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a3, a2, a4
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	add	a3, a2, s9
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	add	a3, a2, t6
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	add	a3, a2, a7
	#APP
	vfsub.vf	v0, v0, ft0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, ft0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a3, a2, t0
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	add	a3, a2, ra
	#APP
	vfsub.vf	v4, v4, ft0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, ft0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	add	a3, a2, a6
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	add	a3, a2, s6
	#APP
	vfsub.vf	v0, v0, ft0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, ft0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a3, a2, t2
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	add	a3, a2, t3
	#APP
	vfsub.vf	v4, v4, ft0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, ft0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	add	a3, a2, t4
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	add	a3, a2, s8
	#APP
	vfsub.vf	v0, v0, ft0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, ft0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a3, a2, t5
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	add	a3, a2, a5
	#APP
	vfsub.vf	v4, v4, ft0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, ft0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	add	a2, a2, s1
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, ft0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, ft0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v30, v0, v30
	vfredosum.vs	v30, v2, v30

	#NO_APP
	#APP
	vfsub.vf	v4, v4, ft0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, ft0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	vfredosum.vs	v30, v6, v30

	#NO_APP
	add	a1, a1, a7
	add	a3, a7, a1
	mv	a2, a1
	bltu	a3, s4, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	li	a2, 1023
	ld	s7, 168(sp)                     # 8-byte Folded Reload
	bltu	a2, a1, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a2, a1, 2
	add	a2, a2, s10
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, ft0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v30, v0, v30

	#NO_APP
	add	a1, a1, t1
	add	a2, a2, a4
	bltu	a1, s11, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa5, v30

	#NO_APP
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a0)
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	fmul.s	fa5, fa5, fa0
	fsw	fa5, 0(a0)
	fsw	fa5, 112(sp)                    # 4-byte Folded Spill
	fmv.x.w	a0, fa5
	fsw	ft0, 216(sp)                    # 4-byte Folded Spill
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa2, 216(sp)                    # 4-byte Folded Reload
	li	a6, 0
	li	a7, 0
	fmv.w.x	fa5, a0
	ld	s9, 48(sp)                      # 8-byte Folded Reload
	add	s9, s9, s0
	ld	s6, 72(sp)                      # 8-byte Folded Reload
	add	s6, s6, s0
	ld	s10, 80(sp)                     # 8-byte Folded Reload
	add	s10, s10, s0
	fsqrt.s	fa5, fa5
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s9)
	li	a0, 128
	#APP
	vsetvli	a2, a0, e32, m2, ta, ma
	#NO_APP
	slli	a0, a2, 1
	slli	t0, a2, 3
	slli	a3, a2, 2
	add	t2, s3, a3
	ld	s8, 64(sp)                      # 8-byte Folded Reload
	add	t3, s8, a3
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	add	t4, ra, a3
	ld	t1, 160(sp)                     # 8-byte Folded Reload
	li	t5, 8
	j	.LBB0_20
.LBB0_19:                               #   in Loop: Header=BB0_20 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t1, t1, 512
	beq	a7, t5, .LBB0_25
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #       Child Loop BB0_24 Depth 3
	slli	s0, a7, 7
	addi	a4, s0, 128
	add	a1, a0, s0
	mv	s1, t1
	mv	a5, a6
	bltu	a4, a1, .LBB0_23
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a1, s3, s1
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t2, s1
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, s8, s1
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	flw	fa4, 0(s6)
	flw	fa3, 0(s10)
	add	a1, ra, s1
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a1, t3, s1
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vse32.v	v2, (a1)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	add	a1, t4, s1
	#APP
	vse32.v	v2, (a1)

	#NO_APP
	add	a5, a5, a0
	add	a1, a0, a5
	add	s1, s1, t0
	bgeu	a4, a1, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	mv	s0, a5
	bgeu	a5, a4, .LBB0_19
.LBB0_23:                               #   in Loop: Header=BB0_20 Depth=2
	slli	t6, s0, 2
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a1, a1, t6
	ld	a5, 192(sp)                     # 8-byte Folded Reload
	add	a5, a5, t6
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	add	s1, s1, t6
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	flw	fa4, 0(s6)
	flw	fa3, 0(s10)
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s0, s0, a2
	add	a1, a1, a3
	add	a5, a5, a3
	add	s1, s1, a3
	bltu	s0, a4, .LBB0_24
	j	.LBB0_19
.LBB0_25:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	fa5, 0(a0)
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(a1)
	flw	fa3, 120(sp)                    # 4-byte Folded Reload
	fmul.s	fa5, fa5, fa3
	flw	fa3, 112(sp)                    # 4-byte Folded Reload
	fmul.s	fa4, fa3, fa4
	flw	fa3, 116(sp)                    # 4-byte Folded Reload
	fmul.s	fa4, fa4, fa3
	fadd.s	fa5, fa4, fa5
	fsw	fa5, 0(a0)
	#APP
	vsetvli	a6, s11, e32, m2, ta, ma
	#NO_APP
	slli	a4, a6, 4
	slli	a5, a6, 2
	slli	t1, a6, 6
	add	a7, s7, a5
	mv	a2, s5
	add	t5, s5, a5
	ld	t6, 184(sp)                     # 8-byte Folded Reload
	add	t6, t6, a5
	li	t0, 63
	ld	s0, 152(sp)                     # 8-byte Folded Reload
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	ld	t3, 136(sp)                     # 8-byte Folded Reload
	ld	t4, 160(sp)                     # 8-byte Folded Reload
	flw	fa1, 20(sp)                     # 4-byte Folded Reload
	flw	fa0, 16(sp)                     # 4-byte Folded Reload
	j	.LBB0_27
.LBB0_26:                               #   in Loop: Header=BB0_27 Depth=2
	addi	t0, t0, 1
	lui	a0, 32
	add	t4, t4, a0
	add	t3, t3, a0
	add	t2, t2, a0
	add	s0, s0, a0
	li	a0, 94
	beq	t0, a0, .LBB0_1
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #       Child Loop BB0_33 Depth 3
	bltu	s11, a4, .LBB0_31
# %bb.28:                               #   in Loop: Header=BB0_27 Depth=2
	sd	s0, 216(sp)                     # 8-byte Folded Spill
	li	a3, 0
	sd	t4, 224(sp)                     # 8-byte Folded Spill
	mv	s1, t4
	ld	t4, 184(sp)                     # 8-byte Folded Reload
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, s7, s1
	add	a1, a7, s1
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, a1, a5
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a0, a5
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	flw	fa5, 0(s2)
	flw	fa4, 0(s9)
	add	a0, a2, s1
	add	a2, t5, s1
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	flw	fa3, 0(s6)
	flw	fa2, 0(s10)
	add	a0, t4, s1
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, t6, s1
	add	a2, a2, a5
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a1, a1, a5
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa4

	#NO_APP
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, a5
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa3
	vfadd.vf	v4, v4, fa2

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa3
	vfadd.vf	v6, v6, fa2

	#NO_APP
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a2, a2, a5
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a1, a1, a5
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a5
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a2, a2, a5
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a1, a1, a5
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa4

	#NO_APP
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, a5
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa3
	vfadd.vf	v4, v4, fa2

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa3
	vfadd.vf	v6, v6, fa2

	#NO_APP
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a2, a2, a5
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a1, a1, a5
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a5
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a2, a2, a5
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a1, a1, a5
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa4

	#NO_APP
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, a5
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa3
	vfadd.vf	v4, v4, fa2

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa3
	vfadd.vf	v6, v6, fa2

	#NO_APP
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a2, a2, a5
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	a0, a0, a5
	add	a1, a1, a5
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	add	a1, a2, a5
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a0, a5
	#APP
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a2, a5
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, a1, a5
	#APP
	vfsub.vf	v4, v4, fa5
	vfmul.vf	v4, v4, fa4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa5
	vfmul.vf	v6, v6, fa4

	#NO_APP
	#APP
	vse32.v	v4, (a1)

	#NO_APP
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	mv	a2, s5
	#APP
	vfmul.vf	v4, v4, fa3
	vfadd.vf	v4, v4, fa2

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa3
	vfadd.vf	v6, v6, fa2

	#NO_APP
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	a3, a3, a4
	add	a0, a4, a3
	add	s1, s1, t1
	bltu	a0, s4, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_27 Depth=2
	li	a0, 1023
	ld	t4, 224(sp)                     # 8-byte Folded Reload
	ld	s0, 216(sp)                     # 8-byte Folded Reload
	bltu	a0, a3, .LBB0_26
	j	.LBB0_32
.LBB0_31:                               #   in Loop: Header=BB0_27 Depth=2
	li	a3, 0
.LBB0_32:                               #   in Loop: Header=BB0_27 Depth=2
	slli	s1, a3, 2
	add	a0, t3, s1
	add	a1, t2, s1
	add	s1, s1, s0
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	flw	fa5, 0(s2)
	flw	fa4, 0(s9)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	flw	fa5, 0(s6)
	flw	fa4, 0(s10)
	#APP
	vfmul.vf	v0, v0, fa5
	vfadd.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	a3, a3, a6
	add	a0, a0, a5
	add	a1, a1, a5
	add	s1, s1, a5
	bltu	a3, s11, .LBB0_33
	j	.LBB0_26
.LBB0_34:
	ld	ra, 328(sp)                     # 8-byte Folded Reload
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	ld	s2, 304(sp)                     # 8-byte Folded Reload
	ld	s3, 296(sp)                     # 8-byte Folded Reload
	ld	s4, 288(sp)                     # 8-byte Folded Reload
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	ld	s6, 272(sp)                     # 8-byte Folded Reload
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	ld	s8, 256(sp)                     # 8-byte Folded Reload
	ld	s9, 248(sp)                     # 8-byte Folded Reload
	ld	s10, 240(sp)                    # 8-byte Folded Reload
	ld	s11, 232(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 336
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
