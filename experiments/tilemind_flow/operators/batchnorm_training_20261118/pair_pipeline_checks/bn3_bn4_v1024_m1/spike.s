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
	addi	sp, sp, -480
	sd	ra, 472(sp)                     # 8-byte Folded Spill
	sd	s0, 464(sp)                     # 8-byte Folded Spill
	sd	s1, 456(sp)                     # 8-byte Folded Spill
	sd	s2, 448(sp)                     # 8-byte Folded Spill
	sd	s3, 440(sp)                     # 8-byte Folded Spill
	sd	s4, 432(sp)                     # 8-byte Folded Spill
	sd	s5, 424(sp)                     # 8-byte Folded Spill
	sd	s6, 416(sp)                     # 8-byte Folded Spill
	sd	s7, 408(sp)                     # 8-byte Folded Spill
	sd	s8, 400(sp)                     # 8-byte Folded Spill
	sd	s9, 392(sp)                     # 8-byte Folded Spill
	sd	s10, 384(sp)                    # 8-byte Folded Spill
	sd	s11, 376(sp)                    # 8-byte Folded Spill
	sd	a7, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	sd	a3, 248(sp)                     # 8-byte Folded Spill
	mv	s11, a2
	sd	zero, 128(sp)                   # 8-byte Folded Spill
	li	s10, 0
	li	s1, 0
	ld	a7, 504(sp)
	ld	s0, 496(sp)
	ld	a3, 488(sp)
	ld	a2, 480(sp)
	sd	a2, 120(sp)                     # 8-byte Folded Spill
	lui	s8, 1048080
	lui	t2, 16
	li	a2, 2
	sd	a2, 288(sp)                     # 8-byte Folded Spill
	li	s6, 256
	li	s2, 257
	lui	t0, 233472
	lui	t1, 260096
	add	s4, a0, s8
	add	a2, a0, t2
	sd	a2, 112(sp)                     # 8-byte Folded Spill
	add	a2, s11, t2
	sd	a2, 104(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, t0
	lui	t4, 16
	add	t2, t2, a1
	sd	t2, 96(sp)                      # 8-byte Folded Spill
	fmv.w.x	fa4, t1
	li	a2, 1
	slli	a2, a2, 11
	sd	a2, 0(sp)                       # 8-byte Folded Spill
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	sd	s11, 80(sp)                     # 8-byte Folded Spill
	sd	a7, 256(sp)                     # 8-byte Folded Spill
	sd	a7, 72(sp)                      # 8-byte Folded Spill
	sd	s0, 64(sp)                      # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a6, 160(sp)                     # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	sd	a5, 280(sp)                     # 8-byte Folded Spill
	mv	ra, a0
	sd	s11, 8(sp)                      # 8-byte Folded Spill
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	sd	s4, 296(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	s10, 152(sp)                    # 8-byte Folded Reload
	addi	s10, s10, 2
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	ld	a2, 0(sp)                       # 8-byte Folded Reload
	ld	ra, 144(sp)                     # 8-byte Folded Reload
	add	ra, ra, a2
	ld	a5, 48(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 8
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	a1, a1, a2
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	li	a1, 32
	beq	s1, a1, .LBB0_59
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
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	slli	a1, s1, 3
	addi	t1, a1, 8
	add	a2, a3, a1
	add	a1, a1, s0
	ld	t6, 16(sp)                      # 8-byte Folded Reload
	add	t6, t6, t1
	sd	t6, 368(sp)                     # 8-byte Folded Spill
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	ld	t0, 256(sp)                     # 8-byte Folded Reload
	add	t0, t0, t1
	ld	a3, 280(sp)                     # 8-byte Folded Reload
	add	t1, t1, a3
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	sw	zero, 0(a2)
	sw	zero, 4(a2)
	#APP
	vsetvli	s7, s6, e32, m1, ta, ma
	#NO_APP
	slli	s0, s7, 3
	slli	a6, s7, 4
	slli	a5, s7, 2
	li	a1, 20
	mul	s8, s7, a1
	slli	t3, s7, 5
	sub	t5, a6, a5
	sub	s3, t3, s0
	sub	s5, t3, a5
	add	t2, ra, t3
	sd	ra, 144(sp)                     # 8-byte Folded Spill
	sd	s10, 152(sp)                    # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa3, v31

	#NO_APP
	addi	s10, s10, 1
	addi	ra, ra, 1024
	fsw	fa3, 0(s4)
	addi	t2, t2, 1024
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	beq	s10, a1, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	s4, s10, 2
	add	s4, s4, t6
	flw	fa3, 0(s4)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	bgeu	s0, s2, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s11, 0
	mv	s9, t2
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s11, s11, 1
	add	s9, s9, t4
	li	a1, 32
	beq	s11, a1, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a1, 0
	li	a4, 0
	mv	a3, s9
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s1, a3
	slli	a3, s11, 16
	slli	a2, s10, 10
	slli	a4, a4, 2
	add	a3, a3, a0
	add	a2, a2, a4
	add	a2, a2, a3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a3, a2, a5
	add	a4, a2, s0
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, a2, t5
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a4, a2, a6
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	add	a3, a2, s8
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a4, a2, s3
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a2, a2, s5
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
	add	a1, a1, s0
	add	a2, s0, a1
	add	a3, s1, t3
	mv	a4, a1
	bltu	a2, s2, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a2, 255
	bltu	a2, a1, .LBB0_6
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
	add	a1, a1, s7
	add	s1, s1, a5
	bltu	a1, s6, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a1, 0
	mv	a2, ra
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a3, 0
	mv	a4, a2
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s7
	add	a4, a4, a5
	bltu	a3, s6, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a1, a1, 1
	add	a2, a2, t4
	li	a3, 32
	bne	a1, a3, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	ld	a3, 48(sp)                      # 8-byte Folded Reload
	mv	a2, a3
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa3, 0(a1)
	fmul.s	fa3, fa3, fa5
	fsw	fa3, 0(a2)
	addi	a2, a2, 4
	addi	a1, a1, 4
	bne	a2, t1, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	mv	a2, a3
	ld	t6, 40(sp)                      # 8-byte Folded Reload
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	ld	s9, 152(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
.Lpcrel_hi0:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	flw	fa0, 0(a2)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a3)
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a3)
	addi	a2, a2, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	bne	a2, t1, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	t1, t2, t3
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	addi	s9, s9, 1
	addi	t2, t2, 1024
	fsw	fa1, 0(ra)
	addi	t1, t1, 1024
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	beq	s9, a1, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	s1, s9, 2
	add	ra, t6, s1
	flw	fa1, 0(ra)
	#APP
	vfmv.s.f	v31, fa1

	#NO_APP
	ld	s11, 280(sp)                    # 8-byte Folded Reload
	add	s11, s11, s1
	bgeu	s0, s2, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s10, 31
	mv	s4, t1
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s10, s10, 1
	add	s4, s4, t4
	li	a1, 63
	beq	s10, a1, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	a4, 0
	li	a2, 0
	mv	a1, s4
	ld	a7, 296(sp)                     # 8-byte Folded Reload
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a3, s10, 16
	slli	s1, s9, 10
	slli	a2, a2, 2
	add	a3, a3, a7
	add	a2, a2, s1
	add	a2, a2, a3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a3, a2, a5
	add	s1, a2, s0
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, a2, t5
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	flw	fa1, 0(s11)
	mv	a3, a1
	add	a1, a2, a6
	add	s1, a2, s8
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a2, s3
	#APP
	vle32.v	v1, (s1)

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a2, a2, s5
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	add	a4, a4, s0
	add	s1, s0, a4
	add	a1, a3, t3
	mv	a2, a4
	bltu	s1, s2, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	a1, 255
	bltu	a1, a4, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, s7
	add	a3, a3, a5
	bltu	a4, s6, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a1, 31
	mv	a2, t2
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a3, 0
	mv	a4, a2
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	fa1, 0(s11)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, s7
	add	a4, a4, a5
	bltu	a3, s6, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a1, a1, 1
	add	a2, a2, t4
	li	a3, 63
	bne	a1, a3, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	ld	a3, 368(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
	fmul.s	fa1, fa1, fa5
	fsw	fa1, 0(a2)
	addi	a2, a2, 4
	addi	a1, a1, 4
	bne	a2, a3, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	ld	a2, 72(sp)                      # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s11, 8(sp)                      # 8-byte Folded Reload
	ld	s5, 168(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(.LCPI0_2)
	fld	fa0, %pcrel_lo(.Lpcrel_hi2)(a3)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa0
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa4, fa1
	fsw	fa1, 0(a2)
	addi	a2, a2, 4
	addi	a1, a1, 4
	bne	a2, t0, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	t1, s6, e32, m1, ta, ma
	#NO_APP
	slli	ra, t1, 3
	slli	a7, t1, 2
	slli	t0, t1, 5
	add	s3, a0, a7
	add	s4, s11, a7
	add	s5, s5, a7
	ld	s7, 88(sp)                      # 8-byte Folded Reload
	ld	t2, 80(sp)                      # 8-byte Folded Reload
	ld	t3, 144(sp)                     # 8-byte Folded Reload
	ld	a6, 128(sp)                     # 8-byte Folded Reload
	ld	t5, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	addi	t5, t5, 1
	addi	a6, a6, 1024
	addi	t3, t3, 1024
	addi	t2, t2, 1024
	addi	s7, s7, 1024
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	beq	t5, a1, .LBB0_44
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_43 Depth 3
	slli	t4, t5, 2
	li	a4, 0
	bltu	s6, ra, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	ld	s9, 280(sp)                     # 8-byte Folded Reload
	add	s9, s9, t4
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	add	s10, s10, t4
	ld	a5, 248(sp)                     # 8-byte Folded Reload
	add	a5, a5, t4
	add	a1, s8, t4
	mv	a3, a6
	ld	t6, 168(sp)                     # 8-byte Folded Reload
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s1, a0, a3
	add	a2, s3, a3
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	s1, a2, a7
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s1, a7
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	flw	fa1, 0(s9)
	flw	fa0, 0(s10)
	add	s1, s11, a3
	add	s0, s4, a3
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	#APP
	vse32.v	v1, (s0)

	#NO_APP
	flw	ft0, 0(a5)
	flw	ft1, 0(a1)
	add	s1, t6, a3
	#APP
	vfmul.vf	v0, v0, ft0
	vfadd.vf	v0, v0, ft1

	#NO_APP
	#APP
	vfmul.vf	v1, v1, ft0
	vfadd.vf	v1, v1, ft1

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, s5, a3
	add	s0, s0, a7
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	add	s1, s1, a7
	add	a2, a2, a7
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, a2, a7
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa0

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa0

	#NO_APP
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	add	s0, s0, a7
	#APP
	vse32.v	v3, (s0)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, ft0
	vfadd.vf	v2, v2, ft1

	#NO_APP
	#APP
	vfmul.vf	v3, v3, ft0
	vfadd.vf	v3, v3, ft1

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s1, s1, a7
	add	s0, s0, a7
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	add	s1, s1, a7
	add	a2, a2, a7
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a2, a7
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s0, a7
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	add	s0, s1, a7
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, a2, a7
	#APP
	vfmul.vf	v0, v0, ft0
	vfadd.vf	v0, v0, ft1

	#NO_APP
	#APP
	vfmul.vf	v1, v1, ft0
	vfadd.vf	v1, v1, ft1

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, s0, a7
	#APP
	vse32.v	v1, (s0)

	#NO_APP
	add	s0, a2, a7
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa0

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	#APP
	vse32.v	v3, (s0)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, ft0
	vfadd.vf	v2, v2, ft1

	#NO_APP
	#APP
	vfmul.vf	v3, v3, ft0
	vfadd.vf	v3, v3, ft1

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s1, s1, a7
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	add	a4, a4, ra
	add	a2, ra, a4
	add	a3, a3, t0
	bltu	a2, s2, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	a1, 255
	bltu	a1, a4, .LBB0_37
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	add	a1, a1, t4
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	add	a2, a2, t4
	ld	a5, 248(sp)                     # 8-byte Folded Reload
	add	a5, a5, t4
	add	t4, t4, s8
	slli	a3, a4, 2
	add	s0, t3, a3
	add	s1, t2, a3
	add	a3, a3, s7
.LBB0_43:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	flw	fa1, 0(a1)
	flw	fa0, 0(a2)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	flw	fa1, 0(a5)
	flw	fa0, 0(t4)
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a4, a4, t1
	add	s0, s0, a7
	add	s1, s1, a7
	add	a3, a3, a7
	bltu	a4, s6, .LBB0_43
	j	.LBB0_37
.LBB0_44:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	ld	a2, 160(sp)                     # 8-byte Folded Reload
	ld	a4, 368(sp)                     # 8-byte Folded Reload
.LBB0_45:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
	flw	fa0, 0(a2)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	flw	ft0, %pcrel_lo(.Lpcrel_hi3)(a3)
	addi	a2, a2, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, ft0
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	bne	a2, a4, .LBB0_45
# %bb.46:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s3, 96(sp)                      # 8-byte Folded Reload
	add	a6, s3, a7
	ld	a4, 104(sp)                     # 8-byte Folded Reload
	add	t2, a4, a7
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	t3, a1, a7
	add	t5, s3, t0
	add	s0, a4, t0
	add	a2, a1, t0
	sd	a4, 272(sp)                     # 8-byte Folded Spill
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	ld	a5, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=2
	ld	a5, 184(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	ld	s3, 192(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	a6, 240(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 1024
	ld	t2, 232(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1024
	ld	t3, 224(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 1024
	ld	t5, 216(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 1024
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 1024
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 1024
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	beq	a5, a1, .LBB0_1
.LBB0_48:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a5, 184(sp)                     # 8-byte Folded Spill
	slli	a5, a5, 2
	ld	s10, 280(sp)                    # 8-byte Folded Reload
	add	s10, s10, a5
	ld	t6, 256(sp)                     # 8-byte Folded Reload
	add	t6, t6, a5
	ld	s8, 248(sp)                     # 8-byte Folded Reload
	add	s8, s8, a5
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	add	a5, a5, a1
	sd	a6, 240(sp)                     # 8-byte Folded Spill
	sd	t2, 232(sp)                     # 8-byte Folded Spill
	sd	t3, 224(sp)                     # 8-byte Folded Spill
	sd	t5, 216(sp)                     # 8-byte Folded Spill
	sd	s0, 208(sp)                     # 8-byte Folded Spill
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	sd	s3, 192(sp)                     # 8-byte Folded Spill
	bgeu	ra, s2, .LBB0_55
# %bb.49:                               #   in Loop: Header=BB0_48 Depth=2
	li	a3, 63
	mv	s1, s0
	ld	a4, 264(sp)                     # 8-byte Folded Reload
	mv	s5, t3
	ld	s7, 272(sp)                     # 8-byte Folded Reload
	j	.LBB0_51
.LBB0_50:                               #   in Loop: Header=BB0_51 Depth=3
	ld	a3, 368(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1
	lui	a1, 16
	add	a6, a6, a1
	ld	s3, 304(sp)                     # 8-byte Folded Reload
	add	s3, s3, a1
	ld	t2, 312(sp)                     # 8-byte Folded Reload
	add	t2, t2, a1
	ld	s7, 320(sp)                     # 8-byte Folded Reload
	add	s7, s7, a1
	ld	s5, 328(sp)                     # 8-byte Folded Reload
	add	s5, s5, a1
	ld	a4, 336(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	ld	t5, 344(sp)                     # 8-byte Folded Reload
	add	t5, t5, a1
	ld	s1, 352(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	lui	t4, 16
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	li	a1, 94
	beq	a3, a1, .LBB0_47
.LBB0_51:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a3, 368(sp)                     # 8-byte Folded Spill
	li	s9, 0
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	mv	s0, a2
	sd	s1, 352(sp)                     # 8-byte Folded Spill
	mv	a1, s1
	sd	t5, 344(sp)                     # 8-byte Folded Spill
	mv	s1, t5
	sd	a4, 336(sp)                     # 8-byte Folded Spill
	mv	t3, a4
	sd	s5, 328(sp)                     # 8-byte Folded Spill
	mv	s11, s5
	sd	s7, 320(sp)                     # 8-byte Folded Spill
	mv	t5, s7
	sd	t2, 312(sp)                     # 8-byte Folded Spill
	mv	s4, t2
	sd	s3, 304(sp)                     # 8-byte Folded Spill
	mv	t4, s3
	mv	s3, a6
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (t3)

	#NO_APP
	add	a2, s11, a7
	#APP
	vle32.v	v1, (s11)

	#NO_APP
	add	s7, a2, a7
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	#APP
	vle32.v	v3, (s7)

	#NO_APP
	flw	fa3, 0(s10)
	flw	fa2, 0(t6)
	mv	t2, s1
	mv	a3, a1
	mv	a2, s0
	add	s5, s4, a7
	add	s0, s3, a7
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa2

	#NO_APP
	#APP
	vse32.v	v0, (t5)

	#NO_APP
	#APP
	vse32.v	v1, (s4)

	#NO_APP
	flw	fa1, 0(s8)
	flw	fa0, 0(a5)
	add	s9, s9, ra
	add	a1, s5, a7
	add	s7, s7, a7
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v0, (t4)

	#NO_APP
	#APP
	vse32.v	v1, (s3)

	#NO_APP
	#APP
	vle32.v	v0, (s7)

	#NO_APP
	add	s7, s7, a7
	#APP
	vle32.v	v1, (s7)

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa3
	vfmul.vf	v2, v2, fa2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa2

	#NO_APP
	#APP
	vse32.v	v2, (s5)

	#NO_APP
	add	s1, s0, a7
	#APP
	vse32.v	v3, (a1)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa1
	vfadd.vf	v3, v3, fa0

	#NO_APP
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	add	a4, ra, s9
	add	s11, s11, t0
	add	a1, a1, a7
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	add	s1, s1, a7
	add	s7, s7, a7
	#APP
	vle32.v	v2, (s7)

	#NO_APP
	add	s7, s7, a7
	#APP
	vle32.v	v3, (s7)

	#NO_APP
	add	s0, a1, a7
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a1, s1, a7
	#APP
	vse32.v	v1, (s0)

	#NO_APP
	add	s0, s0, a7
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, a1, a7
	#APP
	vse32.v	v1, (a1)

	#NO_APP
	add	a1, s0, a7
	#APP
	vfsub.vf	v2, v2, fa3
	vfmul.vf	v2, v2, fa2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa2

	#NO_APP
	#APP
	vse32.v	v2, (s0)

	#NO_APP
	add	s0, s1, a7
	add	t5, t5, t0
	add	s4, s4, t0
	add	t4, t4, t0
	add	s3, s3, t0
	#APP
	vse32.v	v3, (a1)

	#NO_APP
	#APP
	vfmul.vf	v2, v2, fa1
	vfadd.vf	v2, v2, fa0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa1
	vfadd.vf	v3, v3, fa0

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	#APP
	vse32.v	v3, (s0)

	#NO_APP
	add	t3, t3, t0
	add	s1, t2, t0
	add	a1, a3, t0
	add	s0, a2, t0
	bltu	a4, s2, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=3
	li	a1, 255
	bltu	a1, s9, .LBB0_50
.LBB0_54:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	#APP
	vfmul.vf	v0, v0, fa1
	vfadd.vf	v0, v0, fa0

	#NO_APP
	#APP
	vse32.v	v0, (t2)

	#NO_APP
	add	s9, s9, t1
	add	t2, t2, a7
	add	a3, a3, a7
	add	a2, a2, a7
	bltu	s9, s6, .LBB0_54
	j	.LBB0_50
.LBB0_55:                               #   in Loop: Header=BB0_48 Depth=2
	li	a6, 63
	mv	t2, s3
	ld	t3, 272(sp)                     # 8-byte Folded Reload
	ld	a1, 264(sp)                     # 8-byte Folded Reload
.LBB0_56:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_57 Depth 4
	li	a3, 0
	mv	a2, t2
	mv	s1, t3
	mv	s0, a1
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	flw	fa3, 0(s10)
	flw	fa2, 0(t6)
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	flw	fa3, 0(s8)
	flw	fa2, 0(a5)
	#APP
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a3, a3, t1
	add	s0, s0, a7
	add	s1, s1, a7
	add	a2, a2, a7
	bltu	a3, s6, .LBB0_57
# %bb.58:                               #   in Loop: Header=BB0_56 Depth=3
	addi	a6, a6, 1
	lui	a2, 16
	add	a1, a1, a2
	add	t3, t3, a2
	lui	t4, 16
	add	t2, t2, a2
	li	a2, 94
	bne	a6, a2, .LBB0_56
	j	.LBB0_47
.LBB0_59:
	ld	ra, 472(sp)                     # 8-byte Folded Reload
	ld	s0, 464(sp)                     # 8-byte Folded Reload
	ld	s1, 456(sp)                     # 8-byte Folded Reload
	ld	s2, 448(sp)                     # 8-byte Folded Reload
	ld	s3, 440(sp)                     # 8-byte Folded Reload
	ld	s4, 432(sp)                     # 8-byte Folded Reload
	ld	s5, 424(sp)                     # 8-byte Folded Reload
	ld	s6, 416(sp)                     # 8-byte Folded Reload
	ld	s7, 408(sp)                     # 8-byte Folded Reload
	ld	s8, 400(sp)                     # 8-byte Folded Reload
	ld	s9, 392(sp)                     # 8-byte Folded Reload
	ld	s10, 384(sp)                    # 8-byte Folded Reload
	ld	s11, 376(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 480
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
