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
	li	s1, 0
	li	s3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
	lui	s2, 16
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(DXnorm)
	lui	s0, 496
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(DX)
	li	t3, 1024
	fmv.w.x	fa5, zero
	fsw	fa5, 36(sp)                     # 4-byte Folded Spill
	li	s8, 31
	lui	a5, 260096
	lui	s10, 286720
	li	s9, 63
	addi	t4, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s6, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi2)
	addiw	a0, s0, 960
	addi	s5, a3, %pcrel_lo(.Lpcrel_hi3)
	addi	t5, a4, %pcrel_lo(.Lpcrel_hi4)
	fmv.w.x	fa4, a5
	add	t1, t4, s2
	add	t0, s6, s2
	add	t2, a2, s2
	add	t6, t4, s0
	add	s4, s6, s0
	add	s7, a2, s0
	add	ra, t4, a0
	add	a3, s6, a0
	sd	a3, 232(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	addi	a3, a2, 4
	addi	a4, s6, 4
	addi	a5, s5, 512
	addi	s0, t4, 4
	addi	a0, t4, 64
	sd	a0, 216(sp)                     # 8-byte Folded Spill
	addi	a0, s6, 64
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	addi	a7, a2, 64
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	sd	a2, 16(sp)                      # 8-byte Folded Spill
	sd	a2, 200(sp)                     # 8-byte Folded Spill
	li	s11, 8
	fsw	fa4, 244(sp)                    # 4-byte Folded Spill
	sd	t4, 8(sp)                       # 8-byte Folded Spill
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
	sd	s6, 88(sp)                      # 8-byte Folded Spill
	slli	s6, s1, 5
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	sd	s1, 184(sp)                     # 8-byte Folded Spill
	slli	s1, s1, 13
	add	s6, s6, s5
	add	a1, t4, s1
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	add	a6, a0, s1
	ld	a2, 24(sp)                      # 8-byte Folded Reload
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	add	a2, a2, s1
	#APP
	vlse32.v	v1, (a1), t3
	#NO_APP
	addi	t4, s6, 256
	addi	s1, s6, 512
	addi	a0, s6, 768
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a6), t3
	#NO_APP
	flw	fa5, 36(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vlse32.v	v1, (a1), t3
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	sd	t4, 64(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vlse32.v	v1, (a2), t3
	#NO_APP
	#APP
	vlse32.v	v2, (a1), t3
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vlse32.v	v1, (a6), t3
	#NO_APP
	#APP
	vlse32.v	v2, (a2), t3
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, s6, 1024
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vlse32.v	v1, (a6), t3
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	sd	s6, 40(sp)                      # 8-byte Folded Spill
	addi	a6, s6, 544
	sd	s0, 104(sp)                     # 8-byte Folded Spill
	mv	a0, s0
	sd	a5, 192(sp)                     # 8-byte Folded Spill
	mv	a1, a5
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	mv	a2, a4
	sd	a3, 120(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, -256(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 256(a1)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 512(a1)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, -512(a1)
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
	vle32.v	v2, (a2)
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, -256(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 256(a1)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a2, a2, 1024
	addi	a3, a3, 1024
	fsw	fa5, 512(a1)
	addi	a1, a1, 4
	addi	a0, a0, 1024
	bne	a1, a6, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	sd	a7, 96(sp)                      # 8-byte Folded Spill
	ld	s0, 208(sp)                     # 8-byte Folded Reload
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	mv	a4, s3
	ld	t4, 8(sp)                       # 8-byte Folded Reload
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_5 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, a4, 2
	add	a5, a5, s5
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
	mv	a2, s0
	mv	a3, s1
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a3)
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
	vle32.v	v2, (a2)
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
	vse32.v	v3, (a1)
	#NO_APP
	addi	a3, a3, 64
	addi	a2, a2, 64
	addi	a0, a0, -1
	addi	a1, a1, 64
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
	addi	s1, s1, 1024
	addi	s0, s0, 1024
	fsw	fa5, 1024(a5)
	addi	a7, a7, 1024
	bne	a4, s11, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	sd	t2, 160(sp)                     # 8-byte Folded Spill
	mv	a7, t2
	sd	t0, 168(sp)                     # 8-byte Folded Spill
	sd	t1, 176(sp)                     # 8-byte Folded Spill
	mv	t2, s3
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
                                        #         Child Loop BB0_10 Depth 4
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, t2, 2
	add	a5, a5, s5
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
	mv	s0, a7
	mv	a4, t0
	mv	a0, t1
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_10 Depth 4
	li	s1, 16
	mv	a1, s0
	mv	a2, a4
	mv	a3, a0
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        #       Parent Loop BB0_9 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v1, (a3)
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
	vle32.v	v2, (a2)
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
	vse32.v	v3, (a1)
	#NO_APP
	addi	a3, a3, 64
	addi	a2, a2, 64
	addi	s1, s1, -1
	addi	a1, a1, 64
	bnez	s1, .LBB0_10
# %bb.11:                               #   in Loop: Header=BB0_9 Depth=3
	addi	t3, t3, 1
	add	a0, a0, s2
	add	a4, a4, s2
	add	s0, s0, s2
	bne	t3, s8, .LBB0_9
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
	addi	t1, t1, 1024
	addi	t0, t0, 1024
	fsw	fa5, 1024(a5)
	addi	a7, a7, 1024
	bne	t2, s11, .LBB0_8
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	mv	a7, s7
	mv	s0, s4
	mv	s1, t6
	mv	a4, s3
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a5, a4, 2
	add	a5, a5, s5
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
	mv	a2, s0
	mv	a3, s1
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a3)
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
	vle32.v	v2, (a2)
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
	vse32.v	v3, (a1)
	#NO_APP
	addi	a3, a3, 64
	addi	a2, a2, 64
	addi	a0, a0, -1
	addi	a1, a1, 64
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
	addi	s1, s1, 1024
	addi	s0, s0, 1024
	fsw	fa5, 1024(a5)
	addi	a7, a7, 1024
	bne	a4, s11, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	sd	s7, 136(sp)                     # 8-byte Folded Spill
	sd	s4, 144(sp)                     # 8-byte Folded Spill
	sd	t6, 152(sp)                     # 8-byte Folded Spill
	mv	s1, t5
	mv	s0, t4
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	ld	a1, 192(sp)                     # 8-byte Folded Reload
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	sd	ra, 128(sp)                     # 8-byte Folded Spill
	mv	a3, ra
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, -256(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 256(a1)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 512(a1)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, -512(a1)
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
	vle32.v	v2, (a2)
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, -256(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 256(a1)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a3, a3, 1024
	addi	a2, a2, 1024
	fsw	fa5, 512(a1)
	addi	a1, a1, 4
	addi	a0, a0, 1024
	bne	a1, a6, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_1 Depth=1
	slli	s4, s3, 2
	add	s4, s4, s5
	lw	a0, 1280(s4)
	call	__extendsfdf2
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s7, %pcrel_lo(.Lpcrel_hi5)(a1)
	mv	a1, s7
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_34
.LBB0_20:                               #   in Loop: Header=BB0_1 Depth=1
	lw	a0, 1284(s4)
	flw	fa4, 244(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1536(s4)
	call	__extendsfdf2
	mv	a1, s7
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
	lw	a0, 1288(s4)
	slli	a1, a1, 2
	add	a1, a1, s5
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s7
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
	lw	a0, 1292(s4)
	slli	a1, a1, 2
	add	a1, a1, s5
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s7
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
	lw	a0, 1296(s4)
	slli	a1, a1, 2
	add	a1, a1, s5
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s7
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
	lw	a0, 1300(s4)
	slli	a1, a1, 2
	add	a1, a1, s5
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s7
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
	lw	a0, 1304(s4)
	slli	a1, a1, 2
	add	a1, a1, s5
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s7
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
	lw	a0, 1308(s4)
	slli	a1, a1, 2
	add	a1, a1, s5
	fsw	fa5, 1536(a1)
	call	__extendsfdf2
	mv	a1, s7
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
	ld	a1, 56(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 960
	lui	a2, 496
	addiw	a2, a2, 60
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(DXnorm)
	slli	a0, a0, 2
	add	a0, a0, s5
	fsw	fa5, 1536(a0)
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(Xnorm)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi6)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi7)
	add	a3, a3, a1
	add	a0, a0, a1
	mv	t4, s0
	add	a1, a1, s0
	add	a1, a1, a2
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	t3, 1024
	#APP
	vlse32.v	v1, (a1), t3
	#NO_APP
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	add	a3, a3, a2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a3), t3
	#NO_APP
	#APP
	vlse32.v	v1, (a1), t3
	#NO_APP
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	add	a0, a0, a2
	#APP
	vlse32.v	v1, (a0), t3
	#NO_APP
	#APP
	vlse32.v	v2, (a1), t3
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a1, 80(sp)                      # 8-byte Folded Reload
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
	vlse32.v	v1, (a3), t3
	#NO_APP
	#APP
	vlse32.v	v2, (a0), t3
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a0, 72(sp)                      # 8-byte Folded Reload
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
	vlse32.v	v1, (a3), t3
	#NO_APP
	ld	a0, 48(sp)                      # 8-byte Folded Reload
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
	mv	t5, s1
	mv	a6, s1
	ld	s6, 88(sp)                      # 8-byte Folded Reload
	mv	a7, s6
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	mv	t1, s3
	ld	t6, 152(sp)                     # 8-byte Folded Reload
	ld	s4, 144(sp)                     # 8-byte Folded Reload
	ld	s7, 136(sp)                     # 8-byte Folded Reload
	ld	ra, 128(sp)                     # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
                                        #         Child Loop BB0_30 Depth 4
	slli	a4, t1, 2
	add	a4, a4, s5
	li	t2, 31
	mv	s1, a6
	mv	s0, a7
	mv	a5, t0
.LBB0_29:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_30 Depth 4
	li	a3, 16
	mv	a0, s1
	mv	a1, s0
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
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 1024(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa5, 768(a4)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	fmv.w.x	fa5, s10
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
	vse32.v	v2, (a0)
	#NO_APP
	addi	a2, a2, 64
	addi	a1, a1, 64
	addi	a3, a3, -1
	addi	a0, a0, 64
	bnez	a3, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_29 Depth=3
	addi	t2, t2, 1
	add	a5, a5, s2
	add	s0, s0, s2
	add	s1, s1, s2
	bne	t2, s9, .LBB0_29
# %bb.32:                               #   in Loop: Header=BB0_28 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	bne	t1, s11, .LBB0_28
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 1
	addi	s3, s3, 8
	addi	s11, s11, 8
	lui	a0, 2
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	ld	a4, 112(sp)                     # 8-byte Folded Reload
	add	a4, a4, a0
	ld	a5, 192(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 32
	ld	s0, 104(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a1, 216(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	ld	a1, 208(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	ld	a7, 96(sp)                      # 8-byte Folded Reload
	add	a7, a7, a0
	ld	t1, 176(sp)                     # 8-byte Folded Reload
	add	t1, t1, a0
	ld	t0, 168(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	ld	t2, 160(sp)                     # 8-byte Folded Reload
	add	t2, t2, a0
	add	t6, t6, a0
	add	s4, s4, a0
	add	s7, s7, a0
	add	ra, ra, a0
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 232(sp)                     # 8-byte Folded Spill
	ld	a1, 224(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 224(sp)                     # 8-byte Folded Spill
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	add	s6, s6, a0
	add	t5, t5, a0
	li	a0, 8
	bne	s1, a0, .LBB0_1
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
