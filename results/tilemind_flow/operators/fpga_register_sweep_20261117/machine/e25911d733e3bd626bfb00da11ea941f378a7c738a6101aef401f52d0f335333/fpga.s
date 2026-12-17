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
	addi	sp, sp, -560
	sd	ra, 552(sp)                     # 8-byte Folded Spill
	sd	s0, 544(sp)                     # 8-byte Folded Spill
	sd	s1, 536(sp)                     # 8-byte Folded Spill
	sd	s2, 528(sp)                     # 8-byte Folded Spill
	sd	s3, 520(sp)                     # 8-byte Folded Spill
	sd	s4, 512(sp)                     # 8-byte Folded Spill
	sd	s5, 504(sp)                     # 8-byte Folded Spill
	sd	s6, 496(sp)                     # 8-byte Folded Spill
	sd	s7, 488(sp)                     # 8-byte Folded Spill
	sd	s8, 480(sp)                     # 8-byte Folded Spill
	sd	s9, 472(sp)                     # 8-byte Folded Spill
	sd	s10, 464(sp)                    # 8-byte Folded Spill
	sd	s11, 456(sp)                    # 8-byte Folded Spill
	li	t2, 0
	li	s5, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
	lui	s4, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Xnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(DXnorm)
	lui	s6, 16
	lui	a3, 496
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(DX)
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(.L_MergedGlobals)
	fmv.w.x	fa5, zero
	fsw	fa5, 68(sp)                     # 4-byte Folded Spill
	li	s3, 256
	li	s7, 31
	lui	s1, 512
	lui	s10, 286720
	li	s11, 63
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t4, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	t5, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	t3, a4, %pcrel_lo(.Lpcrel_hi3)
	addi	s8, a5, %pcrel_lo(.Lpcrel_hi4)
	addiw	a4, s1, -256
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	add	t6, a0, s4
	add	ra, t4, s4
	add	a6, t5, s4
	add	a4, a0, s6
	add	a7, t4, s6
	add	t1, t5, s6
	add	a5, a0, a3
	sd	a5, 432(sp)                     # 8-byte Folded Spill
	add	a5, t4, a3
	sd	a5, 424(sp)                     # 8-byte Folded Spill
	add	a3, a3, t5
	sd	a3, 416(sp)                     # 8-byte Folded Spill
	addi	a3, s8, 256
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	addi	a3, s8, 512
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	sd	a0, 440(sp)                     # 8-byte Folded Spill
	addi	a0, a0, 256
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	addi	a0, t4, 256
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	addi	a0, t5, 256
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	sd	t4, 56(sp)                      # 8-byte Folded Spill
	sd	t5, 48(sp)                      # 8-byte Folded Spill
	li	s2, 8
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
                                        #     Child Loop BB0_24 Depth 2
                                        #       Child Loop BB0_25 Depth 3
                                        #         Child Loop BB0_26 Depth 4
	sd	a4, 400(sp)                     # 8-byte Folded Spill
	sd	t5, 328(sp)                     # 8-byte Folded Spill
	sd	t4, 336(sp)                     # 8-byte Folded Spill
	sd	t3, 384(sp)                     # 8-byte Folded Spill
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	slli	a0, t2, 5
	slli	s9, s5, 2
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	add	s1, s8, a0
	ld	a2, 48(sp)                      # 8-byte Folded Reload
	add	a2, a2, a0
	ld	t0, 32(sp)                      # 8-byte Folded Reload
	add	a5, t0, a0
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	a3, a3, a0
	ld	t4, 24(sp)                      # 8-byte Folded Reload
	add	a0, a0, t4
	add	a4, t0, s9
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	s1, 304(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	flw	fa5, 68(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	sd	a5, 312(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a4)
	add	s1, t4, s9
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s1)
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	add	a0, a2, s9
	add	a1, s8, s9
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(a1)
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	add	a0, a3, s9
	ld	a5, 0(sp)                       # 8-byte Folded Reload
	add	a1, a5, s9
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a1), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a4, 448(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, s9, 4
	add	a4, t0, a0
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a4)
	add	s1, t4, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s1)
	add	a1, a2, a0
	add	s0, s8, a0
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	sd	s0, 224(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(s0)
	add	a1, a3, a0
	add	a0, a0, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a4, 272(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, s9, 8
	add	a4, t0, a0
	sd	s1, 264(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a4)
	add	s1, t4, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s1)
	add	a1, a2, a0
	add	s0, s8, a0
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	sd	s0, 184(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(s0)
	add	a1, a3, a0
	add	a0, a0, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a4, 248(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, s9, 12
	add	a4, t0, a0
	sd	s1, 240(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a4)
	add	s1, t4, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s1)
	add	a1, a2, a0
	add	s0, s8, a0
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(s0)
	add	a1, a3, a0
	add	a0, a0, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a4, 232(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, s9, 16
	add	a4, t0, a0
	sd	s1, 216(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a4)
	add	s1, t4, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s1)
	add	a1, a2, a0
	add	s0, s8, a0
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	sd	s0, 152(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(s0)
	add	a1, a3, a0
	add	a0, a0, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a4, 200(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, s9, 20
	add	a4, t0, a0
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a4)
	add	s1, t4, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s1)
	add	a1, a2, a0
	add	s0, s8, a0
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(s0)
	add	a1, a3, a0
	add	a0, a0, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, s9, 24
	add	t3, t0, a0
	sd	s1, 168(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(t3)
	add	t5, t4, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(t5)
	add	a1, a2, a0
	add	a4, s8, a0
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	sd	a4, 136(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(a4)
	add	a1, a3, a0
	add	a0, a0, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t3)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, s9, 28
	add	t0, t0, a0
	fsw	fa5, 0(t5)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(t0)
	add	t4, t4, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(t4)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	add	a1, a2, a0
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	add	a1, s8, a0
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, a3, a0
	#APP
	vlse32.v	v1, (a1), s3
	#NO_APP
	add	a0, a0, a5
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t0)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(t4)
	sd	t2, 392(sp)                     # 8-byte Folded Spill
	slli	s0, t2, 3
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	addi	a0, s5, 1
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	addi	a0, s5, 2
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	addi	a0, s5, 3
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	addi	a0, s5, 4
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	addi	a0, s5, 5
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	addi	a0, s5, 6
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	addi	a0, s5, 7
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	sd	a6, 360(sp)                     # 8-byte Folded Spill
	sd	ra, 368(sp)                     # 8-byte Folded Spill
	sd	t6, 376(sp)                     # 8-byte Folded Spill
	mv	a4, s5
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a1, a4, 2
	add	a1, a1, s8
	flw	fa5, 256(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a1)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a5, 15
	mv	a0, a6
	mv	a2, ra
	mv	a3, t6
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a3), s3
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	add	a3, a3, s4
	add	a2, a2, s4
	addi	a5, a5, -1
	add	a0, a0, s4
	bnez	a5, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a4, a4, 1
	addi	t6, t6, 4
	addi	ra, ra, 4
	fsw	fa5, 512(a1)
	addi	a6, a6, 4
	bne	a4, s2, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	sd	t1, 344(sp)                     # 8-byte Folded Spill
	mv	a6, t1
	sd	a7, 352(sp)                     # 8-byte Folded Spill
	ld	t2, 400(sp)                     # 8-byte Folded Reload
	sd	s5, 408(sp)                     # 8-byte Folded Spill
	mv	a3, s5
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
                                        #         Child Loop BB0_8 Depth 4
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a4, a3, 2
	add	a4, a4, s8
	flw	fa5, 256(a4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a1, 1
	mv	a5, a6
	mv	a0, a7
	mv	t1, t2
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_8 Depth 4
	li	s5, 16
	mv	s1, a5
	mv	s0, a0
	mv	a2, t1
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        #       Parent Loop BB0_7 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vlse32.v	v1, (a2), s3
	#NO_APP
	flw	fa5, 0(a4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (s0), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (s1), s3
	#NO_APP
	add	a2, a2, s4
	add	s0, s0, s4
	addi	s5, s5, -1
	add	s1, s1, s4
	bnez	s5, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=3
	addi	a1, a1, 1
	add	t1, t1, s6
	add	a0, a0, s6
	add	a5, a5, s6
	bne	a1, s7, .LBB0_7
# %bb.10:                               #   in Loop: Header=BB0_6 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a3, a3, 1
	addi	t2, t2, 4
	addi	a7, a7, 4
	fsw	fa5, 512(a4)
	addi	a6, a6, 4
	bne	a3, s2, .LBB0_6
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 416(sp)                     # 8-byte Folded Reload
	ld	s0, 424(sp)                     # 8-byte Folded Reload
	ld	s1, 432(sp)                     # 8-byte Folded Reload
	ld	a4, 408(sp)                     # 8-byte Folded Reload
	ld	t2, 296(sp)                     # 8-byte Folded Reload
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	a1, a4, 2
	add	a1, a1, s8
	flw	fa5, 256(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a1)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a5, 15
	mv	a0, a6
	mv	a2, s0
	mv	a3, s1
.LBB0_13:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a3), s3
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a2), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	add	a3, a3, s4
	add	a2, a2, s4
	addi	a5, a5, -1
	add	a0, a0, s4
	bnez	a5, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a4, a4, 1
	addi	s1, s1, 4
	addi	s0, s0, 4
	fsw	fa5, 512(a1)
	addi	a6, a6, 4
	bne	a4, s2, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a1, 448(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a2, 280(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a2)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	lui	t1, 511
	ld	a6, 440(sp)                     # 8-byte Folded Reload
	add	a6, a6, t1
	add	a0, a6, s9
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	flw	fa5, 0(t2)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(Xnorm)
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi5)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a7, 256(sp)                     # 8-byte Folded Spill
	add	a7, a7, t1
	add	a0, a7, s9
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(DXnorm)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi6)
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	add	t1, t1, a0
	add	s9, s9, t1
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (s9), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a2)
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	slli	s0, s0, 2
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	add	a0, a6, s0
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a0, a7, s0
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	add	a0, t1, s0
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a1, 248(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a2)
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	slli	s5, s5, 2
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	add	a0, a6, s5
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a0, a7, s5
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	add	a0, t1, s5
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a1, 232(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a2, 216(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a2)
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	slli	a3, a0, 2
	add	a0, a6, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	add	a0, a7, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	add	a0, t1, a3
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a2, 192(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a2)
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	slli	a3, a0, 2
	add	a0, a6, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	add	a0, a7, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	sd	a3, 248(sp)                     # 8-byte Folded Spill
	add	a0, t1, a3
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a1, 176(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a2, 168(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a2)
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	slli	a3, a0, 2
	add	a0, a6, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	add	a0, a7, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	sd	a3, 264(sp)                     # 8-byte Folded Spill
	add	a0, t1, a3
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(t5)
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	slli	a1, a0, 2
	add	a0, a6, a1
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	add	a0, a7, a1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s3
	#NO_APP
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	add	a0, t1, a1
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	#APP
	vsse32.v	v3, (a0), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t3)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(t5)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(t0)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(t4)
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	slli	a1, a0, 2
	add	a6, a6, a1
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a6), s3
	#NO_APP
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	add	a7, a7, a1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a7), s3
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfredosum.vs	v30, v3, v30
	#NO_APP
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	add	t1, t1, a1
	#APP
	vsse32.v	v3, (t1), s3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t0)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	lw	a0, 768(t2)
	fsw	fa5, 0(t4)
	mv	s9, t2
	call	__extendsfdf2
