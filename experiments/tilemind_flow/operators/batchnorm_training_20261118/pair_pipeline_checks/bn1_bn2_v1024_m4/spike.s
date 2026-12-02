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
	addi	sp, sp, -240
	sd	ra, 232(sp)                     # 8-byte Folded Spill
	sd	s0, 224(sp)                     # 8-byte Folded Spill
	sd	s1, 216(sp)                     # 8-byte Folded Spill
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	sd	s3, 200(sp)                     # 8-byte Folded Spill
	sd	s4, 192(sp)                     # 8-byte Folded Spill
	sd	s5, 184(sp)                     # 8-byte Folded Spill
	sd	s6, 176(sp)                     # 8-byte Folded Spill
	sd	s7, 168(sp)                     # 8-byte Folded Spill
	sd	s8, 160(sp)                     # 8-byte Folded Spill
	sd	s9, 152(sp)                     # 8-byte Folded Spill
	sd	s10, 144(sp)                    # 8-byte Folded Spill
	sd	s11, 136(sp)                    # 8-byte Folded Spill
	sd	a7, 72(sp)                      # 8-byte Folded Spill
	sd	a6, 64(sp)                      # 8-byte Folded Spill
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	sd	a4, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	mv	s11, a2
	mv	s10, a1
	mv	s5, a0
	sd	zero, 112(sp)                   # 8-byte Folded Spill
	li	t1, 0
	ld	a0, 264(sp)
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 256(sp)
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	ld	a0, 248(sp)
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	ld	a0, 240(sp)
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	lui	s7, 1047584
	lui	ra, 32
	li	t2, 1024
	fmv.w.x	fa5, zero
	li	s6, 1025
	li	s3, 1023
	li	s4, 32
	lui	a0, 229376
	lui	a1, 260096
	add	s7, s7, s5
	add	a7, s5, ra
	add	s9, a2, ra
	sd	s10, 120(sp)                    # 8-byte Folded Spill
	add	s10, s10, ra
	fmv.w.x	fa4, a0
	fmv.w.x	fa3, a1
	sd	s10, 104(sp)                    # 8-byte Folded Spill
	sd	s9, 96(sp)                      # 8-byte Folded Spill
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	mv	s0, s5
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	addi	t1, t1, 1
	lui	a1, 1
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	add	s0, s0, a1
	ld	s11, 80(sp)                     # 8-byte Folded Reload
	add	s11, s11, a1
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	beq	t1, s4, .LBB0_30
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
	li	a2, 0
	slli	t6, t1, 2
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	add	a0, a0, t6
	ld	s8, 16(sp)                      # 8-byte Folded Reload
	add	s8, s8, t6
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	sw	zero, 0(a0)
	sw	zero, 0(s8)
	#APP
	vsetvli	t4, t2, e32, m4, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	a5, t4, 3
	slli	t5, t4, 4
	slli	a3, t4, 2
	li	a0, 20
	mul	a6, t4, a0
	slli	a0, t4, 5
	sub	t3, t5, a3
	sub	t0, a0, a5
	sub	s2, a0, a3
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	a2, a2, 1
	add	s0, s0, ra
	beq	a2, s4, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	a1, t1, 12
	li	a4, 0
	bltu	t2, a5, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s1, a2, 17
	slli	a0, a0, 2
	add	s1, s1, s5
	add	a0, a0, a1
	add	a0, a0, s1
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	s1, a0, a3
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, a0, a5
	#APP
	vle32.v	v8, (s1)

	#NO_APP
	add	s1, a0, t3
	#APP
	vle32.v	v12, (s1)

	#NO_APP
	add	s1, a0, t5
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v4, v31

	#NO_APP
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	s1, a0, a6
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, a0, t0
	#APP
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v12, v31

	#NO_APP
	#APP
	vle32.v	v8, (s1)

	#NO_APP
	add	a0, a0, s2
	#APP
	vle32.v	v12, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v4, v31

	#NO_APP
	#APP
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v12, v31

	#NO_APP
	add	a4, a4, a5
	add	s1, a5, a4
	mv	a0, a4
	bltu	s1, s6, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	bltu	s3, a4, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a0, a4, 2
	add	a0, a0, s0
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, t4
	add	a0, a0, a3
	bltu	a4, t2, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa2, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.LCPI0_0)
	flw	ft1, %pcrel_lo(.Lpcrel_hi0)(a0)
