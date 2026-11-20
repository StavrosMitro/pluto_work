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
	addi	sp, sp, -320
	sd	ra, 312(sp)                     # 8-byte Folded Spill
	sd	s0, 304(sp)                     # 8-byte Folded Spill
	sd	s1, 296(sp)                     # 8-byte Folded Spill
	sd	s2, 288(sp)                     # 8-byte Folded Spill
	sd	s3, 280(sp)                     # 8-byte Folded Spill
	sd	s4, 272(sp)                     # 8-byte Folded Spill
	sd	s5, 264(sp)                     # 8-byte Folded Spill
	sd	s6, 256(sp)                     # 8-byte Folded Spill
	sd	s7, 248(sp)                     # 8-byte Folded Spill
	sd	s8, 240(sp)                     # 8-byte Folded Spill
	sd	s9, 232(sp)                     # 8-byte Folded Spill
	sd	s10, 224(sp)                    # 8-byte Folded Spill
	sd	s11, 216(sp)                    # 8-byte Folded Spill
	sd	a7, 96(sp)                      # 8-byte Folded Spill
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	sd	a5, 80(sp)                      # 8-byte Folded Spill
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	mv	s11, a1
	mv	s3, a0
	li	ra, 0
	li	a3, 0
	ld	a0, 344(sp)
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	a0, 336(sp)
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	ld	a0, 328(sp)
	sd	a0, 24(sp)                      # 8-byte Folded Spill
	ld	a0, 320(sp)
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	lui	s9, 1047584
	li	s10, 1024
	fmv.w.x	fa3, zero
	li	s5, 1025
	lui	a0, 229376
	lui	a1, 260096
	fmv.w.x	fa2, a0
	add	s9, s9, s3
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	lui	s6, 32
	fmv.w.x	fa5, a1
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
	add	s9, s3, s6
	add	s7, a2, s6
	add	s6, s6, s11
	sd	s6, 152(sp)                     # 8-byte Folded Spill
	sd	s7, 144(sp)                     # 8-byte Folded Spill
	sd	s9, 136(sp)                     # 8-byte Folded Spill
	sd	s11, 200(sp)                    # 8-byte Folded Spill
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	mv	s0, s3
	sd	a2, 56(sp)                      # 8-byte Folded Spill
	sd	s11, 48(sp)                     # 8-byte Folded Spill
	fsw	fa3, 12(sp)                     # 4-byte Folded Spill
	fsw	fa2, 8(sp)                      # 4-byte Folded Spill
	sd	s9, 176(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1
	lui	a0, 1
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	add	ra, ra, a0
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	flw	fa3, 12(sp)                     # 4-byte Folded Reload
	li	a0, 32
	beq	a3, a0, .LBB0_33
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
	sd	ra, 128(sp)                     # 8-byte Folded Spill
	li	s9, 0
	slli	a1, a3, 2
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	add	a2, a0, a1
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a2)
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a0)
	#APP
	vsetvli	t0, s10, e32, m2, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	slli	s2, t0, 4
	slli	s11, t0, 3
	slli	a7, t0, 2
	li	a0, 20
	mul	t1, t0, a0
	slli	t2, t0, 5
	li	a0, 36
	mul	t3, t0, a0
	li	a0, 40
	mul	t4, t0, a0
	li	a0, 44
	mul	t5, t0, a0
	slli	a0, t0, 6
	sub	s4, s2, t0
	sub	t6, s2, a7
	sub	ra, t2, s11
	sub	s8, t2, a7
	sub	s1, a0, s2
	li	a1, 52
	mul	a2, t0, a1
	sub	a5, a0, s11
	sd	s0, 208(sp)                     # 8-byte Folded Spill
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	s9, s9, 1
	lui	a1, 32
	add	s0, s0, a1
	li	a1, 32
	beq	s9, a1, .LBB0_10
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	slli	a0, a3, 12
	li	a1, 0
	bltu	s10, s4, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a4, 0
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a6, s9, 17
	slli	a4, a4, 2
	add	a6, a6, s3
	add	a4, a4, a0
	add	a6, a6, a4
	#APP
	vle32.v	v0, (a6)

	#NO_APP
	add	a4, a6, a7
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a4, a6, s11
	#APP
	vle32.v	v4, (a4)

	#NO_APP
	add	a4, a6, t6
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	add	a4, a6, s2
	#APP
	vle32.v	v8, (a4)

	#NO_APP
	add	a4, a6, t1
	#APP
	vle32.v	v10, (a4)

	#NO_APP
	add	a4, a6, ra
	#APP
	vle32.v	v12, (a4)

	#NO_APP
	add	a4, a6, s8
	#APP
	vle32.v	v14, (a4)

	#NO_APP
	add	a4, a6, t2
	#APP
	vle32.v	v16, (a4)

	#NO_APP
	add	a4, a6, t3
	#APP
	vle32.v	v18, (a4)

	#NO_APP
	add	a4, a6, t4
	#APP
	vle32.v	v20, (a4)

	#NO_APP
	add	a4, a6, t5
	#APP
	vle32.v	v22, (a4)

	#NO_APP
	add	a4, a6, s1
	#APP
	vle32.v	v24, (a4)

	#NO_APP
	add	a4, a6, a2
	#APP
	vle32.v	v26, (a4)

	#NO_APP
	add	a6, a6, a5
	#APP
	vle32.v	v28, (a6)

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
	add	a1, a1, s4
	add	a3, s4, a1
	mv	a4, a1
	bltu	a3, s5, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	ld	a3, 184(sp)                     # 8-byte Folded Reload
	li	a4, 1023
	bltu	a4, a1, .LBB0_3
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a4, a1, 2
	add	a4, a4, s0
