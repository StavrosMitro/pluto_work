	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -544
	sd	ra, 536(sp)                     # 8-byte Folded Spill
	sd	s0, 528(sp)                     # 8-byte Folded Spill
	sd	s1, 520(sp)                     # 8-byte Folded Spill
	sd	s2, 512(sp)                     # 8-byte Folded Spill
	sd	s3, 504(sp)                     # 8-byte Folded Spill
	sd	s4, 496(sp)                     # 8-byte Folded Spill
	sd	s5, 488(sp)                     # 8-byte Folded Spill
	sd	s6, 480(sp)                     # 8-byte Folded Spill
	sd	s7, 472(sp)                     # 8-byte Folded Spill
	sd	s8, 464(sp)                     # 8-byte Folded Spill
	sd	s9, 456(sp)                     # 8-byte Folded Spill
	sd	s10, 448(sp)                    # 8-byte Folded Spill
	sd	s11, 440(sp)                    # 8-byte Folded Spill
	li	t2, 0
	li	s11, 0
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(I)
	lui	t0, 256
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(Y)
	lui	t1, 257
	lui	t3, 1
	fmv.w.x	fa5, zero
	fsw	fa5, 12(sp)                     # 4-byte Folded Spill
	lui	a6, 233472
	lui	a7, 260096
	addi	s2, a1, %pcrel_lo(.Lpcrel_hi0)
	addiw	a0, t0, 4
	addi	s6, a3, %pcrel_lo(.Lpcrel_hi1)
	addi	a1, a4, %pcrel_lo(.Lpcrel_hi2)
	addiw	a3, t0, 1028
	addiw	a4, t1, -2044
	addiw	s0, t3, -2044
	addiw	a5, t1, -1020
	addiw	s1, t3, -1020
	addiw	t5, t0, 64
	addiw	t4, t0, 1088
	addiw	t0, t1, -1984
	addiw	t1, t1, -960
	fmv.w.x	fa4, a6
	fmv.w.x	fa3, a7
	add	a2, s2, a0
	sd	a2, 408(sp)                     # 8-byte Folded Spill
	add	a2, s6, a0
	sd	a2, 400(sp)                     # 8-byte Folded Spill
	add	a2, a1, a0
	add	a0, a1, a3
	sd	a0, 392(sp)                     # 8-byte Folded Spill
	add	a0, s6, a3
	sd	a0, 384(sp)                     # 8-byte Folded Spill
	add	a3, a3, s2
	sd	a3, 376(sp)                     # 8-byte Folded Spill
	add	a0, a1, a4
	sd	a0, 368(sp)                     # 8-byte Folded Spill
	add	a0, a1, s0
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	add	a0, s6, a4
	sd	a0, 352(sp)                     # 8-byte Folded Spill
	add	a0, s6, s0
	sd	a0, 344(sp)                     # 8-byte Folded Spill
	add	a4, a4, s2
	sd	a4, 336(sp)                     # 8-byte Folded Spill
	add	s0, s0, s2
	add	a0, a1, a5
	sd	a0, 328(sp)                     # 8-byte Folded Spill
	add	a0, a1, s1
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	add	a0, s6, a5
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	add	a0, s6, s1
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	add	a5, a5, s2
	sd	a5, 296(sp)                     # 8-byte Folded Spill
	add	s1, s1, s2
	add	a0, s2, t5
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	add	a0, s6, t5
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	add	t5, t5, a1
	sd	t5, 272(sp)                     # 8-byte Folded Spill
	add	s8, a1, t4
	add	s9, s6, t4
	add	t4, t4, s2
	sd	t4, 264(sp)                     # 8-byte Folded Spill
	add	t6, a1, t0
	add	s5, s6, t0
	add	s7, s2, t0
	addiw	a0, t3, -1984
	add	ra, a1, a0
	add	a3, s6, a0
	sd	a3, 256(sp)                     # 8-byte Folded Spill
	add	a0, a0, s2
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	t0, a1, t1
	add	s3, s6, t1
	add	t1, t1, s2
	addiw	a0, t3, -960
	mv	t3, a2
	add	a2, a1, a0
	sd	a2, 240(sp)                     # 8-byte Folded Spill
	add	a2, s6, a0
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	add	a0, a0, s2
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	li	a6, 4
	lui	s10, 16
	li	s4, 64
	fsw	fa4, 8(sp)                      # 4-byte Folded Spill
	fsw	fa3, 436(sp)                    # 4-byte Folded Spill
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
	sd	s5, 144(sp)                     # 8-byte Folded Spill
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	sd	s0, 200(sp)                     # 8-byte Folded Spill
	sd	a1, 416(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a0, t2, 4
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.L_MergedGlobals)
	flw	fa5, 12(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s5, a1, %pcrel_lo(.Lpcrel_hi3)
	add	a0, a0, s5
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, a0, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	slli	a7, t2, 2
	mv	s1, s2
	mv	a3, s11
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a4, a3, 2
	add	a4, a4, s5
	flw	fa5, 256(a4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a5, 32
	mv	a2, s1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	s0, a2, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a2, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s0, a2, 960
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a5, a5, -1
	add	a2, a2, s10
	bnez	a5, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a3, a3, 1
	fsw	fa5, 256(a4)
	addi	s1, s1, 1024
	bne	a3, a6, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	s1, a7, 2
.Lpcrel_hi4:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a3, %pcrel_hi(.LCPI0_1)
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s5, s1
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a2)
	flw	fa5, %pcrel_lo(.Lpcrel_hi5)(a3)
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	addi	a2, a1, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	fsw	fa3, 88(sp)                     # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa3
	#NO_APP
	addi	a1, a1, 768
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	fsw	fa5, 92(sp)                     # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	sd	a2, 72(sp)                      # 8-byte Folded Spill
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
	vse32.v	v1, (a1)
	#NO_APP
	mv	a1, s2
	mv	a2, s11
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a3, a2, 2
	add	a3, a3, s5
	flw	fa5, 0(a3)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a4, 32
	mv	a5, a1
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 64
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 128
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 192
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 256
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 320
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 384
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 448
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 512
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 576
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 640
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 704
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 768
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 832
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
	vle32.v	v1, (s0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	s0, a5, 896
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
	vle32.v	v1, (s0)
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
	addi	s0, a5, 960
	#APP
	vle32.v	v1, (s0)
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
	add	a5, a5, s10
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a2, a2, 1
	fsw	fa5, 0(a3)
	addi	a1, a1, 1024
	bne	a2, a6, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	mv	s0, s9
	mv	s9, a7
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	sd	t1, 104(sp)                     # 8-byte Folded Spill
	sd	t0, 120(sp)                     # 8-byte Folded Spill
	sd	ra, 128(sp)                     # 8-byte Folded Spill
	sd	t6, 152(sp)                     # 8-byte Folded Spill
	sd	s8, 168(sp)                     # 8-byte Folded Spill
	sd	t3, 208(sp)                     # 8-byte Folded Spill
	sd	s6, 216(sp)                     # 8-byte Folded Spill
	sd	t2, 184(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	addi	a1, s5, 1024
	slli	s6, s11, 2
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	add	s1, s1, a1
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	add	a1, a1, s6
	lw	a0, 0(a1)
	call	__extendsfdf2
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	s1, %pcrel_lo(.Lpcrel_hi6)(a1)
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_38
.LBB0_10:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s7, 136(sp)                     # 8-byte Folded Spill
	add	s8, s5, s6
	lw	a0, 1028(s8)
	flw	fa4, 436(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1280(s8)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_39
.LBB0_11:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s3, 112(sp)                     # 8-byte Folded Spill
	addi	s7, s11, 1
	flw	fa4, 436(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1032(s8)
	sd	s7, 32(sp)                      # 8-byte Folded Spill
	slli	s7, s7, 2
	sd	s7, 48(sp)                      # 8-byte Folded Spill
	add	s7, s7, s5
	fsw	fa5, 1280(s7)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_40
.LBB0_12:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	sd	s2, 424(sp)                     # 8-byte Folded Spill
	addi	s3, s11, 2
	flw	fa4, 436(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1036(s8)
	sd	s3, 56(sp)                      # 8-byte Folded Spill
	slli	s3, s3, 2
	sd	s3, 64(sp)                      # 8-byte Folded Spill
	add	s3, s3, s5
	fsw	fa5, 1280(s3)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_41
.LBB0_13:                               #   in Loop: Header=BB0_1 Depth=1
	addi	s0, s11, 3
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	flw	fa3, 436(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	addi	a6, s5, 1280
	slli	a1, s9, 10
.Lpcrel_hi7:
	auipc	t0, %pcrel_hi(I)
.Lpcrel_hi8:
	auipc	a7, %pcrel_hi(Xnorm)
	addi	s2, s5, 1536
.Lpcrel_hi9:
	auipc	t2, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi10:
	auipc	a5, %pcrel_hi(Y)
.Lpcrel_hi11:
	auipc	a4, %pcrel_hi(.LCPI0_3)
	addi	a2, s5, 512
	sd	s11, 176(sp)                    # 8-byte Folded Spill
	slli	a0, s11, 10
	slli	s0, s0, 2
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	addi	t0, t0, %pcrel_lo(.Lpcrel_hi7)
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	add	s1, a6, a3
	addi	t3, a7, %pcrel_lo(.Lpcrel_hi8)
	add	t1, s2, a3
	addi	s11, t2, %pcrel_lo(.Lpcrel_hi9)
	addi	t4, a5, %pcrel_lo(.Lpcrel_hi10)
	add	a6, a6, s0
	fsw	fa5, 0(a6)
	flw	fa5, %pcrel_lo(.Lpcrel_hi11)(a4)
	add	a7, a2, s6
	mv	t2, a2
	add	a4, t0, a1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	li	a2, 1024
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	add	a4, t3, a1
	add	a5, s11, a3
	add	a1, a1, t4
	ld	a3, 72(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	add	t5, t0, s10
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a5, 256
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	add	a3, t5, a0
	#APP
	vlse32.v	v2, (a4), a2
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
	vsse32.v	v2, (a1), a2
	#NO_APP
	flw	fa4, 88(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa4, 92(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a1)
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
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a3), s10
	#NO_APP
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s8)
	add	a3, s2, s6
	add	a4, s11, s6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a3)
	add	s6, t3, s10
	add	a5, t4, s10
	lui	t1, 272
	add	s9, t0, t1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	add	a1, s6, a0
	add	a2, a5, a0
	mv	t0, a5
	add	a5, s9, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	#APP
	vsse32.v	v4, (a2), s10
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s10
	#NO_APP
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s8)
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	slli	s0, s0, 10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a3)
	ld	s5, 48(sp)                      # 8-byte Folded Reload
	mv	s1, t2
	add	ra, t2, s5
	add	t3, t3, t1
	add	a5, t4, t1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	add	a2, t3, a0
	add	a0, a0, a5
	add	a1, t5, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s10
	#NO_APP
	#APP
	vsse32.v	v4, (a0), s10
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s7)
	add	t6, s2, s5
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t6)
	add	s5, s5, s11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s5)
	add	a0, s6, s0
	mv	a2, t0
	add	a1, t0, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s10
	#NO_APP
	add	a0, s9, s0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s10
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t6)
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s5)
	ld	t1, 64(sp)                      # 8-byte Folded Reload
	add	t2, t2, t1
	add	a1, t3, s0
	add	s0, s0, a5
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, t5, a0
	#APP
	vsse32.v	v4, (s0), s10
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s3)
	add	t0, s2, t1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	add	t1, t1, s11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	a1, s6, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, a2, a0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	add	a1, s9, a0
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	a1, t3, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a0, a0, a5
	#APP
	vsse32.v	v4, (a0), s10
	#NO_APP
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 10
	add	t5, t5, a0
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (t5), s10
	#NO_APP
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	add	t5, s1, a1
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	add	t4, s2, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t4)
	add	s11, s11, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s11)
	add	s6, s6, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s6), s10
	#NO_APP
	add	a1, a2, a0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	add	s1, s9, a0
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (s1), s10
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s11)
	add	t3, t3, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (t3), s10
	#NO_APP
	add	a0, a0, a5
	#APP
	vsse32.v	v4, (a0), s10
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, 0
	ld	s0, 424(sp)                     # 8-byte Folded Reload
	ld	s6, 216(sp)                     # 8-byte Folded Reload
	ld	s9, 416(sp)                     # 8-byte Folded Reload
	ld	t3, 408(sp)                     # 8-byte Folded Reload
	ld	a2, 400(sp)                     # 8-byte Folded Reload
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	li	s2, 60
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	addi	a1, a0, 4
	add	a5, a1, s0
	#APP
	vlse32.v	v1, (a5), s10
	#NO_APP
	flw	fa5, 0(a7)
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
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	add	a5, a1, s6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s10
	#NO_APP
	add	a5, a1, s9
	#APP
	vsse32.v	v4, (a5), s10
	#NO_APP
	add	a5, t3, a0
	#APP
	vlse32.v	v1, (a5), s10
	#NO_APP
	flw	fa5, 0(a7)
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
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	add	a5, a2, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s10
	#NO_APP
	add	a0, a0, s1
	#APP
	vsse32.v	v4, (a0), s10
	#NO_APP
	mv	a0, a1
	bne	a1, s2, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	flw	fa4, 8(sp)                      # 4-byte Folded Reload
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	ld	a5, 384(sp)                     # 8-byte Folded Reload
	ld	s1, 376(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a1, s0, a0
	addi	a1, a1, 1028
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s5)
	add	a1, s6, a0
	addi	a1, a1, 1028
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, s9, a0
	addi	a1, a1, 1028
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	add	a1, s1, a0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s5)
	add	a1, a5, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, a2, a0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	addi	a0, a0, 4
	bne	a0, s2, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	ld	a2, 368(sp)                     # 8-byte Folded Reload
	ld	a5, 360(sp)                     # 8-byte Folded Reload
	ld	s1, 336(sp)                     # 8-byte Folded Reload
	ld	t3, 200(sp)                     # 8-byte Folded Reload
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	ld	s2, 344(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a1, t3, a0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	a1, s2, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, a5, a0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	add	a1, s1, a0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	a1, s0, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, a2, a0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	addi	a0, a0, 4
	li	a1, 60
	bne	a0, a1, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	ld	t3, 328(sp)                     # 8-byte Folded Reload
	ld	a5, 320(sp)                     # 8-byte Folded Reload
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	ld	s0, 304(sp)                     # 8-byte Folded Reload
	ld	a2, 296(sp)                     # 8-byte Folded Reload
	ld	s2, 192(sp)                     # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a1, s2, a0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s11)
	add	a1, s0, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, a5, a0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	add	a1, a2, a0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s11)
	add	a1, s1, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, t3, a0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	addi	a0, a0, 4
	li	a1, 60
	bne	a0, a1, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	t3, 63
	ld	a5, 272(sp)                     # 8-byte Folded Reload
	ld	s0, 280(sp)                     # 8-byte Folded Reload
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	mv	s1, s9
	mv	a1, s6
	ld	s9, 424(sp)                     # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	s6, 0
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s2, s9, s6
	addi	a2, s2, 64
	#APP
	vlse32.v	v1, (a2), s10
	#NO_APP
	flw	fa5, 0(a7)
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
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	add	a2, a1, s6
	addi	a2, a2, 64
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s10
	#NO_APP
	add	a2, s1, s6
	addi	a2, a2, 64
	#APP
	vsse32.v	v4, (a2), s10
	#NO_APP
	add	a2, a0, s6
	#APP
	vlse32.v	v1, (a2), s10
	#NO_APP
	flw	fa5, 0(a7)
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
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	add	a2, s0, s6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s10
	#NO_APP
	add	a2, a5, s6
	#APP
	vsse32.v	v4, (a2), s10
	#NO_APP
	addi	s6, s6, 4
	bne	s6, s4, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	t3, t3, 1
	addi	s9, s9, 64
	addi	a1, a1, 64
	addi	s1, s1, 64
	addi	a0, a0, 64
	addi	s0, s0, 64
	addi	a5, a5, 64
	li	a2, 78
	bne	t3, a2, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 63
	ld	s2, 424(sp)                     # 8-byte Folded Reload
	mv	a4, s2
	ld	s6, 216(sp)                     # 8-byte Folded Reload
	mv	a5, s6
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	ld	s9, 160(sp)                     # 8-byte Folded Reload
	mv	a1, s9
	ld	s8, 168(sp)                     # 8-byte Folded Reload
	mv	s0, s8
	ld	t3, 208(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	a3, 0
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a2, a4, a3
	addi	a2, a2, 1088
	#APP
	vlse32.v	v1, (a2), s10
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s5)
	add	a2, a5, a3
	addi	a2, a2, 1088
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s10
	#NO_APP
	add	a2, a0, a3
	addi	a2, a2, 1088
	#APP
	vsse32.v	v4, (a2), s10
	#NO_APP
	add	a2, s1, a3
	#APP
	vlse32.v	v1, (a2), s10
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s5)
	add	a2, a1, a3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s10
	#NO_APP
	add	a2, s0, a3
	#APP
	vsse32.v	v4, (a2), s10
	#NO_APP
	addi	a3, a3, 4
	bne	a3, s4, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	a7, a7, 1
	addi	s0, s0, 64
	addi	a1, a1, 64
	addi	s1, s1, 64
	addi	a0, a0, 64
	addi	a5, a5, 64
	addi	a4, a4, 64
	li	a2, 78
	bne	a7, a2, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 63
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	ld	ra, 128(sp)                     # 8-byte Folded Reload
	mv	a3, ra
	ld	s7, 136(sp)                     # 8-byte Folded Reload
	mv	a4, s7
	ld	s5, 144(sp)                     # 8-byte Folded Reload
	mv	a5, s5
	ld	t6, 152(sp)                     # 8-byte Folded Reload
	mv	s1, t6
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	s0, 0
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a1, a0, s0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	a1, a2, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, a3, s0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	add	a1, a4, s0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	a1, a5, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, s1, s0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	addi	s0, s0, 4
	bne	s0, s4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	a7, a7, 1
	addi	s1, s1, 64
	addi	a5, a5, 64
	addi	a4, a4, 64
	addi	a3, a3, 64
	addi	a2, a2, 64
	addi	a0, a0, 64
	li	a1, 78
	bne	a7, a1, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 63
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	ld	a3, 240(sp)                     # 8-byte Folded Reload
	ld	t1, 104(sp)                     # 8-byte Folded Reload
	mv	a4, t1
	ld	s3, 112(sp)                     # 8-byte Folded Reload
	mv	a5, s3
	ld	t0, 120(sp)                     # 8-byte Folded Reload
	mv	s1, t0
	ld	t2, 184(sp)                     # 8-byte Folded Reload
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_35 Depth 3
	li	s0, 0
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a1, a0, s0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s11)
	add	a1, a2, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, a3, s0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	add	a1, a4, s0
	#APP
	vlse32.v	v1, (a1), s10
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s11)
	add	a1, a5, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s10
	#NO_APP
	add	a1, s1, s0
	#APP
	vsse32.v	v4, (a1), s10
	#NO_APP
	addi	s0, s0, 4
	bne	s0, s4, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	a7, a7, 1
	addi	s1, s1, 64
	addi	a5, a5, 64
	addi	a4, a4, 64
	addi	a3, a3, 64
	addi	a2, a2, 64
	addi	a0, a0, 64
	li	a1, 78
	bne	a7, a1, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	addi	t2, t2, 1
	ld	s11, 176(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 4
	ld	a6, 96(sp)                      # 8-byte Folded Reload
	addi	a6, a6, 4
	lui	a0, 1
	add	s2, s2, a0
	ld	a1, 408(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 408(sp)                     # 8-byte Folded Spill
	ld	a1, 400(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 400(sp)                     # 8-byte Folded Spill
	add	s6, s6, a0
	add	t3, t3, a0
	ld	a1, 416(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a2, 392(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 392(sp)                     # 8-byte Folded Spill
	ld	a2, 384(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 384(sp)                     # 8-byte Folded Spill
	ld	a2, 376(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 376(sp)                     # 8-byte Folded Spill
	ld	a2, 368(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 368(sp)                     # 8-byte Folded Spill
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 360(sp)                     # 8-byte Folded Spill
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 352(sp)                     # 8-byte Folded Spill
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 344(sp)                     # 8-byte Folded Spill
	ld	a2, 336(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 336(sp)                     # 8-byte Folded Spill
	ld	s0, 200(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 328(sp)                     # 8-byte Folded Spill
	ld	a2, 320(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 320(sp)                     # 8-byte Folded Spill
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 312(sp)                     # 8-byte Folded Spill
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 304(sp)                     # 8-byte Folded Spill
	ld	a2, 296(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 296(sp)                     # 8-byte Folded Spill
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 288(sp)                     # 8-byte Folded Spill
	ld	a2, 280(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 280(sp)                     # 8-byte Folded Spill
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 272(sp)                     # 8-byte Folded Spill
	add	s8, s8, a0
	add	s9, s9, a0
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 264(sp)                     # 8-byte Folded Spill
	add	t6, t6, a0
	add	s5, s5, a0
	add	s7, s7, a0
	add	ra, ra, a0
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 256(sp)                     # 8-byte Folded Spill
	ld	a2, 248(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 248(sp)                     # 8-byte Folded Spill
	add	t0, t0, a0
	add	s3, s3, a0
	add	t1, t1, a0
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 240(sp)                     # 8-byte Folded Spill
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	ld	a2, 224(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	li	a0, 16
	bne	t2, a0, .LBB0_1
	j	.LBB0_42
.LBB0_38:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_10
.LBB0_39:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_11
.LBB0_40:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_12
.LBB0_41:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_13
.LBB0_42:
	ld	ra, 536(sp)                     # 8-byte Folded Reload
	ld	s0, 528(sp)                     # 8-byte Folded Reload
	ld	s1, 520(sp)                     # 8-byte Folded Reload
	ld	s2, 512(sp)                     # 8-byte Folded Reload
	ld	s3, 504(sp)                     # 8-byte Folded Reload
	ld	s4, 496(sp)                     # 8-byte Folded Reload
	ld	s5, 488(sp)                     # 8-byte Folded Reload
	ld	s6, 480(sp)                     # 8-byte Folded Reload
	ld	s7, 472(sp)                     # 8-byte Folded Reload
	ld	s8, 464(sp)                     # 8-byte Folded Reload
	ld	s9, 456(sp)                     # 8-byte Folded Reload
	ld	s10, 448(sp)                    # 8-byte Folded Reload
	ld	s11, 440(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 544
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
