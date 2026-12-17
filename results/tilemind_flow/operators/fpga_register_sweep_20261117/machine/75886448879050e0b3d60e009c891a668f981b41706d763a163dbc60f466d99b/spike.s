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
	addi	sp, sp, -256
	sd	ra, 248(sp)                     # 8-byte Folded Spill
	sd	s0, 240(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	s2, 224(sp)                     # 8-byte Folded Spill
	sd	s3, 216(sp)                     # 8-byte Folded Spill
	sd	s4, 208(sp)                     # 8-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	sd	s6, 192(sp)                     # 8-byte Folded Spill
	sd	s7, 184(sp)                     # 8-byte Folded Spill
	sd	s8, 176(sp)                     # 8-byte Folded Spill
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s10, 160(sp)                    # 8-byte Folded Spill
	sd	s11, 152(sp)                    # 8-byte Folded Spill
	fsd	fs0, 144(sp)                    # 8-byte Folded Spill
	fsd	fs1, 136(sp)                    # 8-byte Folded Spill
	fsd	fs2, 128(sp)                    # 8-byte Folded Spill
	fsd	fs3, 120(sp)                    # 8-byte Folded Spill
	fsd	fs4, 112(sp)                    # 8-byte Folded Spill
	fsd	fs5, 104(sp)                    # 8-byte Folded Spill
	li	t5, 0
	li	t6, 0
	li	ra, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	li	a6, 1
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(Y)
	fmv.w.x	fs0, zero
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.L_MergedGlobals)
	li	s0, 128
	lui	s6, 1
	lui	s5, 32
	li	s1, 32
	lui	a5, 229376
	lui	a1, 260096
	addi	s7, a0, %pcrel_lo(.Lpcrel_hi0)
	slli	a6, a6, 11
	addi	s8, a2, %pcrel_lo(.Lpcrel_hi1)
	addi	s9, a3, %pcrel_lo(.Lpcrel_hi2)
	addi	s2, a4, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fs1, a5
	fmv.w.x	fs2, a1
	add	s3, s7, a6
	add	t1, s8, a6
	add	t2, s9, a6
	addi	a0, s7, 2047
	addi	a1, s2, 128
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	addi	a7, a0, 5
	addi	s4, a0, 9
	addi	s11, a0, 13
	sd	s2, 64(sp)                      # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #     Child Loop BB0_18 Depth 2
                                        #       Child Loop BB0_19 Depth 3
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #     Child Loop BB0_26 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #     Child Loop BB0_30 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #     Child Loop BB0_38 Depth 2
                                        #       Child Loop BB0_39 Depth 3
                                        #     Child Loop BB0_42 Depth 2
                                        #       Child Loop BB0_43 Depth 3
                                        #     Child Loop BB0_46 Depth 2
                                        #       Child Loop BB0_47 Depth 3
                                        #     Child Loop BB0_50 Depth 2
                                        #       Child Loop BB0_51 Depth 3
	sd	t2, 48(sp)                      # 8-byte Folded Spill
	sd	t1, 56(sp)                      # 8-byte Folded Spill
	li	a3, 0
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a0, t6, 4
	slli	t3, ra, 2
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	add	a6, s2, a0
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	add	t4, a4, a0
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	a4, a4, t3
	flw	fa5, 0(a4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	t2, t6, 2
	mv	a1, s3
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a2, 32
	mv	a5, a1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a0, a5, -2048
	#APP
	vlse32.v	v1, (a0), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a5, a5, s6
	bnez	a2, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	a3, a3, 1
	add	a1, a1, s5
	bne	a3, s1, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	li	a3, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a4)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s10, s2, t3
	flw	fa5, 132(s10)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	addi	t1, ra, 1
	mv	a4, a7
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	li	a2, 32
	mv	a1, a4
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a0, a1, -2048
	#APP
	vlse32.v	v1, (a0), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a1, a1, s6
	bnez	a2, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	addi	a3, a3, 1
	add	a4, a4, s5
	bne	a3, s1, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a3, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 132(s10)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 136(s10)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	addi	t0, ra, 2
	mv	a4, s4
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	li	a2, 32
	mv	a1, a4
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a0, a1, -2048
	#APP
	vlse32.v	v1, (a0), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a1, a1, s6
	bnez	a2, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	addi	a3, a3, 1
	add	a4, a4, s5
	bne	a3, s1, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	li	a3, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 136(s10)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 140(s10)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	addi	a7, ra, 3
	mv	a4, s11
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	li	a2, 32
	mv	a1, a4
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a0, a1, -2048
	#APP
	vlse32.v	v1, (a0), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a1, a1, s6
	bnez	a2, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	addi	a3, a3, 1
	add	a4, a4, s5
	bne	a3, s1, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s4, 80(sp)                      # 8-byte Folded Spill
	li	a3, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	a2, t2, 2
	addi	s4, s2, 256
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	fs4, %pcrel_lo(.Lpcrel_hi4)(a0)
	add	a0, s4, a2
	flw	fs3, %pcrel_lo(.Lpcrel_hi5)(a1)
	add	a1, s2, a2
	fsw	fa5, 140(s10)
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	mv	t4, a1
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	addi	a1, a1, 384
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
	vle32.v	v2, (a0)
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
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(s10)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	add	s4, s4, t3
	mv	a5, s3
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
	li	a4, 32
	mv	a0, a5
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a1, a0, -2048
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
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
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
	#APP
	vfmul.vv	v1, v3, v3
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a4, a4, -1
	add	a0, a0, s6
	bnez	a4, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=2
	addi	a3, a3, 1
	add	a5, a5, s5
	bne	a3, s1, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s11, 72(sp)                     # 8-byte Folded Spill
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	t1, t1, 2
	fsw	fa5, 0(s10)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s11, s2, t1
	flw	fa5, 0(s11)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a3, 88(sp)                      # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	a4, 32
	mv	a5, a3
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a1, a5, -2048
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 256(s11)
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
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 256(s11)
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
	add	a5, a5, s6
	bnez	a4, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a0, a0, 1
	add	a3, a3, s5
	bne	a0, s1, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s3, 96(sp)                      # 8-byte Folded Spill
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	t0, t0, 2
	fsw	fa5, 0(s11)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s3, s2, t0
	flw	fa5, 0(s3)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a3, 80(sp)                      # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	a4, 32
	mv	a5, a3
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a1, a5, -2048
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 256(s3)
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
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 256(s3)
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
	add	a5, a5, s6
	bnez	a4, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	a0, a0, 1
	add	a3, a3, s5
	bne	a0, s1, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	a7, a7, 2
	fsw	fa5, 0(s3)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s2, s2, a7
	flw	fa5, 0(s2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a3, 72(sp)                      # 8-byte Folded Reload
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	a4, 32
	mv	a5, a3
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a1, a5, -2048
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, 256(s2)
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
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 256(s2)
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
	add	a5, a5, s6
	bnez	a4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	a0, a0, 1
	add	a3, a3, s5
	bne	a0, s1, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 512
	add	a2, a2, a0
	add	a0, a0, t3
	mv	t3, a2
	fsw	fa5, 0(s2)
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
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
	beqz	a0, .LBB0_54
.LBB0_34:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 512(s11)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 640(s10)
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	ld	t2, 48(sp)                      # 8-byte Folded Reload
	beqz	a0, .LBB0_55
.LBB0_35:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 512(s3)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 640(s11)
	beqz	a0, .LBB0_56
.LBB0_36:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa5, 512(s2)
	fdiv.s	fa4, fs2, fa0
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs5
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	fsw	fa4, 640(s3)
	beqz	a0, .LBB0_57
.LBB0_37:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	fdiv.s	fa5, fs2, fa0
	fsw	fa5, 640(s2)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	mv	a7, t2
	mv	t0, t1
	ld	a1, 96(sp)                      # 8-byte Folded Reload
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_39 Depth 3
	li	a4, 32
	mv	a5, a7
	mv	a2, t0
	mv	a3, a1
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a0, a3, -2048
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
	flw	fa5, 640(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s10)
	addi	a0, a2, -2048
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	addi	a0, a5, -2048
	#APP
	vsse32.v	v4, (a0), s0
	#NO_APP
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s10)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s10)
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
	vsse32.v	v4, (a5), s0
	#NO_APP
	add	a3, a3, s6
	add	a2, a2, s6
	addi	a4, a4, -1
	add	a5, a5, s6
	bnez	a4, .LBB0_39