.LBB0_9:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, t0
	add	a4, a4, a7
	bltu	a1, s10, .LBB0_9
	j	.LBB0_3
.LBB0_10:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a1)
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	ld	a3, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	flw	fa4, 0(a1)
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a4)
	ld	a4, 80(sp)                      # 8-byte Folded Reload
	add	a4, a4, a3
	fmul.s	fa1, fa5, fa2
	fsw	fa1, 0(a4)
	fsw	fa0, 112(sp)                    # 4-byte Folded Spill
	fmul.s	fa5, fa4, fa0
	fsw	ft0, 108(sp)                    # 4-byte Folded Spill
	fmul.s	fa4, fa1, ft0
	fadd.s	fa5, fa4, fa5
	fsw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	li	s0, 31
	ld	a6, 208(sp)                     # 8-byte Folded Reload
	ld	s9, 176(sp)                     # 8-byte Folded Reload
	j	.LBB0_12
.LBB0_11:                               #   in Loop: Header=BB0_12 Depth=2
	addi	s0, s0, 1
	lui	a1, 32
	add	a6, a6, a1
	li	a1, 63
	beq	s0, a1, .LBB0_18
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_14 Depth 3
                                        #       Child Loop BB0_17 Depth 3
	li	a1, 0
	bltu	s10, s4, .LBB0_16
# %bb.13:                               #   in Loop: Header=BB0_12 Depth=2
	li	a4, 0
	ld	s9, 168(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a3, s0, 17
	slli	a4, a4, 2
	add	a3, a3, s9
	add	a4, a4, a0
	add	a3, a3, a4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a4, a3, a7
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a4, a3, s11
	#APP
	vle32.v	v4, (a4)

	#NO_APP
	add	a4, a3, t6
	#APP
	vle32.v	v6, (a4)

	#NO_APP
	add	a4, a3, s2
	#APP
	vle32.v	v8, (a4)

	#NO_APP
	add	a4, a3, t1
	#APP
	vle32.v	v10, (a4)

	#NO_APP
	add	a4, a3, ra
	#APP
	vle32.v	v12, (a4)

	#NO_APP
	add	a4, a3, s8
	#APP
	vle32.v	v14, (a4)

	#NO_APP
	add	a4, a3, t2
	#APP
	vle32.v	v16, (a4)

	#NO_APP
	add	a4, a3, t3
	#APP
	vle32.v	v18, (a4)

	#NO_APP
	add	a4, a3, t4
	#APP
	vle32.v	v20, (a4)

	#NO_APP
	add	a4, a3, t5
	#APP
	vle32.v	v22, (a4)

	#NO_APP
	add	a4, a3, s1
	#APP
	vle32.v	v24, (a4)

	#NO_APP
	add	a4, a3, a2
	#APP
	vle32.v	v26, (a4)

	#NO_APP
	add	a3, a3, a5
	#APP
	vle32.v	v28, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa1
	vfmul.vv	v8, v8, v8

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa1
	vfmul.vv	v10, v10, v10

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa1
	vfmul.vv	v12, v12, v12

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa1
	vfmul.vv	v14, v14, v14

	#NO_APP
	#APP
	vfsub.vf	v16, v16, fa1
	vfmul.vv	v16, v16, v16

	#NO_APP
	#APP
	vfsub.vf	v18, v18, fa1
	vfmul.vv	v18, v18, v18

	#NO_APP
	#APP
	vfsub.vf	v20, v20, fa1
	vfmul.vv	v20, v20, v20

	#NO_APP
	#APP
	vfsub.vf	v22, v22, fa1
	vfmul.vv	v22, v22, v22

	#NO_APP
	#APP
	vfsub.vf	v24, v24, fa1
	vfmul.vv	v24, v24, v24

	#NO_APP
	#APP
	vfsub.vf	v26, v26, fa1
	vfmul.vv	v26, v26, v26

	#NO_APP
	#APP
	vfsub.vf	v28, v28, fa1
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
	add	a1, a1, s4
	add	a3, s4, a1
	mv	a4, a1
	bltu	a3, s5, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_12 Depth=2
	li	a3, 1023
	ld	s9, 176(sp)                     # 8-byte Folded Reload
	bltu	a3, a1, .LBB0_11
.LBB0_16:                               #   in Loop: Header=BB0_12 Depth=2
	slli	a4, a1, 2
	add	a4, a4, a6
.LBB0_17:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, t0
	add	a4, a4, a7
	bltu	a1, s10, .LBB0_17
	j	.LBB0_11
.LBB0_18:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a0)
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	ld	s0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	fmul.s	fa5, fa5, fa2
	fsw	fa5, 0(a0)
	fsw	fa5, 104(sp)                    # 4-byte Folded Spill
	fmv.x.w	a0, fa5
	fsw	fa1, 120(sp)                    # 4-byte Folded Spill
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa1, 120(sp)                    # 4-byte Folded Reload
	li	a6, 0
	li	a7, 0
	fmv.w.x	fa5, a0
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a0, a0, s0
	ld	s2, 64(sp)                      # 8-byte Folded Reload
	add	s2, s2, s0
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	add	s8, s8, s0
	fsqrt.s	fa5, fa5
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(a0)
	li	a0, 128
	#APP
	vsetvli	t5, a0, e32, m2, ta, ma
	#NO_APP
	slli	t6, t5, 1
	slli	t0, t5, 3
	slli	a1, t5, 2
	add	t2, s3, a1
	ld	a2, 56(sp)                      # 8-byte Folded Reload
	add	t3, a2, a1
	ld	s11, 48(sp)                     # 8-byte Folded Reload
	add	t4, s11, a1
	ld	ra, 128(sp)                     # 8-byte Folded Reload
	mv	t1, ra
	li	s4, 8
	j	.LBB0_20
