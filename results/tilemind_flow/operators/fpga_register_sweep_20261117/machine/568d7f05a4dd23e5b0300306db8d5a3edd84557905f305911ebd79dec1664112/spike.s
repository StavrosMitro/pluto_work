	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -144
	sd	ra, 136(sp)                     # 8-byte Folded Spill
	sd	s0, 128(sp)                     # 8-byte Folded Spill
	sd	s1, 120(sp)                     # 8-byte Folded Spill
	sd	s2, 112(sp)                     # 8-byte Folded Spill
	sd	s3, 104(sp)                     # 8-byte Folded Spill
	sd	s4, 96(sp)                      # 8-byte Folded Spill
	sd	s5, 88(sp)                      # 8-byte Folded Spill
	sd	s6, 80(sp)                      # 8-byte Folded Spill
	sd	s7, 72(sp)                      # 8-byte Folded Spill
	sd	s8, 64(sp)                      # 8-byte Folded Spill
	sd	s9, 56(sp)                      # 8-byte Folded Spill
	sd	s10, 48(sp)                     # 8-byte Folded Spill
	sd	s11, 40(sp)                     # 8-byte Folded Spill
	li	s10, 0
	li	a0, 64
	li	s0, 1
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(Y)
.Lpcrel_hi1:
	auipc	a2, %pcrel_hi(I)
	li	t4, 5
	lui	t1, 1
	li	t5, 17
	li	t6, 9
	li	s2, 19
	li	s3, 21
	li	s4, 11
	li	s5, 23
	li	s6, 3
	li	s9, 25
	li	s1, 13
	li	a6, 27
	li	a3, 7
	li	a5, 29
	li	a7, 15
	li	a4, 31
	lui	t2, 2
	#APP
	vsetvli	zero, a0, e32, m1, ta, ma
	#NO_APP
	addi	t0, a1, %pcrel_lo(.Lpcrel_hi0)
	addi	t3, a2, %pcrel_lo(.Lpcrel_hi1)
	slli	t4, t4, 10
	slli	t5, t5, 8
	slli	t6, t6, 9
	slli	s2, s2, 8
	slli	s3, s3, 8
	slli	s4, s4, 9
	slli	s5, s5, 8
	slli	a0, s0, 11
	slli	s6, s6, 11
	slli	s9, s9, 8
	slli	s11, s1, 9
	slli	a2, a6, 8
	slli	a3, a3, 10
	slli	a5, a5, 8
	slli	a1, a7, 9
	slli	a4, a4, 8
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	li	s0, 0
	sd	t0, 8(sp)                       # 8-byte Folded Spill
	sd	s10, 24(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	li	a6, 4
	mv	ra, t0
	mv	s7, s10
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	a7, t3, s7
	addi	s0, ra, 256
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	add	s1, a7, t1
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	s1, a7, 256
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a7, t5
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
	addi	s1, a7, 512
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
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a7, t6
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	s1, a7, 768
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a7, s2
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
	addi	s1, ra, 512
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
	addi	s0, a7, 1024
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a7, t4
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, a7, 1280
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
	add	s0, a7, s3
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
	addi	s0, ra, 768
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
	addi	s1, a7, 1536
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a7, s4
	#APP
	vle32.v	v2, (s1)
	#NO_APP
	addi	s1, a7, 1792
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	add	s1, a7, s5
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
	add	s1, a7, a0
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
	add	s0, a7, s6
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	addi	s8, a7, 2047
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, s8, 257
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
	add	s0, a7, s9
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
	addi	s0, ra, 1024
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
	addi	s0, s8, 513
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a7, s11
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, s8, 769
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
	add	s0, a7, a2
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
	addi	s0, ra, 1280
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
	addi	s0, s8, 1025
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a7, a3
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	addi	s0, s8, 1281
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
	add	s0, a7, a5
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
	addi	s0, ra, 1536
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
	addi	s0, s8, 1537
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	s0, a7, a1
	add	a7, a7, a4
	addi	s1, s8, 1793
	#APP
	vle32.v	v2, (s0)
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	#APP
	vle32.v	v1, (s1)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v3
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v3, v0
	#NO_APP
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	#APP
	vmflt.vv	v31, v1, v2
	#NO_APP
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v1, v2, v0
	#NO_APP
	addi	s1, ra, 1792
	#APP
	vse32.v	v3, (s1)
	#NO_APP
	add	s7, s7, t2
	addi	a6, a6, -1
	add	ra, ra, a0
	bnez	a6, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 1
	lui	s1, 16
	add	s10, s10, s1
	lui	s1, 4
	add	t0, t0, s1
	li	s1, 32
	bne	s0, s1, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	ld	s10, 24(sp)                     # 8-byte Folded Reload
	lui	s1, 8
	add	s10, s10, s1
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	andi	s1, s1, 1
	ld	t0, 8(sp)                       # 8-byte Folded Reload
	add	t0, t0, t2
	li	s0, 0
	bnez	s1, .LBB0_1
# %bb.6:
	ld	ra, 136(sp)                     # 8-byte Folded Reload
	ld	s0, 128(sp)                     # 8-byte Folded Reload
	ld	s1, 120(sp)                     # 8-byte Folded Reload
	ld	s2, 112(sp)                     # 8-byte Folded Reload
	ld	s3, 104(sp)                     # 8-byte Folded Reload
	ld	s4, 96(sp)                      # 8-byte Folded Reload
	ld	s5, 88(sp)                      # 8-byte Folded Reload
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	ld	s7, 72(sp)                      # 8-byte Folded Reload
	ld	s8, 64(sp)                      # 8-byte Folded Reload
	ld	s9, 56(sp)                      # 8-byte Folded Reload
	ld	s10, 48(sp)                     # 8-byte Folded Reload
	ld	s11, 40(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 144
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
