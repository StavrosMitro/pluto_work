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
	addi	sp, sp, -368
	sd	ra, 360(sp)                     # 8-byte Folded Spill
	sd	s0, 352(sp)                     # 8-byte Folded Spill
	sd	s1, 344(sp)                     # 8-byte Folded Spill
	sd	s2, 336(sp)                     # 8-byte Folded Spill
	sd	s3, 328(sp)                     # 8-byte Folded Spill
	sd	s4, 320(sp)                     # 8-byte Folded Spill
	sd	s5, 312(sp)                     # 8-byte Folded Spill
	sd	s6, 304(sp)                     # 8-byte Folded Spill
	sd	s7, 296(sp)                     # 8-byte Folded Spill
	sd	s8, 288(sp)                     # 8-byte Folded Spill
	sd	s9, 280(sp)                     # 8-byte Folded Spill
	sd	s10, 272(sp)                    # 8-byte Folded Spill
	sd	s11, 264(sp)                    # 8-byte Folded Spill
	li	t5, 0
	li	a0, 0
.Lpcrel_hi0:
	auipc	a7, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	t0, %pcrel_hi(total)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	lui	s1, 260096
	lui	a6, 258840
.Lpcrel_hi5:
	auipc	s0, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a2)
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(.LCPI0_4)
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(a4)
.Lpcrel_hi7:
	auipc	a4, %pcrel_hi(.LCPI0_5)
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a5)
.Lpcrel_hi8:
	auipc	a3, %pcrel_hi(.LCPI0_6)
	fmv.w.x	ft3, s1
.Lpcrel_hi9:
	auipc	s1, %pcrel_hi(.LCPI0_7)
	fmv.w.x	ft4, a6