.LBB0_19:                               #   in Loop: Header=BB0_20 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t1, t1, 512
	beq	a7, s4, .LBB0_25
.LBB0_20:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
                                        #       Child Loop BB0_24 Depth 3
	slli	s1, a7, 7
	addi	a3, s1, 128
	add	a0, t6, s1
	mv	s0, t1
	mv	a5, a6
	bltu	a3, a0, .LBB0_23
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, s3, s0
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, t2, s0
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	flw	fa4, 0(s2)
	flw	fa3, 0(s8)
	add	a0, a2, s0
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v4, v0, fa4
	vfadd.vf	v4, v4, fa3

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5
	vfmul.vf	v6, v2, fa4
	vfadd.vf	v6, v6, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s11, s0
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, t3, s0
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, t4, s0
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	a5, a5, t6
	add	a0, t6, a5
	add	s0, s0, t0
	bgeu	a3, a0, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	mv	s1, a5
	bgeu	a5, a3, .LBB0_19
.LBB0_23:                               #   in Loop: Header=BB0_20 Depth=2
	slli	a0, s1, 2
	ld	a5, 208(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	s0, 200(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa4, 0(s2)
	flw	fa3, 0(s8)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v2, v0, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	s1, s1, t5
	add	a5, a5, a1
	add	a4, a4, a1
	add	a0, a0, a1
	bltu	s1, a3, .LBB0_24
	j	.LBB0_19
.LBB0_25:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	fa4, 0(a0)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a1)
	flw	fa2, 112(sp)                    # 4-byte Folded Reload
	fmul.s	fa4, fa4, fa2
	flw	fa2, 104(sp)                    # 4-byte Folded Reload
	fmul.s	fa3, fa2, fa3
	flw	fa2, 108(sp)                    # 4-byte Folded Reload
	fmul.s	fa3, fa3, fa2
	fadd.s	fa4, fa3, fa4
	fsw	fa4, 0(a0)
	#APP
	vsetvli	s4, s10, e32, m2, ta, ma
	#NO_APP
	slli	s1, s4, 3
	slli	a5, s4, 2
	slli	a6, s4, 5
	add	t4, s9, a5
	add	t5, s7, a5
	add	t6, s6, a5
	li	a7, 63
	ld	t0, 152(sp)                     # 8-byte Folded Reload
	ld	t1, 144(sp)                     # 8-byte Folded Reload
	ld	t2, 136(sp)                     # 8-byte Folded Reload
	mv	t3, ra
	flw	fa2, 8(sp)                      # 4-byte Folded Reload
	j	.LBB0_27
.LBB0_26:                               #   in Loop: Header=BB0_27 Depth=2
	addi	a7, a7, 1
	lui	a0, 32
	add	t3, t3, a0
	add	t2, t2, a0
	add	t1, t1, a0
	add	t0, t0, a0
	li	a0, 94
	beq	a7, a0, .LBB0_1
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #       Child Loop BB0_32 Depth 3
	li	a3, 0
	bltu	s10, s1, .LBB0_31
# %bb.28:                               #   in Loop: Header=BB0_27 Depth=2
	mv	s0, t3
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, s9, s0
	add	a1, t4, s0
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
	add	a0, a1, a5
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	add	a1, a0, a5
	#APP
	vle32.v	v8, (a0)

	#NO_APP
	add	a0, a1, a5
	#APP
	vle32.v	v10, (a1)

	#NO_APP
	add	a1, a0, a5
	#APP
	vle32.v	v12, (a0)

	#NO_APP
	#APP
	vle32.v	v14, (a1)

	#NO_APP
	flw	fa4, 0(s2)
	flw	fa3, 0(s8)
	add	a0, s7, s0
	add	a1, s6, s0
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v16, v0, fa4
	vfadd.vf	v16, v16, fa3

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5
	vfmul.vf	v18, v2, fa4
	vfadd.vf	v18, v18, fa3

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vf	v4, v4, fa5
	vfmul.vf	v20, v4, fa4
	vfadd.vf	v20, v20, fa3

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vf	v6, v6, fa5
	vfmul.vf	v22, v6, fa4
	vfadd.vf	v22, v22, fa3

	#NO_APP
	#APP
	vfsub.vf	v8, v8, fa1
	vfmul.vf	v8, v8, fa5
	vfmul.vf	v24, v8, fa4
	vfadd.vf	v24, v24, fa3

	#NO_APP
	#APP
	vfsub.vf	v10, v10, fa1
	vfmul.vf	v10, v10, fa5
	vfmul.vf	v26, v10, fa4
	vfadd.vf	v26, v26, fa3

	#NO_APP
	#APP
	vfsub.vf	v12, v12, fa1
	vfmul.vf	v12, v12, fa5
	vfmul.vf	v28, v12, fa4
	vfadd.vf	v28, v28, fa3

	#NO_APP
	#APP
	vfsub.vf	v14, v14, fa1
	vfmul.vf	v14, v14, fa5
	vfmul.vf	v30, v14, fa4
	vfadd.vf	v30, v30, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, t5, s0
	#APP
	vse32.v	v16, (a1)

	#NO_APP
	add	a1, t6, s0
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vse32.v	v18, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vse32.v	v4, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vse32.v	v20, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vse32.v	v6, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vse32.v	v22, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vse32.v	v8, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vse32.v	v24, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vse32.v	v10, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vse32.v	v26, (a1)

	#NO_APP
	add	a1, a1, a5
	#APP
	vse32.v	v12, (a0)

	#NO_APP
	add	a0, a0, a5
	#APP
	vse32.v	v28, (a1)

	#NO_APP
	#APP
	vse32.v	v14, (a0)

	#NO_APP
	add	a1, a1, a5
	#APP
	vse32.v	v30, (a1)

	#NO_APP
	add	a3, a3, s1
	add	a0, s1, a3
	add	s0, s0, a6
	bltu	a0, s5, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_27 Depth=2
	li	a0, 1023
	bltu	a0, a3, .LBB0_26
.LBB0_31:                               #   in Loop: Header=BB0_27 Depth=2
	slli	a0, a3, 2
	add	a4, t2, a0
	add	s0, t1, a0
	add	a0, a0, t0
.LBB0_32:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_27 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	fa4, 0(s2)
	flw	fa3, 0(s8)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5
	vfmul.vf	v2, v0, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a3, a3, s4
	add	a4, a4, a5
	add	s0, s0, a5
	add	a0, a0, a5
	bltu	a3, s10, .LBB0_32
	j	.LBB0_26
.LBB0_33:
	ld	ra, 312(sp)                     # 8-byte Folded Reload
	ld	s0, 304(sp)                     # 8-byte Folded Reload
	ld	s1, 296(sp)                     # 8-byte Folded Reload
	ld	s2, 288(sp)                     # 8-byte Folded Reload
	ld	s3, 280(sp)                     # 8-byte Folded Reload
	ld	s4, 272(sp)                     # 8-byte Folded Reload
	ld	s5, 264(sp)                     # 8-byte Folded Reload
	ld	s6, 256(sp)                     # 8-byte Folded Reload
	ld	s7, 248(sp)                     # 8-byte Folded Reload
	ld	s8, 240(sp)                     # 8-byte Folded Reload
	ld	s9, 232(sp)                     # 8-byte Folded Reload
	ld	s10, 224(sp)                    # 8-byte Folded Reload
	ld	s11, 216(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 320
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
