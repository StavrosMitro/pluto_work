	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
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
	mv	s10, a5
	mv	s5, a4
	mv	s3, a3
	li	t6, 0
	ld	s6, 264(sp)
	ld	t2, 256(sp)
	ld	t5, 248(sp)
	ld	t1, 240(sp)
	li	s1, 32
	fmv.w.x	fa3, zero
	li	s0, 1
	#APP
	vsetvli	t3, s1, e32, m1, ta, ma
	#NO_APP
	slli	t4, t3, 11
	slli	s0, s0, 11
	li	t0, 512
	mv	s2, a0
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	li	a4, 0
	#APP
	vfmv.s.f	v31, fa3
	#NO_APP
	mv	a3, s2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (a3), s0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a4, a4, t3
	add	a3, a3, t4
	bltu	a4, s1, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	slli	a3, t6, 2
	addi	t6, t6, 1
	add	a3, a3, t5
	fsw	fa5, 0(a3)
	addi	s2, s2, 4
	bne	t6, t0, .LBB0_1
# %bb.4:
	addi	a3, a7, 2047
.Lpcrel_hi0:
	auipc	a4, %pcrel_hi(.LCPI0_0)
	flw	fa5, %pcrel_lo(.Lpcrel_hi0)(a4)
.Lpcrel_hi1:
	auipc	a4, %pcrel_hi(.LCPI0_1)
	flw	fa4, %pcrel_lo(.Lpcrel_hi1)(a4)
	addi	a3, a3, 1
	lui	a4, 249856
	fmv.w.x	fa2, a4
	mv	a4, s10
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa1, 0(t5)
	flw	fa0, 0(a7)
	fmul.s	fa1, fa1, fa2
	fmul.s	fa0, fa0, fa5
	fsw	fa1, 0(a4)
	fmul.s	fa1, fa1, fa4
	fadd.s	fa1, fa1, fa0
	fsw	fa1, 0(a7)
	addi	a7, a7, 4
	addi	a4, a4, 4
	addi	t5, t5, 4
	bne	a7, a3, .LBB0_5
# %bb.6:
	li	t5, 0
	li	s1, 1
	li	a4, 32
	lui	a3, 249856
	slli	s1, s1, 11
	fmv.w.x	fa2, a3
	li	a7, 512
	mv	t6, a0
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
	li	a3, 0
	#APP
	vfmv.s.f	v31, fa3
	#NO_APP
	slli	t0, t5, 2
	add	s0, s10, t0
	flw	fa1, 0(s0)
	mv	s0, t6
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s0), s1
	vfsub.vf	v0, v0, fa1
	vfmul.vv	v0, v0, v0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a3, a3, t3
	add	s0, s0, t4
	bltu	a3, a4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=1
	#APP
	vfmv.f.s	fa1, v31
	#NO_APP
	add	a3, t2, t0
	add	t0, t0, a6
	addi	t5, t5, 1
	fsw	fa1, 0(a3)
	fmul.s	fa1, fa1, fa2
	fsw	fa1, 0(t0)
	addi	t6, t6, 4
	bne	t5, a7, .LBB0_7
# %bb.10:
	addi	a3, s6, 2047
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(.LCPI0_2)
	fld	fa3, %pcrel_lo(.Lpcrel_hi2)(a4)
	addi	a3, a3, 1
	lui	a4, 260096
	fmv.w.x	fa2, a4
	mv	a4, a6
	mv	s1, s6
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	flw	fa1, 0(a4)
	fcvt.d.s	fa1, fa1
	fadd.d	fa1, fa1, fa3
	fcvt.s.d	fa1, fa1
	fsqrt.s	fa1, fa1
	fdiv.s	fa1, fa2, fa1
	fsw	fa1, 0(s1)
	addi	s1, s1, 4
	addi	a4, a4, 4
	bne	s1, a3, .LBB0_11
# %bb.12:
	li	a5, 512
	#APP
	vsetvli	t2, a5, e32, m4, ta, ma
	#NO_APP
	slli	t3, t2, 2
	bltu	a5, t3, .LBB0_16