.Lpcrel_hi7:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s1, %pcrel_lo(.Lpcrel_hi7)(a1)
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_30
.LBB0_16:                               #   in Loop: Header=BB0_1 Depth=1
	add	s0, s0, s8
	lw	a0, 768(s0)
	lui	a1, 260096
	fmv.w.x	fa4, a1
	fsw	fa4, 448(sp)                    # 4-byte Folded Spill
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s9)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_31
.LBB0_17:                               #   in Loop: Header=BB0_1 Depth=1
	add	s5, s5, s8
	lw	a0, 768(s5)
	flw	fa4, 448(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s0)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_32
.LBB0_18:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s9, 240(sp)                     # 8-byte Folded Reload
	add	s9, s9, s8
	lw	a0, 768(s9)
	flw	fa4, 448(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s5)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_33
.LBB0_19:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s0, 248(sp)                     # 8-byte Folded Reload
	add	s0, s0, s8
	lw	a0, 768(s0)
	flw	fa4, 448(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s9)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_34
.LBB0_20:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s5, 264(sp)                     # 8-byte Folded Reload
	add	s5, s5, s8
	lw	a0, 768(s5)
	flw	fa4, 448(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s0)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_35
.LBB0_21:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s0, 272(sp)                     # 8-byte Folded Reload
	add	s0, s0, s8
	lw	a0, 768(s0)
	flw	fa4, 448(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s5)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_36
