	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -144
	sd	ra, 136(sp)                     # 8-byte Folded Spill
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	sd	s1, 120(sp)                     # 8-byte Folded Spill
	sd	s2, 112(sp)                     # 8-byte Folded Spill
	sd	s3, 104(sp)                     # 8-byte Folded Spill
	sd	s4, 96(sp)                      # 8-byte Folded Spill
	sd	s5, 88(sp)                      # 8-byte Folded Spill
	sd	s6, 80(sp)                      # 8-byte Folded Spill
	sd	s7, 72(sp)                      # 8-byte Folded Spill
	sd	s8, 64(sp)                      # 8-byte Folded Spill
	sd	s9, 56(sp)                      # 8-byte Folded Spill
	sd	s10, 48(sp)                     # 8-byte Folded Spill
	sd	s11, 40(sp)                     # 8-byte Folded Spill
	fsd	fs0, 32(sp)                     # 8-byte Folded Spill
	fsd	fs1, 24(sp)                     # 8-byte Folded Spill
	li	s1, 64
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(bn_gamma)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(DXnorm)
	fmv.w.x	fa5, zero
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(DB)
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(DG)
.Lpcrel_hi5:
	auipc	a5, %pcrel_hi(Xnorm)
	#APP
	vsetvli	zero, s1, e32, m1, ta, ma
	#NO_APP
	addi	s10, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t0, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s7, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	t1, a3, %pcrel_lo(.Lpcrel_hi3)
	addi	t2, a4, %pcrel_lo(.Lpcrel_hi4)
	addi	s8, a5, %pcrel_lo(.Lpcrel_hi5)
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	addi	a6, s10, 256
	addi	a0, t0, 256
	addi	t5, s7, 256
	addi	a3, s10, 512
	addi	a4, t0, 512
	addi	t4, s7, 512
	addi	s1, s10, 768
	addi	a5, t0, 768
	addi	t3, s7, 768
	addi	a7, s10, 1024
	addi	s2, t0, 1024
	addi	s9, s7, 1024
	addi	s4, s10, 1280
	addi	s5, t0, 1280
	addi	a1, s7, 1280
	sd	a1, 0(sp)                       # 8-byte Folded Spill
	addi	s3, s10, 1536
	addi	s11, t0, 1536
	addi	a2, s7, 1536
	sd	a2, 8(sp)                       # 8-byte Folded Spill
	addi	t6, s10, 1792
	addi	ra, t0, 1792
	addi	s6, s7, 1792
	sd	s6, 16(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s7)
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, t1, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t5)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	addi	a4, t1, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	addi	s0, t1, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	addi	a5, t1, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s9)
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	addi	s5, t1, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	addi	s11, t1, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	addi	a1, t1, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s6)
	#NO_APP
	li	a2, 64
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (t1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a0)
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
	vse32.v	v1, (s0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s11)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	li	a2, 64
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	#APP
	vle32.v	v1, (a6)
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
	addi	s6, t2, 256
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	addi	s2, t2, 512
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	a4, t2, 768
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	addi	a0, t2, 1024
	#APP
	vle32.v	v1, (s4)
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
	addi	ra, t2, 1280
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s11)
	#NO_APP
	addi	s11, t2, 1536
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	s0, t2, 1792
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (t2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s2)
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
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (ra)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s11)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s0)
	#NO_APP
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t2)
	#NO_APP
	addi	s5, s8, 256
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s6)
	#NO_APP
	addi	s6, s8, 512
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
.Lpcrel_hi6:
	auipc	a1, %pcrel_hi(S2)
	addi	a5, a1, %pcrel_lo(.Lpcrel_hi6)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s2)
	#NO_APP
	addi	a6, s8, 768
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	s2, s8, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	addi	a1, s8, 1280
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	addi	s1, s8, 1536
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
	addi	a7, s8, 1792
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	a0, a5, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (ra)
	#NO_APP
	addi	a4, a5, 512
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	addi	ra, a5, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s11)
	#NO_APP
	addi	s11, a5, 1024
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	addi	s4, a5, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	addi	t6, a5, 1536
	li	a2, 64
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a0)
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
	vse32.v	v1, (ra)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s11)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (t6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s3, a5, 1792
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (s8)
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
	#APP
	vse32.v	v2, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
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
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (ra)
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(S1)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi7)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s11)
	#NO_APP
	addi	a6, a0, 256
	ld	s5, 0(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	s2, a0, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s4)
	#NO_APP
	addi	a4, a0, 768
	ld	s4, 8(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	s0, a0, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t6)
	#NO_APP
	addi	a1, a0, 1280
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	addi	a7, a0, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s3)
	#NO_APP
	addi	s1, a0, 1792
	li	a2, 64
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s2)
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
	vse32.v	v1, (s0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (a7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s7)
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
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s2)
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	li	s0, 1
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	slli	a3, s0, 11
	add	a4, s7, a3
	add	a1, s8, a3
	add	s1, s10, a3
	mv	a2, t0
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(t1)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(t2)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 0(a5)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 0(a0)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vsetivli	zero, 30, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	flw	fa5, 0(a2)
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
	vlse32.v	v2, (a1), a3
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
	vsse32.v	v3, (a4), a3
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t1)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	add	s0, t0, a3
	fsw	fa5, 0(t2)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	addi	s1, s1, 4
	addi	a2, a2, 4
	addi	a1, a1, 4
	fsw	fa5, 0(a5)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a4, a4, 4
	addi	t2, t2, 4
	addi	a5, a5, 4
	fsw	fa5, 0(a0)
	addi	a0, a0, 4
	addi	t1, t1, 4
	bne	a2, s0, .LBB0_1
