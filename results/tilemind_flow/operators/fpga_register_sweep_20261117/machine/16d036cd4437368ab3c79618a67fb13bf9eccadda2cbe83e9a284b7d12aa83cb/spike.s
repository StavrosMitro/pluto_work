	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f842108                      # float 1.03225803
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -128
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	s2, 96(sp)                      # 8-byte Folded Spill
	sd	s3, 88(sp)                      # 8-byte Folded Spill
	sd	s4, 80(sp)                      # 8-byte Folded Spill
	sd	s5, 72(sp)                      # 8-byte Folded Spill
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	sd	s9, 40(sp)                      # 8-byte Folded Spill
	sd	s10, 32(sp)                     # 8-byte Folded Spill
	sd	s11, 24(sp)                     # 8-byte Folded Spill
	fsd	fs0, 16(sp)                     # 8-byte Folded Spill
	fsd	fs1, 8(sp)                      # 8-byte Folded Spill
	fsd	fs2, 0(sp)                      # 8-byte Folded Spill
	li	a1, 32
	fmv.w.x	fa5, zero
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(bn_sqsum)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(bn_sum)
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
	#NO_APP
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s1, a2, %pcrel_lo(.Lpcrel_hi1)
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, a0, 128
	addi	a4, a0, 256
	addi	a5, a0, 384
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 512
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
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 896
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
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1280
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
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, a0, 1664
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
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a0, 1920
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 128
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 256
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 384
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 512
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 640
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 768
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 896
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1024
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1152
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 1280
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1408
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1536
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 1664
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, s1, 1792
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, s1, 1920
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
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(I)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi2)
	li	a4, 1
	slli	a4, a4, 11
	mv	a5, s1
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a3), a4
	#NO_APP
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a5)
	addi	a5, a5, 4
	add	a2, s1, a4
	addi	a3, a3, 4
	bne	a5, a2, .LBB0_1
# %bb.2:
	li	s8, 32
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(bn_sum)
	lui	a6, 249856
.Lpcrel_hi4:
	auipc	a5, %pcrel_hi(bn_mean)
.Lpcrel_hi5:
	auipc	s1, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(running_mean)
.Lpcrel_hi7:
	auipc	t4, %pcrel_hi(.LCPI0_1)
	#APP
	vsetvli	zero, s8, e32, m1, ta, ma
	#NO_APP
	addi	a4, a2, %pcrel_lo(.Lpcrel_hi3)
	fmv.w.x	fa5, a6
	addi	a2, a5, %pcrel_lo(.Lpcrel_hi4)
	flw	fs0, %pcrel_lo(.Lpcrel_hi5)(s1)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi6)
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	s0, a4, 128
	addi	s7, a2, 128
	addi	a5, a4, 256
	addi	s6, a2, 256
	addi	s1, a4, 384
	addi	s5, a2, 384
	addi	a1, a4, 512
	addi	s4, a2, 512
	addi	t0, a4, 640
	addi	s3, a2, 640
	addi	t1, a4, 768
	addi	s2, a2, 768
	addi	t2, a4, 896
	addi	t6, a2, 896
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, a4, 1024
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s7)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a6, a2, 1024
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s6)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a5, a4, 1152
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s5)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a7, a2, 1152
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	a1, a4, 1280
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s3)
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	t0, a2, 1280
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s2)
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	addi	s1, a4, 1408
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t6)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	t1, a2, 1408
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a4, 1536
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	t2, a2, 1536
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t0)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a1, a4, 1664
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	t3, a2, 1664
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t2)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a4, 1792
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	t5, a2, 1792
	addi	a1, a4, 1920
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t5)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	flw	fs1, %pcrel_lo(.Lpcrel_hi7)(t4)
	addi	t4, a2, 1920
	addi	a1, a3, 128
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vsetvli	zero, s8, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	addi	a4, a3, 256
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 384
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	addi	s0, a3, 512
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a3, 640
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	addi	a5, a3, 768
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	s5, a3, 896
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	s4, a3, 1024
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s0)
	#NO_APP
	addi	s6, a3, 1152
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	addi	s3, a3, 1280
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	addi	a4, a3, 1408
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	addi	s0, a3, 1536
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	addi	a5, a3, 1664
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	addi	s1, a3, 1792
	addi	a3, a3, 1920
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t1)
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
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(I)
	addi	a3, a1, %pcrel_lo(.Lpcrel_hi8)
	li	a4, 1
	slli	a4, a4, 11
	mv	a5, a2
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	#APP
	vsetvli	zero, s8, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a3), a4
	#NO_APP
	flw	fa5, 0(a5)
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
	vfmv.f.s	fa5, v31
	#NO_APP
	add	a1, a2, a4
	addi	a3, a3, 4
	addi	a5, a5, 4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	bne	a5, a1, .LBB0_3
