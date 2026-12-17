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
	addi	sp, sp, -416
	sd	ra, 408(sp)                     # 8-byte Folded Spill
	sd	s0, 400(sp)                     # 8-byte Folded Spill
	sd	s1, 392(sp)                     # 8-byte Folded Spill
	sd	s2, 384(sp)                     # 8-byte Folded Spill
	sd	s3, 376(sp)                     # 8-byte Folded Spill
	sd	s4, 368(sp)                     # 8-byte Folded Spill
	sd	s5, 360(sp)                     # 8-byte Folded Spill
	sd	s6, 352(sp)                     # 8-byte Folded Spill
	sd	s7, 344(sp)                     # 8-byte Folded Spill
	sd	s8, 336(sp)                     # 8-byte Folded Spill
	sd	s9, 328(sp)                     # 8-byte Folded Spill
	sd	s10, 320(sp)                    # 8-byte Folded Spill
	sd	s11, 312(sp)                    # 8-byte Folded Spill
	fsd	fs0, 304(sp)                    # 8-byte Folded Spill
	fsd	fs1, 296(sp)                    # 8-byte Folded Spill
	fsd	fs2, 288(sp)                    # 8-byte Folded Spill
	fsd	fs3, 280(sp)                    # 8-byte Folded Spill
	fsd	fs4, 272(sp)                    # 8-byte Folded Spill
	fsd	fs5, 264(sp)                    # 8-byte Folded Spill
	li	s0, 0
	li	a7, 0
.Lpcrel_hi0:
	auipc	a3, %pcrel_hi(Y)
	lui	a0, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(I)
	li	s2, 4
	fmv.w.x	fs0, zero
	lui	s1, 16
	lui	a6, 233472
	lui	t0, 260096
	li	s7, 78
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi0)
	addiw	a5, a0, -2044
	addi	a4, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s3, a2, %pcrel_lo(.Lpcrel_hi2)
	addiw	a1, a0, -1020
	addiw	a2, a0, -1984
	addiw	t1, a0, -960
	fmv.w.x	fs1, a6
	fmv.w.x	fs2, t0
	add	ra, a3, a5
	add	a0, a4, a5
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	add	a5, a5, s3
	sd	a5, 248(sp)                     # 8-byte Folded Spill
	add	a0, a3, a1
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	a0, a4, a1
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a1, a1, s3
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	add	s4, a3, a2
	add	s5, a4, a2
	add	s8, s3, a2
	add	s6, a3, t1
	add	s9, a4, t1
	add	s10, s3, t1
	addi	a0, s3, 4
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	addi	a0, a4, 4
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 4
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 1028
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	addi	a0, a4, 1028
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	addi	a0, s3, 1028
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	addi	a0, s3, 64
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	addi	a0, a4, 64
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	addi	a0, a3, 64
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	addi	a0, a3, 1088
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	sd	a4, 8(sp)                       # 8-byte Folded Spill
	addi	a0, a4, 1088
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	addi	a0, s3, 1088
	sd	a0, 128(sp)                     # 8-byte Folded Spill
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
	sd	s5, 80(sp)                      # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a0, s0, 4
.Lpcrel_hi3:
	auipc	a1, %pcrel_hi(.L_MergedGlobals)
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	addi	s5, a1, %pcrel_lo(.Lpcrel_hi3)
	add	a6, s5, a0
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	addi	a1, a6, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	slli	t0, s0, 2
	mv	s0, s3
	mv	a3, a7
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
	mv	a2, s0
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
	add	a2, a2, s1
	bnez	a5, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a3, a3, 1
	fsw	fa5, 256(a4)
	addi	s0, s0, 1024
	bne	a3, s2, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	t2, t0, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s5, t2
	flw	fs4, %pcrel_lo(.Lpcrel_hi4)(a0)
	flw	fs3, %pcrel_lo(.Lpcrel_hi5)(a2)
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	addi	t3, a1, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t3)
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
	#APP
	vle32.v	v2, (t3)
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
	mv	a1, s3
	mv	a2, a7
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
	add	a5, a5, s1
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
	sd	s9, 56(sp)                      # 8-byte Folded Spill
	sd	s4, 88(sp)                      # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	addi	a0, s5, 1024
	slli	s4, a7, 2
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	add	a1, a0, t2
	add	a0, a0, s4
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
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
	sd	ra, 96(sp)                      # 8-byte Folded Spill
	beqz	a0, .LBB0_38
