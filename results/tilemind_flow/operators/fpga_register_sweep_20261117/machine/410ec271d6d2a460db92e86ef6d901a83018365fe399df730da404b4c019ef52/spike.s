	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -112
	sd	ra, 104(sp)                     # 8-byte Folded Spill
	sd	s0, 96(sp)                      # 8-byte Folded Spill
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	sd	s2, 80(sp)                      # 8-byte Folded Spill
	sd	s3, 72(sp)                      # 8-byte Folded Spill
	sd	s4, 64(sp)                      # 8-byte Folded Spill
	sd	s5, 56(sp)                      # 8-byte Folded Spill
	sd	s6, 48(sp)                      # 8-byte Folded Spill
	sd	s7, 40(sp)                      # 8-byte Folded Spill
	sd	s8, 32(sp)                      # 8-byte Folded Spill
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	sd	s10, 16(sp)                     # 8-byte Folded Spill
	sd	s11, 8(sp)                      # 8-byte Folded Spill
	li	a7, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(Y)
	lui	t0, 8
	lui	t1, 16
	lui	t2, 24
	lui	t3, 32
	lui	t4, 40
	lui	t5, 48
	lui	t6, 56
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
	lui	a4, 64
	lui	s3, 96
	lui	a5, 128
	lui	s0, 160
	lui	s1, 192
	lui	a3, 224
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a2, 8
	lui	a6, 1
	li	s7, 32
	addi	s4, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s2, a1, %pcrel_lo(.Lpcrel_hi1)
	addiw	s6, t3, 132
	addiw	a0, a4, 132
	addiw	s5, s3, 132
	addiw	s9, a5, 132
	addiw	s10, s0, 132
	addiw	s11, s1, 132
	addiw	ra, a3, 132
	add	t0, t0, s4
	add	t1, t1, s4
	add	t2, t2, s4
	add	t3, t3, s4
	add	t4, t4, s4
	add	t5, t5, s4
	add	t6, t6, s4
	add	s6, s6, s2
	add	s3, s2, a0
	add	s5, s5, s2
	add	s9, s9, s2
	add	s10, s10, s2
	add	s11, s11, s2
	add	ra, ra, s2
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #     Child Loop BB0_6 Depth 2
                                        #       Child Loop BB0_7 Depth 3
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #     Child Loop BB0_14 Depth 2
                                        #       Child Loop BB0_15 Depth 3
                                        #     Child Loop BB0_18 Depth 2
                                        #       Child Loop BB0_19 Depth 3
                                        #     Child Loop BB0_22 Depth 2
                                        #       Child Loop BB0_23 Depth 3
                                        #     Child Loop BB0_26 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #     Child Loop BB0_30 Depth 2
                                        #       Child Loop BB0_31 Depth 3
	li	a5, 0
	mv	s1, s4
	mv	s8, s2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	s0, 16
	mv	a1, s1
	mv	a3, s8
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	#APP
	vlse32.v	v1, (a3), a2
	#NO_APP
	addi	a0, a3, 128
	#APP
	vlse32.v	v2, (a0), a2
	#NO_APP
	addi	a0, a3, 4
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vlse32.v	v1, (a0), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	addi	a0, a3, 132
	#APP
	vlse32.v	v1, (a0), a2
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
	addi	a3, a3, 256
	addi	s0, s0, -1
	addi	a1, a1, 64
	bnez	s0, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	a5, a5, 1
	add	s8, s8, a6
	addi	s1, s1, 1024
	bne	a5, s7, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	mv	a3, s6
	mv	a0, t0
.LBB0_6:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_7 Depth 3
	li	s0, 16
	mv	s1, a3
	mv	a5, a0
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_6 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a4, s1, -132
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a4, s1, -4
	#APP
	vlse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	addi	a4, s1, -128
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a2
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
	addi	a5, a5, 64
	addi	s1, s1, 256
	bnez	s0, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_6 Depth=2
	addi	a1, a1, 1
	addi	a0, a0, 1024
	add	a3, a3, a6
	bne	a1, s7, .LBB0_6
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	mv	a3, s3
	mv	a5, t1
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
	li	s0, 16
	mv	s1, a3
	mv	a0, a5
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a4, s1, -132
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a4, s1, -4
	#APP
	vlse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	addi	a4, s1, -128
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a2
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
	addi	a0, a0, 64
	addi	s1, s1, 256
	bnez	s0, .LBB0_11
# %bb.12:                               #   in Loop: Header=BB0_10 Depth=2
	addi	a1, a1, 1
	addi	a5, a5, 1024
	add	a3, a3, a6
	bne	a1, s7, .LBB0_10
# %bb.13:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	mv	a3, s5
	mv	a5, t2
.LBB0_14:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_15 Depth 3
	li	s0, 16
	mv	s1, a3
	mv	a0, a5
