	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool1_nhwc_to_nchw_backward_batch32,"ax",@progbits
	.globl	mp_pool1_nhwc_to_nchw_backward_batch32 # -- Begin function mp_pool1_nhwc_to_nchw_backward_batch32
	.p2align	1
	.type	mp_pool1_nhwc_to_nchw_backward_batch32,@function
mp_pool1_nhwc_to_nchw_backward_batch32: # @mp_pool1_nhwc_to_nchw_backward_batch32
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
	mv	t1, a1
	mv	t3, a0
	li	s6, 0
	li	a6, 0
	li	a5, 32
	li	t0, 8
	lui	a3, 1
	li	t5, 16
	li	t6, 1
	lui	t4, 8
	#APP
	vsetvli	s2, a5, e32, m1, ta, ma
	#NO_APP
	slli	t6, t6, 11
	slli	s0, s2, 2
	slli	s1, s2, 12
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	a6, 0(sp)                       # 8-byte Folded Spill
	sd	a2, 32(sp)                      # 8-byte Folded Spill
	sd	t3, 16(sp)                      # 8-byte Folded Spill
	sd	t1, 24(sp)                      # 8-byte Folded Spill
	sd	s6, 8(sp)                       # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s7, 0
	mv	s3, a2
	mv	a0, t3
	mv	a1, t1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s11, 0
	mv	s8, s3
	mv	s4, a0
	mv	s5, a1
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	a4, 0
	mv	ra, s8
	mv	s9, s4
	mv	s10, s5
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	addi	a6, ra, 4
	addi	a7, ra, 128
	addi	t2, ra, 132
	#APP
	vle32.v	v1, (s9)
	vle32.v	v2, (s10)
	vmseq.vi	v0, v2, 0
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (ra), a3
	vmseq.vi	v0, v2, 1
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (a6), a3
	vmseq.vi	v0, v2, 2
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (a7), a3
	vmseq.vi	v0, v2, 3
	vmv.v.i	v3, 0
	vmerge.vvm	v3, v3, v1, v0
	vsse32.v	v3, (t2), a3

	#NO_APP
	add	a4, a4, s2
	add	s10, s10, s0
	add	s9, s9, s0
	add	ra, ra, s1
	bltu	a4, a5, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s11, s11, 1
	addi	s5, s5, 128
	addi	s4, s4, 128
	addi	s8, s8, 8
	bne	s11, t5, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s7, s7, 1
	add	a1, a1, t6
	add	a0, a0, t6
	addi	s3, s3, 256
	bne	s7, t5, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s6, s6, 1
	add	t1, t1, t4
	add	t3, t3, t4
	lui	a0, 32
	add	a2, a2, a0
	bne	s6, t0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a6, 0(sp)                       # 8-byte Folded Reload
	addiw	a6, a6, 1
	ld	s6, 8(sp)                       # 8-byte Folded Reload
	addi	s6, s6, 8
	addi	t0, t0, 8
	ld	t1, 24(sp)                      # 8-byte Folded Reload
	lui	a2, 64
	add	t1, t1, a2
	ld	t3, 16(sp)                      # 8-byte Folded Reload
	add	t3, t3, a2
	ld	a2, 32(sp)                      # 8-byte Folded Reload
	lui	a4, 256
	add	a2, a2, a4
	li	a4, 4
	bne	a6, a4, .LBB0_1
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
	.size	mp_pool1_nhwc_to_nchw_backward_batch32, .Lfunc_end0-mp_pool1_nhwc_to_nchw_backward_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
