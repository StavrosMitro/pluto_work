	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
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
	addi	sp, sp, -160
	sd	ra, 152(sp)                     # 8-byte Folded Spill
	sd	s0, 144(sp)                     # 8-byte Folded Spill
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	sd	s2, 128(sp)                     # 8-byte Folded Spill
	sd	s3, 120(sp)                     # 8-byte Folded Spill
	sd	s4, 112(sp)                     # 8-byte Folded Spill
	sd	s5, 104(sp)                     # 8-byte Folded Spill
	sd	s6, 96(sp)                      # 8-byte Folded Spill
	sd	s7, 88(sp)                      # 8-byte Folded Spill
	sd	s8, 80(sp)                      # 8-byte Folded Spill
	sd	s9, 72(sp)                      # 8-byte Folded Spill
	sd	s10, 64(sp)                     # 8-byte Folded Spill
	sd	s11, 56(sp)                     # 8-byte Folded Spill
	mv	s4, a1
	li	s1, 0
	li	t1, 0
	li	t0, 0
	li	t2, 8
	ld	t3, 176(sp)
	ld	a1, 168(sp)
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	ld	t5, 160(sp)
	li	t6, 256
	fmv.w.x	fa5, zero
	lui	ra, 16
	li	s11, 32
	lui	a1, 260096
	fmv.w.x	fa4, a1
	lui	a1, 233472
	fmv.w.x	fa3, a1
	sd	t3, 40(sp)                      # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #     Child Loop BB0_8 Depth 2
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	sd	a3, 24(sp)                      # 8-byte Folded Spill
	sd	t0, 0(sp)                       # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	slli	a1, s1, 5
	add	a1, a1, t3
	addi	s6, a1, 32
	sd	a4, 32(sp)                      # 8-byte Folded Spill
	mv	s5, a4
	mv	t0, s4
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	mv	t4, a0
	mv	s10, t1
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s1, 0
	#APP
	vsetvli	a3, t6, e32, m1, ta, ma
	#NO_APP
	#APP
	vfmv.s.f	v28, fa5
	vfmv.s.f	v29, fa5
	vfmv.s.f	v30, fa5
	vfmv.s.f	v31, fa5

	#NO_APP
	slli	s0, s10, 2
	add	a0, a2, s0
	flw	fa2, 0(a0)
	slli	s3, a3, 2
	mv	a4, s5
	mv	a1, t0
	mv	a0, t4
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s2, 0
	mv	s7, a4
	mv	s8, a1
	mv	s9, a0
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (s9)
	vle32.v	v1, (s8)
	vfmul.vv	v2, v1, v0
	vfredosum.vs	v28, v2, v28
	vfredosum.vs	v29, v0, v29
	vfmul.vf	v0, v0, fa2
	vse32.v	v0, (s7)
	vfredosum.vs	v30, v0, v30
	vfmul.vv	v2, v0, v1
	vfredosum.vs	v31, v2, v31

	#NO_APP
	add	s2, s2, a3
	add	s9, s9, s3
	add	s8, s8, s3
	add	s7, s7, s3
	bltu	s2, t6, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s1, s1, 1
	add	a0, a0, ra
	add	a1, a1, ra
	add	a4, a4, ra
	bne	s1, s11, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	#APP
	vfmv.f.s	fa2, v28
	vfmv.f.s	fa1, v29
	vfmv.f.s	fa0, v30
	vfmv.f.s	ft0, v31

	#NO_APP
	add	a0, a5, s0
	fsw	fa2, 0(a0)
	add	a0, a6, s0
	fsw	fa1, 0(a0)
	add	a0, a7, s0
	add	s0, s0, t5
	addi	s10, s10, 1
	addi	t4, t4, 1024
	addi	t0, t0, 1024
	fsw	fa0, 0(a0)
	fsw	ft0, 0(s0)
	addi	s5, s5, 1024
	bne	s10, t2, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 24(sp)                      # 8-byte Folded Reload
	mv	a0, a3
	ld	a1, 40(sp)                      # 8-byte Folded Reload
