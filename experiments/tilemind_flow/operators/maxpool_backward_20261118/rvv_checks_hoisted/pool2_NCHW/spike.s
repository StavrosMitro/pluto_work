	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool2_nchw_backward_batch32,"ax",@progbits
	.globl	mp_pool2_nchw_backward_batch32  # -- Begin function mp_pool2_nchw_backward_batch32
	.p2align	1
	.type	mp_pool2_nchw_backward_batch32,@function
mp_pool2_nchw_backward_batch32:         # @mp_pool2_nchw_backward_batch32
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
	li	a6, 0
	li	t5, 8
	li	s1, 1
	li	t3, 16
	li	t4, 64
	lui	a7, 4
	lui	t0, 16
	#APP
	vsetvli	s0, t5, e32, m1, ta, ma
	#NO_APP
	slli	a5, s0, 2
	slli	a3, s0, 3
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	sd	a0, 16(sp)                      # 8-byte Folded Spill
	sd	a1, 24(sp)                      # 8-byte Folded Spill
	mv	s5, a6
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s6, 0
	mv	s2, a2
	mv	s3, a0
	mv	s4, a1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s10, 0
	mv	s7, s2
	mv	s8, s3
	mv	s9, s4
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	a4, 0
	mv	s11, s7
	mv	ra, s8
	mv	s1, s9
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	addi	t6, s11, 4
	addi	t2, s11, 64
	addi	t1, s11, 68
	#APP
	vle32.v	v1, (ra)
	vle32.v	v2, (s1)
	vmseq.vi	v0, v2, 0
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (s11), t5
	vmseq.vi	v0, v2, 1
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (t6), t5
	vmseq.vi	v0, v2, 2
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (t2), t5
	vmseq.vi	v0, v2, 3
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (t1), t5

	#NO_APP
	add	a4, a4, s0
	add	s1, s1, a5
	add	ra, ra, a5
	add	s11, s11, a3
	bltu	a4, t5, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s10, s10, 1
	addi	s9, s9, 32
	addi	s8, s8, 32
	addi	s7, s7, 128
	bne	s10, t5, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s6, s6, 1
	addi	s4, s4, 256
	addi	s3, s3, 256
	addi	s2, s2, 1024
	bne	s6, t4, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s5, s5, 1
	add	a1, a1, a7
	add	a0, a0, a7
	add	a2, a2, t0
	bne	s5, t3, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a6, a6, 16
	addi	t3, t3, 16
	ld	a1, 24(sp)                      # 8-byte Folded Reload
	lui	a2, 64
	add	a1, a1, a2
	ld	a0, 16(sp)                      # 8-byte Folded Reload
	add	a0, a0, a2
	ld	a4, 8(sp)                       # 8-byte Folded Reload
	andi	a4, a4, 1
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	lui	s1, 256
	add	a2, a2, s1
	li	s1, 0
	bnez	a4, .LBB0_1
# %bb.10:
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
	.size	mp_pool2_nchw_backward_batch32, .Lfunc_end0-mp_pool2_nchw_backward_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
