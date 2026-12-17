	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0xc987a238                      # float -1111111
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -32
	sd	s0, 24(sp)                      # 8-byte Folded Spill
	sd	s1, 16(sp)                      # 8-byte Folded Spill
	sd	s2, 8(sp)                       # 8-byte Folded Spill
	sd	s3, 0(sp)                       # 8-byte Folded Spill
	li	a7, 0
	li	a6, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
	li	a2, 8
.Lpcrel_hi2:
	auipc	a4, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi3:
	auipc	a5, %pcrel_hi(DX)
	addi	t0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s3, a1, %pcrel_lo(.Lpcrel_hi1)
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a4)
	addi	a5, a5, %pcrel_lo(.Lpcrel_hi3)
	lui	t2, 16
	lui	t3, 4
	li	t4, 32
	li	t1, 4
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	li	t5, 0
	mv	t6, t0
	mv	s2, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a1, 64
	mv	a0, t6
	mv	s0, s2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a4, s3, s0
	add	s1, a5, s0
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a3, a4, 64
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vlse32.v	v3, (a3), a2
	#NO_APP
	addi	a3, a4, 4
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	#APP
	vmnot.m	v29, v30
	#NO_APP
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	#APP
	vlse32.v	v1, (a3), a2
	#NO_APP
	addi	a3, a4, 68
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	#APP
	vmnot.m	v27, v29
	#NO_APP
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	#APP
	vlse32.v	v3, (a3), a2
	#NO_APP
	addi	a3, s1, 64
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	#APP
	vmnot.m	v27, v28
	#NO_APP
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	#APP
	vmnot.m	v31, v27
	#NO_APP
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vlse32.v	v2, (s1), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vsse32.v	v3, (s1), a2, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a3), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a3), a2, v0.t
	#NO_APP
	addi	a3, s1, 4
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a3), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a3), a2, v0.t
	#NO_APP
	addi	a3, s1, 68
	#APP
	vmmv.m	v0, v28
	vlse32.v	v2, (a3), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vsse32.v	v3, (a3), a2, v0.t
	#NO_APP
	addi	a3, a4, 128
	#APP
	vlse32.v	v1, (a3), a2
	#NO_APP
	addi	a3, a4, 192
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vlse32.v	v3, (a3), a2
	#NO_APP
	addi	a3, a4, 132
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v30, v4, v3
	#NO_APP
	#APP
	vmnot.m	v29, v30
	#NO_APP
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	#APP
	vlse32.v	v1, (a3), a2
	#NO_APP
	addi	a3, a0, 32
	addi	a4, a4, 196
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v2, v4, v3, v0
	#NO_APP
	#APP
	vmflt.vv	v29, v2, v1
	#NO_APP
	#APP
	vmnot.m	v27, v29
	#NO_APP
	#APP
	vmand.mm	v26, v28, v27
	#NO_APP
	#APP
	vlse32.v	v3, (a4), a2
	#NO_APP
	addi	a4, s1, 128
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v4, v2, v1, v0
	#NO_APP
	#APP
	vmflt.vv	v28, v4, v3
	#NO_APP
	#APP
	vmnot.m	v27, v28
	#NO_APP
	#APP
	vmand.mm	v25, v26, v27
	#NO_APP
	#APP
	vmor.mm	v27, v31, v30
	#NO_APP
	#APP
	vmor.mm	v31, v27, v29
	#NO_APP
	#APP
	vmor.mm	v27, v31, v28
	#NO_APP
	#APP
	vmnot.m	v31, v27
	#NO_APP
	#APP
	vmor.mm	v27, v25, v31
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 192
	#APP
	vmmv.m	v0, v27
	vlse32.v	v2, (a4), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vsse32.v	v3, (a4), a2, v0.t
	#NO_APP
	addi	a4, s1, 132
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v27, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v27, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a3), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a3), a2, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a4), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a4), a2, v0.t
	#NO_APP
	addi	a3, s1, 196
	#APP
	vmmv.m	v0, v28
	vlse32.v	v2, (a3), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vsse32.v	v3, (a3), a2, v0.t
	#NO_APP
	addi	s0, s0, 1024
	addi	a1, a1, -1
	addi	a0, a0, 256
	bnez	a1, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	t5, t5, 1
	add	s2, s2, t2
	add	t6, t6, t3
	bne	t5, t4, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	addiw	a6, a6, 1
	addi	a7, a7, 256
	addi	t0, t0, 64
	bne	a6, t1, .LBB0_1
# %bb.6:
	ld	s0, 24(sp)                      # 8-byte Folded Reload
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	ld	s2, 8(sp)                       # 8-byte Folded Reload
	ld	s3, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2097152
	.size	I, 2097152

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	524288
	.size	DY, 524288

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	524288
	.size	Y, 524288

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym DY
	.addrsig_sym DX
