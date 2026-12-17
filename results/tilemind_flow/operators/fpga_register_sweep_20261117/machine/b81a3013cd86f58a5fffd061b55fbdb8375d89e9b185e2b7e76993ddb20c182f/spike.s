	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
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
	addi	sp, sp, -448
	sd	ra, 440(sp)                     # 8-byte Folded Spill
	sd	s0, 432(sp)                     # 8-byte Folded Spill
	sd	s1, 424(sp)                     # 8-byte Folded Spill
	sd	s2, 416(sp)                     # 8-byte Folded Spill
	sd	s3, 408(sp)                     # 8-byte Folded Spill
	sd	s4, 400(sp)                     # 8-byte Folded Spill
	sd	s5, 392(sp)                     # 8-byte Folded Spill
	sd	s6, 384(sp)                     # 8-byte Folded Spill
	sd	s7, 376(sp)                     # 8-byte Folded Spill
	sd	s8, 368(sp)                     # 8-byte Folded Spill
	sd	s9, 360(sp)                     # 8-byte Folded Spill
	sd	s10, 352(sp)                    # 8-byte Folded Spill
	sd	s11, 344(sp)                    # 8-byte Folded Spill
	fsd	fs0, 336(sp)                    # 8-byte Folded Spill
	fsd	fs1, 328(sp)                    # 8-byte Folded Spill
	fsd	fs2, 320(sp)                    # 8-byte Folded Spill
	fsd	fs3, 312(sp)                    # 8-byte Folded Spill
	fsd	fs4, 304(sp)                    # 8-byte Folded Spill
	fsd	fs5, 296(sp)                    # 8-byte Folded Spill
	li	t6, 0
	li	a5, 0
	li	s3, 0
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(I)
	lui	s6, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(Y)
	lui	t0, 257
	fmv.w.x	fs0, zero
	lui	a6, 233472
	lui	a7, 260096
	addi	s11, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	s2, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	s0, a3, %pcrel_lo(.Lpcrel_hi2)
	addiw	a1, t0, 4
	addiw	a2, s6, 4
	addiw	a3, t0, 8
	addiw	s1, s6, 8
	addiw	a0, t0, 12
	addiw	t1, s6, 12
	fmv.w.x	fs1, a6
	fmv.w.x	fs2, a7
	add	a4, s11, t0
	sd	a4, 272(sp)                     # 8-byte Folded Spill
	add	a4, s2, t0
	sd	a4, 264(sp)                     # 8-byte Folded Spill
	add	t0, t0, s0
	sd	t0, 256(sp)                     # 8-byte Folded Spill
	add	s7, s0, a1
	add	a4, s2, a1
	sd	a4, 248(sp)                     # 8-byte Folded Spill
	add	a1, a1, s11
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	add	a1, s0, a2
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	add	a1, s2, a2
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	add	a2, a2, s11
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	add	s5, s0, a3
	add	a1, s2, a3
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	add	a3, a3, s11
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	add	a1, s0, s1
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	add	a1, s2, s1
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	add	s1, s1, s11
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	add	s8, s0, a0
	add	s10, s2, a0
	add	a0, a0, s11
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	add	a0, s0, t1
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	add	a0, s2, t1
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	add	t1, t1, s11
	sd	t1, 144(sp)                     # 8-byte Folded Spill
	li	t0, 4
	li	s9, 256
	lui	t1, 2
	lui	t2, 3
	lui	t3, 4
	lui	t4, 5
	lui	t5, 6
	lui	ra, 7
	lui	s4, 16
	lui	a0, 256
	addiw	a0, a0, 256
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	add	a0, s11, s6
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	add	a0, s2, s6
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	add	s0, s0, s6
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	sd	s2, 104(sp)                     # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #     Child Loop BB0_14 Depth 2
                                        #     Child Loop BB0_16 Depth 2
                                        #     Child Loop BB0_18 Depth 2
                                        #     Child Loop BB0_20 Depth 2
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #     Child Loop BB0_26 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #     Child Loop BB0_30 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #     Child Loop BB0_34 Depth 2
                                        #       Child Loop BB0_35 Depth 3
	sd	s10, 64(sp)                     # 8-byte Folded Spill
	sd	s8, 72(sp)                      # 8-byte Folded Spill
	sd	s5, 80(sp)                      # 8-byte Folded Spill
	sd	s7, 112(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a6, a5, 4
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	addi	s10, a0, %pcrel_lo(.Lpcrel_hi3)
	add	a6, a6, s10
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	sd	a6, 88(sp)                      # 8-byte Folded Spill
	addi	a1, a6, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	sd	a5, 96(sp)                      # 8-byte Folded Spill
	slli	a5, a5, 2
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	sd	t6, 280(sp)                     # 8-byte Folded Spill
	mv	a0, t6
	mv	a4, s3
	sd	s10, 288(sp)                    # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, a4, 2
	add	a5, a5, s10
	flw	fa5, 256(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	s1, 32
	mv	s0, a0
	lui	s7, 8
	lui	s2, 9
	lui	a6, 10
	lui	s10, 11
	lui	s5, 12
	lui	s8, 13
	lui	t6, 14
	lui	a7, 15
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a3, s11, s0
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	add	a2, a3, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, t1
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, t2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, t5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, s7
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, s2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	add	a2, a3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a3, a3, a7
	#APP
	vlse32.v	v1, (a3), s9
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s1, s1, -1
	add	s0, s0, s4
	bnez	s1, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a4, a4, 1
	fsw	fa5, 256(a5)
	addi	a0, a0, 4
	ld	s10, 288(sp)                    # 8-byte Folded Reload
	bne	a4, t0, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	slli	a3, a3, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	add	a1, s10, a3
	flw	fs4, %pcrel_lo(.Lpcrel_hi4)(a0)
	flw	fs3, %pcrel_lo(.Lpcrel_hi5)(a2)
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	addi	a2, a1, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	addi	a0, a1, 768
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	ld	a7, 280(sp)                     # 8-byte Folded Reload
	mv	s2, s3
	lui	a6, 8
	lui	s7, 9
	lui	s5, 10
	lui	s8, 11
	lui	t6, 12
	lui	a2, 13
	lui	s1, 14
	lui	s0, 15
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a3, s2, 2
	add	a3, a3, s10
	flw	fa5, 0(a3)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a4, 32
	mv	a1, a7
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a5, s11, a1
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s6
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, t1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, t2
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, t3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, t4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, t5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, ra
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, a6
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s7
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s8
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, t6
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, a2
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s9
	#NO_APP
	flw	fa5, 512(a3)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a5, a5, s0
	#APP
	vlse32.v	v1, (a5), s9
	#NO_APP
	flw	fa5, 512(a3)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a4, a4, -1
	add	a1, a1, s4
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	s2, s2, 1
	fsw	fa5, 0(a3)
	addi	a7, a7, 4
	bne	s2, t0, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	addi	a0, s10, 1024
	mv	s0, s10
	slli	s10, s3, 2
	ld	a1, 88(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	add	s7, a0, s1
	add	a0, a0, s10
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s7)
	#NO_APP
	flw	fa5, 0(a0)
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi6)(a0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	sd	t0, 56(sp)                      # 8-byte Folded Spill
	beqz	a0, .LBB0_38
.LBB0_10:                               #   in Loop: Header=BB0_1 Depth=1
	add	s6, s0, s10
	flw	fa5, 1028(s6)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 1280(s6)
	beqz	a0, .LBB0_39
.LBB0_11:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 1
	flw	fa5, 1032(s6)
	fdiv.s	fa4, fs2, fa0
	slli	a0, a0, 2
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	add	s5, s0, a0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 1280(s5)
	beqz	a0, .LBB0_40
.LBB0_12:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 2
	flw	fa5, 1036(s6)
	fdiv.s	fa4, fs2, fa0
	slli	a0, a0, 2
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	add	s8, s0, a0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 1280(s8)
	beqz	a0, .LBB0_41
.LBB0_13:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s3, 88(sp)                      # 8-byte Folded Spill
	addi	a6, s3, 3
	fdiv.s	fa5, fs2, fa0
	addi	t4, s0, 1280
	add	t3, s11, s1
	ld	s3, 104(sp)                     # 8-byte Folded Reload
	add	a2, s3, s1
	addi	t2, s0, 1536
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
	ld	t5, 8(sp)                       # 8-byte Folded Reload
	add	a4, t5, s1
.Lpcrel_hi8:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	addi	a7, s0, 512
	add	t1, s11, s4
	slli	a6, a6, 2
	add	s0, t4, s1
	add	a0, t2, s1
	addi	s2, a3, %pcrel_lo(.Lpcrel_hi7)
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	add	ra, t4, a6
	fsw	fa5, 0(ra)
	flw	fa5, %pcrel_lo(.Lpcrel_hi8)(a5)
	add	t0, a7, s10
	add	a3, t1, s10
	add	a5, s2, s1
	addi	a1, a5, 256
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a3), s4
	#NO_APP
	flw	fa5, 0(t0)
	add	a0, t4, s10
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	add	t3, s3, s4
	add	a2, t2, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a2)
	mv	a6, t5
	add	t5, t5, s4
	lui	s7, 272
	add	t6, s11, s7
	add	a3, s2, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	add	a1, t3, s10
	add	a4, t5, s10
	add	a5, t6, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a4), s4
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s4
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	add	s3, s3, s7
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a2)
	add	s7, s7, a6
	addi	a1, s10, 4
	add	a0, s3, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	add	s0, s7, s10
	add	a5, a7, a1
	add	a4, t1, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s4
	#NO_APP
	#APP
	vsse32.v	v4, (s0), s4
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s4
	#NO_APP
	flw	fa5, 0(a5)
	add	a0, t4, a1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	add	a4, t2, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a4)
	add	s1, s2, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s1)
	add	s0, t3, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s0), s4
	#NO_APP
	add	s0, t5, a1
	#APP
	vsse32.v	v4, (s0), s4
	#NO_APP
	add	s0, t6, a1
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (s0), s4
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a4)
	addi	s0, s10, 8
	add	a0, s3, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s1)
	add	a1, a1, s7
	add	a4, a7, s0
	add	a5, t1, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a1), s4
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s4
	#NO_APP
	flw	fa5, 0(a4)
	add	a0, t4, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	add	a1, t2, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a1)
	add	a5, s2, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a5)
	add	s1, t3, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s1), s4
	#NO_APP
	add	s1, t5, s0
	#APP
	vsse32.v	v4, (s1), s4
	#NO_APP
	add	s1, t6, s0
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (s1), s4
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a5)
	add	a0, s3, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s4
	#NO_APP
	add	s0, s0, s7
	#APP
	vsse32.v	v4, (s0), s4
	#NO_APP
	addi	s10, s10, 12
	add	a7, a7, s10
	add	t1, t1, s10
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (t1), s4
	#NO_APP
	flw	fa5, 0(a7)
	add	t4, t4, s10
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t4)
	add	t2, t2, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t2)
	add	a0, s2, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	add	t3, t3, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (t3), s4
	#NO_APP
	add	t5, t5, s10
	#APP
	vsse32.v	v4, (t5), s4
	#NO_APP
	add	t6, t6, s10
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (t6), s4
	#NO_APP
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	add	s3, s3, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s3), s4
	#NO_APP
	add	s7, s7, s10
	#APP
	vsse32.v	v4, (s7), s4
	#NO_APP
	mv	t5, a6
	ld	t4, 104(sp)                     # 8-byte Folded Reload
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, 15
	ld	t3, 280(sp)                     # 8-byte Folded Reload
	mv	a1, t3
	ld	t1, 0(sp)                       # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a4, s11, a1
	addi	a5, a4, 256
	#APP
	vlse32.v	v1, (a5), s4
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a2)
	add	a5, t4, a1
	add	a7, t5, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	addi	s0, a5, 256
	addi	s1, a7, 256
	add	a4, a4, t1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s0), s4
	#NO_APP
	#APP
	vsse32.v	v4, (s1), s4
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s4
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	add	a5, a5, t1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s4
	#NO_APP
	add	a7, a7, t1
	#APP
	vsse32.v	v4, (a7), s4
	#NO_APP
	addi	a0, a0, -1
	addi	a1, a1, 256
	bnez	a0, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s3, 40(sp)                      # 8-byte Folded Reload
	add	s3, s3, s2
	li	a4, 15
	mv	a0, t3
	lui	t6, 256
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a1, s11, a0
	addi	a5, a1, 260
	#APP
	vlse32.v	v1, (a5), s4
	#NO_APP
	flw	fa5, 512(s5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s5)
	add	t1, t4, a0
	add	a7, t5, a0
	addiw	s0, t6, 260
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s3)
	addi	s1, t1, 260
	addi	a5, a7, 260
	add	a1, a1, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s1), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a5), s4
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s4
	#NO_APP
	flw	fa5, 512(s5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s3)
	add	t1, t1, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (t1), s4
	#NO_APP
	add	a7, a7, s0
	#APP
	vsse32.v	v4, (a7), s4
	#NO_APP
	addi	a4, a4, -1
	addi	a0, a0, 256
	bnez	a4, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a7, 48(sp)                      # 8-byte Folded Reload
	add	a7, a7, s2
	li	a4, 15
	mv	a0, t3
	ld	s7, 288(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a1, s11, a0
	addi	a5, a1, 264
	#APP
	vlse32.v	v1, (a5), s4
	#NO_APP
	flw	fa5, 512(s8)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s8)
	add	t2, t4, a0
	add	t1, t5, a0
	addiw	s0, t6, 264
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a7)
	addi	s1, t2, 264
	addi	a5, t1, 264
	add	a1, a1, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s1), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a5), s4
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s4
	#NO_APP
	flw	fa5, 512(s8)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a7)
	add	t2, t2, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (t2), s4
	#NO_APP
	add	t1, t1, s0
	#APP
	vsse32.v	v4, (t1), s4
	#NO_APP
	addi	a4, a4, -1
	addi	a0, a0, 256
	bnez	a4, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	add	a4, s7, a6
	add	a6, a6, s2
	li	s1, 15
	mv	a0, t3
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	t3, s11, a0
	addi	a5, t3, 268
	#APP
	vlse32.v	v1, (a5), s4
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(a4)
	add	t2, t4, a0
	add	t1, t5, a0
	addiw	s0, t6, 268
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	addi	a5, t2, 268
	addi	a1, t1, 268
	add	t3, t3, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a1), s4
	#NO_APP
	#APP
	vlse32.v	v1, (t3), s4
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	add	t2, t2, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (t2), s4
	#NO_APP
	add	t1, t1, s0
	#APP
	vsse32.v	v4, (t1), s4
	#NO_APP
	addi	s1, s1, -1
	addi	a0, a0, 256
	bnez	s1, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a5, 63
	ld	t6, 256(sp)                     # 8-byte Folded Reload
	ld	t1, 264(sp)                     # 8-byte Folded Reload
	ld	s10, 272(sp)                    # 8-byte Folded Reload
	ld	s7, 120(sp)                     # 8-byte Folded Reload
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	ld	t5, 136(sp)                     # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	s1, 16
	mv	a0, t6
	mv	a1, t1
	mv	t2, s10
	mv	t3, s7
	mv	t4, s2
	mv	s0, t5
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (s0), s4
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (t4), s4
	#NO_APP
	#APP
	vsse32.v	v4, (t3), s4
	#NO_APP
	#APP
	vlse32.v	v1, (t2), s4
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	addi	s0, s0, 256
	addi	t4, t4, 256
	addi	t3, t3, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a0), s4
	#NO_APP
	addi	t2, t2, 256
	addi	a1, a1, 256
	addi	s1, s1, -1
	addi	a0, a0, 256
	bnez	s1, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a5, a5, 1
	lui	a0, 1
	add	t5, t5, a0
	add	s2, s2, a0
	add	s7, s7, a0
	add	s10, s10, a0
	add	t1, t1, a0
	add	t6, t6, a0
	li	a0, 78
	bne	a5, a0, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	li	t6, 63
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	ld	t1, 224(sp)                     # 8-byte Folded Reload
	ld	t2, 232(sp)                     # 8-byte Folded Reload
	ld	t3, 240(sp)                     # 8-byte Folded Reload
	ld	t4, 248(sp)                     # 8-byte Folded Reload
	ld	t5, 112(sp)                     # 8-byte Folded Reload
	ld	s7, 280(sp)                     # 8-byte Folded Reload
	lui	s6, 1
	li	s2, 78
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	s1, 16
	mv	a1, t0
	mv	a0, t1
	mv	a2, t2
	mv	a3, t3
	mv	a5, t4
	mv	s0, t5
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a1), s4
	#NO_APP
	flw	fa5, 512(s5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a2), s4
	#NO_APP
	#APP
	vlse32.v	v1, (a3), s4
	#NO_APP
	flw	fa5, 512(s5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s3)
	addi	s1, s1, -1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s4
	#NO_APP
	addi	a5, a5, 256
	#APP
	vsse32.v	v4, (s0), s4
	#NO_APP
	addi	s0, s0, 256
	addi	a3, a3, 256
	addi	a2, a2, 256
	addi	a0, a0, 256
	addi	a1, a1, 256
	bnez	s1, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	t6, t6, 1
	add	t5, t5, s6
	add	t4, t4, s6
	add	t3, t3, s6
	add	t2, t2, s6
	add	t1, t1, s6
	add	t0, t0, s6
	bne	t6, s2, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	t5, 63
	ld	t0, 176(sp)                     # 8-byte Folded Reload
	ld	t1, 184(sp)                     # 8-byte Folded Reload
	ld	t2, 192(sp)                     # 8-byte Folded Reload
	ld	t3, 200(sp)                     # 8-byte Folded Reload
	ld	t4, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	mv	t6, s5
	ld	s3, 88(sp)                      # 8-byte Folded Reload
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	a3, 16
	mv	s1, t0
	mv	a0, t1
	mv	s0, t2
	mv	a1, t3
	mv	a5, t4
	mv	a2, t6
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (s1), s4
	#NO_APP
	flw	fa5, 512(s8)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s4
	#NO_APP
	#APP
	vsse32.v	v4, (s0), s4
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s4
	#NO_APP
	flw	fa5, 512(s8)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a7)
	addi	a3, a3, -1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s4
	#NO_APP
	addi	a5, a5, 256
	#APP
	vsse32.v	v4, (a2), s4
	#NO_APP
	addi	a2, a2, 256
	addi	a1, a1, 256
	addi	s0, s0, 256
	addi	a0, a0, 256
	addi	s1, s1, 256
	bnez	a3, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	t5, t5, 1
	add	t6, t6, s6
	add	t4, t4, s6
	add	t3, t3, s6
	add	t2, t2, s6
	add	t1, t1, s6
	add	t0, t0, s6
	bne	t5, s2, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 63
	ld	t0, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 152(sp)                     # 8-byte Folded Reload
	ld	t2, 160(sp)                     # 8-byte Folded Reload
	ld	t3, 168(sp)                     # 8-byte Folded Reload
	ld	t4, 64(sp)                      # 8-byte Folded Reload
	mv	s10, t4
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	mv	t5, s8
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_35 Depth 3
	li	a2, 16
	mv	a3, t0
	mv	a0, t1
	mv	a5, t2
	mv	s1, t3
	mv	s0, t4
	mv	a1, t5
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a3), s4
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s4
	#NO_APP
	#APP
	vsse32.v	v4, (a5), s4
	#NO_APP
	#APP
	vlse32.v	v1, (s1), s4
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 1536(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	addi	a2, a2, -1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s0), s4
	#NO_APP
	addi	s0, s0, 256
	#APP
	vsse32.v	v4, (a1), s4
	#NO_APP
	addi	a1, a1, 256
	addi	s1, s1, 256
	addi	a5, a5, 256
	addi	a0, a0, 256
	addi	a3, a3, 256
	bnez	a2, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	a7, a7, 1
	add	t5, t5, s6
	add	t4, t4, s6
	add	t3, t3, s6
	add	t2, t2, s6
	add	t1, t1, s6
	add	t0, t0, s6
	bne	a7, s2, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 1
	addi	s3, s3, 4
	ld	t0, 56(sp)                      # 8-byte Folded Reload
	addi	t0, t0, 4
	addi	t6, s7, 16
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	s7, 112(sp)                     # 8-byte Folded Reload
	addi	s7, s7, 16
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	addi	s5, s5, 16
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	addi	s8, s8, 16
	addi	s10, s10, 16
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	lui	t1, 2
	lui	t2, 3
	lui	t3, 4
	lui	t4, 5
	lui	t5, 6
	lui	ra, 7
	li	a0, 16
	bne	a5, a0, .LBB0_1
	j	.LBB0_42