.Lpcrel_hi1:
	auipc	a0, %pcrel_hi(.LCPI0_1)
	flw	ft2, %pcrel_lo(.Lpcrel_hi1)(a0)
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, t6
	flw	fa1, 0(a0)
	fsw	fa2, 0(s8)
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	add	a2, a2, t6
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a2)
	fmul.s	fa1, fa1, ft1
	fmul.s	fa0, fa2, ft2
	fadd.s	fa1, fa0, fa1
	fsw	fa1, 0(a0)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	a2, 31
	ld	s1, 128(sp)                     # 8-byte Folded Reload
	li	s8, 63
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	a2, a2, 1
	add	s1, s1, ra
	beq	a2, s8, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a4, 0
	bltu	t2, a5, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a0, 0
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s0, a2, 17
	slli	a0, a0, 2
	add	s0, s0, s7
	add	a0, a0, a1
	add	a0, a0, s0
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	s0, a0, a3
	#APP
	vle32.v	v4, (s0)

	#NO_APP
	add	s0, a0, a5
	#APP
	vle32.v	v8, (s0)

	#NO_APP
	add	s0, a0, t3
	#APP
	vle32.v	v12, (s0)

	#NO_APP
	add	s0, a0, t5
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v4, v31

	#NO_APP
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	add	s0, a0, a6
	#APP
	vle32.v	v4, (s0)

	#NO_APP
	add	s0, a0, t0
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vv	v12, v12, v12

	#NO_APP
	#APP
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v12, v31

	#NO_APP
	#APP
	vle32.v	v8, (s0)

	#NO_APP
	add	a0, a0, s2
	#APP
	vle32.v	v12, (a0)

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
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v4, v31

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
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v12, v31

	#NO_APP
	add	a4, a4, a5
	add	s0, a5, a4
	mv	a0, a4
	bltu	s0, s6, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	bltu	s3, a4, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a0, a4, 2
	add	a0, a0, s1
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
	add	a4, a4, t4
	add	a0, a0, a3
	bltu	a4, t2, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	li	a6, 0
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	add	a0, a0, t6
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	add	a2, a2, t6
	ld	t5, 40(sp)                      # 8-byte Folded Reload
	add	t5, t5, t6
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a1)
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	fsw	fa1, 0(a1)
	fmul.s	ft3, fa1, fa4
	fsw	ft3, 0(a0)
	fcvt.d.s	fa1, ft3
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa3, fa1
	fsw	fa1, 0(a2)
	li	a0, 128
	#APP
	vsetvli	a2, a0, e32, m4, ta, ma
	#NO_APP
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, t6
	slli	a1, a2, 2
	ld	t0, 120(sp)                     # 8-byte Folded Reload
	mv	t3, s11
	ld	t4, 128(sp)                     # 8-byte Folded Reload
	li	s2, 8
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_20 Depth 3
	slli	a3, a6, 7
	addi	s1, a3, 128
	mv	a5, t0
	mv	a0, t3
	mv	s0, t4
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_19 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	flw	fa0, 0(t5)
	flw	ft0, 0(a4)
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a3, a3, a2
	add	s0, s0, a1
	add	a0, a0, a1
	add	a5, a5, a1
	bltu	a3, s1, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=2
	addi	a6, a6, 1
	addi	t4, t4, 512
	addi	t3, t3, 512
	addi	t0, t0, 512
	bne	a6, s2, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_2 Depth=1
	sd	s11, 80(sp)                     # 8-byte Folded Spill
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	add	t6, t6, a0
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	ft4, 0(t6)
	flw	ft5, %pcrel_lo(.Lpcrel_hi3)(a0)
	fmul.s	ft1, ft4, ft1
	fmul.s	ft3, ft3, ft5
	fmul.s	ft2, ft3, ft2
	fadd.s	ft1, ft2, ft1
	fsw	ft1, 0(t6)
	#APP
	vsetvli	s2, t2, e32, m4, ta, ma
	#NO_APP
	slli	a4, s2, 3
	slli	a2, s2, 2
	slli	s11, s2, 5
	add	s8, a7, a2
	add	s1, s9, a2
	add	s0, s10, a2
	li	a6, 63
	ld	t0, 104(sp)                     # 8-byte Folded Reload
	ld	t3, 96(sp)                      # 8-byte Folded Reload
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	ld	t6, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=2
	addi	a6, a6, 1
	add	t6, t6, ra
	add	t4, t4, ra
	add	t3, t3, ra
	add	t0, t0, ra
	li	a0, 94
	beq	a6, a0, .LBB0_1
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_26 Depth 3
                                        #       Child Loop BB0_29 Depth 3
	li	a3, 0
	bltu	t2, a4, .LBB0_28
