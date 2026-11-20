	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -256
	sd	ra, 248(sp)                     # 8-byte Folded Spill
	sd	s0, 240(sp)                     # 8-byte Folded Spill
	sd	s1, 232(sp)                     # 8-byte Folded Spill
	sd	s2, 224(sp)                     # 8-byte Folded Spill
	sd	s3, 216(sp)                     # 8-byte Folded Spill
	sd	s4, 208(sp)                     # 8-byte Folded Spill
	sd	s5, 200(sp)                     # 8-byte Folded Spill
	sd	s6, 192(sp)                     # 8-byte Folded Spill
	sd	s7, 184(sp)                     # 8-byte Folded Spill
	sd	s8, 176(sp)                     # 8-byte Folded Spill
	sd	s9, 168(sp)                     # 8-byte Folded Spill
	sd	s10, 160(sp)                    # 8-byte Folded Spill
	sd	s11, 152(sp)                    # 8-byte Folded Spill
	mv	s6, a6
	mv	s10, a4
	mv	s4, a3
	mv	s5, a2
	mv	s7, a1
	mv	s2, a0
	li	t3, 0
	ld	t2, 280(sp)
	ld	a6, 272(sp)
	ld	t1, 264(sp)
	ld	s9, 256(sp)
	li	a4, 32
	fmv.w.x	fa5, zero
	li	a0, 1
	#APP
	vsetvli	s0, a4, e32, m1, ta, ma
	#NO_APP
	slli	a2, s0, 11
	slli	a0, a0, 11
	li	t0, 512
	mv	a3, s2
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
	li	a1, 0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	mv	s1, a3
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (s1), a0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, s0
	add	s1, s1, a2
	bltu	a1, a4, .LBB0_2
# %bb.3:                                #   in Loop: Header=BB0_1 Depth=1
	#APP
	vfmv.f.s	fa4, v31
	#NO_APP
	slli	a1, t3, 2
	addi	t3, t3, 1
	add	a1, a1, t1
	fsw	fa4, 0(a1)
	addi	a3, a3, 4
	bne	t3, t0, .LBB0_1
# %bb.4:
	addi	a0, a7, 2047
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	flw	fa1, %pcrel_lo(.Lpcrel_hi0)(a1)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	flw	fa0, %pcrel_lo(.Lpcrel_hi1)(a1)
	addi	a0, a0, 1
	lui	a1, 249856
	fmv.w.x	fa4, a1
	mv	a4, a5
.LBB0_5:                                # =>This Inner Loop Header: Depth=1
	flw	fa3, 0(t1)
	flw	fa2, 0(a7)
	fmul.s	fa3, fa3, fa4
	fmul.s	fa2, fa2, fa1
	fsw	fa3, 0(a4)
	fmul.s	fa3, fa3, fa0
	fadd.s	fa3, fa3, fa2
	fsw	fa3, 0(a7)
	addi	a7, a7, 4
	addi	a4, a4, 4
	addi	t1, t1, 4
	bne	a7, a0, .LBB0_5
# %bb.6:
	li	t1, 0
	li	a3, 1
	li	a4, 32
	lui	a0, 249856
	slli	a3, a3, 11
	fmv.w.x	fa4, a0
	li	a7, 512
	mv	s1, s2
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
	li	a1, 0
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	slli	t0, t1, 2
	add	a0, a5, t0
	flw	fa3, 0(a0)
	mv	a0, s1
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	#APP
	vlse32.v	v0, (a0), a3
	vfsub.vf	v0, v0, fa3
	vfmul.vv	v0, v0, v0
	vfredosum.vs	v31, v0, v31

	#NO_APP
	add	a1, a1, s0
	add	a0, a0, a2
	bltu	a1, a4, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_7 Depth=1
	#APP
	vfmv.f.s	fa3, v31
	#NO_APP
	add	a0, a6, t0
	add	t0, t0, s6
	addi	t1, t1, 1
	fsw	fa3, 0(a0)
	fmul.s	fa3, fa3, fa4
	fsw	fa3, 0(t0)
	addi	s1, s1, 4
	bne	t1, a7, .LBB0_7
# %bb.10:
	fsw	fa0, 16(sp)                     # 4-byte Folded Spill
	fsw	fa1, 20(sp)                     # 4-byte Folded Spill
	sd	a5, 24(sp)                      # 8-byte Folded Spill
	addi	s3, t2, 2047
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	ld	s8, %pcrel_lo(.Lpcrel_hi2)(a0)
	addi	s3, s3, 1
	lui	a0, 260096
	fmv.w.x	fa5, a0
	fsw	fa5, 144(sp)                    # 4-byte Folded Spill
	mv	s1, s6
	mv	s11, t2
	mv	s0, t2
.LBB0_11:                               # =>This Inner Loop Header: Depth=1
	lw	a0, 0(s1)
	call	__extendsfdf2
	mv	a1, s8
	call	__adddf3
	call	__truncdfsf2
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	flw	fa4, 144(sp)                    # 4-byte Folded Reload
	fdiv.s	fa5, fa4, fa5
	fsw	fa5, 0(s0)
	addi	s0, s0, 4
	addi	s1, s1, 4
	bne	s0, s3, .LBB0_11
