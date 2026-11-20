	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"rvv.c"
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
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
	li	a2, 0
	li	t5, 0
	li	t2, 0
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(I)
	lui	s0, 1
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(W)
	li	t4, 256
	lui	a3, 3
	li	s8, 64
	li	s9, 3
	lui	a5, 36
	lui	s1, 9
	addi	s3, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s6, a1, %pcrel_lo(.Lpcrel_hi1)
	addiw	a4, s0, 536
	addiw	a0, a3, 768
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	addiw	a0, a5, 768
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	addiw	a0, s1, 192
	sd	a0, 0(sp)                       # 8-byte Folded Spill
	lui	t3, 1
	add	ra, s3, s0
	addi	a0, s6, 16
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	addi	a0, s3, 2047
	addi	t1, a0, 1025
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_12 Depth 4
                                        #         Child Loop BB0_17 Depth 4
	li	a1, 0
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	li	a0, 288
	mul	a0, a2, a0
	addi	s11, a0, 304
	sd	ra, 16(sp)                      # 8-byte Folded Spill
	sd	t1, 8(sp)                       # 8-byte Folded Spill
	sd	t5, 24(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_12 Depth 4
                                        #         Child Loop BB0_17 Depth 4
	li	a5, 0
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	sd	a1, 64(sp)                      # 8-byte Folded Spill
	mul	s7, a1, a0
	ld	a6, 56(sp)                      # 8-byte Folded Reload
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_7 Depth 4
                                        #         Child Loop BB0_12 Depth 4
                                        #         Child Loop BB0_17 Depth 4
	#APP
	vsetvli	s4, t4, e32, m8, ta, ma
	#NO_APP
	slli	s2, a5, 8
	slli	a7, a5, 12
.Lpcrel_hi2:
	auipc	a0, %pcrel_hi(O)
	addi	t0, a0, %pcrel_lo(.Lpcrel_hi2)
	beqz	t2, .LBB0_5
# %bb.4:                                #   in Loop: Header=BB0_3 Depth=3
	add	a0, a7, s2
	add	a1, t0, s7
	add	a0, a0, a1
	#APP
	vle32.v	v0, (a0)
	#NO_APP
	addi	a1, a0, 1024
	addi	a0, a0, 2047
	#APP
	vle32.v	v8, (a1)
	#NO_APP
	addi	a0, a0, 1
	#APP
	vle32.v	v16, (a0)
	#NO_APP
	j	.LBB0_6
.LBB0_5:                                #   in Loop: Header=BB0_3 Depth=3
	#APP
	vmv.v.i	v0, 0
	#NO_APP
	#APP
	vmv.v.i	v8, 0
	#NO_APP
	#APP
	vmv.v.i	v16, 0
	#NO_APP
.LBB0_6:                                #   in Loop: Header=BB0_3 Depth=3
	li	a0, 1152
	mul	a0, a5, a0
	slli	s4, s4, 2
	add	a0, a0, s11
	add	s10, s6, a0
	add	a3, s3, s4
	mv	s5, t5
	mv	s1, a6
.LBB0_7:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	add	t6, s3, s5
	#APP
	vle32.v	v24, (t6)
	#NO_APP
	flw	fa5, -16(s1)
	add	a1, a3, s5
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 0(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -12(s1)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 4(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -8(s1)
	addi	a0, t6, 136
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a0)
	#NO_APP
	flw	fa5, -4(s1)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 136(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 140(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 4(s1)
	addi	a0, t6, 272
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a0)
	#NO_APP
	flw	fa5, 8(s1)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 272(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 12(s1)
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	flw	fa5, 276(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 16(s1)
	addi	a0, t6, 1024
	#APP
	vfmacc.vf	v0, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a0)
	#NO_APP
	flw	fa5, -16(s1)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1024(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -12(s1)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1028(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -8(s1)
	addi	a0, t6, 1160
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a0)
	#NO_APP
	flw	fa5, -4(s1)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1160(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1164(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 4(s1)
	addi	a0, t6, 1296
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a0)
	#NO_APP
	flw	fa5, 8(s1)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1296(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 12(s1)
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	flw	fa5, 1300(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 16(s1)
	addi	a0, t6, 2047
	addi	s0, a0, 1
	#APP
	vfmacc.vf	v8, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (s0)
	#NO_APP
	flw	fa5, -16(s1)
	addi	a1, a1, 2047
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 1(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -12(s1)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 5(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, -8(s1)
	addi	s0, a0, 137
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (s0)
	#NO_APP
	flw	fa5, -4(s1)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 137(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 141(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 4(s1)
	addi	a0, a0, 273
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	#APP
	vle32.v	v24, (a0)
	#NO_APP
	flw	fa5, 8(s1)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 273(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 12(s1)
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	flw	fa5, 277(a1)
	#APP
	vfslide1down.vf	v24, v24, fa5
	#NO_APP
	flw	fa5, 16(s1)
	addi	s1, s1, 36
	#APP
	vfmacc.vf	v16, fa5, v24
	#NO_APP
	add	s5, s5, a4
	bne	s1, s10, .LBB0_7
# %bb.8:                                #   in Loop: Header=BB0_3 Depth=3
	add	a1, a7, s2
	add	t0, t0, s7
	add	a1, a1, t0
	#APP
	vse32.v	v0, (a1)
	#NO_APP
	addi	a0, a1, 1024
	addi	a3, a1, 2047
	#APP
	vse32.v	v8, (a0)
	#NO_APP
	addi	a0, a3, 1
	#APP
	vse32.v	v16, (a0)
	#NO_APP
	beqz	t2, .LBB0_10
# %bb.9:                                #   in Loop: Header=BB0_3 Depth=3
	addi	a0, a3, 1025
	#APP
	vle32.v	v0, (a0)
	#NO_APP
	j	.LBB0_11
.LBB0_10:                               #   in Loop: Header=BB0_3 Depth=3
	#APP
	vmv.v.i	v0, 0
	#NO_APP
.LBB0_11:                               #   in Loop: Header=BB0_3 Depth=3
	mv	a0, t1
	mv	s1, a6
.LBB0_12:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v8, (a0)
	#NO_APP
	flw	fa5, -16(s1)
	add	s0, a0, s4
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(s0)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, -12(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 4(s0)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, -8(s1)
	addi	a2, a0, 136
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (a2)
	#NO_APP
	flw	fa5, -4(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 136(s0)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 140(s0)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 4(s1)
	addi	a2, a0, 272
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (a2)
	#NO_APP
	flw	fa5, 8(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 272(s0)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 12(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 276(s0)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 16(s1)
	addi	s1, s1, 36
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	add	a0, a0, a4
	bne	s1, s10, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_3 Depth=3
	addi	a0, a3, 1025
	#APP
	vse32.v	v0, (a0)
	#NO_APP
	#APP
	vsetvli	a3, s8, e32, m8, ta, ma
	#NO_APP
	add	a1, a1, t3
	beqz	t2, .LBB0_15
# %bb.14:                               #   in Loop: Header=BB0_3 Depth=3
	#APP
	vle32.v	v0, (a1)
	#NO_APP
	j	.LBB0_16
.LBB0_15:                               #   in Loop: Header=BB0_3 Depth=3
	#APP
	vmv.v.i	v0, 0
	#NO_APP
.LBB0_16:                               #   in Loop: Header=BB0_3 Depth=3
	slli	a3, a3, 2
	mv	a0, ra
	mv	s1, a6
.LBB0_17:                               #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	#APP
	vle32.v	v8, (a0)
	#NO_APP
	flw	fa5, -16(s1)
	add	a2, a0, a3
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 0(a2)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, -12(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 4(a2)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, -8(s1)
	addi	s0, a0, 136
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s0)
	#NO_APP
	flw	fa5, -4(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 136(a2)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 0(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 140(a2)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 4(s1)
	addi	s0, a0, 272
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	#APP
	vle32.v	v8, (s0)
	#NO_APP
	flw	fa5, 8(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 272(a2)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 12(s1)
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	flw	fa5, 276(a2)
	#APP
	vfslide1down.vf	v8, v8, fa5
	#NO_APP
	flw	fa5, 16(s1)
	addi	s1, s1, 36
	#APP
	vfmacc.vf	v0, fa5, v8
	#NO_APP
	add	a0, a0, a4
	bne	s1, s10, .LBB0_17
# %bb.18:                               #   in Loop: Header=BB0_3 Depth=3
	#APP
	vse32.v	v0, (a1)
	#NO_APP
	addi	a5, a5, 1
	addi	a6, a6, 1152
	bne	a5, s9, .LBB0_3
# %bb.19:                               #   in Loop: Header=BB0_2 Depth=2
	ld	a1, 64(sp)                      # 8-byte Folded Reload
	addi	a1, a1, 1
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	add	t5, t5, a0
	add	t1, t1, a0
	add	ra, ra, a0
	li	a0, 32
	bne	a1, a0, .LBB0_2
# %bb.20:                               #   in Loop: Header=BB0_1 Depth=1
	addiw	t2, t2, 1
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 288
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	t5, 24(sp)                      # 8-byte Folded Reload
	ld	a0, 0(sp)                       # 8-byte Folded Reload
	add	t5, t5, a0
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	addi	a2, a2, 1
	ld	t1, 8(sp)                       # 8-byte Folded Reload
	add	t1, t1, a0
	ld	ra, 16(sp)                      # 8-byte Folded Reload
	add	ra, ra, a0
	li	a0, 4
	bne	t2, a0, .LBB0_1
# %bb.21:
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
	.addrsig_sym O
	.addrsig_sym I