# %bb.4:
	li	a0, 32
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(bn_sqsum)
	lui	a2, 249856
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi10:
	auipc	a3, %pcrel_hi(bn_var)
	addi	a0, a1, %pcrel_lo(.Lpcrel_hi9)
	fmv.w.x	fa5, a2
	addi	s0, a3, %pcrel_lo(.Lpcrel_hi10)
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a1, a0, 128
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 128
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 256
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 256
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 384
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 384
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 512
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 512
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 640
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 640
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 768
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 768
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 896
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 896
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1024
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1152
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1152
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1280
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1280
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1408
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1408
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1536
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1536
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1664
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1664
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, a0, 1792
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, s0, 1792
	addi	a0, a0, 1920
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a1, s0, 1920
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(invstd)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi11)
	lui	a0, 260096
	fmv.w.x	fs2, a0
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa5, 0(s0)
.Lpcrel_hi12:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fa4, %pcrel_lo(.Lpcrel_hi12)(a0)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fa4
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_7
.LBB0_6:                                #   in Loop: Header=BB0_5 Depth=1
	fdiv.s	fa5, fs2, fa0
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(invstd)
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi13)
	addi	a1, a0, 2047
	addi	a1, a1, 1
	addi	s0, s0, 4
	bne	s1, a1, .LBB0_5
	j	.LBB0_8
.LBB0_7:                                #   in Loop: Header=BB0_5 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	j	.LBB0_6
.LBB0_8:
.Lpcrel_hi14:
	auipc	a7, %pcrel_hi(I)
.Lpcrel_hi15:
	auipc	a2, %pcrel_hi(bn_mean)
.Lpcrel_hi16:
	auipc	a3, %pcrel_hi(Xnorm)
	addi	s6, a0, 128
	addi	t6, a0, 256
	addi	s3, a0, 384
	addi	s4, a0, 512
	addi	t5, a0, 640
	addi	t4, a0, 768
	addi	s2, a0, 896
	addi	s5, a0, 1024
	addi	s10, a0, 1152
	addi	s11, a0, 1280
	addi	ra, a0, 1408
	addi	s0, a0, 1536
	addi	s1, a0, 1664
	addi	a6, a0, 1792
	addi	t0, a0, 1920
.Lpcrel_hi17:
	auipc	a4, %pcrel_hi(bn_gamma)
.Lpcrel_hi18:
	auipc	a5, %pcrel_hi(bn_beta)