# %bb.12:
	li	s0, 512
	#APP
	vsetvli	a6, s0, e32, m4, ta, ma
	#NO_APP
	slli	t4, a6, 2
	bltu	s0, t4, .LBB0_16
# %bb.13:
	li	a2, 0
	li	t3, 0
	slli	a0, a6, 4
	sd	a6, 8(sp)                       # 8-byte Folded Spill
	slli	a6, a6, 3
	add	a1, s2, t4
	sd	a1, 136(sp)                     # 8-byte Folded Spill
	ld	s3, 24(sp)                      # 8-byte Folded Reload
	add	a1, s3, t4
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	add	a1, s11, t4
	sd	a1, 120(sp)                     # 8-byte Folded Spill
	add	a1, s5, t4
	sd	a1, 112(sp)                     # 8-byte Folded Spill
	add	a1, s4, t4
	sd	a1, 104(sp)                     # 8-byte Folded Spill
	add	a1, s10, t4
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	add	a1, s7, t4
	sd	a1, 88(sp)                      # 8-byte Folded Spill
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	sub	t2, a0, t4
	add	a0, s2, a6
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	add	a0, s3, a6
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	add	a0, s11, a6
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	add	a0, s5, a6
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	add	a0, s4, a6
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	add	a0, s10, a6
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	add	a6, a6, s7
	sd	a6, 32(sp)                      # 8-byte Folded Spill
	add	a6, s2, t2
	mv	t6, s3
	add	s3, s3, t2
	add	s8, s11, t2
	add	a7, s5, t2
	add	t0, s4, t2
	add	t1, s10, t2
	add	t2, t2, s7
	mv	ra, s4
	flw	fa2, 20(sp)                     # 4-byte Folded Reload
	flw	fa1, 16(sp)                     # 4-byte Folded Reload
.LBB0_14:                               # =>This Inner Loop Header: Depth=1
	add	s1, s2, a2
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a0, a0, a2
	mv	a1, s10
	ld	s10, 80(sp)                     # 8-byte Folded Reload
	add	s10, s10, a2
	add	a3, a6, a2
	add	s4, t6, a2
	add	t5, s11, a2
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	s1, s5, a2
	#APP
	vle32.v	v4, (a0)

	#NO_APP
	add	a0, ra, a2
	#APP
	vle32.v	v8, (s10)

	#NO_APP
	mv	s10, a1
	add	s0, a1, a2
	#APP
	vle32.v	v12, (a3)

	#NO_APP
	add	a3, s7, a2
	#APP
	vle32.v	v16, (s4)
	vfsub.vv	v0, v0, v16
	vle32.v	v16, (t5)
	vfmul.vv	v0, v0, v16
	vse32.v	v0, (s1)
	vle32.v	v16, (a0)
	vfmul.vv	v0, v0, v16
	vle32.v	v16, (s0)
	vfadd.vv	v0, v0, v16
	vse32.v	v0, (a3)

	#NO_APP
	ld	a1, 128(sp)                     # 8-byte Folded Reload
	add	a1, a1, a2
	ld	a3, 120(sp)                     # 8-byte Folded Reload
	add	a3, a3, a2
	ld	s1, 112(sp)                     # 8-byte Folded Reload
	add	s1, s1, a2
	ld	s0, 104(sp)                     # 8-byte Folded Reload
	add	s0, s0, a2
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a4, 88(sp)                      # 8-byte Folded Reload
	add	a4, a4, a2
	#APP
	vle32.v	v16, (a1)
	vfsub.vv	v4, v4, v16
	vle32.v	v16, (a3)
	vfmul.vv	v4, v4, v16
	vse32.v	v4, (s1)
	vle32.v	v16, (s0)
	vfmul.vv	v4, v4, v16
	vle32.v	v16, (a0)
	vfadd.vv	v4, v4, v16
	vse32.v	v4, (a4)

	#NO_APP
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	add	s1, s1, a2
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	add	a1, a1, a2
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	add	a3, a3, a2
	ld	a4, 48(sp)                      # 8-byte Folded Reload
	add	a4, a4, a2
	ld	a5, 40(sp)                      # 8-byte Folded Reload
	add	a5, a5, a2
	ld	a0, 32(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	#APP
	vle32.v	v16, (s1)
	vfsub.vv	v8, v8, v16
	vle32.v	v16, (a1)
	vfmul.vv	v8, v8, v16
	vse32.v	v8, (a3)
	vle32.v	v16, (a4)
	vfmul.vv	v8, v8, v16
	vle32.v	v16, (a5)
	vfadd.vv	v8, v8, v16
	vse32.v	v8, (a0)

	#NO_APP
	add	a0, s3, a2
	add	s1, s8, a2
	add	a3, a7, a2
	add	a4, t0, a2
	add	a5, t1, a2
	add	a1, t2, a2
	#APP
	vle32.v	v16, (a0)
	vfsub.vv	v12, v12, v16
	vle32.v	v16, (s1)
	vfmul.vv	v12, v12, v16
	vse32.v	v12, (a3)
	vle32.v	v16, (a4)
	vfmul.vv	v12, v12, v16
	vle32.v	v16, (a5)
	vfadd.vv	v12, v12, v16
	vse32.v	v12, (a1)

	#NO_APP
	add	t3, t3, t4
	add	a0, t4, t3
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	add	a2, a2, a1
	li	a1, 513
	bltu	a0, a1, .LBB0_14
# %bb.15:
	mv	t5, s11
	li	a0, 511
	mv	s4, ra
	li	s0, 512
	ld	a6, 8(sp)                       # 8-byte Folded Reload
	bgeu	a0, t3, .LBB0_17
	j	.LBB0_19
.LBB0_16:
	li	t3, 0
	mv	t5, s11
	ld	t6, 24(sp)                      # 8-byte Folded Reload
	flw	fa2, 20(sp)                     # 4-byte Folded Reload
	flw	fa1, 16(sp)                     # 4-byte Folded Reload
.LBB0_17:
	slli	s1, t3, 2
	add	a0, s7, s1
	add	a1, s10, s1
	add	a4, s4, s1
	add	a5, s5, s1
	add	a2, t5, s1
	add	a3, t6, s1
	add	s1, s1, s2
.LBB0_18:                               # =>This Inner Loop Header: Depth=1
	#APP
	vle32.v	v0, (s1)

	#NO_APP
	add	t3, t3, a6
	#APP
	vle32.v	v4, (a3)
	vfsub.vv	v0, v0, v4
	vle32.v	v4, (a2)
	vfmul.vv	v0, v0, v4
	vse32.v	v0, (a5)
	vle32.v	v4, (a4)
	vfmul.vv	v0, v0, v4
	vle32.v	v4, (a1)
	vfadd.vv	v0, v0, v4
	vse32.v	v0, (a0)

	#NO_APP
	add	a0, a0, t4
	add	a1, a1, t4
	add	a4, a4, t4
	add	a5, a5, t4
	add	a2, a2, t4
	add	a3, a3, t4
	add	s1, s1, t4
	bltu	t3, s0, .LBB0_18
.LBB0_19:
.Lpcrel_hi3:
	auipc	a0, %pcrel_hi(.LCPI0_3)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a0)
	addi	a0, s6, 2047
	addi	a0, a0, 1
