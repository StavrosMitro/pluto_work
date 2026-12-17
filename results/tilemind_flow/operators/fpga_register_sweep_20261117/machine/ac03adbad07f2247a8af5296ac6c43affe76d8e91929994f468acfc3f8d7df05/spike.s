	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	li	a3, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
	li	a6, 32
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DX)
	lui	t0, 260096
	lui	a5, 270336
	lui	a4, 272384
	li	a7, 96
	addi	t4, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a2, a1, %pcrel_lo(.Lpcrel_hi1)
	fmv.w.x	fa5, t0
	fmv.w.x	fa4, a5
	fmv.w.x	fa3, a4
	addi	a4, a2, 128
	addi	t0, t4, 128
	addi	a5, a2, 256
	addi	t1, t4, 256
	addi	t5, a2, 384
	addi	t2, t4, 384
	addi	t3, t4, 400
	mv	a1, t4
	li	a0, 0
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetvli	zero, a6, e32, m1, ta, ma
	#NO_APP
	fcvt.s.wu	fa2, a0
	#APP
	vid.v	v1
	vadd.vx	v1, v1, a3
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa2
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
	vle32.v	v2, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa1, 0(a1)
	#APP
	vfmv.v.f	v4, fa1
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
	vid.v	v2
	vadd.vx	v2, v2, a3
	vfcvt.f.x.v	v2, v2
	#NO_APP
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vfadd.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmv.v.f	v2, fa2
	#NO_APP
	#APP
	vmfeq.vv	v31, v4, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vle32.v	v3, (t0)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	flw	fa1, 0(a1)
	#APP
	vfmv.v.f	v5, fa1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v6, v4, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v4, v3, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v6, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v4, v3, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v3, v2, v4, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v3, v6, v0
	#NO_APP
	#APP
	vid.v	v3
	vadd.vx	v3, v3, a3
	vfcvt.f.x.v	v3, v3
	#NO_APP
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vfadd.vv	v5, v3, v4
	#NO_APP
	#APP
	vfmv.v.f	v3, fa2
	#NO_APP
	#APP
	vmfeq.vv	v31, v5, v3
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	#APP
	vle32.v	v4, (t1)
	#NO_APP
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	flw	fa1, 0(a1)
	#APP
	vfmv.v.f	v6, fa1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v7, v5, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v5, v4, v7, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v7, v3, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v5, v4, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v4, v3, v5, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v4, v7, v0
	#NO_APP
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	#APP
	vse32.v	v2, (a4)
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, a7
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, fa2
	#NO_APP
	#APP
	vmfeq.vv	v31, v1, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vle32.v	v2, (t2)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	fa2, 0(a1)
	#APP
	vfmv.v.f	v4, fa2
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
	vse32.v	v1, (t5)
	#NO_APP
	addi	a1, a1, 4
	addi	a0, a0, 1
	bne	a1, t3, .LBB0_1
# %bb.2:
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	lui	a0, 273536
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	fmv.w.x	fa5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v4, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vse32.v	v4, (a4)
	#NO_APP
	#APP
	vse32.v	v5, (a5)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (t5)
	#NO_APP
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