# %bb.13:
	li	t5, 0
	li	t4, 0
	slli	a3, t2, 4
	sd	t2, 8(sp)                       # 8-byte Folded Spill
	slli	a7, t2, 3
	add	a4, a0, t3
	sd	a4, 120(sp)                     # 8-byte Folded Spill
	add	a4, s10, t3
	sd	a4, 112(sp)                     # 8-byte Folded Spill
	add	a4, s6, t3
	sd	a4, 104(sp)                     # 8-byte Folded Spill
	add	a4, a2, t3
	sd	a4, 96(sp)                      # 8-byte Folded Spill
	add	a4, s3, t3
	sd	a4, 88(sp)                      # 8-byte Folded Spill
	add	a4, s5, t3
	sd	a4, 80(sp)                      # 8-byte Folded Spill
	add	a4, a1, t3
	sd	a4, 72(sp)                      # 8-byte Folded Spill
	sd	a3, 128(sp)                     # 8-byte Folded Spill
	sub	s4, a3, t3
	add	a3, a0, a7
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	add	a3, s10, a7
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	add	a3, s6, a7
	sd	a3, 48(sp)                      # 8-byte Folded Spill
	add	a3, a2, a7
	sd	a3, 40(sp)                      # 8-byte Folded Spill
	add	a3, s3, a7
	sd	a3, 32(sp)                      # 8-byte Folded Spill
	add	a3, s5, a7
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	add	a7, a7, a1
	sd	a7, 16(sp)                      # 8-byte Folded Spill
	add	s7, a0, s4
	add	ra, s10, s4
	add	s8, s6, s4
	add	t6, a2, s4
	add	s2, s3, s4
	add	s11, s5, s4
	add	s4, s4, a1
.LBB0_14:                               # =>This Inner Loop Header: Depth=1
	add	t2, a0, t5
	mv	a3, s5
	ld	s5, 120(sp)                     # 8-byte Folded Reload
	add	s5, s5, t5
	ld	s9, 64(sp)                      # 8-byte Folded Reload
	add	s9, s9, t5
	add	t0, s7, t5
	add	a5, s10, t5
	add	a7, s6, t5
	#APP
	vle32.v	v0, (t2)

	#NO_APP
	add	s1, a2, t5
	#APP
	vle32.v	v4, (s5)

	#NO_APP
	mv	s5, a3
	add	s0, s3, t5
	#APP
	vle32.v	v8, (s9)

	#NO_APP
	add	a4, a3, t5
	#APP
	vle32.v	v12, (t0)

	#NO_APP
	add	a3, a1, t5
	#APP
	vle32.v	v16, (a5)
	vfsub.vv	v0, v0, v16
	vle32.v	v16, (a7)
	vfmul.vv	v0, v0, v16
	vse32.v	v0, (s1)
	vle32.v	v16, (s0)
	vfmul.vv	v0, v0, v16
	vle32.v	v16, (a4)
	vfadd.vv	v0, v0, v16
	vse32.v	v0, (a3)

	#NO_APP
	ld	t0, 112(sp)                     # 8-byte Folded Reload
	add	t0, t0, t5
	ld	a4, 104(sp)                     # 8-byte Folded Reload
	add	a4, a4, t5
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	add	a5, a5, t5
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	add	s1, s1, t5
	ld	s0, 80(sp)                      # 8-byte Folded Reload
	add	s0, s0, t5
	ld	a3, 72(sp)                      # 8-byte Folded Reload
	add	a3, a3, t5
	#APP
	vle32.v	v16, (t0)
	vfsub.vv	v4, v4, v16
	vle32.v	v16, (a4)
	vfmul.vv	v4, v4, v16
	vse32.v	v4, (a5)
	vle32.v	v16, (s1)
	vfmul.vv	v4, v4, v16
	vle32.v	v16, (s0)
	vfadd.vv	v4, v4, v16
	vse32.v	v4, (a3)

	#NO_APP
	ld	t0, 56(sp)                      # 8-byte Folded Reload
	add	t0, t0, t5
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, t5
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, t5
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	add	s1, s1, t5
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	add	s0, s0, t5
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	add	a3, a3, t5
	#APP
	vle32.v	v16, (t0)
	vfsub.vv	v8, v8, v16
	vle32.v	v16, (a4)
	vfmul.vv	v8, v8, v16
	vse32.v	v8, (a5)
	vle32.v	v16, (s1)
	vfmul.vv	v8, v8, v16
	vle32.v	v16, (s0)
	vfadd.vv	v8, v8, v16
	vse32.v	v8, (a3)

	#NO_APP
	add	t0, ra, t5
	add	a4, s8, t5
	add	a5, t6, t5
	add	s1, s2, t5
	add	s0, s11, t5
	add	a3, s4, t5
	#APP
	vle32.v	v16, (t0)
	vfsub.vv	v12, v12, v16
	vle32.v	v16, (a4)
	vfmul.vv	v12, v12, v16
	vse32.v	v12, (a5)
	vle32.v	v16, (s1)
	vfmul.vv	v12, v12, v16
	vle32.v	v16, (s0)
	vfadd.vv	v12, v12, v16
	vse32.v	v12, (a3)

	#NO_APP
	add	t4, t4, t3
	add	a3, t3, t4
	ld	a4, 128(sp)                     # 8-byte Folded Reload
	add	t5, t5, a4
	li	a4, 513
	bltu	a3, a4, .LBB0_14