.Lpcrel_hi19:
	auipc	a1, %pcrel_hi(Y)
	li	t3, 32
	#APP
	vsetvli	zero, t3, e32, m1, ta, ma
	#NO_APP
	addi	a7, a7, %pcrel_lo(.Lpcrel_hi14)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi15)
	addi	t2, a3, %pcrel_lo(.Lpcrel_hi16)
	addi	a3, a4, %pcrel_lo(.Lpcrel_hi17)
	addi	a4, a5, %pcrel_lo(.Lpcrel_hi18)
	addi	t1, a1, %pcrel_lo(.Lpcrel_hi19)
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a1, a7, 128
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t2)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 128
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s9, t2, 128
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	addi	a1, a7, 256
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s9)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 256
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s8, t2, 256
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	addi	a1, a7, 384
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s8)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 384
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s7, t2, 384
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	addi	a1, a7, 512
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s7)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 512
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s6, t2, 512
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	addi	a1, a7, 640
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s6)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 640
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s4, t2, 640
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	addi	a1, a7, 768
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 768
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s3, t2, 768
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	addi	a1, a7, 896
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s3)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 896
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	t6, t2, 896
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	addi	a1, a7, 1024
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t6)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 1024
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	t5, t2, 1024
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	addi	a1, a7, 1152
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t5)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 1152
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	t4, t2, 1152
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	addi	a1, a7, 1280
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t4)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a2, 1280
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, t2, 1280
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	addi	a5, a7, 1408
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1408
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	addi	s11, t2, 1408
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	addi	a5, a7, 1536
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s11)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1536
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	addi	s10, t2, 1536
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a5, a7, 1664
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s10)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1664
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	addi	ra, t2, 1664
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a5, a7, 1792
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (ra)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1792
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	addi	s2, t2, 1792
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	a5, a7, 1920
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s2)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a2, 1920
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	addi	s5, t2, 1920
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	a5, a3, 128
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s5)
	#NO_APP
	#APP
	vsetvli	zero, t3, e32, m1, ta, ma
	#NO_APP
	li	t3, 32
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	li	s0, -32
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	addi	a5, a4, 128
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t1, 128
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a5, a3, 256
	#APP
	vle32.v	v1, (a5)
	#NO_APP
.Lpcrel_hi20:
	auipc	a6, %pcrel_hi(bn_var)
	#APP
	vle32.v	v2, (s8)
	#NO_APP
	addi	a5, a4, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t1, 256
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a5, a3, 384
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a4, 384
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	addi	s1, t1, 384
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, a3, 512
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	s1, a4, 512
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t1, 512
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	addi	t0, a3, 640
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, a4, 640
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a5, t1, 640
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	t0, a3, 768
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	s4, a4, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, t1, 768
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a5, a3, 896
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	t0, a4, 896
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	addi	s3, t1, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	addi	s4, a3, 1024
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	s1, a4, 1024
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a5, t1, 1024
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	addi	t6, a3, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	t0, a4, 1152
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s3)
	#NO_APP
	addi	s3, t1, 1152
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	addi	s4, a3, 1280
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	addi	t5, a4, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s1, t1, 1280
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	addi	a5, a3, 1408
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	addi	t6, a4, 1408
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	addi	t4, t1, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	t0, a3, 1536
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s3)
	#NO_APP
	addi	s3, a4, 1536
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	addi	s4, t1, 1536
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s6, a3, 1664
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	addi	t5, a4, 1664
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	s8, t1, 1664
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	s9, a3, 1792
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	addi	s7, a4, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	addi	t6, t1, 1792
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t4)
	#NO_APP
	addi	s1, a3, 1920
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	a1, a4, 1920
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	addi	a5, t1, 1920
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (s8)
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (t6)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	#APP
	vsetvli	zero, t3, e32, m1, ta, ma
	#NO_APP
	addi	s1, a6, %pcrel_lo(.Lpcrel_hi20)
.Lpcrel_hi21:
	auipc	a1, %pcrel_hi(running_var)
	addi	a5, a1, %pcrel_lo(.Lpcrel_hi21)
	li	a6, 480
.Lpcrel_hi22:
	auipc	a1, %pcrel_hi(.LCPI0_3)
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi22)(a1)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vfmv.v.f	v1, fs1
	#NO_APP
	#APP
	vle32.v	v2, (s1)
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
	vse32.v	v1, (a5)
	#NO_APP
	addi	s0, s0, 32
	addi	s1, s1, 128
	addi	a5, a5, 128
	bltu	s0, a6, .LBB0_9
