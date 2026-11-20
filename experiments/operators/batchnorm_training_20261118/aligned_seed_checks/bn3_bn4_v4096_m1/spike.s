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
	.word	0x3f800400                      # float 1.00012207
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
	addi	sp, sp, -464
	sd	ra, 456(sp)                     # 8-byte Folded Spill
	sd	s0, 448(sp)                     # 8-byte Folded Spill
	sd	s1, 440(sp)                     # 8-byte Folded Spill
	sd	s2, 432(sp)                     # 8-byte Folded Spill
	sd	s3, 424(sp)                     # 8-byte Folded Spill
	sd	s4, 416(sp)                     # 8-byte Folded Spill
	sd	s5, 408(sp)                     # 8-byte Folded Spill
	sd	s6, 400(sp)                     # 8-byte Folded Spill
	sd	s7, 392(sp)                     # 8-byte Folded Spill
	sd	s8, 384(sp)                     # 8-byte Folded Spill
	sd	s9, 376(sp)                     # 8-byte Folded Spill
	sd	s10, 368(sp)                    # 8-byte Folded Spill
	sd	s11, 360(sp)                    # 8-byte Folded Spill
	sd	a7, 120(sp)                     # 8-byte Folded Spill
	sd	a4, 240(sp)                     # 8-byte Folded Spill
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	mv	s6, a2
	mv	s11, a1
	mv	ra, a0
	li	s1, 0
	li	a7, 0
	li	a3, 0
	ld	a4, 488(sp)
	ld	s7, 480(sp)
	ld	a2, 472(sp)
	ld	a0, 464(sp)
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	lui	a0, 1048080
	lui	s0, 16
	li	a1, 2
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	li	s10, 256
	li	s9, 257
	lui	t0, 233472
	lui	a1, 260096
	add	t2, ra, a0
	add	a0, ra, s0
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	a0, s6, s0
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	lui	t1, 16
	add	s0, s0, s11
	sd	s0, 88(sp)                      # 8-byte Folded Spill
	fmv.w.x	fa5, t0
	fmv.w.x	fa4, a1
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	s11, 80(sp)                     # 8-byte Folded Spill
	sd	s6, 72(sp)                      # 8-byte Folded Spill
	sd	a4, 248(sp)                     # 8-byte Folded Spill
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a6, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 152(sp)                     # 8-byte Folded Spill
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	mv	a2, a5
	mv	t3, ra
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	sd	s6, 304(sp)                     # 8-byte Folded Spill
	sd	s11, 296(sp)                    # 8-byte Folded Spill
	sd	ra, 288(sp)                     # 8-byte Folded Spill
	sd	s7, 8(sp)                       # 8-byte Folded Spill
	sd	t2, 280(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	a7, 136(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 2
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	ld	t3, 128(sp)                     # 8-byte Folded Reload
	add	t3, t3, a1
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	add	s1, s1, a1
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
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
	ld	a5, 160(sp)                     # 8-byte Folded Reload
	ld	s7, 8(sp)                       # 8-byte Folded Reload
	li	a0, 32
	beq	a3, a0, .LBB0_59
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
                                        #     Child Loop BB0_16 Depth 2
                                        #     Child Loop BB0_18 Depth 2
                                        #     Child Loop BB0_21 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
                                        #     Child Loop BB0_33 Depth 2
                                        #     Child Loop BB0_35 Depth 2
                                        #     Child Loop BB0_38 Depth 2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_43 Depth 3
                                        #     Child Loop BB0_45 Depth 2
                                        #     Child Loop BB0_48 Depth 2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	addi	a6, a0, 8
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	add	a0, a0, s7
	ld	t6, 16(sp)                      # 8-byte Folded Reload
	add	t6, t6, a6
	ld	t0, 248(sp)                     # 8-byte Folded Reload
	add	t0, t0, a6
	add	a6, a6, a5
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	t2, s10, e32, m1, ta, ma
	#NO_APP
	slli	s2, t2, 1
	slli	a4, t2, 2
	slli	s8, t2, 3
	add	s5, t3, s8
	sd	t3, 128(sp)                     # 8-byte Folded Spill
	mv	t5, a7
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa3, v31

	#NO_APP
	addi	t5, t5, 1
	addi	t3, t3, 1024
	fsw	fa3, 0(s3)
	addi	s5, s5, 1024
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	beq	t5, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	a2, t5, 2
	ld	s3, 152(sp)                     # 8-byte Folded Reload
	add	s3, s3, a2
	flw	fa3, 0(s3)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	bgeu	s2, s9, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	a2, 0
	mv	t4, s5
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	a2, a2, 1
	add	t4, t4, t1
	li	a0, 32
	beq	a2, a0, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a3, 0
	li	a1, 0
	mv	s0, t4
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s1, s0
	slli	a0, a2, 16
	slli	s0, t5, 10
	slli	a1, a1, 2
	add	a0, a0, ra
	add	a1, a1, s0
	add	a0, a0, a1
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, a0, a4
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31

	#NO_APP
	add	a3, a3, s2
	add	a0, s2, a3
	add	s0, s1, s8
	mv	a1, a3
	bltu	a0, s9, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a0, 255
	bltu	a0, a3, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, t2
	add	s1, s1, a4
	bltu	a3, s10, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a0, 0
	mv	s1, t3
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a1, 0
	mv	a3, s1
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, t2
	add	a3, a3, a4
	bltu	a1, s10, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a0, a0, 1
	add	s1, s1, t1
	li	a1, 32
	bne	a0, a1, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	mv	a1, a2
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa3, 0(a0)
	fmul.s	fa3, fa3, fa5
	fsw	fa3, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	mv	a1, a2
	ld	s5, 128(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
.Lpcrel_hi0:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	flw	fa0, 0(a1)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a3)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a3)
	addi	a1, a1, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a0)
	addi	a0, a0, 4
	bne	a1, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	t5, s5, s8
	mv	t4, a7
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	addi	t4, t4, 1
	addi	s5, s5, 1024
	fsw	fa1, 0(a6)
	addi	t5, t5, 1024
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	beq	t4, a0, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	a0, t4, 2
	add	a6, s7, a0
	flw	fa1, 0(a6)
	#APP
	vfmv.s.f	v31, fa1

	#NO_APP
	add	a0, a0, a5
	bgeu	s2, s9, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s3, 31
	mv	t3, t5
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s3, s3, 1
	add	t3, t3, t1
	li	a1, 63
	beq	s3, a1, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	s0, 0
	li	a3, 0
	mv	s1, t3
	ld	s4, 280(sp)                     # 8-byte Folded Reload
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a1, s3, 16
	slli	a2, t4, 10
	slli	a3, a3, 2
	add	a1, a1, s4
	add	a2, a2, a3
	add	a1, a1, a2
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a1, a4
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	flw	fa1, 0(a0)
	mv	a1, s1
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31

	#NO_APP
	add	s0, s0, s2
	add	a2, s2, s0
	add	s1, s1, s8
	mv	a3, s0
	bltu	a2, s9, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	a2, 255
	bltu	a2, s0, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s0, s0, t2
	add	a1, a1, a4
	bltu	s0, s10, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a2, 31
	mv	a1, s5
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	s1, 0
	mv	a3, a1
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa1, 0(a0)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	s1, s1, t2
	add	a3, a3, a4
	bltu	s1, s10, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a2, a2, 1
	add	a1, a1, t1
	li	a3, 63
	bne	a2, a3, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	ld	a1, 144(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	fmul.s	fa1, fa1, fa5
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, t6, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	sd	a7, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	ld	a3, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 40(sp)                      # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_2)
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a2)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa4, fa1
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, t0, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	s7, s10, e32, m1, ta, ma
	#NO_APP
	slli	s4, s7, 1
	slli	a6, s7, 3
	slli	a4, s7, 2
	add	t5, ra, a4
	add	s2, s6, a4
	add	t1, s11, a4
	ld	a7, 80(sp)                      # 8-byte Folded Reload
	ld	t2, 72(sp)                      # 8-byte Folded Reload
	mv	t0, a3
	ld	t3, 136(sp)                     # 8-byte Folded Reload
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	addi	t3, t3, 1
	addi	s3, s3, 1024
	addi	t0, t0, 1024
	addi	t2, t2, 1024
	addi	a7, a7, 1024
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	beq	t3, a0, .LBB0_44
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_43 Depth 3
	slli	t4, t3, 2
	li	s1, 0
	bltu	s10, s4, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	add	s5, a5, t4
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	add	s0, s0, t4
	mv	a2, s3
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a3, ra, a2
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a3, t5, a2
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	flw	fa1, 0(s5)
	flw	fa0, 0(a0)
	add	a3, s6, a2
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	flw	ft0, 0(a1)
	flw	ft1, 0(s0)
	add	a3, s11, a2
	#APP
	vfmul.vf	v0, v0, ft0
	vfadd.vf	v0, v0, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a3, s2, a2
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v1, (a3)

	#NO_APP
	#APP
	vfmul.vf	v1, v1, ft0
	vfadd.vf	v1, v1, ft1

	#NO_APP
	add	a3, t1, a2
	#APP
	vse32.v	v1, (a3)

	#NO_APP
	add	s1, s1, s4
	add	a3, s4, s1
	add	a2, a2, a6
	bltu	a3, s9, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	a0, 255
	bltu	a0, s1, .LBB0_37
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	add	s5, a5, t4
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	add	a2, a2, t4
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	slli	a3, s1, 2
	add	a0, t0, a3
	add	s0, t2, a3
	add	a3, a3, a7
