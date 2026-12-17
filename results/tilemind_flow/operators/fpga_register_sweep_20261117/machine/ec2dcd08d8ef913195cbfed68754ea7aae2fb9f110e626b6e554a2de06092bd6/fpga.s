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
	li	a6, 0
	li	s0, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	t0, 1
	lui	a1, 2
	lui	a2, 3
.Lpcrel_hi1:
	auipc	a3, %pcrel_hi(Y)
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(Xnorm)
	li	s6, 4
	fmv.w.x	fa5, zero
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.L_MergedGlobals)
	lui	s3, 32
	lui	a7, 229376
	li	s4, 32
	lui	s1, 260096
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t2, a3, %pcrel_lo(.Lpcrel_hi1)
	addi	t3, a4, %pcrel_lo(.Lpcrel_hi2)
	addi	s2, a5, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fa4, a7
	fmv.w.x	fa3, s1
	add	t4, t1, t0
	add	t5, t1, a1
	add	t6, t1, a2
	add	a7, t2, t0
	add	s5, t3, t0
	add	s8, t2, a1
	add	s9, t3, a1
	add	s10, t2, a2
	add	ra, t3, a2
	addi	a0, t1, 2047
	addi	a2, a0, 1
	fsw	fa4, 0(sp)                      # 4-byte Folded Spill
	fsw	fa3, 148(sp)                    # 4-byte Folded Spill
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
                                        #     Child Loop BB0_26 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #     Child Loop BB0_30 Depth 2
                                        #       Child Loop BB0_31 Depth 3
                                        #     Child Loop BB0_34 Depth 2
                                        #       Child Loop BB0_35 Depth 3
                                        #     Child Loop BB0_38 Depth 2
                                        #       Child Loop BB0_39 Depth 3
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a7, a6, 4
	flw	fa5, 4(sp)                      # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	add	a7, a7, s2
	#APP
	vse32.v	v1, (a7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, a7, 128
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	sd	a6, 136(sp)                     # 8-byte Folded Spill
	slli	a6, a6, 2
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	mv	a0, a2
	mv	a4, s0
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, a4, 2
	add	a5, a5, s2
	flw	fa5, 128(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	li	a2, 32
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	mv	a3, a0
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	s1, a3, -2048
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1920
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, -128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 128
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 256
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 384
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 512
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 640
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 768
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 896
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 1024
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 1152
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 1280
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 1408
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 1536
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 1664
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a3, 1792
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s1, a3, 1920
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	a2, a2, -1
	add	a3, a3, s3
	bnez	a2, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a4, a4, 1
	fsw	fa5, 128(a5)
	add	a0, a0, t0
	bne	a4, s6, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s9, 64(sp)                      # 8-byte Folded Spill
	li	a0, 0
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a2, a6, 2
	addi	s9, s2, 256
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a5, %pcrel_hi(.LCPI0_1)
	slli	a3, s0, 2
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, s9, a2
	flw	fa2, %pcrel_lo(.Lpcrel_hi4)(a4)
	add	a4, s2, a2
	flw	fa5, %pcrel_lo(.Lpcrel_hi5)(a5)
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	sd	a4, 24(sp)                      # 8-byte Folded Spill
	addi	a4, a4, 384
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	fsw	fa2, 20(sp)                     # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa2
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	fsw	fa5, 36(sp)                     # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	s11, s2, a3
	flw	fa5, 0(s11)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, s4, e32, m1, ta, ma
	#NO_APP
	add	s9, s9, a3
	mv	a1, t1
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	li	a4, 32
	mv	a5, a1
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 0(s9)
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
	addi	a5, a5, 128
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	addi	a0, a0, 1
	add	a1, a1, s3
	bne	a0, s4, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s8, 72(sp)                      # 8-byte Folded Spill
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(s11)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 4(s11)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, s4, e32, m1, ta, ma
	#NO_APP
	addi	s8, s0, 1
	mv	a1, t4
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	li	a4, 32
	mv	a5, a1
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 260(s11)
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
	addi	a5, a5, 128
	bnez	a4, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	addi	a0, a0, 1
	add	a1, a1, s3
	bne	a0, s4, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s10, 56(sp)                     # 8-byte Folded Spill
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 4(s11)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 8(s11)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, s4, e32, m1, ta, ma
	#NO_APP
	addi	s10, s0, 2
	mv	a1, t5
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	li	a4, 32
	mv	a5, a1
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 264(s11)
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
	addi	a5, a5, 128
	bnez	a4, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	addi	a0, a0, 1
	add	a1, a1, s3
	bne	a0, s4, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 8(s11)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 12(s11)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, s4, e32, m1, ta, ma
	#NO_APP
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	addi	s7, s0, 3
	mv	a1, t6
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
	li	a4, 32
	mv	a5, a1
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 268(s11)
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
	addi	a5, a5, 128
	bnez	a4, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=2
	addi	a0, a0, 1
	add	a1, a1, s3
	bne	a0, s4, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	sd	ra, 48(sp)                      # 8-byte Folded Spill
	sd	s5, 80(sp)                      # 8-byte Folded Spill
	sd	t6, 96(sp)                      # 8-byte Folded Spill
	sd	t5, 104(sp)                     # 8-byte Folded Spill
	sd	t4, 112(sp)                     # 8-byte Folded Spill
	mv	s1, t3
	mv	s0, t2
	sd	t1, 120(sp)                     # 8-byte Folded Spill
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 12(s11)
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a0, s2, 512
	add	a2, a2, a0
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	add	a0, a0, a3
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
	beqz	a0, .LBB0_42
.LBB0_22:                               #   in Loop: Header=BB0_1 Depth=1
	slli	s8, s8, 2
	add	s8, s8, s2
	lw	a0, 512(s8)
	flw	fa4, 148(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 640(s11)
	call	__extendsfdf2
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_43
.LBB0_23:                               #   in Loop: Header=BB0_1 Depth=1
	slli	s10, s10, 2
	add	s10, s10, s2
	lw	a0, 512(s10)
	flw	fa4, 148(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 640(s8)
	call	__extendsfdf2
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_44
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	slli	s7, s7, 2
	add	s7, s7, s2
	lw	a0, 512(s7)
	flw	fa4, 148(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 640(s10)
	call	__extendsfdf2
	mv	a1, s5
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_45
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	flw	fa3, 148(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	fsw	fa5, 640(s7)
	#APP
	vsetvli	zero, s4, e32, m1, ta, ma
	#NO_APP
	mv	t2, s0
	mv	a1, s0
	mv	t3, s1
	mv	s0, s1
	ld	t1, 120(sp)                     # 8-byte Folded Reload
	mv	s1, t1
	ld	a6, 136(sp)                     # 8-byte Folded Reload
	lui	t0, 1
	flw	fa4, 0(sp)                      # 4-byte Folded Reload
	ld	t4, 112(sp)                     # 8-byte Folded Reload
	ld	t5, 104(sp)                     # 8-byte Folded Reload
	ld	t6, 96(sp)                      # 8-byte Folded Reload
	ld	a7, 88(sp)                      # 8-byte Folded Reload
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	ld	ra, 48(sp)                      # 8-byte Folded Reload
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	a4, 32
	mv	a5, a1
	mv	a2, s0
	mv	a3, s1
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 0(s9)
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
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	#APP
	vse32.v	v4, (a5)
	#NO_APP
	addi	a3, a3, 128
	addi	a2, a2, 128
	addi	a4, a4, -1
	addi	a5, a5, 128
	bnez	a4, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	a0, a0, 1
	add	s1, s1, s3
	add	s0, s0, s3
	add	a1, a1, s3
	bne	a0, s4, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	mv	a1, t4
	mv	s0, s5
	mv	s1, a7
	ld	s9, 64(sp)                      # 8-byte Folded Reload
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	a4, 32
	mv	a5, a1
	mv	a2, s0
	mv	a3, s1
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 260(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s8)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	a0, a0, 1
	add	s1, s1, s3
	add	s0, s0, s3
	add	a1, a1, s3
	bne	a0, s4, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	mv	a1, t5
	mv	s0, s9
	ld	s8, 72(sp)                      # 8-byte Folded Reload
	mv	s1, s8
.LBB0_34:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_35 Depth 3
	li	a4, 32
	mv	a5, a1
	mv	a2, s0
	mv	a3, s1
.LBB0_35:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_34 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 264(s11)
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
	vse32.v	v2, (a2)
	#NO_APP
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	a0, a0, 1
	add	s1, s1, s3
	add	s0, s0, s3
	add	a1, a1, s3
	bne	a0, s4, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 0
	mv	a1, t6
	mv	s0, ra
	ld	s10, 56(sp)                     # 8-byte Folded Reload
	mv	s1, s10
.LBB0_38:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_39 Depth 3
	li	a4, 32
	mv	a5, a1
	mv	a2, s0
	mv	a3, s1
.LBB0_39:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_38 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 268(s11)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 640(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 768(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 896(s7)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 128
	addi	a2, a2, 128
	addi	a5, a5, 128
	bnez	a4, .LBB0_39
# %bb.40:                               #   in Loop: Header=BB0_38 Depth=2
	addi	a0, a0, 1
	add	s1, s1, s3
	add	s0, s0, s3
	add	a1, a1, s3
	bne	a0, s4, .LBB0_38
# %bb.41:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	fa5, 20(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi7)(a0)
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 1024
	addi	a6, a6, 1
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	addi	s0, s0, 4
	addi	s6, s6, 4
	lui	a1, 4
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	a2, a2, a1
	add	t1, t1, a1
	add	t4, t4, a1
	add	t5, t5, a1
	add	t6, t6, a1
	add	t3, t3, a1
	add	t2, t2, a1
	add	a7, a7, a1
	add	s5, s5, a1
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa2, 36(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa2
	#NO_APP
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a3)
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
	add	s8, s8, a1
	add	s9, s9, a1
	add	s10, s10, a1
	add	ra, ra, a1
	li	a0, 8
	bne	a6, a0, .LBB0_1
	j	.LBB0_46
.LBB0_42:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_22
.LBB0_43:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_23
.LBB0_44:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_24
.LBB0_45:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_25
.LBB0_46:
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