# %bb.2:
.Lpcrel_hi8:
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi10:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi8)
	addi	s1, a1, %pcrel_lo(.Lpcrel_hi9)
	fld	fs0, %pcrel_lo(.Lpcrel_hi10)(a2)
	lui	a0, 260096
	fmv.w.x	fs1, a0
	addi	s2, s0, 2047
	addi	s2, s2, 1
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	flw	fa5, 0(s1)
	fcvt.d.s	fa5, fa5
	fadd.d	fa5, fa5, fs0
	fcvt.s.d	fa5, fa5
	fsqrt.s	fa0, fa5
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_5
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=1
	fdiv.s	fa5, fs1, fa0
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	addi	s1, s1, 4
	bne	s0, s2, .LBB0_3
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_3 Depth=1
	fmv.s	fa0, fa5
	call	sqrtf
	fdiv.s	fa5, fs1, fa0
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	addi	s1, s1, 4
	bne	s0, s2, .LBB0_3
.LBB0_6:
	li	a3, 64
	li	a5, 31
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(bn_gamma)
	lui	a1, 16
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(DB)
	#APP
	vsetvli	zero, a3, e32, m1, ta, ma
	#NO_APP
	slli	a5, a5, 11
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi11)
	addiw	a4, a1, -1792
	addiw	s11, a1, -1536
	addiw	t2, a1, -1280
	addiw	t3, a1, -1024
	addiw	s5, a1, -768
	addiw	t4, a1, -512
	addiw	s3, a1, -256
	addi	t0, a2, %pcrel_lo(.Lpcrel_hi12)
	add	a0, s10, a5
	add	t6, s7, a5
	add	a3, s10, a4
	addi	a6, s0, 256
	add	t5, s7, a4
	add	a1, s10, s11
	addi	a7, s0, 512
	add	s4, s7, s11
	sd	s4, 0(sp)                       # 8-byte Folded Spill
	add	s6, s10, t2
	addi	s2, s0, 768
	add	s1, s7, t2
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	add	t1, s10, t3
	addi	s9, s0, 1024
	add	a2, s7, t3
	sd	a2, 16(sp)                      # 8-byte Folded Spill
	add	ra, s10, s5
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t6)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	a6, s0, 1280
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
	vle32.v	v2, (a7)
	#NO_APP
	add	a7, s7, s5
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	add	s4, s10, t4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	addi	s9, s0, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	add	a6, s7, t4
	add	s2, s10, s3
	addi	s0, s0, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	add	s9, s7, s3
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, t0, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s9)
	#NO_APP
	li	s10, 64
	#APP
	vsetvli	zero, s10, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t0)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	s0, t0, 512
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	s0, t0, 768
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	s0, t0, 1024
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	s0, t0, 1280
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	s0, t0, 1536
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	s0, t0, 1792
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	add	a5, a5, s8
	#APP
	vsetvli	zero, s10, e32, m1, ta, ma
	#NO_APP
	li	t0, 64
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(DG)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi13)
	add	a4, a4, s8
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
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addi	a3, a0, 256
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	add	s11, s11, s8
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, a0, 512
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	add	s1, s8, t2
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	addi	a1, a0, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	add	s6, s8, t3
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	add	s5, s5, s8
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	addi	a1, a0, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	add	t1, s8, t4
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	a1, a0, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	add	s3, s3, s8
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	addi	a0, a0, 1792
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
	#APP
	vsetvli	zero, t0, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
.Lpcrel_hi14:
	auipc	a0, %pcrel_hi(S2)
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi14)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	addi	a0, s0, 256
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
	ld	a4, 0(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	addi	a0, s0, 512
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
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	a0, s0, 768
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
	ld	a2, 16(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	addi	a0, s0, 1024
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
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	addi	a0, s0, 1280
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
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a0, s0, 1536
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
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	addi	a0, s0, 1792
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
	#APP
	vsetvli	zero, t0, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
.Lpcrel_hi15:
	auipc	a0, %pcrel_hi(S1)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi15)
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
	vle32.v	v1, (t5)
	#NO_APP
	addi	a1, a0, 256
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a1, a0, 512
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a1, a0, 768
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	li	a4, 32
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a1, a0, 1280
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
.Lpcrel_hi16:
	auipc	a1, %pcrel_hi(DX)
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	a2, a0, 1536
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
.Lpcrel_hi17:
	auipc	a2, %pcrel_hi(invstd)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi16)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi17)
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	addi	a5, a0, 1792
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vsetvli	zero, a4, e32, m1, ta, ma
	#NO_APP
	li	a4, 1
	slli	a4, a4, 11
	lui	a5, 270336
	fmv.w.x	fa5, a5
	mv	a5, s0
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	flw	fa4, 0(a2)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s7), a4
	#NO_APP
	flw	fa4, 0(a0)
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s8), a4
	#NO_APP
	flw	fa4, 0(a5)
	addi	a5, a5, 4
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
	vsse32.v	v2, (a1), a4
	#NO_APP
	addi	a1, a1, 4
	addi	s8, s8, 4
	addi	s7, s7, 4
	add	a3, s0, a4
	addi	a2, a2, 4
	bne	a5, a3, .LBB0_7
# %bb.8:
	ld	ra, 136(sp)                     # 8-byte Folded Reload
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	ld	s2, 112(sp)                     # 8-byte Folded Reload
	ld	s3, 104(sp)                     # 8-byte Folded Reload
	ld	s4, 96(sp)                      # 8-byte Folded Reload
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	ld	s7, 72(sp)                      # 8-byte Folded Reload
	ld	s8, 64(sp)                      # 8-byte Folded Reload
	ld	s9, 56(sp)                      # 8-byte Folded Reload
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	ld	s11, 40(sp)                     # 8-byte Folded Reload
	fld	fs0, 32(sp)                     # 8-byte Folded Reload
	fld	fs1, 24(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 144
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
