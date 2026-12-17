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
	addi	sp, sp, -432
	sd	ra, 424(sp)                     # 8-byte Folded Spill
	sd	s0, 416(sp)                     # 8-byte Folded Spill
	sd	s1, 408(sp)                     # 8-byte Folded Spill
	sd	s2, 400(sp)                     # 8-byte Folded Spill
	sd	s3, 392(sp)                     # 8-byte Folded Spill
	sd	s4, 384(sp)                     # 8-byte Folded Spill
	sd	s5, 376(sp)                     # 8-byte Folded Spill
	sd	s6, 368(sp)                     # 8-byte Folded Spill
	sd	s7, 360(sp)                     # 8-byte Folded Spill
	sd	s8, 352(sp)                     # 8-byte Folded Spill
	sd	s9, 344(sp)                     # 8-byte Folded Spill
	sd	s10, 336(sp)                    # 8-byte Folded Spill
	sd	s11, 328(sp)                    # 8-byte Folded Spill
	li	a1, 0
.Lpcrel_hi0:
	auipc	a6, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(total)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(.LCPI0_2)
	lui	s1, 260096
	lui	s0, 258840
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a2)
.Lpcrel_hi5:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	flw	fa4, %pcrel_lo(.Lpcrel_hi3)(a3)
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(.LCPI0_4)
	flw	fa3, %pcrel_lo(.Lpcrel_hi4)(a5)
.Lpcrel_hi7:
	auipc	a5, %pcrel_hi(.LCPI0_5)
	fmv.w.x	ft3, s1
.Lpcrel_hi8:
	auipc	s1, %pcrel_hi(.LCPI0_6)
	fmv.w.x	ft4, s0
.Lpcrel_hi9:
	auipc	t0, %pcrel_hi(.LCPI0_7)
	flw	fa2, %pcrel_lo(.Lpcrel_hi5)(a2)