.LBB0_43:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	flw	fa1, 0(s5)
	flw	fa0, 0(a1)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	flw	fa1, 0(a2)
	flw	fa0, 0(t4)
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	s1, s1, s7
	add	a0, a0, a4
	add	s0, s0, a4
	add	a3, a3, a4
	bltu	s1, s10, .LBB0_43
	j	.LBB0_37
.LBB0_44:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	ld	a1, 144(sp)                     # 8-byte Folded Reload
.LBB0_45:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a0)
	flw	fa0, 0(a1)
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	ft0, %pcrel_lo(.Lpcrel_hi3)(a2)
	addi	a1, a1, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, ft0
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a0)
	addi	a0, a0, 4
	bne	a1, t6, .LBB0_45
# %bb.46:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	add	a7, a5, a4
	ld	t0, 96(sp)                      # 8-byte Folded Reload
	add	t3, t0, a4
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	s0, a0, a4
	add	a2, a5, a6
	add	a1, t0, a6
	add	s1, a0, a6
	sd	t0, 264(sp)                     # 8-byte Folded Spill
	mv	t0, a5
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a5, 136(sp)                     # 8-byte Folded Reload
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=2
	ld	a5, 168(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	t0, 176(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 1024
	ld	a7, 224(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 1024
	ld	t3, 216(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 1024
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1024
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	beq	a5, a0, .LBB0_1
.LBB0_48:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a5, 168(sp)                     # 8-byte Folded Spill
	slli	s5, a5, 2
	ld	a5, 160(sp)                     # 8-byte Folded Reload
	add	a5, a5, s5
	ld	t6, 248(sp)                     # 8-byte Folded Reload
	add	t6, t6, s5
	ld	s2, 232(sp)                     # 8-byte Folded Reload
	add	s2, s2, s5
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	sd	a7, 224(sp)                     # 8-byte Folded Spill
	sd	t3, 216(sp)                     # 8-byte Folded Spill
	sd	s0, 208(sp)                     # 8-byte Folded Spill
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	sd	s1, 184(sp)                     # 8-byte Folded Spill
	sd	t0, 176(sp)                     # 8-byte Folded Spill
	bgeu	s4, s9, .LBB0_55
# %bb.49:                               #   in Loop: Header=BB0_48 Depth=2
	li	a3, 63
	mv	a0, a2
	ld	t4, 256(sp)                     # 8-byte Folded Reload
	mv	t5, s0
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	mv	s0, t3
	j	.LBB0_51
.LBB0_50:                               #   in Loop: Header=BB0_51 Depth=3
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1
	lui	a2, 16
	add	a7, a7, a2
	add	t0, s0, a2
	add	s0, a1, a2
	add	s3, a0, a2
	ld	t5, 312(sp)                     # 8-byte Folded Reload
	add	t5, t5, a2
	ld	t4, 320(sp)                     # 8-byte Folded Reload
	add	t4, t4, a2
	ld	a0, 328(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a1, 336(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	lui	t1, 16
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	ld	s6, 304(sp)                     # 8-byte Folded Reload
	ld	s11, 296(sp)                    # 8-byte Folded Reload
	ld	ra, 288(sp)                     # 8-byte Folded Reload
	li	a2, 94
	beq	a3, a2, .LBB0_47
.LBB0_51:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a3, 352(sp)                     # 8-byte Folded Spill
	li	s8, 0
	sd	s1, 344(sp)                     # 8-byte Folded Spill
	mv	t2, s1
	sd	a1, 336(sp)                     # 8-byte Folded Spill
	mv	s6, a1
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	mv	t1, a0
	sd	t4, 320(sp)                     # 8-byte Folded Spill
	mv	t3, t4
	sd	t5, 312(sp)                     # 8-byte Folded Spill
	mv	s1, t5
	mv	a0, s3
	mv	t5, s3
	mv	a1, s0
	mv	s3, s0
	mv	s0, t0
	mv	t4, t0
	mv	s11, a7
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t3)

	#NO_APP
	#APP
	vle32.v	v1, (s1)

	#NO_APP
	flw	fa3, 0(a5)
	flw	fa2, 0(t6)
	mv	t0, t1
	mv	a2, s6
	mv	a3, t2
	add	s8, s8, s4
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (t5)

	#NO_APP
	flw	fa1, 0(s2)
	flw	fa0, 0(s5)
	add	ra, s4, s8
	add	s1, s1, a6
	add	t5, t5, a6
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (t4)

	#NO_APP
	add	t4, t4, a6
	#APP
	vfsub.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa2

	#NO_APP
	#APP
	vse32.v	v1, (s3)

	#NO_APP
	add	s3, s3, a6
	#APP
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v1, (s11)

	#NO_APP
	add	s11, s11, a6
	add	t3, t3, a6
	add	t1, t1, a6
	add	s6, s6, a6
	add	t2, t2, a6
	bltu	ra, s9, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=3
	li	s1, 255
	bltu	s1, s8, .LBB0_50
.LBB0_54:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (t0)

	#NO_APP
	add	s8, s8, s7
	add	t0, t0, a4
	add	a2, a2, a4
	add	a3, a3, a4
	bltu	s8, s10, .LBB0_54
	j	.LBB0_50
.LBB0_55:                               #   in Loop: Header=BB0_48 Depth=2
	li	a7, 63
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	ld	s0, 256(sp)                     # 8-byte Folded Reload
.LBB0_56:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_57 Depth 4
	li	s1, 0
	mv	a1, t0
	mv	a2, a0
	mv	a3, s0
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa3, 0(a5)
	flw	fa2, 0(t6)
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	flw	fa3, 0(s2)
	flw	fa2, 0(s5)
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	s1, s1, s7
	add	a3, a3, a4
	add	a2, a2, a4
	add	a1, a1, a4
	bltu	s1, s10, .LBB0_57
# %bb.58:                               #   in Loop: Header=BB0_56 Depth=3
	addi	a7, a7, 1
	lui	a1, 16
	add	s0, s0, a1
	add	a0, a0, a1
	lui	t1, 16
	add	t0, t0, a1
	li	a1, 94
	bne	a7, a1, .LBB0_56
	j	.LBB0_47
.LBB0_59:
	ld	ra, 456(sp)                     # 8-byte Folded Reload
	ld	s0, 448(sp)                     # 8-byte Folded Reload
	ld	s1, 440(sp)                     # 8-byte Folded Reload
	ld	s2, 432(sp)                     # 8-byte Folded Reload
	ld	s3, 424(sp)                     # 8-byte Folded Reload
	ld	s4, 416(sp)                     # 8-byte Folded Reload
	ld	s5, 408(sp)                     # 8-byte Folded Reload
	ld	s6, 400(sp)                     # 8-byte Folded Reload
	ld	s7, 392(sp)                     # 8-byte Folded Reload
	ld	s8, 384(sp)                     # 8-byte Folded Reload
	ld	s9, 376(sp)                     # 8-byte Folded Reload
	ld	s10, 368(sp)                    # 8-byte Folded Reload
	ld	s11, 360(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 464
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
