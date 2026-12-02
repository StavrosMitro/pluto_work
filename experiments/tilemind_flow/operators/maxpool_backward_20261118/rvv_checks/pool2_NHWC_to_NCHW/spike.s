	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool2_nhwc_to_nchw_backward_batch32,"ax",@progbits
	.globl	mp_pool2_nhwc_to_nchw_backward_batch32 # -- Begin function mp_pool2_nhwc_to_nchw_backward_batch32
	.p2align	1
	.type	mp_pool2_nhwc_to_nchw_backward_batch32,@function
mp_pool2_nhwc_to_nchw_backward_batch32: # @mp_pool2_nhwc_to_nchw_backward_batch32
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
	li	a4, 1
	li	t0, 16
	li	s7, 64
	li	s6, 1024
	li	t6, 8
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	a4, 0(sp)                       # 8-byte Folded Spill
	mv	t1, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	t2, 0
	slli	t4, t1, 14
	slli	t5, t1, 16
	add	t3, a0, t4
	add	t4, t4, a1
	add	t5, t5, a2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s5, 0
	slli	s3, t2, 11
	slli	s4, t2, 7
	add	s2, t3, s3
	add	s3, s3, t4
	add	s4, s4, t5
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	s1, 0
	slli	a4, s5, 8
	slli	a3, s5, 3
	add	s8, s2, a4
	add	s9, s3, a4
	add	s10, s4, a3
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	sub	a5, s7, s1
	slli	s0, s1, 2
	slli	a4, s1, 10
	#APP
	vsetvli	s11, a5, e32, m1, ta, ma
	#NO_APP
	add	ra, s8, s0
	add	s0, s0, s9
	add	a4, a4, s10
	addi	a5, a4, 4
	addi	a3, a4, 64
	addi	a6, a4, 68
	#APP
	vle32.v	v1, (ra)
	vle32.v	v2, (s0)
	vmseq.vi	v0, v2, 0
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (a4), s6
	vmseq.vi	v0, v2, 1
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (a5), s6
	vmseq.vi	v0, v2, 2
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (a3), s6
	vmseq.vi	v0, v2, 3
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (a6), s6

	#NO_APP
	add	s1, s1, s11
	bltu	s1, s7, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s5, s5, 1
	bne	s5, t6, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t2, t2, 1
	bne	t2, t6, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	t1, t1, 1
	bne	t1, t0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a7, a7, 16
	ld	a3, 0(sp)                       # 8-byte Folded Reload
	andi	a3, a3, 1
	addi	t0, t0, 16
	li	a4, 0
	bnez	a3, .LBB0_1
# %bb.10:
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
	.size	mp_pool2_nhwc_to_nchw_backward_batch32, .Lfunc_end0-mp_pool2_nhwc_to_nchw_backward_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
