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
	li	t6, 0
	li	a4, 0
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(DY)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(I)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(.LCPI0_0)
	lui	t2, 1
.Lpcrel_hi3:
	auipc	a3, %pcrel_hi(DX)
	li	s10, 17
	lui	t1, 2
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t3, a1, %pcrel_lo(.Lpcrel_hi1)
	flw	fa5, %pcrel_lo(.Lpcrel_hi2)(a2)
	addiw	t5, t2, 128
	addi	t4, a3, %pcrel_lo(.Lpcrel_hi3)
	addiw	s8, t2, 64
	addiw	s9, t2, 192
	slli	s10, s10, 8
	addiw	s11, t2, 384
	addiw	ra, t2, 320
	addiw	a6, t2, 448
	lui	t0, 8
	li	s4, 32
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
	sd	a4, 8(sp)                       # 8-byte Folded Spill
	li	s5, 0
	sd	s3, 0(sp)                       # 8-byte Folded Spill
	sd	t6, 16(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
	li	a7, 16
	mv	s6, s3
	mv	s7, t6
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	add	s0, t3, s7
	add	a3, t4, s7
	addi	a5, s6, 64
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	add	a0, s0, t2
	addi	a1, s0, 128
	add	s1, s0, t5
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a0)
	#NO_APP
	add	a0, a3, t2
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 128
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
	vle32.v	v3, (s1)
	#NO_APP
	add	s1, a3, t5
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
	vle32.v	v1, (s6)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a3), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (s1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a3), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a0), v0.t
	#NO_APP
	addi	a0, s0, 64
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a1), v0.t
	#NO_APP
	add	a1, s0, s8
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (s1), v0.t
	#NO_APP
	addi	s1, s0, 192
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	a2, s0, s9
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a1)
	#NO_APP
	addi	a1, a3, 64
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
	vle32.v	v1, (s1)
	#NO_APP
	add	a0, a3, s8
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
	vle32.v	v3, (a2)
	#NO_APP
	addi	s2, a3, 192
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
	vle32.v	v1, (a5)
	#NO_APP
	add	a2, a3, s9
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (s2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a2), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a1), v0.t
	#NO_APP
	addi	a1, s6, 128
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a0), v0.t
	#NO_APP
	addi	a0, s0, 256
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (s2), v0.t
	#NO_APP
	add	a5, s0, s10
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (a2), v0.t
	#NO_APP
	addi	a2, s0, 384
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	add	s1, s0, s11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a5)
	#NO_APP
	addi	a4, a3, 256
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
	vle32.v	v1, (a2)
	#NO_APP
	add	a0, a3, s10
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
	vle32.v	v3, (s1)
	#NO_APP
	addi	a5, a3, 384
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
	vle32.v	v1, (a1)
	#NO_APP
	add	a1, a3, s11
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (a5), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a4), v0.t
	#NO_APP
	addi	a2, s6, 192
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a0), v0.t
	#NO_APP
	addi	a0, s0, 320
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a5), v0.t
	#NO_APP
	add	a4, s0, ra
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (a1), v0.t
	#NO_APP
	addi	a1, s0, 448
	add	s0, s0, a6
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	addi	a0, a3, 320
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vle32.v	v3, (a4)
	#NO_APP
	add	a4, a3, ra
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
	vle32.v	v1, (a1)
	#NO_APP
	addi	a1, a3, 448
	add	a3, a3, a6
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
	vle32.v	v3, (s0)
	#NO_APP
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
	vle32.v	v1, (a2)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vle32.v	v2, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v29
	#NO_APP
	#APP
	vmand.mm	v26, v30, v31
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v26, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vle32.v	v2, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v4, v2, v1, v0.t
	#NO_APP
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v26, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vle32.v	v2, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vfadd.vv	v5, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vle32.v	v2, (a3), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v6, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vse32.v	v3, (a0), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vse32.v	v4, (a4), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v26
	vse32.v	v5, (a1), v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vse32.v	v6, (a3), v0.t
	#NO_APP
	add	s7, s7, t1
	addi	s6, s6, 2047
	addi	a7, a7, -1
	addi	s6, s6, 1
	bnez	a7, .LBB0_3
# %bb.4:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s5, s5, 1
	lui	a0, 32
	add	t6, t6, a0
	add	s3, s3, t0
	bne	s5, s4, .LBB0_2
# %bb.5:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a4, 8(sp)                       # 8-byte Folded Reload
	addiw	a4, a4, 1
	ld	t6, 16(sp)                      # 8-byte Folded Reload
	addi	t6, t6, 512
	ld	s3, 0(sp)                       # 8-byte Folded Reload
	addi	s3, s3, 256
	li	a0, 8
	bne	a4, a0, .LBB0_1
# %bb.6:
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
	.zero	4194304
	.size	I, 4194304

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	1048576
	.size	DY, 1048576

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	4194304
	.size	DX, 4194304

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	1048576
	.size	Y, 1048576

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym DY
	.addrsig_sym DX
