	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -48
	sd	s0, 40(sp)                      # 8-byte Folded Spill
	sd	s1, 32(sp)                      # 8-byte Folded Spill
	sd	s2, 24(sp)                      # 8-byte Folded Spill
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	sd	s4, 8(sp)                       # 8-byte Folded Spill
	li	t0, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	a1, 1
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(Y)
	lui	t5, 2
	li	t4, 16
	addi	t1, a0, %pcrel_lo(.Lpcrel_hi0)
	addiw	t3, a1, 128
	addi	t2, a2, %pcrel_lo(.Lpcrel_hi1)
	add	t3, t3, t1
	lui	a6, 32
	lui	a7, 8
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	li	a0, 0
	mv	t6, t2
	mv	a3, t3
	mv	s1, t1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a2, 16
	mv	a4, t6
	mv	a5, a3
	mv	a1, s1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	s0, a5, -128
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, a1, 128
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	addi	a1, a1, 256
	addi	a5, a5, 256
	addi	a2, a2, -1
	addi	a4, a4, 128
	bnez	a2, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	a0, a0, 1
	add	s1, s1, t5
	add	a3, a3, t5
	addi	t6, t6, 2047
	addi	t6, t6, 1
	bne	a0, t4, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	t0, t0, 1
	add	t1, t1, a6
	add	t3, t3, a6
	add	t2, t2, a7
	bne	t0, t4, .LBB0_1
# %bb.6:
	li	t2, 0
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(I)
	lui	a1, 1
.Lpcrel_hi3:
	auipc	a2, %pcrel_hi(Y)
	lui	s2, 2
	li	t6, 16
	lui	t0, 8
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi2)
	addiw	t3, a1, 192
	addi	a6, a2, %pcrel_lo(.Lpcrel_hi3)
	add	t3, t3, a7
	addi	t4, a6, 64
	addi	t5, a7, 64
	lui	t1, 32
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
	li	a2, 0
	mv	a5, t5
	mv	a3, t3
	mv	s3, t4
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
	li	a4, 16
	mv	s0, a5
	mv	s1, a3
	mv	a0, s3
.LBB0_9:                                #   Parent Loop BB0_7 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	a1, s1, -128
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	addi	a1, s0, 128
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	a4, a4, -1
	addi	a0, a0, 128
	addi	s1, s1, 256
	addi	s0, s0, 256
	bnez	a4, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_8 Depth=2
	addi	a2, a2, 1
	addi	s3, s3, 2047
	add	a3, a3, s2
	addi	s3, s3, 1
	add	a5, a5, s2
	bne	a2, t6, .LBB0_8
# %bb.11:                               #   in Loop: Header=BB0_7 Depth=1
	addi	t2, t2, 1
	add	t4, t4, t0
	add	t3, t3, t1
	add	t5, t5, t1
	bne	t2, t6, .LBB0_7
# %bb.12:
	lui	t3, 128
	lui	t4, 512
	lui	a0, 513
	li	s2, 16
	lui	s3, 2
	lui	t0, 8
	lui	t2, 32
	li	t1, 32
	add	t3, t3, a6
	add	t4, t4, a7
	addiw	t5, a0, 128
	add	t5, t5, a7
	li	t6, 16
.LBB0_13:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
	li	a0, 0
	mv	a5, t4
	mv	a3, t5
	mv	s4, t3
.LBB0_14:                               #   Parent Loop BB0_13 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	li	s0, 16
	mv	s1, a5
	mv	a4, a3
	mv	a1, s4
.LBB0_15:                               #   Parent Loop BB0_13 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	a2, a4, -128
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, s1, 128
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a1)
	#NO_APP
	addi	s0, s0, -1
	addi	a1, a1, 128
	addi	a4, a4, 256
	addi	s1, s1, 256
	bnez	s0, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	addi	a0, a0, 1
	addi	s4, s4, 2047
	add	a3, a3, s3
	addi	s4, s4, 1
	add	a5, a5, s3
	bne	a0, s2, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_13 Depth=1
	addi	t6, t6, 1
	add	t3, t3, t0
	add	t5, t5, t2
	add	t4, t4, t2
	bne	t6, t1, .LBB0_13
# %bb.18:
	lui	a0, 128
	lui	a1, 513
	lui	a2, 512
	li	t5, 16
	lui	t6, 2
	lui	t0, 8
	lui	t1, 32
	addiw	t2, a0, 64
	add	t2, t2, a6
	li	a6, 32
	addiw	t3, a1, 192
	addiw	a0, a2, 64
	add	t3, t3, a7
	add	a7, a7, a0
	li	t4, 16
.LBB0_19:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_20 Depth 2
                                        #       Child Loop BB0_21 Depth 3
	li	a4, 0
	mv	a1, a7
	mv	s1, t3
	mv	s2, t2
.LBB0_20:                               #   Parent Loop BB0_19 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
	li	s0, 16
	mv	a3, a1
	mv	a5, s1
	mv	a0, s2
.LBB0_21:                               #   Parent Loop BB0_19 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a2, a5, -128
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, a3, 128
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	addi	s0, s0, -1
	addi	a0, a0, 128
	addi	a5, a5, 256
	addi	a3, a3, 256
	bnez	s0, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	addi	a4, a4, 1
	addi	s2, s2, 2047
	add	s1, s1, t6
	addi	s2, s2, 1
	add	a1, a1, t6
	bne	a4, t5, .LBB0_20
# %bb.23:                               #   in Loop: Header=BB0_19 Depth=1
	addi	t4, t4, 1
	add	t2, t2, t0
	add	t3, t3, t1
	add	a7, a7, t1
	bne	t4, a6, .LBB0_19
# %bb.24:
	ld	s0, 40(sp)                      # 8-byte Folded Reload
	ld	s1, 32(sp)                      # 8-byte Folded Reload
	ld	s2, 24(sp)                      # 8-byte Folded Reload
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	ld	s4, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 48
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	4194304
	.size	I, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	1048576
	.size	Y, 1048576

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	1048576
	.size	DY, 1048576

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym Y