.Lpcrel_hi10:
	auipc	a1, %pcrel_hi(.LCPI0_8)
	flw	fa2, %pcrel_lo(.Lpcrel_hi5)(s0)
	lui	a6, 258048
	flw	fa1, %pcrel_lo(.Lpcrel_hi6)(a2)
	li	a2, 127
	flw	fa0, %pcrel_lo(.Lpcrel_hi7)(a4)
	li	a5, 100
	flw	ft0, %pcrel_lo(.Lpcrel_hi8)(a3)
	addi	s0, a7, %pcrel_lo(.Lpcrel_hi0)
	addi	a3, t0, %pcrel_lo(.Lpcrel_hi1)
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	flw	ft1, %pcrel_lo(.Lpcrel_hi9)(s1)
	flw	ft2, %pcrel_lo(.Lpcrel_hi10)(a1)
	fmv.w.x	ft5, a6
	lui	t1, 1
	li	a1, 25
	slli	t2, a1, 7
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #     Child Loop BB0_4 Depth 2
	mv	s1, a0
	slli	a0, a0, 2
	addi	s9, s1, 1
	addi	t3, s1, 2
	addi	ra, s1, 3
	addi	s11, s1, 4
	addi	s10, s1, 5
	addi	s8, s1, 6
	addi	a6, s1, 7
	addi	t0, s1, 8
	addi	t6, s1, 9
	addi	a4, s1, 10
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	add	a7, a3, a0
	slli	t4, s9, 2
	slli	a0, t3, 2
	slli	a1, ra, 2
	slli	s6, s11, 2
	slli	s5, s10, 2
	slli	s4, s8, 2
	slli	s3, a6, 2
	slli	s2, t0, 2
	sd	t6, 184(sp)                     # 8-byte Folded Spill
	slli	t6, t6, 2
	sd	a4, 208(sp)                     # 8-byte Folded Spill
	slli	a4, a4, 2
	add	t4, t4, a3
	add	a0, a0, a3
	add	a1, a1, a3
	add	s7, a3, s6
	add	s6, a3, s5
	add	s5, a3, s4
	add	s4, a3, s3
	add	s2, s2, a3
	add	t6, t6, a3
	add	a3, a3, a4
	sw	zero, 0(a7)
	sw	zero, 0(t4)
	sw	zero, 0(a0)
	sw	zero, 0(a1)
	sw	zero, 0(s7)
	sw	zero, 0(s6)
	sw	zero, 0(s5)
	sw	zero, 0(s4)
	sw	zero, 0(s2)
	sw	zero, 0(t6)
	sw	zero, 0(a3)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a7, 216(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(a7)
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	sd	t4, 232(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(t4)
	#APP
	vfmv.s.f	v30, ft6
	#NO_APP
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(a0)
	#APP
	vfmv.s.f	v29, ft6
	#NO_APP
	sd	a1, 248(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(a1)
	#APP
	vfmv.s.f	v28, ft6
	#NO_APP
	flw	ft6, 0(s7)
	#APP
	vfmv.s.f	v27, ft6
	#NO_APP
	flw	ft6, 0(s6)
	#APP
	vfmv.s.f	v26, ft6
	#NO_APP
	flw	ft6, 0(s5)
	#APP
	vfmv.s.f	v25, ft6
	#NO_APP
	flw	ft6, 0(s4)
	#APP
	vfmv.s.f	v24, ft6
	#NO_APP
	sd	s2, 256(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(s2)
	#APP
	vfmv.s.f	v23, ft6
	#NO_APP
	sd	t6, 224(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(t6)
	#APP
	vfmv.s.f	v22, ft6
	#NO_APP
	mv	s2, a3
	flw	ft6, 0(a3)
	#APP
	vfmv.s.f	v21, ft6
	#NO_APP
	li	a4, 12
	sd	s0, 200(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a3, s0, 400
	addi	a0, s0, 800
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, s0, 1200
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v30, v2, v30
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1600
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v29, v2, v29
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, s0, 2000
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v28, v2, v28
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 2047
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v27, v2, v27
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 353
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v26, v2, v26
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 753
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v25, v2, v25
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1153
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v24, v2, v24
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1553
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v23, v2, v23
	#NO_APP
	#APP
	vle32.v	v1, (a3)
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v22, v2, v22
	#NO_APP
	addi	a0, a0, 1953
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v21, v2, v21
	#NO_APP
	addi	a4, a4, 16
	addi	s0, s0, 64
	bltu	a4, a5, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	li	a0, 400
	sd	s1, 192(sp)                     # 8-byte Folded Spill
	mul	t4, s1, a0
.Lpcrel_hi11:
	auipc	a7, %pcrel_hi(I)
	mul	s9, s9, a0
	mul	a4, t3, a0
	mul	s0, ra, a0
	mul	s1, s11, a0
	mul	a5, s10, a0
	mul	t3, s8, a0
	mul	t6, a6, a0
	mul	t0, t0, a0
	ld	a1, 184(sp)                     # 8-byte Folded Reload
	mul	a1, a1, a0
	ld	a3, 208(sp)                     # 8-byte Folded Reload
	mul	a0, a3, a0
	addi	s10, a7, %pcrel_lo(.Lpcrel_hi11)
	sd	t4, 184(sp)                     # 8-byte Folded Spill
	add	s3, s10, t4
	sd	s9, 176(sp)                     # 8-byte Folded Spill
	add	s8, s10, s9
	sd	a4, 168(sp)                     # 8-byte Folded Spill
	add	a4, a4, s10
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	add	s0, s0, s10
	sd	s1, 152(sp)                     # 8-byte Folded Spill
	add	s1, s1, s10
	sd	a5, 144(sp)                     # 8-byte Folded Spill
	add	a5, a5, s10
	sd	t3, 136(sp)                     # 8-byte Folded Spill
	add	a6, s10, t3
	sd	t6, 128(sp)                     # 8-byte Folded Spill
	add	a7, s10, t6
	sd	t0, 120(sp)                     # 8-byte Folded Spill
	add	t0, t0, s10
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	add	t3, s10, a1
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	t4, s10, a0
	addi	a3, s3, 384
	addi	a1, s8, 384
	addi	a0, a4, 384
	addi	s0, s0, 384
	addi	s1, s1, 384
	addi	a5, a5, 384
	addi	a4, a6, 384
	addi	t6, a7, 384
	addi	a7, t0, 384
	addi	a6, t3, 384
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a3)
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	sd	a1, 24(sp)                      # 8-byte Folded Spill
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v30, v2, v30
	#NO_APP
	sd	a0, 32(sp)                      # 8-byte Folded Spill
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v29, v2, v29
	#NO_APP
	sd	s0, 40(sp)                      # 8-byte Folded Spill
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v28, v2, v28
	#NO_APP
	sd	s1, 56(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (s1)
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v27, v2, v27
	#NO_APP
	sd	a5, 64(sp)                      # 8-byte Folded Spill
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v26, v2, v26
	#NO_APP
	sd	a4, 72(sp)                      # 8-byte Folded Spill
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v25, v2, v25
	#NO_APP
	sd	t6, 80(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (t6)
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v24, v2, v24
	#NO_APP
	sd	a7, 88(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a7)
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v23, v2, v23
	#NO_APP
	sd	a6, 96(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a6)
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v22, v2, v22
	#NO_APP
	addi	a0, t4, 384
	sd	a0, 48(sp)                      # 8-byte Folded Spill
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v21, v2, v21
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a3)
	#APP
	vfmv.f.s	ft6, v30
	#NO_APP
	ld	a5, 232(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a5)
	#APP
	vfmv.f.s	ft6, v29
	#NO_APP
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(s0)
	#APP
	vfmv.f.s	ft6, v28
	#NO_APP
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a4)
	#APP
	vfmv.f.s	ft6, v27
	#NO_APP
	fsw	ft6, 0(s7)
	#APP
	vfmv.f.s	ft6, v26
	#NO_APP
	fsw	ft6, 0(s6)
	#APP
	vfmv.f.s	ft6, v25
	#NO_APP
	fsw	ft6, 0(s5)
	#APP
	vfmv.f.s	ft6, v24
	#NO_APP
	fsw	ft6, 0(s4)
	#APP
	vfmv.f.s	ft6, v23
	#NO_APP
	mv	s3, s7
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a1)
	#APP
	vfmv.f.s	ft6, v22
	#NO_APP
	ld	s1, 224(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(s1)
	#APP
	vfmv.f.s	ft6, v21
	#NO_APP
	mv	t6, s2
	fsw	ft6, 0(s2)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	s8, 28
	sd	t5, 208(sp)                     # 8-byte Folded Spill
	mv	a7, t5
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	add	a0, s10, a7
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a3)
	addi	a3, a0, 400
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v2, (a3)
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
	vadd.vx	v10, v10, a2
	vsll.vi	v10, v10, 23
	vfmul.vv	v4, v9, v10
	#NO_APP
	flw	ft6, 0(a5)
	addi	a3, a0, 800
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v2
	#NO_APP
	#APP
	vle32.v	v4, (a3)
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
	vadd.vx	v12, v12, a2
	vsll.vi	v12, v12, 23
	vfmul.vv	v6, v11, v12
	#NO_APP
	flw	ft6, 0(s0)
	addi	a3, a0, 1200
	#APP
	vfmv.v.f	v4, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v6, v4
	#NO_APP
	#APP
	vle32.v	v6, (a3)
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
	vadd.vx	v14, v14, a2
	vsll.vi	v14, v14, 23
	vfmul.vv	v8, v13, v14
	#NO_APP
	flw	ft6, 0(a4)
	addi	a3, a0, 1600
	#APP
	vfmv.v.f	v6, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v8, v6
	#NO_APP
	#APP
	vle32.v	v8, (a3)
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
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v10, v15, v16
	#NO_APP
	flw	ft6, 0(s3)
	addi	a3, a0, 2000
	#APP
	vfmv.v.f	v8, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v10, v8
	#NO_APP
	#APP
	vle32.v	v10, (a3)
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
	vadd.vx	v18, v18, a2
	vsll.vi	v18, v18, 23
	vfmul.vv	v12, v17, v18
	#NO_APP
	flw	ft6, 0(s6)
	addiw	a3, t1, -1696
	add	a4, a0, a3
	#APP
	vfmv.v.f	v10, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v12, v10
	#NO_APP
	#APP
	vle32.v	v12, (a4)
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
	vadd.vx	v20, v20, a2
	vsll.vi	v20, v20, 23
	vfmul.vv	v14, v19, v20
	#NO_APP
	flw	ft6, 0(s5)
	addiw	s0, t1, -1296
	addiw	s11, t1, -496
	add	a4, a0, s0
	#APP
	vfmv.v.f	v12, ft6
	#NO_APP
	#APP
	vfdiv.vv	v15, v14, v12
	#NO_APP
	#APP
	vle32.v	v14, (a4)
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
	vadd.vx	v22, v22, a2
	vsll.vi	v22, v22, 23
	vfmul.vv	v16, v21, v22
	#NO_APP
	flw	ft6, 0(s4)
	addiw	s9, t1, -96
	addiw	t0, t1, -2032
	add	a4, a0, t2
	#APP
	vfmv.v.f	v14, ft6
	#NO_APP
	#APP
	vfdiv.vv	v17, v16, v14
	#NO_APP
	#APP
	vle32.v	v16, (a4)
	#NO_APP
	#APP
	vfmin.vf	v19, v16, fa5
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
	vadd.vx	v24, v24, a2
	vsll.vi	v24, v24, 23
	vfmul.vv	v18, v23, v24
	#NO_APP
	flw	ft6, 0(a1)
	addiw	s7, t1, -1632
	addiw	a6, t1, -1232
	add	a4, a0, s11
	#APP
	vfmv.v.f	v16, ft6
	#NO_APP
	#APP
	vfdiv.vv	v19, v18, v16
	#NO_APP
	#APP
	vle32.v	v18, (a4)
	#NO_APP
	#APP
	vfmin.vf	v21, v18, fa5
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
	vadd.vx	v26, v26, a2
	vsll.vi	v26, v26, 23
	vfmul.vv	v20, v25, v26
	#NO_APP
	flw	ft6, 0(s1)
	addiw	t3, t1, -832
	addiw	t4, t1, -432
	add	a4, a0, s9
	#APP
	vfmv.v.f	v18, ft6
	#NO_APP
	#APP
	vfdiv.vv	v21, v20, v18
	#NO_APP
	#APP
	vle32.v	v20, (a4)
	#NO_APP
	#APP
	vfmin.vf	v23, v20, fa5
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
	vadd.vx	v28, v28, a2
	vsll.vi	v28, v28, 23
	vfmul.vv	v22, v27, v28
	#NO_APP
	flw	ft6, 0(t6)
	addiw	t5, t1, -32
.Lpcrel_hi12:
	auipc	a5, %pcrel_hi(Y)
	addi	s1, a0, 64
	#APP
	vfmv.v.f	v20, ft6
	#NO_APP
	#APP
	vfdiv.vv	v23, v22, v20
	#NO_APP
	#APP
	vle32.v	v22, (s1)
	#NO_APP
	addi	s1, a0, 464
	#APP
	vfmin.vf	v25, v22, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v22, v24, v1
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a0, 864
	#APP
	vfmin.vf	v25, v1, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v1, v24, v2
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	s1, a0, 1264
	#APP
	vfmin.vf	v25, v2, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v2, v24, v4
	#NO_APP
	#APP
	vle32.v	v4, (s1)
	#NO_APP
	addi	s1, a0, 1664
	#APP
	vfmin.vf	v25, v4, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v4, v24, v6
	#NO_APP
	#APP
	vle32.v	v6, (s1)
	#NO_APP
	add	s1, a0, t0
	#APP
	vfmin.vf	v25, v6, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v6, v24, v8
	#NO_APP
	#APP
	vle32.v	v8, (s1)
	#NO_APP
	add	s1, a0, s7
	#APP
	vfmin.vf	v25, v8, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v8, v24, v10
	#NO_APP
	#APP
	vle32.v	v10, (s1)
	#NO_APP
	add	s1, a0, a6
	#APP
	vfmin.vf	v25, v10, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v10, v24, v12
	#NO_APP
	#APP
	vle32.v	v12, (s1)
	#NO_APP
	add	s1, a0, t3
	#APP
	vfmin.vf	v25, v12, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v12, v24, v14
	#NO_APP
	#APP
	vle32.v	v14, (s1)
	#NO_APP
	add	s1, a0, t4
	add	a4, a0, t5
	addi	ra, a5, %pcrel_lo(.Lpcrel_hi12)
	mv	t6, s2
	#APP
	vfmin.vf	v25, v14, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v14, v24, v16
	#NO_APP
	#APP
	vle32.v	v16, (s1)
	#NO_APP
	add	a0, ra, a7
	#APP
	vfmin.vf	v25, v16, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v16, v24, v18
	#NO_APP
	#APP
	vle32.v	v18, (a4)
	#NO_APP
	addi	a4, a0, 400
	#APP
	vfmin.vf	v25, v18, fa5
	vfmax.vf	v25, v25, fa4
	vfmul.vf	v26, v25, fa3
	vfadd.vf	v26, v26, ft5
	vfcvt.rtz.x.f.v	v30, v26
	vfcvt.f.x.v	v27, v30
	vmflt.vv	v0, v26, v27
	vfsub.vf	v28, v27, ft3
	vmerge.vvm	v26, v27, v28, v0
	vfmul.vf	v27, v26, ft4
	vfsub.vv	v25, v25, v27
	vfmul.vf	v27, v26, fa2
	vfsub.vv	v25, v25, v27
	vfmul.vv	v28, v25, v25
	vfmv.v.f	v29, fa1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, fa0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft0
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft1
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft2
	vfmul.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft5
	vfmul.vv	v29, v29, v28
	vfadd.vv	v29, v29, v25
	vfadd.vf	v29, v29, ft3
	vfcvt.rtz.x.f.v	v30, v26
	vadd.vx	v30, v30, a2
	vsll.vi	v30, v30, 23
	vfmul.vv	v24, v29, v30
	#NO_APP
	#APP
	vfdiv.vv	v18, v24, v20
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vse32.v	v5, (a4)
	#NO_APP
	addi	a4, a0, 800
	#APP
	vse32.v	v7, (a4)
	#NO_APP
	addi	a4, a0, 1200
	#APP
	vse32.v	v9, (a4)
	#NO_APP
	addi	a4, a0, 1600
	#APP
	vse32.v	v11, (a4)
	#NO_APP
	addi	a4, a0, 2000
	#APP
	vse32.v	v13, (a4)
	#NO_APP
	ld	a4, 248(sp)                     # 8-byte Folded Reload
	add	a3, a3, a0
	#APP
	vse32.v	v15, (a3)
	#NO_APP
	add	s0, s0, a0
	#APP
	vse32.v	v17, (s0)
	#NO_APP
	add	a3, a0, t2
	#APP
	vse32.v	v19, (a3)
	#NO_APP
	add	s11, s11, a0
	#APP
	vse32.v	v21, (s11)
	#NO_APP
	add	s9, s9, a0
	#APP
	vse32.v	v23, (s9)
	#NO_APP
	addi	a3, a0, 64
	#APP
	vse32.v	v22, (a3)
	#NO_APP
	addi	a3, a0, 464
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 864
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	addi	a3, a0, 1264
	#APP
	vse32.v	v4, (a3)
	#NO_APP
	addi	a3, a0, 1664
	#APP
	vse32.v	v6, (a3)
	#NO_APP
	ld	a3, 216(sp)                     # 8-byte Folded Reload
	add	t0, t0, a0
	#APP
	vse32.v	v8, (t0)
	#NO_APP
	add	s7, s7, a0
	#APP
	vse32.v	v10, (s7)
	#NO_APP
	add	a6, a6, a0
	#APP
	vse32.v	v12, (a6)
	#NO_APP
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	a1, 256(sp)                     # 8-byte Folded Reload
	add	t3, t3, a0
	#APP
	vse32.v	v14, (t3)
	#NO_APP
	ld	s1, 224(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	#APP
	vse32.v	v16, (t4)
	#NO_APP
	ld	a5, 232(sp)                     # 8-byte Folded Reload
	add	a0, a0, t5
	#APP
	vse32.v	v18, (a0)
	#NO_APP
	addi	s8, s8, 32
	addi	a7, a7, 128
	li	a0, 100
	bltu	s8, a0, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a0, 16(sp)                      # 8-byte Folded Reload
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a3)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	vadd.vx	v9, v9, a2
	vsll.vi	v9, v9, 23
	vfmul.vv	v2, v8, v9
	#NO_APP
	flw	ft6, 0(a5)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v4, v2, v1
	#NO_APP
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	vadd.vx	v10, v10, a2
	vsll.vi	v10, v10, 23
	vfmul.vv	v2, v9, v10
	#NO_APP
	flw	ft6, 0(s0)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v2, v1
	#NO_APP
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	vadd.vx	v11, v11, a2
	vsll.vi	v11, v11, 23
	vfmul.vv	v2, v10, v11
	#NO_APP
	flw	ft6, 0(a4)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v2, v1
	#NO_APP
	ld	a0, 56(sp)                      # 8-byte Folded Reload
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
	vadd.vx	v12, v12, a2
	vsll.vi	v12, v12, 23
	vfmul.vv	v2, v11, v12
	#NO_APP
	flw	ft6, 0(s3)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v2, v1
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	vadd.vx	v13, v13, a2
	vsll.vi	v13, v13, 23
	vfmul.vv	v2, v12, v13
	#NO_APP
	flw	ft6, 0(s6)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v2, v1
	#NO_APP
	ld	a0, 72(sp)                      # 8-byte Folded Reload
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
	vadd.vx	v14, v14, a2
	vsll.vi	v14, v14, 23
	vfmul.vv	v2, v13, v14
	#NO_APP
	flw	ft6, 0(s5)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v2, v1
	#NO_APP
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v10, v1, fa5
	vfmax.vf	v10, v10, fa4
	vfmul.vf	v11, v10, fa3
	vfadd.vf	v11, v11, ft5
	vfcvt.rtz.x.f.v	v15, v11
	vfcvt.f.x.v	v12, v15
	vmflt.vv	v0, v11, v12
	vfsub.vf	v13, v12, ft3
	vmerge.vvm	v11, v12, v13, v0
	vfmul.vf	v12, v11, ft4
	vfsub.vv	v10, v10, v12
	vfmul.vf	v12, v11, fa2
	vfsub.vv	v10, v10, v12
	vfmul.vv	v13, v10, v10
	vfmv.v.f	v14, fa1
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, fa0
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft0
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft1
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft2
	vfmul.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft5
	vfmul.vv	v14, v14, v13
	vfadd.vv	v14, v14, v10
	vfadd.vf	v14, v14, ft3
	vfcvt.rtz.x.f.v	v15, v11
	vadd.vx	v15, v15, a2
	vsll.vi	v15, v15, 23
	vfmul.vv	v2, v14, v15
	#NO_APP
	flw	ft6, 0(s4)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v2, v1
	#NO_APP
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v11, v1, fa5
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
	vadd.vx	v16, v16, a2
	vsll.vi	v16, v16, 23
	vfmul.vv	v2, v15, v16
	#NO_APP
	flw	ft6, 0(a1)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v2, v1
	#NO_APP
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v12, v1, fa5
	vfmax.vf	v12, v12, fa4
	vfmul.vf	v13, v12, fa3
	vfadd.vf	v13, v13, ft5
	vfcvt.rtz.x.f.v	v17, v13
	vfcvt.f.x.v	v14, v17
	vmflt.vv	v0, v13, v14
	vfsub.vf	v15, v14, ft3
	vmerge.vvm	v13, v14, v15, v0
	vfmul.vf	v14, v13, ft4
	vfsub.vv	v12, v12, v14
	vfmul.vf	v14, v13, fa2
	vfsub.vv	v12, v12, v14
	vfmul.vv	v15, v12, v12
	vfmv.v.f	v16, fa1
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, fa0
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft0
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft1
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft2
	vfmul.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft5
	vfmul.vv	v16, v16, v15
	vfadd.vv	v16, v16, v12
	vfadd.vf	v16, v16, ft3
	vfcvt.rtz.x.f.v	v17, v13
	vadd.vx	v17, v17, a2
	vsll.vi	v17, v17, 23
	vfmul.vv	v2, v16, v17
	#NO_APP
	flw	ft6, 0(s1)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v12, v2, v1
	#NO_APP
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmin.vf	v13, v1, fa5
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
	vadd.vx	v18, v18, a2
	vsll.vi	v18, v18, 23
	vfmul.vv	v2, v17, v18
	#NO_APP
	flw	ft6, 0(t6)
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v4, (a0)
	#NO_APP
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v5, (a0)
	#NO_APP
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v6, (a0)
	#NO_APP
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v7, (a0)
	#NO_APP
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v9, (a0)
	#NO_APP
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v10, (a0)
	#NO_APP
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v11, (a0)
	#NO_APP
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v12, (a0)
	#NO_APP
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	add	a0, a0, ra
	addi	a0, a0, 384
	#APP
	vse32.v	v13, (a0)
	#NO_APP
	addiw	a0, t1, 304
	ld	s0, 200(sp)                     # 8-byte Folded Reload
	add	s0, s0, a0
	ld	t5, 208(sp)                     # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	addi	a0, a4, 11
	li	a5, 100
	li	a3, 11
	bgeu	a4, a3, .LBB0_6
	j	.LBB0_1
.LBB0_6:
	li	a4, 0
	ld	s6, 8(sp)                       # 8-byte Folded Reload
	addi	a1, s6, 88
	lui	t1, 2
	lui	a6, 260096
	lui	a7, 258840
	lui	t0, 258048
	li	s1, 127
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	sw	zero, 0(a1)
	add	a3, s10, a4
	addiw	t2, t1, 800
	addiw	t5, t1, 608
	fmv.w.x	ft3, a6
	fmv.w.x	ft4, a7
	fmv.w.x	ft5, t0
	addiw	s3, t1, 672
	addiw	s2, t1, 736
	addiw	t4, t1, 864
	addiw	t6, t1, 928
	addiw	t3, t1, 992
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	add	s0, a3, t2
	add	a0, a3, t5
	add	a2, a3, s3
	add	a5, a3, s2
	flw	ft6, 0(a1)
	add	s5, a3, t4
	add	s4, a3, t6
	add	a3, a3, t3
	#APP
	vfmv.s.f	v31, ft6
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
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
	vadd.vx	v8, v8, s1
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vle32.v	v1, (s4)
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
	vadd.vx	v8, v8, s1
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
	vle32.v	v1, (a3)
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	fsw	ft6, 0(a1)
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	add	a0, ra, a4
	add	t5, t5, a0
	add	s3, s3, a0
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v2, (a2)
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
	vadd.vx	v10, v10, s1
	vsll.vi	v10, v10, 23
	vfmul.vv	v4, v9, v10
	#NO_APP
	#APP
	vfdiv.vv	v2, v4, v1
	#NO_APP
	#APP
	vse32.v	v3, (t5)
	#NO_APP
	#APP
	vse32.v	v2, (s3)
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	add	t2, t2, a0
	add	s2, s2, a0
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v2, (s0)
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
	vadd.vx	v10, v10, s1
	vsll.vi	v10, v10, 23
	vfmul.vv	v4, v9, v10
	#NO_APP
	#APP
	vfdiv.vv	v2, v4, v1
	#NO_APP
	#APP
	vse32.v	v3, (s2)
	#NO_APP
	#APP
	vse32.v	v2, (t2)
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
	vadd.vx	v8, v8, s1
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a1)
	add	t4, t4, a0
	add	t6, t6, a0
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
	vadd.vx	v10, v10, s1
	vsll.vi	v10, v10, 23
	vfmul.vv	v4, v9, v10
	#NO_APP
	#APP
	vfdiv.vv	v2, v4, v1
	#NO_APP
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vse32.v	v2, (t6)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a3)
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
	vadd.vx	v8, v8, s1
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
	add	a0, a0, t3
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a1, a1, 4
	addi	a0, s6, 128
	addi	a4, a4, 400
	bne	a1, a0, .LBB0_7
# %bb.8:
	ld	ra, 360(sp)                     # 8-byte Folded Reload
	ld	s0, 352(sp)                     # 8-byte Folded Reload
	ld	s1, 344(sp)                     # 8-byte Folded Reload
	ld	s2, 336(sp)                     # 8-byte Folded Reload
	ld	s3, 328(sp)                     # 8-byte Folded Reload
	ld	s4, 320(sp)                     # 8-byte Folded Reload
	ld	s5, 312(sp)                     # 8-byte Folded Reload
	ld	s6, 304(sp)                     # 8-byte Folded Reload
	ld	s7, 296(sp)                     # 8-byte Folded Reload
	ld	s8, 288(sp)                     # 8-byte Folded Reload
	ld	s9, 280(sp)                     # 8-byte Folded Reload
	ld	s10, 272(sp)                    # 8-byte Folded Reload
	ld	s11, 264(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 368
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
