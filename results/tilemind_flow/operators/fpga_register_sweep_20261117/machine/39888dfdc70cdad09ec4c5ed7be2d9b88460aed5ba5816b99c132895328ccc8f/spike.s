	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x42b0c0a5                      # float 88.3762589
.LCPI0_1:
	.word	0xc2b0c0a5                      # float -88.3762589
.LCPI0_2:
	.word	0x3fb8aa3b                      # float 1.44269502
.LCPI0_3:
	.word	0xb95e8083                      # float -2.12194442E-4
.LCPI0_4:
	.word	0x39506967                      # float 1.98756912E-4
.LCPI0_5:
	.word	0x3ab743ce                      # float 0.00139819994
.LCPI0_6:
	.word	0x3c088908                      # float 0.00833345205
.LCPI0_7:
	.word	0x3d2aa9c1                      # float 0.0416657962
.LCPI0_8:
	.word	0x3e2aaaaa                      # float 0.166666657
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -160
	sd	ra, 152(sp)                     # 8-byte Folded Spill
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	sd	s2, 128(sp)                     # 8-byte Folded Spill
	sd	s3, 120(sp)                     # 8-byte Folded Spill
	sd	s4, 112(sp)                     # 8-byte Folded Spill
	sd	s5, 104(sp)                     # 8-byte Folded Spill
	sd	s6, 96(sp)                      # 8-byte Folded Spill
	sd	s7, 88(sp)                      # 8-byte Folded Spill
	sd	s8, 80(sp)                      # 8-byte Folded Spill
	sd	s9, 72(sp)                      # 8-byte Folded Spill
	sd	s10, 64(sp)                     # 8-byte Folded Spill
	sd	s11, 56(sp)                     # 8-byte Folded Spill
	li	a0, 0
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(total)
	li	s1, 32
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	lui	s0, 260096
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a3)
	lui	a3, 258840
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(a4)
.Lpcrel_hi5:
	auipc	a4, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a5)
.Lpcrel_hi6:
	auipc	a5, %pcrel_hi(.LCPI0_4)
	fmv.w.x	ft3, s0
.Lpcrel_hi7:
	auipc	s0, %pcrel_hi(.LCPI0_5)
	fmv.w.x	ft4, a3
.Lpcrel_hi8:
	auipc	a3, %pcrel_hi(.LCPI0_6)
	flw	fa2, %pcrel_lo(.Lpcrel_hi5)(a4)
.Lpcrel_hi9:
	auipc	a4, %pcrel_hi(.LCPI0_7)
	flw	fa1, %pcrel_lo(.Lpcrel_hi6)(a5)