# %bb.25:                               #   in Loop: Header=BB0_24 Depth=2
	mv	t5, t6
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, a7, t5
	add	a1, s8, t5
	add	a5, s9, t5
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, s1, t5
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	add	a1, a1, a2
	#APP
	vle32.v	v8, (a1)

	#NO_APP
	add	a1, a1, a2
	#APP
	vle32.v	v12, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s10, t5
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa0
	vfadd.vf	v4, v4, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s0, t5
	add	a0, a0, a2
	#APP
	vse32.v	v4, (a5)

	#NO_APP
	add	a5, a5, a2
	add	a1, a1, a2
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a1, a2
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa1

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa1

	#NO_APP
	#APP
	vse32.v	v8, (a0)

	#NO_APP
	add	a0, a0, a2
	#APP
	vse32.v	v12, (a0)

	#NO_APP
	#APP
	vfmul.vf	v8, v8, fa0
	vfadd.vf	v8, v8, ft0

	#NO_APP
	#APP
	vfmul.vf	v12, v12, fa0
	vfadd.vf	v12, v12, ft0

	#NO_APP
	#APP
	vse32.v	v8, (a5)

	#NO_APP
	add	a5, a5, a2
	add	a0, a0, a2
	#APP
	vse32.v	v12, (a5)

	#NO_APP
	add	a5, a5, a2
	add	a1, a1, a2
	#APP
	vle32.v	v8, (a1)

	#NO_APP
	add	a1, a1, a2
	#APP
	vle32.v	v12, (a1)

	#NO_APP
	add	a1, a0, a2
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a5, a2
	#APP
	vse32.v	v4, (a1)

	#NO_APP
	add	a1, a1, a2
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa0
	vfadd.vf	v4, v4, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a0, a2
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, a1, a2
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa1

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa1

	#NO_APP
	#APP
	vse32.v	v8, (a1)

	#NO_APP
	#APP
	vse32.v	v12, (a0)

	#NO_APP
	#APP
	vfmul.vf	v8, v8, fa0
	vfadd.vf	v8, v8, ft0

	#NO_APP
	#APP
	vfmul.vf	v12, v12, fa0
	vfadd.vf	v12, v12, ft0

	#NO_APP
	#APP
	vse32.v	v8, (a5)

	#NO_APP
	add	a5, a5, a2
	#APP
	vse32.v	v12, (a5)

	#NO_APP
	add	a3, a3, a4
	add	a0, a4, a3
	add	t5, t5, s11
	bltu	a0, s6, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_24 Depth=2
	bltu	s3, a3, .LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_24 Depth=2
	slli	a0, a3, 2
	add	a5, t4, a0
	add	a1, t3, a0
	add	a0, a0, t0
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a3, a3, s2
	add	a5, a5, a2
	add	a1, a1, a2
	add	a0, a0, a2
	bltu	a3, t2, .LBB0_29
	j	.LBB0_23
.LBB0_30:
	ld	ra, 232(sp)                     # 8-byte Folded Reload
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	ld	s4, 192(sp)                     # 8-byte Folded Reload
	ld	s5, 184(sp)                     # 8-byte Folded Reload
	ld	s6, 176(sp)                     # 8-byte Folded Reload
	ld	s7, 168(sp)                     # 8-byte Folded Reload
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	ld	s9, 152(sp)                     # 8-byte Folded Reload
	ld	s10, 144(sp)                    # 8-byte Folded Reload
	ld	s11, 136(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 240
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
