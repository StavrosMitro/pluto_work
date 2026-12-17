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
	addi	sp, sp, -352
	sd	ra, 344(sp)                     # 8-byte Folded Spill
	sd	s0, 336(sp)                     # 8-byte Folded Spill
	sd	s1, 328(sp)                     # 8-byte Folded Spill
	sd	s2, 320(sp)                     # 8-byte Folded Spill
	sd	s3, 312(sp)                     # 8-byte Folded Spill
	sd	s4, 304(sp)                     # 8-byte Folded Spill
	sd	s5, 296(sp)                     # 8-byte Folded Spill
	sd	s6, 288(sp)                     # 8-byte Folded Spill
	sd	s7, 280(sp)                     # 8-byte Folded Spill
	sd	s8, 272(sp)                     # 8-byte Folded Spill
	sd	s9, 264(sp)                     # 8-byte Folded Spill
	sd	s10, 256(sp)                    # 8-byte Folded Spill
	sd	s11, 248(sp)                    # 8-byte Folded Spill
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
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	ra, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	s2, a2, %pcrel_lo(.Lpcrel_hi2)
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	addi	t0, t1, 128
	sd	t0, 112(sp)                     # 8-byte Folded Spill
	addi	a6, ra, 128
	addi	t3, s2, 128
	sd	t3, 240(sp)                     # 8-byte Folded Spill
	addi	s0, t1, 256
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	addi	a7, ra, 256
	addi	s7, s2, 256
	sd	s7, 232(sp)                     # 8-byte Folded Spill
	addi	s9, t1, 384
	sd	s9, 128(sp)                     # 8-byte Folded Spill
	addi	t5, ra, 384
	addi	s8, s2, 384
	sd	s8, 224(sp)                     # 8-byte Folded Spill
	addi	a3, t1, 512
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	addi	t4, ra, 512
	addi	s10, s2, 512
	sd	s10, 216(sp)                    # 8-byte Folded Spill
	addi	a2, t1, 640
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	addi	t6, ra, 640
	addi	s11, s2, 640
	sd	s11, 208(sp)                    # 8-byte Folded Spill
	addi	a4, t1, 768
	sd	a4, 152(sp)                     # 8-byte Folded Spill
	addi	s3, ra, 768
	addi	t2, s2, 768
	sd	t2, 200(sp)                     # 8-byte Folded Spill
	addi	s1, t1, 896
	sd	s1, 120(sp)                     # 8-byte Folded Spill
	addi	s4, ra, 896
	addi	a1, s2, 896
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	addi	a5, t1, 1024
	sd	a5, 104(sp)                     # 8-byte Folded Spill
	addi	s5, ra, 1024
	addi	a0, s2, 1024
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s2)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	t0, t1, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	addi	a6, ra, 1152
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s7)
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	addi	a7, s2, 1152
	sd	a7, 168(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s8)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	addi	a3, t1, 1280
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
	vle32.v	v2, (t6)
	#NO_APP
	addi	a2, ra, 1280
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s11)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	addi	a4, s2, 1280
	sd	a4, 184(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t2)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	t5, t1, 1408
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
	vle32.v	v2, (s5)
	#NO_APP
	addi	a1, ra, 1408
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
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	addi	a5, s2, 1408
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	mv	s11, a3
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	t4, t1, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	sd	t5, 32(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a0, ra, 1536
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	sd	t4, 40(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	addi	a0, s2, 1536
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	t2, t1, 1664
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	sd	t2, 48(sp)                      # 8-byte Folded Spill
	addi	a0, ra, 1664
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a0, s2, 1664
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	t0, t1, 1792
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	sd	t0, 56(sp)                      # 8-byte Folded Spill
	addi	a0, ra, 1792
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a0, s2, 1792
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a7, t1, 1920
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	sd	a7, 64(sp)                      # 8-byte Folded Spill
	addi	a0, ra, 1920
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	fmv.w.x	fa5, zero
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(DB)
	addi	t6, a0, %pcrel_lo(.Lpcrel_hi3)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a0, s2, 1920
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
	vse32.v	v1, (t6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a0, t6, 128
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, t6, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a2, t6, 384
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, t6, 512
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, t6, 640
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a5, t6, 768
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s1, t6, 896
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, t6, 1024
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s3, t6, 1152
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s4, t6, 1280
	#APP
	vse32.v	v1, (s4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s5, t6, 1408
	#APP
	vse32.v	v1, (s5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s6, t6, 1536
	#APP
	vse32.v	v1, (s6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s7, t6, 1664
	#APP
	vse32.v	v1, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s8, t6, 1792
	#APP
	vse32.v	v1, (s8)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s9, t6, 1920
	#APP
	vse32.v	v1, (s9)
	#NO_APP
	#APP
	vsetvli	zero, t3, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t1)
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
	vle32.v	v2, (s3)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s3)
	#NO_APP
	#APP
	vle32.v	v1, (s11)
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
	vle32.v	v1, (t5)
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
	vle32.v	v1, (t4)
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
	vle32.v	v1, (t2)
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
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (s8)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (s8)
	#NO_APP
	#APP
	vle32.v	v1, (a7)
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
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(DG)
	addi	s6, a0, %pcrel_lo(.Lpcrel_hi4)
.Lpcrel_hi5:
	auipc	a0, %pcrel_hi(Xnorm)
	addi	s5, a0, %pcrel_lo(.Lpcrel_hi5)
	li	s0, 32
	#APP
	vsetvli	zero, s0, e32, m1, ta, ma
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
	addi	a0, s6, 128
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a1, s6, 256
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a2, s6, 384
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a4, s6, 512
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, s6, 640
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s9, s6, 768
	#APP
	vse32.v	v1, (s9)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s8, s6, 896
	#APP
	vse32.v	v1, (s8)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s7, s6, 1024
	#APP
	vse32.v	v1, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a5, s6, 1152
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s1, s6, 1280
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s4, s6, 1408
	#APP
	vse32.v	v1, (s4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s3, s6, 1536
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, s6, 1664
	#APP
	vse32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a7, s6, 1792
	#APP
	vse32.v	v1, (a7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t0, s6, 1920
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	#APP
	vsetvli	zero, s0, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s5)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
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
	addi	s0, s5, 128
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
	addi	a0, s5, 256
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
	addi	a0, s5, 384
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
	addi	a0, s5, 512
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
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	addi	a0, s5, 640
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
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	addi	a0, s5, 768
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
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s9)
	#NO_APP
	addi	a0, s5, 896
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
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s8)
	#NO_APP
	addi	a0, s5, 1024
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
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s7)
	#NO_APP
	addi	a0, s5, 1152
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (s10)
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
	addi	t5, s5, 1280
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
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
	addi	t4, s5, 1408
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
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
	addi	t3, s5, 1536
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a0)
	#NO_APP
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
	addi	t2, s5, 1664
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	ld	a0, 48(sp)                      # 8-byte Folded Reload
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
	addi	a0, s5, 1792
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a0)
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
	addi	a0, s5, 1920
	sd	a0, 152(sp)                     # 8-byte Folded Spill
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
.Lpcrel_hi6:
	auipc	a0, %pcrel_hi(S2)
	addi	a1, a0, %pcrel_lo(.Lpcrel_hi6)
	li	s4, 32
	#APP
	vsetvli	zero, s4, e32, m1, ta, ma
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
	addi	a4, a1, 512
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s10, a1, 640
	#APP
	vse32.v	v1, (s10)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s11, a1, 768
	#APP
	vse32.v	v1, (s11)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a6, a1, 896
	#APP
	vse32.v	v1, (a6)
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
	addi	a7, a1, 1152
	#APP
	vse32.v	v1, (a7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	t0, a1, 1280
	#APP
	vse32.v	v1, (t0)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s8, a1, 1408
	#APP
	vse32.v	v1, (s8)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s7, a1, 1536
	#APP
	vse32.v	v1, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a5, a1, 1664
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s1, a1, 1792
	#APP
	vse32.v	v1, (s1)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s3, a1, 1920
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vsetvli	zero, s4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s2)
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
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	s4, 240(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	ld	s0, 24(sp)                      # 8-byte Folded Reload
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
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a4)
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
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s10)
	#NO_APP
	mv	s10, t1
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
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s11)
	#NO_APP
	ld	a0, 176(sp)                     # 8-byte Folded Reload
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
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a6)
	#NO_APP
	ld	a0, 192(sp)                     # 8-byte Folded Reload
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
	ld	a0, 168(sp)                     # 8-byte Folded Reload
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
	#APP
	vle32.v	v2, (t5)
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
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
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
	ld	s11, 80(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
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
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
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
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(S1)
	addi	a2, a0, %pcrel_lo(.Lpcrel_hi7)
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s8)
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
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	addi	a7, a2, 256
	ld	s7, 88(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s7)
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
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s3)
	#NO_APP
	addi	t1, a2, 512
	li	a5, 32
	#APP
	vsetvli	zero, a5, e32, m1, ta, ma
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
	addi	a0, a2, 640
	#APP
	vse32.v	v1, (a0)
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
	addi	a4, a2, 896
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	a3, a2, 1024
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s0, a2, 1152
	#APP
	vse32.v	v1, (s0)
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
	addi	s3, a2, 1536
	#APP
	vse32.v	v1, (s3)
	#NO_APP
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	addi	s4, a2, 1664
	#APP
	vse32.v	v1, (s4)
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
	vsetvli	zero, a5, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s2)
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
	ld	a5, 240(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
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
	ld	a5, 232(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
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
	ld	a5, 224(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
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
	ld	a5, 216(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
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
	ld	a5, 208(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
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
	ld	a0, 200(sp)                     # 8-byte Folded Reload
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
	ld	a0, 176(sp)                     # 8-byte Folded Reload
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
	ld	a0, 192(sp)                     # 8-byte Folded Reload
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
	ld	a0, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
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
	ld	a0, 184(sp)                     # 8-byte Folded Reload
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
	ld	a0, 160(sp)                     # 8-byte Folded Reload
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
	vle32.v	v1, (s11)
	#NO_APP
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
	vle32.v	v1, (s9)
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
	li	s1, 1
	#APP
	vle32.v	v1, (s8)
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
	vle32.v	v1, (s7)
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
	slli	a5, s1, 11
	add	a3, s2, a5
	add	s0, s5, a5
	add	a0, s10, a5
	mv	a4, ra
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 1, e32, m1, ta, ma
	#NO_APP
	flw	fa5, 0(t6)
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	flw	fa5, 0(s6)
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
	vsetivli	zero, 30, e32, m1, ta, ma
	#NO_APP
	#APP
	vlse32.v	v1, (a0), a5
	#NO_APP
	flw	fa5, 0(a4)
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
	vlse32.v	v2, (s0), a5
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
	vsse32.v	v3, (a3), a5
	#NO_APP
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(t6)
	#APP
	vfmv.f.s	fa5, v30
	#NO_APP
	add	s1, ra, a5
	fsw	fa5, 0(s6)
	#APP
	vfmv.f.s	fa5, v29
	#NO_APP
	addi	a0, a0, 4
	addi	a4, a4, 4
	addi	s0, s0, 4
	fsw	fa5, 0(a1)
	#APP
	vfmv.f.s	fa5, v28
	#NO_APP
	addi	a3, a3, 4
	addi	s6, s6, 4
	addi	a1, a1, 4
	fsw	fa5, 0(a2)
	addi	a2, a2, 4
	addi	t6, t6, 4
	bne	a4, s1, .LBB0_1
# %bb.2:
.Lpcrel_hi8:
	auipc	a0, %pcrel_hi(invstd)
.Lpcrel_hi9:
	auipc	a1, %pcrel_hi(bn_var)
.Lpcrel_hi10:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi8)
	addi	s0, a1, %pcrel_lo(.Lpcrel_hi9)
	ld	s3, %pcrel_lo(.Lpcrel_hi10)(a2)
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 240(sp)                    # 4-byte Folded Spill
	addi	s4, s1, 2047
	addi	s4, s4, 1
.LBB0_3:                                # =>This Inner Loop Header: Depth=1
	lw	a0, 0(s0)
	call	__extendsfdf2
	mv	a1, s3
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa4, a0
	fsqrt.s	fa5, fa4
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_5
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=1
	flw	fa4, 240(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s4, .LBB0_3
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_3 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
	fmv.w.x	fa5, a0
	flw	fa4, 240(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s4, .LBB0_3
.LBB0_6:
	li	a1, 32
	li	s8, 31
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(bn_gamma)
	lui	s3, 16
	#APP
	vsetvli	zero, a1, e32, m1, ta, ma
	#NO_APP
	slli	s8, s8, 11
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi11)
	addiw	a3, s3, -1920
	addiw	a1, s3, -1792
	addiw	a2, s3, -1664
	addiw	s1, s3, -1536
	addiw	a7, s3, -1408
	addiw	t4, s3, -1280
	addiw	t5, s3, -1152
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	add	s11, s10, s8
	add	s0, s2, s8
	sd	s0, 136(sp)                     # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	add	s7, s10, a3
	addi	t3, a0, 128
	add	a4, s2, a3
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a1, 72(sp)                      # 8-byte Folded Spill
	add	s9, s10, a1
	addi	t2, a0, 256
	add	a5, s2, a1
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	add	ra, s10, a2
	addi	t1, a0, 384
	add	a1, s2, a2
	sd	a1, 184(sp)                     # 8-byte Folded Spill
	mv	a3, s1
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	add	s1, s1, s10
	addi	t0, a0, 512
	add	a3, a3, s2
	sd	a3, 200(sp)                     # 8-byte Folded Spill
	mv	a2, a7
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	add	a6, s10, a7
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	addi	a7, a0, 640
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	add	s0, s2, a2
	sd	s0, 224(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	sd	t4, 96(sp)                      # 8-byte Folded Spill
	add	s6, s10, t4
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a2, a0, 768
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	add	a5, s2, t4
	sd	a5, 232(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	sd	t5, 80(sp)                      # 8-byte Folded Spill
	add	t0, s10, t5
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a1, a0, 896
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	sd	t0, 24(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	add	a1, s2, t5
	sd	a1, 240(sp)                     # 8-byte Folded Spill
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t4, s3, -1024
	add	s4, s10, t4
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	addi	a1, a0, 1024
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, t4
	sd	a1, 216(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t5, s3, -896
	add	s0, s10, t5
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a1, a0, 1152
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, t5
	sd	a1, 208(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t1, s3, -768
	add	a7, s10, t1
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	addi	a1, a0, 1280
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, t1
	sd	a1, 192(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t2, s3, -640
	add	a6, s10, t2
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	addi	a1, a0, 1408
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, t2
	sd	a1, 176(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t6, s3, -512
	add	a4, s10, t6
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a1, a0, 1536
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, t6
	sd	a1, 168(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	t3, s3, -384
	add	a3, s10, t3
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a1, a0, 1664
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, t3
	sd	a1, 152(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addiw	a5, s3, -256
	add	a2, s10, a5
	sd	a5, 56(sp)                      # 8-byte Folded Spill
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a1, a0, 1792
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addiw	s3, s3, -128
	add	s10, s10, s3
	addi	a0, a0, 1920
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, a5
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	sd	s10, 40(sp)                     # 8-byte Folded Spill
	#APP
	vle32.v	v2, (a0)
	#NO_APP
.Lpcrel_hi12:
	auipc	a0, %pcrel_hi(DB)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi12)
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	add	a1, s2, s3
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	li	s8, 32
	#APP
	vsetvli	zero, s8, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s11)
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
	addi	a1, a0, 128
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
	vle32.v	v1, (s9)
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
	vle32.v	v1, (ra)
	#NO_APP
	addi	a1, a0, 384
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
	vle32.v	v1, (s1)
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
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	addi	a1, a0, 640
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
	vle32.v	v1, (s6)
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
	vle32.v	v1, (t0)
	#NO_APP
	addi	a1, a0, 896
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
	vle32.v	v1, (s4)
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
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a1, a0, 1152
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
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	mv	t0, a6
	addi	a1, a0, 1408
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
	addi	a1, a0, 1536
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
	addi	a1, a0, 1664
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
	addi	a1, a0, 1792
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfadd.vv	v3, v2, v1
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	a0, a0, 1920
	#APP
	vle32.v	v1, (s10)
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
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	add	s10, s10, s5
	#APP
	vsetvli	zero, s8, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(DG)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi13)
	ld	s8, 64(sp)                      # 8-byte Folded Reload
	add	s8, s8, s5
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
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a1, a0, 128
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	a1, 72(sp)                      # 8-byte Folded Reload
	add	a1, a1, s5
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s7, a0, 256
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s7)
	#NO_APP
	ld	s11, 88(sp)                     # 8-byte Folded Reload
	add	s11, s11, s5
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s7, a0, 384
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s7)
	#NO_APP
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	add	ra, ra, s5
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s1, a0, 512
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	ld	a6, 112(sp)                     # 8-byte Folded Reload
	add	a6, a6, s5
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s7, a0, 640
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s7)
	#NO_APP
	ld	s9, 96(sp)                      # 8-byte Folded Reload
	add	s9, s9, s5
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s6, a0, 768
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s6)
	#NO_APP
	ld	s7, 80(sp)                      # 8-byte Folded Reload
	add	s7, s7, s5
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	ld	a5, 24(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s6, a0, 896
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s6)
	#NO_APP
	add	t4, t4, s5
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s4, a0, 1024
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s4)
	#NO_APP
	add	t5, t5, s5
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a0, 1152
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	add	t1, t1, s5
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a0, 1280
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	add	t2, t2, s5
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a0, 1408
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	add	t6, t6, s5
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a0, 1536
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	add	t3, t3, s5
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a0, 1664
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	ld	t0, 56(sp)                      # 8-byte Folded Reload
	add	t0, t0, s5
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, a0, 1792
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	add	s4, s5, s3
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	ld	a2, 40(sp)                      # 8-byte Folded Reload
	#APP
	vle32.v	v2, (a2)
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
	li	a7, 32
	#APP
	vsetvli	zero, a7, e32, m1, ta, ma
	#NO_APP
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vle32.v	v2, (s10)
	#NO_APP
.Lpcrel_hi14:
	auipc	a0, %pcrel_hi(S2)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi14)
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
	ld	a2, 144(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (s8)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	s0, s1, 128
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (s0)
	#NO_APP
	ld	s3, 160(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a1, s1, 256
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	s8, 184(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s8)
	#NO_APP
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a1, s1, 384
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	s10, 200(sp)                    # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	#APP
	vle32.v	v2, (ra)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a1, s1, 512
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	s11, 224(sp)                    # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	addi	a1, s1, 640
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfadd.vv	v2, v1, v3
	#NO_APP
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	ld	ra, 232(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	#APP
	vle32.v	v2, (s9)
	#NO_APP
	addi	a1, s1, 768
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
	ld	s9, 240(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	addi	a1, s1, 896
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
	ld	s7, 216(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s7)
	#NO_APP
	#APP
	vle32.v	v2, (t4)
	#NO_APP
	addi	a1, s1, 1024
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
	ld	t4, 208(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	addi	a1, s1, 1152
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
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	addi	a1, s1, 1280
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
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	addi	a1, s1, 1408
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
	ld	a4, 168(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	addi	a1, s1, 1536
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
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (t3)
	#NO_APP
	addi	a1, s1, 1664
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
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (t0)
	#NO_APP
	addi	a1, s1, 1792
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
	ld	t0, 120(sp)                     # 8-byte Folded Reload
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	addi	a1, s1, 1920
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
	#APP
	vsetvli	zero, a7, e32, m1, ta, ma
	#NO_APP
	li	a6, 32
	#APP
	vle32.v	v1, (s6)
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
	vle32.v	v1, (a2)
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
	vle32.v	v1, (s3)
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
	vle32.v	v1, (s8)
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
	vle32.v	v1, (s10)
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
	vle32.v	v1, (s11)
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
	vle32.v	v1, (ra)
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
	vle32.v	v1, (s9)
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
	vle32.v	v1, (s7)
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
	vle32.v	v1, (s0)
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
	vle32.v	v1, (a3)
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
	vle32.v	v1, (a0)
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
	vle32.v	v1, (a5)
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
	vle32.v	v1, (t0)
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
	vsetvli	zero, a6, e32, m1, ta, ma
	#NO_APP
	li	a4, 1
	slli	a4, a4, 11
	lui	a5, 270336
	fmv.w.x	fa5, a5
	mv	a5, s1
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	flw	fa4, 0(a3)
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	#APP
	vlse32.v	v2, (s2), a4
	#NO_APP
	flw	fa4, 0(a1)
	addi	a1, a1, 4
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vlse32.v	v4, (s5), a4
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
	addi	s5, s5, 4
	addi	s2, s2, 4
	add	a0, s1, a4
	addi	a3, a3, 4
	bne	a5, a0, .LBB0_7
# %bb.8:
	ld	ra, 344(sp)                     # 8-byte Folded Reload
	ld	s0, 336(sp)                     # 8-byte Folded Reload
	ld	s1, 328(sp)                     # 8-byte Folded Reload
	ld	s2, 320(sp)                     # 8-byte Folded Reload
	ld	s3, 312(sp)                     # 8-byte Folded Reload
	ld	s4, 304(sp)                     # 8-byte Folded Reload
	ld	s5, 296(sp)                     # 8-byte Folded Reload
	ld	s6, 288(sp)                     # 8-byte Folded Reload
	ld	s7, 280(sp)                     # 8-byte Folded Reload
	ld	s8, 272(sp)                     # 8-byte Folded Reload
	ld	s9, 264(sp)                     # 8-byte Folded Reload
	ld	s10, 256(sp)                    # 8-byte Folded Reload
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 352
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
