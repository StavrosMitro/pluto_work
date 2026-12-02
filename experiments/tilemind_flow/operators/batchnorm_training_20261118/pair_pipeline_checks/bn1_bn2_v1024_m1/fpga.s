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
	addi	sp, sp, -576
	sd	ra, 568(sp)                     # 8-byte Folded Spill
	sd	s0, 560(sp)                     # 8-byte Folded Spill
	sd	s1, 552(sp)                     # 8-byte Folded Spill
	sd	s2, 544(sp)                     # 8-byte Folded Spill
	sd	s3, 536(sp)                     # 8-byte Folded Spill
	sd	s4, 528(sp)                     # 8-byte Folded Spill
	sd	s5, 520(sp)                     # 8-byte Folded Spill
	sd	s6, 512(sp)                     # 8-byte Folded Spill
	sd	s7, 504(sp)                     # 8-byte Folded Spill
	sd	s8, 496(sp)                     # 8-byte Folded Spill
	sd	s9, 488(sp)                     # 8-byte Folded Spill
	sd	s10, 480(sp)                    # 8-byte Folded Spill
	sd	s11, 472(sp)                    # 8-byte Folded Spill
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	sd	a6, 80(sp)                      # 8-byte Folded Spill
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	t0, a0
	sd	zero, 128(sp)                   # 8-byte Folded Spill
	li	s2, 0
	ld	a3, 600(sp)
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	ld	a3, 592(sp)
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	ld	a3, 584(sp)
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	ld	a3, 576(sp)
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	lui	s1, 1047584
	lui	a5, 32
	li	s11, 1024
	fmv.w.x	fa3, zero
	lui	a3, 229376
	fmv.w.x	fa2, a3
	lui	a3, 260096
	fmv.w.x	fa5, a3
	fsw	fa5, 12(sp)                     # 4-byte Folded Spill
	add	s1, s1, a0
	add	a3, a0, a5
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	add	a3, a2, a5
	sd	a3, 112(sp)                     # 8-byte Folded Spill
	add	a5, a5, a1
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	sd	a1, 312(sp)                     # 8-byte Folded Spill
	mv	a3, a1
	sd	a2, 320(sp)                     # 8-byte Folded Spill
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	fsw	fa3, 20(sp)                     # 4-byte Folded Spill
	fsw	fa2, 16(sp)                     # 4-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	addi	s2, s2, 1
	lui	a1, 1
	add	t0, t0, a1
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a3, 96(sp)                      # 8-byte Folded Reload
	add	a3, a3, a1
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	li	s11, 1024
	flw	fa3, 20(sp)                     # 4-byte Folded Reload
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	li	a0, 32
	beq	s2, a0, .LBB0_37