.LBB0_22:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s5, 280(sp)                     # 8-byte Folded Reload
	add	s5, s5, s8
	lw	a0, 768(s5)
	flw	fa4, 448(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s0)
	call	__extendsfdf2
	mv	a1, s1
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_37
.LBB0_23:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa4, 448(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	slli	a0, a0, 2
	fsw	fa5, 1024(s5)
	ld	a1, 440(sp)                     # 8-byte Folded Reload
	add	a1, a1, a0
	ld	a2, 208(sp)                     # 8-byte Folded Reload
	add	a2, a2, a0
	ld	a3, 256(sp)                     # 8-byte Folded Reload
	add	a0, a0, a3
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	ld	a3, 40(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	add	a2, a2, a3
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 304(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a0, a0, a3
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	ld	a0, 312(sp)                     # 8-byte Folded Reload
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
	ld	a0, 320(sp)                     # 8-byte Folded Reload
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
	ld	t3, 384(sp)                     # 8-byte Folded Reload
	mv	a6, t3
	ld	t4, 336(sp)                     # 8-byte Folded Reload
	mv	a7, t4
	ld	t5, 328(sp)                     # 8-byte Folded Reload
	mv	t0, t5
	ld	s5, 408(sp)                     # 8-byte Folded Reload
	mv	t1, s5
.LBB0_24:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_25 Depth 3
                                        #         Child Loop BB0_26 Depth 4
	slli	a4, t1, 2
	add	a4, a4, s8
	li	t2, 31
	mv	s1, a6
	mv	s0, a7
	mv	a5, t0
.LBB0_25:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_26 Depth 4
	li	a3, 16
	mv	a0, s1
	mv	a1, s0
	mv	a2, a5
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        #       Parent Loop BB0_25 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 1024(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vlse32.v	v2, (a2), s3
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vlse32.v	v4, (a1), s3
	#NO_APP
	flw	fa5, 256(a4)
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
	vsse32.v	v2, (a0), s3
	#NO_APP
	add	a2, a2, s4
	add	a1, a1, s4
	addi	a3, a3, -1
	add	a0, a0, s4
	bnez	a3, .LBB0_26
# %bb.27:                               #   in Loop: Header=BB0_25 Depth=3
	addi	t2, t2, 1
	add	a5, a5, s6
	add	s0, s0, s6
	add	s1, s1, s6
	bne	t2, s11, .LBB0_25
# %bb.28:                               #   in Loop: Header=BB0_24 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t1, s2, .LBB0_24
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t2, 392(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 1
	addi	s5, s5, 8
	addi	s2, s2, 8
	ld	t6, 376(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 32
	ld	ra, 368(sp)                     # 8-byte Folded Reload
	addi	ra, ra, 32
	ld	a6, 360(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 32
	ld	a4, 400(sp)                     # 8-byte Folded Reload
	addi	a4, a4, 32
	ld	a7, 352(sp)                     # 8-byte Folded Reload
	addi	a7, a7, 32
	ld	t1, 344(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 32
	ld	a0, 432(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 432(sp)                     # 8-byte Folded Spill
	ld	a0, 424(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 424(sp)                     # 8-byte Folded Spill
	ld	a0, 416(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 416(sp)                     # 8-byte Folded Spill
	addi	t5, t5, 32
	addi	t4, t4, 32
	addi	t3, t3, 32
	li	a0, 8
	bne	t2, a0, .LBB0_1
	j	.LBB0_38
.LBB0_30:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_16
.LBB0_31:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_17
.LBB0_32:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_18
.LBB0_33:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_19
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
.LBB0_38:
	ld	ra, 552(sp)                     # 8-byte Folded Reload
	ld	s0, 544(sp)                     # 8-byte Folded Reload
	ld	s1, 536(sp)                     # 8-byte Folded Reload
	ld	s2, 528(sp)                     # 8-byte Folded Reload
	ld	s3, 520(sp)                     # 8-byte Folded Reload
	ld	s4, 512(sp)                     # 8-byte Folded Reload
	ld	s5, 504(sp)                     # 8-byte Folded Reload
	ld	s6, 496(sp)                     # 8-byte Folded Reload
	ld	s7, 488(sp)                     # 8-byte Folded Reload
	ld	s8, 480(sp)                     # 8-byte Folded Reload
	ld	s9, 472(sp)                     # 8-byte Folded Reload
	ld	s10, 464(sp)                    # 8-byte Folded Reload
	ld	s11, 456(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 560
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

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1280
	.size	.L_MergedGlobals, 1280

	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals
	.size	bn_gamma, 256
	.globl	S2
.set S2, .L_MergedGlobals+256
	.size	S2, 256
	.globl	S1
.set S1, .L_MergedGlobals+512
	.size	S1, 256
	.globl	bn_var
.set bn_var, .L_MergedGlobals+768
	.size	bn_var, 256
	.globl	invstd
.set invstd, .L_MergedGlobals+1024
	.size	invstd, 256
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym DY
	.addrsig_sym DXnorm
	.addrsig_sym Xnorm
	.addrsig_sym DX
	.addrsig_sym .L_MergedGlobals