.LBB0_20:                               # =>This Inner Loop Header: Depth=1
	flw	fa4, 0(s9)
	flw	fa3, 0(s6)
	addi	s6, s6, 4
	fmul.s	fa4, fa4, fa2
	fmul.s	fa3, fa3, fa5
	fmul.s	fa3, fa3, fa1
	fadd.s	fa4, fa4, fa3
	fsw	fa4, 0(s9)
	addi	s9, s9, 4
	bne	s6, a0, .LBB0_20
# %bb.21:
	li	a7, 0
	li	t0, 32
	li	a2, 1
	slli	t1, a2, 11
	li	a6, 512
.LBB0_22:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_23 Depth 2
	slli	a4, a7, 2
	add	t2, t6, a4
	add	t3, t5, a4
	add	a3, s4, a4
	add	s0, s10, a4
	li	a0, 1
.LBB0_23:                               #   Parent Loop BB0_22 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	sub	a1, t0, a0
	slli	a2, a0, 11
	#APP
	vsetvli	a1, a1, e32, m1, ta, ma
	#NO_APP
	add	a5, s2, a2
	add	s1, s5, a2
	flw	fa5, 0(t2)
	flw	fa4, 0(t3)
	flw	fa3, 0(a3)
	flw	fa2, 0(s0)
	add	a5, a5, a4
	add	s1, s1, a4
	add	a2, a2, s7
	add	a2, a2, a4
	#APP
	vlse32.v	v0, (a5), t1
	vfsub.vf	v0, v0, fa5
	vfmul.vf	v0, v0, fa4
	vsse32.v	v0, (s1), t1
	vfmul.vf	v0, v0, fa3
	vfadd.vf	v0, v0, fa2
	vsse32.v	v0, (a2), t1

	#NO_APP
	add	a0, a0, a1
	bltu	a0, t0, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=1
	addi	a7, a7, 1
	bne	a7, a6, .LBB0_22
# %bb.25:
	ld	ra, 248(sp)                     # 8-byte Folded Reload
	ld	s0, 240(sp)                     # 8-byte Folded Reload
	ld	s1, 232(sp)                     # 8-byte Folded Reload
	ld	s2, 224(sp)                     # 8-byte Folded Reload
	ld	s3, 216(sp)                     # 8-byte Folded Reload
	ld	s4, 208(sp)                     # 8-byte Folded Reload
	ld	s5, 200(sp)                     # 8-byte Folded Reload
	ld	s6, 192(sp)                     # 8-byte Folded Reload
	ld	s7, 184(sp)                     # 8-byte Folded Reload
	ld	s8, 176(sp)                     # 8-byte Folded Reload
	ld	s9, 168(sp)                     # 8-byte Folded Reload
	ld	s10, 160(sp)                    # 8-byte Folded Reload
	ld	s11, 152(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 256
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