# %bb.15:
	li	a3, 511
	li	a5, 512
	ld	t2, 8(sp)                       # 8-byte Folded Reload
	bgeu	a3, t4, .LBB0_17
	j	.LBB0_19
.LBB0_16:
	li	t4, 0
.LBB0_17:
	slli	s1, t4, 2
	add	a7, a1, s1
	add	t0, s5, s1
	add	t5, s3, s1
	add	s0, a2, s1
	add	a3, s6, s1
	add	a4, s10, s1
	add	s1, s1, a0
.LBB0_18:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	t4, t4, t2
	#APP
	vle32.v	v4, (a4)
	vfsub.vv	v0, v0, v4
	vle32.v	v4, (a3)
	vfmul.vv	v0, v0, v4
	vse32.v	v0, (s0)
	vle32.v	v4, (t5)
	vfmul.vv	v0, v0, v4
	vle32.v	v4, (t0)
	vfadd.vv	v0, v0, v4
	vse32.v	v0, (a7)

	#NO_APP
	add	a7, a7, t3
	add	t0, t0, t3
	add	t5, t5, t3
	add	s0, s0, t3
	add	a3, a3, t3
	add	a4, a4, t3
	add	s1, s1, t3
	bltu	t4, a5, .LBB0_18
.LBB0_19:
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(.LCPI0_3)
	flw	fa3, %pcrel_lo(.Lpcrel_hi3)(a3)
	addi	a3, a6, 2047
	addi	a3, a3, 1
.LBB0_20:                               # =>This Inner Loop Header: Depth=1
	flw	fa2, 0(t1)
	flw	fa1, 0(a6)
	addi	a6, a6, 4
	fmul.s	fa2, fa2, fa5
	fmul.s	fa1, fa1, fa3
	fmul.s	fa1, fa1, fa4
	fadd.s	fa2, fa2, fa1
	fsw	fa2, 0(t1)
	addi	t1, t1, 4
	bne	a6, a3, .LBB0_20
# %bb.21:
	li	a7, 0
	li	t0, 32
	li	t1, 1
	slli	t1, t1, 11
	li	a6, 512
.LBB0_22:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_23 Depth 2
	slli	a3, a7, 2
	add	t2, s10, a3
	add	t3, s6, a3
	add	t4, s3, a3
	add	t5, s5, a3
	li	a4, 1
.LBB0_23:                               #   Parent Loop BB0_22 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	sub	a5, t0, a4
	slli	s1, a4, 11
	#APP
	vsetvli	t6, a5, e32, m1, ta, ma
	#NO_APP
	add	s0, a0, s1
	add	a5, a2, s1
	flw	fa5, 0(t2)
	flw	fa4, 0(t3)
	flw	fa3, 0(t4)
	flw	fa2, 0(t5)
	add	s0, s0, a3
	add	a5, a5, a3
	add	s1, s1, a1
	add	s1, s1, a3
	#APP
	vlse32.v	v0, (s0), t1
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vsse32.v	v0, (a5), t1
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2
	vsse32.v	v0, (s1), t1

	#NO_APP
	add	a4, a4, t6
	bltu	a4, t0, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=1
	addi	a7, a7, 1
	bne	a7, a6, .LBB0_22
# %bb.25:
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
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
