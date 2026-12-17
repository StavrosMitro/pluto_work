	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -128
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	sd	s2, 96(sp)                      # 8-byte Folded Spill
	sd	s3, 88(sp)                      # 8-byte Folded Spill
	sd	s4, 80(sp)                      # 8-byte Folded Spill
	sd	s5, 72(sp)                      # 8-byte Folded Spill
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	sd	s7, 56(sp)                      # 8-byte Folded Spill
	sd	s8, 48(sp)                      # 8-byte Folded Spill
	sd	s9, 40(sp)                      # 8-byte Folded Spill
	sd	s10, 32(sp)                     # 8-byte Folded Spill
	sd	s11, 24(sp)                     # 8-byte Folded Spill
	li	a7, 0
	li	t6, 0
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
	lui	t3, 1
	li	t4, 17
	lui	t1, 2
	li	t2, 4
	addi	t0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a6, a1, %pcrel_lo(.Lpcrel_hi1)
	slli	t4, t4, 8
	addiw	s7, t3, 64
	addiw	s8, t3, 320
	addiw	s9, t3, 128
	addiw	a3, t3, 384
	addiw	a0, t3, 192
	addiw	a1, t3, 448
	lui	t5, 16
	lui	s2, 4
	li	s3, 32
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	li	s5, 0
	mv	s4, t0
	mv	s6, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	s1, 8
	mv	s0, s4
	mv	a5, s6
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a4, a6, a5
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	add	a2, a4, t3
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, a4, 256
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
	add	a2, a4, t4
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, a4, 64
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a4, s7
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, a4, 320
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
	add	a2, a4, s8
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, 64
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
	addi	a2, a4, 128
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a4, s9
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, a4, 384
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
	add	a2, a4, a3
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	addi	a2, s0, 128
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
	addi	a2, a4, 192
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	add	a2, a4, a0
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	addi	a2, a4, 448
	add	a4, a4, a1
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
	addi	a2, s0, 192
	#APP
	vse32.v	v3, (a2)
	#NO_APP
	addi	a5, a5, 512
	addi	s1, s1, -1
	addi	s0, s0, 256
	bnez	s1, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s5, s5, 1
	add	s6, s6, t1
	addi	s4, s4, 2047
	addi	s4, s4, 1
	bne	s5, t2, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	addi	t6, t6, 1
	add	a7, a7, t5
	add	t0, t0, s2
	bne	t6, s3, .LBB0_1
# %bb.6:
	li	t1, 0
	li	a1, 0
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(Y)
	lui	a2, 2
	lui	t0, 8
	lui	t5, 9
	addi	s0, a0, %pcrel_lo(.Lpcrel_hi2)
	addiw	a7, a2, 192
	addiw	s2, t0, 256
	addiw	s3, t5, 256
	addiw	s4, t0, 64
	addiw	s5, t5, 64
	addiw	s6, t0, 320
	addiw	s7, t5, 320
	addiw	s9, t0, 128
	addiw	t2, t5, 128
	addiw	t3, t0, 384
	addiw	a3, t5, 384
	addiw	a2, t0, 192
	addiw	a4, t5, 192
	addiw	a5, t0, 448
	addiw	a0, t5, 448
	add	s8, s0, a7
.LBB0_7:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_8 Depth 2
                                        #       Child Loop BB0_9 Depth 3
	sd	a1, 8(sp)                       # 8-byte Folded Spill
	li	s10, 4
	sd	t1, 16(sp)                      # 8-byte Folded Spill
	sd	s8, 0(sp)                       # 8-byte Folded Spill
.LBB0_8:                                #   Parent Loop BB0_7 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_9 Depth 3
	li	a7, 8
	mv	s11, t1
	mv	ra, s8
.LBB0_9:                                #   Parent Loop BB0_7 Depth=1
                                        #     Parent Loop BB0_8 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	t6, a6, s11
	add	t4, t6, t0
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	add	s0, t6, t5
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	add	s0, t6, s2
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
	add	s0, t6, s3
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, ra, -192
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	add	s0, t6, s4
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, t6, s5
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	add	s0, t6, s6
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
	add	s0, t6, s7
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	addi	s0, ra, -128
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s0)
	#NO_APP
	add	s0, t6, s9
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s1, t6, t2
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	add	a1, t6, t3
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
	add	a1, t6, a3
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, ra, -64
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
	add	a1, t6, a2
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, t6, a4
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	add	a1, t6, a5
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
	add	t6, t6, a0
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (ra)
	#NO_APP
	addi	a7, a7, -1
	addi	ra, ra, 256
	addi	s11, s11, 512
	bnez	a7, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_8 Depth=2
	addi	s10, s10, 1
	addi	s8, s8, 2047
	addi	s8, s8, 1
	lui	a1, 2
	add	t1, t1, a1
	li	a1, 8
	bne	s10, a1, .LBB0_8
# %bb.11:                               #   in Loop: Header=BB0_7 Depth=1
	ld	a1, 8(sp)                       # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	s1, 4
	ld	s8, 0(sp)                       # 8-byte Folded Reload
	add	s8, s8, s1
	ld	t1, 16(sp)                      # 8-byte Folded Reload
	lui	s1, 16
	add	t1, t1, s1
	li	s1, 32
	bne	a1, s1, .LBB0_7
# %bb.12:
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	ld	s2, 96(sp)                      # 8-byte Folded Reload
	ld	s3, 88(sp)                      # 8-byte Folded Reload
	ld	s4, 80(sp)                      # 8-byte Folded Reload
	ld	s5, 72(sp)                      # 8-byte Folded Reload
	ld	s6, 64(sp)                      # 8-byte Folded Reload
	ld	s7, 56(sp)                      # 8-byte Folded Reload
	ld	s8, 48(sp)                      # 8-byte Folded Reload
	ld	s9, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 128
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
