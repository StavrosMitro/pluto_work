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
	sd	a7, 72(sp)                      # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	mv	s4, a0
	li	a5, 0
	li	s5, 0
	ld	a0, 280(sp)
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	ld	a0, 272(sp)
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	ld	a0, 264(sp)
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	ld	a0, 256(sp)
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	lui	a0, 1047584
	lui	s11, 32
	li	t2, 1024
	fmv.w.x	fa5, zero
	li	s6, 1025
	li	s10, 1023
	lui	a4, 229376
	lui	a3, 260096
	add	a0, a0, s4
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	add	s8, s4, s11
	add	s9, a2, s11
	add	s7, a1, s11
	fmv.w.x	fa4, a4
	fmv.w.x	fa3, a3
	sd	s7, 128(sp)                     # 8-byte Folded Spill
	sd	s9, 120(sp)                     # 8-byte Folded Spill
	sd	s8, 112(sp)                     # 8-byte Folded Spill
	mv	s3, s4
	sd	s4, 32(sp)                      # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	addi	s5, s5, 1
	lui	a0, 1
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	add	s3, s3, a0
	ld	a2, 96(sp)                      # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a5, 104(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a3, 112(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	ld	a3, 128(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	sd	a3, 128(sp)                     # 8-byte Folded Spill
	ld	s4, 32(sp)                      # 8-byte Folded Reload
	li	s10, 1023
	li	a0, 32
	beq	s5, a0, .LBB0_30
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
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	li	a5, 0
	slli	a7, s5, 2
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	add	a0, a0, a7
	ld	t6, 8(sp)                       # 8-byte Folded Reload
	add	t6, t6, a7
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	sw	zero, 0(a0)
	sw	zero, 0(t6)
	#APP
	vsetvli	s0, t2, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t5, s0, 3
	slli	t4, s0, 4
	slli	a3, s0, 2
	li	a0, 20
	mul	a6, s0, a0
	sub	t3, t5, s0
	sub	t0, t4, a3
	slli	a0, s0, 5
	sub	s2, a0, t5
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	a5, a5, 1
	add	s3, s3, s11
	li	a0, 32
	beq	a5, a0, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	t1, s5, 12
	li	a4, 0
	bltu	t2, t3, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s1, a5, 17
	slli	a0, a0, 2
	add	s1, s1, s4
	add	a0, a0, t1
	add	a0, a0, s1
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	s1, a0, a3
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, a0, t5
	#APP
	vle32.v	v8, (s1)

	#NO_APP
	add	s1, a0, t0
	#APP
	vle32.v	v12, (s1)

	#NO_APP
	add	s1, a0, t4
	#APP
	vle32.v	v16, (s1)

	#NO_APP
	add	s1, a0, a6
	#APP
	vle32.v	v20, (s1)

	#NO_APP
	add	a0, a0, s2
	#APP
	vle32.v	v24, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v16, v31
	vfredosum.vs	v31, v20, v31
	vfredosum.vs	v31, v24, v31

	#NO_APP
	add	a4, a4, t3
	add	s1, t3, a4
	mv	a0, a4
	bltu	s1, s6, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	bltu	s10, a4, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a0, a4, 2
	add	a0, a0, s3
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, s0
	add	a0, a0, a3
	bltu	a4, t2, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa2, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a0)
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a7
	flw	fa1, 0(a0)
	fsw	fa2, 0(t6)
	ld	a4, 56(sp)                      # 8-byte Folded Reload
	add	a4, a4, a7
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a4)
	fmul.s	fa1, fa1, fa0
	fmul.s	ft1, fa2, ft0
	fadd.s	fa1, ft1, fa1
	fsw	fa1, 0(a0)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	s1, 31
	ld	t6, 136(sp)                     # 8-byte Folded Reload
	li	s3, 63
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	s1, s1, 1
	add	t6, t6, s11
	beq	s1, s3, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a4, 0
	bltu	t2, t3, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a0, 0
	ld	ra, 144(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a5, s1, 17
	slli	a0, a0, 2
	add	a5, a5, ra
	add	a0, a0, t1
	add	a0, a0, a5
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a5, a0, a3
	#APP
	vle32.v	v4, (a5)

	#NO_APP
	add	a5, a0, t5
	#APP
	vle32.v	v8, (a5)

	#NO_APP
	add	a5, a0, t0
	#APP
	vle32.v	v12, (a5)

	#NO_APP
	add	a5, a0, t4
	#APP
	vle32.v	v16, (a5)

	#NO_APP
	add	a5, a0, a6
	#APP
	vle32.v	v20, (a5)

	#NO_APP
	add	a0, a0, s2
	#APP
	vle32.v	v24, (a0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vv	v12, v12, v12

	#NO_APP
	#APP
	vfsub.vf	v16, v16, fa2
	vfmul.vv	v16, v16, v16

	#NO_APP
	#APP
	vfsub.vf	v20, v20, fa2
	vfmul.vv	v20, v20, v20

	#NO_APP
	#APP
	vfsub.vf	v24, v24, fa2
	vfmul.vv	v24, v24, v24

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v16, v31
	vfredosum.vs	v31, v20, v31
	vfredosum.vs	v31, v24, v31

	#NO_APP
	add	a4, a4, t3
	add	a5, t3, a4
	mv	a0, a4
	bltu	a5, s6, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	bltu	s10, a4, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a0, a4, 2
	add	a0, a0, t6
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
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, s0
	add	a0, a0, a3
	bltu	a4, t2, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s5, 80(sp)                      # 8-byte Folded Spill
	li	a6, 0
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, a7
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(.LCPI0_2)
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a3, a3, a7
	ld	t4, 40(sp)                      # 8-byte Folded Reload
	add	t4, t4, a7
	fld	ft1, %pcrel_lo(.Lpcrel_hi2)(a4)
	ld	a4, 96(sp)                      # 8-byte Folded Reload
	fsw	fa1, 0(a4)
	fmul.s	ft3, fa1, fa4
	fsw	ft3, 0(a0)
	fcvt.d.s	fa1, ft3
	fadd.d	fa1, fa1, ft1
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa3, fa1
	fsw	fa1, 0(a3)
	li	a0, 128
	#APP
	vsetvli	t5, a0, e32, m4, ta, ma
	#NO_APP
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	t6, a4, a7
	slli	a4, t5, 2
	mv	t0, a1
	mv	t1, a2
	ld	t3, 136(sp)                     # 8-byte Folded Reload
	li	s2, 8
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_20 Depth 3
	slli	a3, a6, 7
	addi	a0, a3, 128
	mv	a5, t0
	mv	s1, t1
	mv	s0, t3
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	flw	ft1, 0(t4)
	flw	ft2, 0(t6)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v4, v0, ft1
	vfadd.vf	v4, v4, ft2

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	#APP
	vse32.v	v4, (a5)

	#NO_APP
	add	a3, a3, t5
	add	s0, s0, a4
	add	s1, s1, a4
	add	a5, a5, a4
	bltu	a3, a0, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=2
	addi	a6, a6, 1
	addi	t3, t3, 512
	addi	t1, t1, 512
	addi	t0, t0, 512
	bne	a6, s2, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_2 Depth=1
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	add	a7, a7, a0
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	ft4, 0(a7)
	flw	ft5, %pcrel_lo(.Lpcrel_hi3)(a0)
	fmul.s	fa0, ft4, fa0
	fmul.s	ft3, ft3, ft5
	fmul.s	ft0, ft3, ft0
	fadd.s	fa0, ft0, fa0
	fsw	fa0, 0(a7)
	#APP
	vsetvli	s4, t2, e32, m4, ta, ma
	#NO_APP
	slli	a6, s4, 2
	slli	s2, s4, 4
	slli	s3, s4, 3
	add	t0, s8, a6
	add	t1, s8, s3
	sub	s0, s2, a6
	add	t3, s9, a6
	add	t4, s9, s3
	add	s10, s7, a6
	add	s3, s3, s7
	add	a5, s8, s0
	add	s1, s9, s0
	add	s0, s0, s7
	li	t5, 63
	ld	t6, 128(sp)                     # 8-byte Folded Reload
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	ld	s5, 112(sp)                     # 8-byte Folded Reload
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=2
	addi	t5, t5, 1
	add	ra, ra, s11
	add	s5, s5, s11
	add	a7, a7, s11
	add	t6, t6, s11
	li	a0, 94
	beq	t5, a0, .LBB0_1
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_26 Depth 3
                                        #       Child Loop BB0_29 Depth 3
	li	a2, 0
	bltu	t2, a6, .LBB0_28
# %bb.25:                               #   in Loop: Header=BB0_24 Depth=2
	mv	s11, ra
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, s8, s11
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, t0, s11
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, t1, s11
	#APP
	vle32.v	v8, (a0)

	#NO_APP
	add	a0, a5, s11
	#APP
	vle32.v	v12, (a0)

	#NO_APP
	add	a0, s9, s11
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v16, v0, ft1
	vfadd.vf	v16, v16, ft2

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1
	vfmul.vf	v20, v4, ft1
	vfadd.vf	v20, v20, ft2

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa1
	vfmul.vf	v24, v8, ft1
	vfadd.vf	v24, v24, ft2

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa1
	vfmul.vf	v28, v12, ft1
	vfadd.vf	v28, v28, ft2

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s7, s11
	#APP
	vse32.v	v16, (a0)

	#NO_APP
	add	a0, t3, s11
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, s10, s11
	#APP
	vse32.v	v20, (a0)

	#NO_APP
	add	a0, t4, s11
	#APP
	vse32.v	v8, (a0)

	#NO_APP
	add	a0, s3, s11
	#APP
	vse32.v	v24, (a0)

	#NO_APP
	add	a0, s1, s11
	#APP
	vse32.v	v12, (a0)

	#NO_APP
	add	a0, s0, s11
	#APP
	vse32.v	v28, (a0)

	#NO_APP
	add	a2, a2, a6
	add	a0, a6, a2
	add	s11, s11, s2
	bltu	a0, s6, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_24 Depth=2
	lui	s11, 32
	li	a0, 1023
	bltu	a0, a2, .LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_24 Depth=2
	slli	a1, a2, 2
	add	a3, s5, a1
	add	a4, a7, a1
	add	a1, a1, t6
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v4, v0, ft1
	vfadd.vf	v4, v4, ft2

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	#APP
	vse32.v	v4, (a1)

	#NO_APP
	add	a2, a2, s4
	add	a3, a3, a6
	add	a4, a4, a6
	add	a1, a1, a6
	bltu	a2, t2, .LBB0_29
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
