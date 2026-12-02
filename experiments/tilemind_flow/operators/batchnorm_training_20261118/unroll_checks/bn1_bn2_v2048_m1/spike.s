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
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	sd	a6, 80(sp)                      # 8-byte Folded Spill
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	ra, a2
	sd	zero, 160(sp)                   # 8-byte Folded Spill
	li	t3, 0
	ld	a2, 328(sp)
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	ld	a2, 320(sp)
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	ld	a2, 312(sp)
	sd	a2, 16(sp)                      # 8-byte Folded Spill
	ld	a2, 304(sp)
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	lui	s11, 1047584
	lui	t6, 32
	li	t2, 1024
	fmv.w.x	fa5, zero
	li	t5, 1025
	lui	a3, 229376
	lui	a2, 260096
	fmv.w.x	fa4, a3
	add	s2, a0, s11
	fmv.w.x	fa3, a2
	add	s11, a0, t6
	add	s10, ra, t6
	add	t6, t6, a1
	sd	t6, 144(sp)                     # 8-byte Folded Spill
	sd	s10, 136(sp)                    # 8-byte Folded Spill
	sd	s11, 128(sp)                    # 8-byte Folded Spill
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	mv	a3, a1
	mv	a4, ra
	mv	s0, a0
	sd	ra, 48(sp)                      # 8-byte Folded Spill
	sd	s2, 168(sp)                     # 8-byte Folded Spill
	sd	s11, 176(sp)                    # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	addi	t3, t3, 1
	lui	a1, 1
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, a1
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 136(sp)                     # 8-byte Folded Spill
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	li	a1, 32
	beq	t3, a1, .LBB0_33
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
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	li	s11, 0
	slli	a2, t3, 2
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	add	a3, a1, a2
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	sd	a2, 152(sp)                     # 8-byte Folded Spill
	add	a1, a1, a2
	sd	a3, 104(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a3)
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	sw	zero, 0(a1)
	#APP
	vsetvli	s2, t2, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	a3, s2, 4
	slli	ra, s2, 3
	slli	t0, s2, 2
	li	a1, 20
	mul	s4, s2, a1
	slli	s5, s2, 5
	li	a1, 36
	mul	s6, s2, a1
	li	a1, 40
	mul	s8, s2, a1
	li	a1, 44
	mul	s9, s2, a1
	slli	a2, s2, 6
	li	a1, 52
	mul	s7, s2, a1
	sub	s3, a3, t0
	sub	a4, s5, ra
	sub	s1, s5, t0
	sub	a7, a2, a3
	sub	t4, a2, ra
	sub	a6, a2, t0
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	sd	t3, 184(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	s11, s11, 1
	lui	a1, 32
	add	s0, s0, a1
	li	a1, 32
	beq	s11, a1, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	t1, t3, 12
	li	a2, 0
	bltu	t2, a3, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a5, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	t3, s11, 17
	slli	a5, a5, 2
	add	t3, t3, a0
	add	a5, a5, t1
	add	a5, a5, t3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	add	a1, a5, t0
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, a5, ra
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a5, s3
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, a5, a3
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	add	a1, a5, s4
	#APP
	vle32.v	v5, (a1)

	#NO_APP
	add	a1, a5, a4
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	add	a1, a5, s1
	#APP
	vle32.v	v7, (a1)

	#NO_APP
	add	a1, a5, s5
	#APP
	vle32.v	v8, (a1)

	#NO_APP
	add	a1, a5, s6
	#APP
	vle32.v	v9, (a1)

	#NO_APP
	add	a1, a5, s8
	#APP
	vle32.v	v10, (a1)

	#NO_APP
	add	a1, a5, s9
	#APP
	vle32.v	v11, (a1)

	#NO_APP
	add	a1, a5, a7
	#APP
	vle32.v	v12, (a1)

	#NO_APP
	add	a1, a5, s7
	#APP
	vle32.v	v13, (a1)

	#NO_APP
	add	a1, a5, t4
	#APP
	vle32.v	v14, (a1)

	#NO_APP
	add	a5, a5, a6
	#APP
	vle32.v	v15, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v5, v31
	vfredosum.vs	v31, v6, v31
	vfredosum.vs	v31, v7, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v9, v31
	vfredosum.vs	v31, v10, v31
	vfredosum.vs	v31, v11, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v13, v31
	vfredosum.vs	v31, v14, v31
	vfredosum.vs	v31, v15, v31

	#NO_APP
	add	a2, a2, a3
	add	a1, a3, a2
	mv	a5, a2
	bltu	a1, t5, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	ld	t3, 184(sp)                     # 8-byte Folded Reload
	li	a1, 1023
	bltu	a1, a2, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a5, a2, 2
	add	a5, a5, s0
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a2, a2, s2
	add	a5, a5, t0
	bltu	a2, t2, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa2, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a2)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a2)
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	flw	fa1, 0(a2)
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	fsw	fa2, 0(a5)
	ld	a5, 72(sp)                      # 8-byte Folded Reload
	add	a5, a5, a1
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a5)
	fmul.s	fa1, fa1, fa0
	fmul.s	ft1, fa2, ft0
	fadd.s	fa1, ft1, fa1
	fsw	fa1, 0(a2)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	s0, 31
	ld	t3, 192(sp)                     # 8-byte Folded Reload
	ld	s11, 176(sp)                    # 8-byte Folded Reload
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	s0, s0, 1
	lui	a1, 32
	add	t3, t3, a1
	li	a1, 63
	beq	s0, a1, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a2, 0
	bltu	t2, a3, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a5, 0
	ld	s11, 168(sp)                    # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a1, s0, 17
	slli	a5, a5, 2
	add	a1, a1, s11
	add	a5, a5, t1
	add	a1, a1, a5
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a5, a1, t0
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a1, ra
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	add	a5, a1, s3
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a1, a3
	#APP
	vle32.v	v4, (a5)

	#NO_APP
	add	a5, a1, s4
	#APP
	vle32.v	v5, (a5)

	#NO_APP
	add	a5, a1, a4
	#APP
	vle32.v	v6, (a5)

	#NO_APP
	add	a5, a1, s1
	#APP
	vle32.v	v7, (a5)

	#NO_APP
	add	a5, a1, s5
	#APP
	vle32.v	v8, (a5)

	#NO_APP
	add	a5, a1, s6
	#APP
	vle32.v	v9, (a5)

	#NO_APP
	add	a5, a1, s8
	#APP
	vle32.v	v10, (a5)

	#NO_APP
	add	a5, a1, s9
	#APP
	vle32.v	v11, (a5)

	#NO_APP
	add	a5, a1, a7
	#APP
	vle32.v	v12, (a5)

	#NO_APP
	add	a5, a1, s7
	#APP
	vle32.v	v13, (a5)

	#NO_APP
	add	a5, a1, t4
	#APP
	vle32.v	v14, (a5)

	#NO_APP
	add	a1, a1, a6
	#APP
	vle32.v	v15, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa2
	vfmul.vv	v5, v5, v5

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa2
	vfmul.vv	v7, v7, v7

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v9, v9, fa2
	vfmul.vv	v9, v9, v9

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa2
	vfmul.vv	v10, v10, v10

	#NO_APP
	#APP
	vfsub.vf	v11, v11, fa2
	vfmul.vv	v11, v11, v11

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vv	v12, v12, v12

	#NO_APP
	#APP
	vfsub.vf	v13, v13, fa2
	vfmul.vv	v13, v13, v13

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa2
	vfmul.vv	v14, v14, v14

	#NO_APP
	#APP
	vfsub.vf	v15, v15, fa2
	vfmul.vv	v15, v15, v15

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v5, v31
	vfredosum.vs	v31, v6, v31
	vfredosum.vs	v31, v7, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v9, v31
	vfredosum.vs	v31, v10, v31
	vfredosum.vs	v31, v11, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v13, v31
	vfredosum.vs	v31, v14, v31
	vfredosum.vs	v31, v15, v31

	#NO_APP
	add	a2, a2, a3
	add	a1, a3, a2
	mv	a5, a2
	bltu	a1, t5, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	li	a1, 1023
	ld	s11, 176(sp)                    # 8-byte Folded Reload
	bltu	a1, a2, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a5, a2, 2
	add	a5, a5, t3
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a2, a2, s2
	add	a5, a5, t0
	bltu	a2, t2, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	li	a6, 0
	li	a7, 0
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	ld	a4, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, a4
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	add	s7, s7, a4
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	add	s3, s3, a4
	fld	ft2, %pcrel_lo(.Lpcrel_hi2)(a2)
	ld	a2, 104(sp)                     # 8-byte Folded Reload
	fsw	fa1, 0(a2)
	fmul.s	ft1, fa1, fa4
	fsw	ft1, 0(a1)
	fcvt.d.s	fa1, ft1
	fadd.d	fa1, fa1, ft2
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa3, fa1
	fsw	fa1, 0(a3)
	li	a1, 128
	#APP
	vsetvli	s4, a1, e32, m1, ta, ma
	#NO_APP
	slli	a2, s4, 1
	slli	t0, s4, 3
	slli	a3, s4, 2
	add	t1, a0, a3
	ld	ra, 48(sp)                      # 8-byte Folded Reload
	add	t4, ra, a3
	ld	s5, 40(sp)                      # 8-byte Folded Reload
	add	s2, s5, a3
	ld	t3, 160(sp)                     # 8-byte Folded Reload
	li	s6, 8
	ld	s8, 120(sp)                     # 8-byte Folded Reload
	ld	s9, 112(sp)                     # 8-byte Folded Reload
	j	.LBB0_20
