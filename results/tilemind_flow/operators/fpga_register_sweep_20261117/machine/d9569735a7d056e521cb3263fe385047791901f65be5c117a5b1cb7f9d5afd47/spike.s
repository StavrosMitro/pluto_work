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
	li	ra, 0
	li	t0, 32
.Lpcrel_hi0:
	auipc	a3, %pcrel_hi(Y)
	lui	t1, 1
	lui	t4, 2
	li	s0, 1
.Lpcrel_hi1:
	auipc	a5, %pcrel_hi(I)
	li	t5, 17
	lui	a6, 3
	lui	a4, 4
	lui	t2, 5
	lui	a1, 6
	lui	a2, 7
	#APP
	vsetvli	zero, t0, e32, m1, ta, ma
	#NO_APP
	addi	s11, a3, %pcrel_lo(.Lpcrel_hi0)
	addiw	t3, t1, 128
	addiw	s3, t4, -1920
	addi	a7, a5, %pcrel_lo(.Lpcrel_hi1)
	slli	t5, t5, 8
	addiw	t6, t1, 384
	add	s2, s11, t3
	add	s3, s3, s11
	addi	a5, s11, 2047
	addi	s4, a5, 129
	lui	s6, 16
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #       Child Loop BB0_5 Depth 3
                                        #       Child Loop BB0_7 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	li	s7, 0
	mv	s8, s3
	mv	s9, s2
	mv	s5, s4
	sd	s11, 0(sp)                      # 8-byte Folded Spill
	sd	ra, 16(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #       Child Loop BB0_5 Depth 3
                                        #       Child Loop BB0_7 Depth 3
                                        #       Child Loop BB0_9 Depth 3
	li	a5, 8
	mv	s0, s11
	mv	a0, ra
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s1, a7, a0
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	a3, s1, t1
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addi	a3, s1, 256
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	add	a3, s1, t5
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, s1, 128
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
	vle32.v	v1, (a3)
	#NO_APP
	add	a3, s1, t3
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addi	a3, s1, 384
	add	s1, s1, t6
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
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
	addi	a3, s0, 128
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addi	a0, a0, 512
	addi	a5, a5, -1
	addi	s0, s0, 256
	bnez	a5, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	li	s0, 8
	mv	s1, ra
	mv	s10, s5
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, a7, s1
	add	a3, a0, t4
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	add	a3, a0, a6
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addiw	a3, t4, 256
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, a6, 256
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, s10, -128
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addiw	a3, t4, 128
	add	a3, a3, a0
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, a6, 128
	add	a3, a3, a0
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addiw	a3, t4, 384
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, a6, 384
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	add	a0, a0, a3
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (s10)
	#NO_APP
	addi	s0, s0, -1
	addi	s10, s10, 256
	addi	s1, s1, 512
	bnez	s0, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	li	s0, 8
	mv	s1, ra
	mv	a5, s9
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, a7, s1
	add	a3, a0, a4
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	add	a3, a0, t2
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addiw	a3, a4, 256
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, t2, 256
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a5, -128
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addiw	a3, a4, 128
	add	a3, a3, a0
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, t2, 128
	add	a3, a3, a0
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addiw	a3, a4, 384
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, t2, 384
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	add	a0, a0, a3
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	addi	s0, s0, -1
	addi	a5, a5, 256
	addi	s1, s1, 512
	bnez	s0, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	li	s0, 8
	mv	s1, ra
	mv	a5, s8
.LBB0_9:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a0, a7, s1
	add	a3, a0, a1
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	add	a3, a0, a2
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addiw	a3, a1, 256
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, a2, 256
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addi	a3, a5, -128
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	addiw	a3, a1, 128
	add	a3, a3, a0
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, a2, 128
	add	a3, a3, a0
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	addiw	a3, a1, 384
	add	a3, a3, a0
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	addiw	a3, a2, 384
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	add	a0, a0, a3
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	#APP
	vse32.v	v3, (a5)
	#NO_APP
	addi	s0, s0, -1
	addi	a5, a5, 256
	addi	s1, s1, 512
	bnez	s0, .LBB0_9
# %bb.10:                               #   in Loop: Header=BB0_2 Depth=2
	addi	s7, s7, 1
	add	ra, ra, s6
	add	s11, s11, a4
	add	s5, s5, a4
	add	s9, s9, a4
	add	s8, s8, a4
	bne	s7, t0, .LBB0_2
# %bb.11:                               #   in Loop: Header=BB0_1 Depth=1
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	lui	a0, 8
	add	ra, ra, a0
	ld	s11, 0(sp)                      # 8-byte Folded Reload
	add	s11, s11, t4
	add	s4, s4, t4
	add	s2, s2, t4
	ld	a0, 8(sp)                       # 8-byte Folded Reload
	andi	a0, a0, 1
	add	s3, s3, t4
	li	s0, 0
	bnez	a0, .LBB0_1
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