.LBB0_15:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_14 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a4, s1, -132
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a4, s1, -4
	#APP
	vlse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	addi	a4, s1, -128
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a2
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
	addi	a0, a0, 64
	addi	s1, s1, 256
	bnez	s0, .LBB0_15
# %bb.16:                               #   in Loop: Header=BB0_14 Depth=2
	addi	a1, a1, 1
	addi	a5, a5, 1024
	add	a3, a3, a6
	bne	a1, s7, .LBB0_14
# %bb.17:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	mv	a3, s9
	mv	a5, t3
.LBB0_18:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
	li	s0, 16
	mv	s1, a3
	mv	a0, a5
.LBB0_19:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a4, s1, -132
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a4, s1, -4
	#APP
	vlse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	addi	a4, s1, -128
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a2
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
	addi	a0, a0, 64
	addi	s1, s1, 256
	bnez	s0, .LBB0_19
# %bb.20:                               #   in Loop: Header=BB0_18 Depth=2
	addi	a1, a1, 1
	addi	a5, a5, 1024
	add	a3, a3, a6
	bne	a1, s7, .LBB0_18
# %bb.21:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	mv	a3, s10
	mv	a5, t4
.LBB0_22:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_23 Depth 3
	li	s0, 16
	mv	s1, a3
	mv	a0, a5
.LBB0_23:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_22 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a4, s1, -132
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a4, s1, -4
	#APP
	vlse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	addi	a4, s1, -128
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a2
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
	addi	a0, a0, 64
	addi	s1, s1, 256
	bnez	s0, .LBB0_23
# %bb.24:                               #   in Loop: Header=BB0_22 Depth=2
	addi	a1, a1, 1
	addi	a5, a5, 1024
	add	a3, a3, a6
	bne	a1, s7, .LBB0_22
# %bb.25:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	mv	a3, s11
	mv	a5, t5
.LBB0_26:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
	li	s0, 16
	mv	s1, a3
	mv	a0, a5
.LBB0_27:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a4, s1, -132
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a4, s1, -4
	#APP
	vlse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	addi	a4, s1, -128
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a2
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
	addi	a0, a0, 64
	addi	s1, s1, 256
	bnez	s0, .LBB0_27
# %bb.28:                               #   in Loop: Header=BB0_26 Depth=2
	addi	a1, a1, 1
	addi	a5, a5, 1024
	add	a3, a3, a6
	bne	a1, s7, .LBB0_26
# %bb.29:                               #   in Loop: Header=BB0_1 Depth=1
	li	a1, 0
	mv	a3, ra
	mv	a5, t6
.LBB0_30:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_31 Depth 3
	li	s0, 16
	mv	s1, a3
	mv	a0, a5
.LBB0_31:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_30 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	addi	a4, s1, -132
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	addi	a4, s1, -4
	#APP
	vlse32.v	v2, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	addi	a4, s1, -128
	#APP
	vlse32.v	v1, (a4), a2
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vlse32.v	v1, (s1), a2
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
	addi	a0, a0, 64
	addi	s1, s1, 256
	bnez	s0, .LBB0_31
# %bb.32:                               #   in Loop: Header=BB0_30 Depth=2
	addi	a1, a1, 1
	addi	a5, a5, 1024
	add	a3, a3, a6
	bne	a1, s7, .LBB0_30
# %bb.33:                               #   in Loop: Header=BB0_1 Depth=1
	addiw	a7, a7, 1
	lui	a1, 256
	add	s2, s2, a1
	lui	a0, 64
	add	s4, s4, a0
	add	t0, t0, a0
	add	s6, s6, a1
	add	t1, t1, a0
	add	s3, s3, a1
	add	t2, t2, a0
	add	s5, s5, a1
	add	t3, t3, a0
	add	s9, s9, a1
	add	t4, t4, a0
	add	s10, s10, a1
	add	t5, t5, a0
	add	s11, s11, a1
	add	t6, t6, a0
	add	ra, ra, a1
	li	a0, 4
	bne	a7, a0, .LBB0_1
# %bb.34:
	ld	ra, 104(sp)                     # 8-byte Folded Reload
	ld	s0, 96(sp)                      # 8-byte Folded Reload
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	ld	s2, 80(sp)                      # 8-byte Folded Reload
	ld	s3, 72(sp)                      # 8-byte Folded Reload
	ld	s4, 64(sp)                      # 8-byte Folded Reload
	ld	s5, 56(sp)                      # 8-byte Folded Reload
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	ld	s7, 40(sp)                      # 8-byte Folded Reload
	ld	s8, 32(sp)                      # 8-byte Folded Reload
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	ld	s10, 16(sp)                     # 8-byte Folded Reload
	ld	s11, 8(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 112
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
