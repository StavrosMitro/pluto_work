	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -80
	sd	s0, 72(sp)                      # 8-byte Folded Spill
	sd	s1, 64(sp)                      # 8-byte Folded Spill
	sd	s2, 56(sp)                      # 8-byte Folded Spill
	sd	s3, 48(sp)                      # 8-byte Folded Spill
	sd	s4, 40(sp)                      # 8-byte Folded Spill
	sd	s5, 32(sp)                      # 8-byte Folded Spill
	sd	s6, 24(sp)                      # 8-byte Folded Spill
	sd	s7, 16(sp)                      # 8-byte Folded Spill
	sd	s8, 8(sp)                       # 8-byte Folded Spill
	li	t2, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DX)
	lui	a3, 260096
	li	a6, 16
	li	a7, 32
	li	t0, 48
	li	t1, 64
	li	t4, 80
	li	t5, 96
	addi	t6, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a2, a1, %pcrel_lo(.Lpcrel_hi1)
	fmv.w.x	fa5, a3
	addi	a0, a2, 64
	addi	s2, t6, 64
	addi	a1, a2, 128
	addi	s3, t6, 128
	addi	a3, a2, 192
	addi	s4, t6, 192
	addi	a5, a2, 256
	addi	s5, t6, 256
	addi	a4, a2, 320
	addi	s6, t6, 320
	addi	t3, a2, 384
	addi	s7, t6, 384
	addi	s8, t6, 400
	mv	s1, t6
	li	s0, 0
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	fcvt.s.wu	fa4, s0
	#APP
	vid.v	v1
	vadd.vx	v1, v1, t2
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vle32.v	v2, (t6)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa3, 0(s1)
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, a6
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vle32.v	v2, (s2)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa3, 0(s1)
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, a7
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vle32.v	v2, (s3)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa3, 0(s1)
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, t0
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vle32.v	v2, (s4)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa3, 0(s1)
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, t1
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vle32.v	v2, (s5)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa3, 0(s1)
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	#APP
	vse32.v	v1, (a5)
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, t4
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vle32.v	v2, (s6)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa3, 0(s1)
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, t5
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa4
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vle32.v	v2, (s7)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa4, 0(s1)
	#APP
	vfmv.v.f	v4, fa4
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v5, v3, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v3, v2, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v5, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v2, v1, v3, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v1, v2, v5, v0
	#NO_APP
	#APP
	vse32.v	v1, (t3)
	#NO_APP
	addi	s1, s1, 4
	addi	s0, s0, 1
	bne	s1, s8, .LBB0_1
# %bb.2:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	lui	s1, 273536
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	fmv.w.x	fa5, s1
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t3)
	#NO_APP
	ld	s0, 72(sp)                      # 8-byte Folded Reload
	ld	s1, 64(sp)                      # 8-byte Folded Reload
	ld	s2, 56(sp)                      # 8-byte Folded Reload
	ld	s3, 48(sp)                      # 8-byte Folded Reload
	ld	s4, 40(sp)                      # 8-byte Folded Reload
	ld	s5, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 24(sp)                      # 8-byte Folded Reload
	ld	s7, 16(sp)                      # 8-byte Folded Reload
	ld	s8, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 80
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	12800
	.size	DX, 12800

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	12800
	.size	DY, 12800

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym DX
	.addrsig_sym DY
