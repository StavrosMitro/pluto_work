	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -256
	sd	ra, 248(sp)                     # 8-byte Folded Spill
	sd	s0, 240(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	s2, 224(sp)                     # 8-byte Folded Spill
	sd	s3, 216(sp)                     # 8-byte Folded Spill
	sd	s4, 208(sp)                     # 8-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	sd	s6, 192(sp)                     # 8-byte Folded Spill
	sd	s7, 184(sp)                     # 8-byte Folded Spill
	sd	s8, 176(sp)                     # 8-byte Folded Spill
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s10, 160(sp)                    # 8-byte Folded Spill
	sd	s11, 152(sp)                    # 8-byte Folded Spill
	sd	a7, 80(sp)                      # 8-byte Folded Spill
	sd	a6, 72(sp)                      # 8-byte Folded Spill
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	sd	a4, 56(sp)                      # 8-byte Folded Spill
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	mv	s5, a1
	mv	s4, a0
	li	s11, 0
	li	s6, 0
	ld	a0, 280(sp)
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 272(sp)
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	ld	a0, 264(sp)
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	ld	a0, 256(sp)
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	lui	a0, 1047584
	lui	s10, 32
	li	t0, 1024
	fmv.w.x	fa5, zero
	li	a6, 1025
	li	s7, 1023
	li	s8, 32
	lui	a1, 229376
	li	s9, 63
	lui	a3, 260096
	add	ra, s4, a0
	add	t2, s4, s10
	add	s2, a2, s10
	add	t6, s5, s10
	fmv.w.x	fa4, a1
	fmv.w.x	fa3, a3
	sd	t6, 136(sp)                     # 8-byte Folded Spill
	sd	s2, 128(sp)                     # 8-byte Folded Spill
	sd	t2, 120(sp)                     # 8-byte Folded Spill
	mv	s0, s4
	sd	s4, 40(sp)                      # 8-byte Folded Spill
	sd	ra, 0(sp)                       # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s6, 88(sp)                      # 8-byte Folded Reload
	addi	s6, s6, 1
	lui	a0, 1
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a2, 112(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	s5, 104(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	s11, 96(sp)                     # 8-byte Folded Reload
	add	s11, s11, a0
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	li	s7, 1023
	li	s8, 32
	li	s9, 63
	ld	ra, 0(sp)                       # 8-byte Folded Reload
	beq	s6, s8, .LBB0_30
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
                                        #     Child Loop BB0_19 Depth 2
                                        #       Child Loop BB0_20 Depth 3
                                        #     Child Loop BB0_24 Depth 2
                                        #       Child Loop BB0_26 Depth 3
                                        #       Child Loop BB0_29 Depth 3
	li	a1, 0
	slli	s3, s6, 2
	ld	a7, 24(sp)                      # 8-byte Folded Reload
	add	a7, a7, s3
	ld	t3, 16(sp)                      # 8-byte Folded Reload
	add	t3, t3, s3
	sw	zero, 0(a7)
	sw	zero, 0(t3)
	#APP
	vsetvli	s1, t0, e32, m8, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v24, fa5

	#NO_APP
	slli	a4, s1, 2
	slli	t4, s1, 3
	slli	a0, s1, 4
	sub	t5, a0, a4
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	a1, a1, 1
	add	s0, s0, s10
	beq	a1, s8, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	t1, s6, 12
	li	a3, 0
	bltu	t0, a4, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a5, a1, 17
	slli	a0, a0, 2
	add	a5, a5, s4
	add	a0, a0, t1
	add	a0, a0, a5
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a5, a0, a4
	#APP
	vle32.v	v8, (a5)

	#NO_APP
	add	a5, a0, t4
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v24, v8, v24

	#NO_APP
	add	a0, a0, t5
	#APP
	vle32.v	v8, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	#APP
	vfredosum.vs	v24, v8, v24

	#NO_APP
	add	a3, a3, a4
	add	a5, a4, a3
	mv	a0, a3
	bltu	a5, a6, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	bltu	s7, a3, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a0, a3, 2
	add	a0, a0, s0
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	add	a3, a3, s1
	add	a0, a0, a4
	bltu	a3, t0, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa2, v24

	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	ft0, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	ft2, %pcrel_lo(.Lpcrel_hi1)(a0)
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, s3
	flw	fa1, 0(a0)
	fsw	fa2, 0(t3)
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, s3
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a1)
	fmul.s	fa1, fa1, ft0
	fmul.s	fa0, fa2, ft2
	fadd.s	fa1, fa0, fa1
	fsw	fa1, 0(a0)
	#APP
	vfmv.s.f	v24, fa5

	#NO_APP
	li	a1, 31
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	a1, a1, 1
	add	s0, s0, s10
	beq	a1, s9, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a3, 0
	bltu	t0, a4, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a0, 0
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a5, a1, 17
	slli	a0, a0, 2
	add	a5, a5, ra
	add	a0, a0, t1
	add	a0, a0, a5
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a5, a0, a4
	#APP
	vle32.v	v8, (a5)

	#NO_APP
	add	a5, a0, t4
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfredosum.vs	v24, v8, v24

	#NO_APP
	add	a0, a0, t5
	#APP
	vle32.v	v8, (a0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfredosum.vs	v24, v8, v24

	#NO_APP
	add	a3, a3, a4
	add	a5, a4, a3
	mv	a0, a3
	bltu	a5, a6, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	bltu	s7, a3, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a0, a3, 2
	add	a0, a0, s0
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v24, v0, v24

	#NO_APP
	add	a3, a3, s1
	add	a0, a0, a4
	bltu	a3, t0, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s6, 88(sp)                      # 8-byte Folded Spill
	li	t1, 0
	#APP
	vfmv.f.s	fa1, v24

	#NO_APP
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, s3
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, s3
	ld	t5, 48(sp)                      # 8-byte Folded Reload
	add	t5, t5, s3
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a1)
	fsw	fa1, 0(a7)
	fmul.s	ft3, fa1, fa4
	fsw	ft3, 0(a0)
	fcvt.d.s	fa1, ft3
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa3, fa1
	fsw	fa1, 0(a3)
	li	a0, 128
	#APP
	vsetvli	s4, a0, e32, m4, ta, ma
	#NO_APP
	ld	a4, 56(sp)                      # 8-byte Folded Reload
	add	a4, a4, s3
	slli	a1, s4, 2
	mv	a7, s5
	sd	a2, 112(sp)                     # 8-byte Folded Spill
	mv	t3, a2
	ld	t4, 144(sp)                     # 8-byte Folded Reload
	li	a2, 8
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_20 Depth 3
	slli	s1, t1, 7
	addi	a0, s1, 128
	mv	a3, a7
	mv	s0, t3
	mv	a5, t4
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	flw	fa0, 0(t5)
	flw	ft1, 0(a4)
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	s1, s1, s4
	add	a5, a5, a1
	add	s0, s0, a1
	add	a3, a3, a1
	bltu	s1, a0, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=2
	addi	t1, t1, 1
	addi	t4, t4, 512
	addi	t3, t3, 512
	addi	a7, a7, 512
	bne	t1, a2, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s5, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	add	s3, s3, a0
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	ft4, 0(s3)
	flw	ft5, %pcrel_lo(.Lpcrel_hi3)(a0)
	fmul.s	ft0, ft4, ft0
	fmul.s	ft3, ft3, ft5
	fmul.s	ft2, ft3, ft2
	fadd.s	ft0, ft2, ft0
	fsw	ft0, 0(s3)
	#APP
	vsetvli	s3, t0, e32, m8, ta, ma
	#NO_APP
	slli	t1, s3, 2
	slli	t3, s3, 4
	slli	s0, s3, 3
	add	t4, t2, t1
	add	t5, t2, s0
	sub	s9, t3, t1
	add	s5, s2, t1
	add	a5, s2, s0
	add	s1, t6, t1
	add	s0, s0, t6
	add	s7, t2, s9
	add	s8, s2, s9
	add	s9, s9, t6
	li	ra, 63
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	ld	s4, 120(sp)                     # 8-byte Folded Reload
	sd	s11, 96(sp)                     # 8-byte Folded Spill
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=2
	addi	ra, ra, 1
	add	s11, s11, s10
	add	s4, s4, s10
	add	a7, a7, s10
	add	s6, s6, s10
	li	a0, 94
	beq	ra, a0, .LBB0_1
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_26 Depth 3
                                        #       Child Loop BB0_29 Depth 3
	li	a3, 0
	bltu	t0, t1, .LBB0_28
# %bb.25:                               #   in Loop: Header=BB0_24 Depth=2
	mv	s10, s11
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, t2, s10
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, t4, s10
	#APP
	vle32.v	v8, (a0)

	#NO_APP
	add	a0, t5, s10
	#APP
	vle32.v	v16, (a0)

	#NO_APP
	add	a0, s7, s10
	#APP
	vle32.v	v24, (a0)

	#NO_APP
	add	a0, s2, s10
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s5, s10
	#APP
	vse32.v	v8, (a0)

	#NO_APP
	add	a0, t6, s10
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft1

	#NO_APP
	#APP
	vfmul.vf	v8, v8, fa0
	vfadd.vf	v8, v8, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s1, s10
	#APP
	vse32.v	v8, (a0)

	#NO_APP
	add	a0, a5, s10
	#APP
	vfsub.vf	v16, v16, fa2
	vfmul.vf	v16, v16, fa1

	#NO_APP
	#APP
	vfsub.vf	v24, v24, fa2
	vfmul.vf	v24, v24, fa1

	#NO_APP
	#APP
	vse32.v	v16, (a0)

	#NO_APP
	add	a0, s8, s10
	#APP
	vse32.v	v24, (a0)

	#NO_APP
	add	a0, s0, s10
	#APP
	vfmul.vf	v16, v16, fa0
	vfadd.vf	v16, v16, ft1

	#NO_APP
	#APP
	vfmul.vf	v24, v24, fa0
	vfadd.vf	v24, v24, ft1

	#NO_APP
	#APP
	vse32.v	v16, (a0)

	#NO_APP
	add	a0, s9, s10
	#APP
	vse32.v	v24, (a0)

	#NO_APP
	add	a3, a3, t1
	add	a0, t1, a3
	add	s10, s10, t3
	bltu	a0, a6, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_24 Depth=2
	lui	s10, 32
	li	a0, 1023
	bltu	a0, a3, .LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_24 Depth=2
	slli	a1, a3, 2
	add	a4, s4, a1
	add	a2, a7, a1
	add	a1, a1, s6
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a3, a3, s3
	add	a4, a4, t1
	add	a2, a2, t1
	add	a1, a1, t1
	bltu	a3, t0, .LBB0_29
	j	.LBB0_23
.LBB0_30:
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 200(sp)                     # 8-byte Folded Reload
	ld	s6, 192(sp)                     # 8-byte Folded Reload
	ld	s7, 184(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s9, 168(sp)                     # 8-byte Folded Reload
	ld	s10, 160(sp)                    # 8-byte Folded Reload
	ld	s11, 152(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 256
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