.LBB0_19:                               #   in Loop: Header=BB0_20 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t3, t3, 512
	beq	a7, s6, .LBB0_25
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #       Child Loop BB0_24 Depth 3
	slli	s0, a7, 7
	addi	a1, s0, 128
	add	s1, a2, s0
	mv	a4, t3
	mv	a5, a6
	bltu	a1, s1, .LBB0_23
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s0, a0, a4
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	add	s0, t1, a4
	#APP
	vle32.v	v1, (s0)

	#NO_APP
	flw	ft2, 0(s7)
	flw	ft3, 0(s3)
	add	s0, ra, a4
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v2, v0, ft2
	vfadd.vf	v2, v2, ft3

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1
	vfmul.vf	v3, v1, ft2
	vfadd.vf	v3, v3, ft3

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	add	s0, s5, a4
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	add	s0, t4, a4
	#APP
	vse32.v	v1, (s0)

	#NO_APP
	add	s0, s2, a4
	#APP
	vse32.v	v3, (s0)

	#NO_APP
	add	a5, a5, a2
	add	s0, a2, a5
	add	a4, a4, t0
	bgeu	a1, s0, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	mv	s0, a5
	bgeu	a5, a1, .LBB0_19
.LBB0_23:                               #   in Loop: Header=BB0_20 Depth=2
	slli	s1, s0, 2
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	add	a4, a4, s1
	add	a5, s9, s1
	add	s1, s1, s8
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	ft2, 0(s7)
	flw	ft3, 0(s3)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v1, v0, ft2
	vfadd.vf	v1, v1, ft3

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	add	s0, s0, s4
	add	a4, a4, a3
	add	a5, a5, a3
	add	s1, s1, a3
	bltu	s0, a1, .LBB0_24
	j	.LBB0_19
