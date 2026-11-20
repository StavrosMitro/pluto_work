	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"kernel.c"
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
	addi	sp, sp, -176
	sd	ra, 168(sp)                     # 8-byte Folded Spill
	sd	s0, 160(sp)                     # 8-byte Folded Spill
	sd	s1, 152(sp)                     # 8-byte Folded Spill
	sd	s2, 144(sp)                     # 8-byte Folded Spill
	sd	s3, 136(sp)                     # 8-byte Folded Spill
	sd	s4, 128(sp)                     # 8-byte Folded Spill
	sd	s5, 120(sp)                     # 8-byte Folded Spill
	sd	s6, 112(sp)                     # 8-byte Folded Spill
	sd	s7, 104(sp)                     # 8-byte Folded Spill
	sd	s8, 96(sp)                      # 8-byte Folded Spill
	sd	s9, 88(sp)                      # 8-byte Folded Spill
	sd	s10, 80(sp)                     # 8-byte Folded Spill
	sd	s11, 72(sp)                     # 8-byte Folded Spill
	sd	a3, 64(sp)                      # 8-byte Folded Spill
	mv	s1, a0
	li	s0, 0
	li	s11, 0
	li	t0, 0
	li	t2, 2
	ld	s5, 192(sp)
	ld	a0, 184(sp)
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	t5, 176(sp)
	li	t6, 1024
	fmv.w.x	fa5, zero
	lui	s3, 32
	li	ra, 32
	lui	t1, 1
	lui	a0, 260096
	fmv.w.x	fa4, a0
	lui	a0, 229376
	fmv.w.x	fa3, a0
	sd	s5, 48(sp)                      # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	sd	t0, 0(sp)                       # 8-byte Folded Spill
	sd	s0, 8(sp)                       # 8-byte Folded Spill
	slli	a0, s0, 3
	add	a0, a0, s5
	addi	s7, a0, 8
	sd	a4, 40(sp)                      # 8-byte Folded Spill
	mv	s8, a4
	sd	a1, 32(sp)                      # 8-byte Folded Spill
	mv	s9, a1
	sd	s1, 16(sp)                      # 8-byte Folded Spill
	mv	s10, s1
	sd	s11, 24(sp)                     # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s4, 0
	#APP
	vsetvli	s6, t6, e32, m8, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	t0, s11, 2
	add	s1, a2, t0
	slli	a0, s6, 2
	mv	t3, s8
	mv	t4, s9
	mv	s2, s10
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	a3, 0
	mv	s0, t3
	mv	a1, t4
	mv	a4, s2
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a4)
	vle32.v	v8, (a1)

	#NO_APP
	flw	fa2, 0(s1)
	#APP
	vfmul.vv	v16, v8, v0
	vfredosum.vs	v28, v16, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s0)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v16, v0, v8
	vfredosum.vs	v31, v16, v31

	#NO_APP
	add	a3, a3, s6
	add	a4, a4, a0
	add	a1, a1, a0
	add	s0, s0, a0
	bltu	a3, t6, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s4, s4, 1
	add	s2, s2, s3
	add	t4, t4, s3
	add	t3, t3, s3
	bne	s4, ra, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa2, v28
	vfmv.f.s	fa1, v29
	vfmv.f.s	fa0, v30
	vfmv.f.s	ft0, v31

	#NO_APP
	add	a0, a5, t0
	fsw	fa2, 0(a0)
	add	a0, a6, t0
	fsw	fa1, 0(a0)
	add	a0, a7, t0
	add	t0, t0, t5
	addi	s11, s11, 1
	add	s10, s10, t1
	add	s9, s9, t1
	fsw	fa0, 0(a0)
	fsw	ft0, 0(t0)
	add	s8, s8, t1
	bne	s11, t2, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	ld	a1, 48(sp)                      # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a0)
.Lpcrel_hi0:
	auipc	a3, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a3)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, s7, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	s2, 56(sp)                      # 8-byte Folded Reload
	ld	t4, 32(sp)                      # 8-byte Folded Reload
	ld	s6, 40(sp)                      # 8-byte Folded Reload
	ld	s10, 24(sp)                     # 8-byte Folded Reload
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	s4, 0
	#APP
	vsetvli	t0, t6, e32, m8, ta, ma
	#NO_APP
	slli	t3, s10, 2
	add	s1, a7, t3
	add	s0, t5, t3
	add	t3, t3, s5
	slli	s11, t0, 2
	mv	s7, s2
	mv	a1, t4
	mv	a4, s6
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	a0, 0
	mv	a3, s7
	mv	s8, a1
	mv	s9, a4
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s9)
	vle32.v	v8, (s8)

	#NO_APP
	flw	fa2, 0(s1)
	flw	fa1, 0(s0)
	flw	fa0, 0(t3)
	#APP
	vfmul.vf	v8, v8, fa1
	vfadd.vf	v8, v8, fa2
	vfmul.vf	v8, v8, fa3
	vfsub.vv	v0, v0, v8
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (a3)

	#NO_APP
	add	a0, a0, t0
	add	s9, s9, s11
	add	s8, s8, s11
	add	a3, a3, s11
	bltu	a0, t6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	s4, s4, 1
	add	a4, a4, s3
	add	a1, a1, s3
	add	s7, s7, s3
	bne	s4, ra, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	addi	s10, s10, 1
	add	s6, s6, t1
	add	t4, t4, t1
	add	s2, s2, t1
	bne	s10, t2, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t3, 0(sp)                       # 8-byte Folded Reload
	addiw	t0, t3, 2
	ld	s11, 24(sp)                     # 8-byte Folded Reload
	addi	s11, s11, 2
	addi	t2, t2, 2
	ld	s1, 16(sp)                      # 8-byte Folded Reload
	lui	a3, 2
	add	s1, s1, a3
	ld	a1, 32(sp)                      # 8-byte Folded Reload
	add	a1, a1, a3
	ld	a4, 40(sp)                      # 8-byte Folded Reload
	add	a4, a4, a3
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 8
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	ld	s0, 8(sp)                       # 8-byte Folded Reload
	addi	s0, s0, 1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	add	a0, a0, a3
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	li	a0, 29
	bgeu	a0, t3, .LBB0_1
# %bb.16:
	ld	ra, 168(sp)                     # 8-byte Folded Reload
	ld	s0, 160(sp)                     # 8-byte Folded Reload
	ld	s1, 152(sp)                     # 8-byte Folded Reload
	ld	s2, 144(sp)                     # 8-byte Folded Reload
	ld	s3, 136(sp)                     # 8-byte Folded Reload
	ld	s4, 128(sp)                     # 8-byte Folded Reload
	ld	s5, 120(sp)                     # 8-byte Folded Reload
	ld	s6, 112(sp)                     # 8-byte Folded Reload
	ld	s7, 104(sp)                     # 8-byte Folded Reload
	ld	s8, 96(sp)                      # 8-byte Folded Reload
	ld	s9, 88(sp)                      # 8-byte Folded Reload
	ld	s10, 80(sp)                     # 8-byte Folded Reload
	ld	s11, 72(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 176
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
