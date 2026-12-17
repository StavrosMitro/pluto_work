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
	addi	sp, sp, -432
	sd	ra, 424(sp)                     # 8-byte Folded Spill
	sd	s0, 416(sp)                     # 8-byte Folded Spill
	sd	s1, 408(sp)                     # 8-byte Folded Spill
	sd	s2, 400(sp)                     # 8-byte Folded Spill
	sd	s3, 392(sp)                     # 8-byte Folded Spill
	sd	s4, 384(sp)                     # 8-byte Folded Spill
	sd	s5, 376(sp)                     # 8-byte Folded Spill
	sd	s6, 368(sp)                     # 8-byte Folded Spill
	sd	s7, 360(sp)                     # 8-byte Folded Spill
	sd	s8, 352(sp)                     # 8-byte Folded Spill
	sd	s9, 344(sp)                     # 8-byte Folded Spill
	sd	s10, 336(sp)                    # 8-byte Folded Spill
	sd	s11, 328(sp)                    # 8-byte Folded Spill
	li	a7, 0
	li	s3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
	lui	a5, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(I)
	li	s2, 4
	fmv.w.x	fa5, zero
	fsw	fa5, 36(sp)                     # 4-byte Folded Spill
	lui	s0, 16
	lui	a6, 233472
	lui	a4, 260096
	li	s8, 78
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	a0, a5, -2044
	addi	a3, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi2)
	addiw	a1, a5, -1020
	addiw	a2, a5, -1984
	addiw	a5, a5, -960
	fmv.w.x	fa4, a6
	fmv.w.x	fa3, a4
	add	s11, s1, a0
	add	a4, a3, a0
	sd	a4, 312(sp)                     # 8-byte Folded Spill
	add	a0, a0, t0
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	add	a0, s1, a1
	sd	a0, 296(sp)                     # 8-byte Folded Spill
	add	a0, a3, a1
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	add	a1, a1, t0
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	add	t4, s1, a2
	add	t6, a3, a2
	add	s4, t0, a2
	add	t2, s1, a5
	add	t3, a3, a5
	add	s5, t0, a5
	addi	a0, t0, 4
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 4
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	addi	a0, s1, 4
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	addi	a0, s1, 1028
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 1028
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	addi	a0, t0, 1028
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	addi	a0, t0, 64
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 64
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	addi	a0, s1, 64
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	addi	s6, s1, 1088
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	addi	s7, a3, 1088
	addi	ra, t0, 1088
	fsw	fa4, 12(sp)                     # 4-byte Folded Spill
	fsw	fa3, 324(sp)                    # 4-byte Folded Spill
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
	sd	s6, 120(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a0, a7, 4
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.L_MergedGlobals)
	flw	fa5, 36(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s6, a1, %pcrel_lo(.Lpcrel_hi3)
	add	a6, s6, a0
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, a6, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	slli	t1, a7, 2
	mv	s1, t0
	mv	a3, s3
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a4, a3, 2
	add	a4, a4, s6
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
	addi	a0, a2, 64
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 192
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 320
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 448
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 576
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 704
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 832
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a2, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a0, a2, 960
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a5, a5, -1
	add	a2, a2, s0
	bnez	a5, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a3, a3, 1
	fsw	fa5, 256(a4)
	addi	s1, s1, 1024
	bne	a3, s2, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	sd	t1, 192(sp)                     # 8-byte Folded Spill
	slli	s1, t1, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s6, s1
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi5)(a2)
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
	fsw	fa3, 84(sp)                     # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa3
	#NO_APP
	addi	a0, a1, 768
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	fsw	fa5, 100(sp)                    # 4-byte Folded Spill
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
	vse32.v	v1, (a0)
	#NO_APP
	mv	a1, t0
	mv	a2, s3
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a3, a2, 2
	add	a3, a3, s6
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
	addi	a0, a5, 64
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 128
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 192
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 256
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 320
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 384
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 448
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 512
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 576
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 640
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 704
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 768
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 832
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
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 512(a3)
	addi	a0, a5, 896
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
	vle32.v	v1, (a0)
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
	addi	a0, a5, 960
	#APP
	vle32.v	v1, (a0)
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
	add	a5, a5, s0
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a2, a2, 1
	fsw	fa5, 0(a3)
	addi	a1, a1, 1024
	bne	a2, s2, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	sd	ra, 104(sp)                     # 8-byte Folded Spill
	sd	s7, 112(sp)                     # 8-byte Folded Spill
	sd	s5, 128(sp)                     # 8-byte Folded Spill
	sd	t3, 136(sp)                     # 8-byte Folded Spill
	sd	t2, 144(sp)                     # 8-byte Folded Spill
	sd	s4, 152(sp)                     # 8-byte Folded Spill
	sd	t6, 160(sp)                     # 8-byte Folded Spill
	sd	t4, 168(sp)                     # 8-byte Folded Spill
	sd	t0, 184(sp)                     # 8-byte Folded Spill
	sd	a7, 200(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	addi	a0, s6, 1024
	slli	s4, s3, 2
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	add	s1, s1, a0
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	add	a0, a0, s4
	lw	a0, 0(a0)
	call	__extendsfdf2
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	s5, %pcrel_lo(.Lpcrel_hi6)(a1)
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_38
.LBB0_10:                               #   in Loop: Header=BB0_1 Depth=1
	add	s7, s6, s4
	lw	a0, 1028(s7)
	flw	fa4, 324(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1280(s7)
	call	__extendsfdf2
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_39
.LBB0_11:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s11, 176(sp)                    # 8-byte Folded Spill
	addi	s10, s3, 1
	flw	fa4, 324(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1032(s7)
	sd	s10, 48(sp)                     # 8-byte Folded Spill
	slli	s10, s10, 2
	sd	s10, 56(sp)                     # 8-byte Folded Spill
	add	s10, s10, s6
	fsw	fa5, 1280(s10)
	call	__extendsfdf2
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_40
.LBB0_12:                               #   in Loop: Header=BB0_1 Depth=1
	addi	s11, s3, 2
	flw	fa4, 324(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1036(s7)
	sd	s11, 40(sp)                     # 8-byte Folded Spill
	slli	s11, s11, 2
	add	s9, s6, s11
	fsw	fa5, 1280(s9)
	call	__extendsfdf2
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_41
.LBB0_13:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a7, s3, 3
	flw	fa3, 324(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	addi	a6, s6, 1280
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	slli	s1, s1, 10
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(I)
	addi	a2, s6, 1536
.Lpcrel_hi8:
	auipc	a4, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi9:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	sd	s3, 192(sp)                     # 8-byte Folded Spill
	slli	s3, s3, 10
	addi	t5, s6, 512
	slli	t1, a7, 2
	addi	t6, a3, %pcrel_lo(.Lpcrel_hi7)
	ld	a3, 88(sp)                      # 8-byte Folded Reload
	add	t0, a6, a3
	ld	s6, 16(sp)                      # 8-byte Folded Reload
	add	a0, s6, s1
	add	a6, a6, t1
	fsw	fa5, 0(a6)
	flw	fa5, %pcrel_lo(.Lpcrel_hi9)(a5)
	add	a5, t6, s1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	li	a1, 1024
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	add	a5, a2, a3
	addi	t4, a4, %pcrel_lo(.Lpcrel_hi8)
	ld	s5, 24(sp)                      # 8-byte Folded Reload
	add	s1, s1, s5
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	add	ra, t5, s4
	add	a4, t4, a3
	add	t6, t6, s0
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	a3, a4, 256
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), a1
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a5, t6, s3
	#APP
	vlse32.v	v2, (a0), a1
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s1), a1
	#NO_APP
	flw	fa4, 84(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa4, 100(sp)                    # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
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
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vsetivli	zero, 31, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 0(ra)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s7)
	add	s6, s6, s0
	add	s5, s5, s0
	add	a4, a2, s4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a4)
	ld	s1, 48(sp)                      # 8-byte Folded Reload
	slli	s1, s1, 10
	add	t0, s6, s3
	add	a5, t4, s4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a5)
	add	a1, s5, s3
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	s4, t5, a3
	add	a0, t6, s1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (t0), s0
	#NO_APP
	#APP
	vsse32.v	v4, (a1), s0
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s0
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s10)
	add	t0, a2, a3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 10
	add	a3, a3, t4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	add	a1, s6, s1
	add	s1, s1, s5
	add	t2, t5, s11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	add	a1, t6, a0
	#APP
	vsse32.v	v4, (s1), s0
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s9)
	add	t3, a2, s11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t3)
	add	s3, t4, s11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s3)
	add	a1, s6, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	add	a0, a0, s5
	#APP
	vsse32.v	v4, (a0), s0
	#NO_APP
	slli	a0, a7, 10
	add	t6, t6, a0
	#APP
	vlse32.v	v1, (t6), s0
	#NO_APP
	add	a7, t5, t1
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	add	t5, a2, t1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t5)
	add	t1, t1, t4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	s6, s6, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s6), s0
	#NO_APP
	add	a0, a0, s5
	#APP
	vsse32.v	v4, (a0), s0
	#NO_APP
	li	t4, 32
	#APP
	vsetvli	zero, t4, e32, m1, ta, ma
	#NO_APP
	li	a0, 15
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	ld	s1, 272(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (s1), s0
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
	flw	fa5, 0(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vsse32.v	v4, (a1), s0
	#NO_APP
	addi	s1, s1, 4
	addi	a2, a2, 4
	addi	a0, a0, -1
	addi	a1, a1, 4
	bnez	a0, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	ld	s1, 248(sp)                     # 8-byte Folded Reload
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	ld	s11, 176(sp)                    # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s10)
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
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vsse32.v	v4, (s1), s0
	#NO_APP
	addi	a0, a0, -1
	addi	s1, s1, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	bnez	a0, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	mv	s1, s11
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t3)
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
	vsse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vsse32.v	v4, (s1), s0
	#NO_APP
	addi	a0, a0, -1
	addi	s1, s1, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	bnez	a0, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	ld	s1, 296(sp)                     # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 0(a7)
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
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vsse32.v	v4, (s1), s0
	#NO_APP
	addi	a0, a0, -1
	addi	s1, s1, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	bnez	a0, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetvli	zero, t4, e32, m1, ta, ma
	#NO_APP
	li	t4, 63
	ld	t6, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	ld	s6, 224(sp)                     # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	a2, 16
	mv	a0, t6
	mv	a1, s5
	mv	s1, s6
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (s1), s0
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
	flw	fa5, 0(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	#APP
	vsse32.v	v4, (a0), s0
	#NO_APP
	addi	s1, s1, 4
	addi	a1, a1, 4
	addi	a2, a2, -1
	addi	a0, a0, 4
	bnez	a2, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	t4, t4, 1
	addi	s6, s6, 64
	addi	s5, s5, 64
	addi	t6, t6, 64
	bne	t4, s8, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	li	t4, 63
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	mv	t6, ra
	ld	s7, 112(sp)                     # 8-byte Folded Reload
	mv	a0, s7
	ld	s6, 120(sp)                     # 8-byte Folded Reload
	mv	s1, s6
	ld	s5, 128(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	a2, 16
	mv	a1, t6
	mv	a4, a0
	mv	a5, s1
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s10)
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
	flw	fa5, 0(a3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a4), s0
	#NO_APP
	#APP
	vsse32.v	v4, (a5), s0
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 4
	addi	a4, a4, 4
	addi	a1, a1, 4
	bnez	a2, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	t4, t4, 1
	addi	s1, s1, 64
	addi	a0, a0, 64
	addi	t6, t6, 64
	bne	t4, s8, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	t0, 63
	ld	s4, 152(sp)                     # 8-byte Folded Reload
	mv	a1, s4
	ld	t6, 160(sp)                     # 8-byte Folded Reload
	mv	s1, t6
	ld	t4, 168(sp)                     # 8-byte Folded Reload
	mv	a0, t4
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	a4, 16
	mv	a5, a1
	mv	a2, s1
	mv	a3, a0
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s9)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t3)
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
	vsse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vsse32.v	v4, (a3), s0
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 4
	addi	a2, a2, 4
	addi	a5, a5, 4
	bnez	a4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	t0, t0, 1
	addi	a0, a0, 64
	addi	s1, s1, 64
	addi	a1, a1, 64
	bne	t0, s8, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	t0, 63
	mv	a1, s5
	ld	t3, 136(sp)                     # 8-byte Folded Reload
	mv	s1, t3
	ld	t2, 144(sp)                     # 8-byte Folded Reload
	mv	a0, t2
	ld	s3, 192(sp)                     # 8-byte Folded Reload
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_35 Depth 3
	li	a4, 16
	mv	a5, a1
	mv	a2, s1
	mv	a3, a0
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 0(a7)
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
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vsse32.v	v4, (a3), s0
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 4
	addi	a2, a2, 4
	addi	a5, a5, 4
	bnez	a4, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	t0, t0, 1
	addi	a0, a0, 64
	addi	s1, s1, 64
	addi	a1, a1, 64
	bne	t0, s8, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a7, 200(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 1
	addi	s3, s3, 4
	addi	s2, s2, 4
	lui	a0, 1
	ld	t0, 184(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	ld	a1, 240(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	add	s11, s11, a0
	ld	a1, 312(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 312(sp)                     # 8-byte Folded Spill
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 304(sp)                     # 8-byte Folded Spill
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	ld	a1, 288(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	add	s6, s6, a0
	add	s7, s7, a0
	add	ra, ra, a0
	add	t4, t4, a0
	add	t6, t6, a0
	add	s4, s4, a0
	add	t2, t2, a0
	add	t3, t3, a0
	add	s5, s5, a0
	li	a0, 16
	bne	a7, a0, .LBB0_1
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
	ld	ra, 424(sp)                     # 8-byte Folded Reload
	ld	s0, 416(sp)                     # 8-byte Folded Reload
	ld	s1, 408(sp)                     # 8-byte Folded Reload
	ld	s2, 400(sp)                     # 8-byte Folded Reload
	ld	s3, 392(sp)                     # 8-byte Folded Reload
	ld	s4, 384(sp)                     # 8-byte Folded Reload
	ld	s5, 376(sp)                     # 8-byte Folded Reload
	ld	s6, 368(sp)                     # 8-byte Folded Reload
	ld	s7, 360(sp)                     # 8-byte Folded Reload
	ld	s8, 352(sp)                     # 8-byte Folded Reload
	ld	s9, 344(sp)                     # 8-byte Folded Reload
	ld	s10, 336(sp)                    # 8-byte Folded Reload
	ld	s11, 328(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 432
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