.LBB0_10:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s10, 48(sp)                     # 8-byte Folded Spill
	sd	s8, 72(sp)                      # 8-byte Folded Spill
	add	s9, s5, s4
	flw	fa5, 1028(s9)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 1280(s9)
	beqz	a0, .LBB0_39
.LBB0_11:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	sd	s3, 104(sp)                     # 8-byte Folded Spill
	addi	s8, a7, 1
	flw	fa5, 1032(s9)
	fdiv.s	fa4, fs2, fa0
	slli	s10, s8, 2
	add	s11, s5, s10
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 1280(s11)
	beqz	a0, .LBB0_40
.LBB0_12:                               #   in Loop: Header=BB0_1 Depth=1
	addi	s3, a7, 2
	flw	fa5, 1036(s9)
	fdiv.s	fa4, fs2, fa0
	sd	s3, 32(sp)                      # 8-byte Folded Spill
	slli	s3, s3, 2
	add	s6, s5, s3
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 1280(s6)
	sd	a7, 120(sp)                     # 8-byte Folded Spill
	beqz	a0, .LBB0_41
.LBB0_13:                               #   in Loop: Header=BB0_1 Depth=1
	addi	t1, a7, 3
	sd	t1, 24(sp)                      # 8-byte Folded Spill
	fdiv.s	fa5, fs2, fa0
	addi	a6, s5, 1280
	slli	s0, t0, 10
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(I)
	addi	a2, s5, 1536
