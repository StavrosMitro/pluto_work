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
	vsetvli	zero, a6, e32, m2, ta, ma
	#NO_APP
	fcvt.s.wu	fa2, a0
	#APP
	vid.v	v2
	vadd.vx	v2, v2, a3
	vfcvt.f.x.v	v2, v2
	#NO_APP
	#APP
	vfmv.v.f	v4, fa2
	#NO_APP
	#APP
	vmfeq.vv	v31, v2, v4
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	#APP
	vle32.v	v4, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v6, fa5
	#NO_APP
	flw	fa1, 0(a1)
	#APP
	vfmv.v.f	v8, fa1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v10, v6, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v6, v4, v10, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v10, v2, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v6, v4, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v4, v2, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v4, v10, v0
	#NO_APP
	#APP
	vid.v	v4
	vadd.vx	v4, v4, a3
	vfcvt.f.x.v	v4, v4
	#NO_APP
	#APP
	vfmv.v.f	v6, fa4
	#NO_APP
	#APP
	vfadd.vv	v8, v4, v6
	#NO_APP
	#APP
	vfmv.v.f	v4, fa2
	#NO_APP
	#APP
	vmfeq.vv	v31, v8, v4
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v4, (a4)
	#NO_APP
	#APP
	vle32.v	v6, (t0)
	#NO_APP
	#APP
	vfmv.v.f	v8, fa5
	#NO_APP
	flw	fa1, 0(a1)
	#APP
	vfmv.v.f	v10, fa1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v12, v8, v10, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v8, v6, v12, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v12, v4, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v8, v6, v10, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v6, v4, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v6, v12, v0
	#NO_APP
	#APP
	vid.v	v6
	vadd.vx	v6, v6, a3
	vfcvt.f.x.v	v6, v6
	#NO_APP
	#APP
	vfmv.v.f	v8, fa3
	#NO_APP
	#APP
	vfadd.vv	v10, v6, v8
	#NO_APP
	#APP
	vfmv.v.f	v6, fa2
	#NO_APP
	#APP
	vmfeq.vv	v31, v10, v6
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v6, (a5)
	#NO_APP
	#APP
	vle32.v	v8, (t1)
	#NO_APP
	#APP
	vfmv.v.f	v10, fa5
	#NO_APP
	flw	fa1, 0(a1)
	#APP
	vfmv.v.f	v12, fa1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v14, v10, v12, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v10, v8, v14, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v14, v6, v10, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v10, v8, v12, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v8, v6, v10, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v6, v8, v14, v0
	#NO_APP
	#APP
	vse32.v	v2, (a2)
	#NO_APP
	#APP
	vse32.v	v4, (a4)
	#NO_APP
	#APP
	vse32.v	v6, (a5)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m2, ta, ma
	#NO_APP
	#APP
	vid.v	v2
	vadd.vx	v2, v2, a7
	vfcvt.f.x.v	v2, v2
	#NO_APP
	#APP
	vfmv.v.f	v4, fa2
	#NO_APP
	#APP
	vmfeq.vv	v31, v2, v4
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	#APP
	vle32.v	v4, (t2)
	#NO_APP
	#APP
	vfmv.v.f	v6, fa5
	#NO_APP
	flw	fa2, 0(a1)
	#APP
	vfmv.v.f	v8, fa2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v10, v6, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v6, v4, v10, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v10, v2, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v6, v4, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v4, v2, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v4, v10, v0
	#NO_APP
	#APP
	vse32.v	v2, (t5)
	#NO_APP
	addi	a1, a1, 4
	addi	a0, a0, 1
	bne	a1, t3, .LBB0_1
# %bb.2:
	li	a0, 32
	#APP
	vsetvli	zero, a0, e32, m2, ta, ma
	#NO_APP
	lui	a0, 273536
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	fmv.w.x	fa5, a0
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vfdiv.vv	v6, v2, v4
	#NO_APP
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vfdiv.vv	v8, v2, v4
	#NO_APP
	#APP
	vle32.v	v2, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vfdiv.vv	v10, v2, v4
	#NO_APP
	#APP
	vse32.v	v6, (a2)
	#NO_APP
	#APP
	vse32.v	v8, (a4)
	#NO_APP
	#APP
	vse32.v	v10, (a5)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m2, ta, ma
	#NO_APP
	#APP
	vle32.v	v2, (t5)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	#APP
	vfdiv.vv	v6, v2, v4
	#NO_APP
	#APP
	vse32.v	v6, (t5)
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
