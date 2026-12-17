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
	fsd	fs0, 256(sp)                    # 8-byte Folded Spill
	fsd	fs1, 248(sp)                    # 8-byte Folded Spill
	li	a3, 32
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(bn_gamma)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(DXnorm)
	#APP
	vsetvli	zero, a3, e32, m1, ta, ma
	#NO_APP
	addi	t2, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s11, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s8, a2, %pcrel_lo(.Lpcrel_hi2)
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	addi	t0, t2, 128
	sd	t0, 112(sp)                     # 8-byte Folded Spill
	addi	a6, s11, 128
	addi	t4, s8, 128
	sd	t4, 240(sp)                     # 8-byte Folded Spill
	addi	s0, t2, 256
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	addi	a7, s11, 256
	addi	s6, s8, 256
	sd	s6, 232(sp)                     # 8-byte Folded Spill
	addi	s9, t2, 384
	sd	s9, 128(sp)                     # 8-byte Folded Spill
	addi	t6, s11, 384
	addi	s7, s8, 384
	sd	s7, 224(sp)                     # 8-byte Folded Spill
	addi	a3, t2, 512
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	addi	t5, s11, 512
	addi	s10, s8, 512
	sd	s10, 216(sp)                    # 8-byte Folded Spill
	addi	a2, t2, 640
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	addi	t3, s11, 640
	addi	ra, s8, 640
	sd	ra, 208(sp)                     # 8-byte Folded Spill
	addi	a4, t2, 768
	sd	a4, 152(sp)                     # 8-byte Folded Spill
	addi	s2, s11, 768
	addi	t1, s8, 768
	sd	t1, 200(sp)                     # 8-byte Folded Spill
	addi	s1, t2, 896
	sd	s1, 120(sp)                     # 8-byte Folded Spill
	addi	s3, s11, 896
	addi	a1, s8, 896
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	addi	a5, t2, 1024
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	addi	s4, s11, 1024
	addi	a0, s8, 1024
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s8)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	t0, t2, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t4)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	addi	a6, s11, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s6)
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	addi	a7, s8, 1152
	sd	a7, 160(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s7)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	addi	t6, t2, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s10)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	addi	a2, s11, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (ra)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	addi	a4, s8, 1280
	sd	a4, 176(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	addi	t5, t2, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	a1, s11, 1408
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	mv	s10, t0
	sd	t0, 32(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	a5, s8, 1408
	sd	a5, 168(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	t4, t2, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	sd	t5, 40(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a0, s11, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	sd	t4, 48(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, s8, 1536
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	t1, t2, 1664
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	sd	t1, 56(sp)                      # 8-byte Folded Spill
	addi	a0, s11, 1664
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a0, s8, 1664
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	t0, t2, 1792
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	sd	t0, 64(sp)                      # 8-byte Folded Spill
	addi	a0, s11, 1792
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a0, s8, 1792
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a7, t2, 1920
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a0, s11, 1920
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	fmv.w.x	fa5, zero
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(DB)
	addi	ra, a0, %pcrel_lo(.Lpcrel_hi3)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a0, s8, 1920
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	li	t3, 32
	#APP
	vsetvli	zero, t3, e32, m1, ta, ma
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
	addi	a0, ra, 128
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, ra, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a2, ra, 384
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, ra, 512
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, ra, 640
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a5, ra, 768
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s1, ra, 896
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, ra, 1024
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s2, ra, 1152
	#APP
	vse32.v	v1, (s2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s3, ra, 1280
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s4, ra, 1408
	#APP
	vse32.v	v1, (s4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s5, ra, 1536
	#APP
	vse32.v	v1, (s5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s6, ra, 1664
	#APP
	vse32.v	v1, (s6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s7, ra, 1792
	#APP
	vse32.v	v1, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s9, ra, 1920
	#APP
	vse32.v	v1, (s9)
	#NO_APP
	#APP
	vsetvli	zero, t3, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t2)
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
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s0)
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
	ld	t3, 16(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t3)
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
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	ld	a0, 144(sp)                     # 8-byte Folded Reload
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
	ld	a0, 152(sp)                     # 8-byte Folded Reload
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
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	ld	a0, 104(sp)                     # 8-byte Folded Reload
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
	#APP
	vle32.v	v1, (s10)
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
	vle32.v	v1, (t6)
	#NO_APP
	mv	s10, t6
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s3)
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s4)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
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
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s6)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s7)
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	mv	t1, a7
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s9)
	#NO_APP
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(DG)
	addi	s4, a0, %pcrel_lo(.Lpcrel_hi4)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(Xnorm)
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi5)
	li	s0, 32
	#APP
	vsetvli	zero, s0, e32, m1, ta, ma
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
	addi	a0, s4, 128
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, s4, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a2, s4, 384
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, s4, 512
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a5, s4, 640
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, s4, 768
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s7, s4, 896
	#APP
	vse32.v	v1, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s6, s4, 1024
	#APP
	vse32.v	v1, (s6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s5, s4, 1152
	#APP
	vse32.v	v1, (s5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, s4, 1280
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s1, s4, 1408
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s2, s4, 1536
	#APP
	vse32.v	v1, (s2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a7, s4, 1664
	#APP
	vse32.v	v1, (a7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t0, s4, 1792
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s9, s4, 1920
	#APP
	vse32.v	v1, (s9)
	#NO_APP
	#APP
	vsetvli	zero, s0, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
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
	addi	s0, s3, 128
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	s0, 112(sp)                     # 8-byte Folded Reload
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
	addi	a0, s3, 256
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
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
	addi	a0, s3, 384
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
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
	addi	a0, s3, 512
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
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
	addi	a0, s3, 640
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 144(sp)                     # 8-byte Folded Reload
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
	addi	a0, s3, 768
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 152(sp)                     # 8-byte Folded Reload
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
	addi	a0, s3, 896
	sd	a0, 8(sp)                       # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 120(sp)                     # 8-byte Folded Reload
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
	addi	a0, s3, 1024
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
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
	addi	s0, s3, 1152
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s5)
	#NO_APP
	addi	t6, s3, 1280
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vle32.v	v2, (s10)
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
	addi	t5, s3, 1408
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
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
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	t4, s3, 1536
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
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
	addi	t3, s3, 1664
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	ld	a0, 56(sp)                      # 8-byte Folded Reload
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
	addi	a0, s3, 1792
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 64(sp)                      # 8-byte Folded Reload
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
	addi	a0, s3, 1920
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s9)
	#NO_APP
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(S2)
	addi	a1, a0, %pcrel_lo(.Lpcrel_hi6)
	li	s1, 32
	#APP
	vsetvli	zero, s1, e32, m1, ta, ma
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
	addi	a0, a1, 128
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a2, a1, 256
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, a1, 384
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a5, a1, 512
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, a1, 640
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s10, a1, 768
	#APP
	vse32.v	v1, (s10)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a7, a1, 896
	#APP
	vse32.v	v1, (a7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s9, a1, 1024
	#APP
	vse32.v	v1, (s9)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t0, a1, 1152
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t1, a1, 1280
	#APP
	vse32.v	v1, (t1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s7, a1, 1408
	#APP
	vse32.v	v1, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s6, a1, 1536
	#APP
	vse32.v	v1, (s6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s5, a1, 1664
	#APP
	vse32.v	v1, (s5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, a1, 1792
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s2, a1, 1920
	#APP
	vse32.v	v1, (s2)
	#NO_APP
	#APP
	vsetvli	zero, s1, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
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
	ld	s1, 240(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (s1)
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
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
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
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 16(sp)                      # 8-byte Folded Reload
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
	ld	a0, 216(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 128(sp)                     # 8-byte Folded Reload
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
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 136(sp)                     # 8-byte Folded Reload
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
	ld	a0, 200(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s10)
	#NO_APP
	mv	s10, t2
	ld	a0, 192(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 8(sp)                       # 8-byte Folded Reload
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
	ld	a0, 184(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s9)
	#NO_APP
	ld	a0, 160(sp)                     # 8-byte Folded Reload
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
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (t0)
	#NO_APP
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (t6)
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
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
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
	ld	s9, 80(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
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
	ld	s7, 72(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s5)
	#NO_APP
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(S1)
	addi	a2, a0, %pcrel_lo(.Lpcrel_hi7)
	ld	s6, 96(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a6, a2, 128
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
	addi	a7, a2, 256
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	t0, a2, 384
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
	addi	t1, a2, 512
	li	a4, 32
	#APP
	vsetvli	zero, a4, e32, m1, ta, ma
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
	vse32.v	v1, (a6)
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
	addi	a5, a2, 640
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s1, a2, 768
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s0, a2, 896
	#APP
	vse32.v	v1, (s0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, a2, 1024
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, a2, 1152
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t4, a2, 1280
	#APP
	vse32.v	v1, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t5, a2, 1408
	#APP
	vse32.v	v1, (t5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t6, a2, 1536
	#APP
	vse32.v	v1, (t6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s2, a2, 1664
	#APP
	vse32.v	v1, (s2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t3, a2, 1792
	#APP
	vse32.v	v1, (t3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t2, a2, 1920
	#APP
	vse32.v	v1, (t2)
	#NO_APP
	#APP
	vsetvli	zero, a4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	ld	a4, 240(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a4, 232(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a4, 224(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a4, 216(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a4, 208(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a4, 184(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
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
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	#APP
	vle32.v	v1, (s9)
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
	#APP
	vle32.v	v1, (s7)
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
	li	s1, 1
	#APP
	vle32.v	v1, (s6)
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
	#APP
	vle32.v	v1, (s5)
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
	slli	a4, s1, 11
	#APP
	vsetivli	zero, 30, e32, m1, ta, ma
	#NO_APP
	add	a3, s8, a4
	add	a0, s3, a4
	add	s0, s10, a4
	mv	a5, s11
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	flw	fa5, 0(ra)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s4)
	#APP
	vfmv.s.f	v30, fa5
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfmv.s.f	v29, fa5
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfmv.s.f	v28, fa5
	#NO_APP
	#APP
	vlse32.v	v1, (s0), a4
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
	vlse32.v	v2, (a0), a4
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
	vsse32.v	v3, (a3), a4
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(ra)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	add	s1, s11, a4
	fsw	fa5, 0(s4)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	addi	s0, s0, 4
	addi	a5, a5, 4
	addi	a0, a0, 4
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a3, a3, 4
	addi	s4, s4, 4
	addi	a1, a1, 4
	fsw	fa5, 0(a2)
	addi	a2, a2, 4
	addi	ra, ra, 4
	bne	a5, s1, .LBB0_1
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
	li	a2, 32
	li	s0, 31
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(bn_gamma)
	lui	s2, 16
	#APP
	vsetvli	zero, a2, e32, m1, ta, ma
	#NO_APP
	slli	a2, s0, 11
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi11)
	addiw	a3, s2, -1920
	addiw	a1, s2, -1792
	addiw	s0, s2, -1664
	addiw	a6, s2, -1536
	addiw	t4, s2, -1408
	addiw	t5, s2, -1280
	addiw	t6, s2, -1152
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	add	s9, s10, a2
	add	s1, s8, a2
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	add	s7, s10, a3
	addi	t2, a0, 128
	add	a4, s8, a3
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	add	s5, s10, a1
	addi	t1, a0, 256
	add	a5, s8, a1
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	sd	s0, 88(sp)                      # 8-byte Folded Spill
	add	s11, s10, s0
	addi	t0, a0, 384
	add	s0, s0, s8
	sd	s0, 184(sp)                     # 8-byte Folded Spill
	sd	a6, 104(sp)                     # 8-byte Folded Spill
	add	ra, s10, a6
	addi	a7, a0, 512
	add	a3, s8, a6
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	sd	t4, 112(sp)                     # 8-byte Folded Spill
	add	t3, s10, t4
	sd	t3, 24(sp)                      # 8-byte Folded Spill
	addi	a6, a0, 640
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	add	s1, s8, t4
	sd	s1, 224(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	sd	t5, 96(sp)                      # 8-byte Folded Spill
	add	a2, s10, t5
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	addi	a1, a0, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	add	a5, s8, t5
	sd	a5, 232(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	sd	t6, 80(sp)                      # 8-byte Folded Spill
	add	s0, s10, t6
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a3, a0, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	mv	s1, s0
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	add	a1, s8, t6
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t4, s2, -1024
	add	t1, s10, t4
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	a3, a0, 1024
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s8, t4
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t5, s2, -896
	add	a5, s10, t5
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a3, a0, 1152
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s8, t5
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	a2, s2, -768
	sd	a2, 64(sp)                      # 8-byte Folded Spill
	add	a6, s10, a2
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	a3, a0, 1280
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s8, a2
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	s6, s2, -640
	add	a7, s10, s6
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a3, a0, 1408
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s8, s6
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	s4, s2, -512
	add	t0, s10, s4
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	addi	a4, a0, 1536
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s8, s4
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t2, s2, -384
	add	a2, s10, t2
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	sd	a2, 40(sp)                      # 8-byte Folded Spill
	addi	a4, a0, 1664
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s8, t2
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	a4, s2, -256
	add	t6, s10, a4
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	addi	s0, a0, 1792
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addiw	s2, s2, -128
	add	t3, s10, s2
	addi	a0, a0, 1920
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	s0, s8, a4
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
.Lpcrel_hi12:
	auipc	a0, %pcrel_hi(DB)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi12)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	s0, s8, s2
	sd	s0, 120(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	li	s10, 32
	#APP
	vsetvli	zero, s10, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s9)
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
	vle32.v	v1, (s7)
	#NO_APP
	addi	s0, a0, 128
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
	addi	s0, a0, 256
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
	vle32.v	v1, (s11)
	#NO_APP
	addi	s0, a0, 384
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
	vle32.v	v1, (ra)
	#NO_APP
	addi	s0, a0, 512
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	s0, a0, 640
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	ld	a3, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	s0, a0, 768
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
	vle32.v	v1, (s1)
	#NO_APP
	addi	s0, a0, 896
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
	vle32.v	v1, (t1)
	#NO_APP
	addi	s0, a0, 1024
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
	vle32.v	v1, (a5)
	#NO_APP
	addi	s0, a0, 1152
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
	vle32.v	v1, (a6)
	#NO_APP
	addi	s0, a0, 1280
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
	vle32.v	v1, (a7)
	#NO_APP
	addi	s0, a0, 1408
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
	vle32.v	v1, (t0)
	#NO_APP
	addi	s0, a0, 1536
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
	vle32.v	v1, (a2)
	#NO_APP
	addi	s0, a0, 1664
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
	vle32.v	v1, (t6)
	#NO_APP
	addi	s0, a0, 1792
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	addi	a0, a0, 1920
	#APP
	vle32.v	v1, (t3)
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
	ld	s0, 48(sp)                      # 8-byte Folded Reload
	add	s0, s0, s3
	#APP
	vsetvli	zero, s10, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(DG)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi13)
	ld	s1, 56(sp)                      # 8-byte Folded Reload
	add	s1, s1, s3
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
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 128
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	add	s9, s9, s3
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 256
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s10, 88(sp)                     # 8-byte Folded Reload
	add	s10, s10, s3
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 384
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s11, 104(sp)                    # 8-byte Folded Reload
	add	s11, s11, s3
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 512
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
	add	ra, ra, s3
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 640
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s7, 96(sp)                      # 8-byte Folded Reload
	add	s7, s7, s3
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 768
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	add	s5, s5, s3
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 896
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	t4, t4, s3
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 1024
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	t5, t5, s3
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 1152
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	ld	t1, 64(sp)                      # 8-byte Folded Reload
	add	t1, t1, s3
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 1280
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	a6, s3, s6
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 1408
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	a3, s3, s4
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 1536
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	t2, t2, s3
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a2, a0, 1664
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	add	a2, s3, a4
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a4, a0, 1792
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	add	a1, s3, s2
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	addi	a0, a0, 1920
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
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	ld	s2, 136(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s2)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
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
	ld	t6, 144(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a4, s0, 128
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	ld	t0, 160(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a4, s0, 256
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	ld	a7, 184(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vle32.v	v2, (s10)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a4, s0, 384
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	ld	t3, 200(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a4, s0, 512
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	ld	s4, 224(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a4, s0, 640
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	ld	s6, 232(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	addi	a4, s0, 768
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
	ld	s7, 240(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	addi	a4, s0, 896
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
	ld	s5, 216(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	addi	a4, s0, 1024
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
	ld	t4, 208(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	addi	a4, s0, 1152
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
	ld	s1, 192(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a4, s0, 1280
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
	ld	a0, 176(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	a4, s0, 1408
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
	ld	a4, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addi	a3, s0, 1536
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
	ld	a5, 152(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	addi	a3, s0, 1664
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
	ld	a3, 128(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s0, 1792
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
	ld	a6, 120(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, s0, 1920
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
	li	t1, 32
	#APP
	vsetvli	zero, t1, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s2)
	#NO_APP
.Lpcrel_hi15:
	auipc	a1, %pcrel_hi(S1)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi15)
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
	vle32.v	v1, (t6)
	#NO_APP
	addi	a2, a1, 128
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
	addi	a2, a1, 256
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
	addi	a2, a1, 384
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
	addi	a2, a1, 512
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
	vle32.v	v1, (s4)
	#NO_APP
	addi	a2, a1, 640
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
	vle32.v	v1, (s6)
	#NO_APP
	addi	a2, a1, 768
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
	addi	a2, a1, 896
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
	vle32.v	v1, (s5)
	#NO_APP
	addi	a2, a1, 1024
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
	addi	a2, a1, 1152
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
	addi	a2, a1, 1280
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
	vle32.v	v1, (a0)
	#NO_APP
	addi	a2, a1, 1408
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
	addi	a2, a1, 1536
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
	addi	a2, a1, 1664
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
.Lpcrel_hi16:
	auipc	a2, %pcrel_hi(DX)
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a1, 1792
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
.Lpcrel_hi17:
	auipc	a3, %pcrel_hi(invstd)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi16)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi17)
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	a4, a1, 1920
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
	vsetvli	zero, t1, e32, m1, ta, ma
	#NO_APP
	li	a4, 1
	slli	a4, a4, 11
	lui	a5, 270336
	fmv.w.x	fa5, a5
	mv	a5, s0
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	flw	fa4, 0(a3)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s8), a4
	#NO_APP
	flw	fa4, 0(a1)
	addi	a1, a1, 4
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s3), a4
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
	addi	s3, s3, 4
	addi	s8, s8, 4
	add	a0, s0, a4
	addi	a3, a3, 4
	bne	a5, a0, .LBB0_7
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
	fld	fs0, 256(sp)                    # 8-byte Folded Reload
	fld	fs1, 248(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 368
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
