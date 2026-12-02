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
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	sd	a3, 256(sp)                     # 8-byte Folded Spill
	mv	s11, a1
	sd	zero, 128(sp)                   # 8-byte Folded Spill
	li	a7, 0
	li	a4, 0
	ld	s1, 504(sp)
	ld	s0, 496(sp)
	ld	a3, 488(sp)
	ld	a1, 480(sp)
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	lui	s8, 1048080
	lui	t2, 16
	li	a1, 2
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	li	s2, 256
	li	t3, 257
	lui	t0, 233472
	lui	t1, 260096
	add	t5, a0, s8
	add	a1, a0, t2
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	add	a1, a2, t2
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	fmv.w.x	fa5, t0
	add	t2, t2, s11
	sd	t2, 96(sp)                      # 8-byte Folded Spill
	fmv.w.x	fa4, t1
	li	a1, 1
	slli	a1, a1, 11
	sd	a1, 8(sp)                       # 8-byte Folded Spill
	sd	s11, 88(sp)                     # 8-byte Folded Spill
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	sd	s1, 264(sp)                     # 8-byte Folded Spill
	sd	s1, 72(sp)                      # 8-byte Folded Spill
	sd	s0, 176(sp)                     # 8-byte Folded Spill
	sd	s0, 64(sp)                      # 8-byte Folded Spill
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	sd	a6, 160(sp)                     # 8-byte Folded Spill
	sd	a3, 168(sp)                     # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	sd	a5, 288(sp)                     # 8-byte Folded Spill
	mv	s5, a0
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	sd	s11, 16(sp)                     # 8-byte Folded Spill
	sd	t5, 304(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	addi	a4, a4, 1
	ld	a7, 152(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 2
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 2
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	ld	s5, 144(sp)                     # 8-byte Folded Reload
	add	s5, s5, a3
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
	add	a1, a1, a3
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 8
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	li	a1, 32
	beq	a4, a1, .LBB0_59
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
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	slli	a1, a4, 3
	addi	t4, a1, 8
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	add	t6, t6, t4
	ld	t0, 264(sp)                     # 8-byte Folded Reload
	add	t0, t0, t4
	ld	a3, 288(sp)                     # 8-byte Folded Reload
	add	t4, t4, a3
	sw	zero, 0(a1)
	sw	zero, 4(a1)
	sw	zero, 0(a2)
	sw	zero, 4(a2)
	#APP
	vsetvli	s7, s2, e32, m1, ta, ma
	#NO_APP
	slli	s0, s7, 3
	slli	a6, s7, 4
	slli	a2, s7, 2
	li	a1, 20
	mul	s8, s7, a1
	slli	t1, s7, 5
	sub	t2, a6, a2
	sub	s4, t1, s0
	sub	s6, t1, a2
	add	t5, s5, t1
	sd	s5, 144(sp)                     # 8-byte Folded Spill
	mv	s10, a7
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa3, v31

	#NO_APP
	addi	s10, s10, 1
	addi	s5, s5, 1024
	fsw	fa3, 0(s3)
	addi	t5, t5, 1024
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	beq	s10, a1, .LBB0_15
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_12 Depth 3
                                        #         Child Loop BB0_13 Depth 4
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	slli	s3, s10, 2
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	add	s3, s3, a1
	flw	fa3, 0(s3)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	bgeu	s0, t3, .LBB0_11
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	li	s11, 0
	mv	s9, t5
	j	.LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_7 Depth=3
	addi	s11, s11, 1
	lui	a1, 16
	add	s9, s9, a1
	li	a1, 32
	beq	s11, a1, .LBB0_3
.LBB0_7:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
                                        #         Child Loop BB0_10 Depth 4
	li	a5, 0
	li	s1, 0
	mv	a4, s9
.LBB0_8:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	a1, a4
	slli	a4, s11, 16
	slli	a3, s10, 10
	slli	s1, s1, 2
	add	a4, a4, a0
	add	a3, a3, s1
	add	a3, a3, a4
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	add	a4, a3, a2
	add	s1, a3, s0
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	add	a4, a3, t2
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, a3, a6
	#APP
	vle32.v	v3, (a4)

	#NO_APP
	add	a4, a3, s8
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, a3, s4
	#APP
	vle32.v	v5, (a4)

	#NO_APP
	#APP
	vle32.v	v6, (s1)

	#NO_APP
	add	a3, a3, s6
	#APP
	vle32.v	v7, (a3)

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

	#NO_APP
	add	a5, a5, s0
	add	a3, s0, a5
	add	a4, a1, t1
	mv	s1, a5
	bltu	a3, t3, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	li	a3, 255
	bltu	a3, a5, .LBB0_6
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a5, a5, s7
	add	a1, a1, a2
	bltu	a5, s2, .LBB0_10
	j	.LBB0_6
.LBB0_11:                               #   in Loop: Header=BB0_4 Depth=2
	li	a3, 0
	mv	a4, s5
.LBB0_12:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_13 Depth 4
	li	a5, 0
	mv	s1, a4
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        #       Parent Loop BB0_12 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a5, a5, s7
	add	s1, s1, a2
	bltu	a5, s2, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=3
	addi	a3, a3, 1
	lui	a1, 16
	add	a4, a4, a1
	li	a1, 32
	bne	a3, a1, .LBB0_12
	j	.LBB0_3
.LBB0_15:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	mv	a3, a4
.LBB0_16:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa3, 0(a1)
	fmul.s	fa3, fa3, fa5
	fsw	fa3, 0(a3)
	addi	a3, a3, 4
	addi	a1, a1, 4
	bne	a3, t4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	mv	a3, a4
	ld	s3, 144(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
.Lpcrel_hi0:
	auipc	a4, %pcrel_hi(.LCPI0_0)
	flw	fa0, 0(a3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi0)(a4)
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(.LCPI0_1)
	flw	fa2, %pcrel_lo(.Lpcrel_hi1)(a4)
	addi	a3, a3, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	bne	a3, t4, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=1
	add	t4, s3, t1
	mv	s9, a7
	j	.LBB0_21
.LBB0_20:                               #   in Loop: Header=BB0_21 Depth=2
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	addi	s9, s9, 1
	addi	s3, s3, 1024
	fsw	fa1, 0(t5)
	addi	t4, t4, 1024
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	beq	s9, a1, .LBB0_32
.LBB0_21:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
                                        #       Child Loop BB0_24 Depth 3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	slli	a1, s9, 2
	ld	t5, 176(sp)                     # 8-byte Folded Reload
	add	t5, t5, a1
	flw	fa1, 0(t5)
	#APP
	vfmv.s.f	v31, fa1

	#NO_APP
	ld	s11, 288(sp)                    # 8-byte Folded Reload
	add	s11, s11, a1
	bgeu	s0, t3, .LBB0_28
# %bb.22:                               #   in Loop: Header=BB0_21 Depth=2
	li	s10, 31
	mv	s5, t4
	j	.LBB0_24
.LBB0_23:                               #   in Loop: Header=BB0_24 Depth=3
	addi	s10, s10, 1
	lui	a1, 16
	add	s5, s5, a1
	li	a1, 63
	beq	s10, a1, .LBB0_20
.LBB0_24:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_25 Depth 4
                                        #         Child Loop BB0_27 Depth 4
	li	a3, 0
	li	s1, 0
	mv	a5, s5
	ld	ra, 304(sp)                     # 8-byte Folded Reload
.LBB0_25:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	slli	a4, s10, 16
	slli	a1, s9, 10
	slli	s1, s1, 2
	add	a4, a4, ra
	add	a1, a1, s1
	add	a1, a1, a4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a4, a1, a2
	add	s1, a1, s0
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	add	a4, a1, t2
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, a1, a6
	#APP
	vle32.v	v3, (a4)

	#NO_APP
	add	a4, a1, s8
	#APP
	vle32.v	v4, (s1)

	#NO_APP
	add	s1, a1, s4
	#APP
	vle32.v	v5, (a4)

	#NO_APP
	#APP
	vle32.v	v6, (s1)

	#NO_APP
	add	a1, a1, s6
	#APP
	vle32.v	v7, (a1)

	#NO_APP
	flw	fa1, 0(s11)
	mv	a4, a5
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vv	v1, v1, v1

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
	vfsub.vf	v4, v4, fa1
	vfmul.vv	v4, v4, v4

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa1
	vfmul.vv	v5, v5, v5

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vv	v6, v6, v6

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa1
	vfmul.vv	v7, v7, v7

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

	#NO_APP
	add	a3, a3, s0
	add	a1, s0, a3
	add	a5, a5, t1
	mv	s1, a3
	bltu	a1, t3, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=3
	li	a1, 255
	bltu	a1, a3, .LBB0_23
.LBB0_27:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_24 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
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
	add	a3, a3, s7
	add	a4, a4, a2
	bltu	a3, s2, .LBB0_27
	j	.LBB0_23
.LBB0_28:                               #   in Loop: Header=BB0_21 Depth=2
	li	a3, 31
	mv	a4, s3
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a5, 0
	mv	s1, a4
.LBB0_30:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_21 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	flw	fa1, 0(s11)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a5, a5, s7
	add	s1, s1, a2
	bltu	a5, s2, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	a3, a3, 1
	lui	a1, 16
	add	a4, a4, a1
	li	a1, 63
	bne	a3, a1, .LBB0_29
	j	.LBB0_20
.LBB0_32:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	ld	a2, 160(sp)                     # 8-byte Folded Reload
.LBB0_33:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
	fmul.s	fa1, fa1, fa5
	fsw	fa1, 0(a2)
	addi	a2, a2, 4
	addi	a1, a1, 4
	bne	a2, t6, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_2 Depth=1
	sd	a7, 152(sp)                     # 8-byte Folded Spill
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	ld	s8, 184(sp)                     # 8-byte Folded Reload
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	ld	s11, 16(sp)                     # 8-byte Folded Reload
	ld	t4, 144(sp)                     # 8-byte Folded Reload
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
	fsw	fa1, 0(a4)
	addi	a4, a4, 4
	addi	a1, a1, 4
	bne	a4, t0, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vsetvli	s7, s2, e32, m1, ta, ma
	#NO_APP
	slli	ra, s7, 3
	slli	t2, s7, 2
	slli	t0, s7, 5
	add	s4, a0, t2
	add	s5, a2, t2
	add	s6, s11, t2
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	t1, 80(sp)                      # 8-byte Folded Reload
	ld	a6, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_38
.LBB0_37:                               #   in Loop: Header=BB0_38 Depth=2
	addi	s3, s3, 1
	addi	a6, a6, 1024
	addi	t4, t4, 1024
	addi	t1, t1, 1024
	addi	a7, a7, 1024
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	beq	s3, a1, .LBB0_44
.LBB0_38:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_40 Depth 3
                                        #       Child Loop BB0_43 Depth 3
	slli	t5, s3, 2
	li	s1, 0
	bltu	s2, ra, .LBB0_42
# %bb.39:                               #   in Loop: Header=BB0_38 Depth=2
	ld	s9, 288(sp)                     # 8-byte Folded Reload
	add	s9, s9, t5
	ld	s10, 264(sp)                    # 8-byte Folded Reload
	add	s10, s10, t5
	ld	a5, 256(sp)                     # 8-byte Folded Reload
	add	a5, a5, t5
	add	s0, s8, t5
	mv	a4, a6
.LBB0_40:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a1, a0, a4
	add	a3, s4, a4
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a3, t2
	#APP
	vle32.v	v1, (a3)

	#NO_APP
	add	a3, a1, t2
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a3, t2
	#APP
	vle32.v	v3, (a3)

	#NO_APP
	add	a3, a1, t2
	#APP
	vle32.v	v4, (a1)

	#NO_APP
	add	a1, a3, t2
	#APP
	vle32.v	v5, (a3)

	#NO_APP
	add	a3, a1, t2
	#APP
	vle32.v	v6, (a1)

	#NO_APP
	#APP
	vle32.v	v7, (a3)

	#NO_APP
	flw	fa1, 0(s9)
	flw	fa0, 0(s10)
	flw	ft0, 0(a5)
	flw	ft1, 0(s0)
	add	a1, a2, a4
	add	a3, s11, a4
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0
	vfmul.vf	v8, v0, ft0
	vfadd.vf	v8, v8, ft1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa0
	vfmul.vf	v9, v1, ft0
	vfadd.vf	v9, v9, ft1

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa0
	vfmul.vf	v10, v2, ft0
	vfadd.vf	v10, v10, ft1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa0
	vfmul.vf	v11, v3, ft0
	vfadd.vf	v11, v11, ft1

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa1
	vfmul.vf	v4, v4, fa0
	vfmul.vf	v12, v4, ft0
	vfadd.vf	v12, v12, ft1

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa1
	vfmul.vf	v5, v5, fa0
	vfmul.vf	v13, v5, ft0
	vfadd.vf	v13, v13, ft1

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa1
	vfmul.vf	v6, v6, fa0
	vfmul.vf	v14, v6, ft0
	vfadd.vf	v14, v14, ft1

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa1
	vfmul.vf	v7, v7, fa0
	vfmul.vf	v15, v7, ft0
	vfadd.vf	v15, v15, ft1

	#NO_APP
	#APP
	vse32.v	v0, (a1)

	#NO_APP
	add	a1, s5, a4
	#APP
	vse32.v	v8, (a3)

	#NO_APP
	add	a3, s6, a4
	#APP
	vse32.v	v1, (a1)

	#NO_APP
	add	a1, a1, t2
	#APP
	vse32.v	v9, (a3)

	#NO_APP
	add	a3, a3, t2
	#APP
	vse32.v	v2, (a1)

	#NO_APP
	add	a1, a1, t2
	#APP
	vse32.v	v10, (a3)

	#NO_APP
	add	a3, a3, t2
	#APP
	vse32.v	v3, (a1)

	#NO_APP
	add	a1, a1, t2
	#APP
	vse32.v	v11, (a3)

	#NO_APP
	add	a3, a3, t2
	#APP
	vse32.v	v4, (a1)

	#NO_APP
	add	a1, a1, t2
	#APP
	vse32.v	v12, (a3)

	#NO_APP
	add	a3, a3, t2
	#APP
	vse32.v	v5, (a1)

	#NO_APP
	add	a1, a1, t2
	#APP
	vse32.v	v13, (a3)

	#NO_APP
	add	a3, a3, t2
	#APP
	vse32.v	v6, (a1)

	#NO_APP
	add	a1, a1, t2
	#APP
	vse32.v	v14, (a3)

	#NO_APP
	#APP
	vse32.v	v7, (a1)

	#NO_APP
	add	a3, a3, t2
	#APP
	vse32.v	v15, (a3)

	#NO_APP
	add	s1, s1, ra
	add	a1, ra, s1
	add	a4, a4, t0
	bltu	a1, t3, .LBB0_40
# %bb.41:                               #   in Loop: Header=BB0_38 Depth=2
	li	a1, 255
	bltu	a1, s1, .LBB0_37
.LBB0_42:                               #   in Loop: Header=BB0_38 Depth=2
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	add	s9, a1, t5
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	ld	a3, 256(sp)                     # 8-byte Folded Reload
	add	a3, a3, t5
	add	t5, t5, s8
	slli	a4, s1, 2
	add	a5, t4, a4
	add	s0, t1, a4
	add	a4, a4, a7
.LBB0_43:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	flw	fa1, 0(s9)
	flw	fa0, 0(a1)
	flw	ft0, 0(a3)
	flw	ft1, 0(t5)
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa0
	vfmul.vf	v1, v0, ft0
	vfadd.vf	v1, v1, ft1

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	#APP
	vse32.v	v1, (a4)

	#NO_APP
	add	s1, s1, s7
	add	a5, a5, t2
	add	s0, s0, t2
	add	a4, a4, t2
	bltu	s1, s2, .LBB0_43
	j	.LBB0_37
.LBB0_44:                               #   in Loop: Header=BB0_2 Depth=1
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	ld	a4, 160(sp)                     # 8-byte Folded Reload
.LBB0_45:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa1, 0(a1)
	flw	fa0, 0(a4)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	flw	ft0, %pcrel_lo(.Lpcrel_hi3)(a3)
	addi	a4, a4, 4
	fmul.s	fa1, fa1, fa3
	fmul.s	fa0, fa0, ft0
	fmul.s	fa0, fa0, fa2
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a1)
	addi	a1, a1, 4
	bne	a4, t6, .LBB0_45
# %bb.46:                               #   in Loop: Header=BB0_2 Depth=1
	ld	s3, 96(sp)                      # 8-byte Folded Reload
	add	a6, s3, t2
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	add	t1, a7, t2
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	t4, a1, t2
	add	t6, s3, t0
	add	a3, a7, t0
	add	a5, a1, t0
	sd	a7, 280(sp)                     # 8-byte Folded Spill
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	j	.LBB0_48
.LBB0_47:                               #   in Loop: Header=BB0_48 Depth=2
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 1024
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	addi	s3, s3, 1024
	ld	a6, 248(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 1024
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 1024
	ld	t4, 232(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1024
	ld	t6, 224(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 1024
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 1024
	ld	a5, 208(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1024
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	beq	s1, a1, .LBB0_1
.LBB0_48:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_56 Depth 3
                                        #         Child Loop BB0_57 Depth 4
                                        #       Child Loop BB0_51 Depth 3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	slli	s6, s1, 2
	ld	a7, 288(sp)                     # 8-byte Folded Reload
	add	a7, a7, s6
	ld	s8, 264(sp)                     # 8-byte Folded Reload
	add	s8, s8, s6
	ld	s1, 256(sp)                     # 8-byte Folded Reload
	add	s1, s1, s6
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	add	s6, s6, a1
	sd	a6, 248(sp)                     # 8-byte Folded Spill
	sd	t1, 240(sp)                     # 8-byte Folded Spill
	sd	t4, 232(sp)                     # 8-byte Folded Spill
	sd	t6, 224(sp)                     # 8-byte Folded Spill
	sd	a3, 216(sp)                     # 8-byte Folded Spill
	sd	a5, 208(sp)                     # 8-byte Folded Spill
	sd	s3, 200(sp)                     # 8-byte Folded Spill
	bgeu	ra, t3, .LBB0_55
# %bb.49:                               #   in Loop: Header=BB0_48 Depth=2
	li	a4, 63
	ld	s0, 272(sp)                     # 8-byte Folded Reload
	ld	s4, 280(sp)                     # 8-byte Folded Reload
	mv	s5, t1
	mv	t1, s3
	j	.LBB0_51
.LBB0_50:                               #   in Loop: Header=BB0_51 Depth=3
	ld	a4, 368(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 1
	lui	a1, 16
	add	a6, a6, a1
	add	t1, t1, a1
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	add	s5, s5, a1
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	add	s4, s4, a1
	ld	t4, 328(sp)                     # 8-byte Folded Reload
	add	t4, t4, a1
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	add	s0, s0, a1
	ld	t6, 344(sp)                     # 8-byte Folded Reload
	add	t6, t6, a1
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
	ld	a5, 360(sp)                     # 8-byte Folded Reload
	add	a5, a5, a1
	li	a1, 94
	beq	a4, a1, .LBB0_47
.LBB0_51:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_52 Depth 4
                                        #         Child Loop BB0_54 Depth 4
	sd	a4, 368(sp)                     # 8-byte Folded Spill
	li	s9, 0
	sd	a5, 360(sp)                     # 8-byte Folded Spill
	mv	a1, a5
	sd	a3, 352(sp)                     # 8-byte Folded Spill
	mv	a2, a3
	sd	t6, 344(sp)                     # 8-byte Folded Spill
	mv	a5, t6
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	mv	a4, s0
	sd	t4, 328(sp)                     # 8-byte Folded Spill
	mv	s11, t4
	sd	s4, 320(sp)                     # 8-byte Folded Spill
	mv	t5, s4
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	mv	s4, s5
	mv	t4, t1
	mv	s3, a6
.LBB0_52:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_51 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	mv	s10, a5
	mv	t6, a2
	mv	a3, a1
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a2, s11, t2
	add	s5, s4, t2
	add	a1, s3, t2
	#APP
	vle32.v	v1, (s11)

	#NO_APP
	add	a5, a2, t2
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, a5, t2
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a2, t2
	#APP
	vle32.v	v4, (a2)

	#NO_APP
	add	a2, a5, t2
	#APP
	vle32.v	v5, (a5)

	#NO_APP
	add	a5, a2, t2
	#APP
	vle32.v	v6, (a2)

	#NO_APP
	#APP
	vle32.v	v7, (a5)

	#NO_APP
	flw	fa3, 0(a7)
	flw	fa2, 0(s8)
	flw	fa1, 0(s1)
	flw	fa0, 0(s6)
	add	s9, s9, ra
	add	a2, s5, t2
	add	a5, a1, t2
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2
	vfmul.vf	v8, v0, fa1
	vfadd.vf	v8, v8, fa0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa3
	vfmul.vf	v1, v1, fa2
	vfmul.vf	v9, v1, fa1
	vfadd.vf	v9, v9, fa0

	#NO_APP
	#APP
	vfsub.vf	v2, v2, fa3
	vfmul.vf	v2, v2, fa2
	vfmul.vf	v10, v2, fa1
	vfadd.vf	v10, v10, fa0

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa3
	vfmul.vf	v3, v3, fa2
	vfmul.vf	v11, v3, fa1
	vfadd.vf	v11, v11, fa0

	#NO_APP
	#APP
	vfsub.vf	v4, v4, fa3
	vfmul.vf	v4, v4, fa2
	vfmul.vf	v12, v4, fa1
	vfadd.vf	v12, v12, fa0

	#NO_APP
	#APP
	vfsub.vf	v5, v5, fa3
	vfmul.vf	v5, v5, fa2
	vfmul.vf	v13, v5, fa1
	vfadd.vf	v13, v13, fa0

	#NO_APP
	#APP
	vfsub.vf	v6, v6, fa3
	vfmul.vf	v6, v6, fa2
	vfmul.vf	v14, v6, fa1
	vfadd.vf	v14, v14, fa0

	#NO_APP
	#APP
	vfsub.vf	v7, v7, fa3
	vfmul.vf	v7, v7, fa2
	vfmul.vf	v15, v7, fa1
	vfadd.vf	v15, v15, fa0

	#NO_APP
	#APP
	vse32.v	v0, (t5)

	#NO_APP
	#APP
	vse32.v	v8, (t4)

	#NO_APP
	#APP
	vse32.v	v1, (s4)

	#NO_APP
	#APP
	vse32.v	v9, (s3)

	#NO_APP
	#APP
	vse32.v	v2, (s5)

	#NO_APP
	add	s0, ra, s9
	add	s11, s11, t0
	#APP
	vse32.v	v10, (a1)

	#NO_APP
	add	a1, a2, t2
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, a5, t2
	#APP
	vse32.v	v11, (a5)

	#NO_APP
	add	a5, a1, t2
	#APP
	vse32.v	v4, (a1)

	#NO_APP
	add	a1, a2, t2
	#APP
	vse32.v	v12, (a2)

	#NO_APP
	add	a2, a5, t2
	#APP
	vse32.v	v5, (a5)

	#NO_APP
	add	a5, a1, t2
	#APP
	vse32.v	v13, (a1)

	#NO_APP
	add	a1, a2, t2
	#APP
	vse32.v	v6, (a2)

	#NO_APP
	add	a2, a5, t2
	add	t5, t5, t0
	add	t4, t4, t0
	add	s4, s4, t0
	add	s3, s3, t0
	#APP
	vse32.v	v14, (a5)

	#NO_APP
	#APP
	vse32.v	v7, (a1)

	#NO_APP
	#APP
	vse32.v	v15, (a2)

	#NO_APP
	add	a4, a4, t0
	add	a5, s10, t0
	add	a2, t6, t0
	add	a1, a3, t0
	bltu	s0, t3, .LBB0_52
# %bb.53:                               #   in Loop: Header=BB0_51 Depth=3
	li	a1, 255
	bltu	a1, s9, .LBB0_50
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
	vfmul.vf	v1, v0, fa1
	vfadd.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v0, (t6)

	#NO_APP
	#APP
	vse32.v	v1, (s10)

	#NO_APP
	add	s9, s9, s7
	add	s10, s10, t2
	add	t6, t6, t2
	add	a3, a3, t2
	bltu	s9, s2, .LBB0_54
	j	.LBB0_50
.LBB0_55:                               #   in Loop: Header=BB0_48 Depth=2
	li	a6, 63
	mv	t1, s3
	ld	t4, 280(sp)                     # 8-byte Folded Reload
	ld	s0, 272(sp)                     # 8-byte Folded Reload
.LBB0_56:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_57 Depth 4
	li	a1, 0
	mv	a5, t1
	mv	a3, t4
	mv	a4, s0
.LBB0_57:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_48 Depth=2
                                        #       Parent Loop BB0_56 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	flw	fa3, 0(a7)
	flw	fa2, 0(s8)
	flw	fa1, 0(s1)
	flw	fa0, 0(s6)
	#APP
	vfsub.vf	v0, v0, fa3
	vfmul.vf	v0, v0, fa2
	vfmul.vf	v1, v0, fa1
	vfadd.vf	v1, v1, fa0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a1, a1, s7
	add	a4, a4, t2
	add	a3, a3, t2
	add	a5, a5, t2
	bltu	a1, s2, .LBB0_57
# %bb.58:                               #   in Loop: Header=BB0_56 Depth=3
	addi	a6, a6, 1
	lui	a1, 16
	add	s0, s0, a1
	add	t4, t4, a1
	add	t1, t1, a1
	li	a1, 94
	bne	a6, a1, .LBB0_56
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
