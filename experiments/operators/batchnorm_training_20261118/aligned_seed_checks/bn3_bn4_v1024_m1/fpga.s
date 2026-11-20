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
	.word	0x3f800400                      # float 1.00012207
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
	addi	sp, sp, -512
	sd	ra, 504(sp)                     # 8-byte Folded Spill
	sd	s0, 496(sp)                     # 8-byte Folded Spill
	sd	s1, 488(sp)                     # 8-byte Folded Spill
	sd	s2, 480(sp)                     # 8-byte Folded Spill
	sd	s3, 472(sp)                     # 8-byte Folded Spill
	sd	s4, 464(sp)                     # 8-byte Folded Spill
	sd	s5, 456(sp)                     # 8-byte Folded Spill
	sd	s6, 448(sp)                     # 8-byte Folded Spill
	sd	s7, 440(sp)                     # 8-byte Folded Spill
	sd	s8, 432(sp)                     # 8-byte Folded Spill
	sd	s9, 424(sp)                     # 8-byte Folded Spill
	sd	s10, 416(sp)                    # 8-byte Folded Spill
	sd	s11, 408(sp)                    # 8-byte Folded Spill
	sd	a7, 136(sp)                     # 8-byte Folded Spill
	mv	s11, a5
	sd	a4, 280(sp)                     # 8-byte Folded Spill
	sd	a3, 272(sp)                     # 8-byte Folded Spill
	mv	ra, a2
	mv	s8, a0
	sd	zero, 128(sp)                   # 8-byte Folded Spill
	li	s6, 0
	li	a3, 0
	ld	a4, 536(sp)
	ld	a5, 528(sp)
	ld	t0, 520(sp)
	ld	a0, 512(sp)
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	lui	s7, 1048080
	lui	a2, 16
	li	a0, 2
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	li	s9, 256
	li	s2, 257
	lui	a7, 233472
	lui	a0, 260096
	add	s4, s8, s7
	mv	s1, a1
	add	a1, s8, a2
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	add	a1, ra, a2
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa1, a7
	lui	s10, 16
	add	a2, a2, s1
	sd	a2, 96(sp)                      # 8-byte Folded Spill
	fmv.w.x	fa0, a0
	li	a0, 1
	slli	a0, a0, 11
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	sd	ra, 80(sp)                      # 8-byte Folded Spill
	sd	a4, 288(sp)                     # 8-byte Folded Spill
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	sd	a6, 24(sp)                      # 8-byte Folded Spill
	sd	a6, 160(sp)                     # 8-byte Folded Spill
	sd	t0, 192(sp)                     # 8-byte Folded Spill
	sd	t0, 56(sp)                      # 8-byte Folded Spill
	mv	a2, s11
	mv	t2, s8
	sd	s11, 184(sp)                    # 8-byte Folded Spill
	sd	ra, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 168(sp)                     # 8-byte Folded Spill
	sd	s8, 320(sp)                     # 8-byte Folded Spill
	sd	s4, 312(sp)                     # 8-byte Folded Spill
	fsw	fa1, 12(sp)                     # 4-byte Folded Spill
	fsw	fa0, 180(sp)                    # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	s6, 152(sp)                     # 8-byte Folded Reload
	addi	s6, s6, 2
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 2
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	add	t2, t2, a1
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 8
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
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	slli	a0, a3, 3
	addi	a7, a0, 8
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	add	a2, a2, a7
	sd	a2, 400(sp)                     # 8-byte Folded Spill
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	add	a2, a2, a7
	sd	a2, 376(sp)                     # 8-byte Folded Spill
	add	a7, a7, s11
	sw	zero, 0(a0)
	sw	zero, 4(a0)
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	#APP
	vsetvli	s5, s9, e32, m1, ta, ma
	#NO_APP
	slli	a5, s5, 3
	slli	a6, s5, 4
	slli	s0, s5, 2
	li	a0, 20
	mul	t1, s5, a0
	slli	t3, s5, 5
	sub	t4, a6, s0
	sub	t6, t3, a5
	sub	s3, t3, s0
	add	t0, t2, t3
	sd	t2, 144(sp)                     # 8-byte Folded Spill
	sd	s6, 152(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	addi	s6, s6, 1
	addi	t2, t2, 1024
	fsw	fa5, 0(t5)
	addi	t0, t0, 1024
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	beq	s6, a0, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	t5, s6, 2
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	flw	fa5, 0(t5)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	a0, 0
	bgeu	a5, s2, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	mv	s4, t0
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	a0, a0, 1
	add	s4, s4, s10
	li	a1, 32
	beq	a0, a1, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a1, 0
	li	a2, 0
	mv	a4, s4
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a3, a4
	slli	a4, a0, 16
	slli	s1, s6, 10
	slli	a2, a2, 2
	add	a4, a4, s8
	add	a2, a2, s1
	add	a2, a2, a4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a4, a2, s0
	add	s1, a2, a5
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	add	a4, a2, t4
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, a2, a6
	#APP
	vle32.v	v3, (a4)

	#NO_APP
	add	a4, a2, t1
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	s1, a2, t6
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	a2, a2, s3
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	add	a1, a1, a5
	add	s1, a5, a1
	add	a4, a3, t3
	mv	a2, a1
	bltu	s1, s2, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a2, 255
	bltu	a2, a1, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, s5
	add	a3, a3, s0
	bltu	a1, s9, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	mv	a1, t2
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a2, 0
	mv	a3, a1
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
	add	a2, a2, s5
	add	a3, a3, s0
	bltu	a2, s9, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a0, a0, 1
	add	a1, a1, s10
	li	a2, 32
	bne	a0, a2, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	mv	a1, a2
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa1
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a7, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	mv	a1, a2
	ld	s4, 152(sp)                     # 8-byte Folded Reload
	ld	t0, 144(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	flw	fa4, 0(a1)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a2)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a2)
	addi	a1, a1, 4
	fmul.s	fa5, fa5, fa3
	fmul.s	fa4, fa4, fa2
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a1, a7, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	a7, t0, t3
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	addi	s4, s4, 1
	addi	t0, t0, 1024
	fsw	fa5, 0(t2)
	addi	a7, a7, 1024
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	beq	s4, a0, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	s1, s4, 2
	add	t2, ra, s1
	flw	fa5, 0(t2)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	add	s1, s1, s11
	bgeu	a5, s2, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s6, 31
	mv	t5, a7
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s6, s6, 1
	add	t5, t5, s10
	li	a0, 63
	beq	s6, a0, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	a0, 0
	li	a4, 0
	mv	a1, t5
	ld	s7, 312(sp)                     # 8-byte Folded Reload
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a3, s6, 16
	slli	a2, s4, 10
	slli	a4, a4, 2
	add	a3, a3, s7
	add	a2, a2, a4
	add	a2, a2, a3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a3, a2, s0
	add	a4, a2, a5
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, a2, t4
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	flw	fa5, 0(s1)
	mv	a3, a1
	add	a1, a2, a6
	add	a4, a2, t1
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa5
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a2, t6
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa5
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a2, a2, s3
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa5
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa5
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	add	a0, a0, a5
	add	a2, a5, a0
	add	a1, a3, t3
	mv	a4, a0
	bltu	a2, s2, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	a1, 255
	bltu	a1, a0, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a0, a0, s5
	add	a3, a3, s0
	bltu	a0, s9, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a0, 31
	mv	a1, t0
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a2, 0
	mv	a3, a1
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a2, a2, s5
	add	a3, a3, s0
	bltu	a2, s9, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a0, a0, 1
	add	a1, a1, s10
	li	a2, 63
	bne	a0, a2, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	fsw	fa2, 384(sp)                    # 4-byte Folded Spill
	fsw	fa3, 392(sp)                    # 4-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	ld	a2, 400(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	fmul.s	fa5, fa5, fa1
	fsw	fa5, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, a2, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s0, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	ld	s3, 376(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 180(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s3, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	s7, s9, e32, m1, ta, ma
	#NO_APP
	slli	t1, s7, 3
	slli	t3, s7, 2
	slli	s3, s7, 5
	add	s4, s8, t3
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	add	t4, ra, t3
	ld	t6, 168(sp)                     # 8-byte Folded Reload
	add	t6, t6, t3
	ld	a6, 88(sp)                      # 8-byte Folded Reload
	ld	t0, 80(sp)                      # 8-byte Folded Reload
	ld	t5, 144(sp)                     # 8-byte Folded Reload
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	ld	s5, 152(sp)                     # 8-byte Folded Reload
	flw	fa1, 392(sp)                    # 4-byte Folded Reload
	flw	ft0, 384(sp)                    # 4-byte Folded Reload
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	addi	s5, s5, 1
	addi	a7, a7, 1024
	addi	t5, t5, 1024
	addi	t0, t0, 1024
	addi	a6, a6, 1024
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	beq	s5, a0, .LBB0_44
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_43 Depth 3
	slli	s10, s5, 2
	li	s1, 0
	bltu	s9, t1, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	add	s6, s11, s10
	ld	t2, 288(sp)                     # 8-byte Folded Reload
	add	t2, t2, s10
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	add	a0, a0, s10
	ld	a2, 280(sp)                     # 8-byte Folded Reload
	add	a2, a2, s10
	mv	a3, a7
	ld	a1, 168(sp)                     # 8-byte Folded Reload
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a5, s8, a3
	add	a4, s4, a3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	add	a5, a4, t3
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	add	a4, a5, t3
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	#APP
	vle32.v	v3, (a4)

	#NO_APP
	flw	fa5, 0(s6)
	flw	fa4, 0(t2)
	add	a5, ra, a3
	add	s0, t4, a3
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa5
	vfmul.vf	v1, v1, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	#APP
	vse32.v	v1, (s0)

	#NO_APP
	flw	fa3, 0(a0)
	flw	fa2, 0(a2)
	add	a5, a1, a3
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, t6, a3
	add	s0, s0, t3
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, a5, t3
	add	a4, a4, t3
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a4, a4, t3
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa5
	vfmul.vf	v3, v3, fa4

	#NO_APP
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	add	s0, s0, t3
	#APP
	vse32.v	v3, (s0)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa2

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, a5, t3
	add	s0, s0, t3
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	a5, a5, t3
	add	a4, a4, t3
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a4, a4, t3
	#APP
	vle32.v	v3, (a4)

	#NO_APP
	add	a4, s0, t3
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa5
	vfmul.vf	v1, v1, fa4

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	add	s0, a5, t3
	#APP
	vse32.v	v1, (a4)

	#NO_APP
	add	a4, a4, t3
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s0, t3
	#APP
	vse32.v	v1, (s0)

	#NO_APP
	add	s0, a4, t3
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa5
	vfmul.vf	v3, v3, fa4

	#NO_APP
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	#APP
	vse32.v	v3, (s0)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa2

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, a5, t3
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	s1, s1, t1
	add	a4, t1, s1
	add	a3, a3, s3
	bltu	a4, s2, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	a0, 255
	bltu	a0, s1, .LBB0_37
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	add	a0, s11, s10
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	add	a2, a2, s10
	ld	a4, 272(sp)                     # 8-byte Folded Reload
	add	a4, a4, s10
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	add	t2, a1, s10
	slli	a3, s1, 2
	add	a5, t5, a3
	add	s0, t0, a3
	add	a3, a3, a6
.LBB0_43:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa5, 0(a0)
	flw	fa4, 0(a2)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	flw	fa5, 0(a4)
	flw	fa4, 0(t2)
	#APP
	vfmul.vf	v0, v0, fa5
	vfadd.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	s1, s1, s7
	add	a5, a5, t3
	add	s0, s0, t3
	add	a3, a3, t3
	bltu	s1, s9, .LBB0_43
	j	.LBB0_37
.LBB0_44:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	ld	a1, 400(sp)                     # 8-byte Folded Reload
.LBB0_45:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa5, 0(a0)
	flw	fa4, 0(a2)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a3)
	addi	a2, a2, 4
	fmul.s	fa5, fa5, fa1
	fmul.s	fa4, fa4, fa3
	fmul.s	fa4, fa4, ft0
	fadd.s	fa5, fa5, fa4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a2, a1, .LBB0_45
# %bb.46:                               #   in Loop: Header=BB0_2 Depth=1
	ld	t2, 96(sp)                      # 8-byte Folded Reload
	add	s6, t2, t3
	ld	t4, 104(sp)                     # 8-byte Folded Reload
	add	t5, t4, t3
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a5, a0, t3
	add	a2, t2, s3
	add	a1, t4, s3
	add	a3, a0, s3
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	flw	fa1, 12(sp)                     # 4-byte Folded Reload
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=2
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 1024
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	ld	t4, 208(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t2, 216(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1024
	ld	s6, 264(sp)                     # 8-byte Folded Reload
	addi	s6, s6, 1024
	ld	t5, 256(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	a5, 248(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1024
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	ld	a3, 224(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1024
	ld	s11, 184(sp)                    # 8-byte Folded Reload
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	beq	s1, a0, .LBB0_1
.LBB0_48:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	slli	a7, s1, 2
	add	s11, s11, a7
	ld	a6, 288(sp)                     # 8-byte Folded Reload
	add	a6, a6, a7
	ld	s1, 272(sp)                     # 8-byte Folded Reload
	add	s1, s1, a7
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a7, a7, a0
	sd	s6, 264(sp)                     # 8-byte Folded Spill
	sd	t5, 256(sp)                     # 8-byte Folded Spill
	sd	a5, 248(sp)                     # 8-byte Folded Spill
	sd	a2, 240(sp)                     # 8-byte Folded Spill
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	sd	a3, 224(sp)                     # 8-byte Folded Spill
	sd	t2, 216(sp)                     # 8-byte Folded Spill
	sd	t4, 208(sp)                     # 8-byte Folded Spill
	bgeu	t1, s2, .LBB0_55
# %bb.49:                               #   in Loop: Header=BB0_48 Depth=2
	li	a4, 63
	ld	t6, 296(sp)                     # 8-byte Folded Reload
	mv	s0, a5
	j	.LBB0_51
.LBB0_50:                               #   in Loop: Header=BB0_51 Depth=3
	ld	a4, 400(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	lui	a0, 16
	ld	s6, 328(sp)                     # 8-byte Folded Reload
	add	s6, s6, a0
	ld	t2, 336(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	ld	t5, 344(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t4, 352(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s0, 360(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	t6, 368(sp)                     # 8-byte Folded Reload
	add	t6, t6, a0
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	lui	s10, 16
	ld	a3, 392(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	s8, 320(sp)                     # 8-byte Folded Reload
	li	a0, 94
	beq	a4, a0, .LBB0_47
.LBB0_51:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a4, 400(sp)                     # 8-byte Folded Spill
	li	a0, 0
	sd	a3, 392(sp)                     # 8-byte Folded Spill
	mv	a5, a3
	sd	a1, 384(sp)                     # 8-byte Folded Spill
	mv	a4, a1
	sd	a2, 376(sp)                     # 8-byte Folded Spill
	sd	t6, 368(sp)                     # 8-byte Folded Spill
	sd	s0, 360(sp)                     # 8-byte Folded Spill
	mv	t0, s0
	sd	t4, 352(sp)                     # 8-byte Folded Spill
	mv	a3, t4
	sd	t5, 344(sp)                     # 8-byte Folded Spill
	mv	s8, t5
	sd	t2, 336(sp)                     # 8-byte Folded Spill
	sd	s6, 328(sp)                     # 8-byte Folded Spill
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t6)

	#NO_APP
	add	a1, t0, t3
	#APP
	vle32.v	v1, (t0)

	#NO_APP
	add	s4, a1, t3
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	#APP
	vle32.v	v3, (s4)

	#NO_APP
	flw	fa5, 0(s11)
	flw	fa4, 0(a6)
	mv	t5, a2
	mv	t4, a4
	mv	s5, a5
	add	ra, s8, t3
	add	s10, s6, t3
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa5
	vfmul.vf	v1, v1, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	#APP
	vse32.v	v1, (s8)

	#NO_APP
	flw	fa3, 0(s1)
	flw	fa2, 0(a7)
	add	a0, a0, t1
	add	a1, ra, t3
	add	s4, s4, t3
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa2

	#NO_APP
	#APP
	vse32.v	v0, (t2)

	#NO_APP
	#APP
	vse32.v	v1, (s6)

	#NO_APP
	#APP
	vle32.v	v0, (s4)

	#NO_APP
	add	s4, s4, t3
	#APP
	vle32.v	v1, (s4)

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa5
	vfmul.vf	v3, v3, fa4

	#NO_APP
	#APP
	vse32.v	v2, (ra)

	#NO_APP
	add	a2, s10, t3
	#APP
	vse32.v	v3, (a1)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa2

	#NO_APP
	#APP
	vse32.v	v2, (s10)

	#NO_APP
	add	s0, t1, a0
	add	t0, t0, s3
	add	a1, a1, t3
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, a2, t3
	add	s4, s4, t3
	#APP
	vle32.v	v2, (s4)

	#NO_APP
	add	s4, s4, t3
	#APP
	vle32.v	v3, (s4)

	#NO_APP
	add	a4, a1, t3
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa5
	vfmul.vf	v1, v1, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a1, a2, t3
	#APP
	vse32.v	v1, (a4)

	#NO_APP
	add	a4, a4, t3
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa3
	vfadd.vf	v1, v1, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, a1, t3
	#APP
	vse32.v	v1, (a1)

	#NO_APP
	add	a1, a4, t3
	#APP
	vfsub.vf	v2, v2, fa5
	vfmul.vf	v2, v2, fa4

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa5
	vfmul.vf	v3, v3, fa4

	#NO_APP
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	add	a4, a2, t3
	add	a3, a3, s3
	add	s8, s8, s3
	add	t2, t2, s3
	add	s6, s6, s3
	#APP
	vse32.v	v3, (a1)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa3
	vfadd.vf	v2, v2, fa2

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa3
	vfadd.vf	v3, v3, fa2

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	#APP
	vse32.v	v3, (a4)

	#NO_APP
	add	t6, t6, s3
	add	a2, t5, s3
	add	a4, t4, s3
	add	a5, a5, s3
	bltu	s0, s2, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=3
	li	a1, 255
	bltu	a1, a0, .LBB0_50
.LBB0_54:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s5)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (t4)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (t5)

	#NO_APP
	add	a0, a0, s7
	add	t5, t5, t3
	add	t4, t4, t3
	add	s5, s5, t3
	bltu	a0, s9, .LBB0_54
	j	.LBB0_50
.LBB0_55:                               #   in Loop: Header=BB0_48 Depth=2
	li	t0, 63
	ld	a0, 296(sp)                     # 8-byte Folded Reload
.LBB0_56:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_57 Depth 4
	li	a3, 0
	mv	a2, t2
	mv	a4, t4
	mv	a5, a0
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa5, 0(s11)
	flw	fa4, 0(a6)
	#APP
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	flw	fa5, 0(s1)
	flw	fa4, 0(a7)
	#APP
	vfmul.vf	v0, v0, fa5
	vfadd.vf	v0, v0, fa4

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a3, a3, s7
	add	a5, a5, t3
	add	a4, a4, t3
	add	a2, a2, t3
	bltu	a3, s9, .LBB0_57
# %bb.58:                               #   in Loop: Header=BB0_56 Depth=3
	addi	t0, t0, 1
	lui	a1, 16
	add	a0, a0, a1
	add	t4, t4, a1
	lui	s10, 16
	add	t2, t2, a1
	li	a1, 94
	bne	t0, a1, .LBB0_56
	j	.LBB0_47
.LBB0_59:
	ld	ra, 504(sp)                     # 8-byte Folded Reload
	ld	s0, 496(sp)                     # 8-byte Folded Reload
	ld	s1, 488(sp)                     # 8-byte Folded Reload
	ld	s2, 480(sp)                     # 8-byte Folded Reload
	ld	s3, 472(sp)                     # 8-byte Folded Reload
	ld	s4, 464(sp)                     # 8-byte Folded Reload
	ld	s5, 456(sp)                     # 8-byte Folded Reload
	ld	s6, 448(sp)                     # 8-byte Folded Reload
	ld	s7, 440(sp)                     # 8-byte Folded Reload
	ld	s8, 432(sp)                     # 8-byte Folded Reload
	ld	s9, 424(sp)                     # 8-byte Folded Reload
	ld	s10, 416(sp)                    # 8-byte Folded Reload
	ld	s11, 408(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 512
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
