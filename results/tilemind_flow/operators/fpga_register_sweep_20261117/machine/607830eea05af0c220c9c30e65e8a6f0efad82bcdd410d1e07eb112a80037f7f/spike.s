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
	addi	sp, sp, -208
	sd	ra, 200(sp)                     # 8-byte Folded Spill
	sd	s0, 192(sp)                     # 8-byte Folded Spill
	sd	s1, 184(sp)                     # 8-byte Folded Spill
	sd	s2, 176(sp)                     # 8-byte Folded Spill
	sd	s3, 168(sp)                     # 8-byte Folded Spill
	sd	s4, 160(sp)                     # 8-byte Folded Spill
	sd	s5, 152(sp)                     # 8-byte Folded Spill
	sd	s6, 144(sp)                     # 8-byte Folded Spill
	sd	s7, 136(sp)                     # 8-byte Folded Spill
	sd	s8, 128(sp)                     # 8-byte Folded Spill
	sd	s9, 120(sp)                     # 8-byte Folded Spill
	sd	s10, 112(sp)                    # 8-byte Folded Spill
	sd	s11, 104(sp)                    # 8-byte Folded Spill
	li	s2, 0
	li	a6, 0
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a2, 8
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(DX)
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(DY)
.Lpcrel_hi3:
	auipc	a4, %pcrel_hi(.LCPI0_0)
	lui	s7, 1
	lui	t6, 32
	lui	t5, 8
	addi	a7, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	t2, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	t3, a3, %pcrel_lo(.Lpcrel_hi2)
	flw	fa5, %pcrel_lo(.Lpcrel_hi3)(a4)
	li	t4, 16
	lui	t0, 2
	li	t1, 4
	li	s8, 8
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s3, 0
	mv	s4, t3
	mv	s5, t2
	mv	s6, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	mv	s9, s4
	mv	a4, s5
	mv	s1, s6
	mv	s10, s2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s0, 0
	li	a3, 16
	mv	a5, s9
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	a0, s1, s0
	#APP
	vlse32.v	v1, (a0), a2
	#NO_APP
	addi	a1, a0, 128
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vlse32.v	v3, (a1), a2
	#NO_APP
	addi	a1, a0, 4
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
	vlse32.v	v1, (a1), a2
	#NO_APP
	add	a1, a4, s0
	addi	a0, a0, 132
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
	vlse32.v	v3, (a0), a2
	#NO_APP
	addi	a0, a1, 128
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
	#APP
	vmmv.m	v0, v27
	vlse32.v	v2, (a1), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vsse32.v	v3, (a1), a2, v0.t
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
	vlse32.v	v2, (a0), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a0), a2, v0.t
	#NO_APP
	addi	a0, a1, 4
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a0), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a0), a2, v0.t
	#NO_APP
	addi	a0, a1, 132
	#APP
	vmmv.m	v0, v28
	vlse32.v	v2, (a0), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vsse32.v	v3, (a0), a2, v0.t
	#NO_APP
	addi	s0, s0, 256
	addi	a3, a3, -1
	addi	a5, a5, 64
	bnez	a3, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s10, s10, 1
	add	s1, s1, s7
	add	a4, a4, s7
	addi	s9, s9, 1024
	bne	s10, s8, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s3, s3, 1
	add	s6, s6, t6
	add	s5, s5, t6
	add	s4, s4, t5
	bne	s3, t4, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	addiw	a6, a6, 1
	addi	s2, s2, 8
	addi	s8, s8, 8
	add	a7, a7, t5
	add	t2, t2, t5
	add	t3, t3, t0
	bne	a6, t1, .LBB0_1
# %bb.8:
	sd	zero, 88(sp)                    # 8-byte Folded Spill
	li	a4, 0
.Lpcrel_hi4:
	auipc	a0, %pcrel_hi(DY+524288)
.Lpcrel_hi5:
	auipc	a1, %pcrel_hi(DX)
	lui	a6, 512
.Lpcrel_hi6:
	auipc	s1, %pcrel_hi(I)
	li	a2, 8
	lui	a3, 1
	addi	a5, a0, %pcrel_lo(.Lpcrel_hi4)
	addi	a0, a1, %pcrel_lo(.Lpcrel_hi5)
	addi	a1, s1, %pcrel_lo(.Lpcrel_hi6)
	addiw	a7, a6, 4
	addiw	s1, a6, 132
	addiw	s0, a6, 128
	add	s8, a0, a6
	add	t3, a1, a6
	add	t4, a0, a7
	add	t5, a0, s1
	add	t6, a0, s0
	add	s9, a1, s1
	add	s3, a1, s0
	add	s4, a1, a7
	li	t0, 8
.LBB0_9:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	sd	a4, 80(sp)                      # 8-byte Folded Spill
	li	a1, 16
	sd	t3, 56(sp)                      # 8-byte Folded Spill
	sd	s4, 8(sp)                       # 8-byte Folded Spill
	sd	s3, 16(sp)                      # 8-byte Folded Spill
	sd	s9, 24(sp)                      # 8-byte Folded Spill
	sd	t6, 32(sp)                      # 8-byte Folded Spill
	sd	t5, 40(sp)                      # 8-byte Folded Spill
	sd	s8, 64(sp)                      # 8-byte Folded Spill
	sd	t4, 48(sp)                      # 8-byte Folded Spill
	sd	a5, 72(sp)                      # 8-byte Folded Spill
	mv	a6, a5
