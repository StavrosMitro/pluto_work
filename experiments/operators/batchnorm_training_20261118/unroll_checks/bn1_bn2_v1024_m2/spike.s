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
	mv	s8, a2
	li	s9, 0
	ld	a2, 328(sp)
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	ld	a2, 320(sp)
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	ld	a2, 312(sp)
	sd	a2, 16(sp)                      # 8-byte Folded Spill
	ld	a2, 304(sp)
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	lui	a4, 1047584
	lui	s3, 32
	li	s11, 1024
	fmv.w.x	fa5, zero
	li	s2, 1025
	lui	a2, 229376
	lui	a3, 260096
	fmv.w.x	fa4, a2
	li	a2, 0
	add	a4, a4, a0
	fmv.w.x	fa3, a3
	add	ra, a0, s3
	add	t6, s8, s3
	add	s3, s3, a1
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	t6, 128(sp)                     # 8-byte Folded Spill
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	sd	s8, 176(sp)                     # 8-byte Folded Spill
	mv	s0, a0
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	sd	a4, 160(sp)                     # 8-byte Folded Spill
	sd	ra, 152(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1
	lui	a3, 1
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	add	s0, s0, a3
	add	s9, s9, a3
	ld	a4, 176(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	ld	a4, 120(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 120(sp)                     # 8-byte Folded Spill
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 128(sp)                     # 8-byte Folded Spill
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	sd	a4, 136(sp)                     # 8-byte Folded Spill
	li	a3, 32
	beq	a2, a3, .LBB0_33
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
	sd	s9, 112(sp)                     # 8-byte Folded Spill
	li	a1, 0
	slli	a4, a2, 2
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	add	a5, a3, a4
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	add	a3, a3, a4
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a5)
	sd	a3, 96(sp)                      # 8-byte Folded Spill
	sw	zero, 0(a3)
	#APP
	vsetvli	a4, s11, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t5, a4, 4
	slli	t3, a4, 3
	slli	a3, a4, 2
	li	a5, 20
	mul	s6, a4, a5
	slli	s10, a4, 5
	li	a5, 36
	mul	t2, a4, a5
	li	a5, 40
	mul	t0, a4, a5
	li	a5, 44
	mul	t4, a4, a5
	slli	a5, a4, 6
	sub	s9, t5, a4
	sub	s4, t5, a3
	sub	s5, s10, t3
	sub	s8, s10, a3
	sub	s7, a5, t5
	li	s1, 52
	mul	a7, a4, s1
	sub	a6, a5, t3
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	mv	a5, s0
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	a1, a1, 1
	lui	s0, 32
	add	a5, a5, s0
	li	s0, 32
	beq	a1, s0, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	t1, a2, 12
	li	s0, 0
	bltu	s11, s9, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s1, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a2, a1, 17
	slli	s1, s1, 2
	add	a2, a2, a0
	add	s1, s1, t1
	add	a2, a2, s1
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	s1, a2, a3
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, a2, t3
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, a2, s4
	#APP
	vle32.v	v6, (s1)

	#NO_APP
	add	s1, a2, t5
	#APP
	vle32.v	v8, (s1)

	#NO_APP
	add	s1, a2, s6
	#APP
	vle32.v	v10, (s1)

	#NO_APP
	add	s1, a2, s5
	#APP
	vle32.v	v12, (s1)

	#NO_APP
	add	s1, a2, s8
	#APP
	vle32.v	v14, (s1)

	#NO_APP
	add	s1, a2, s10
	#APP
	vle32.v	v16, (s1)

	#NO_APP
	add	s1, a2, t2
	#APP
	vle32.v	v18, (s1)

	#NO_APP
	add	s1, a2, t0
	#APP
	vle32.v	v20, (s1)

	#NO_APP
	add	s1, a2, t4
	#APP
	vle32.v	v22, (s1)

	#NO_APP
	add	s1, a2, s7
	#APP
	vle32.v	v24, (s1)

	#NO_APP
	add	s1, a2, a7
	#APP
	vle32.v	v26, (s1)

	#NO_APP
	add	a2, a2, a6
	#APP
	vle32.v	v28, (a2)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v10, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v14, v31
	vfredosum.vs	v31, v16, v31
	vfredosum.vs	v31, v18, v31
	vfredosum.vs	v31, v20, v31
	vfredosum.vs	v31, v22, v31
	vfredosum.vs	v31, v24, v31
	vfredosum.vs	v31, v26, v31
	vfredosum.vs	v31, v28, v31

	#NO_APP
	add	s0, s0, s9
	add	a2, s9, s0
	mv	s1, s0
	bltu	a2, s2, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	li	s1, 1023
	bltu	s1, s0, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	s1, s0, 2
	add	s1, s1, a5
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s0, s0, a4
	add	s1, s1, a3
	bltu	s0, s11, .LBB0_9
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
	ld	a5, 144(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	flw	fa1, 0(a2)
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	fsw	fa2, 0(a1)
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, a5
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a1)
	fmul.s	fa1, fa1, fa0
	fmul.s	ft1, fa2, ft0
	fadd.s	fa1, ft1, fa1
	fsw	fa1, 0(a2)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	a1, 31
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	a1, a1, 1
	lui	a5, 32
	add	a2, a2, a5
	li	a5, 63
	beq	a1, a5, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a5, 0
	bltu	s11, s9, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	s0, 0
	ld	ra, 160(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	s1, a1, 17
	slli	s0, s0, 2
	add	s1, s1, ra
	add	s0, s0, t1
	add	s0, s0, s1
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	add	s1, s0, a3
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, s0, t3
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, s0, s4
	#APP
	vle32.v	v6, (s1)

	#NO_APP
	add	s1, s0, t5
	#APP
	vle32.v	v8, (s1)

	#NO_APP
	add	s1, s0, s6
	#APP
	vle32.v	v10, (s1)

	#NO_APP
	add	s1, s0, s5
	#APP
	vle32.v	v12, (s1)

	#NO_APP
	add	s1, s0, s8
	#APP
	vle32.v	v14, (s1)

	#NO_APP
	add	s1, s0, s10
	#APP
	vle32.v	v16, (s1)

	#NO_APP
	add	s1, s0, t2
	#APP
	vle32.v	v18, (s1)

	#NO_APP
	add	s1, s0, t0
	#APP
	vle32.v	v20, (s1)

	#NO_APP
	add	s1, s0, t4
	#APP
	vle32.v	v22, (s1)

	#NO_APP
	add	s1, s0, s7
	#APP
	vle32.v	v24, (s1)

	#NO_APP
	add	s1, s0, a7
	#APP
	vle32.v	v26, (s1)

	#NO_APP
	add	s0, s0, a6
	#APP
	vle32.v	v28, (s0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa2
	vfmul.vv	v10, v10, v10

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vv	v12, v12, v12

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa2
	vfmul.vv	v14, v14, v14

	#NO_APP
	#APP
	vfsub.vf	v16, v16, fa2
	vfmul.vv	v16, v16, v16

	#NO_APP
	#APP
	vfsub.vf	v18, v18, fa2
	vfmul.vv	v18, v18, v18

	#NO_APP
	#APP
	vfsub.vf	v20, v20, fa2
	vfmul.vv	v20, v20, v20

	#NO_APP
	#APP
	vfsub.vf	v22, v22, fa2
	vfmul.vv	v22, v22, v22

	#NO_APP
	#APP
	vfsub.vf	v24, v24, fa2
	vfmul.vv	v24, v24, v24

	#NO_APP
	#APP
	vfsub.vf	v26, v26, fa2
	vfmul.vv	v26, v26, v26

	#NO_APP
	#APP
	vfsub.vf	v28, v28, fa2
	vfmul.vv	v28, v28, v28

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v4, v31
	vfredosum.vs	v31, v6, v31
	vfredosum.vs	v31, v8, v31
	vfredosum.vs	v31, v10, v31
	vfredosum.vs	v31, v12, v31
	vfredosum.vs	v31, v14, v31
	vfredosum.vs	v31, v16, v31
	vfredosum.vs	v31, v18, v31
	vfredosum.vs	v31, v20, v31
	vfredosum.vs	v31, v22, v31
	vfredosum.vs	v31, v24, v31
	vfredosum.vs	v31, v26, v31
	vfredosum.vs	v31, v28, v31

	#NO_APP
	add	a5, a5, s9
	add	s1, s9, a5
	mv	s0, a5
	bltu	s1, s2, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	li	s0, 1023
	ld	ra, 152(sp)                     # 8-byte Folded Reload
	bltu	s0, a5, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	s0, a5, 2
	add	s0, s0, a2
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a5, a5, a4
	add	s0, s0, a3
	bltu	a5, s11, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	li	a6, 0
	li	a7, 0
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a4
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	add	a3, a3, a4
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	add	s5, s5, a4
	ld	s7, 64(sp)                      # 8-byte Folded Reload
	add	s7, s7, a4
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
	vsetvli	t5, a1, e32, m2, ta, ma
	#NO_APP
	slli	s4, t5, 1
	slli	t0, t5, 3
	slli	a4, t5, 2
	add	t1, a0, a4
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	add	t3, s8, a4
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	add	t4, a1, a4
	ld	s9, 112(sp)                     # 8-byte Folded Reload
	mv	t2, s9
	li	s6, 8
	j	.LBB0_20
.LBB0_19:                               #   in Loop: Header=BB0_20 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t2, t2, 512
	beq	a7, s6, .LBB0_25
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #       Child Loop BB0_24 Depth 3
	slli	s0, a7, 7
	addi	a2, s0, 128
	add	s1, s4, s0
	mv	a3, t2
	mv	a5, a6
	bltu	a2, s1, .LBB0_23
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s0, a0, a3
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	add	s0, t1, a3
	#APP
	vle32.v	v2, (s0)

	#NO_APP
	flw	ft2, 0(s5)
	flw	ft3, 0(s7)
	add	s0, s8, a3
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v4, v0, ft2
	vfadd.vf	v4, v4, ft3

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1
	vfmul.vf	v6, v2, ft2
	vfadd.vf	v6, v6, ft3

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	add	s0, a1, a3
	#APP
	vse32.v	v4, (s0)

	#NO_APP
	add	s0, t3, a3
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	add	s0, t4, a3
	#APP
	vse32.v	v6, (s0)

	#NO_APP
	add	a5, a5, s4
	add	s0, s4, a5
	add	a3, a3, t0
	bgeu	a2, s0, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	mv	s0, a5
	bgeu	a5, a2, .LBB0_19
.LBB0_23:                               #   in Loop: Header=BB0_20 Depth=2
	slli	s10, s0, 2
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	add	a3, a3, s10
	ld	a5, 176(sp)                     # 8-byte Folded Reload
	add	a5, a5, s10
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	add	s1, s1, s10
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	ft2, 0(s5)
	flw	ft3, 0(s7)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v2, v0, ft2
	vfadd.vf	v2, v2, ft3

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s0, s0, t5
	add	a3, a3, a4
	add	a5, a5, a4
	add	s1, s1, a4
	bltu	s0, a2, .LBB0_24
	j	.LBB0_19
.LBB0_25:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	ft2, 0(a3)
	flw	ft3, %pcrel_lo(.Lpcrel_hi3)(a2)
	fmul.s	fa0, ft2, fa0
	fmul.s	ft1, ft1, ft3
	fmul.s	ft0, ft1, ft0
	fadd.s	fa0, ft0, fa0
	fsw	fa0, 0(a3)
	#APP
	vsetvli	s6, s11, e32, m2, ta, ma
	#NO_APP
	slli	a5, s6, 3
	slli	s1, s6, 2
	slli	a6, s6, 5
	add	a7, ra, s1
	add	t5, t6, s1
	add	s4, s3, s1
	li	t0, 63
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	ld	t2, 128(sp)                     # 8-byte Folded Reload
	ld	t3, 120(sp)                     # 8-byte Folded Reload
	mv	t4, s9
	j	.LBB0_27
.LBB0_26:                               #   in Loop: Header=BB0_27 Depth=2
	addi	t0, t0, 1
	lui	a2, 32
	add	t4, t4, a2
	add	t3, t3, a2
	add	t2, t2, a2
	add	t1, t1, a2
	li	a2, 94
	beq	t0, a2, .LBB0_1
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #       Child Loop BB0_32 Depth 3
	li	a4, 0
	bltu	s11, a5, .LBB0_31
# %bb.28:                               #   in Loop: Header=BB0_27 Depth=2
	mv	s0, t4
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, ra, s0
	add	a3, a7, s0
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v2, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v6, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v8, (a2)

	#NO_APP
	add	a2, a3, s1
	#APP
	vle32.v	v10, (a3)

	#NO_APP
	add	a3, a2, s1
	#APP
	vle32.v	v12, (a2)

	#NO_APP
	#APP
	vle32.v	v14, (a3)

	#NO_APP
	flw	fa0, 0(s5)
	flw	ft0, 0(s7)
	add	a2, t6, s0
	add	a3, s3, s0
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v16, v0, fa0
	vfadd.vf	v16, v16, ft0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1
	vfmul.vf	v18, v2, fa0
	vfadd.vf	v18, v18, ft0

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa2
	vfmul.vf	v4, v4, fa1
	vfmul.vf	v20, v4, fa0
	vfadd.vf	v20, v20, ft0

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa2
	vfmul.vf	v6, v6, fa1
	vfmul.vf	v22, v6, fa0
	vfadd.vf	v22, v22, ft0

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa1
	vfmul.vf	v24, v8, fa0
	vfadd.vf	v24, v24, ft0

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa2
	vfmul.vf	v10, v10, fa1
	vfmul.vf	v26, v10, fa0
	vfadd.vf	v26, v26, ft0

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa2
	vfmul.vf	v12, v12, fa1
	vfmul.vf	v28, v12, fa0
	vfadd.vf	v28, v28, ft0

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa2
	vfmul.vf	v14, v14, fa1
	vfmul.vf	v30, v14, fa0
	vfadd.vf	v30, v30, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t5, s0
	#APP
	vse32.v	v16, (a3)

	#NO_APP
	add	a3, s4, s0
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v18, (a3)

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
	vse32.v	v6, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v22, (a3)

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
	vse32.v	v10, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v26, (a3)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a2, s1
	#APP
	vse32.v	v28, (a3)

	#NO_APP
	#APP
	vse32.v	v14, (a2)

	#NO_APP
	add	a3, a3, s1
	#APP
	vse32.v	v30, (a3)

	#NO_APP
	add	a4, a4, a5
	add	a2, a5, a4
	add	s0, s0, a6
	bltu	a2, s2, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_27 Depth=2
	li	a2, 1023
	bltu	a2, a4, .LBB0_26
.LBB0_31:                               #   in Loop: Header=BB0_27 Depth=2
	slli	a2, a4, 2
	add	a3, t3, a2
	add	s0, t2, a2
	add	a2, a2, t1
.LBB0_32:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa0, 0(s5)
	flw	ft0, 0(s7)
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1
	vfmul.vf	v2, v0, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a4, a4, s6
	add	a3, a3, s1
	add	s0, s0, s1
	add	a2, a2, s1
	bltu	a4, s11, .LBB0_32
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
