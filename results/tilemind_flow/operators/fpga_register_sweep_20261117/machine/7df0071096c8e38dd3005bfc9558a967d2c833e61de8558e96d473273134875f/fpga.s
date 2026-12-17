	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -352
	sd	ra, 344(sp)                     # 8-byte Folded Spill
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	sd	s2, 320(sp)                     # 8-byte Folded Spill
	sd	s3, 312(sp)                     # 8-byte Folded Spill
	sd	s4, 304(sp)                     # 8-byte Folded Spill
	sd	s5, 296(sp)                     # 8-byte Folded Spill
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	sd	s7, 280(sp)                     # 8-byte Folded Spill
	sd	s8, 272(sp)                     # 8-byte Folded Spill
	sd	s9, 264(sp)                     # 8-byte Folded Spill
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	sd	s11, 248(sp)                    # 8-byte Folded Spill
	li	s5, 0
	li	s3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
	lui	s1, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(DXnorm)
	lui	s6, 16
	lui	a6, 496
	lui	t1, 511
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi4:
	auipc	a3, %pcrel_hi(DX)
	fmv.w.x	fa5, zero
	fsw	fa5, 28(sp)                     # 4-byte Folded Spill
	li	s0, 256
	li	s7, 31
	lui	a7, 260096
	lui	t0, 512
	lui	s8, 286720
	li	s9, 63
	addi	a4, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a0, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a1, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	s11, a5, %pcrel_lo(.Lpcrel_hi3)
	addi	t6, a3, %pcrel_lo(.Lpcrel_hi4)
	fmv.w.x	fa4, a7
	addiw	a2, t0, -256
	sd	a2, 0(sp)                       # 8-byte Folded Spill
	add	t5, a4, s1
	add	t0, a0, s1
	add	a7, a1, s1
	add	t2, a4, s6
	add	t3, a0, s6
	add	t4, a1, s6
	add	s2, a4, a6
	add	s4, a0, a6
	add	ra, a1, a6
	add	a2, a1, t1
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	add	a2, a0, t1
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	add	t1, t1, a4
	sd	t1, 216(sp)                     # 8-byte Folded Spill
	addi	t1, a1, 256
	addi	a2, a0, 256
	sd	a4, 168(sp)                     # 8-byte Folded Spill
	addi	a4, a4, 256
	addi	a5, s11, 512
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	sd	a1, 8(sp)                       # 8-byte Folded Spill
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	li	s10, 8
	fsw	fa4, 244(sp)                    # 4-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_5 Depth 3
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #     Child Loop BB0_18 Depth 2
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	sd	s4, 184(sp)                     # 8-byte Folded Spill
	sd	s2, 192(sp)                     # 8-byte Folded Spill
	sd	t6, 152(sp)                     # 8-byte Folded Spill
	slli	a1, s5, 5
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	add	t6, s11, a1
	ld	a6, 168(sp)                     # 8-byte Folded Reload
	add	a6, a6, a1
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	add	a0, a0, a1
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	s4, t6, 256
	addi	a3, t6, 512
	addi	s2, t6, 768
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	flw	fa5, 28(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	sd	s4, 40(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (s4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s2)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	sd	s2, 48(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v2, (s2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, t6, 1024
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	sd	t6, 64(sp)                      # 8-byte Folded Spill
	addi	a6, t6, 544
	sd	s5, 160(sp)                     # 8-byte Folded Spill
	slli	s5, s5, 3
	sd	a5, 176(sp)                     # 8-byte Folded Spill
	mv	a0, a5
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	mv	a1, a4
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	sd	t1, 88(sp)                      # 8-byte Folded Spill
	mv	a3, t1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, -256(a0)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 256(a0)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 512(a0)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, -512(a0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vfmul.vv	v4, v2, v1
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v2
	#NO_APP
	#APP
	vfredosum.vs	v29, v1, v29
	#NO_APP
	#APP
	vfredosum.vs	v28, v3, v28
	#NO_APP
	#APP
	vsse32.v	v3, (a3), s0
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, -256(a0)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a0)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 256(a0)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a2, a2, 4
	addi	a3, a3, 4
	fsw	fa5, 512(a0)
	addi	a0, a0, 4
	addi	a1, a1, 4
	bne	a0, a6, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	sd	a7, 128(sp)                     # 8-byte Folded Spill
	sd	t0, 136(sp)                     # 8-byte Folded Spill
	sd	t5, 144(sp)                     # 8-byte Folded Spill
	mv	a4, s3
	ld	t6, 192(sp)                     # 8-byte Folded Reload
	ld	s2, 184(sp)                     # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_5 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, a4, 2
	add	a5, a5, s11
	flw	fa5, 256(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a5)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 768(a5)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 1024(a5)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, 15
	mv	a1, a7
	mv	a2, t0
	mv	a3, t5
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vfmul.vv	v4, v2, v1
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v2
	#NO_APP
	#APP
	vfredosum.vs	v29, v1, v29
	#NO_APP
	#APP
	vfredosum.vs	v28, v3, v28
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s0
	#NO_APP
	add	a3, a3, s1
	add	a2, a2, s1
	addi	a0, a0, -1
	add	a1, a1, s1
	bnez	a0, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 512(a5)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 768(a5)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a4, a4, 1
	addi	t5, t5, 4
	addi	t0, t0, 4
	fsw	fa5, 1024(a5)
	addi	a7, a7, 4
	bne	a4, s10, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	sd	t4, 104(sp)                     # 8-byte Folded Spill
	mv	a7, t4
	sd	t3, 112(sp)                     # 8-byte Folded Spill
	mv	t0, t3
	sd	t2, 120(sp)                     # 8-byte Folded Spill
	mv	t1, t2
	mv	t2, s3
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, t2, 2
	add	a5, a5, s11
	flw	fa5, 256(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a5)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 768(a5)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 1024(a5)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	t3, 1
	mv	t4, a7
	mv	t5, t0
	mv	a0, t1
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	li	a4, 16
	mv	a1, t4
	mv	a2, t5
	mv	a3, a0
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vfmul.vv	v4, v2, v1
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v2
	#NO_APP
	#APP
	vfredosum.vs	v29, v1, v29
	#NO_APP
	#APP
	vfredosum.vs	v28, v3, v28
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s0
	#NO_APP
	add	a3, a3, s1
	add	a2, a2, s1
	addi	a4, a4, -1
	add	a1, a1, s1
	bnez	a4, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	addi	t3, t3, 1
	add	a0, a0, s6
	add	t5, t5, s6
	add	t4, t4, s6
	bne	t3, s7, .LBB0_9
# %bb.12:                               #   in Loop: Header=BB0_8 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 512(a5)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 768(a5)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	t2, t2, 1
	addi	t1, t1, 4
	addi	t0, t0, 4
	fsw	fa5, 1024(a5)
	addi	a7, a7, 4
	bne	t2, s10, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	mv	a7, ra
	mv	t0, s2
	mv	t1, t6
	mv	a4, s3
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, a4, 2
	add	a5, a5, s11
	flw	fa5, 256(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a5)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 768(a5)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 1024(a5)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, 15
	mv	a1, a7
	mv	a2, t0
	mv	a3, t1
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vfmul.vv	v4, v2, v1
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v2
	#NO_APP
	#APP
	vfredosum.vs	v29, v1, v29
	#NO_APP
	#APP
	vfredosum.vs	v28, v3, v28
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s0
	#NO_APP
	add	a3, a3, s1
	add	a2, a2, s1
	addi	a0, a0, -1
	add	a1, a1, s1
	bnez	a0, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 512(a5)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 768(a5)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a4, a4, 1
	addi	t1, t1, 4
	addi	t0, t0, 4
	fsw	fa5, 1024(a5)
	addi	a7, a7, 4
	bne	a4, s10, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	sd	ra, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	ld	a2, 224(sp)                     # 8-byte Folded Reload
	ld	a3, 232(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, -256(a0)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 256(a0)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 512(a0)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	flw	fa5, -512(a0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	#APP
	vfmul.vv	v4, v2, v1
	#NO_APP
	#APP
	vfredosum.vs	v30, v4, v30
	#NO_APP
	#APP
	vfmul.vv	v1, v3, v2
	#NO_APP
	#APP
	vfredosum.vs	v29, v1, v29
	#NO_APP
	#APP
	vfredosum.vs	v28, v3, v28
	#NO_APP
	#APP
	vsse32.v	v3, (a3), s0
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, -256(a0)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a0)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 256(a0)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a2, a2, 4
	addi	a3, a3, 4
	fsw	fa5, 512(a0)
	addi	a0, a0, 4
	addi	a1, a1, 4
	bne	a0, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	slli	s2, s3, 2
	add	s2, s2, s11
	lw	a0, 1280(s2)
	call	__extendsfdf2
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s4, %pcrel_lo(.Lpcrel_hi5)(a1)
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_34
.LBB0_20:                               #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 1284(s2)
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1536(s2)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_35
.LBB0_21:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s3, 1
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1288(s2)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_36
.LBB0_22:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s3, 2
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1292(s2)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_37
.LBB0_23:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s3, 3
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1296(s2)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_38
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s3, 4
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1300(s2)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_39
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s3, 5
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1304(s2)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_40
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a1, s3, 6
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	lw	a0, 1308(s2)
	slli	a1, a1, 2
	add	a1, a1, s11
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_41
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	addi	a0, s3, 7
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	slli	a1, s5, 2
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(DXnorm)
	slli	a0, a0, 2
	add	a0, a0, s11
	fsw	fa5, 1536(a0)
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(Xnorm)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi6)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi7)
	add	a2, a2, a1
	add	a0, a0, a1
	ld	a3, 168(sp)                     # 8-byte Folded Reload
	add	a1, a1, a3
	ld	a3, 0(sp)                       # 8-byte Folded Reload
	add	a1, a1, a3
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	add	a2, a2, a3
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	add	a0, a0, a3
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	t6, 152(sp)                     # 8-byte Folded Reload
	mv	a6, t6
	ld	a7, 208(sp)                     # 8-byte Folded Reload
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	mv	t1, s3
	ld	s2, 192(sp)                     # 8-byte Folded Reload
	ld	s4, 184(sp)                     # 8-byte Folded Reload
	ld	ra, 96(sp)                      # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	slli	a4, t1, 2
	add	a4, a4, s11
	li	t2, 31
	mv	t3, a6
	mv	t4, a7
	mv	a5, t0
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a3, 16
	mv	a0, t3
	mv	a1, t4
	mv	a2, a5
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        #       Parent Loop BB0_29 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 1536(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s0
	#NO_APP
	flw	fa5, 1024(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a1), s0
	#NO_APP
	flw	fa5, 768(a4)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	fmv.w.x	fa5, s8
	#APP
	vfmul.vv	v6, v4, v5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v6
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v3
	#NO_APP
	#APP
	vfsub.vv	v3, v2, v5
	#NO_APP
	#APP
	vfmul.vv	v2, v1, v3
	#NO_APP
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	add	a2, a2, s1
	add	a1, a1, s1
	addi	a3, a3, -1
	add	a0, a0, s1
	bnez	a3, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	t2, t2, 1
	add	a5, a5, s6
	add	t4, t4, s6
	add	t3, t3, s6
	bne	t2, s9, .LBB0_29
# %bb.32:                               #   in Loop: Header=BB0_28 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t1, s10, .LBB0_28
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s5, 160(sp)                     # 8-byte Folded Reload
	addi	s5, s5, 1
	addi	s3, s3, 8
	addi	s10, s10, 8
	ld	t1, 88(sp)                      # 8-byte Folded Reload
	addi	t1, t1, 32
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 32
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	addi	a4, a4, 32
	ld	a5, 176(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 32
	ld	t5, 144(sp)                     # 8-byte Folded Reload
	addi	t5, t5, 32
	ld	t0, 136(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 32
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 32
	ld	t2, 120(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 32
	ld	t3, 112(sp)                     # 8-byte Folded Reload
	addi	t3, t3, 32
	ld	t4, 104(sp)                     # 8-byte Folded Reload
	addi	t4, t4, 32
	addi	s2, s2, 32
	addi	s4, s4, 32
	addi	ra, ra, 32
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	addi	t6, t6, 32
	li	a0, 8
	bne	s5, a0, .LBB0_1
	j	.LBB0_42
.LBB0_34:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_20
.LBB0_35:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_21
.LBB0_36:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_22
.LBB0_37:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_23
.LBB0_38:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_24
.LBB0_39:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_25
.LBB0_40:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_26
.LBB0_41:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_27
.LBB0_42:
	ld	ra, 344(sp)                     # 8-byte Folded Reload
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	ld	s1, 328(sp)                     # 8-byte Folded Reload
	ld	s2, 320(sp)                     # 8-byte Folded Reload
	ld	s3, 312(sp)                     # 8-byte Folded Reload
	ld	s4, 304(sp)                     # 8-byte Folded Reload
	ld	s5, 296(sp)                     # 8-byte Folded Reload
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	s7, 280(sp)                     # 8-byte Folded Reload
	ld	s8, 272(sp)                     # 8-byte Folded Reload
	ld	s9, 264(sp)                     # 8-byte Folded Reload
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 352
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	2097152
	.size	DY, 2097152

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	2097152
	.size	DXnorm, 2097152

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	2097152
	.size	Xnorm, 2097152

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2097152
	.size	I, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	2097152
	.size	Y, 2097152

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	256
	.size	bn_beta, 256

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	256
	.size	bn_mean, 256

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	256
	.size	running_mean, 256

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	256
	.size	running_var, 256

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	256
	.size	bn_sum, 256

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	256
	.size	bn_sqsum, 256

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1792
	.size	.L_MergedGlobals, 1792

	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals
	.size	bn_gamma, 256
	.globl	DB
.set DB, .L_MergedGlobals+256
	.size	DB, 256
	.globl	DG
.set DG, .L_MergedGlobals+512
	.size	DG, 256
	.globl	S2
.set S2, .L_MergedGlobals+768
	.size	S2, 256
	.globl	S1
.set S1, .L_MergedGlobals+1024
	.size	S1, 256
	.globl	bn_var
.set bn_var, .L_MergedGlobals+1280
	.size	bn_var, 256
	.globl	invstd
.set invstd, .L_MergedGlobals+1536
	.size	invstd, 256
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym DY
	.addrsig_sym DXnorm
	.addrsig_sym Xnorm
	.addrsig_sym DX
	.addrsig_sym .L_MergedGlobals