# %bb.40:                               #   in Loop: Header=BB0_38 Depth=2
	addi	a6, a6, 1
	add	a1, a1, s5
	add	t0, t0, s5
	add	a7, a7, s5
	bne	a6, s1, .LBB0_38
# %bb.41:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	mv	a7, t5
	ld	s4, 80(sp)                      # 8-byte Folded Reload
.LBB0_42:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_43 Depth 3
	li	a2, 32
	mv	a3, a7
.LBB0_43:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_42 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a4, s7, a3
	addi	a5, a4, 4
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 256(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s11)
	add	s1, s8, a3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s11)
	add	a0, s9, a3
	addiw	a1, s6, -2044
	addi	a5, s1, 4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	addi	a5, a0, 4
	add	a4, a4, a1
	#APP
	vsse32.v	v4, (a5), s0
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s0
	#NO_APP
	flw	fa5, 256(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s11)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s11)
	add	a0, a0, a1
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	add	a1, a1, s1
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	#APP
	vsse32.v	v4, (a0), s0
	#NO_APP
	addi	a2, a2, -1
	add	a3, a3, s6
	bnez	a2, .LBB0_43
# %bb.44:                               #   in Loop: Header=BB0_42 Depth=2
	addi	a6, a6, 1
	add	a7, a7, s5
	li	a0, 32
	bne	a6, a0, .LBB0_42
