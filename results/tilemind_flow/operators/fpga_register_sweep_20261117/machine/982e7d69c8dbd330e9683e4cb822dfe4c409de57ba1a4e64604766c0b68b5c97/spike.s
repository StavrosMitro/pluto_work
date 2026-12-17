	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -16
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	sd	s1, 0(sp)                       # 8-byte Folded Spill
	li	a7, 0
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	a6, 1
	li	t6, 16
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(Y)
	li	a3, 8
	lui	t4, 16
	addi	t2, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t3, a1, %pcrel_lo(.Lpcrel_hi1)
	lui	t5, 4
	lui	t0, 256
	lui	t1, 64
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	mv	a1, t3
	mv	a4, t2
	mv	a5, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a0, 64
	mv	a2, a1
	mv	s0, a4
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (s0), a3
	#NO_APP
	addi	s1, s0, 64
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 4
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 68
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 128
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 192
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 132
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 196
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, a2, 32
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	s1, s0, 256
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 320
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 260
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 324
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, a2, 64
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	s1, s0, 384
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 448
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 388
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 452
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, a2, 96
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	s1, s0, 512
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 576
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 516
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 580
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, a2, 128
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	s1, s0, 640
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 704
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 644
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 708
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, a2, 160
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	s1, s0, 768
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 832
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 772
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 836
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, a2, 192
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	s1, s0, 896
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 960
	#APP
	vlse32.v	v2, (s1), a3
	#NO_APP
	addi	s1, s0, 900
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	addi	s1, s0, 964
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a3
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	addi	s1, a2, 224
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	addi	s0, s0, 1024
	addi	a0, a0, -1
	addi	a2, a2, 256
	bnez	a0, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	a5, a5, 1
	add	a4, a4, t4
	add	a1, a1, t5
	bne	a5, t6, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a7, a7, 16
	addi	t6, t6, 16
	add	t2, t2, t0
	andi	a0, a6, 1
	add	t3, t3, t1
	li	a6, 0
	bnez	a0, .LBB0_1
# %bb.6:
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	ld	s1, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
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

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	524288
	.size	Y, 524288

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	2097152
	.size	DX, 2097152

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	524288
	.size	DY, 524288

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Y
