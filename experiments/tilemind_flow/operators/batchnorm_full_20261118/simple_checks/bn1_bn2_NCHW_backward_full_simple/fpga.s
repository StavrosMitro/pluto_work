	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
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
	mv	s2, a7
	mv	s10, a2
	li	s0, 0
	li	t2, 0
	li	a7, 0
	li	s5, 2
	ld	s11, 224(sp)
	ld	a2, 216(sp)
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	ld	s8, 208(sp)
	li	s7, 1024
	fmv.w.x	fa1, zero
	lui	s4, 32
	li	s3, 32
	lui	s6, 1
	lui	a2, 260096
	fmv.w.x	fa0, a2
	lui	a2, 229376
	fmv.w.x	fa2, a2
	sd	s11, 80(sp)                     # 8-byte Folded Spill
	sd	a6, 16(sp)                      # 8-byte Folded Spill
	sd	a5, 8(sp)                       # 8-byte Folded Spill
	fsw	fa1, 4(sp)                      # 4-byte Folded Spill
	fsw	fa0, 100(sp)                    # 4-byte Folded Spill
	fsw	fa2, 0(sp)                      # 4-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	sd	a7, 24(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	slli	a2, s0, 3
	add	a2, a2, s11
	addi	s9, a2, 8
	sd	a4, 64(sp)                      # 8-byte Folded Spill
	mv	t5, a4
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	mv	a7, a1
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	mv	t0, a0
	sd	t2, 72(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	t3, 0
	#APP
	vsetvli	a4, s7, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa1
	vfmv.s.f	v29, fa1
	vfmv.s.f	v30, fa1
	vfmv.s.f	v31, fa1

	#NO_APP
	slli	t1, t2, 2
	add	a0, s10, t1
	flw	fa5, 0(a0)
	slli	s0, a4, 2
	mv	t4, t5
	mv	t6, a7
	mv	ra, t0
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s1, 0
	mv	a0, t4
	mv	a1, t6
	mv	a2, ra
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)
	vle32.v	v1, (a1)
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa5
	vse32.v	v0, (a0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	s1, s1, a4
	add	a2, a2, s0
	add	a1, a1, s0
	add	a0, a0, s0
	bltu	s1, s7, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t3, t3, 1
	add	ra, ra, s4
	add	t6, t6, s4
	add	t4, t4, s4
	bne	t3, s3, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa5, v28
	vfmv.f.s	fa4, v29
	vfmv.f.s	fa3, v30
	vfmv.f.s	fa2, v31

	#NO_APP
	add	a0, a5, t1
	fsw	fa5, 0(a0)
	add	a0, a6, t1
	fsw	fa4, 0(a0)
	add	a0, s2, t1
	add	t1, t1, s8
	addi	t2, t2, 1
	add	t0, t0, s6
	add	a7, a7, s6
	fsw	fa3, 0(a0)
	fsw	fa2, 0(t1)
	add	t5, t5, s6
	bne	t2, s5, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	sd	a3, 56(sp)                      # 8-byte Folded Spill
	mv	s0, a3
	ld	s1, 80(sp)                      # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	lw	a0, 0(s0)
	call	__extendsfdf2
.Lpcrel_hi0:
	auipc	a1, %pcrel_hi(.LCPI0_0)
	ld	a1, %pcrel_lo(.Lpcrel_hi0)(a1)
	call	__adddf3
	call	__truncdfsf2
	flw	fa0, 100(sp)                    # 4-byte Folded Reload
	fmv.w.x	fa5, a0
	fsqrt.s	fa5, fa5
	fdiv.s	fa5, fa0, fa5
	fsw	fa5, 0(s1)
	addi	s1, s1, 4
	addi	s0, s0, 4
	bne	s1, s9, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	t4, 88(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	mv	a7, a1
	ld	a4, 64(sp)                      # 8-byte Folded Reload
	mv	t0, a4
	ld	t1, 72(sp)                      # 8-byte Folded Reload
	ld	a6, 16(sp)                      # 8-byte Folded Reload
	ld	a5, 8(sp)                       # 8-byte Folded Reload
	ld	a3, 56(sp)                      # 8-byte Folded Reload
	flw	fa1, 4(sp)                      # 4-byte Folded Reload
	flw	fa2, 0(sp)                      # 4-byte Folded Reload
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	t2, 0
	#APP
	vsetvli	s9, s7, e32, m1, ta, ma
	#NO_APP
	slli	a0, t1, 2
	add	s1, s2, a0
	add	a2, s8, a0
	add	a0, a0, s11
	flw	fa5, 0(s1)
	flw	fa4, 0(a2)
	flw	fa3, 0(a0)
	slli	ra, s9, 2
	mv	t3, t4
	mv	t5, a7
	mv	t6, t0
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	s0, 0
	mv	a0, t3
	mv	s1, t5
	mv	a2, t6
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a2)
	vle32.v	v1, (s1)
	vfmul.vf	v1, v1, fa4
	vfadd.vf	v1, v1, fa5
	vfmul.vf	v1, v1, fa2
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa3
	vse32.v	v0, (a0)

	#NO_APP
	add	s0, s0, s9
	add	a2, a2, ra
	add	s1, s1, ra
	add	a0, a0, ra
	bltu	s0, s7, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	t2, t2, 1
	add	t6, t6, s4
	add	t5, t5, s4
	add	t3, t3, s4
	bne	t2, s3, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	addi	t1, t1, 1
	add	t0, t0, s6
	add	a7, a7, s6
	add	t4, t4, s6
	bne	t1, s5, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t0, 24(sp)                      # 8-byte Folded Reload
	addiw	a7, t0, 2
	ld	t2, 72(sp)                      # 8-byte Folded Reload
	addi	t2, t2, 2
	addi	s5, s5, 2
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	lui	s1, 2
	add	a0, a0, s1
	add	a1, a1, s1
	add	a4, a4, s1
	ld	a2, 80(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 8
	sd	a2, 80(sp)                      # 8-byte Folded Spill
	addi	a3, a3, 8
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	a2, 88(sp)                      # 8-byte Folded Reload
	add	a2, a2, s1
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	li	a2, 29
	bgeu	a2, t0, .LBB0_1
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
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