.Lpcrel_hi10:
	auipc	a5, %pcrel_hi(.LCPI0_8)
	flw	fa0, %pcrel_lo(.Lpcrel_hi7)(s0)
	lui	s0, 258048
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi1)
	sd	a2, 0(sp)                       # 8-byte Folded Spill
	flw	ft0, %pcrel_lo(.Lpcrel_hi8)(a3)
	flw	ft1, %pcrel_lo(.Lpcrel_hi9)(a4)
	flw	ft2, %pcrel_lo(.Lpcrel_hi10)(a5)
	fmv.w.x	ft5, s0
	li	a3, 127
	li	s9, 100
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	mv	a4, a0
	slli	s7, a0, 2
	addi	a5, a0, 1
	addi	s0, a0, 2
	addi	t1, a0, 3
	addi	a6, a0, 4
	addi	a7, a0, 5
	addi	t0, a0, 6
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	add	s7, s7, a0
	slli	s8, a5, 2
	slli	s3, s0, 2
	slli	t6, t1, 2
	slli	t5, a6, 2
	slli	t4, a7, 2
	slli	t3, t0, 2
	add	s8, s8, a0
	add	s3, s3, a0
	add	t6, t6, a0
	add	t5, t5, a0
	add	t4, t4, a0
	add	t3, t3, a0
	sw	zero, 0(s7)
	sw	zero, 0(s8)
	sw	zero, 0(s3)
	sw	zero, 0(t6)
	sw	zero, 0(t5)
	sw	zero, 0(t4)
	sw	zero, 0(t3)
	#APP
	vsetvli	zero, s1, e32, m1, ta, ma
	#NO_APP
	flw	ft6, 0(s7)
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	flw	ft6, 0(s8)
	#APP
	vfmv.s.f	v30, ft6
	#NO_APP
	flw	ft6, 0(s3)
	#APP
	vfmv.s.f	v29, ft6
	#NO_APP
	flw	ft6, 0(t6)
	#APP
	vfmv.s.f	v28, ft6
	#NO_APP
	flw	ft6, 0(t5)
	#APP
	vfmv.s.f	v27, ft6
	#NO_APP
	flw	ft6, 0(t4)
	#APP
	vfmv.s.f	v26, ft6
	#NO_APP
	flw	ft6, 0(t3)
	#APP
	vfmv.s.f	v25, ft6
	#NO_APP
	li	s1, 28
	sd	a1, 48(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a2, a1, 400
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 800
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v30, v2, v30
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 1200
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v29, v2, v29
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 1600
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v28, v2, v28
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 2000
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v27, v2, v27
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 2047
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v26, v2, v26
	#NO_APP
	addi	a2, a2, 353
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v25, v2, v25
	#NO_APP
	addi	s1, s1, 32
	addi	a1, a1, 128
	bltu	s1, s9, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	li	a0, 400
	mul	s5, a4, a0
	sd	s5, 8(sp)                       # 8-byte Folded Spill
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(I)
	mul	s10, a5, a0
	mul	s11, s0, a0
	mul	ra, t1, a0
	mul	a6, a6, a0
	mul	a7, a7, a0
	mul	t2, t0, a0
	addi	s6, a1, %pcrel_lo(.Lpcrel_hi11)
	add	s5, s5, s6
	add	s4, s6, s10
	add	s2, s6, s11
	add	t1, s6, ra
	add	a5, s6, a6
	add	s1, s6, a7
	addi	a2, s5, 384
	addi	a1, s4, 384
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	addi	a4, s2, 384
	sd	a4, 16(sp)                      # 8-byte Folded Spill
	addi	s0, t1, 384
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	addi	a0, a5, 384
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v30, v2, v30
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v29, v2, v29
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v28, v2, v28
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v27, v2, v27
	#NO_APP
	addi	a4, s1, 384
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v26, v2, v26
	#NO_APP
	add	t0, s6, t2
	addi	s0, t0, 384
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v25, v2, v25
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(s7)
	#APP
	vfmv.f.s	ft6, v30
	#NO_APP
	fsw	ft6, 0(s8)
	#APP
	vfmv.f.s	ft6, v29
	#NO_APP
	fsw	ft6, 0(s3)
	#APP
	vfmv.f.s	ft6, v28
	#NO_APP
	fsw	ft6, 0(t6)
	#APP
	vfmv.f.s	ft6, v27
	#NO_APP
	fsw	ft6, 0(t5)
	#APP
	vfmv.f.s	ft6, v26
	#NO_APP
	fsw	ft6, 0(t4)
	#APP
	vfmv.f.s	ft6, v25
	#NO_APP
	fsw	ft6, 0(t3)
	li	s0, 32
	#APP
	vsetvli	zero, s0, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(s7)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmin.vf	v5, v2, fa5
	vfmax.vf	v5, v5, fa4
	vfmul.vf	v6, v5, fa3
	vfadd.vf	v6, v6, ft5
	vfcvt.rtz.x.f.v	v10, v6
	vfcvt.f.x.v	v7, v10
	vmflt.vv	v0, v6, v7
	vfsub.vf	v8, v7, ft3
	vmerge.vvm	v6, v7, v8, v0
	vfmul.vf	v7, v6, ft4
	vfsub.vv	v5, v5, v7
	vfmul.vf	v7, v6, fa2
	vfsub.vv	v5, v5, v7
	vfmul.vv	v8, v5, v5
	vfmv.v.f	v9, fa1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, fa0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft2
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft5
	vfmul.vv	v9, v9, v8
	vfadd.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft3
	vfcvt.rtz.x.f.v	v10, v6
	vadd.vx	v10, v10, a3
	vsll.vi	v10, v10, 23
	vfmul.vv	v4, v9, v10
	#NO_APP
	flw	ft6, 0(s8)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v2
	#NO_APP
	#APP
	vle32.v	v4, (s2)
	#NO_APP
	#APP
	vfmin.vf	v7, v4, fa5
	vfmax.vf	v7, v7, fa4
	vfmul.vf	v8, v7, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v12, v8
	vfcvt.f.x.v	v9, v12
	vmflt.vv	v0, v8, v9
	vfsub.vf	v10, v9, ft3
	vmerge.vvm	v8, v9, v10, v0
	vfmul.vf	v9, v8, ft4
	vfsub.vv	v7, v7, v9
	vfmul.vf	v9, v8, fa2
	vfsub.vv	v7, v7, v9
	vfmul.vv	v10, v7, v7
	vfmv.v.f	v11, fa1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, fa0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft2
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft5
	vfmul.vv	v11, v11, v10
	vfadd.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft3
	vfcvt.rtz.x.f.v	v12, v8
	vadd.vx	v12, v12, a3
	vsll.vi	v12, v12, 23
	vfmul.vv	v6, v11, v12
	#NO_APP
	flw	ft6, 0(s3)
	#APP
	vfmv.v.f	v4, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v6, v4
	#NO_APP
	#APP
	vle32.v	v6, (t1)
	#NO_APP
	#APP
	vfmin.vf	v9, v6, fa5
	vfmax.vf	v9, v9, fa4
	vfmul.vf	v10, v9, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v14, v10
	vfcvt.f.x.v	v11, v14
	vmflt.vv	v0, v10, v11
	vfsub.vf	v12, v11, ft3
	vmerge.vvm	v10, v11, v12, v0
	vfmul.vf	v11, v10, ft4
	vfsub.vv	v9, v9, v11
	vfmul.vf	v11, v10, fa2
	vfsub.vv	v9, v9, v11
	vfmul.vv	v12, v9, v9
	vfmv.v.f	v13, fa1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, fa0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft2
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft5
	vfmul.vv	v13, v13, v12
	vfadd.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft3
	vfcvt.rtz.x.f.v	v14, v10
	vadd.vx	v14, v14, a3
	vsll.vi	v14, v14, 23
	vfmul.vv	v8, v13, v14
	#NO_APP
	flw	ft6, 0(t6)
	#APP
	vfmv.v.f	v6, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v8, v6
	#NO_APP
	#APP
	vle32.v	v8, (a5)
	#NO_APP
	#APP
	vfmin.vf	v11, v8, fa5
	vfmax.vf	v11, v11, fa4
	vfmul.vf	v12, v11, fa3
	vfadd.vf	v12, v12, ft5
	vfcvt.rtz.x.f.v	v16, v12
	vfcvt.f.x.v	v13, v16
	vmflt.vv	v0, v12, v13
	vfsub.vf	v14, v13, ft3
	vmerge.vvm	v12, v13, v14, v0
	vfmul.vf	v13, v12, ft4
	vfsub.vv	v11, v11, v13
	vfmul.vf	v13, v12, fa2
	vfsub.vv	v11, v11, v13
	vfmul.vv	v14, v11, v11
	vfmv.v.f	v15, fa1
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, fa0
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft0
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft1
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft2
	vfmul.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft5
	vfmul.vv	v15, v15, v14
	vfadd.vv	v15, v15, v11
	vfadd.vf	v15, v15, ft3
	vfcvt.rtz.x.f.v	v16, v12
	vadd.vx	v16, v16, a3
	vsll.vi	v16, v16, 23
	vfmul.vv	v10, v15, v16
	#NO_APP
	flw	ft6, 0(t5)
	#APP
	vfmv.v.f	v8, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v10, v8
	#NO_APP
	#APP
	vle32.v	v10, (s1)
	#NO_APP
	#APP
	vfmin.vf	v13, v10, fa5
	vfmax.vf	v13, v13, fa4
	vfmul.vf	v14, v13, fa3
	vfadd.vf	v14, v14, ft5
	vfcvt.rtz.x.f.v	v18, v14
	vfcvt.f.x.v	v15, v18
	vmflt.vv	v0, v14, v15
	vfsub.vf	v16, v15, ft3
	vmerge.vvm	v14, v15, v16, v0
	vfmul.vf	v15, v14, ft4
	vfsub.vv	v13, v13, v15
	vfmul.vf	v15, v14, fa2
	vfsub.vv	v13, v13, v15
	vfmul.vv	v16, v13, v13
	vfmv.v.f	v17, fa1
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, fa0
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft0
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft1
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft2
	vfmul.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft5
	vfmul.vv	v17, v17, v16
	vfadd.vv	v17, v17, v13
	vfadd.vf	v17, v17, ft3
	vfcvt.rtz.x.f.v	v18, v14
	vadd.vx	v18, v18, a3
	vsll.vi	v18, v18, 23
	vfmul.vv	v12, v17, v18
	#NO_APP
	flw	ft6, 0(t4)
	#APP
	vfmv.v.f	v10, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v12, v10
	#NO_APP
	#APP
	vle32.v	v12, (t0)
	#NO_APP
	#APP
	vfmin.vf	v15, v12, fa5
	vfmax.vf	v15, v15, fa4
	vfmul.vf	v16, v15, fa3
	vfadd.vf	v16, v16, ft5
	vfcvt.rtz.x.f.v	v20, v16
	vfcvt.f.x.v	v17, v20
	vmflt.vv	v0, v16, v17
	vfsub.vf	v18, v17, ft3
	vmerge.vvm	v16, v17, v18, v0
	vfmul.vf	v17, v16, ft4
	vfsub.vv	v15, v15, v17
	vfmul.vf	v17, v16, fa2
	vfsub.vv	v15, v15, v17
	vfmul.vv	v18, v15, v15
	vfmv.v.f	v19, fa1
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, fa0
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft0
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft1
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft2
	vfmul.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft5
	vfmul.vv	v19, v19, v18
	vfadd.vv	v19, v19, v15
	vfadd.vf	v19, v19, ft3
	vfcvt.rtz.x.f.v	v20, v16
	vadd.vx	v20, v20, a3
	vsll.vi	v20, v20, 23
	vfmul.vv	v14, v19, v20
	#NO_APP
	flw	ft6, 0(t3)
	#APP
	vfmv.v.f	v12, ft6
	#NO_APP
	#APP
	vfdiv.vv	v15, v14, v12
	#NO_APP
	addi	s0, s5, 128
	#APP
	vle32.v	v14, (s0)
	#NO_APP
	#APP
	vfmin.vf	v17, v14, fa5
	vfmax.vf	v17, v17, fa4
	vfmul.vf	v18, v17, fa3
	vfadd.vf	v18, v18, ft5
	vfcvt.rtz.x.f.v	v22, v18
	vfcvt.f.x.v	v19, v22
	vmflt.vv	v0, v18, v19
	vfsub.vf	v20, v19, ft3
	vmerge.vvm	v18, v19, v20, v0
	vfmul.vf	v19, v18, ft4
	vfsub.vv	v17, v17, v19
	vfmul.vf	v19, v18, fa2
	vfsub.vv	v17, v17, v19
	vfmul.vv	v20, v17, v17
	vfmv.v.f	v21, fa1
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, fa0
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft0
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft1
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft2
	vfmul.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft5
	vfmul.vv	v21, v21, v20
	vfadd.vv	v21, v21, v17
	vfadd.vf	v21, v21, ft3
	vfcvt.rtz.x.f.v	v22, v18
	vadd.vx	v22, v22, a3
	vsll.vi	v22, v22, 23
	vfmul.vv	v16, v21, v22
	#NO_APP
	#APP
	vfdiv.vv	v14, v16, v1
	#NO_APP
	addi	s0, s4, 128
	#APP
	vle32.v	v16, (s0)
	#NO_APP
	#APP
	vfmin.vf	v18, v16, fa5
	vfmax.vf	v18, v18, fa4
	vfmul.vf	v19, v18, fa3
	vfadd.vf	v19, v19, ft5
	vfcvt.rtz.x.f.v	v23, v19
	vfcvt.f.x.v	v20, v23
	vmflt.vv	v0, v19, v20
	vfsub.vf	v21, v20, ft3
	vmerge.vvm	v19, v20, v21, v0
	vfmul.vf	v20, v19, ft4
	vfsub.vv	v18, v18, v20
	vfmul.vf	v20, v19, fa2
	vfsub.vv	v18, v18, v20
	vfmul.vv	v21, v18, v18
	vfmv.v.f	v22, fa1
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, fa0
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft0
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft1
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft2
	vfmul.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft5
	vfmul.vv	v22, v22, v21
	vfadd.vv	v22, v22, v18
	vfadd.vf	v22, v22, ft3
	vfcvt.rtz.x.f.v	v23, v19
	vadd.vx	v23, v23, a3
	vsll.vi	v23, v23, 23
	vfmul.vv	v17, v22, v23
	#NO_APP
	#APP
	vfdiv.vv	v16, v17, v2
	#NO_APP
	addi	s0, s2, 128
	#APP
	vle32.v	v17, (s0)
	#NO_APP
	#APP
	vfmin.vf	v19, v17, fa5
	vfmax.vf	v19, v19, fa4
	vfmul.vf	v20, v19, fa3
	vfadd.vf	v20, v20, ft5
	vfcvt.rtz.x.f.v	v24, v20
	vfcvt.f.x.v	v21, v24
	vmflt.vv	v0, v20, v21
	vfsub.vf	v22, v21, ft3
	vmerge.vvm	v20, v21, v22, v0
	vfmul.vf	v21, v20, ft4
	vfsub.vv	v19, v19, v21
	vfmul.vf	v21, v20, fa2
	vfsub.vv	v19, v19, v21
	vfmul.vv	v22, v19, v19
	vfmv.v.f	v23, fa1
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, fa0
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft0
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft1
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft2
	vfmul.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft5
	vfmul.vv	v23, v23, v22
	vfadd.vv	v23, v23, v19
	vfadd.vf	v23, v23, ft3
	vfcvt.rtz.x.f.v	v24, v20
	vadd.vx	v24, v24, a3
	vsll.vi	v24, v24, 23
	vfmul.vv	v18, v23, v24
	#NO_APP
	#APP
	vfdiv.vv	v17, v18, v4
	#NO_APP
	addi	s0, t1, 128
	#APP
	vle32.v	v18, (s0)
	#NO_APP
	#APP
	vfmin.vf	v20, v18, fa5
	vfmax.vf	v20, v20, fa4
	vfmul.vf	v21, v20, fa3
	vfadd.vf	v21, v21, ft5
	vfcvt.rtz.x.f.v	v25, v21
	vfcvt.f.x.v	v22, v25
	vmflt.vv	v0, v21, v22
	vfsub.vf	v23, v22, ft3
	vmerge.vvm	v21, v22, v23, v0
	vfmul.vf	v22, v21, ft4
	vfsub.vv	v20, v20, v22
	vfmul.vf	v22, v21, fa2
	vfsub.vv	v20, v20, v22
	vfmul.vv	v23, v20, v20
	vfmv.v.f	v24, fa1
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, fa0
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft0
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft1
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft2
	vfmul.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft5
	vfmul.vv	v24, v24, v23
	vfadd.vv	v24, v24, v20
	vfadd.vf	v24, v24, ft3
	vfcvt.rtz.x.f.v	v25, v21
	vadd.vx	v25, v25, a3
	vsll.vi	v25, v25, 23
	vfmul.vv	v19, v24, v25
	#NO_APP
	#APP
	vfdiv.vv	v18, v19, v6
	#NO_APP
	addi	s0, a5, 128
	#APP
	vle32.v	v19, (s0)
	#NO_APP
	#APP
	vfmin.vf	v21, v19, fa5
	vfmax.vf	v21, v21, fa4
	vfmul.vf	v22, v21, fa3
	vfadd.vf	v22, v22, ft5
	vfcvt.rtz.x.f.v	v26, v22
	vfcvt.f.x.v	v23, v26
	vmflt.vv	v0, v22, v23
	vfsub.vf	v24, v23, ft3
	vmerge.vvm	v22, v23, v24, v0
	vfmul.vf	v23, v22, ft4
	vfsub.vv	v21, v21, v23
	vfmul.vf	v23, v22, fa2
	vfsub.vv	v21, v21, v23
	vfmul.vv	v24, v21, v21
	vfmv.v.f	v25, fa1
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, fa0
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft0
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft1
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft2
	vfmul.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft5
	vfmul.vv	v25, v25, v24
	vfadd.vv	v25, v25, v21
	vfadd.vf	v25, v25, ft3
	vfcvt.rtz.x.f.v	v26, v22
	vadd.vx	v26, v26, a3
	vsll.vi	v26, v26, 23
	vfmul.vv	v20, v25, v26
	#NO_APP
	#APP
	vfdiv.vv	v19, v20, v8
	#NO_APP
	addi	s0, s1, 128
	#APP
	vle32.v	v20, (s0)
	#NO_APP
	#APP
	vfmin.vf	v22, v20, fa5
	vfmax.vf	v22, v22, fa4
	vfmul.vf	v23, v22, fa3
	vfadd.vf	v23, v23, ft5
	vfcvt.rtz.x.f.v	v27, v23
	vfcvt.f.x.v	v24, v27
	vmflt.vv	v0, v23, v24
	vfsub.vf	v25, v24, ft3
	vmerge.vvm	v23, v24, v25, v0
	vfmul.vf	v24, v23, ft4
	vfsub.vv	v22, v22, v24
	vfmul.vf	v24, v23, fa2
	vfsub.vv	v22, v22, v24
	vfmul.vv	v25, v22, v22
	vfmv.v.f	v26, fa1
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, fa0
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft0
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft1
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft2
	vfmul.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft5
	vfmul.vv	v26, v26, v25
	vfadd.vv	v26, v26, v22
	vfadd.vf	v26, v26, ft3
	vfcvt.rtz.x.f.v	v27, v23
	vadd.vx	v27, v27, a3
	vsll.vi	v27, v27, 23
	vfmul.vv	v21, v26, v27
	#NO_APP
	#APP
	vfdiv.vv	v20, v21, v10
	#NO_APP
	addi	s0, t0, 128
	#APP
	vle32.v	v21, (s0)
	#NO_APP
	addi	s0, s5, 256
	#APP
	vfmin.vf	v23, v21, fa5
	vfmax.vf	v23, v23, fa4
	vfmul.vf	v24, v23, fa3
	vfadd.vf	v24, v24, ft5
	vfcvt.rtz.x.f.v	v28, v24
	vfcvt.f.x.v	v25, v28
	vmflt.vv	v0, v24, v25
	vfsub.vf	v26, v25, ft3
	vmerge.vvm	v24, v25, v26, v0
	vfmul.vf	v25, v24, ft4
	vfsub.vv	v23, v23, v25
	vfmul.vf	v25, v24, fa2
	vfsub.vv	v23, v23, v25
	vfmul.vv	v26, v23, v23
	vfmv.v.f	v27, fa1
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, fa0
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft0
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft1
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft2
	vfmul.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft5
	vfmul.vv	v27, v27, v26
	vfadd.vv	v27, v27, v23
	vfadd.vf	v27, v27, ft3
	vfcvt.rtz.x.f.v	v28, v24
	vadd.vx	v28, v28, a3
	vsll.vi	v28, v28, 23
	vfmul.vv	v22, v27, v28
	#NO_APP
	#APP
	vfdiv.vv	v21, v22, v12
	#NO_APP
	#APP
	vle32.v	v22, (s0)
	#NO_APP
	addi	s0, s4, 256
	#APP
	vfmin.vf	v24, v22, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, a3
	vsll.vi	v29, v29, 23
	vfmul.vv	v23, v28, v29
	#NO_APP
	#APP
	vfdiv.vv	v22, v23, v1
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, s2, 256
	#APP
	vfmin.vf	v24, v1, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, a3
	vsll.vi	v29, v29, 23
	vfmul.vv	v23, v28, v29
	#NO_APP
	#APP
	vfdiv.vv	v1, v23, v2
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, t1, 256
	#APP
	vfmin.vf	v24, v2, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, a3
	vsll.vi	v29, v29, 23
	vfmul.vv	v23, v28, v29
	#NO_APP
	#APP
	vfdiv.vv	v2, v23, v4
	#NO_APP
	#APP
	vle32.v	v4, (s0)
	#NO_APP
	addi	a5, a5, 256
	#APP
	vfmin.vf	v24, v4, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, a3
	vsll.vi	v29, v29, 23
	vfmul.vv	v23, v28, v29
	#NO_APP
	#APP
	vfdiv.vv	v4, v23, v6
	#NO_APP
	#APP
	vle32.v	v6, (a5)
	#NO_APP
	addi	a5, s1, 256
	#APP
	vfmin.vf	v24, v6, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, a3
	vsll.vi	v29, v29, 23
	vfmul.vv	v23, v28, v29
	#NO_APP
	#APP
	vfdiv.vv	v6, v23, v8
	#NO_APP
	#APP
	vle32.v	v8, (a5)
	#NO_APP
.Lpcrel_hi12:
	auipc	a5, %pcrel_hi(Y)
	addi	s4, a5, %pcrel_lo(.Lpcrel_hi12)
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	add	a5, a5, s4
	add	s10, s10, s4
	add	s11, s11, s4
	add	ra, ra, s4
	add	a6, a6, s4
	add	a7, a7, s4
	add	t2, t2, s4
	addi	s0, t0, 256
	#APP
	vfmin.vf	v24, v8, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, a3
	vsll.vi	v29, v29, 23
	vfmul.vv	v23, v28, v29
	#NO_APP
	#APP
	vfdiv.vv	v8, v23, v10
	#NO_APP
	#APP
	vle32.v	v10, (s0)
	#NO_APP
	addi	s0, a5, 128
	#APP
	vfmin.vf	v24, v10, fa5
	vfmax.vf	v24, v24, fa4
	vfmul.vf	v25, v24, fa3
	vfadd.vf	v25, v25, ft5
	vfcvt.rtz.x.f.v	v29, v25
	vfcvt.f.x.v	v26, v29
	vmflt.vv	v0, v25, v26
	vfsub.vf	v27, v26, ft3
	vmerge.vvm	v25, v26, v27, v0
	vfmul.vf	v26, v25, ft4
	vfsub.vv	v24, v24, v26
	vfmul.vf	v26, v25, fa2
	vfsub.vv	v24, v24, v26
	vfmul.vv	v27, v24, v24
	vfmv.v.f	v28, fa1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, fa0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft0
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft1
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft2
	vfmul.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft5
	vfmul.vv	v28, v28, v27
	vfadd.vv	v28, v28, v24
	vfadd.vf	v28, v28, ft3
	vfcvt.rtz.x.f.v	v29, v25
	vadd.vx	v29, v29, a3
	vsll.vi	v29, v29, 23
	vfmul.vv	v23, v28, v29
	#NO_APP
	#APP
	vfdiv.vv	v10, v23, v12
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vse32.v	v5, (s10)
	#NO_APP
	#APP
	vse32.v	v7, (s11)
	#NO_APP
	#APP
	vse32.v	v9, (ra)
	#NO_APP
	#APP
	vse32.v	v11, (a6)
	#NO_APP
	#APP
	vse32.v	v13, (a7)
	#NO_APP
	#APP
	vse32.v	v15, (t2)
	#NO_APP
	#APP
	vse32.v	v14, (s0)
	#NO_APP
	addi	s0, s10, 128
	#APP
	vse32.v	v16, (s0)
	#NO_APP
	addi	s0, s11, 128
	#APP
	vse32.v	v17, (s0)
	#NO_APP
	addi	s0, ra, 128
	#APP
	vse32.v	v18, (s0)
	#NO_APP
	addi	s0, a6, 128
	#APP
	vse32.v	v19, (s0)
	#NO_APP
	addi	s0, a7, 128
	#APP
	vse32.v	v20, (s0)
	#NO_APP
	addi	s0, t2, 128
	#APP
	vse32.v	v21, (s0)
	#NO_APP
	addi	s0, a5, 256
	#APP
	vse32.v	v22, (s0)
	#NO_APP
	addi	s0, s10, 256
	#APP
	vse32.v	v1, (s0)
	#NO_APP
	addi	s0, s11, 256
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	addi	s0, ra, 256
	#APP
	vse32.v	v4, (s0)
	#NO_APP
	addi	s0, a6, 256
	#APP
	vse32.v	v6, (s0)
	#NO_APP
	addi	s0, a7, 256
	#APP
	vse32.v	v8, (s0)
	#NO_APP
	addi	s0, t2, 256
	#APP
	vse32.v	v10, (s0)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(s7)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v4, v1, fa5
	vfmax.vf	v4, v4, fa4
	vfmul.vf	v5, v4, fa3
	vfadd.vf	v5, v5, ft5
	vfcvt.rtz.x.f.v	v9, v5
	vfcvt.f.x.v	v6, v9
	vmflt.vv	v0, v5, v6
	vfsub.vf	v7, v6, ft3
	vmerge.vvm	v5, v6, v7, v0
	vfmul.vf	v6, v5, ft4
	vfsub.vv	v4, v4, v6
	vfmul.vf	v6, v5, fa2
	vfsub.vv	v4, v4, v6
	vfmul.vv	v7, v4, v4
	vfmv.v.f	v8, fa1
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, fa0
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft0
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft1
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft2
	vfmul.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft5
	vfmul.vv	v8, v8, v7
	vfadd.vv	v8, v8, v4
	vfadd.vf	v8, v8, ft3
	vfcvt.rtz.x.f.v	v9, v5
	vadd.vx	v9, v9, a3
	vsll.vi	v9, v9, 23
	vfmul.vv	v2, v8, v9
	#NO_APP
	flw	ft6, 0(s8)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v4, v2, v1
	#NO_APP
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v5, v1, fa5
	vfmax.vf	v5, v5, fa4
	vfmul.vf	v6, v5, fa3
	vfadd.vf	v6, v6, ft5
	vfcvt.rtz.x.f.v	v10, v6
	vfcvt.f.x.v	v7, v10
	vmflt.vv	v0, v6, v7
	vfsub.vf	v8, v7, ft3
	vmerge.vvm	v6, v7, v8, v0
	vfmul.vf	v7, v6, ft4
	vfsub.vv	v5, v5, v7
	vfmul.vf	v7, v6, fa2
	vfsub.vv	v5, v5, v7
	vfmul.vv	v8, v5, v5
	vfmv.v.f	v9, fa1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, fa0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft2
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft5
	vfmul.vv	v9, v9, v8
	vfadd.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft3
	vfcvt.rtz.x.f.v	v10, v6
	vadd.vx	v10, v10, a3
	vsll.vi	v10, v10, 23
	vfmul.vv	v2, v9, v10
	#NO_APP
	flw	ft6, 0(s3)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v2, v1
	#NO_APP
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmin.vf	v6, v1, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v7, v6, fa3
	vfadd.vf	v7, v7, ft5
	vfcvt.rtz.x.f.v	v11, v7
	vfcvt.f.x.v	v8, v11
	vmflt.vv	v0, v7, v8
	vfsub.vf	v9, v8, ft3
	vmerge.vvm	v7, v8, v9, v0
	vfmul.vf	v8, v7, ft4
	vfsub.vv	v6, v6, v8
	vfmul.vf	v8, v7, fa2
	vfsub.vv	v6, v6, v8
	vfmul.vv	v9, v6, v6
	vfmv.v.f	v10, fa1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, fa0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft2
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft5
	vfmul.vv	v10, v10, v9
	vfadd.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft3
	vfcvt.rtz.x.f.v	v11, v7
	vadd.vx	v11, v11, a3
	vsll.vi	v11, v11, 23
	vfmul.vv	v2, v10, v11
	#NO_APP
	flw	ft6, 0(t6)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v7, v1, fa5
	vfmax.vf	v7, v7, fa4
	vfmul.vf	v8, v7, fa3
	vfadd.vf	v8, v8, ft5
	vfcvt.rtz.x.f.v	v12, v8
	vfcvt.f.x.v	v9, v12
	vmflt.vv	v0, v8, v9
	vfsub.vf	v10, v9, ft3
	vmerge.vvm	v8, v9, v10, v0
	vfmul.vf	v9, v8, ft4
	vfsub.vv	v7, v7, v9
	vfmul.vf	v9, v8, fa2
	vfsub.vv	v7, v7, v9
	vfmul.vv	v10, v7, v7
	vfmv.v.f	v11, fa1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, fa0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft0
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft1
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft2
	vfmul.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft5
	vfmul.vv	v11, v11, v10
	vfadd.vv	v11, v11, v7
	vfadd.vf	v11, v11, ft3
	vfcvt.rtz.x.f.v	v12, v8
	vadd.vx	v12, v12, a3
	vsll.vi	v12, v12, 23
	vfmul.vv	v2, v11, v12
	#NO_APP
	flw	ft6, 0(t5)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v2, v1
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmin.vf	v8, v1, fa5
	vfmax.vf	v8, v8, fa4
	vfmul.vf	v9, v8, fa3
	vfadd.vf	v9, v9, ft5
	vfcvt.rtz.x.f.v	v13, v9
	vfcvt.f.x.v	v10, v13
	vmflt.vv	v0, v9, v10
	vfsub.vf	v11, v10, ft3
	vmerge.vvm	v9, v10, v11, v0
	vfmul.vf	v10, v9, ft4
	vfsub.vv	v8, v8, v10
	vfmul.vf	v10, v9, fa2
	vfsub.vv	v8, v8, v10
	vfmul.vv	v11, v8, v8
	vfmv.v.f	v12, fa1
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, fa0
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft0
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft1
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft2
	vfmul.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft5
	vfmul.vv	v12, v12, v11
	vfadd.vv	v12, v12, v8
	vfadd.vf	v12, v12, ft3
	vfcvt.rtz.x.f.v	v13, v9
	vadd.vx	v13, v13, a3
	vsll.vi	v13, v13, 23
	vfmul.vv	v2, v12, v13
	#NO_APP
	flw	ft6, 0(t4)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v2, v1
	#NO_APP
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v9, v1, fa5
	vfmax.vf	v9, v9, fa4
	vfmul.vf	v10, v9, fa3
	vfadd.vf	v10, v10, ft5
	vfcvt.rtz.x.f.v	v14, v10
	vfcvt.f.x.v	v11, v14
	vmflt.vv	v0, v10, v11
	vfsub.vf	v12, v11, ft3
	vmerge.vvm	v10, v11, v12, v0
	vfmul.vf	v11, v10, ft4
	vfsub.vv	v9, v9, v11
	vfmul.vf	v11, v10, fa2
	vfsub.vv	v9, v9, v11
	vfmul.vv	v12, v9, v9
	vfmv.v.f	v13, fa1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, fa0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft0
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft1
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft2
	vfmul.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft5
	vfmul.vv	v13, v13, v12
	vfadd.vv	v13, v13, v9
	vfadd.vf	v13, v13, ft3
	vfcvt.rtz.x.f.v	v14, v10
	vadd.vx	v14, v14, a3
	vsll.vi	v14, v14, 23
	vfmul.vv	v2, v13, v14
	#NO_APP
	flw	ft6, 0(t3)
	addi	a1, a5, 384
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, s10, 384
	#APP
	vse32.v	v4, (a1)
	#NO_APP
	addi	a1, s11, 384
	#APP
	vse32.v	v5, (a1)
	#NO_APP
	addi	a1, ra, 384
	#APP
	vse32.v	v6, (a1)
	#NO_APP
	addi	a1, a6, 384
	#APP
	vse32.v	v7, (a1)
	#NO_APP
	addi	a1, a7, 384
	#APP
	vse32.v	v8, (a1)
	#NO_APP
	addi	a1, t2, 384
	li	s1, 32
	#APP
	vse32.v	v9, (a1)
	#NO_APP
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	addi	a0, a4, 7
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	addi	a2, a1, 2047
	addi	a1, a2, 753
	li	a2, 19
	bgeu	a4, a2, .LBB0_4
	j	.LBB0_1
.LBB0_4:
	li	s1, 0
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	addi	a1, a0, 112
	li	t2, 32
	lui	t3, 3
	lui	a6, 260096
	lui	a7, 258840
	lui	t0, 258048
	li	t4, 127
	li	t1, 1600
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	sw	zero, 0(a1)
	add	a0, s6, s1
	addiw	t5, t3, -1088
	fmv.w.x	ft3, a6
	fmv.w.x	ft4, a7
	fmv.w.x	ft5, t0
	addiw	t6, t3, -960
	addiw	a2, t3, -832
	addiw	s2, t3, -704
	#APP
	vsetvli	zero, t2, e32, m1, ta, ma
	#NO_APP
	add	s0, a0, t5
	flw	ft6, 0(a1)
	add	a5, a0, t6
	add	a4, a0, a2
	add	a0, a0, s2
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	add	a3, s4, s1
	fsw	ft6, 0(a1)
	#APP
	vsetvli	zero, t2, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	add	t5, t5, a3
	add	t6, t6, a3
	add	a2, a2, a3
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmin.vf	v5, v2, fa5
	vfmax.vf	v5, v5, fa4
	vfmul.vf	v6, v5, fa3
	vfadd.vf	v6, v6, ft5
	vfcvt.rtz.x.f.v	v10, v6
	vfcvt.f.x.v	v7, v10
	vmflt.vv	v0, v6, v7
	vfsub.vf	v8, v7, ft3
	vmerge.vvm	v6, v7, v8, v0
	vfmul.vf	v7, v6, ft4
	vfsub.vv	v5, v5, v7
	vfmul.vf	v7, v6, fa2
	vfsub.vv	v5, v5, v7
	vfmul.vv	v8, v5, v5
	vfmv.v.f	v9, fa1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, fa0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft0
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft1
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft2
	vfmul.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft5
	vfmul.vv	v9, v9, v8
	vfadd.vv	v9, v9, v5
	vfadd.vf	v9, v9, ft3
	vfcvt.rtz.x.f.v	v10, v6
	vadd.vx	v10, v10, t4
	vsll.vi	v10, v10, 23
	vfmul.vv	v4, v9, v10
	#NO_APP
	#APP
	vfdiv.vv	v2, v4, v1
	#NO_APP
	#APP
	vle32.v	v4, (a4)
	#NO_APP
	#APP
	vfmin.vf	v6, v4, fa5
	vfmax.vf	v6, v6, fa4
	vfmul.vf	v7, v6, fa3
	vfadd.vf	v7, v7, ft5
	vfcvt.rtz.x.f.v	v11, v7
	vfcvt.f.x.v	v8, v11
	vmflt.vv	v0, v7, v8
	vfsub.vf	v9, v8, ft3
	vmerge.vvm	v7, v8, v9, v0
	vfmul.vf	v8, v7, ft4
	vfsub.vv	v6, v6, v8
	vfmul.vf	v8, v7, fa2
	vfsub.vv	v6, v6, v8
	vfmul.vv	v9, v6, v6
	vfmv.v.f	v10, fa1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, fa0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft0
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft1
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft2
	vfmul.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft5
	vfmul.vv	v10, v10, v9
	vfadd.vv	v10, v10, v6
	vfadd.vf	v10, v10, ft3
	vfcvt.rtz.x.f.v	v11, v7
	vadd.vx	v11, v11, t4
	vsll.vi	v11, v11, 23
	vfmul.vv	v5, v10, v11
	#NO_APP
	#APP
	vfdiv.vv	v4, v5, v1
	#NO_APP
	#APP
	vse32.v	v3, (t5)
	#NO_APP
	#APP
	vse32.v	v2, (t6)
	#NO_APP
	#APP
	vse32.v	v4, (a2)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v3, v1, fa5
	vfmax.vf	v3, v3, fa4
	vfmul.vf	v4, v3, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, ft3
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, ft4
	vfsub.vv	v3, v3, v5
	vfmul.vf	v5, v4, fa2
	vfsub.vv	v3, v3, v5
	vfmul.vv	v6, v3, v3
	vfmv.v.f	v7, fa1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, fa0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft0
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v3
	vfadd.vf	v7, v7, ft3
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft3, 0(a1)
	#APP
	vfmv.v.f	v1, ft3
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	add	a3, a3, s2
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	s1, s1, 400
	addi	a1, a1, 4
	bne	s1, t1, .LBB0_5
# %bb.6:
	ld	ra, 152(sp)                     # 8-byte Folded Reload
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 120(sp)                     # 8-byte Folded Reload
	ld	s4, 112(sp)                     # 8-byte Folded Reload
	ld	s5, 104(sp)                     # 8-byte Folded Reload
	ld	s6, 96(sp)                      # 8-byte Folded Reload
	ld	s7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 80(sp)                      # 8-byte Folded Reload
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	ld	s10, 64(sp)                     # 8-byte Folded Reload
	ld	s11, 56(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 160
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	total,@object                   # @total
	.section	.bss.total,"aw",@nobits
	.globl	total
	.p2align	2, 0x0
total:
	.zero	128
	.size	total, 128

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	12800
	.size	I, 12800

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	12800
	.size	Y, 12800

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Y