.Lpcrel_hi8:
	auipc	a4, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi9:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	slli	t0, a7, 10
	addi	a7, s5, 512
	slli	t1, t1, 2
	addi	t6, a3, %pcrel_lo(.Lpcrel_hi7)
	add	a3, a6, t2
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	add	a0, ra, s0
	add	a6, a6, t1
	fsw	fa5, 0(a6)
	flw	fa5, %pcrel_lo(.Lpcrel_hi9)(a5)
	add	a5, t6, s0
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	li	a1, 1024
	#APP
	vlse32.v	v1, (a5), a1
	#NO_APP
	add	a5, a2, t2
	addi	t4, a4, %pcrel_lo(.Lpcrel_hi8)
	ld	s5, 16(sp)                      # 8-byte Folded Reload
	add	s0, s0, s5
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	add	t5, a7, s4
	add	a4, t4, t2
	add	t6, t6, s1
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a3)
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
	add	a5, t6, t0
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
	vsse32.v	v2, (s0), a1
	#NO_APP
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	ld	a0, 40(sp)                      # 8-byte Folded Reload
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
	vlse32.v	v1, (a5), s1
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s9)
	add	ra, ra, s1
	add	s5, s5, s1
	add	a4, a2, s4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a4)
	slli	s0, s8, 10
	add	a3, ra, t0
	add	a5, t4, s4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a5)
	add	a1, s5, t0
	add	s8, a7, s10
	add	a0, t6, s0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a3), s1
	#NO_APP
	#APP
	vsse32.v	v4, (a1), s1
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	flw	fa5, 0(s8)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s11)
	add	t0, a2, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 10
	add	a3, t4, s10
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	add	a1, ra, s0
	add	s0, s0, s5
	add	t2, a7, s3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	add	a1, t6, a0
	#APP
	vsse32.v	v4, (s0), s1
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s1
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s6)
	add	t3, a2, s3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t3)
	add	s3, s3, t4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(s3)
	add	a1, ra, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	add	a0, a0, s5
	#APP
	vsse32.v	v4, (a0), s1
	#NO_APP
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	slli	a0, a0, 10
	add	t6, t6, a0
	#APP
	vlse32.v	v1, (t6), s1
	#NO_APP
	add	a7, a7, t1
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	add	t6, a2, t1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t6)
	add	t1, t1, t4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	ra, ra, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (ra), s1
	#NO_APP
	add	a0, a0, s5
	#APP
	vsse32.v	v4, (a0), s1
	#NO_APP
	li	t4, 32
	#APP
	vsetvli	zero, t4, e32, m1, ta, ma
	#NO_APP
	li	a0, 15
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	ld	a2, 208(sp)                     # 8-byte Folded Reload
	ld	s0, 216(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	flw	fa5, 0(t5)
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
	vsse32.v	v2, (a2), s1
	#NO_APP
	#APP
	vsse32.v	v4, (a1), s1
	#NO_APP
	addi	s0, s0, 4
	addi	a2, a2, 4
	addi	a0, a0, -1
	addi	a1, a1, 4
	bnez	a0, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	ld	ra, 96(sp)                      # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s1
	#NO_APP
	flw	fa5, 0(s8)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s11)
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
	vsse32.v	v2, (a2), s1
	#NO_APP
	#APP
	vsse32.v	v4, (s0), s1
	#NO_APP
	addi	a0, a0, -1
	addi	s0, s0, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	bnez	a0, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	mv	s0, ra
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s1
	#NO_APP
	flw	fa5, 0(t2)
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
	vsse32.v	v2, (a2), s1
	#NO_APP
	#APP
	vsse32.v	v4, (s0), s1
	#NO_APP
	addi	a0, a0, -1
	addi	s0, s0, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	bnez	a0, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s1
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
	flw	fa5, 0(t6)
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
	vsse32.v	v2, (a2), s1
	#NO_APP
	#APP
	vsse32.v	v4, (s0), s1
	#NO_APP
	addi	a0, a0, -1
	addi	s0, s0, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	bnez	a0, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetvli	zero, t4, e32, m1, ta, ma
	#NO_APP
	li	t4, 63
	ld	s4, 152(sp)                     # 8-byte Folded Reload
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	ld	s10, 168(sp)                    # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	a2, 16
	mv	a0, s4
	mv	a1, s5
	mv	s0, s10
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (s0), s1
	#NO_APP
	flw	fa5, 0(t5)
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
	vsse32.v	v2, (a1), s1
	#NO_APP
	#APP
	vsse32.v	v4, (a0), s1
	#NO_APP
	addi	s0, s0, 4
	addi	a1, a1, 4
	addi	a2, a2, -1
	addi	a0, a0, 4
	bnez	a2, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	t4, t4, 1
	addi	s10, s10, 64
	addi	s5, s5, 64
	addi	s4, s4, 64
	bne	t4, s7, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	li	t4, 63
	ld	t5, 128(sp)                     # 8-byte Folded Reload
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	ld	s4, 88(sp)                      # 8-byte Folded Reload
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	ld	s9, 56(sp)                      # 8-byte Folded Reload
	ld	s10, 48(sp)                     # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	a2, 16
	mv	a1, t5
	mv	a4, a0
	mv	a5, s0
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a1), s1
	#NO_APP
	flw	fa5, 0(s8)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s11)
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
	vsse32.v	v2, (a4), s1
	#NO_APP
	#APP
	vsse32.v	v4, (a5), s1
	#NO_APP
	addi	a2, a2, -1
	addi	a5, a5, 4
	addi	a4, a4, 4
	addi	a1, a1, 4
	bnez	a2, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	t4, t4, 1
	addi	s0, s0, 64
	addi	a0, a0, 64
	addi	t5, t5, 64
	bne	t4, s7, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	t0, 63
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	mv	a1, s8
	mv	s0, s5
	mv	a0, s4
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	a4, 16
	mv	a5, a1
	mv	a2, s0
	mv	a3, a0
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a5), s1
	#NO_APP
	flw	fa5, 0(t2)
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
	vsse32.v	v2, (a2), s1
	#NO_APP
	#APP
	vsse32.v	v4, (a3), s1
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 4
	addi	a2, a2, 4
	addi	a5, a5, 4
	bnez	a4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	t0, t0, 1
	addi	a0, a0, 64
	addi	s0, s0, 64
	addi	a1, a1, 64
	bne	t0, s7, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	t0, 63
	mv	a1, s10
	mv	s0, s9
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	mv	a0, s6
	ld	s3, 104(sp)                     # 8-byte Folded Reload
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_35 Depth 3
	li	a4, 16
	mv	a5, a1
	mv	a2, s0
	mv	a3, a0
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a5), s1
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
	flw	fa5, 0(t6)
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
	vsse32.v	v2, (a2), s1
	#NO_APP
	#APP
	vsse32.v	v4, (a3), s1
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 4
	addi	a2, a2, 4
	addi	a5, a5, 4
	bnez	a4, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	t0, t0, 1
	addi	a0, a0, 64
	addi	s0, s0, 64
	addi	a1, a1, 64
	bne	t0, s7, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 4
	addi	s2, s2, 4
	lui	a0, 1
	add	s3, s3, a0
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	add	ra, ra, a0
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
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	ld	a1, 168(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 160(sp)                     # 8-byte Folded Spill
	ld	a1, 152(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 144(sp)                     # 8-byte Folded Spill
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	add	s4, s4, a0
	add	s5, s5, a0
	add	s8, s8, a0
	add	s6, s6, a0
	add	s9, s9, a0
	add	s10, s10, a0
	li	a0, 16
	bne	s0, a0, .LBB0_1
	j	.LBB0_42
.LBB0_38:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, a7
	mv	s9, t0
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	mv	s11, t3
	call	sqrtf
	mv	t3, s11
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	mv	t0, s9
	mv	a7, s0
	j	.LBB0_10
.LBB0_39:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, a7
	mv	s8, t0
	mv	s10, t2
	mv	s11, t3
	call	sqrtf
	mv	t3, s11
	mv	t2, s10
	mv	t0, s8
	mv	a7, s0
	j	.LBB0_11
.LBB0_40:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, a7
	mv	s3, t0
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	mv	s6, t3
	call	sqrtf
	mv	t3, s6
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	mv	t0, s3
	mv	a7, s0
	j	.LBB0_12
.LBB0_41:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	mv	s0, t0
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	sd	t3, 0(sp)                       # 8-byte Folded Spill
	call	sqrtf
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	mv	t0, s0
	ld	a7, 120(sp)                     # 8-byte Folded Reload
	j	.LBB0_13
.LBB0_42:
	ld	ra, 408(sp)                     # 8-byte Folded Reload
	ld	s0, 400(sp)                     # 8-byte Folded Reload
	ld	s1, 392(sp)                     # 8-byte Folded Reload
	ld	s2, 384(sp)                     # 8-byte Folded Reload
	ld	s3, 376(sp)                     # 8-byte Folded Reload
	ld	s4, 368(sp)                     # 8-byte Folded Reload
	ld	s5, 360(sp)                     # 8-byte Folded Reload
	ld	s6, 352(sp)                     # 8-byte Folded Reload
	ld	s7, 344(sp)                     # 8-byte Folded Reload
	ld	s8, 336(sp)                     # 8-byte Folded Reload
	ld	s9, 328(sp)                     # 8-byte Folded Reload
	ld	s10, 320(sp)                    # 8-byte Folded Reload
	ld	s11, 312(sp)                    # 8-byte Folded Reload
	fld	fs0, 304(sp)                    # 8-byte Folded Reload
	fld	fs1, 296(sp)                    # 8-byte Folded Reload
	fld	fs2, 288(sp)                    # 8-byte Folded Reload
	fld	fs3, 280(sp)                    # 8-byte Folded Reload
	fld	fs4, 272(sp)                    # 8-byte Folded Reload
	fld	fs5, 264(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 416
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