# %bb.45:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	mv	a7, t5
	ld	s11, 72(sp)                     # 8-byte Folded Reload
.LBB0_46:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_47 Depth 3
	li	a2, 32
	mv	a3, a7
.LBB0_47:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_46 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a4, s7, a3
	addi	a5, a4, 8
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 256(s3)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s3)
	add	a1, s8, a3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s3)
	add	s1, s9, a3
	addiw	a0, s6, -2040
	addi	a5, a1, 8
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	addi	a5, s1, 8
	add	a4, a4, a0
	#APP
	vsse32.v	v4, (a5), s0
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s0
	#NO_APP
	flw	fa5, 256(s3)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s3)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s3)
	add	s1, s1, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	add	a0, a0, a1
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	#APP
	vsse32.v	v4, (s1), s0
	#NO_APP
	addi	a2, a2, -1
	add	a3, a3, s6
	bnez	a2, .LBB0_47
# %bb.48:                               #   in Loop: Header=BB0_46 Depth=2
	addi	a6, a6, 1
	add	a7, a7, s5
	li	a0, 32
	bne	a6, a0, .LBB0_46
# %bb.49:                               #   in Loop: Header=BB0_1 Depth=1
	li	a6, 0
	mv	a7, t5
	ld	s3, 96(sp)                      # 8-byte Folded Reload
.LBB0_50:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_51 Depth 3
	li	a2, 32
	mv	a3, a7
.LBB0_51:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_50 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a4, s7, a3
	addi	a5, a4, 12
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s2)
	add	a1, s8, a3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s2)
	add	s1, s9, a3
	addiw	a0, s6, -2036
	addi	a5, a1, 12
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	addi	a5, s1, 12
	add	a4, a4, a0
	#APP
	vsse32.v	v4, (a5), s0
	#NO_APP
	#APP
	vlse32.v	v1, (a4), s0
	#NO_APP
	flw	fa5, 256(s2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s2)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s2)
	add	s1, s1, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	add	a0, a0, a1
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	#APP
	vsse32.v	v4, (s1), s0
	#NO_APP
	addi	a2, a2, -1
	add	a3, a3, s6
	bnez	a2, .LBB0_51
# %bb.52:                               #   in Loop: Header=BB0_50 Depth=2
	addi	a6, a6, 1
	add	a7, a7, s5
	li	s1, 32
	bne	a6, s1, .LBB0_50