.LBB0_25:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	ld	a2, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	ft2, 0(a1)
	flw	ft3, %pcrel_lo(.Lpcrel_hi3)(a2)
	fmul.s	fa0, ft2, fa0
	fmul.s	ft1, ft1, ft3
	fmul.s	ft0, ft1, ft0
	fadd.s	fa0, ft0, fa0
	fsw	fa0, 0(a1)
	#APP
	vsetvli	t4, t2, e32, m1, ta, ma
	#NO_APP
	slli	a5, t4, 4
	slli	s1, t4, 2
	slli	a7, t4, 6
	add	a6, s11, s1
	add	t1, s10, s1
	add	s6, t6, s1
	li	s9, 63
	ld	t0, 144(sp)                     # 8-byte Folded Reload
	ld	s4, 136(sp)                     # 8-byte Folded Reload
	ld	s5, 128(sp)                     # 8-byte Folded Reload
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	ld	t3, 184(sp)                     # 8-byte Folded Reload
	j	.LBB0_27
.LBB0_26:                               #   in Loop: Header=BB0_27 Depth=2
	addi	s9, s9, 1
	lui	a1, 32
	add	s8, s8, a1
	add	s5, s5, a1
	add	s4, s4, a1
	add	t0, t0, a1
	li	a1, 94
	beq	s9, a1, .LBB0_1
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #       Child Loop BB0_32 Depth 3
	li	a1, 0
	bltu	t2, a5, .LBB0_31