.Lpcrel_hi10:
	auipc	a0, %pcrel_hi(.LCPI0_8)
	flw	fa1, %pcrel_lo(.Lpcrel_hi6)(a3)
	lui	a7, 258048
	flw	fa0, %pcrel_lo(.Lpcrel_hi7)(a5)
	li	a2, 127
	flw	ft0, %pcrel_lo(.Lpcrel_hi8)(s1)
	li	t2, 100
	addi	s0, a6, %pcrel_lo(.Lpcrel_hi0)
	addi	a4, a4, %pcrel_lo(.Lpcrel_hi1)
	flw	ft1, %pcrel_lo(.Lpcrel_hi9)(t0)
	flw	ft2, %pcrel_lo(.Lpcrel_hi10)(a0)
	fmv.w.x	ft5, a7
	lui	a0, 1
	addiw	a0, a0, 304
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	sd	a4, 16(sp)                      # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	mv	s2, a1
	slli	a0, a1, 2
	addi	t3, a1, 1
	addi	t1, a1, 2
	addi	t4, a1, 3
	addi	t5, a1, 4
	addi	t6, a1, 5
	addi	s3, a1, 6
	addi	t0, a1, 7
	addi	a7, a1, 8
	addi	s6, a1, 9
	addi	a6, a1, 10
	add	s11, a4, a0
	slli	s10, t3, 2
	slli	s8, t1, 2
	slli	s1, t4, 2
	slli	s9, t5, 2
	slli	a5, t6, 2
	slli	a1, s3, 2
	slli	a3, t0, 2
	slli	s4, a7, 2
	slli	s5, s6, 2
	slli	s7, a6, 2
	add	s10, s10, a4
	add	s8, s8, a4
	add	s1, s1, a4
	add	s9, s9, a4
	add	a5, a5, a4
	add	a1, a1, a4
	add	a3, a3, a4
	add	s4, s4, a4
	add	s5, s5, a4
	add	a4, a4, s7
	sw	zero, 0(s11)
	sw	zero, 0(s10)
	sw	zero, 0(s8)
	sw	zero, 0(s1)
	sw	zero, 0(s9)
	sw	zero, 0(a5)
	sw	zero, 0(a1)
	sw	zero, 0(a3)
	sw	zero, 0(s4)
	sw	zero, 0(s5)
	sw	zero, 0(a4)
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	sd	s11, 248(sp)                    # 8-byte Folded Spill
	flw	ft6, 0(s11)
	#APP
	vfmv.s.f	v31, ft6
	#NO_APP
	sd	s10, 264(sp)                    # 8-byte Folded Spill
	flw	ft6, 0(s10)
	#APP
	vfmv.s.f	v30, ft6
	#NO_APP
	sd	s8, 240(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(s8)
	#APP
	vfmv.s.f	v29, ft6
	#NO_APP
	sd	s1, 272(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(s1)
	#APP
	vfmv.s.f	v28, ft6
	#NO_APP
	sd	s9, 280(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(s9)
	#APP
	vfmv.s.f	v27, ft6
	#NO_APP
	sd	a5, 288(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(a5)
	#APP
	vfmv.s.f	v26, ft6
	#NO_APP
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(a1)
	#APP
	vfmv.s.f	v25, ft6
	#NO_APP
	sd	a3, 304(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(a3)
	#APP
	vfmv.s.f	v24, ft6
	#NO_APP
	sd	s4, 312(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(s4)
	#APP
	vfmv.s.f	v23, ft6
	#NO_APP
	sd	s5, 320(sp)                     # 8-byte Folded Spill
	flw	ft6, 0(s5)
	#APP
	vfmv.s.f	v22, ft6
	#NO_APP
	mv	s5, a4
	flw	ft6, 0(a4)
	#APP
	vfmv.s.f	v21, ft6
	#NO_APP
	li	s1, 28
	sd	s0, 256(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a0, s0, 400
	addi	a1, s0, 800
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
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 1200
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1600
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
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s0, 2000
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 2047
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
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 353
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
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 753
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
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1153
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
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a1, 1553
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
	vfredosum.vs	v22, v2, v22
	#NO_APP
	addi	a0, a1, 1953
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
	addi	s1, s1, 32
	addi	s0, s0, 128
	bltu	s1, t2, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	li	a0, 400
	mul	s7, s2, a0
	sd	s7, 128(sp)                     # 8-byte Folded Spill
.Lpcrel_hi11:
	auipc	s4, %pcrel_hi(I)
	mul	s11, t3, a0
	sd	s11, 136(sp)                    # 8-byte Folded Spill
	mul	ra, t1, a0
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	mul	s10, t4, a0
	sd	s10, 112(sp)                    # 8-byte Folded Spill
	mul	s9, t5, a0
	sd	s9, 104(sp)                     # 8-byte Folded Spill
	mul	s8, t6, a0
	sd	s8, 96(sp)                      # 8-byte Folded Spill
	mul	a4, s3, a0
	sd	a4, 88(sp)                      # 8-byte Folded Spill
	mul	s1, t0, a0
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	mul	a5, a7, a0
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	mul	s6, s6, a0
	mul	s0, a6, a0
	sd	s0, 64(sp)                      # 8-byte Folded Spill
	addi	a6, s4, %pcrel_lo(.Lpcrel_hi11)
	add	s7, s7, a6
	add	s11, s11, a6
	addi	a3, s7, 384
	sd	a3, 152(sp)                     # 8-byte Folded Spill
	addi	a1, s11, 384
	sd	a1, 232(sp)                     # 8-byte Folded Spill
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
	add	ra, ra, a6
	addi	a1, ra, 384
	sd	a1, 224(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v29, v2, v29
	#NO_APP
	add	s10, s10, a6
	addi	a1, s10, 384
	sd	a1, 216(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v28, v2, v28
	#NO_APP
	add	s9, s9, a6
	addi	a1, s9, 384
	sd	a1, 208(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v27, v2, v27
	#NO_APP
	add	s8, s8, a6
	addi	a1, s8, 384
	sd	a1, 200(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v26, v2, v26
	#NO_APP
	add	a4, a4, a6
	addi	a1, a4, 384
	sd	a1, 192(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v25, v2, v25
	#NO_APP
	add	t6, a6, s1
	addi	a1, t6, 384
	sd	a1, 184(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v24, v2, v24
	#NO_APP
	add	t3, a6, a5
	addi	a1, t3, 384
	sd	a1, 176(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v23, v2, v23
	#NO_APP
	add	s3, a6, s6
	addi	a3, s3, 384
	sd	a3, 168(sp)                     # 8-byte Folded Spill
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
	add	s4, a6, s0
	addi	s0, s4, 384
	sd	s0, 160(sp)                     # 8-byte Folded Spill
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
	vfredosum.vs	v21, v2, v21
	#NO_APP
	#APP
	vfmv.f.s	ft6, v31
	#NO_APP
	ld	t5, 248(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(t5)
	#APP
	vfmv.f.s	ft6, v30
	#NO_APP
	ld	a3, 264(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a3)
	#APP
	vfmv.f.s	ft6, v29
	#NO_APP
	ld	t4, 240(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(t4)
	#APP
	vfmv.f.s	ft6, v28
	#NO_APP
	ld	a1, 272(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a1)
	#APP
	vfmv.f.s	ft6, v27
	#NO_APP
	ld	t1, 280(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(t1)
	#APP
	vfmv.f.s	ft6, v26
	#NO_APP
	ld	a7, 288(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a7)
	#APP
	vfmv.f.s	ft6, v25
	#NO_APP
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(a0)
	#APP
	vfmv.f.s	ft6, v24
	#NO_APP
	ld	t0, 304(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(t0)
	#APP
	vfmv.f.s	ft6, v23
	#NO_APP
	ld	s1, 312(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(s1)
	#APP
	vfmv.f.s	ft6, v22
	#NO_APP
	ld	s0, 320(sp)                     # 8-byte Folded Reload
	fsw	ft6, 0(s0)
	#APP
	vfmv.f.s	ft6, v21
	#NO_APP
	fsw	ft6, 0(s5)
	mv	a5, s5
	sd	s5, 144(sp)                     # 8-byte Folded Spill
	li	s5, 32
	#APP
	vsetvli	zero, s5, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s7)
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
	flw	ft6, 0(t5)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v2, (s11)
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
	flw	ft6, 0(a3)
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v4, v2
	#NO_APP
	#APP
	vle32.v	v4, (ra)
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
	flw	ft6, 0(t4)
	#APP
	vfmv.v.f	v4, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v6, v4
	#NO_APP
	#APP
	vle32.v	v6, (s10)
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
	flw	ft6, 0(a1)
	#APP
	vfmv.v.f	v6, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v8, v6
	#NO_APP
	#APP
	vle32.v	v8, (s9)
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
	flw	ft6, 0(t1)
	#APP
	vfmv.v.f	v8, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v10, v8
	#NO_APP
	#APP
	vle32.v	v10, (s8)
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
	flw	ft6, 0(a7)
	#APP
	vfmv.v.f	v10, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v12, v10
	#NO_APP
	sd	a4, 24(sp)                      # 8-byte Folded Spill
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
	flw	ft6, 0(a0)
	#APP
	vfmv.v.f	v12, ft6
	#NO_APP
	#APP
	vfdiv.vv	v15, v14, v12
	#NO_APP
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v14, (t6)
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
	flw	ft6, 0(t0)
	#APP
	vfmv.v.f	v14, ft6
	#NO_APP
	#APP
	vfdiv.vv	v17, v16, v14
	#NO_APP
	sd	t3, 40(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v16, (t3)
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
	flw	ft6, 0(s1)
	#APP
	vfmv.v.f	v16, ft6
	#NO_APP
	#APP
	vfdiv.vv	v19, v18, v16
	#NO_APP
	sd	s3, 48(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v18, (s3)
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
	flw	ft6, 0(s0)
	#APP
	vfmv.v.f	v18, ft6
	#NO_APP
	#APP
	vfdiv.vv	v21, v20, v18
	#NO_APP
	sd	s4, 56(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v20, (s4)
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
	flw	ft6, 0(a5)
	#APP
	vfmv.v.f	v20, ft6
	#NO_APP
	#APP
	vfdiv.vv	v23, v22, v20
	#NO_APP
	li	a1, 32
	addi	a5, s7, 128
	#APP
	vle32.v	v22, (a5)
	#NO_APP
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
	addi	a5, s11, 128
	#APP
	vle32.v	v1, (a5)
	#NO_APP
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
	addi	a5, ra, 128
	#APP
	vle32.v	v2, (a5)
	#NO_APP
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
	addi	a5, s10, 128
	#APP
	vle32.v	v4, (a5)
	#NO_APP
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
	addi	a5, s9, 128
	#APP
	vle32.v	v6, (a5)
	#NO_APP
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
	addi	a5, s8, 128
	#APP
	vle32.v	v8, (a5)
	#NO_APP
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
	addi	a5, a4, 128
	#APP
	vle32.v	v10, (a5)
	#NO_APP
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
	addi	a5, t6, 128
	#APP
	vle32.v	v12, (a5)
	#NO_APP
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
	addi	a5, t3, 128
	#APP
	vle32.v	v14, (a5)
	#NO_APP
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
	addi	a5, s3, 128
	#APP
	vle32.v	v16, (a5)
	#NO_APP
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
	addi	a5, s4, 128
	#APP
	vle32.v	v18, (a5)
	#NO_APP
.Lpcrel_hi12:
	auipc	a5, %pcrel_hi(Y)
	addi	t3, a5, %pcrel_lo(.Lpcrel_hi12)
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	add	s0, s0, t3
	ld	a5, 136(sp)                     # 8-byte Folded Reload
	add	a5, a5, t3
	ld	t0, 120(sp)                     # 8-byte Folded Reload
	add	t0, t0, t3
	ld	a3, 112(sp)                     # 8-byte Folded Reload
	add	a3, a3, t3
	ld	a7, 104(sp)                     # 8-byte Folded Reload
	add	a7, a7, t3
	ld	t1, 96(sp)                      # 8-byte Folded Reload
	add	t1, t1, t3
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	add	s3, s3, t3
	ld	s4, 80(sp)                      # 8-byte Folded Reload
	add	s4, s4, t3
	ld	s5, 72(sp)                      # 8-byte Folded Reload
	add	s5, s5, t3
	add	s6, s6, t3
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	add	a4, a4, t3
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
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vse32.v	v5, (a5)
	#NO_APP
	#APP
	vse32.v	v7, (t0)
	#NO_APP
	#APP
	vse32.v	v9, (a3)
	#NO_APP
	#APP
	vse32.v	v11, (a7)
	#NO_APP
	#APP
	vse32.v	v13, (t1)
	#NO_APP
	#APP
	vse32.v	v15, (s3)
	#NO_APP
	#APP
	vse32.v	v17, (s4)
	#NO_APP
	#APP
	vse32.v	v19, (s5)
	#NO_APP
	#APP
	vse32.v	v21, (s6)
	#NO_APP
	#APP
	vse32.v	v23, (a4)
	#NO_APP
	addi	s1, s0, 128
	#APP
	vse32.v	v22, (s1)
	#NO_APP
	addi	s1, a5, 128
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	addi	s1, t0, 128
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	s1, a3, 128
	#APP
	vse32.v	v4, (s1)
	#NO_APP
	addi	s1, a7, 128
	#APP
	vse32.v	v6, (s1)
	#NO_APP
	addi	s1, t1, 128
	#APP
	vse32.v	v8, (s1)
	#NO_APP
	addi	s1, s3, 128
	#APP
	vse32.v	v10, (s1)
	#NO_APP
	addi	s1, s4, 128
	#APP
	vse32.v	v12, (s1)
	#NO_APP
	addi	s1, s5, 128
	#APP
	vse32.v	v14, (s1)
	#NO_APP
	addi	s1, s6, 128
	#APP
	vse32.v	v16, (s1)
	#NO_APP
	addi	s1, a4, 128
	#APP
	vse32.v	v18, (s1)
	#NO_APP
	addi	a0, s7, 256
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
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
	vadd.vx	v8, v8, a2
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(t5)
	addi	a0, s11, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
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
	ld	s7, 264(sp)                     # 8-byte Folded Reload
	flw	ft6, 0(s7)
	addi	a0, ra, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v4, v2, v1
	#NO_APP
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
	flw	ft6, 0(t4)
	addi	a0, s10, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v2, v1
	#NO_APP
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
	ld	s10, 272(sp)                    # 8-byte Folded Reload
	flw	ft6, 0(s10)
	addi	a0, s9, 256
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
	vadd.vx	v12, v12, a2
	vsll.vi	v12, v12, 23
	vfmul.vv	v2, v11, v12
	#NO_APP
	ld	a1, 280(sp)                     # 8-byte Folded Reload
	flw	ft6, 0(a1)
	addi	a0, s8, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v2, v1
	#NO_APP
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
	ld	t6, 288(sp)                     # 8-byte Folded Reload
	flw	ft6, 0(t6)
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v2, v1
	#NO_APP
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
	ld	s8, 296(sp)                     # 8-byte Folded Reload
	flw	ft6, 0(s8)
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v2, v1
	#NO_APP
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
	ld	s9, 304(sp)                     # 8-byte Folded Reload
	flw	ft6, 0(s9)
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v2, v1
	#NO_APP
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
	ld	ra, 312(sp)                     # 8-byte Folded Reload
	flw	ft6, 0(ra)
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v2, v1
	#NO_APP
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
	ld	s1, 320(sp)                     # 8-byte Folded Reload
	flw	ft6, 0(s1)
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 256
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v12, v2, v1
	#NO_APP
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
	ld	s11, 144(sp)                    # 8-byte Folded Reload
	flw	ft6, 0(s11)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v2, v1
	#NO_APP
	addi	a0, s0, 256
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a5, 256
	#APP
	vse32.v	v4, (a0)
	#NO_APP
	addi	a0, t0, 256
	#APP
	vse32.v	v5, (a0)
	#NO_APP
	addi	a0, a3, 256
	#APP
	vse32.v	v6, (a0)
	#NO_APP
	addi	a0, a7, 256
	#APP
	vse32.v	v7, (a0)
	#NO_APP
	addi	a0, t1, 256
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	addi	a0, s3, 256
	#APP
	vse32.v	v9, (a0)
	#NO_APP
	addi	a0, s4, 256
	#APP
	vse32.v	v10, (a0)
	#NO_APP
	addi	a0, s5, 256
	#APP
	vse32.v	v11, (a0)
	#NO_APP
	addi	a0, s6, 256
	#APP
	vse32.v	v12, (a0)
	#NO_APP
	addi	a0, a4, 256
	#APP
	vse32.v	v13, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a0, 152(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(t5)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	ld	a0, 232(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(s7)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v4, v2, v1
	#NO_APP
	ld	a0, 224(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(t4)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v5, v2, v1
	#NO_APP
	ld	a0, 216(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(s10)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v6, v2, v1
	#NO_APP
	ld	a0, 208(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(a1)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v7, v2, v1
	#NO_APP
	ld	a0, 200(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(t6)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v8, v2, v1
	#NO_APP
	ld	a0, 192(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(s8)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v9, v2, v1
	#NO_APP
	ld	a0, 184(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(s9)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v10, v2, v1
	#NO_APP
	ld	a0, 176(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(ra)
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v11, v2, v1
	#NO_APP
	ld	a0, 168(sp)                     # 8-byte Folded Reload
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
	ld	a0, 160(sp)                     # 8-byte Folded Reload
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
	flw	ft6, 0(s11)
	addi	a0, s0, 384
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v13, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a0, a5, 384
	#APP
	vse32.v	v4, (a0)
	#NO_APP
	addi	a0, t0, 384
	#APP
	vse32.v	v5, (a0)
	#NO_APP
	addi	a0, a3, 384
	#APP
	vse32.v	v6, (a0)
	#NO_APP
	addi	a0, a7, 384
	#APP
	vse32.v	v7, (a0)
	#NO_APP
	addi	a0, t1, 384
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	addi	a0, s3, 384
	#APP
	vse32.v	v9, (a0)
	#NO_APP
	addi	a0, s4, 384
	#APP
	vse32.v	v10, (a0)
	#NO_APP
	addi	a0, s5, 384
	#APP
	vse32.v	v11, (a0)
	#NO_APP
	addi	a0, s6, 384
	#APP
	vse32.v	v12, (a0)
	#NO_APP
	addi	a0, a4, 384
	#APP
	vse32.v	v13, (a0)
	#NO_APP
	addi	a1, s2, 11
	ld	s0, 256(sp)                     # 8-byte Folded Reload
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	add	s0, s0, a0
	ld	a4, 16(sp)                      # 8-byte Folded Reload
	li	a0, 11
	bgeu	s2, a0, .LBB0_4
	j	.LBB0_1
.LBB0_4:
	li	s0, 0
	addi	a2, a4, 88
	li	t1, 32
	lui	t2, 2
	lui	t6, 260096
	lui	a7, 258840
	lui	t0, 258048
	li	t4, 127
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	sw	zero, 0(a2)
	add	a1, a6, s0
	addiw	t5, t2, 608
	fmv.w.x	ft3, t6
	fmv.w.x	ft4, a7
	fmv.w.x	ft5, t0
	addiw	a5, t2, 736
	addiw	s3, t2, 864
	addiw	s2, t2, 992
	#APP
	vsetvli	zero, t1, e32, m1, ta, ma
	#NO_APP
	add	a3, a1, t5
	flw	ft6, 0(a2)
	add	a0, a1, a5
	add	s1, a1, s3
	add	a1, a1, s2
	#APP
	vfmv.s.f	v31, ft6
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
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	#APP
	vfredosum.vs	v31, v2, v31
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
	fsw	ft6, 0(a2)
	#APP
	vsetvli	zero, t1, e32, m1, ta, ma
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
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a2)
	add	a3, t3, s0
	add	t5, t5, a3
	add	a5, a5, a3
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vle32.v	v2, (a0)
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
	vse32.v	v3, (t5)
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	#APP
	vsetvli	zero, t1, e32, m1, ta, ma
	#NO_APP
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
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft6, 0(a2)
	add	a0, a3, s3
	#APP
	vfmv.v.f	v1, ft6
	#NO_APP
	#APP
	vfdiv.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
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
	vadd.vx	v8, v8, t4
	vsll.vi	v8, v8, 23
	vfmul.vv	v2, v7, v8
	#NO_APP
	flw	ft3, 0(a2)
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
	addi	a2, a2, 4
	addi	a0, a4, 128
	addi	s0, s0, 400
	bne	a2, a0, .LBB0_5
# %bb.6:
	ld	ra, 424(sp)                     # 8-byte Folded Reload
	ld	s0, 416(sp)                     # 8-byte Folded Reload
	ld	s1, 408(sp)                     # 8-byte Folded Reload
	ld	s2, 400(sp)                     # 8-byte Folded Reload
	ld	s3, 392(sp)                     # 8-byte Folded Reload
	ld	s4, 384(sp)                     # 8-byte Folded Reload
	ld	s5, 376(sp)                     # 8-byte Folded Reload
	ld	s6, 368(sp)                     # 8-byte Folded Reload
	ld	s7, 360(sp)                     # 8-byte Folded Reload
	ld	s8, 352(sp)                     # 8-byte Folded Reload
	ld	s9, 344(sp)                     # 8-byte Folded Reload
	ld	s10, 336(sp)                    # 8-byte Folded Reload
	ld	s11, 328(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 432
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
