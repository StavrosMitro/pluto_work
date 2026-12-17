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
	addi	sp, sp, -112
	sd	ra, 104(sp)                     # 8-byte Folded Spill
	sd	s0, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	sd	s2, 80(sp)                      # 8-byte Folded Spill
	sd	s3, 72(sp)                      # 8-byte Folded Spill
	sd	s4, 64(sp)                      # 8-byte Folded Spill
	sd	s5, 56(sp)                      # 8-byte Folded Spill
	sd	s6, 48(sp)                      # 8-byte Folded Spill
	sd	s7, 40(sp)                      # 8-byte Folded Spill
	sd	s8, 32(sp)                      # 8-byte Folded Spill
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	sd	s10, 16(sp)                     # 8-byte Folded Spill
	sd	s11, 8(sp)                      # 8-byte Folded Spill
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a0, -16
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(DXnorm)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(bn_gamma)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi1)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(DY)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi2)
	li	a4, 496
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a0, a0, 16
	addi	a1, a1, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	bltu	a0, a4, .LBB0_1
# %bb.2:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, zero
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(DB)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi3)
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	addi	a1, a0, 64
	addi	a2, a0, 128
	addi	a3, a0, 192
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 320
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 384
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 448
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 576
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 640
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 704
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 832
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 896
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 960
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1088
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1216
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1344
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1408
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1472
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1600
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1664
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1728
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1856
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1920
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1984
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a1, -16
.Lpcrel_hi4:
	auipc	a2, %pcrel_hi(DY)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi4)
	li	a3, 496
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a1, a1, 16
	addi	a0, a0, 64
	addi	a2, a2, 64
	bltu	a1, a3, .LBB0_3
# %bb.4:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(DG)
	li	a1, -16
.Lpcrel_hi6:
	auipc	a2, %pcrel_hi(DY)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi5)
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	addi	a3, a0, 64
	addi	a4, a0, 128
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 192
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 320
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 384
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 448
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 576
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 640
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 704
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 832
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 896
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 960
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1088
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1216
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1344
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1408
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1472
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1600
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1664
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1728
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1856
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1920
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1984
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi6)
.Lpcrel_hi7:
	auipc	a3, %pcrel_hi(Xnorm)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi7)
	li	a4, 496
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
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
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a1, a1, 16
	addi	a0, a0, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	bltu	a1, a4, .LBB0_5
# %bb.6:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi8:
	auipc	a0, %pcrel_hi(S2)
	li	a1, -16
.Lpcrel_hi9:
	auipc	a2, %pcrel_hi(Xnorm)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi8)
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	addi	a3, a0, 64
	addi	a4, a0, 128
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 192
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 320
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 384
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 448
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 576
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 640
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 704
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 832
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 896
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 960
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1088
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1216
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1344
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1408
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1472
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1600
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1664
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1728
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1856
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, 1920
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1984
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi9)
.Lpcrel_hi10:
	auipc	a3, %pcrel_hi(DXnorm)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi10)
	li	a4, 496
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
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
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	addi	a1, a1, 16
	addi	a0, a0, 64
	addi	a2, a2, 64
	addi	a3, a3, 64
	bltu	a1, a4, .LBB0_7
# %bb.8:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(S1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi11)
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	addi	a1, a0, 64
	addi	a2, a0, 128
	addi	a3, a0, 192
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 320
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 384
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 448
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 576
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 640
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 704
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 832
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 896
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 960
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1088
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1216
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1344
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1408
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1472
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1600
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1664
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1728
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 1856
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1920
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a0, 1984
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a1, -16
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(DXnorm)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi12)
	li	a3, 496
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a1, a1, 16
	addi	a0, a0, 64
	addi	a2, a2, 64
	bltu	a1, a3, .LBB0_9
# %bb.10:
	li	a0, 0
.Lpcrel_hi13:
	auipc	a7, %pcrel_hi(DB)
.Lpcrel_hi14:
	auipc	a1, %pcrel_hi(DG)
.Lpcrel_hi15:
	auipc	a3, %pcrel_hi(S2)
.Lpcrel_hi16:
	auipc	a4, %pcrel_hi(S1)
.Lpcrel_hi17:
	auipc	a5, %pcrel_hi(bn_gamma)
.Lpcrel_hi18:
	auipc	s1, %pcrel_hi(DY)
	li	a6, 1
