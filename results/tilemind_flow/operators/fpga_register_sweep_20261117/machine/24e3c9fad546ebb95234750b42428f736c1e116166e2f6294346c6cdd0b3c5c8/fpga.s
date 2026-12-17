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
	addi	sp, sp, -512
	sd	ra, 504(sp)                     # 8-byte Folded Spill
	sd	s0, 496(sp)                     # 8-byte Folded Spill
	sd	s1, 488(sp)                     # 8-byte Folded Spill
	sd	s2, 480(sp)                     # 8-byte Folded Spill
	sd	s3, 472(sp)                     # 8-byte Folded Spill
	sd	s4, 464(sp)                     # 8-byte Folded Spill
	sd	s5, 456(sp)                     # 8-byte Folded Spill
	sd	s6, 448(sp)                     # 8-byte Folded Spill
	sd	s7, 440(sp)                     # 8-byte Folded Spill
	sd	s8, 432(sp)                     # 8-byte Folded Spill
	sd	s9, 424(sp)                     # 8-byte Folded Spill
	sd	s10, 416(sp)                    # 8-byte Folded Spill
	sd	s11, 408(sp)                    # 8-byte Folded Spill
	li	t0, 0
	li	a5, 0
	li	t5, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DXnorm)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(Xnorm)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(DX)
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(DY)
	li	t3, 1024
	fmv.w.x	fa5, zero
	fsw	fa5, 44(sp)                     # 4-byte Folded Spill
	lui	s2, 16
	lui	s9, 496
	lui	s7, 286720
	li	s10, 63
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s3, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	t6, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	t4, a3, %pcrel_lo(.Lpcrel_hi3)
	addi	s5, a4, %pcrel_lo(.Lpcrel_hi4)
	addi	a3, a0, 256
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	addi	a3, a0, 512
	sd	a3, 0(sp)                       # 8-byte Folded Spill
	sd	t6, 16(sp)                      # 8-byte Folded Spill
	sd	s3, 24(sp)                      # 8-byte Folded Spill
	sd	a0, 32(sp)                      # 8-byte Folded Spill
	mv	a1, a0
	li	s6, 8
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_4 Depth 2
                                        #       Child Loop BB0_5 Depth 3
                                        #     Child Loop BB0_8 Depth 2
                                        #     Child Loop BB0_18 Depth 2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
	sd	s6, 400(sp)                     # 8-byte Folded Spill
	sd	a1, 384(sp)                     # 8-byte Folded Spill
	sd	s3, 336(sp)                     # 8-byte Folded Spill
	sd	t6, 344(sp)                     # 8-byte Folded Spill
	sd	t4, 352(sp)                     # 8-byte Folded Spill
	slli	a4, a5, 5
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	sd	a5, 368(sp)                     # 8-byte Folded Spill
	slli	a3, a5, 13
	slli	a7, t5, 2
	ld	s3, 32(sp)                      # 8-byte Folded Reload
	add	s4, s3, a4
	add	a1, s5, a3
	ld	a6, 24(sp)                      # 8-byte Folded Reload
	add	a2, a6, a3
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	add	a0, s1, a4
	ld	s8, 16(sp)                      # 8-byte Folded Reload
	sd	a3, 320(sp)                     # 8-byte Folded Spill
	add	a3, a3, s8
	ld	a5, 0(sp)                       # 8-byte Folded Reload
	add	a4, a4, a5
	add	s0, s1, a7
	#APP
	vlse32.v	v1, (a1), t3
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (a2), t3
	#NO_APP
	flw	fa5, 44(sp)                     # 4-byte Folded Reload
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vlse32.v	v1, (a2), t3
	#NO_APP
	#APP
	vlse32.v	v2, (a3), t3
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
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vlse32.v	v1, (a2), t3
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	sd	a4, 328(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(s0)
	slli	t1, t5, 10
	add	a2, a5, a7
	add	a0, s5, t1
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a2)
	add	a3, s3, a7
	add	a1, s8, t1
	addi	a0, a0, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	a3, 224(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(a3)
	add	a0, a6, t1
	addi	a1, a1, 4
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	s0, 392(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(s0)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, a7, 4
	add	a3, s1, a0
	sd	a2, 248(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a2)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a3)
	addi	a1, t1, 1024
	add	a4, a5, a0
	add	a2, s5, a1
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a4)
	add	a0, a0, s3
	add	s0, s8, a1
	addi	a2, a2, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(a0)
	add	a1, a1, a6
	addi	a0, s0, 4
	addi	a1, a1, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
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
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a3)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a1, t5, 2
	addi	a0, a7, 8
	add	a2, s1, a0
	sd	a4, 232(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a4)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a2)
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	slli	a4, a1, 10
	add	a3, a5, a0
	add	a1, s5, a4
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a3)
	add	a0, a0, s3
	add	s0, s8, a4
	addi	a1, a1, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(a0)
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	add	a1, a6, a4
	addi	a0, s0, 4
	addi	a1, a1, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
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
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a2)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a1, t5, 3
	addi	a0, a7, 12
	add	a2, s1, a0
	sd	a3, 208(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a3)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a2)
	sd	a1, 288(sp)                     # 8-byte Folded Spill
	slli	a4, a1, 10
	add	a3, a5, a0
	add	a1, s5, a4
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a3)
	add	a0, a0, s3
	add	s0, s8, a4
	addi	a1, a1, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	flw	fa5, 0(a0)
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	add	a1, a6, a4
	addi	a0, s0, 4
	addi	a1, a1, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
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
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a2, 192(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a2)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, a7, 16
	add	a2, s1, a0
	sd	a3, 184(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a3)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a2)
	addi	t2, t5, 4
	sd	t2, 280(sp)                     # 8-byte Folded Spill
	slli	t2, t2, 10
	add	a3, a5, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a3)
	add	a1, s5, t2
	add	a0, a0, s3
	addi	a1, a1, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	flw	fa5, 0(a0)
	add	a0, s8, t2
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	sd	t2, 80(sp)                      # 8-byte Folded Spill
	add	a0, a6, t2
	addi	a0, a0, 4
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a2)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a0, a7, 20
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a3)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	a2, s1, a0
	flw	fa5, 0(a2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	add	a3, a5, a0
	flw	fa5, 0(a3)
	addi	t4, t5, 5
	sd	t4, 272(sp)                     # 8-byte Folded Spill
	slli	t4, t4, 10
	add	a1, s5, t4
	addi	a1, a1, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a0, a0, s3
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	flw	fa5, 0(a0)
	add	a0, s8, t4
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a6, t4
	addi	a0, a0, 4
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a2)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	sd	a3, 120(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a3)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	addi	a0, a7, 24
	add	a2, s1, a0
	flw	fa5, 0(a2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	add	a3, a5, a0
	flw	fa5, 0(a3)
	addi	t6, t5, 6
	sd	t6, 264(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 10
	add	a1, s5, t6
	addi	a1, a1, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a0, a0, s3
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	flw	fa5, 0(a0)
	add	a0, s8, t6
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a6, t6
	addi	a0, a0, 4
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	sd	a2, 112(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a2)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	sd	a3, 104(sp)                     # 8-byte Folded Spill
	fsw	fa5, 0(a3)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	addi	a0, a7, 28
	add	t3, s1, a0
	ld	s0, 384(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(t3)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	add	a5, a5, a0
	flw	fa5, 0(a5)
	addi	s6, t5, 7
	sd	s6, 256(sp)                     # 8-byte Folded Spill
	slli	t2, s6, 10
	add	a1, s5, t2
	addi	a1, a1, 4
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a0, a0, s3
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	flw	fa5, 0(a0)
	add	a0, s8, t2
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a0, a6, t2
	addi	a0, a0, 4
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t3)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	sd	a5, 88(sp)                      # 8-byte Folded Spill
	fsw	fa5, 0(a5)
	sd	s4, 304(sp)                     # 8-byte Folded Spill
	addi	ra, s4, 32
	addi	s1, t5, 1
	mv	a1, s0
	mv	a2, t0
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 256(a1)
	add	a3, s5, a2
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(Xnorm)
.Lpcrel_hi6:
	auipc	a4, %pcrel_hi(DXnorm)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a1)
	addi	a5, a3, 64
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi5)
	addi	s8, a4, %pcrel_lo(.Lpcrel_hi6)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 0(a1)
	add	a5, s3, a2
	add	a4, s8, a2
	addi	a0, a5, 64
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 64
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 128
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 128
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 128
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 192
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 192
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 192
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 256
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 256
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 256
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 320
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 320
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 320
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 384
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 384
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 384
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 448
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 448
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 448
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 512
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 512
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 512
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 576
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 576
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 576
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 640
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 640
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 640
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 704
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 704
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 704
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 768
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 768
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 768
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 832
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 832
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a4, 832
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
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a3, 896
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a3, 960
	addi	a3, a5, 896
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a4, 896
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addi	a0, a5, 960
	addi	a3, a4, 960
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 512(a1)
	addi	a1, a1, 4
	addi	a2, a2, 1024
	bne	a1, ra, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	sd	s1, 96(sp)                      # 8-byte Folded Spill
	mv	a6, t0
	sd	t5, 360(sp)                     # 8-byte Folded Spill
	mv	a2, t5
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_5 Depth 3
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	slli	s11, a2, 2
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(.L_MergedGlobals)
	addi	s4, a0, %pcrel_lo(.Lpcrel_hi7)
	add	s11, s11, s4
	flw	fa5, 256(s11)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(s11)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a3, 30
	mv	t5, a6
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_4 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a1, s5, t5
	add	a5, s3, t5
	add	a0, a1, s2
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a4, s8, t5
	addiw	a0, s2, 64
	add	s1, a5, s2
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a4, s2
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
	vse32.v	v3, (s1)
	#NO_APP
	add	s1, a1, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(s11)
	add	s1, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addiw	s1, s2, 128
	add	a0, a0, a4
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
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, a1, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s2, 192
	add	s1, s1, a4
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
	vse32.v	v3, (s1)
	#NO_APP
	add	s1, a1, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(s11)
	add	s1, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addiw	s1, s2, 256
	add	a0, a0, a4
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
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, a1, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s2, 320
	add	s1, s1, a4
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
	vse32.v	v3, (s1)
	#NO_APP
	add	s1, a1, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(s11)
	add	s1, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addiw	s1, s2, 384
	add	a0, a0, a4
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
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, a1, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s2, 448
	add	s1, s1, a4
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
	vse32.v	v3, (s1)
	#NO_APP
	add	s1, a1, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(s11)
	add	s1, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addiw	s1, s2, 512
	add	a0, a0, a4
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
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, a1, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s2, 576
	add	s1, s1, a4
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
	vse32.v	v3, (s1)
	#NO_APP
	add	s1, a1, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(s11)
	add	s1, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addiw	s1, s2, 640
	add	a0, a0, a4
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
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, a1, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s2, 704
	add	s1, s1, a4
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
	vse32.v	v3, (s1)
	#NO_APP
	add	s1, a1, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(s11)
	add	s1, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addiw	s1, s2, 768
	add	a0, a0, a4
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
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, a1, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s2, 832
	add	s1, s1, a4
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
	vse32.v	v3, (s1)
	#NO_APP
	add	s1, a1, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(s11)
	add	s1, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addiw	s1, s2, 896
	add	a0, a0, a4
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
	vse32.v	v3, (a0)
	#NO_APP
	add	a0, a1, s1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(s11)
	add	a0, a5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addiw	a0, s2, 960
	add	s1, s1, a4
	add	a1, a1, a0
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
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	flw	fa5, 0(s11)
	add	a5, a5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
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
	add	a0, a0, a4
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a3, a3, -1
	add	t5, t5, s2
	bnez	a3, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=2
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(s11)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a2, a2, 1
	fsw	fa5, 512(s11)
	addi	a6, a6, 1024
	ld	a0, 400(sp)                     # 8-byte Folded Reload
	bne	a2, a0, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	mv	a1, s0
	sd	t0, 376(sp)                     # 8-byte Folded Spill
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 256(a1)
	add	a3, s5, t0
	addiw	a6, s9, 448
	add	a2, s3, t0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 512(a1)
	add	s0, s8, t0
	addiw	s1, s9, 64
	add	a0, a3, s9
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a0, s9, 128
	add	a5, a2, s9
	add	a4, s0, s9
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	add	a5, a3, s1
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
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a5, s9, 192
	add	a4, a2, s1
	add	s1, s1, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a0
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
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	s11, s9, 256
	add	a4, a2, a0
	add	a0, a0, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a5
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a0, s9, 320
	add	a4, a2, a5
	add	a5, a5, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, s11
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
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a5, s9, 384
	add	a4, a2, s11
	add	s11, s11, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a0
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
	vse32.v	v3, (s11)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	add	a4, a2, a0
	add	a0, a0, s0
	add	s1, a3, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a0, s9, 512
	addiw	s11, s9, 576
	add	a4, a2, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a6
	add	a5, a5, s0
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
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a5, s9, 640
	add	a4, a2, a6
	add	a6, a6, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a0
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
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a6, s9, 704
	add	a4, a2, a0
	add	a0, a0, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, s11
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a0, s9, 768
	add	a4, a2, s11
	add	s11, s11, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a4, a3, a5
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
	vse32.v	v3, (s11)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	s11, s9, 832
	add	s1, a2, a5
	add	a5, a5, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a3, a6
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
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(a1)
	addiw	a5, s9, 896
	add	s1, a2, a6
	add	a6, a6, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a3, a0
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
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	flw	fa5, 0(a1)
	add	s1, a2, a0
	add	a0, a0, s0
	add	a4, a3, s11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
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
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	flw	fa5, 0(a1)
	add	a0, a2, s11
	add	s11, s11, s0
	add	a3, a3, a5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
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
	vse32.v	v3, (s11)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	flw	fa5, 0(a1)
	add	a2, a2, a5
	add	a5, a5, s0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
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
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 256(a1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 512(a1)
	addi	a1, a1, 4
	addi	t0, t0, 1024
	bne	a1, ra, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a4, 392(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a4)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a5, 248(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	addi	a3, t1, 960
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	add	a1, s5, s9
	add	a0, a1, a3
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a0)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a0, s3, s9
	add	a2, a0, a3
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, s8, s9
	add	a3, a3, a2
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a4)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(a5)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a5, 240(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(s1)
	ld	s6, 96(sp)                      # 8-byte Folded Reload
	slli	a3, s6, 10
	addi	a3, a3, 960
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	add	a4, a1, a3
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a4)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a4, a0, a3
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a3, a3, a2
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a5, 216(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	s1, 208(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(s1)
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 960
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	add	a4, a1, a3
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	ld	a4, 168(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a4)
	add	a4, a0, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a3, a3, a2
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a5, 192(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(s1)
	ld	a3, 144(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 960
	add	a4, a1, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	ld	a4, 136(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a4)
	add	a4, a0, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a3, a3, a2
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a5, 160(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(s1)
	ld	a3, 80(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 960
	add	a4, a1, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	ld	a4, 72(sp)                      # 8-byte Folded Reload
	flw	fa5, 0(a4)
	add	a4, a0, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a3, a3, a2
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(s1)
	addi	a3, t4, 960
	add	a4, a1, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	flw	fa5, 0(a4)
	add	a4, a0, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a3, a3, a2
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	ld	a5, 112(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	flw	fa5, 0(s1)
	addi	a3, t6, 960
	add	a4, a1, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	ld	a4, 56(sp)                      # 8-byte Folded Reload
	flw	fa5, 0(a4)
	add	a4, a0, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a3, a3, a2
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
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(s1)
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(t3)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	ld	a4, 88(sp)                      # 8-byte Folded Reload
	flw	fa5, 0(a4)
	addi	a3, t2, 960
	add	a1, a1, a3
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	flw	fa5, 0(a1)
	add	a0, a0, a3
	add	a2, a2, a3
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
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
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t3)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	add	s11, s4, a7
	lw	a0, 768(s11)
	fsw	fa5, 0(a4)
	call	__extendsfdf2
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	s0, %pcrel_lo(.Lpcrel_hi8)(a1)
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_24
.LBB0_10:                               #   in Loop: Header=BB0_1 Depth=1
	slli	s6, s6, 2
	add	s6, s6, s4
	lw	a0, 768(s6)
	lui	a1, 260096
	fmv.w.x	fa4, a1
	fsw	fa4, 392(sp)                    # 4-byte Folded Spill
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s11)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_25
.LBB0_11:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s11, 296(sp)                    # 8-byte Folded Reload
	slli	s11, s11, 2
	add	s11, s11, s4
	lw	a0, 768(s11)
	flw	fa4, 392(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s6)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_26
.LBB0_12:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	slli	s6, s6, 2
	add	s6, s6, s4
	lw	a0, 768(s6)
	flw	fa4, 392(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s11)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_27
.LBB0_13:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s11, 280(sp)                    # 8-byte Folded Reload
	slli	s11, s11, 2
	add	s11, s11, s4
	lw	a0, 768(s11)
	flw	fa4, 392(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s6)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_28
.LBB0_14:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s6, 272(sp)                     # 8-byte Folded Reload
	slli	s6, s6, 2
	add	s6, s6, s4
	lw	a0, 768(s6)
	flw	fa4, 392(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s11)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_29
.LBB0_15:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	slli	s11, s11, 2
	add	s11, s11, s4
	lw	a0, 768(s11)
	flw	fa4, 392(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s6)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_30
.LBB0_16:                               #   in Loop: Header=BB0_1 Depth=1
	ld	s6, 256(sp)                     # 8-byte Folded Reload
	slli	s6, s6, 2
	add	s6, s6, s4
	lw	a0, 768(s6)
	flw	fa4, 392(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 1024(s11)
	call	__extendsfdf2
	mv	a1, s0
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_31
.LBB0_17:                               #   in Loop: Header=BB0_1 Depth=1
	flw	fa4, 392(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	ld	a0, 320(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 960
	addiw	a1, s9, 60
	fsw	fa5, 1024(s6)
	add	a2, s5, a0
	add	s8, s8, a0
	add	a0, a0, s3
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	add	a2, a2, a1
	add	s8, s8, a1
	li	t3, 1024
	#APP
	vlse32.v	v1, (a2), t3
	#NO_APP
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vsse32.v	v3, (s8), t3
	#NO_APP
	#APP
	vlse32.v	v1, (s8), t3
	#NO_APP
	add	a0, a0, a1
	#APP
	vlse32.v	v2, (a0), t3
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
	vlse32.v	v1, (s8), t3
	#NO_APP
	ld	a0, 328(sp)                     # 8-byte Folded Reload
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
	ld	t4, 352(sp)                     # 8-byte Folded Reload
	mv	a6, t4
	ld	t6, 344(sp)                     # 8-byte Folded Reload
	mv	a7, t6
	ld	s3, 336(sp)                     # 8-byte Folded Reload
	mv	t0, s3
	ld	t5, 360(sp)                     # 8-byte Folded Reload
	mv	t1, t5
	ld	s6, 400(sp)                     # 8-byte Folded Reload
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
	slli	a4, t1, 2
	add	a4, a4, s4
	li	t2, 31
	mv	s1, a6
	mv	s0, a7
	mv	a5, t0
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_20 Depth 4
	li	a3, 16
	mv	a0, s1
	mv	a1, s0
	mv	a2, a5
.LBB0_20:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	flw	fa5, 1024(a4)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	flw	fa5, 512(a4)
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	#APP
	vle32.v	v4, (a1)
	#NO_APP
	flw	fa5, 256(a4)
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	fmv.w.x	fa5, s7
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
	bnez	a3, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=3
	addi	t2, t2, 1
	add	a5, a5, s2
	add	s0, s0, s2
	add	s1, s1, s2
	bne	t2, s10, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_18 Depth=2
	addi	t1, t1, 1
	addi	t0, t0, 1024
	addi	a7, a7, 1024
	addi	a6, a6, 1024
	bne	t1, s6, .LBB0_18
# %bb.23:                               #   in Loop: Header=BB0_1 Depth=1
	ld	a5, 368(sp)                     # 8-byte Folded Reload
	addi	a5, a5, 1
	addi	t5, t5, 8
	addi	s6, s6, 8
	ld	t0, 376(sp)                     # 8-byte Folded Reload
	lui	a0, 2
	add	t0, t0, a0
	ld	a1, 384(sp)                     # 8-byte Folded Reload
	addi	a1, a1, 32
	add	s3, s3, a0
	add	t6, t6, a0
	add	t4, t4, a0
	li	a0, 8
	beq	a5, a0, .LBB0_32
	j	.LBB0_1
.LBB0_24:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_10
.LBB0_25:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_11
.LBB0_26:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_12
.LBB0_27:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_13
.LBB0_28:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_14
.LBB0_29:                               #   in Loop: Header=BB0_1 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	j	.LBB0_15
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
.LBB0_32:
	ld	ra, 504(sp)                     # 8-byte Folded Reload
	ld	s0, 496(sp)                     # 8-byte Folded Reload
	ld	s1, 488(sp)                     # 8-byte Folded Reload
	ld	s2, 480(sp)                     # 8-byte Folded Reload
	ld	s3, 472(sp)                     # 8-byte Folded Reload
	ld	s4, 464(sp)                     # 8-byte Folded Reload
	ld	s5, 456(sp)                     # 8-byte Folded Reload
	ld	s6, 448(sp)                     # 8-byte Folded Reload
	ld	s7, 440(sp)                     # 8-byte Folded Reload
	ld	s8, 432(sp)                     # 8-byte Folded Reload
	ld	s9, 424(sp)                     # 8-byte Folded Reload
	ld	s10, 416(sp)                    # 8-byte Folded Reload
	ld	s11, 408(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 512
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
