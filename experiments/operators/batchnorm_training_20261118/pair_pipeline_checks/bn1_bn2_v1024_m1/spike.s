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
	sd	a7, 64(sp)                      # 8-byte Folded Spill
	sd	a6, 56(sp)                      # 8-byte Folded Spill
	sd	a5, 48(sp)                      # 8-byte Folded Spill
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	sd	zero, 104(sp)                   # 8-byte Folded Spill
	li	t4, 0
	ld	a3, 600(sp)
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	ld	a3, 592(sp)
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	ld	a3, 584(sp)
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	ld	a3, 576(sp)
	sd	a3, 0(sp)                       # 8-byte Folded Spill
	lui	a4, 1047584
	lui	s1, 32
	li	a5, 1024
	fmv.w.x	fa5, zero
	lui	a3, 229376
	fmv.w.x	fa4, a3
	lui	a3, 260096
	fmv.w.x	fa3, a3
	add	s0, a0, a4
	add	a3, a0, s1
	sd	a3, 96(sp)                      # 8-byte Folded Spill
	add	a3, a2, s1
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	add	s1, s1, a1
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	sd	a1, 320(sp)                     # 8-byte Folded Spill
	mv	a4, a1
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	mv	t1, a0
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	j	.LBB0_2
.LBB0_1:                                #   in Loop: Header=BB0_2 Depth=1
	ld	t4, 216(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 1
	lui	a3, 1
	add	t1, t1, a3
	ld	a1, 104(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	add	a4, a4, a3
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	ld	a1, 80(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 80(sp)                      # 8-byte Folded Spill
	li	a5, 1024
	li	a1, 32
	beq	t4, a1, .LBB0_37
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
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	li	s1, 0
	slli	a1, t4, 2
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	add	a2, a0, a1
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	add	a0, a0, a1
	sd	a2, 168(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a2)
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	sw	zero, 0(a0)
	#APP
	vsetvli	a4, a5, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t6, a4, 5
	slli	s6, a4, 3
	slli	s7, a4, 4
	slli	s2, a4, 2
	li	a0, 20
	mul	s4, a4, a0
	li	a0, 36
	mul	a0, a4, a0
	sd	a0, 448(sp)                     # 8-byte Folded Spill
	li	a0, 40
	mul	a0, a4, a0
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	li	a0, 44
	mul	s8, a4, a0
	slli	a3, a4, 6
	li	a0, 52
	mul	s9, a4, a0
	li	a0, 68
	mul	a6, a4, a0
	li	a0, 72
	mul	s3, a4, a0
	li	a0, 76
	mul	s10, a4, a0
	li	a0, 80
	mul	s0, a4, a0
	li	a0, 84
	mul	s11, a4, a0
	li	a0, 88
	mul	ra, a4, a0
	li	a0, 92
	mul	t2, a4, a0
	slli	a1, a4, 7
	li	a0, 100
	mul	a0, a4, a0
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	li	a0, 104
	mv	a2, t1
	mul	a0, a4, a0
	sd	a0, 376(sp)                     # 8-byte Folded Spill
	sub	a0, a1, t6
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	sub	a0, a1, s7
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	sub	t5, a1, s6
	sub	a0, a1, s2
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	sub	s5, s7, s2
	sub	t0, t6, s6
	sub	t3, t6, s2
	sub	a0, a3, s7
	sd	a0, 408(sp)                     # 8-byte Folded Spill
	sub	a0, a3, s6
	sd	a0, 400(sp)                     # 8-byte Folded Spill
	sd	a3, 256(sp)                     # 8-byte Folded Spill
	sub	a7, a3, s2
	li	a1, 108
	mul	a0, a4, a1
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	li	a1, 116
	mul	t1, a4, a1
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	mv	a0, a2
	sd	t4, 216(sp)                     # 8-byte Folded Spill
	sd	a4, 248(sp)                     # 8-byte Folded Spill
	sd	t5, 432(sp)                     # 8-byte Folded Spill
	sd	t0, 424(sp)                     # 8-byte Folded Spill
	sd	t3, 416(sp)                     # 8-byte Folded Spill
	sd	ra, 464(sp)                     # 8-byte Folded Spill
	sd	s0, 456(sp)                     # 8-byte Folded Spill
	sd	t2, 344(sp)                     # 8-byte Folded Spill
	sd	s4, 336(sp)                     # 8-byte Folded Spill
	j	.LBB0_4
.LBB0_3:                                #   in Loop: Header=BB0_4 Depth=2
	addi	s1, s1, 1
	lui	a1, 32
	add	a0, a0, a1
	li	a1, 32
	beq	s1, a1, .LBB0_11
.LBB0_4:                                #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_6 Depth 3
                                        #       Child Loop BB0_10 Depth 3
	slli	a1, t4, 12
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	bltu	a5, t6, .LBB0_8
# %bb.5:                                #   in Loop: Header=BB0_4 Depth=2
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	li	a3, 0
	li	a2, 0
	ld	s4, 440(sp)                     # 8-byte Folded Reload
	ld	a5, 264(sp)                     # 8-byte Folded Reload
	mv	a1, s11
	mv	s11, s8
	mv	a0, s5
	ld	s8, 352(sp)                     # 8-byte Folded Reload
	ld	a4, 448(sp)                     # 8-byte Folded Reload
	mv	t2, a1
	mv	s5, a6
	ld	ra, 256(sp)                     # 8-byte Folded Reload
	ld	t5, 208(sp)                     # 8-byte Folded Reload
	ld	a6, 408(sp)                     # 8-byte Folded Reload
	ld	t3, 400(sp)                     # 8-byte Folded Reload
	ld	t0, 392(sp)                     # 8-byte Folded Reload
.LBB0_6:                                #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	t4, s1, 17
	slli	a2, a2, 2
	add	t4, t4, s4
	add	a2, a2, a5
	add	a2, a2, t4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a1, a2, s2
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, a2, s6
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a2, a0
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, a2, s7
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 336(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 424(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	ld	a1, 416(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, a2, t6
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a2, a4
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, a2, s8
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a2, s11
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, a2, a6
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a2, s9
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, a2, t3
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a2, a7
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, a2, ra
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a2, s5
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, a2, s3
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a2, s10
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 456(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a2, t2
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 464(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	ld	a1, 344(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 376(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, a2, t0
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 360(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, a2, t1
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 432(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a2, a2, t5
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
	add	a3, a3, t6
	add	a1, t6, a3
	mv	a2, a3
	li	s0, 1025
	bltu	a1, s0, .LBB0_6
# %bb.7:                                #   in Loop: Header=BB0_4 Depth=2
	ld	t4, 216(sp)                     # 8-byte Folded Reload
	li	a5, 1024
	li	a1, 1023
	ld	s4, 336(sp)                     # 8-byte Folded Reload
	mv	s8, s11
	mv	a6, s5
	mv	s11, t2
	ld	t2, 344(sp)                     # 8-byte Folded Reload
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	mv	s5, a0
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	bltu	a1, a3, .LBB0_3
	j	.LBB0_9
.LBB0_8:                                #   in Loop: Header=BB0_4 Depth=2
	li	a3, 0
.LBB0_9:                                #   in Loop: Header=BB0_4 Depth=2
	slli	a2, a3, 2
	add	a2, a2, a0
.LBB0_10:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, a4
	add	a2, a2, s2
	bltu	a3, a5, .LBB0_10
	j	.LBB0_3
.LBB0_11:                               #   in Loop: Header=BB0_2 Depth=1
	sd	t1, 184(sp)                     # 8-byte Folded Spill
	sd	a7, 192(sp)                     # 8-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa2, v31

	#NO_APP
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	sd	a1, 312(sp)                     # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	flw	fa0, %pcrel_lo(.Lpcrel_hi0)(a2)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	flw	ft0, %pcrel_lo(.Lpcrel_hi1)(a2)
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	add	a2, a2, a3
	flw	fa1, 0(a2)
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	fsw	fa2, 0(a0)
	fmul.s	fa2, fa2, fa4
	fsw	fa2, 0(a1)
	fmul.s	fa1, fa1, fa0
	fmul.s	ft1, fa2, ft0
	fadd.s	fa1, ft1, fa1
	fsw	fa1, 0(a2)
	#APP
	vfmv.s.f	v31, fa5

	#NO_APP
	li	t4, 31
	ld	s1, 224(sp)                     # 8-byte Folded Reload
	ld	t0, 208(sp)                     # 8-byte Folded Reload
	sd	s10, 304(sp)                    # 8-byte Folded Spill
	sd	s11, 296(sp)                    # 8-byte Folded Spill
	sd	a6, 288(sp)                     # 8-byte Folded Spill
	sd	s9, 280(sp)                     # 8-byte Folded Spill
	sd	s3, 272(sp)                     # 8-byte Folded Spill
	j	.LBB0_13
.LBB0_12:                               #   in Loop: Header=BB0_13 Depth=2
	addi	t4, t4, 1
	lui	a1, 32
	add	s1, s1, a1
	li	a1, 63
	beq	t4, a1, .LBB0_20
.LBB0_13:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
                                        #       Child Loop BB0_19 Depth 3
	bltu	a5, t6, .LBB0_17
# %bb.14:                               #   in Loop: Header=BB0_13 Depth=2
	sd	s1, 240(sp)                     # 8-byte Folded Spill
	li	a2, 0
	li	a3, 0
	mv	a4, s8
	mv	s8, s4
	ld	s4, 264(sp)                     # 8-byte Folded Reload
	ld	a7, 256(sp)                     # 8-byte Folded Reload
	ld	ra, 432(sp)                     # 8-byte Folded Reload
	ld	s9, 200(sp)                     # 8-byte Folded Reload
	ld	s5, 424(sp)                     # 8-byte Folded Reload
	ld	s3, 416(sp)                     # 8-byte Folded Reload
	ld	a6, 192(sp)                     # 8-byte Folded Reload
	ld	t1, 184(sp)                     # 8-byte Folded Reload
	mv	t3, t2
	ld	t2, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 384(sp)                     # 8-byte Folded Reload
	ld	s10, 376(sp)                    # 8-byte Folded Reload
	ld	s11, 368(sp)                    # 8-byte Folded Reload
	ld	s0, 360(sp)                     # 8-byte Folded Reload
.LBB0_15:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	slli	a1, t4, 17
	slli	a3, a3, 2
	add	a1, a1, t2
	add	a3, a3, s4
	add	t5, a1, a3
	#APP
	vle32.v	v0, (t5)

	#NO_APP
	add	a1, t5, s2
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t5, s6
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t5, s9
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t5, s7
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t5, s8
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t5, s5
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t5, s3
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t5, t6
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 448(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 352(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t5, a4
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 408(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t5, a6
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t5, a7
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	ld	a1, 456(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	ld	a1, 464(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	a1, t5, t3
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t5, s11
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t5, s1
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t5, s10
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	ld	a1, 392(sp)                     # 8-byte Folded Reload
	add	a1, a1, t5
	#APP
	vle32.v	v3, (a1)

	#NO_APP
	add	a1, t5, s0
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vv	v1, v1, v1

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

	#NO_APP
	#APP
	vle32.v	v0, (a1)

	#NO_APP
	add	a1, t5, t1
	#APP
	vle32.v	v1, (a1)

	#NO_APP
	add	a1, t5, ra
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vv	v2, v2, v2

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vv	v3, v3, v3

	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	#APP
	vle32.v	v2, (a1)

	#NO_APP
	add	t5, t5, t0
	#APP
	vle32.v	v3, (t5)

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
	vfredosum.vs	v31, v0, v31
	vfredosum.vs	v31, v1, v31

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
	vfredosum.vs	v31, v2, v31
	vfredosum.vs	v31, v3, v31

	#NO_APP
	add	a2, a2, t6
	add	a1, t6, a2
	mv	a3, a2
	li	a0, 1025
	bltu	a1, a0, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_13 Depth=2
	li	a1, 1023
	mv	s4, s8
	mv	s8, a4
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	mv	t2, t3
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	bltu	a1, a2, .LBB0_12
	j	.LBB0_18
.LBB0_17:                               #   in Loop: Header=BB0_13 Depth=2
	li	a2, 0
.LBB0_18:                               #   in Loop: Header=BB0_13 Depth=2
	slli	a3, a2, 2
	add	a3, a3, s1
.LBB0_19:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_13 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vv	v0, v0, v0

	#NO_APP
	#APP
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a2, a2, a4
	add	a3, a3, s2
	bltu	a2, a5, .LBB0_19
	j	.LBB0_12
.LBB0_20:                               #   in Loop: Header=BB0_2 Depth=1
	li	a6, 0
	li	a7, 0
	#APP
	vfmv.f.s	fa1, v31

	#NO_APP
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
.Lpcrel_hi2:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	add	a2, a2, a3
	ld	ra, 32(sp)                      # 8-byte Folded Reload
	add	ra, ra, a3
	ld	t2, 40(sp)                      # 8-byte Folded Reload
	add	t2, t2, a3
	fld	ft2, %pcrel_lo(.Lpcrel_hi2)(a1)
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	fsw	fa1, 0(a1)
	fmul.s	ft1, fa1, fa4
	fsw	ft1, 0(a0)
	fcvt.d.s	fa1, ft1
	fadd.d	fa1, fa1, ft2
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa3, fa1
	sd	a2, 424(sp)                     # 8-byte Folded Spill
	fsw	fa1, 0(a2)
	li	a0, 128
	#APP
	vsetvli	s8, a0, e32, m1, ta, ma
	#NO_APP
	slli	a1, s8, 2
	slli	t0, s8, 4
	slli	s3, s8, 3
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	t1, a0, a1
	add	t3, a0, s3
	sub	s6, t0, a1
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	add	t4, a2, a1
	add	t6, a2, s3
	ld	s7, 320(sp)                     # 8-byte Folded Reload
	add	s2, s7, a1
	add	s3, s3, s7
	add	s4, a0, s6
	add	s5, a2, s6
	add	s6, s6, s7
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	li	s9, 8
	ld	s10, 72(sp)                     # 8-byte Folded Reload
	ld	s11, 224(sp)                    # 8-byte Folded Reload
	j	.LBB0_22
.LBB0_21:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a7, a7, 1
	addi	a6, a6, 128
	addi	t5, t5, 512
	beq	a7, s9, .LBB0_27
.LBB0_22:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
                                        #       Child Loop BB0_26 Depth 3
	slli	a5, a7, 7
	addi	a3, a5, 128
	add	a4, a1, a5
	mv	s1, t5
	mv	s0, a6
	bltu	a3, a4, .LBB0_25
.LBB0_23:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a4, a0, s1
	#APP
	vle32.v	v0, (a4)

	#NO_APP
	add	a4, t1, s1
	#APP
	vle32.v	v1, (a4)

	#NO_APP
	add	a4, t3, s1
	#APP
	vle32.v	v2, (a4)

	#NO_APP
	add	a4, s4, s1
	#APP
	vle32.v	v3, (a4)

	#NO_APP
	add	a4, a2, s1
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	add	a4, t4, s1
	#APP
	vse32.v	v1, (a4)

	#NO_APP
	flw	ft2, 0(ra)
	flw	ft3, 0(t2)
	add	a4, s7, s1
	#APP
	vfmul.vf	v0, v0, ft2
	vfadd.vf	v0, v0, ft3

	#NO_APP
	#APP
	vfmul.vf	v1, v1, ft2
	vfadd.vf	v1, v1, ft3

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	add	a4, s2, s1
	#APP
	vse32.v	v1, (a4)

	#NO_APP
	add	a4, t6, s1
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	add	a4, s5, s1
	#APP
	vse32.v	v3, (a4)

	#NO_APP
	add	a4, s3, s1
	#APP
	vfmul.vf	v2, v2, ft2
	vfadd.vf	v2, v2, ft3

	#NO_APP
	#APP
	vfmul.vf	v3, v3, ft2
	vfadd.vf	v3, v3, ft3

	#NO_APP
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	add	a4, s6, s1
	#APP
	vse32.v	v3, (a4)

	#NO_APP
	add	s0, s0, a1
	add	a4, a1, s0
	add	s1, s1, t0
	bgeu	a3, a4, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	mv	a5, s0
	bgeu	s0, a3, .LBB0_21
.LBB0_25:                               #   in Loop: Header=BB0_22 Depth=2
	slli	a4, a5, 2
	add	s0, s11, a4
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	add	s1, s1, a4
	add	a4, a4, s10
.LBB0_26:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (s0)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (s1)

	#NO_APP
	flw	ft2, 0(ra)
	flw	ft3, 0(t2)
	#APP
	vfmul.vf	v0, v0, ft2
	vfadd.vf	v0, v0, ft3

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	add	a5, a5, s8
	add	s0, s0, a1
	add	s1, s1, a1
	add	a4, a4, a1
	bltu	a5, a3, .LBB0_26
	j	.LBB0_21
.LBB0_27:                               #   in Loop: Header=BB0_2 Depth=1
	sd	t2, 448(sp)                     # 8-byte Folded Spill
	sd	ra, 456(sp)                     # 8-byte Folded Spill
	ld	a3, 0(sp)                       # 8-byte Folded Reload
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	add	a3, a3, a1
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.LCPI0_3)
	flw	ft2, 0(a3)
	flw	ft3, %pcrel_lo(.Lpcrel_hi3)(a1)
	fmul.s	fa0, ft2, fa0
	fmul.s	ft1, ft1, ft3
	fmul.s	ft0, ft1, ft0
	fadd.s	fa0, ft0, fa0
	fsw	fa0, 0(a3)
	li	a1, 1024
	#APP
	vsetvli	s0, a1, e32, m1, ta, ma
	#NO_APP
	slli	a3, s0, 5
	slli	s8, s0, 1
	slli	s10, s0, 2
	slli	s3, s0, 3
	li	a1, 10
	mul	t2, s0, a1
	li	a1, 11
	mul	s4, s0, a1
	slli	s6, s0, 4
	li	a1, 13
	mul	a1, s0, a1
	sd	a1, 464(sp)                     # 8-byte Folded Spill
	li	a1, 18
	mul	a7, s0, a1
	li	a1, 19
	mul	a4, s0, a1
	li	a1, 20
	mul	a5, s0, a1
	li	a1, 21
	mul	s1, s0, a1
	li	a1, 22
	mul	a6, s0, a1
	li	a1, 23
	mul	s9, s0, a1
	li	a1, 25
	mul	s11, s0, a1
	li	a1, 26
	mul	t6, s0, a1
	li	a1, 27
	mul	t0, s0, a1
	li	a1, 29
	mul	t1, s0, a1
	add	s7, s8, s0
	add	t5, s10, s0
	sub	t3, s3, s8
	sub	t4, s3, s0
	add	s2, s3, s0
	sub	ra, s6, s10
	sub	s5, s6, s8
	sub	a1, s6, s0
	sd	a1, 432(sp)                     # 8-byte Folded Spill
	sd	s6, 416(sp)                     # 8-byte Folded Spill
	add	s6, s6, s0
	slli	a1, t2, 2
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	slli	a1, s4, 2
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	ld	a1, 464(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	slli	a7, a7, 2
	sd	a7, 192(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 2
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	slli	a5, a5, 2
	sd	a5, 176(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 2
	sd	s1, 168(sp)                     # 8-byte Folded Spill
	slli	a6, a6, 2
	sd	a6, 352(sp)                     # 8-byte Folded Spill
	slli	s9, s9, 2
	sd	s9, 296(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 2
	sd	s11, 160(sp)                    # 8-byte Folded Spill
	ld	a4, 224(sp)                     # 8-byte Folded Reload
	slli	t6, t6, 2
	sd	t6, 376(sp)                     # 8-byte Folded Spill
	slli	t0, t0, 2
	sd	t0, 384(sp)                     # 8-byte Folded Spill
	slli	t1, t1, 2
	sd	t1, 152(sp)                     # 8-byte Folded Spill
	slli	s7, s7, 2
	slli	s4, t5, 2
	slli	t3, t3, 2
	slli	t4, t4, 2
	sd	t4, 120(sp)                     # 8-byte Folded Spill
	slli	s2, s2, 2
	sd	s2, 144(sp)                     # 8-byte Folded Spill
	slli	s9, ra, 2
	slli	s5, s5, 2
	ld	a1, 432(sp)                     # 8-byte Folded Reload
	slli	a1, a1, 2
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	mv	t5, s3
	mv	t4, s0
	slli	s3, s6, 2
	sub	a7, a3, t5
	slli	a7, a7, 2
	sub	s1, a3, s10
	slli	s1, s1, 2
	sd	s1, 128(sp)                     # 8-byte Folded Spill
	sub	t1, a3, s8
	slli	s11, t1, 2
	mv	t1, a4
	sd	a3, 464(sp)                     # 8-byte Folded Spill
	sub	s6, a3, s0
	slli	t2, s6, 2
	li	s6, 63
	slli	ra, s10, 2
	ld	s0, 80(sp)                      # 8-byte Folded Reload
	ld	a4, 88(sp)                      # 8-byte Folded Reload
	ld	s1, 96(sp)                      # 8-byte Folded Reload
	sd	t4, 248(sp)                     # 8-byte Folded Spill
	sd	s3, 408(sp)                     # 8-byte Folded Spill
	sd	t5, 400(sp)                     # 8-byte Folded Spill
	sd	s4, 392(sp)                     # 8-byte Folded Spill
	sd	s9, 368(sp)                     # 8-byte Folded Spill
	sd	s7, 360(sp)                     # 8-byte Folded Spill
	sd	s5, 344(sp)                     # 8-byte Folded Spill
	sd	t3, 336(sp)                     # 8-byte Folded Spill
	sd	s11, 304(sp)                    # 8-byte Folded Spill
	j	.LBB0_29
.LBB0_28:                               #   in Loop: Header=BB0_29 Depth=2
	addi	s6, s6, 1
	lui	a3, 32
	add	s1, s1, a3
	add	a4, a4, a3
	add	s0, s0, a3
	li	a1, 94
	beq	s6, a1, .LBB0_1
.LBB0_29:                               #   Parent Loop BB0_2 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
                                        #       Child Loop BB0_35 Depth 3
	li	a1, 1024
	ld	a3, 464(sp)                     # 8-byte Folded Reload
	bltu	a1, a3, .LBB0_33
# %bb.30:                               #   in Loop: Header=BB0_29 Depth=2
	sd	s1, 256(sp)                     # 8-byte Folded Spill
	sd	a4, 272(sp)                     # 8-byte Folded Spill
	sd	s0, 280(sp)                     # 8-byte Folded Spill
	li	s2, 0
	li	a3, 0
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	addi	s3, s6, -62
	slli	s3, s3, 17
	sd	s3, 432(sp)                     # 8-byte Folded Spill
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	t1, 208(sp)                     # 8-byte Folded Reload
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	ld	t6, 192(sp)                     # 8-byte Folded Reload
	ld	a6, 184(sp)                     # 8-byte Folded Reload
	ld	s4, 176(sp)                     # 8-byte Folded Reload
	ld	s5, 168(sp)                     # 8-byte Folded Reload
	ld	s3, 120(sp)                     # 8-byte Folded Reload
	mv	s6, a7
	ld	a7, 160(sp)                     # 8-byte Folded Reload
	ld	t4, 152(sp)                     # 8-byte Folded Reload
	ld	s1, 144(sp)                     # 8-byte Folded Reload
	ld	s7, 136(sp)                     # 8-byte Folded Reload
	ld	t3, 128(sp)                     # 8-byte Folded Reload
.LBB0_31:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	ld	a5, 432(sp)                     # 8-byte Folded Reload
	add	a0, a0, a5
	slli	a3, a3, 2
	slli	a4, s8, 2
	add	a2, a2, a5
	add	a0, a0, a1
	add	a2, a2, a1
	add	s11, a0, a3
	add	s9, a2, a3
	#APP
	vle32.v	v0, (s11)

	#NO_APP
	add	a2, s11, s10
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s11, a4
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	ld	t5, 360(sp)                     # 8-byte Folded Reload
	add	a2, s11, t5
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s9, s10
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (s9)

	#NO_APP
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	ld	a2, 320(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	ld	a0, 456(sp)                     # 8-byte Folded Reload
	flw	fa0, 0(a0)
	ld	a0, 448(sp)                     # 8-byte Folded Reload
	flw	ft0, 0(a0)
	add	a2, a2, a1
	mv	a5, s8
	add	s8, a2, a3
	add	a2, s8, s10
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (s8)

	#NO_APP
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s11, ra
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	ld	a0, 392(sp)                     # 8-byte Folded Reload
	add	a2, s11, a0
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s9, a4
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s9, t5
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	ld	a3, 400(sp)                     # 8-byte Folded Reload
	slli	a3, a3, 2
	add	a4, a4, s8
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a4)

	#NO_APP
	add	a2, s8, t5
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	ld	a4, 336(sp)                     # 8-byte Folded Reload
	add	a2, s11, a4
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, s11, s3
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s9, ra
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s9, a0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s8, ra
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s8, a0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s11, a3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, s11, s1
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s9, a4
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s9, s3
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s8, a4
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s8, s3
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s11, s0
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, s11, t1
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s9, a3
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s9, s1
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	ld	a4, 416(sp)                     # 8-byte Folded Reload
	slli	a4, a4, 2
	add	a3, a3, s8
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a3)

	#NO_APP
	add	a2, s8, s1
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	ld	a0, 368(sp)                     # 8-byte Folded Reload
	add	a2, s11, a0
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, s11, t0
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s9, s0
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s9, t1
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s8, s0
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s8, t1
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	ld	a3, 344(sp)                     # 8-byte Folded Reload
	add	a2, s11, a3
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, s11, s7
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s9, a0
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s9, t0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s8, a0
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s8, t0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s11, a4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	ld	a0, 408(sp)                     # 8-byte Folded Reload
	add	a2, s11, a0
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s9, a3
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s9, s7
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s8, a3
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s8, s7
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s11, t6
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	a2, s11, a6
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s9, a4
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s9, a0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a4, a4, s8
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	add	a2, s8, a0
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s11, s4
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, s11, s5
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s9, t6
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s9, a6
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s8, t6
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s8, a6
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	ld	a0, 352(sp)                     # 8-byte Folded Reload
	add	a2, s11, a0
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	ld	a3, 296(sp)                     # 8-byte Folded Reload
	add	a2, s11, a3
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	flw	fa2, 0(a2)
	ld	a2, 424(sp)                     # 8-byte Folded Reload
	flw	fa1, 0(a2)
	add	a2, s9, s4
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s9, s5
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s8, s4
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s8, s5
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s11, s6
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, s11, a7
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s9, a0
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s9, a3
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s8, a0
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s8, a3
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	ld	a3, 376(sp)                     # 8-byte Folded Reload
	add	a2, s11, a3
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	ld	a0, 384(sp)                     # 8-byte Folded Reload
	add	a2, s11, a0
	#APP
	vle32.v	v3, (a2)

	#NO_APP
	add	a2, s9, s6
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s9, a7
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s8, s6
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s8, a7
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s11, t3
	#APP
	vle32.v	v0, (a2)

	#NO_APP
	add	a2, s11, t4
	#APP
	vle32.v	v1, (a2)

	#NO_APP
	add	a2, s9, a3
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s9, a0
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	add	a2, s8, a3
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	a2, s8, a0
	#APP
	vse32.v	v3, (a2)

	#NO_APP
	ld	a3, 304(sp)                     # 8-byte Folded Reload
	add	a2, s11, a3
	#APP
	vle32.v	v2, (a2)

	#NO_APP
	add	s11, s11, t2
	#APP
	vle32.v	v3, (s11)

	#NO_APP
	add	a2, s9, t3
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vfsub.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s9, t4
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s8, t3
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vfmul.vf	v1, v1, fa0
	vfadd.vf	v1, v1, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a2)

	#NO_APP
	add	a2, s8, t4
	#APP
	vse32.v	v1, (a2)

	#NO_APP
	add	a2, s9, a3
	#APP
	vfsub.vf	v2, v2, fa2
	vfmul.vf	v2, v2, fa1

	#NO_APP
	#APP
	vfsub.vf	v3, v3, fa2
	vfmul.vf	v3, v3, fa1

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	s9, s9, t2
	#APP
	vse32.v	v3, (s9)

	#NO_APP
	ld	a0, 440(sp)                     # 8-byte Folded Reload
	add	a2, s8, a3
	#APP
	vfmul.vf	v2, v2, fa0
	vfadd.vf	v2, v2, ft0

	#NO_APP
	#APP
	vfmul.vf	v3, v3, fa0
	vfadd.vf	v3, v3, ft0

	#NO_APP
	#APP
	vse32.v	v2, (a2)

	#NO_APP
	add	s8, s8, t2
	#APP
	vse32.v	v3, (s8)

	#NO_APP
	mv	s8, a5
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	ld	a4, 464(sp)                     # 8-byte Folded Reload
	add	s2, s2, a4
	add	a4, a4, s2
	mv	a3, s2
	li	a5, 1025
	bltu	a4, a5, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_29 Depth=2
	li	a1, 1023
	ld	t1, 224(sp)                     # 8-byte Folded Reload
	ld	t4, 248(sp)                     # 8-byte Folded Reload
	mv	a7, s6
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	s0, 280(sp)                     # 8-byte Folded Reload
	ld	a4, 272(sp)                     # 8-byte Folded Reload
	ld	s1, 256(sp)                     # 8-byte Folded Reload
	bltu	a1, s2, .LBB0_28
	j	.LBB0_34
.LBB0_33:                               #   in Loop: Header=BB0_29 Depth=2
	li	s2, 0
.LBB0_34:                               #   in Loop: Header=BB0_29 Depth=2
	slli	a5, s2, 2
	mv	t0, s1
	add	a3, s1, a5
	mv	t6, a4
	add	a4, a4, a5
	mv	a6, s0
	add	a5, a5, s0
	li	a1, 1024
	ld	s1, 456(sp)                     # 8-byte Folded Reload
	ld	s0, 448(sp)                     # 8-byte Folded Reload
.LBB0_35:                               #   Parent Loop BB0_2 Depth=1
                                        #     Parent Loop BB0_29 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v0, (a3)

	#NO_APP
	#APP
	vfsub.vf	v0, v0, fa2
	vfmul.vf	v0, v0, fa1

	#NO_APP
	#APP
	vse32.v	v0, (a4)

	#NO_APP
	flw	fa0, 0(s1)
	flw	ft0, 0(s0)
	#APP
	vfmul.vf	v0, v0, fa0
	vfadd.vf	v0, v0, ft0

	#NO_APP
	#APP
	vse32.v	v0, (a5)

	#NO_APP
	add	s2, s2, t4
	add	a3, a3, s10
	add	a4, a4, s10
	add	a5, a5, s10
	bltu	s2, a1, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_29 Depth=2
	mv	s0, a6
	mv	a4, t6
	mv	s1, t0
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