# %bb.28:                               #   in Loop: Header=BB0_27 Depth=2
	mv	s0, s8
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, s11, s0
	add	a3, a6, s0
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v5, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v7, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v8, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v9, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v10, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v11, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v12, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v13, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v14, (a2)

	#NO_APP
	#APP
	vle32.v	v15, (a3)

	#NO_APP
	flw	fa0, 0(s7)
	flw	ft0, 0(s3)
	add	a2, s10, s0
	add	a3, t6, s0
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v16, v0, fa0
	vfadd.vf	v16, v16, ft0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1
	vfmul.vf	v17, v1, fa0
	vfadd.vf	v17, v17, ft0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1
	vfmul.vf	v18, v2, fa0
	vfadd.vf	v18, v18, ft0

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1
	vfmul.vf	v19, v3, fa0
	vfadd.vf	v19, v19, ft0

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1
	vfmul.vf	v20, v4, fa0
	vfadd.vf	v20, v20, ft0

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa2
	vfmul.vf	v5, v5, fa1
	vfmul.vf	v21, v5, fa0
	vfadd.vf	v21, v21, ft0

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa1
	vfmul.vf	v22, v6, fa0
	vfadd.vf	v22, v22, ft0

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa2
	vfmul.vf	v7, v7, fa1
	vfmul.vf	v23, v7, fa0
	vfadd.vf	v23, v23, ft0

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa1
	vfmul.vf	v24, v8, fa0
	vfadd.vf	v24, v24, ft0

	#NO_APP
	#APP
	vfsub.vf	v9, v9, fa2
	vfmul.vf	v9, v9, fa1
	vfmul.vf	v25, v9, fa0
	vfadd.vf	v25, v25, ft0

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa1
	vfmul.vf	v26, v10, fa0
	vfadd.vf	v26, v26, ft0

	#NO_APP
	#APP
	vfsub.vf	v11, v11, fa2
	vfmul.vf	v11, v11, fa1
	vfmul.vf	v27, v11, fa0
	vfadd.vf	v27, v27, ft0

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa1
	vfmul.vf	v28, v12, fa0
	vfadd.vf	v28, v28, ft0

	#NO_APP
	#APP
	vfsub.vf	v13, v13, fa2
	vfmul.vf	v13, v13, fa1
	vfmul.vf	v29, v13, fa0
	vfadd.vf	v29, v29, ft0

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa1
	vfmul.vf	v30, v14, fa0
	vfadd.vf	v30, v30, ft0

	#NO_APP
	#APP
	vfsub.vf	v15, v15, fa2
	vfmul.vf	v15, v15, fa1
	vfmul.vf	v31, v15, fa0
	vfadd.vf	v31, v31, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t1, s0
	#APP
	vse32.v	v16, (a3)

	#NO_APP
	add	a3, s6, s0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v17, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v18, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v19, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v4, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v20, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v5, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v21, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v22, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v7, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v23, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v8, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v24, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v9, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v25, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v10, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v26, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v11, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v27, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v28, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v13, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v29, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v14, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v30, (a3)

	#NO_APP
	#APP
	vse32.v	v15, (a2)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v31, (a3)

	#NO_APP
	add	a1, a1, a5
	add	a2, a5, a1
	add	s0, s0, a7
	bltu	a2, t5, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_27 Depth=2
	li	a2, 1023
	bltu	a2, a1, .LBB0_26
.LBB0_31:                               #   in Loop: Header=BB0_27 Depth=2
	slli	a2, a1, 2
	add	a3, s5, a2
	add	a4, s4, a2
	add	a2, a2, t0
.LBB0_32:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa0, 0(s7)
	flw	ft0, 0(s3)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v1, v0, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a1, a1, t4
	add	a3, a3, s1
	add	a4, a4, s1
	add	a2, a2, s1
	bltu	a1, t2, .LBB0_32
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