.Lpcrel_hi19:
	auipc	s0, %pcrel_hi(Xnorm)
.Lpcrel_hi20:
	auipc	a2, %pcrel_hi(DXnorm)
	li	t0, 17
	addi	s9, a7, %pcrel_lo(.Lpcrel_hi13)
	addi	s8, a1, %pcrel_lo(.Lpcrel_hi14)
	addi	s7, a3, %pcrel_lo(.Lpcrel_hi15)
	addi	s5, a4, %pcrel_lo(.Lpcrel_hi16)
	addi	s10, a5, %pcrel_lo(.Lpcrel_hi17)
	addi	s6, s1, %pcrel_lo(.Lpcrel_hi18)
	slli	a1, a6, 11
	addi	s3, s0, %pcrel_lo(.Lpcrel_hi19)
	addi	s4, a2, %pcrel_lo(.Lpcrel_hi20)
	slli	a6, t0, 11
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	add	a7, s9, a0
	flw	fa5, 0(a7)
	add	t0, s8, a0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(t0)
	add	t2, s7, a0
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 0(t2)
	add	t1, s5, a0
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 0(t1)
	add	s1, s10, a0
	add	a3, s6, a0
	add	s0, a3, a1
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (s0), a1
	#NO_APP
	flw	fa5, 0(s1)
	add	a2, s3, a0
	add	a5, s4, a0
	add	s0, a2, a1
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
	vlse32.v	v2, (s0), a1
	#NO_APP
	add	a4, a5, a1
	add	a3, a3, a6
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
	vsse32.v	v3, (a4), a1
	#NO_APP
	#APP
	vsetivli	zero, 14, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a3), a1
	#NO_APP
	flw	fa5, 0(s1)
	add	a2, a2, a6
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
	vlse32.v	v2, (a2), a1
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
	add	a5, a5, a6
	#APP
	vsse32.v	v3, (a5), a1
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a7)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	fsw	fa5, 0(t0)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	fsw	fa5, 0(t2)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a0, a0, 4
	fsw	fa5, 0(t1)
	bne	a0, a1, .LBB0_11
# %bb.12:
.Lpcrel_hi21:
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi22:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi23:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi21)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi22)
	ld	s2, %pcrel_lo(.Lpcrel_hi23)(a2)
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 4(sp)                      # 4-byte Folded Spill
	addi	s11, s0, 2047
	addi	s11, s11, 1
.LBB0_13:                               # =>This Inner Loop Header: Depth=1
	lw	a0, 0(s1)
	call	__extendsfdf2
	mv	a1, s2
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_15
# %bb.14:                               #   in Loop: Header=BB0_13 Depth=1
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	addi	s1, s1, 4
	bne	s0, s11, .LBB0_13
	j	.LBB0_16
.LBB0_15:                               #   in Loop: Header=BB0_13 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	flw	fa4, 4(sp)                      # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	addi	s1, s1, 4
	bne	s0, s11, .LBB0_13
.LBB0_16:
	li	a0, 31
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a1, a0, 11
	add	a0, s4, a1
	add	a1, a1, s6
	li	a2, -16
	li	a3, 496
.LBB0_17:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a2, a2, 16
	addi	a0, a0, 64
	addi	s10, s10, 64
	addi	a1, a1, 64
	bltu	a2, a3, .LBB0_17
# %bb.18:
	li	a0, 31
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a0, a0, 11
	add	a0, a0, s6
	li	a1, -16
	li	a2, 496
.LBB0_19:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s9)
	#NO_APP
	addi	a1, a1, 16
	addi	s9, s9, 64
	addi	a0, a0, 64
	bltu	a1, a2, .LBB0_19
# %bb.20:
	li	a0, 31
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a0, a0, 11
	add	s6, s6, a0
	add	a0, a0, s3
	li	a1, -16
	li	a2, 496
.LBB0_21:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s8)
	#NO_APP
	addi	a1, a1, 16
	addi	s8, s8, 64
	addi	s6, s6, 64
	addi	a0, a0, 64
	bltu	a1, a2, .LBB0_21
# %bb.22:
	li	a0, 31
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a1, a0, 11
	add	a0, s3, a1
	add	a1, a1, s4
	li	a2, -16
	li	a3, 496