.LBB0_10:                               #   Parent Loop BB0_9 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	sd	a1, 96(sp)                      # 8-byte Folded Spill
	mv	s10, t3
	mv	s11, s4
	mv	ra, s3
	mv	s2, s9
	mv	s0, t6
	mv	a5, t5
	mv	a1, s8
	mv	a4, t4
	mv	s6, a6
	ld	s7, 88(sp)                      # 8-byte Folded Reload
.LBB0_11:                               #   Parent Loop BB0_9 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a7, 0
	li	s5, 16
	mv	t1, s6
.LBB0_12:                               #   Parent Loop BB0_9 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	t2, s10, a7
	#APP
	vlse32.v	v1, (t2), a2
	#NO_APP
	add	s1, ra, a7
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	#APP
	vmflt.vv	v31, v2, v1
	#NO_APP
	#APP
	vlse32.v	v3, (s1), a2
	#NO_APP
	add	s1, s11, a7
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
	vlse32.v	v1, (s1), a2
	#NO_APP
	add	a0, s2, a7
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
	vlse32.v	v3, (a0), a2
	#NO_APP
	add	a0, a1, a7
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
	vle32.v	v1, (t1)
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vlse32.v	v2, (a0), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v27
	vsse32.v	v3, (a0), a2, v0.t
	#NO_APP
	add	a0, s0, a7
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
	vlse32.v	v2, (a0), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a0), a2, v0.t
	#NO_APP
	add	a0, a4, a7
	#APP
	vmnot.m	v31, v28
	#NO_APP
	#APP
	vmand.mm	v30, v29, v31
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vlse32.v	v2, (a0), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v30
	vsse32.v	v3, (a0), a2, v0.t
	#NO_APP
	add	a0, a5, a7
	#APP
	vmmv.m	v0, v28
	vlse32.v	v2, (a0), a2, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vfadd.vv	v3, v2, v1, v0.t
	#NO_APP
	#APP
	vmmv.m	v0, v28
	vsse32.v	v3, (a0), a2, v0.t
	#NO_APP
	addi	s5, s5, -1
	addi	t1, t1, 64
	addi	a7, a7, 256
	bnez	s5, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	s7, s7, 1
	addi	s6, s6, 1024
	add	a4, a4, a3
	add	a1, a1, a3
	add	a5, a5, a3
	add	s0, s0, a3
	add	s2, s2, a3
	add	ra, ra, a3
	add	s11, s11, a3
	add	s10, s10, a3
	bne	s7, t0, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	ld	a1, 96(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 1
	lui	a0, 8
	add	a6, a6, a0
	lui	a0, 32
	add	t4, t4, a0
	add	s8, s8, a0
	add	t5, t5, a0
	add	t6, t6, a0
	add	s9, s9, a0
	add	s3, s3, a0
	add	s4, s4, a0
	add	t3, t3, a0
	li	a0, 32
	bne	a1, a0, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_9 Depth=1
	ld	a4, 80(sp)                      # 8-byte Folded Reload
	addiw	a4, a4, 1
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	addi	t0, t0, 8
	lui	a0, 2
	ld	a5, 72(sp)                      # 8-byte Folded Reload
	add	a5, a5, a0
	lui	a0, 8
	ld	t4, 48(sp)                      # 8-byte Folded Reload
	add	t4, t4, a0
	ld	s8, 64(sp)                      # 8-byte Folded Reload
	add	s8, s8, a0
	ld	t5, 40(sp)                      # 8-byte Folded Reload
	add	t5, t5, a0
	ld	t6, 32(sp)                      # 8-byte Folded Reload
	add	t6, t6, a0
	ld	s9, 24(sp)                      # 8-byte Folded Reload
	add	s9, s9, a0
	ld	s3, 16(sp)                      # 8-byte Folded Reload
	add	s3, s3, a0
	ld	s4, 8(sp)                       # 8-byte Folded Reload
	add	s4, s4, a0
	ld	t3, 56(sp)                      # 8-byte Folded Reload
	add	t3, t3, a0
	li	a0, 4
	bne	a4, a0, .LBB0_9
# %bb.16:
	ld	ra, 200(sp)                     # 8-byte Folded Reload
	ld	s0, 192(sp)                     # 8-byte Folded Reload
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	ld	s2, 176(sp)                     # 8-byte Folded Reload
	ld	s3, 168(sp)                     # 8-byte Folded Reload
	ld	s4, 160(sp)                     # 8-byte Folded Reload
	ld	s5, 152(sp)                     # 8-byte Folded Reload
	ld	s6, 144(sp)                     # 8-byte Folded Reload
	ld	s7, 136(sp)                     # 8-byte Folded Reload
	ld	s8, 128(sp)                     # 8-byte Folded Reload
	ld	s9, 120(sp)                     # 8-byte Folded Reload
	ld	s10, 112(sp)                    # 8-byte Folded Reload
	ld	s11, 104(sp)                    # 8-byte Folded Reload
	addi	sp, sp, 208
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
