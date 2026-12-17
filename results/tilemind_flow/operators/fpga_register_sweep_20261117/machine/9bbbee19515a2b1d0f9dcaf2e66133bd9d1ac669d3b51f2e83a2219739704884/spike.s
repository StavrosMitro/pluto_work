	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -32
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	sd	s1, 16(sp)                      # 8-byte Folded Spill
	sd	s2, 8(sp)                       # 8-byte Folded Spill
	sd	s3, 0(sp)                       # 8-byte Folded Spill
	li	s1, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DX)
	lui	a6, 260096
	lui	a3, 268288
	lui	a4, 270336
	lui	a5, 271360
	lui	s0, 272384
	lui	a2, 272896
	li	t0, 96
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi1)
	fmv.w.x	fa5, a6
	fmv.w.x	fa4, a3
	fmv.w.x	fa3, a4
	fmv.w.x	fa2, a5
	fmv.w.x	fa1, s0
	fmv.w.x	fa0, a2
	addi	a6, a1, 64
	addi	t2, t1, 64
	addi	a7, a1, 128
	addi	t3, t1, 128
	addi	a5, a1, 192
	addi	t4, t1, 192
	addi	a2, a1, 256
	addi	t5, t1, 256
	addi	a3, a1, 320
	addi	t6, t1, 320
	addi	a4, a1, 384
	addi	s2, t1, 384
	addi	s3, t1, 400
	mv	s0, t1
	li	a0, 0
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	fcvt.s.wu	ft0, a0
	#APP
	vid.v	v1
	vadd.vx	v1, v1, s1
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, ft0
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
	vle32.v	v2, (t1)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	ft1, 0(s0)
	#APP
	vfmv.v.f	v4, ft1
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
	vadd.vx	v2, v2, s1
	vfcvt.f.x.v	v2, v2
	#NO_APP
	#APP
	vfmv.v.f	v3, fa4
	#NO_APP
	#APP
	vfadd.vv	v4, v2, v3
	#NO_APP
	#APP
	vfmv.v.f	v2, ft0
	#NO_APP
	#APP
	vmfeq.vv	v31, v4, v2
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v2, (a6)
	#NO_APP
	#APP
	vle32.v	v3, (t2)
	#NO_APP
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	flw	ft1, 0(s0)
	#APP
	vfmv.v.f	v5, ft1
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
	vadd.vx	v3, v3, s1
	vfcvt.f.x.v	v3, v3
	#NO_APP
	#APP
	vfmv.v.f	v4, fa3
	#NO_APP
	#APP
	vfadd.vv	v5, v3, v4
	#NO_APP
	#APP
	vfmv.v.f	v3, ft0
	#NO_APP
	#APP
	vmfeq.vv	v31, v5, v3
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v3, (a7)
	#NO_APP
	#APP
	vle32.v	v4, (t3)
	#NO_APP
	#APP
	vfmv.v.f	v5, fa5
	#NO_APP
	flw	ft1, 0(s0)
	#APP
	vfmv.v.f	v6, ft1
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
	vid.v	v4
	vadd.vx	v4, v4, s1
	vfcvt.f.x.v	v4, v4
	#NO_APP
	#APP
	vfmv.v.f	v5, fa2
	#NO_APP
	#APP
	vfadd.vv	v6, v4, v5
	#NO_APP
	#APP
	vfmv.v.f	v4, ft0
	#NO_APP
	#APP
	vmfeq.vv	v31, v6, v4
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v4, (a5)
	#NO_APP
	#APP
	vle32.v	v5, (t4)
	#NO_APP
	#APP
	vfmv.v.f	v6, fa5
	#NO_APP
	flw	ft1, 0(s0)
	#APP
	vfmv.v.f	v7, ft1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v8, v6, v7, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v6, v5, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v8, v4, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v6, v5, v7, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v5, v4, v6, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v5, v8, v0
	#NO_APP
	#APP
	vid.v	v5
	vadd.vx	v5, v5, s1
	vfcvt.f.x.v	v5, v5
	#NO_APP
	#APP
	vfmv.v.f	v6, fa1
	#NO_APP
	#APP
	vfadd.vv	v7, v5, v6
	#NO_APP
	#APP
	vfmv.v.f	v5, ft0
	#NO_APP
	#APP
	vmfeq.vv	v31, v7, v5
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v5, (a2)
	#NO_APP
	#APP
	vle32.v	v6, (t5)
	#NO_APP
	#APP
	vfmv.v.f	v7, fa5
	#NO_APP
	flw	ft1, 0(s0)
	#APP
	vfmv.v.f	v8, ft1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v9, v7, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v7, v6, v9, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v9, v5, v7, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v7, v6, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v6, v5, v7, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v6, v9, v0
	#NO_APP
	#APP
	vid.v	v6
	vadd.vx	v6, v6, s1
	vfcvt.f.x.v	v6, v6
	#NO_APP
	#APP
	vfmv.v.f	v7, fa0
	#NO_APP
	#APP
	vfadd.vv	v8, v6, v7
	#NO_APP
	#APP
	vfmv.v.f	v6, ft0
	#NO_APP
	#APP
	vmfeq.vv	v31, v8, v6
	#NO_APP
	#APP
	vmnot.m	v30, v31
	#NO_APP
	#APP
	vle32.v	v6, (a3)
	#NO_APP
	#APP
	vle32.v	v7, (t6)
	#NO_APP
	#APP
	vfmv.v.f	v8, fa5
	#NO_APP
	flw	ft1, 0(s0)
	#APP
	vfmv.v.f	v9, ft1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfsub.vv	v10, v8, v9, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfmul.vv	v8, v7, v10, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vfadd.vv	v10, v6, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfmul.vv	v8, v7, v9, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfsub.vv	v7, v6, v8, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v6, v7, v10, v0
	#NO_APP
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	#APP
	vse32.v	v2, (a6)
	#NO_APP
	#APP
	vse32.v	v3, (a7)
	#NO_APP
	#APP
	vse32.v	v4, (a5)
	#NO_APP
	#APP
	vse32.v	v5, (a2)
	#NO_APP
	#APP
	vse32.v	v6, (a3)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	#APP
	vid.v	v1
	vadd.vx	v1, v1, t0
	vfcvt.f.x.v	v1, v1
	#NO_APP
	#APP
	vfmv.v.f	v2, ft0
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
	vle32.v	v2, (s2)
	#NO_APP
	#APP
	vfmv.v.f	v3, fa5
	#NO_APP
	flw	ft0, 0(s0)
	#APP
	vfmv.v.f	v4, ft0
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
	addi	s0, s0, 4
	addi	a0, a0, 1
	bne	s0, s3, .LBB0_1
# %bb.2:
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	lui	a0, 273536
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	fmv.w.x	fa5, a0
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v4, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v5, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v6, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v7, v1, v2
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vfdiv.vv	v8, v1, v2
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	#APP
	vse32.v	v4, (a6)
	#NO_APP
	#APP
	vse32.v	v5, (a7)
	#NO_APP
	#APP
	vse32.v	v6, (a5)
	#NO_APP
	#APP
	vse32.v	v7, (a2)
	#NO_APP
	#APP
	vse32.v	v8, (a3)
	#NO_APP
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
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
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	ld	s2, 8(sp)                       # 8-byte Folded Reload
	ld	s3, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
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