.LBB0_2:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_10 Depth 3
                                        #     Child Loop BB0_13 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #       Child Loop BB0_19 Depth 3
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #       Child Loop BB0_26 Depth 3
                                        #     Child Loop BB0_29 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #       Child Loop BB0_35 Depth 3
	sd	a3, 96(sp)                      # 8-byte Folded Spill
	sd	zero, 464(sp)                   # 8-byte Folded Spill
	slli	a1, s2, 2
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	a2, a0, a1
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a2)
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a0)
	#APP
	vsetvli	a3, s11, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	slli	t5, a3, 5
	slli	s5, a3, 3
	slli	s6, a3, 4
	slli	a5, a3, 2
	li	a0, 20
	mul	s3, a3, a0
	li	a0, 36
	mul	a0, a3, a0
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	li	a0, 40
	mul	a0, a3, a0
	sd	a0, 336(sp)                     # 8-byte Folded Spill
	li	a0, 44
	mul	s7, a3, a0
	slli	a2, a3, 6
	li	a0, 52
	mul	t2, a3, a0
	li	a0, 68
	mul	t4, a3, a0
	li	a0, 72
	mul	s8, a3, a0
	li	a0, 76
	mul	s4, a3, a0
	li	a0, 80
	mul	s9, a3, a0
	li	a0, 84
	mul	s10, a3, a0
	li	a0, 88
	mul	a0, a3, a0
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	li	a0, 92
	mul	a0, a3, a0
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	slli	a1, a3, 7
	li	a0, 100
	mul	a0, a3, a0
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	li	a0, 104
	mul	a0, a3, a0
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	sub	a0, a1, t5
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	sub	a0, a1, s6
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	sub	t6, a1, s5
	sub	a1, a1, a5
	sd	a1, 432(sp)                     # 8-byte Folded Spill
	sub	a0, s6, a5
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	sub	s0, t5, s5
	sub	t3, t5, a5
	sub	ra, a2, s6
	sub	a0, a2, s5
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	sd	a2, 248(sp)                     # 8-byte Folded Spill
	sub	t1, a2, a5
	li	a0, 108
	mul	a6, a3, a0
	li	a0, 116
	mul	a7, a3, a0
	sd	t0, 216(sp)                     # 8-byte Folded Spill
	mv	a4, t0
	ld	t0, 464(sp)                     # 8-byte Folded Reload
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	sd	t3, 416(sp)                     # 8-byte Folded Spill
	sd	ra, 408(sp)                     # 8-byte Folded Spill
	sd	t1, 392(sp)                     # 8-byte Folded Spill
	sd	s10, 456(sp)                    # 8-byte Folded Spill
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	t0, t0, 1
	lui	a0, 32
	add	a4, a4, a0
	li	a0, 32
	beq	t0, a0, .LBB0_11
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_10 Depth 3
	slli	a0, s2, 12
	sd	a0, 464(sp)                     # 8-byte Folded Spill
	bltu	s11, t5, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	sd	a4, 304(sp)                     # 8-byte Folded Spill
	li	a2, 0
	li	a1, 0
	ld	s3, 448(sp)                     # 8-byte Folded Reload
	ld	s2, 464(sp)                     # 8-byte Folded Reload
	mv	s10, s7
	mv	a3, t6
	ld	s7, 336(sp)                     # 8-byte Folded Reload
	ld	s1, 440(sp)                     # 8-byte Folded Reload
	mv	t1, t4
	mv	ra, t2
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	ld	t4, 432(sp)                     # 8-byte Folded Reload
	ld	t6, 424(sp)                     # 8-byte Folded Reload
	ld	t2, 400(sp)                     # 8-byte Folded Reload
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	t3, t0, 17
	slli	a1, a1, 2
	add	t3, t3, s3
	add	a1, a1, s2
	add	t3, t3, a1
	#APP
	vle32.v	v0, (t3)

	#NO_APP
	add	a1, t3, a5
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t3, s5
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t3, t6
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t3, s6
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 328(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t3, s0
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	ld	a1, 416(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t3, t5
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t3, s1
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t3, s7
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t3, s10
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 408(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t3, ra
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t3, t2
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	ld	a1, 392(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t3, s11
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t3, t1
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t3, s8
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t3, s4
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t3, s9
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 456(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 352(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t3, a6
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	add	a1, a1, t3
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t3, a7
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t3, a3
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	t3, t3, t4
	#APP
	vle32.v	v3, (t3)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	add	a2, a2, t5
	add	a0, t5, a2
	mv	a1, a2
	li	a4, 1025
	bltu	a0, a4, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	li	s11, 1024
	ld	s1, 200(sp)                     # 8-byte Folded Reload
	li	a0, 1023
	ld	s3, 328(sp)                     # 8-byte Folded Reload
	mv	t6, a3
	mv	s7, s10
	mv	t2, ra
	mv	t4, t1
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	ld	a4, 304(sp)                     # 8-byte Folded Reload
	bltu	a0, a2, .LBB0_3
	j	.LBB0_9
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	li	a2, 0
.LBB0_9:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a1, a2, 2
	add	a1, a1, a4
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a2, a2, a3
	add	a1, a1, a5
	bltu	a2, s11, .LBB0_10
	j	.LBB0_3
.LBB0_11:                               #   in Loop: Header=BB0_2 Depth=1
	sd	a7, 176(sp)                     # 8-byte Folded Spill
	sd	a6, 184(sp)                     # 8-byte Folded Spill
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	sd	t6, 296(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	sd	a0, 304(sp)                     # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a1)
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, a2
	flw	fa4, 0(a1)
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a2)
	fmul.s	fa1, fa5, fa2
	fsw	fa1, 0(a0)
	fsw	fa0, 152(sp)                    # 4-byte Folded Spill
	fmul.s	fa5, fa4, fa0
	fsw	ft0, 144(sp)                    # 4-byte Folded Spill
	fmul.s	fa4, fa1, ft0
	fadd.s	fa5, fa4, fa5
	fsw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa3

	#NO_APP
	li	t3, 31
	ld	s0, 216(sp)                     # 8-byte Folded Reload
	sd	t4, 288(sp)                     # 8-byte Folded Spill
	sd	t2, 280(sp)                     # 8-byte Folded Spill
	sd	s8, 272(sp)                     # 8-byte Folded Spill
	sd	s4, 264(sp)                     # 8-byte Folded Spill
	sd	s9, 256(sp)                     # 8-byte Folded Spill
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_13 Depth=2
	addi	t3, t3, 1
	lui	a0, 32
	add	s0, s0, a0
	li	a0, 63
	beq	t3, a0, .LBB0_20
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
                                        #       Child Loop BB0_19 Depth 3
	bltu	s11, t5, .LBB0_17
# %bb.14:                               #   in Loop: Header=BB0_13 Depth=2
	sd	s0, 232(sp)                     # 8-byte Folded Spill
	li	a1, 0
	li	a2, 0
	mv	t2, s7
	mv	s7, s3
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	ld	s2, 192(sp)                     # 8-byte Folded Reload
	ld	s8, 416(sp)                     # 8-byte Folded Reload
	ld	s4, 408(sp)                     # 8-byte Folded Reload
	ld	s9, 392(sp)                     # 8-byte Folded Reload
	ld	a6, 184(sp)                     # 8-byte Folded Reload
	ld	a7, 176(sp)                     # 8-byte Folded Reload
	ld	t0, 384(sp)                     # 8-byte Folded Reload
	ld	s0, 376(sp)                     # 8-byte Folded Reload
	ld	ra, 368(sp)                     # 8-byte Folded Reload
	ld	s10, 360(sp)                    # 8-byte Folded Reload
	ld	t6, 352(sp)                     # 8-byte Folded Reload
	ld	s3, 344(sp)                     # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a0, t3, 17
	slli	a2, a2, 2
	add	a0, a0, s1
	ld	a3, 464(sp)                     # 8-byte Folded Reload
	add	a2, a2, a3
	add	t4, a0, a2
	#APP
	vle32.v	v0, (t4)

	#NO_APP
	add	a0, t4, a5
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, t4, s5
	#APP
	vle32.v	v2, (a0)

	#NO_APP
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, t4, s6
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
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, t4, s7
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, t4, s2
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
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, t4, s8
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, t4, t5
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
	vle32.v	v0, (a0)

	#NO_APP
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	ld	a0, 336(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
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
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, t4, t2
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, t4, s4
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
	vle32.v	v0, (a0)

	#NO_APP
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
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
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, t4, s9
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, t4, a4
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
	vle32.v	v0, (a0)

	#NO_APP
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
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
	vle32.v	v2, (a0)

	#NO_APP
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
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
	vle32.v	v0, (a0)

	#NO_APP
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, t4, s0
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
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, t4, t0
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, t4, t6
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
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, t4, ra
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	add	a0, t4, s10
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
	vle32.v	v2, (a0)

	#NO_APP
	add	a0, t4, a6
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, t4, s3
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
	vle32.v	v0, (a0)

	#NO_APP
	add	a0, t4, a7
	#APP
	vle32.v	v1, (a0)

	#NO_APP
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	add	a0, a0, t4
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
	vle32.v	v2, (a0)

	#NO_APP
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	#APP
	vle32.v	v3, (t4)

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
	add	a1, a1, t5
	add	a0, t5, a1
	mv	a2, a1
	li	a3, 1025
	bltu	a0, a3, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_13 Depth=2
	li	a0, 1023
	mv	s3, s7
	mv	s7, t2
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	ld	s0, 232(sp)                     # 8-byte Folded Reload
	bltu	a0, a1, .LBB0_12
	j	.LBB0_18
.LBB0_17:                               #   in Loop: Header=BB0_13 Depth=2
	li	a1, 0
.LBB0_18:                               #   in Loop: Header=BB0_13 Depth=2
	slli	a2, a1, 2
	add	a2, a2, s0
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, a3
	add	a2, a2, a5
	bltu	a1, s11, .LBB0_19
	j	.LBB0_12
.LBB0_20:                               #   in Loop: Header=BB0_2 Depth=1
	#APP
	vfmv.f.s	fa5, v31

	#NO_APP
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	fsw	fa5, 0(a0)
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	ld	s0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, s0
	fmul.s	fa5, fa5, fa2
	fsw	fa5, 0(a0)
	fsw	fa5, 416(sp)                    # 4-byte Folded Spill
	fmv.x.w	a0, fa5
	fsw	fa1, 432(sp)                    # 4-byte Folded Spill
	call	__extendsfdf2
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi2)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa1, 432(sp)                    # 4-byte Folded Reload
	li	a6, 0
	li	a7, 0
	fmv.w.x	fa5, a0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	add	a0, a0, s0
	ld	s4, 56(sp)                      # 8-byte Folded Reload
	add	ra, s4, s0
	ld	s10, 64(sp)                     # 8-byte Folded Reload
	add	a3, s10, s0
	fsqrt.s	fa5, fa5
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a0)
	li	a0, 128
	#APP
	vsetvli	a4, a0, e32, m1, ta, ma
	#NO_APP
	slli	s0, a4, 2
	slli	t0, a4, 4
	slli	s2, a4, 3
	ld	s8, 448(sp)                     # 8-byte Folded Reload
	add	t1, s8, s0
	add	t2, s8, s2
	sub	s4, t0, s0
	ld	s6, 320(sp)                     # 8-byte Folded Reload
	add	t3, s6, s0
	add	t5, s6, s2
	ld	s7, 312(sp)                     # 8-byte Folded Reload
	add	t6, s7, s0
	add	s2, s2, s7
	add	s3, s8, s4
	add	s5, s6, s4
	add	s4, s4, s7
	ld	t4, 128(sp)                     # 8-byte Folded Reload
	li	s9, 8
	ld	s11, 96(sp)                     # 8-byte Folded Reload
	ld	s10, 216(sp)                    # 8-byte Folded Reload
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t4, t4, 512
	beq	a7, s9, .LBB0_27
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
                                        #       Child Loop BB0_26 Depth 3
	slli	a5, a7, 7
	addi	a1, a5, 128
	add	a2, s0, a5
	mv	s1, t4
	mv	a0, a6
	bltu	a1, a2, .LBB0_25
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, s8, s1
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, t1, s1
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, t2, s1
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, s3, s1
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s6, s1
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t3, s1
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	flw	fa4, 0(ra)
	flw	fa3, 0(a3)
	add	a2, s7, s1
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, t6, s1
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, t5, s1
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s5, s1
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s2, s1
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s4, s1
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a0, a0, s0
	add	a2, s0, a0
	add	s1, s1, t0
	bgeu	a1, a2, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	mv	a5, a0
	bgeu	a0, a1, .LBB0_21
.LBB0_25:                               #   in Loop: Header=BB0_22 Depth=2
	slli	a2, a5, 2
	add	a0, s10, a2
	ld	s1, 224(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	add	a2, a2, s11
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	flw	fa4, 0(ra)
	flw	fa3, 0(a3)
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a5, a5, a4
	add	a0, a0, s0
	add	s1, s1, s0
	add	a2, a2, s0
	bltu	a5, a1, .LBB0_26
	j	.LBB0_21
.LBB0_27:                               #   in Loop: Header=BB0_2 Depth=1
	mv	t0, s10
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	fa4, 0(a0)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a1)
	flw	fa2, 152(sp)                    # 4-byte Folded Reload
	fmul.s	fa4, fa4, fa2
	flw	fa2, 416(sp)                    # 4-byte Folded Reload
	fmul.s	fa3, fa2, fa3
	flw	fa2, 144(sp)                    # 4-byte Folded Reload
	fmul.s	fa3, fa3, fa2
	fadd.s	fa4, fa3, fa4
	fsw	fa4, 0(a0)
	li	a0, 1024
	#APP
	vsetvli	a2, a0, e32, m1, ta, ma
	#NO_APP
	slli	a0, a2, 5
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	slli	s3, a2, 1
	slli	s10, a2, 2
	slli	s0, a2, 3
	li	a0, 10
	mul	a7, a2, a0
	li	a0, 11
	mul	a0, a2, a0
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	slli	s5, a2, 4
	li	a0, 13
	mul	s9, a2, a0
	li	a0, 18
	mul	a4, a2, a0
	li	a0, 19
	mul	a5, a2, a0
	li	a0, 20
	mul	s1, a2, a0
	li	a0, 21
	mul	s2, a2, a0
	li	a0, 22
	mul	t6, a2, a0
	li	a1, 23
	mul	a1, a2, a1
	li	a0, 25
	mul	s4, a2, a0
	li	a0, 26
	mul	t1, a2, a0
	li	a0, 27
	mul	a6, a2, a0
	li	a0, 29
	mul	s8, a2, a0
	add	a0, s3, a2
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	add	t2, s10, a2
	sub	s7, s0, s3
	sub	s6, s0, a2
	add	t3, s0, a2
	sub	t4, s5, s10
	sub	t5, s5, s3
	sub	s11, s5, a2
	sd	s5, 416(sp)                     # 8-byte Folded Spill
	add	s5, s5, a2
	slli	a7, a7, 2
	sd	a7, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	slli	s9, s9, 2
	sd	s9, 232(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 2
	sd	a4, 192(sp)                     # 8-byte Folded Spill
	slli	a5, a5, 2
	sd	a5, 184(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 2
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	slli	s2, s2, 2
	sd	s2, 296(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 2
	sd	t6, 168(sp)                     # 8-byte Folded Spill
	slli	a1, a1, 2
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	mv	a1, a2
	mv	s2, s3
	slli	s4, s4, 2
	sd	s4, 328(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	sd	t1, 288(sp)                     # 8-byte Folded Spill
	slli	a6, a6, 2
	sd	a6, 368(sp)                     # 8-byte Folded Spill
	mv	a2, s0
	slli	s8, s8, 2
	sd	s8, 392(sp)                     # 8-byte Folded Spill
	ld	s3, 384(sp)                     # 8-byte Folded Reload
	slli	s3, s3, 2
	slli	t2, t2, 2
	sd	t2, 152(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
	slli	a7, s6, 2
	slli	t3, t3, 2
	sd	t3, 144(sp)                     # 8-byte Folded Spill
	slli	s6, t4, 2
	slli	t5, t5, 2
	sd	t5, 136(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 2
	slli	t5, s5, 2
	sub	t2, s1, s0
	slli	t2, t2, 2
	sub	t3, s1, s10
	slli	s5, t3, 2
	sub	s9, s1, s2
	slli	t1, s9, 2
	sub	t4, s1, a1
	slli	s9, t4, 2
	li	t3, 63
	slli	s4, s10, 2
	ld	t4, 104(sp)                     # 8-byte Folded Reload
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	ld	s0, 120(sp)                     # 8-byte Folded Reload
	flw	fa2, 16(sp)                     # 4-byte Folded Reload
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	sd	ra, 456(sp)                     # 8-byte Folded Spill
	sd	a3, 440(sp)                     # 8-byte Folded Spill
	sd	a2, 400(sp)                     # 8-byte Folded Spill
	sd	s3, 384(sp)                     # 8-byte Folded Spill
	sd	t1, 376(sp)                     # 8-byte Folded Spill
	sd	s7, 360(sp)                     # 8-byte Folded Spill
	sd	a7, 352(sp)                     # 8-byte Folded Spill
	sd	s6, 344(sp)                     # 8-byte Folded Spill
	sd	t5, 336(sp)                     # 8-byte Folded Spill
	j	.LBB0_29
.LBB0_28:                               #   in Loop: Header=BB0_29 Depth=2
	addi	t3, t3, 1
	lui	a0, 32
	add	s0, s0, a0
	add	a4, a4, a0
	add	t4, t4, a0
	li	a0, 94
	beq	t3, a0, .LBB0_1
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #       Child Loop BB0_35 Depth 3
	li	a0, 1024
	bltu	a0, s1, .LBB0_33
# %bb.30:                               #   in Loop: Header=BB0_29 Depth=2
	sd	s0, 256(sp)                     # 8-byte Folded Spill
	sd	a4, 264(sp)                     # 8-byte Folded Spill
	sd	t4, 272(sp)                     # 8-byte Folded Spill
	li	t6, 0
	li	a0, 0
	sd	t3, 280(sp)                     # 8-byte Folded Spill
	addi	ra, t3, -62
	slli	ra, ra, 17
	sd	ra, 432(sp)                     # 8-byte Folded Spill
	ld	s8, 240(sp)                     # 8-byte Folded Reload
	ld	a6, 232(sp)                     # 8-byte Folded Reload
	ld	s7, 192(sp)                     # 8-byte Folded Reload
	ld	s6, 184(sp)                     # 8-byte Folded Reload
	ld	a7, 176(sp)                     # 8-byte Folded Reload
	ld	t1, 168(sp)                     # 8-byte Folded Reload
	mv	t3, s11
	ld	s11, 160(sp)                    # 8-byte Folded Reload
	ld	t4, 136(sp)                     # 8-byte Folded Reload
	ld	t5, 152(sp)                     # 8-byte Folded Reload
	ld	s3, 144(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	ld	a1, 432(sp)                     # 8-byte Folded Reload
	ld	a4, 448(sp)                     # 8-byte Folded Reload
	add	a4, a4, a1
	slli	s0, a0, 2
	slli	a5, s2, 2
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	ld	a3, 464(sp)                     # 8-byte Folded Reload
	add	a4, a4, a3
	mv	a2, s1
	add	s1, a0, a3
	add	a0, a4, s0
	add	a4, s1, s0
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	add	s1, a0, s10
	#APP
	vle32.v	v1, (s1)

	#NO_APP
	add	s1, a0, a5
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	ld	t0, 384(sp)                     # 8-byte Folded Reload
	add	s1, a0, t0
	#APP
	vle32.v	v3, (s1)

	#NO_APP
	add	s1, a4, s10
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	add	s1, s1, a1
	ld	ra, 456(sp)                     # 8-byte Folded Reload
	flw	fa4, 0(ra)
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	flw	fa3, 0(a1)
	add	s1, s1, a3
	add	s0, s0, s1
	add	s1, s0, s10
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (s0)

	#NO_APP
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	add	s1, a0, s4
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	s1, a0, t5
	#APP
	vle32.v	v1, (s1)

	#NO_APP
	add	s1, a4, a5
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s1, a4, t0
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	ld	s1, 400(sp)                     # 8-byte Folded Reload
	slli	s1, s1, 2
	add	a5, a5, s0
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, s0, t0
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	add	a5, a0, a1
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	ld	a3, 352(sp)                     # 8-byte Folded Reload
	add	a5, a0, a3
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a4, s4
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a4, t5
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, s0, s4
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s0, t5
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, a0, s1
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	add	a5, a0, s3
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a4, a1
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, a4, a3
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	a5, s0, a1
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, s0, a3
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	a5, a0, s8
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	ld	a3, 408(sp)                     # 8-byte Folded Reload
	add	a5, a0, a3
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a4, s1
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a4, s3
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	ld	a5, 416(sp)                     # 8-byte Folded Reload
	slli	a5, a5, 2
	add	s1, s1, s0
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, s0, s3
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	add	s1, a0, a1
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	s1, a0, a6
	#APP
	vle32.v	v1, (s1)

	#NO_APP
	add	s1, a4, s8
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s1, a4, a3
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	add	s1, s0, s8
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s1, s0, a3
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	add	s1, a0, t4
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, a0, t3
	#APP
	vle32.v	v3, (s1)

	#NO_APP
	add	s1, a4, a1
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, a4, a6
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	add	s1, s0, a1
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, s0, a6
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	add	s1, a0, a5
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	ld	a1, 336(sp)                     # 8-byte Folded Reload
	add	s1, a0, a1
	#APP
	vle32.v	v1, (s1)

	#NO_APP
	add	s1, a4, t4
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s1, a4, t3
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	add	s1, s0, t4
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (s1)

	#NO_APP
	add	s1, s0, t3
	#APP
	vse32.v	v3, (s1)

	#NO_APP
	add	s1, a0, s7
	#APP
	vle32.v	v2, (s1)

	#NO_APP
	add	s1, a0, s6
	#APP
	vle32.v	v3, (s1)

	#NO_APP
	add	s1, a4, a5
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	add	s1, a4, a1
	#APP
	vse32.v	v1, (s1)

	#NO_APP
	mv	s1, a2
	add	a5, a5, s0
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s0, a1
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, a0, a7
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	ld	a3, 296(sp)                     # 8-byte Folded Reload
	add	a5, a0, a3
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a4, s7
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, a4, s6
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	a5, s0, s7
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, s0, s6
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	a5, a0, t1
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	add	a5, a0, s11
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	flw	fa1, 0(a1)
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	add	a5, a4, a7
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a4, a3
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, s0, a7
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s0, a3
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, a0, t2
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	ld	a1, 328(sp)                     # 8-byte Folded Reload
	add	a5, a0, a1
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a4, t1
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, a4, s11
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	a5, s0, t1
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, s0, s11
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	add	a5, a0, a2
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	ld	a3, 368(sp)                     # 8-byte Folded Reload
	add	a5, a0, a3
	#APP
	vle32.v	v3, (a5)

	#NO_APP
	add	a5, a4, t2
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, a4, a1
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, s0, t2
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	a5, s0, a1
	#APP
	vse32.v	v1, (a5)

	#NO_APP
	add	a5, a0, s5
	#APP
	vle32.v	v0, (a5)

	#NO_APP
	ld	a1, 392(sp)                     # 8-byte Folded Reload
	add	a5, a0, a1
	#APP
	vle32.v	v1, (a5)

	#NO_APP
	add	a5, a4, a2
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, a4, a3
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	add	a5, s0, a2
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (a5)

	#NO_APP
	add	a5, s0, a3
	#APP
	vse32.v	v3, (a5)

	#NO_APP
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	add	a5, a0, a3
	#APP
	vle32.v	v2, (a5)

	#NO_APP
	add	a0, a0, s9
	#APP
	vle32.v	v3, (a0)

	#NO_APP
	add	a0, a4, s5
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa1
	vfmul.vf	v1, v1, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a4, a1
	#APP
	vse32.v	v1, (a0)

	#NO_APP
	add	a0, s0, s5
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, s0, a1
	#APP
	vse32.v	v1, (a0)

	#NO_APP
	add	a0, a4, a3
	#APP
	vfsub.vf	v2, v2, fa1
	vfmul.vf	v2, v2, fa5

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa1
	vfmul.vf	v3, v3, fa5

	#NO_APP
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	a4, a4, s9
	#APP
	vse32.v	v3, (a4)

	#NO_APP
	add	a0, s0, a3
	#APP
	vfmul.vf	v2, v2, fa4
	vfadd.vf	v2, v2, fa3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa4
	vfadd.vf	v3, v3, fa3

	#NO_APP
	#APP
	vse32.v	v2, (a0)

	#NO_APP
	add	s0, s0, s9
	#APP
	vse32.v	v3, (s0)

	#NO_APP
	add	t6, t6, s1
	add	a4, s1, t6
	mv	a0, t6
	li	a1, 1025
	bltu	a4, a1, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_29 Depth=2
	li	a0, 1023
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	ld	ra, 456(sp)                     # 8-byte Folded Reload
	ld	a3, 440(sp)                     # 8-byte Folded Reload
	mv	s11, t3
	ld	t3, 280(sp)                     # 8-byte Folded Reload
	ld	t4, 272(sp)                     # 8-byte Folded Reload
	ld	a4, 264(sp)                     # 8-byte Folded Reload
	ld	s0, 256(sp)                     # 8-byte Folded Reload
	bltu	a0, t6, .LBB0_28
	j	.LBB0_34
.LBB0_33:                               #   in Loop: Header=BB0_29 Depth=2
	li	t6, 0
.LBB0_34:                               #   in Loop: Header=BB0_29 Depth=2
	slli	a5, t6, 2
	mv	s8, s0
	add	a0, s0, a5
	mv	a6, a4
	add	a4, a4, a5
	add	a5, a5, t4
	li	s0, 1024
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa1
	vfmul.vf	v0, v0, fa5

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	flw	fa4, 0(ra)
	flw	fa3, 0(a3)
	#APP
	vfmul.vf	v0, v0, fa4
	vfadd.vf	v0, v0, fa3

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	t6, t6, a1
	add	a0, a0, s10
	add	a4, a4, s10
	add	a5, a5, s10
	bltu	t6, s0, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_29 Depth=2
	mv	a4, a6
	mv	s0, s8
	j	.LBB0_28
.LBB0_37:
	ld	ra, 568(sp)                     # 8-byte Folded Reload
	ld	s0, 560(sp)                     # 8-byte Folded Reload
	ld	s1, 552(sp)                     # 8-byte Folded Reload
	ld	s2, 544(sp)                     # 8-byte Folded Reload
	ld	s3, 536(sp)                     # 8-byte Folded Reload
	ld	s4, 528(sp)                     # 8-byte Folded Reload
	ld	s5, 520(sp)                     # 8-byte Folded Reload
	ld	s6, 512(sp)                     # 8-byte Folded Reload
	ld	s7, 504(sp)                     # 8-byte Folded Reload
	ld	s8, 496(sp)                     # 8-byte Folded Reload
	ld	s9, 488(sp)                     # 8-byte Folded Reload
	ld	s10, 480(sp)                    # 8-byte Folded Reload
	ld	s11, 472(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 576
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
