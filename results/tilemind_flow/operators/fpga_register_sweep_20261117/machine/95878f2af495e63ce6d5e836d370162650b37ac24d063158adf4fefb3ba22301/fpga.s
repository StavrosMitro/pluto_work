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
	li	t1, 0
	li	a5, 0
	li	a4, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	s10, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	s1, %pcrel_hi(Y)
	li	t2, 4
	fmv.w.x	fa5, zero
	fsw	fa5, 36(sp)                     # 4-byte Folded Spill
	li	s0, 256
	lui	t3, 2
	lui	t4, 3
	lui	t6, 4
	lui	a2, 5
	lui	s3, 6
	lui	s4, 7
	lui	s5, 8
	lui	s6, 9
	lui	s9, 10
	lui	s11, 11
	lui	a6, 233472
	lui	a7, 260096
	addi	s7, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t5, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s8, s1, %pcrel_lo(.Lpcrel_hi2)
	addiw	s1, s10, 4
	addiw	a1, s10, 8
	addiw	t0, s10, 12
	fmv.w.x	fa4, a6
	fmv.w.x	fa3, a7
	add	a3, s8, s1
	add	a0, t5, s1
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	add	s1, s1, s7
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	add	a0, s8, a1
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	add	a0, t5, a1
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	add	a1, a1, s7
	sd	a1, 256(sp)                     # 8-byte Folded Spill
	add	a0, s8, t0
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	a0, t5, t0
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	t0, t0, s7
	sd	t0, 232(sp)                     # 8-byte Folded Spill
	lui	s2, 16
	add	a0, s7, s10
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	add	a0, t5, s10
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	add	a0, s8, s10
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	addi	a0, s7, 256
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	addi	a0, t5, 256
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	addi	a0, s8, 256
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	addi	a0, s8, 260
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	addi	a0, t5, 260
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	addi	a0, s7, 260
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	addi	a0, s8, 264
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	addi	a0, t5, 264
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	addi	a0, s7, 264
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	sd	s8, 16(sp)                      # 8-byte Folded Spill
	addi	a0, s8, 268
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	sd	t5, 24(sp)                      # 8-byte Folded Spill
	addi	a0, t5, 268
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	addi	a0, s7, 268
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	fsw	fa4, 12(sp)                     # 4-byte Folded Spill
	fsw	fa3, 308(sp)                    # 4-byte Folded Spill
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
	sd	a3, 96(sp)                      # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	slli	a6, a5, 4
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	flw	fa5, 36(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	ra, a0, %pcrel_lo(.Lpcrel_hi3)
	add	a6, a6, ra
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	sd	a6, 56(sp)                      # 8-byte Folded Spill
	addi	t0, a6, 256
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	slli	a5, a5, 2
	sd	a5, 80(sp)                      # 8-byte Folded Spill
	sd	t1, 104(sp)                     # 8-byte Folded Spill
	mv	t5, t1
	sd	a4, 296(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, a4, 2
	mv	t1, ra
	add	a5, a5, ra
	flw	fa5, 256(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	s1, 32
	mv	a0, t5
	lui	a6, 12
	lui	s8, 13
	lui	ra, 14
	lui	a7, 15
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a3, s7, a0
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	add	a1, a3, s10
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, a2
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s3
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s4
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s5
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s9
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s11
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, a6
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s8
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, ra
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	add	a3, a3, a7
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	addi	s1, s1, -1
	add	a0, a0, s2
	bnez	s1, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	a4, a4, 1
	fsw	fa5, 256(a5)
	addi	t5, t5, 4
	mv	ra, t1
	bne	a4, t2, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	slli	a3, a3, 2
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	mv	t1, a3
	add	a3, a3, ra
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi5)(a1)
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	addi	a1, a3, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	fsw	fa3, 72(sp)                     # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa3
	#NO_APP
	addi	a0, a3, 768
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	fsw	fa5, 76(sp)                     # 4-byte Folded Spill
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	sd	a1, 64(sp)                      # 8-byte Folded Spill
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
	vse32.v	v1, (a0)
	#NO_APP
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	ld	t0, 296(sp)                     # 8-byte Folded Reload
	lui	a6, 12
	lui	t5, 13
	lui	s8, 14
	lui	s1, 15
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a3, t0, 2
	add	a3, a3, ra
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
	add	a5, s7, a1
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s10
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
	vlse32.v	v1, (a0), s0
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
	vlse32.v	v1, (a0), s0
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
	vlse32.v	v1, (a0), s0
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
	vlse32.v	v1, (a0), s0
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s3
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
	flw	fa5, 512(a3)
	add	a0, a5, s4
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
	vlse32.v	v1, (a0), s0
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
	vlse32.v	v1, (a0), s0
	#NO_APP
	flw	fa5, 512(a3)
	add	a0, a5, s9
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
	flw	fa5, 512(a3)
	add	a0, a5, s11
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
	vlse32.v	v1, (a0), s0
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
	vlse32.v	v1, (a0), s0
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
	vlse32.v	v1, (a0), s0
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
	add	a5, a5, s1
	#APP
	vlse32.v	v1, (a5), s0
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
	add	a1, a1, s2
	bnez	a4, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	addi	t0, t0, 1
	fsw	fa5, 0(a3)
	addi	a7, a7, 4
	bne	t0, t2, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	sd	t2, 80(sp)                      # 8-byte Folded Spill
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	addi	a0, ra, 1024
	ld	s3, 296(sp)                     # 8-byte Folded Reload
	slli	s1, s3, 2
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	mv	s11, t1
	add	a1, a0, t1
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	add	a0, a0, s1
	lw	a0, 0(a0)
	mv	s8, ra
	call	__extendsfdf2
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	s9, %pcrel_lo(.Lpcrel_hi6)(a1)
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_38
.LBB0_10:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	add	s5, s8, s1
	lw	a0, 1028(s5)
	flw	fa4, 308(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1280(s5)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_39
.LBB0_11:                               #   in Loop: Header=BB0_1 Depth=1
	addi	s1, s3, 1
	flw	fa4, 308(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1032(s5)
	slli	s6, s1, 2
	add	s4, s8, s6
	fsw	fa5, 1280(s4)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_40
.LBB0_12:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s3, 2
	flw	fa4, 308(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1036(s5)
	slli	a1, a1, 2
	mv	s1, s3
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	add	s3, s8, a1
	fsw	fa5, 1280(s3)
	call	__extendsfdf2
	mv	a1, s9
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_41
.LBB0_13:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s1, 3
	flw	fa3, 308(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa3, fa5
	addi	a6, s8, 1280
	add	a2, s7, s11
	ld	t3, 24(sp)                      # 8-byte Folded Reload
	add	t4, t3, s11
	addi	t1, s8, 1536
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	add	t2, ra, s11
.Lpcrel_hi8:
	auipc	a5, %pcrel_hi(.LCPI0_3)
	add	t0, s7, s2
	addi	t6, s8, 512
	slli	a0, a0, 2
	add	a1, a6, s11
	add	a4, t1, s11
	addi	t5, a3, %pcrel_lo(.Lpcrel_hi7)
	add	a6, a6, a0
	fsw	fa5, 0(a6)
	flw	fa5, %pcrel_lo(.Lpcrel_hi8)(a5)
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	s8, t0, a3
	add	a7, t6, a3
	add	a5, t5, s11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	s1, a5, 256
	ld	a2, 64(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t4)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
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
	vse32.v	v2, (t2)
	#NO_APP
	flw	fa4, 72(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa4, 76(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a1, 48(sp)                      # 8-byte Folded Reload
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
	vsetivli	zero, 31, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (s8), s2
	#NO_APP
	flw	fa5, 0(a7)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s5)
	add	s8, t3, s2
	add	a4, t1, a3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a4)
	add	ra, ra, s2
	add	a2, s8, a3
	add	a5, t5, a3
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a5)
	add	a3, a3, ra
	add	s1, t0, s6
	add	t4, t6, s6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a3), s2
	#NO_APP
	#APP
	vlse32.v	v1, (s1), s2
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s4)
	add	s11, t1, s6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(s11)
	add	a1, s8, s6
	add	a3, t5, s6
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a3)
	add	s6, s6, ra
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	add	s1, t0, a2
	add	t2, t6, a2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s2
	#NO_APP
	#APP
	vsse32.v	v4, (s6), s2
	#NO_APP
	#APP
	vlse32.v	v1, (s1), s2
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s3)
	mv	s1, t1
	add	t3, t1, a2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t3)
	add	t1, t5, a2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t1)
	add	a1, s8, a2
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s2
	#NO_APP
	add	a2, a2, ra
	#APP
	vsse32.v	v4, (a2), s2
	#NO_APP
	add	t0, t0, a0
	add	t6, t6, a0
	#APP
	vlse32.v	v1, (t0), s2
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a6)
	add	t0, s1, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(t0)
	add	t5, t5, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t5)
	add	a1, s8, a0
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s2
	#NO_APP
	add	a0, a0, ra
	#APP
	vsse32.v	v4, (a0), s2
	#NO_APP
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	li	a0, 15
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	ld	a2, 200(sp)                     # 8-byte Folded Reload
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a2), s2
	#NO_APP
	flw	fa5, 0(a7)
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
	vsse32.v	v2, (s1), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a1), s2
	#NO_APP
	addi	a2, a2, 256
	addi	s1, s1, 256
	addi	a0, a0, -1
	addi	a1, a1, 256
	bnez	a0, .LBB0_14
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 168(sp)                     # 8-byte Folded Reload
	ld	a2, 176(sp)                     # 8-byte Folded Reload
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s2
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(s11)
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
	vsse32.v	v2, (s1), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a2), s2
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 256
	addi	s1, s1, 256
	addi	a1, a1, 256
	bnez	a0, .LBB0_16
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 136(sp)                     # 8-byte Folded Reload
	ld	s1, 144(sp)                     # 8-byte Folded Reload
	ld	a2, 152(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s2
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
	flw	fa5, 0(t3)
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
	vsse32.v	v2, (s1), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a2), s2
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 256
	addi	s1, s1, 256
	addi	a1, a1, 256
	bnez	a0, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 15
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	ld	a2, 128(sp)                     # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v1, (a1), s2
	#NO_APP
	flw	fa5, 0(t6)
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
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (s1), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a2), s2
	#NO_APP
	addi	a0, a0, -1
	addi	a2, a2, 256
	addi	s1, s1, 256
	addi	a1, a1, 256
	bnez	a0, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	li	ra, 63
	ld	s6, 208(sp)                     # 8-byte Folded Reload
	ld	s9, 216(sp)                     # 8-byte Folded Reload
	ld	s1, 224(sp)                     # 8-byte Folded Reload
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	s8, 16
	mv	a0, s6
	mv	a1, s9
	mv	a2, s1
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a2), s2
	#NO_APP
	flw	fa5, 0(a7)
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
	vsse32.v	v2, (a1), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a0), s2
	#NO_APP
	addi	a2, a2, 256
	addi	a1, a1, 256
	addi	s8, s8, -1
	addi	a0, a0, 256
	bnez	s8, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	ra, ra, 1
	add	s1, s1, s10
	add	s9, s9, s10
	add	s6, s6, s10
	li	s8, 78
	bne	ra, s8, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 63
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	ld	ra, 296(sp)                     # 8-byte Folded Reload
	lui	s6, 9
	lui	s9, 10
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	s1, 16
	mv	a1, s5
	mv	a4, a2
	mv	a5, a0
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a1), s2
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 1280(s4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(s11)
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
	vsse32.v	v2, (a4), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a5), s2
	#NO_APP
	addi	s1, s1, -1
	addi	a5, a5, 256
	addi	a4, a4, 256
	addi	a1, a1, 256
	bnez	s1, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	a7, a7, 1
	add	a0, a0, s10
	add	a2, a2, s10
	add	s5, s5, s10
	bne	a7, s8, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 63
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	ld	s1, 264(sp)                     # 8-byte Folded Reload
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	lui	t4, 3
	lui	s4, 7
	lui	s5, 8
	lui	s11, 11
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
	vlse32.v	v1, (a5), s2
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
	flw	fa5, 0(t3)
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
	vsse32.v	v2, (a2), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a3), s2
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 256
	addi	a2, a2, 256
	addi	a5, a5, 256
	bnez	a4, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	a7, a7, 1
	add	a0, a0, s10
	add	s1, s1, s10
	add	a1, a1, s10
	bne	a7, s8, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	li	a7, 63
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	ld	t1, 104(sp)                     # 8-byte Folded Reload
	ld	t2, 80(sp)                      # 8-byte Folded Reload
	lui	t3, 2
	lui	s3, 6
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
	vlse32.v	v1, (a5), s2
	#NO_APP
	flw	fa5, 0(t6)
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
	flw	fa5, 0(t0)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(t5)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a2), s2
	#NO_APP
	#APP
	vsse32.v	v4, (a3), s2
	#NO_APP
	addi	a4, a4, -1
	addi	a3, a3, 256
	addi	a2, a2, 256
	addi	a5, a5, 256
	bnez	a4, .LBB0_35
# %bb.36:                               #   in Loop: Header=BB0_34 Depth=2
	addi	a7, a7, 1
	add	a0, a0, s10
	add	s1, s1, s10
	add	a1, a1, s10
	bne	a7, s8, .LBB0_34
# %bb.37:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a5, 88(sp)                      # 8-byte Folded Reload
	addi	a5, a5, 1
	addi	a4, ra, 4
	addi	t2, t2, 4
	addi	t1, t1, 16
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
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	ld	a3, 96(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 16
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	lui	t6, 4
	lui	a2, 5
	li	a0, 16
	bne	a5, a0, .LBB0_1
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