# %bb.53:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi7)(a0)
	addi	a0, t4, 1024
	addi	t6, t6, 1
	addi	ra, ra, 4
	addi	s3, s3, 16
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	addi	a7, a7, 16
	addi	s4, s4, 16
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
	vse32.v	v1, (a0)
	#NO_APP
	addi	s11, s11, 16
	addi	t1, t1, 16
	addi	t2, t2, 16
	addi	t5, t5, 16
	ld	s2, 64(sp)                      # 8-byte Folded Reload
	li	a0, 8
	bne	t6, a0, .LBB0_1
	j	.LBB0_58
.LBB0_54:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	sd	t5, 32(sp)                      # 8-byte Folded Spill
	mv	s1, t6
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	t4, 16(sp)                      # 8-byte Folded Spill
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	ld	t4, 16(sp)                      # 8-byte Folded Reload
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	mv	t6, s1
	li	s1, 32
	ld	t5, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_34
.LBB0_55:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	sd	t5, 32(sp)                      # 8-byte Folded Spill
	mv	s1, t6
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	t4, 16(sp)                      # 8-byte Folded Spill
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	ld	t4, 16(sp)                      # 8-byte Folded Reload
	ld	t2, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	mv	t6, s1
	li	s1, 32
	ld	t5, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_35
.LBB0_56:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	sd	t5, 32(sp)                      # 8-byte Folded Spill
	mv	s1, t6
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	t4, 16(sp)                      # 8-byte Folded Spill
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	ld	t4, 16(sp)                      # 8-byte Folded Reload
	ld	t2, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	mv	t6, s1
	li	s1, 32
	ld	t5, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_36
.LBB0_57:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.s	fa0, fa5
	sd	t5, 32(sp)                      # 8-byte Folded Spill
	mv	s1, t6
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	t4, 16(sp)                      # 8-byte Folded Spill
	sd	t3, 8(sp)                       # 8-byte Folded Spill
	call	sqrtf
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	ld	t4, 16(sp)                      # 8-byte Folded Reload
	ld	t2, 48(sp)                      # 8-byte Folded Reload
	ld	t1, 56(sp)                      # 8-byte Folded Reload
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	mv	t6, s1
	li	s1, 32
	ld	t5, 32(sp)                      # 8-byte Folded Reload
	j	.LBB0_37
.LBB0_58:
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 200(sp)                     # 8-byte Folded Reload
	ld	s6, 192(sp)                     # 8-byte Folded Reload
	ld	s7, 184(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s9, 168(sp)                     # 8-byte Folded Reload
	ld	s10, 160(sp)                    # 8-byte Folded Reload
	ld	s11, 152(sp)                    # 8-byte Folded Reload
	fld	fs0, 144(sp)                    # 8-byte Folded Reload
	fld	fs1, 136(sp)                    # 8-byte Folded Reload
	fld	fs2, 128(sp)                    # 8-byte Folded Reload
	fld	fs3, 120(sp)                    # 8-byte Folded Reload
	fld	fs4, 112(sp)                    # 8-byte Folded Reload
	fld	fs5, 104(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 256
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	4194304
	.size	I, 4194304

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	4194304
	.size	Xnorm, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	4194304
	.size	Y, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	4194304
	.size	DY, 4194304

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	4194304
	.size	DXnorm, 4194304

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	128
	.size	DG, 128

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	128
	.size	DB, 128

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	128
	.size	S1, 128

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	128
	.size	S2, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1152
	.size	.L_MergedGlobals, 1152

	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals
	.size	bn_sqsum, 128
	.globl	bn_sum
.set bn_sum, .L_MergedGlobals+128
	.size	bn_sum, 128
	.globl	bn_mean
.set bn_mean, .L_MergedGlobals+256
	.size	bn_mean, 128
	.globl	running_mean
.set running_mean, .L_MergedGlobals+384
	.size	running_mean, 128
	.globl	bn_var
.set bn_var, .L_MergedGlobals+512
	.size	bn_var, 128
	.globl	invstd
.set invstd, .L_MergedGlobals+640
	.size	invstd, 128
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+768
	.size	bn_gamma, 128
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals+896
	.size	bn_beta, 128
	.globl	running_var
.set running_var, .L_MergedGlobals+1024
	.size	running_var, 128
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Xnorm
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
