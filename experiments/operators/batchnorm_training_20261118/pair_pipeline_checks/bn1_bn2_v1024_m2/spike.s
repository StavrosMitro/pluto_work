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
	addi	sp, sp, -304
	sd	ra, 296(sp)                     # 8-byte Folded Spill
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	sd	s2, 272(sp)                     # 8-byte Folded Spill
	sd	s3, 264(sp)                     # 8-byte Folded Spill
	sd	s4, 256(sp)                     # 8-byte Folded Spill
	sd	s5, 248(sp)                     # 8-byte Folded Spill
	sd	s6, 240(sp)                     # 8-byte Folded Spill
	sd	s7, 232(sp)                     # 8-byte Folded Spill
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	sd	s9, 216(sp)                     # 8-byte Folded Spill
	sd	s10, 208(sp)                    # 8-byte Folded Spill
	sd	s11, 200(sp)                    # 8-byte Folded Spill
	sd	a7, 80(sp)                      # 8-byte Folded Spill
	sd	a6, 72(sp)                      # 8-byte Folded Spill
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	sd	a4, 56(sp)                      # 8-byte Folded Spill
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	li	s1, 0
	li	t3, 0
	ld	a3, 328(sp)
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	ld	a3, 320(sp)
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	ld	a3, 312(sp)
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	ld	a3, 304(sp)
	sd	a3, 0(sp)                       # 8-byte Folded Spill
	lui	a5, 1047584
	lui	s3, 32
	li	t0, 1024
	fmv.w.x	fa5, zero
	li	t2, 1025
	lui	a4, 229376
	lui	a3, 260096
	fmv.w.x	fa4, a4
	add	a5, a5, a0
	sd	a5, 144(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa3, a3
	add	a3, a0, s3
	add	a4, a2, s3
	add	s3, s3, a1
	sd	s3, 128(sp)                     # 8-byte Folded Spill
	sd	a4, 152(sp)                     # 8-byte Folded Spill
	sd	a4, 120(sp)                     # 8-byte Folded Spill
	sd	a3, 160(sp)                     # 8-byte Folded Spill
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	mv	t1, a0
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	t3, 104(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1
	lui	a3, 1
	ld	t1, 184(sp)                     # 8-byte Folded Reload
	add	t1, t1, a3
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	add	s1, s1, a3
	ld	a4, 168(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 168(sp)                     # 8-byte Folded Spill
	ld	a4, 176(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	ld	a4, 120(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 120(sp)                     # 8-byte Folded Spill
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 128(sp)                     # 8-byte Folded Spill
	li	a3, 32
	beq	t3, a3, .LBB0_33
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
                                        #       Child Loop BB0_32 Depth 3
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	li	s0, 0
	slli	a2, t3, 2
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	add	a3, a1, a2
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	add	a1, a1, a2
	sd	a3, 96(sp)                      # 8-byte Folded Spill
	sw	zero, 0(a3)
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	sw	zero, 0(a1)
	#APP
	vsetvli	s4, t0, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t5, s4, 4
	slli	s11, s4, 3
	slli	a7, s4, 2
	li	a1, 20
	mul	t6, s4, a1
	slli	s2, s4, 5
	li	a1, 36
	mul	s5, s4, a1
	li	a1, 40
	mul	s6, s4, a1
	li	a1, 44
	mul	s7, s4, a1
	slli	a3, s4, 6
	li	a1, 52
	mul	s8, s4, a1
	sub	s10, t5, a7
	sub	s9, s2, s11
	sub	ra, s2, a7
	sub	a1, a3, t5
	sub	a5, a3, s11
	sub	a6, a3, a7
	sd	t1, 184(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	s0, s0, 1
	lui	a2, 32
	add	t1, t1, a2
	li	a2, 32
	beq	s0, a2, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	t4, t3, 12
	li	a4, 0
	bltu	t0, t5, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a3, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s1, s0, 17
	slli	a3, a3, 2
	add	s1, s1, a0
	add	a3, a3, t4
	add	a3, a3, s1
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a2, a3, a7
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a3, s11
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a3, s10
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a3, t5
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a3, t6
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a3, s9
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a3, ra
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a3, s2
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a3, s5
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a3, s6
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a3, s7
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a3, a1
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a3, s8
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a3, a5
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a3, a3, a6
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a4, a4, t5
	add	a2, t5, a4
	mv	a3, a4
	bltu	a2, t2, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	li	a2, 1023
	bltu	a2, a4, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a3, a4, 2
	add	a3, a3, t1
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, s4
	add	a3, a3, a7
	bltu	a4, t0, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	sd	t3, 104(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa0, v31

	#NO_APP
	ld	t1, 64(sp)                      # 8-byte Folded Reload
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	add	t1, t1, a2
.Lpcrel_hi0:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	flw	fa2, %pcrel_lo(.Lpcrel_hi0)(a3)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	flw	fa1, %pcrel_lo(.Lpcrel_hi1)(a3)
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	add	a3, a3, a2
	flw	ft0, 0(a3)
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	fsw	fa0, 0(a2)
	fmul.s	fa0, fa0, fa4
	fsw	fa0, 0(t1)
	fmul.s	ft0, ft0, fa2
	fmul.s	ft1, fa0, fa1
	fadd.s	ft0, ft1, ft0
	fsw	ft0, 0(a3)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	s1, 31
	ld	t3, 184(sp)                     # 8-byte Folded Reload
	li	s0, 63
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	s1, s1, 1
	lui	a2, 32
	add	t3, t3, a2
	beq	s1, s0, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a3, 0
	bltu	t0, t5, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a4, 0
	ld	s0, 144(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a2, s1, 17
	slli	a4, a4, 2
	add	a2, a2, s0
	add	a4, a4, t4
	add	a4, a4, a2
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a2, a4, a7
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a4, s11
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a4, s10
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a4, t5
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a4, t6
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a4, s9
	#APP
	vfsub.vf	v4, v4, fa0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a4, ra
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a4, s2
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a4, s5
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a4, s6
	#APP
	vfsub.vf	v4, v4, fa0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a4, s7
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a4, a1
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a4, s8
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a4, a5
	#APP
	vfsub.vf	v4, v4, fa0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a4, a4, a6
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa0
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa0
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa0
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31

	#NO_APP
	add	a3, a3, t5
	add	a2, t5, a3
	mv	a4, a3
	bltu	a2, t2, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	li	a2, 1023
	li	s0, 63
	bltu	a2, a3, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a4, a3, 2
	add	a4, a4, t3
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s4
	add	a4, a4, a7
	bltu	a3, t0, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	li	a6, 0
	li	a7, 0
	#APP
	vfmv.f.s	ft0, v31

	#NO_APP
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	ld	t5, 24(sp)                      # 8-byte Folded Reload
	add	t5, t5, a3
	ld	s9, 48(sp)                      # 8-byte Folded Reload
	add	s9, s9, a3
	ld	s11, 56(sp)                     # 8-byte Folded Reload
	add	s11, s11, a3
	fld	ft1, %pcrel_lo(.Lpcrel_hi2)(a2)
	ld	a2, 96(sp)                      # 8-byte Folded Reload
	fsw	ft0, 0(a2)
	fmul.s	ft0, ft0, fa4
	fsw	ft0, 0(a1)
	fcvt.d.s	ft2, ft0
	fadd.d	ft1, ft2, ft1
	fcvt.s.d	ft1, ft1
	fsqrt.s	ft1, ft1
	fdiv.s	ft1, fa3, ft1
	fsw	ft1, 0(t5)
	li	a1, 128
	#APP
	vsetvli	s6, a1, e32, m2, ta, ma
	#NO_APP
	slli	s2, s6, 1
	slli	t3, s6, 3
	slli	a3, s6, 2
	add	t4, a0, a3
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	s4, a2, a3
	ld	a1, 32(sp)                      # 8-byte Folded Reload
	add	s5, a1, a3
	ld	t6, 136(sp)                     # 8-byte Folded Reload
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	ld	s10, 152(sp)                    # 8-byte Folded Reload
	j	.LBB0_20
.LBB0_19:                               #   in Loop: Header=BB0_20 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t6, t6, 512
	li	a4, 8
	beq	a7, a4, .LBB0_25
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #       Child Loop BB0_24 Depth 3
	slli	s0, a7, 7
	addi	s7, s0, 128
	add	s1, s2, s0
	mv	a4, t6
	mv	a5, a6
	bltu	s7, s1, .LBB0_23
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s0, a0, a4
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	add	s0, t4, a4
	#APP
	vle32.v	v2, (s0)

	#NO_APP
	add	s0, a2, a4
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vf	v0, v0, ft1

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	flw	ft2, 0(s9)
	flw	ft3, 0(s11)
	add	s0, a1, a4
	#APP
	vfmul.vf	v0, v0, ft2
	vfadd.vf	v0, v0, ft3

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	add	s0, s4, a4
	#APP
	vfsub.vf	v2, v2, fa0
	vfmul.vf	v2, v2, ft1

	#NO_APP
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, ft2
	vfadd.vf	v2, v2, ft3

	#NO_APP
	add	s0, s5, a4
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	add	a5, a5, s2
	add	s0, s2, a5
	add	a4, a4, t3
	bgeu	s7, s0, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	mv	s0, a5
	bgeu	a5, s7, .LBB0_19
.LBB0_23:                               #   in Loop: Header=BB0_20 Depth=2
	slli	ra, s0, 2
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	add	a4, a4, ra
	ld	a5, 168(sp)                     # 8-byte Folded Reload
	add	a5, a5, ra
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	add	s1, s1, ra
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa0
	vfmul.vf	v0, v0, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	flw	ft2, 0(s9)
	flw	ft3, 0(s11)
	#APP
	vfmul.vf	v0, v0, ft2
	vfadd.vf	v0, v0, ft3

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s0, s0, s6
	add	a4, a4, a3
	add	a5, a5, a3
	add	s1, s1, a3
	bltu	s0, s7, .LBB0_24
	j	.LBB0_19
.LBB0_25:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a4, 0(sp)                       # 8-byte Folded Reload
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	flw	fa0, 0(a4)
	flw	ft1, %pcrel_lo(.Lpcrel_hi3)(a3)
	fmul.s	fa2, fa0, fa2
	fmul.s	fa0, ft0, ft1
	fmul.s	fa1, fa0, fa1
	fadd.s	fa2, fa1, fa2
	fsw	fa2, 0(a4)
	#APP
	vsetvli	t4, t0, e32, m2, ta, ma
	#NO_APP
	slli	t3, t4, 4
	slli	s0, t4, 2
	slli	a6, t4, 6
	add	a7, s8, s0
	add	s10, s10, s0
	add	t6, s3, s0
	li	s5, 63
	ld	s6, 128(sp)                     # 8-byte Folded Reload
	ld	s8, 120(sp)                     # 8-byte Folded Reload
	ld	s7, 112(sp)                     # 8-byte Folded Reload
	ld	s2, 136(sp)                     # 8-byte Folded Reload
	j	.LBB0_27
.LBB0_26:                               #   in Loop: Header=BB0_27 Depth=2
	addi	s5, s5, 1
	lui	a3, 32
	add	s2, s2, a3
	add	s7, s7, a3
	add	s8, s8, a3
	add	s6, s6, a3
	li	a3, 94
	beq	s5, a3, .LBB0_1
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #       Child Loop BB0_32 Depth 3
	li	s1, 0
	bltu	t0, t3, .LBB0_31
# %bb.28:                               #   in Loop: Header=BB0_27 Depth=2
	sd	s2, 192(sp)                     # 8-byte Folded Spill
	ld	ra, 160(sp)                     # 8-byte Folded Reload
	ld	s4, 152(sp)                     # 8-byte Folded Reload
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a3, ra, s2
	add	a4, a7, s2
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a3, a4, s0
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a4, a3, s0
	#APP
	vle32.v	v4, (a3)

	#NO_APP
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	flw	fa2, 0(t1)
	flw	fa1, 0(t5)
	add	a3, s4, s2
	add	a5, s10, s2
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	flw	fa0, 0(s9)
	flw	ft0, 0(s11)
	add	a3, s3, s2
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, t6, s2
	add	a5, a5, s0
	#APP
	vse32.v	v2, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a4, a4, s0
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a4, a4, s0
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa1

	#NO_APP
	#APP
	vse32.v	v4, (a5)

	#NO_APP
	add	a5, a5, s0
	#APP
	vse32.v	v6, (a5)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa0
	vfadd.vf	v4, v4, ft0

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa0
	vfadd.vf	v6, v6, ft0

	#NO_APP
	#APP
	vse32.v	v4, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a5, a5, s0
	#APP
	vse32.v	v6, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a4, a4, s0
	#APP
	vle32.v	v4, (a4)

	#NO_APP
	add	a4, a4, s0
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a5, s0
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a5, a5, s0
	#APP
	vse32.v	v2, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a4, a4, s0
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a4, a4, s0
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa1

	#NO_APP
	#APP
	vse32.v	v4, (a5)

	#NO_APP
	add	a5, a5, s0
	#APP
	vse32.v	v6, (a5)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa0
	vfadd.vf	v4, v4, ft0

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa0
	vfadd.vf	v6, v6, ft0

	#NO_APP
	#APP
	vse32.v	v4, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a5, a5, s0
	#APP
	vse32.v	v6, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a4, a4, s0
	#APP
	vle32.v	v4, (a4)

	#NO_APP
	add	a4, a4, s0
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a5, s0
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a5, a5, s0
	#APP
	vse32.v	v2, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a4, a4, s0
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a4, a4, s0
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa1

	#NO_APP
	#APP
	vse32.v	v4, (a5)

	#NO_APP
	add	a5, a5, s0
	#APP
	vse32.v	v6, (a5)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa0
	vfadd.vf	v4, v4, ft0

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa0
	vfadd.vf	v6, v6, ft0

	#NO_APP
	#APP
	vse32.v	v4, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a5, a5, s0
	#APP
	vse32.v	v6, (a3)

	#NO_APP
	add	a3, a3, s0
	add	a4, a4, s0
	#APP
	vle32.v	v4, (a4)

	#NO_APP
	add	a4, a4, s0
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	add	a4, a5, s0
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a3, s0
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	add	a4, a4, s0
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, a5, s0
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, a4, s0
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa1

	#NO_APP
	#APP
	vse32.v	v4, (a4)

	#NO_APP
	#APP
	vse32.v	v6, (a5)

	#NO_APP
	#APP
	vfmul.vf	v4, v4, fa0
	vfadd.vf	v4, v4, ft0

	#NO_APP
	#APP
	vfmul.vf	v6, v6, fa0
	vfadd.vf	v6, v6, ft0

	#NO_APP
	#APP
	vse32.v	v4, (a3)

	#NO_APP
	add	a3, a3, s0
	#APP
	vse32.v	v6, (a3)

	#NO_APP
	add	s1, s1, t3
	add	a3, t3, s1
	add	s2, s2, a6
	bltu	a3, t2, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_27 Depth=2
	li	a3, 1023
	ld	s2, 192(sp)                     # 8-byte Folded Reload
	bltu	a3, s1, .LBB0_26
.LBB0_31:                               #   in Loop: Header=BB0_27 Depth=2
	slli	a5, s1, 2
	add	a3, s7, a5
	add	a4, s8, a5
	add	a5, a5, s6
.LBB0_32:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa2, 0(t1)
	flw	fa1, 0(t5)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	flw	fa2, 0(s9)
	flw	fa1, 0(s11)
	#APP
	vfmul.vf	v0, v0, fa2
	vfadd.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	s1, s1, t4
	add	a3, a3, s0
	add	a4, a4, s0
	add	a5, a5, s0
	bltu	s1, t0, .LBB0_32
	j	.LBB0_26
.LBB0_33:
	ld	ra, 296(sp)                     # 8-byte Folded Reload
	ld	s0, 288(sp)                     # 8-byte Folded Reload
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	ld	s2, 272(sp)                     # 8-byte Folded Reload
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	ld	s4, 256(sp)                     # 8-byte Folded Reload
	ld	s5, 248(sp)                     # 8-byte Folded Reload
	ld	s6, 240(sp)                     # 8-byte Folded Reload
	ld	s7, 232(sp)                     # 8-byte Folded Reload
	ld	s8, 224(sp)                     # 8-byte Folded Reload
	ld	s9, 216(sp)                     # 8-byte Folded Reload
	ld	s10, 208(sp)                    # 8-byte Folded Reload
	ld	s11, 200(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 304
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