# %bb.10:
	li	s1, 1
	#APP
	vsetivli	zero, 31, e32, m1, ta, ma
	#NO_APP
	slli	s1, s1, 11
	add	a5, t1, s1
	add	a1, t2, s1
	add	a7, a7, s1
	add	s0, a4, s1
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	#APP
	vlse32.v	v1, (a7), s1
	#NO_APP
	flw	fa5, 0(a2)
	addi	a2, a2, 4
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a0)
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	flw	fa5, 0(a3)
	addi	a3, a3, 4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa5, 0(a4)
	addi	a4, a4, 4
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vfadd.vv	v4, v3, v1
	#NO_APP
	#APP
	vsse32.v	v2, (a1), s1
	#NO_APP
	#APP
	vsse32.v	v4, (a5), s1
	#NO_APP
	addi	a5, a5, 4
	addi	a1, a1, 4
	addi	a7, a7, 4
	bne	a4, s0, .LBB0_11
# %bb.12:
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	ld	s2, 96(sp)                      # 8-byte Folded Reload
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	ld	s4, 80(sp)                      # 8-byte Folded Reload
	ld	s5, 72(sp)                      # 8-byte Folded Reload
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	ld	s9, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	fld	fs0, 16(sp)                     # 8-byte Folded Reload
	fld	fs1, 8(sp)                      # 8-byte Folded Reload
	fld	fs2, 0(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 128
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	bn_sqsum,@object                # @bn_sqsum
	.section	.bss.bn_sqsum,"aw",@nobits
	.globl	bn_sqsum
	.p2align	2, 0x0
bn_sqsum:
	.zero	2048
	.size	bn_sqsum, 2048

	.type	bn_sum,@object                  # @bn_sum
	.section	.bss.bn_sum,"aw",@nobits
	.globl	bn_sum
	.p2align	2, 0x0
bn_sum:
	.zero	2048
	.size	bn_sum, 2048

	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	65536
	.size	I, 65536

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

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

	.type	bn_gamma,@object                # @bn_gamma
	.section	.bss.bn_gamma,"aw",@nobits
	.globl	bn_gamma
	.p2align	2, 0x0
bn_gamma:
	.zero	2048
	.size	bn_gamma, 2048

	.type	bn_beta,@object                 # @bn_beta
	.section	.bss.bn_beta,"aw",@nobits
	.globl	bn_beta
	.p2align	2, 0x0
bn_beta:
	.zero	2048
	.size	bn_beta, 2048

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	65536
	.size	Y, 65536

	.type	running_var,@object             # @running_var
	.section	.bss.running_var,"aw",@nobits
	.globl	running_var
	.p2align	2, 0x0
running_var:
	.zero	2048
	.size	running_var, 2048

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	65536
	.size	DY, 65536

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	65536
	.size	DX, 65536

	.type	DXnorm,@object                  # @DXnorm
	.section	.bss.DXnorm,"aw",@nobits
	.globl	DXnorm
	.p2align	2, 0x0
DXnorm:
	.zero	65536
	.size	DXnorm, 65536

	.type	DG,@object                      # @DG
	.section	.bss.DG,"aw",@nobits
	.globl	DG
	.p2align	2, 0x0
DG:
	.zero	2048
	.size	DG, 2048

	.type	DB,@object                      # @DB
	.section	.bss.DB,"aw",@nobits
	.globl	DB
	.p2align	2, 0x0
DB:
	.zero	2048
	.size	DB, 2048

	.type	S1,@object                      # @S1
	.section	.bss.S1,"aw",@nobits
	.globl	S1
	.p2align	2, 0x0
S1:
	.zero	2048
	.size	S1, 2048

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym bn_sqsum
	.addrsig_sym bn_sum
	.addrsig_sym I
	.addrsig_sym bn_mean
	.addrsig_sym running_mean
	.addrsig_sym bn_var
	.addrsig_sym invstd
	.addrsig_sym Xnorm
	.addrsig_sym bn_gamma
	.addrsig_sym bn_beta
	.addrsig_sym Y
	.addrsig_sym running_var