.LBB0_8:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	flw	fa2, 0(a0)
.Lpcrel_hi0:
	auipc	a4, %pcrel_hi(.LCPI0_0)
	fld	fa1, %pcrel_lo(.Lpcrel_hi0)(a4)
	fcvt.d.s	fa2, fa2
	fadd.d	fa2, fa2, fa1
	fcvt.s.d	fa2, fa2
	fsqrt.s	fa2, fa2
	fdiv.s	fa2, fa4, fa2
	fsw	fa2, 0(a1)
	addi	a1, a1, 4
	addi	a0, a0, 4
	bne	a1, s6, .LBB0_8
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	s6, 48(sp)                      # 8-byte Folded Reload
	mv	s7, s4
	ld	a4, 32(sp)                      # 8-byte Folded Reload
	mv	s8, a4
	mv	s9, t1
.LBB0_10:                               #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	s3, 0
	#APP
	vsetvli	s5, t6, e32, m1, ta, ma
	#NO_APP
	slli	a0, s9, 2
	add	a1, a7, a0
	add	s1, t5, a0
	add	a0, a0, t3
	flw	fa2, 0(a1)
	flw	fa1, 0(s1)
	flw	fa0, 0(a0)
	slli	s10, s5, 2
	mv	s2, s6
	mv	t0, s7
	mv	t4, s8
.LBB0_11:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	s1, 0
	mv	s0, s2
	mv	a1, t0
	mv	a0, t4
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v0, (a0)
	vle32.v	v1, (a1)
	vfmul.vf	v1, v1, fa1
	vfadd.vf	v1, v1, fa2
	vfmul.vf	v1, v1, fa3
	vfsub.vv	v0, v0, v1
	vfmul.vf	v0, v0, fa0
	vse32.v	v0, (s0)

	#NO_APP
	add	s1, s1, s5
	add	a0, a0, s10
	add	a1, a1, s10
	add	s0, s0, s10
	bltu	s1, t6, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	s3, s3, 1
	add	t4, t4, ra
	add	t0, t0, ra
	add	s2, s2, ra
	bne	s3, s11, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	addi	s9, s9, 1
	addi	s8, s8, 1024
	addi	s7, s7, 1024
	addi	s6, s6, 1024
	bne	s9, t2, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_1 Depth=1
	ld	t4, 0(sp)                       # 8-byte Folded Reload
	addiw	t0, t4, 8
	addi	t1, t1, 8
	addi	t2, t2, 8
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	lui	s0, 2
	add	a0, a0, s0
	add	s4, s4, s0
	add	a4, a4, s0
	ld	a1, 40(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 32
	sd	a1, 40(sp)                      # 8-byte Folded Spill
	addi	a3, a3, 32
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	addi	s1, s1, 1
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	add	a1, a1, s0
	sd	a1, 48(sp)                      # 8-byte Folded Spill
	li	a1, 55
	bgeu	a1, t4, .LBB0_1
# %bb.16:
	ld	ra, 152(sp)                     # 8-byte Folded Reload
	ld	s0, 144(sp)                     # 8-byte Folded Reload
	ld	s1, 136(sp)                     # 8-byte Folded Reload
	ld	s2, 128(sp)                     # 8-byte Folded Reload
	ld	s3, 120(sp)                     # 8-byte Folded Reload
	ld	s4, 112(sp)                     # 8-byte Folded Reload
	ld	s5, 104(sp)                     # 8-byte Folded Reload
	ld	s6, 96(sp)                      # 8-byte Folded Reload
	ld	s7, 88(sp)                      # 8-byte Folded Reload
	ld	s8, 80(sp)                      # 8-byte Folded Reload
	ld	s9, 72(sp)                      # 8-byte Folded Reload
	ld	s10, 64(sp)                     # 8-byte Folded Reload
	ld	s11, 56(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 160
	ret
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