.LBB0_38:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	j	.LBB0_10
.LBB0_39:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	j	.LBB0_11
.LBB0_40:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	j	.LBB0_12
.LBB0_41:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	j	.LBB0_13
.LBB0_42:
	ld	ra, 440(sp)                     # 8-byte Folded Reload
	ld	s0, 432(sp)                     # 8-byte Folded Reload
	ld	s1, 424(sp)                     # 8-byte Folded Reload
	ld	s2, 416(sp)                     # 8-byte Folded Reload
	ld	s3, 408(sp)                     # 8-byte Folded Reload
	ld	s4, 400(sp)                     # 8-byte Folded Reload
	ld	s5, 392(sp)                     # 8-byte Folded Reload
	ld	s6, 384(sp)                     # 8-byte Folded Reload
	ld	s7, 376(sp)                     # 8-byte Folded Reload
	ld	s8, 368(sp)                     # 8-byte Folded Reload
	ld	s9, 360(sp)                     # 8-byte Folded Reload
	ld	s10, 352(sp)                    # 8-byte Folded Reload
	ld	s11, 344(sp)                    # 8-byte Folded Reload
	fld	fs0, 336(sp)                    # 8-byte Folded Reload
	fld	fs1, 328(sp)                    # 8-byte Folded Reload
	fld	fs2, 320(sp)                    # 8-byte Folded Reload
	fld	fs3, 312(sp)                    # 8-byte Folded Reload
	fld	fs4, 304(sp)                    # 8-byte Folded Reload
	fld	fs5, 296(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 448
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2097152
	.size	I, 2097152

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	2097152
	.size	Xnorm, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	2097152
	.size	Y, 2097152

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	2097152
	.size	DY, 2097152

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	2097152
	.size	DXnorm, 2097152

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	256
	.size	DG, 256

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	256
	.size	DB, 256

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	256
	.size	S1, 256

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	256
	.size	S2, 256

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1792
	.size	.L_MergedGlobals, 1792

	.type	.L_MergedGlobals.1,@object      # @_MergedGlobals.1
	.section	.bss..L_MergedGlobals.1,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals.1:
	.zero	512
	.size	.L_MergedGlobals.1, 512

	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals
	.size	bn_sqsum, 256
	.globl	bn_sum
.set bn_sum, .L_MergedGlobals+256
	.size	bn_sum, 256
	.globl	bn_mean
.set bn_mean, .L_MergedGlobals+512
	.size	bn_mean, 256
	.globl	running_mean
.set running_mean, .L_MergedGlobals+768
	.size	running_mean, 256
	.globl	bn_var
.set bn_var, .L_MergedGlobals+1024
	.size	bn_var, 256
	.globl	invstd
.set invstd, .L_MergedGlobals+1280
	.size	invstd, 256
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+1536
	.size	bn_gamma, 256
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals.1
	.size	bn_beta, 256
	.globl	running_var
.set running_var, .L_MergedGlobals.1+256
	.size	running_var, 256
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Xnorm
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
