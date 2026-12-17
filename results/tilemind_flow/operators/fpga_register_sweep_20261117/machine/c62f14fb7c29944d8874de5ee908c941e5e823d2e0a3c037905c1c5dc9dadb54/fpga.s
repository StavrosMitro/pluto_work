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
	addi	sp, sp, -240
	sd	ra, 232(sp)                     # 8-byte Folded Spill
	sd	s0, 224(sp)                     # 8-byte Folded Spill
	sd	s1, 216(sp)                     # 8-byte Folded Spill
	sd	s2, 208(sp)                     # 8-byte Folded Spill
	sd	s3, 200(sp)                     # 8-byte Folded Spill
	sd	s4, 192(sp)                     # 8-byte Folded Spill
	sd	s5, 184(sp)                     # 8-byte Folded Spill
	sd	s6, 176(sp)                     # 8-byte Folded Spill
	sd	s7, 168(sp)                     # 8-byte Folded Spill
	sd	s8, 160(sp)                     # 8-byte Folded Spill
	sd	s9, 152(sp)                     # 8-byte Folded Spill
	sd	s10, 144(sp)                    # 8-byte Folded Spill
	sd	s11, 136(sp)                    # 8-byte Folded Spill
	li	a5, 32
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(bn_gamma)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(DXnorm)
	fmv.w.x	fa5, zero
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(S2)
.Lpcrel_hi4:
	auipc	a4, %pcrel_hi(Xnorm)
	#APP
	vsetvli	zero, a5, e32, m1, ta, ma
	#NO_APP
	addi	s6, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s4, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s3, a2, %pcrel_lo(.Lpcrel_hi2)
	addi	a2, a3, %pcrel_lo(.Lpcrel_hi3)
	addi	s2, a4, %pcrel_lo(.Lpcrel_hi4)
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	addi	a0, s6, 128
	addi	ra, s4, 128
	addi	a4, s3, 128
	sd	a4, 128(sp)                     # 8-byte Folded Spill
	addi	s8, s6, 256
	addi	s11, s4, 256
	addi	a1, s3, 256
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	addi	s9, s6, 384
	addi	s7, s4, 384
	addi	a3, s3, 384
	addi	s5, s6, 512
	addi	a6, s4, 512
	addi	s10, s3, 512
	addi	a7, s6, 640
	addi	t0, s4, 640
	addi	s1, s3, 640
	addi	t1, s6, 768
	addi	t2, s4, 768
	addi	a5, s3, 768
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	addi	t3, s6, 896
	addi	t4, s4, 896
	addi	s0, s3, 896
	sd	s0, 104(sp)                     # 8-byte Folded Spill
	addi	t5, s6, 1024
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s3)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	t6, s4, 1024
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	addi	a0, s3, 1024
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	addi	s8, s6, 1152
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	addi	a4, s4, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	addi	a1, s3, 1152
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	addi	s11, s6, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	mv	s7, a3
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	addi	ra, s4, 1280
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	a6, s3, 1280
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s10)
	#NO_APP
	mv	s5, s10
	sd	s10, 80(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	s10, s6, 1408
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	addi	a7, s4, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	mv	s9, s1
	sd	s1, 72(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	s1, s3, 1408
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	addi	t1, s6, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	addi	t3, s4, 1536
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	addi	a3, s3, 1536
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	addi	t4, s6, 1664
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	addi	t0, s4, 1664
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	addi	a5, s3, 1664
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	addi	t5, s6, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	mv	s8, a1
	sd	a1, 56(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	addi	t2, s4, 1792
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	addi	a1, s3, 1792
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	addi	s0, s6, 1920
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	addi	a4, s4, 1920
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	s1, s3, 1920
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	addi	a0, a2, 128
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	addi	a3, a2, 256
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	addi	t6, a2, 384
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	mv	s10, a5
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	addi	a5, a2, 512
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	addi	a7, a2, 640
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	t1, a2, 768
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	addi	t2, a2, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	li	s0, 32
	#APP
	vsetvli	zero, s0, e32, m1, ta, ma
	#NO_APP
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
	vse32.v	v1, (a0)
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
	vse32.v	v1, (t6)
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
	vse32.v	v1, (a7)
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
	vse32.v	v1, (t2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, a2, 1024
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t0, a2, 1152
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t3, a2, 1280
	#APP
	vse32.v	v1, (t3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t4, a2, 1408
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t5, a2, 1536
	#APP
	vse32.v	v1, (t5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, a2, 1664
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	ra, a2, 1792
	#APP
	vse32.v	v1, (ra)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s11, a2, 1920
	#APP
	vse32.v	v1, (s11)
	#NO_APP
	#APP
	vsetvli	zero, s0, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	s0, s2, 128
	#APP
	vle32.v	v2, (s0)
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
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 256
	#APP
	vle32.v	v2, (a0)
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
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	addi	a0, s2, 384
	#APP
	vle32.v	v2, (a0)
	#NO_APP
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
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	addi	a0, s2, 512
	#APP
	vle32.v	v2, (a0)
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
	vle32.v	v1, (s9)
	#NO_APP
	addi	a0, s2, 640
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a7)
	#NO_APP
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 768
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t1)
	#NO_APP
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 896
	#APP
	vle32.v	v2, (a0)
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
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, s2, 1024
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a6)
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	addi	a0, s2, 1152
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t0)
	#NO_APP
	addi	a0, s2, 1280
	ld	s9, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(S1)
	addi	a3, a0, %pcrel_lo(.Lpcrel_hi5)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t3)
	#NO_APP
	addi	a0, s2, 1408
	ld	s8, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, s2, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t4)
	#NO_APP
	addi	a5, s2, 1664
	ld	s5, 48(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, s2, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t5)
	#NO_APP
	addi	s0, s2, 1920
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	addi	t6, a3, 128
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
	addi	a7, a3, 256
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	t0, a3, 384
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
	addi	t1, a3, 512
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	mv	s10, s1
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	t2, a3, 640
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
	addi	t3, a3, 768
	li	s1, 32
	#APP
	vsetvli	zero, s1, e32, m1, ta, ma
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
	vse32.v	v1, (t6)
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
	vse32.v	v1, (t0)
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
	vse32.v	v1, (t2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	#APP
	vse32.v	v1, (t3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, a3, 896
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, a3, 1024
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a5, a3, 1152
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s0, a3, 1280
	#APP
	vse32.v	v1, (s0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s11, a3, 1408
	#APP
	vse32.v	v1, (s11)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	ra, a3, 1536
	#APP
	vse32.v	v1, (ra)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, a3, 1664
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t4, a3, 1792
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t5, a3, 1920
	#APP
	vse32.v	v1, (t5)
	#NO_APP
	#APP
	vsetvli	zero, s1, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	ld	s7, 128(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t6)
	#NO_APP
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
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
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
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
	ld	s1, 80(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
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
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t2)
	#NO_APP
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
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
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	vle32.v	v1, (s8)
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
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (ra)
	#NO_APP
	ld	a0, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	li	s0, 1
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (t5)
	#NO_APP
	slli	s1, s0, 11
	add	a4, s3, s1
	add	a5, s2, s1
	add	a0, s6, s1
	mv	a1, s4
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(a3)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	#APP
	vsetivli	zero, 30, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), s1
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vlse32.v	v1, (a5), s1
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
	vsse32.v	v3, (a4), s1
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	add	s0, s4, s1
	addi	a0, a0, 4
	fsw	fa5, 0(a2)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	addi	a1, a1, 4
	addi	a5, a5, 4
	addi	a4, a4, 4
	fsw	fa5, 0(a3)
	addi	a3, a3, 4
	addi	a2, a2, 4
	bne	a1, s0, .LBB0_1
# %bb.2:
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi7:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi8:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi6)
	addi	s0, a1, %pcrel_lo(.Lpcrel_hi7)
	ld	s4, %pcrel_lo(.Lpcrel_hi8)(a2)
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 128(sp)                    # 4-byte Folded Spill
	addi	s5, s1, 2047
	addi	s5, s5, 1
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	lw	a0, 0(s0)
	call	__extendsfdf2
	mv	a1, s4
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_5
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=1
	flw	fa4, 128(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s5, .LBB0_3
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_3 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	flw	fa4, 128(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s5, .LBB0_3
.LBB0_6:
	li	a2, 32
	li	s10, 31
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(bn_gamma)
	lui	a0, 16
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	slli	s11, s10, 11
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi9)
	addiw	ra, a0, -1920
	addiw	a3, a0, -1792
	addiw	t1, a0, -1664
	addiw	t5, a0, -1536
	addiw	s4, a0, -1408
	addiw	s5, a0, -1280
	addiw	s0, a0, -1152
	addiw	t4, a0, -1024
	addiw	t2, a0, -896
	addiw	a5, a0, -768
	addiw	a4, a0, -640
	add	s8, s6, s11
	add	s10, s3, s11
	add	s9, s6, ra
	addi	a6, a1, 128
	add	t3, s3, ra
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	add	a7, s6, a3
	addi	t0, a1, 256
	add	s1, s3, a3
	sd	s1, 0(sp)                       # 8-byte Folded Spill
	mv	a3, t1
	sd	t1, 56(sp)                      # 8-byte Folded Spill
	add	t1, t1, s6
	addi	t6, a1, 384
	add	a3, a3, s3
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	sd	t5, 64(sp)                      # 8-byte Folded Spill
	add	s7, s6, t5
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	addi	s8, a1, 512
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s10)
	#NO_APP
	sd	s10, 128(sp)                    # 8-byte Folded Spill
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	add	s9, s3, t5
	sd	s9, 16(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	sd	s4, 80(sp)                      # 8-byte Folded Spill
	add	a6, s6, s4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	mv	t5, t3
	sd	t3, 104(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a7, a1, 640
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	add	a2, s3, s4
	sd	a2, 24(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	add	t1, s6, s5
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	addi	t0, a1, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	add	a3, s3, s5
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	mv	s4, s5
	#APP
	vle32.v	v2, (s8)
	#NO_APP
	sd	s0, 88(sp)                      # 8-byte Folded Spill
	add	s7, s6, s0
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s9)
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	a6, a1, 896
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	add	s0, s0, s3
	sd	s0, 48(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	sd	t4, 96(sp)                      # 8-byte Folded Spill
	add	a7, s6, t4
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	addi	t0, a1, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	add	t4, t4, s3
	sd	t4, 72(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	add	a2, s6, t2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	s1, a1, 1152
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	add	t1, s3, t2
	mv	s5, t2
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	sd	a5, 112(sp)                     # 8-byte Folded Spill
	add	a2, s6, a5
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	a6, a1, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	s1, s3, a5
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	sd	a4, 120(sp)                     # 8-byte Folded Spill
	add	a2, s6, a4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 1408
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	add	s7, s3, a4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s7)
	#NO_APP
	addiw	s8, a0, -512
	add	a2, s6, s8
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 1536
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	t0, s3, s8
	#APP
	vse32.v	v3, (t0)
	#NO_APP
	addiw	s9, a0, -384
	add	a2, s6, s9
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 1664
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a7, s3, s9
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	addiw	a3, a0, -256
	add	a2, s6, a3
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a1, 1792
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addiw	a0, a0, -128
	add	a2, s6, a0
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	s6, s3, a3
	#APP
	vse32.v	v3, (s6)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a1, a1, 1920
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	add	a1, s2, s11
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a6, s3, a0
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	li	a2, 32
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
.Lpcrel_hi10:
	auipc	a1, %pcrel_hi(S2)
	addi	t6, a1, %pcrel_lo(.Lpcrel_hi10)
	add	t3, s2, ra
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
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, t6, 128
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, s2
	ld	s10, 0(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, t6, 256
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	a4, 56(sp)                      # 8-byte Folded Reload
	add	a4, a4, s2
	ld	t3, 8(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, t6, 384
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s0, 64(sp)                      # 8-byte Folded Reload
	add	s0, s0, s2
	ld	a4, 16(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, t6, 512
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	t2, 80(sp)                      # 8-byte Folded Reload
	add	t2, t2, s2
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, t6, 640
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	t4, s2, s4
	ld	a1, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	addi	a2, t6, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	t5, 88(sp)                      # 8-byte Folded Reload
	add	t5, t5, s2
	ld	t4, 48(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	addi	a2, t6, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s4, 96(sp)                      # 8-byte Folded Reload
	add	s4, s4, s2
	ld	a5, 72(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	a2, t6, 1024
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	s5, s5, s2
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	addi	a2, t6, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	ra, 112(sp)                     # 8-byte Folded Reload
	add	ra, ra, s2
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	addi	a2, t6, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s11, 120(sp)                    # 8-byte Folded Reload
	add	s11, s11, s2
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	addi	a2, t6, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	s8, s8, s2
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (s8)
	#NO_APP
	addi	a2, t6, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	s9, s9, s2
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	addi	a2, t6, 1664
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	a3, a3, s2
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addi	a2, t6, 1792
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	a0, a0, s2
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, t6, 1920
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
	li	t2, 32
	#APP
	vsetvli	zero, t2, e32, m1, ta, ma
	#NO_APP
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(S1)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi11)
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	ld	a2, 104(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a0, 128
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	addi	a2, a0, 256
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	addi	a2, a0, 384
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a2, a0, 512
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a2, a0, 640
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a2, a0, 768
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	addi	a2, a0, 896
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a2, a0, 1024
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	a2, a0, 1152
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a2, a0, 1280
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	addi	a2, a0, 1408
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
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
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a2, a0, 1664
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(DX)
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	addi	a3, a0, 1792
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
.Lpcrel_hi13:
	auipc	a3, %pcrel_hi(invstd)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi12)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi13)
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	a4, a0, 1920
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
	vsetvli	zero, t2, e32, m1, ta, ma
	#NO_APP
	li	a4, 1
	slli	a4, a4, 11
	lui	a5, 270336
	fmv.w.x	fa5, a5
	mv	a5, t6
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	flw	fa4, 0(a3)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s3), a4
	#NO_APP
	flw	fa4, 0(a0)
	addi	a0, a0, 4
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s2), a4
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
	vsse32.v	v2, (a2), a4
	#NO_APP
	addi	a2, a2, 4
	addi	s2, s2, 4
	addi	s3, s3, 4
	add	a1, t6, a4
	addi	a3, a3, 4
	bne	a5, a1, .LBB0_7
# %bb.8:
	ld	ra, 232(sp)                     # 8-byte Folded Reload
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	ld	s1, 216(sp)                     # 8-byte Folded Reload
	ld	s2, 208(sp)                     # 8-byte Folded Reload
	ld	s3, 200(sp)                     # 8-byte Folded Reload
	ld	s4, 192(sp)                     # 8-byte Folded Reload
	ld	s5, 184(sp)                     # 8-byte Folded Reload
	ld	s6, 176(sp)                     # 8-byte Folded Reload
	ld	s7, 168(sp)                     # 8-byte Folded Reload
	ld	s8, 160(sp)                     # 8-byte Folded Reload
	ld	s9, 152(sp)                     # 8-byte Folded Reload
	ld	s10, 144(sp)                    # 8-byte Folded Reload
	ld	s11, 136(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 240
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

	.type	S2,@object                      # @S2
	.section	.bss.S2,"aw",@nobits
	.globl	S2
	.p2align	2, 0x0
S2:
	.zero	2048
	.size	S2, 2048

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	65536
	.size	Xnorm, 65536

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

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym DY
	.addrsig_sym bn_gamma
	.addrsig_sym DXnorm
	.addrsig_sym S2
	.addrsig_sym Xnorm
	.addrsig_sym S1
	.addrsig_sym DX