.LBB0_23:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s7)
	#NO_APP
	addi	a2, a2, 16
	addi	s7, s7, 64
	addi	a0, a0, 64
	addi	a1, a1, 64
	bltu	a2, a3, .LBB0_23
# %bb.24:
	li	a0, 31
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a0, a0, 11
	add	a0, a0, s4
	li	a1, -16
	li	a2, 496
.LBB0_25:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s5)
	#NO_APP
	addi	a1, a1, 16
	addi	s5, s5, 64
	addi	a0, a0, 64
	bltu	a1, a2, .LBB0_25
# %bb.26:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi24:
	auipc	a0, %pcrel_hi(S2)
.Lpcrel_hi25:
	auipc	a1, %pcrel_hi(S1)
.Lpcrel_hi26:
	auipc	a2, %pcrel_hi(invstd)
.Lpcrel_hi27:
	auipc	a3, %pcrel_hi(DX)
	li	a4, 1
	lui	a5, 270336
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi24)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi25)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi26)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi27)
	slli	a4, a4, 11
	fmv.w.x	fa5, a5
	lui	s0, 8
	add	s1, a0, a4
.LBB0_27:                               # =>This Inner Loop Header: Depth=1
	flw	fa4, 0(a2)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s4), a4
	#NO_APP
	flw	fa4, 0(a1)
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s3), a4
	#NO_APP
	flw	fa4, 0(a0)
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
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
	vsse32.v	v2, (a3), a4
	#NO_APP
	flw	fa4, 0(a2)
	add	a5, s4, s0
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (a5), a4
	#NO_APP
	flw	fa4, 0(a1)
	add	a5, s3, s0
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (a5), a4
	#NO_APP
	flw	fa4, 0(a0)
	add	a5, a3, s0
	addi	a1, a1, 4
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v5, fa4
	#NO_APP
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
	vsse32.v	v2, (a5), a4
	#NO_APP
	addi	a2, a2, 4
	addi	s4, s4, 4
	addi	s3, s3, 4
	addi	a3, a3, 4
	bne	a0, s1, .LBB0_27
# %bb.28:
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	ld	s0, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	ld	s2, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 72(sp)                      # 8-byte Folded Reload
	ld	s4, 64(sp)                      # 8-byte Folded Reload
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	ld	s10, 16(sp)                     # 8-byte Folded Reload
	ld	s11, 8(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 112
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	65536
	.size	DY, 65536

	.type	bn_gamma,@object                # @bn_gamma
	.section	.bss.bn_gamma,"aw",@nobits
	.globl	bn_gamma
	.p2align	2, 0x0
bn_gamma:
	.zero	2048
	.size	bn_gamma, 2048

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	65536
	.size	DXnorm, 65536

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	2048
	.size	DB, 2048

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	2048
	.size	DG, 2048

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	2048
	.size	S1, 2048

	.type	bn_var,@object                  # @bn_var
	.section	.bss.bn_var,"aw",@nobits
	.globl	bn_var
	.p2align	2, 0x0
bn_var:
	.zero	2048
	.size	bn_var, 2048

	.type	invstd,@object                  # @invstd
	.section	.bss.invstd,"aw",@nobits
	.globl	invstd
	.p2align	2, 0x0
invstd:
	.zero	2048
	.size	invstd, 2048

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	65536
	.size	DX, 65536

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	65536
	.size	I, 65536

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	65536
	.size	Y, 65536

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	2048
	.size	bn_beta, 2048

	.type	bn_mean,@object                 # @bn_mean
	.section	.bss.bn_mean,"aw",@nobits
	.globl	bn_mean
	.p2align	2, 0x0
bn_mean:
	.zero	2048
	.size	bn_mean, 2048

	.type	running_mean,@object            # @running_mean
	.section	.bss.running_mean,"aw",@nobits
	.globl	running_mean
	.p2align	2, 0x0
running_mean:
	.zero	2048
	.size	running_mean, 2048

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	2048
	.size	running_var, 2048

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	2048
	.size	bn_sum, 2048

	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	2048
	.size	bn_sqsum, 2048

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym DY
	.addrsig_sym bn_gamma
	.addrsig_sym DXnorm
	.addrsig_sym DB
	.addrsig_sym DG
	.addrsig_sym Xnorm
	.addrsig_sym S2
	.addrsig_sym S1
	.addrsig_sym DX
