	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool1_nhwc_backward_batch32,"ax",@progbits
	.globl	mp_pool1_nhwc_backward_batch32  # -- Begin function mp_pool1_nhwc_backward_batch32
	.p2align	1
	.type	mp_pool1_nhwc_backward_batch32,@function
mp_pool1_nhwc_backward_batch32:         # @mp_pool1_nhwc_backward_batch32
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
	li	t3, 0
	li	a3, 0
	li	t0, 8
	li	s8, 32
	lui	a7, 1
	li	t1, 16
	addiw	s9, a7, 128
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	a3, 8(sp)                       # 8-byte Folded Spill
	sd	t3, 16(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	t4, 0
	slli	t6, t3, 15
	slli	s2, t3, 17
	add	t5, a0, t6
	add	t6, t6, a1
	add	s2, s2, a2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s6, 0
	slli	s4, t4, 11
	slli	s5, t4, 13
	add	s3, t5, s4
	add	s4, s4, t6
	add	s5, s5, s2
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	s0, 0
	slli	a3, s6, 7
	slli	a4, s6, 8
	add	s10, s3, a3
	add	s11, s4, a3
	add	ra, s5, a4
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	sub	a5, s8, s0
	slli	s1, s0, 2
	#APP
	vsetvli	a5, a5, e32, m1, ta, ma
	#NO_APP
	add	a3, s10, s1
	add	a4, s11, s1
	add	s7, ra, s1
	addi	t2, s7, 128
	add	a6, s7, a7
	add	s1, s7, s9
	#APP
	vle32.v	v1, (a3)
	vle32.v	v2, (a4)
	vmseq.vi	v0, v2, 0
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (s7)
	vmseq.vi	v0, v2, 1
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (t2)
	vmseq.vi	v0, v2, 2
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (a6)
	vmseq.vi	v0, v2, 3
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vse32.v	v3, (s1)

	#NO_APP
	add	s0, s0, a5
	bltu	s0, s8, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s6, s6, 1
	bne	s6, t1, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t4, t4, 1
	bne	t4, t1, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	t3, t3, 1
	bne	t3, t0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	addiw	a3, a3, 1
	ld	t3, 16(sp)                      # 8-byte Folded Reload
	addi	t3, t3, 8
	addi	t0, t0, 8
	li	a4, 4
	bne	a3, a4, .LBB0_1
# %bb.10:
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
	.size	mp_pool1_nhwc_backward_batch32, .Lfunc_end0-mp_pool1_nhwc_backward_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
