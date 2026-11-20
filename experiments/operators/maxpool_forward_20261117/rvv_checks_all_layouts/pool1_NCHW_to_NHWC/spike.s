	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool1_nchw_to_nhwc_batch32,"ax",@progbits
	.globl	mp_pool1_nchw_to_nhwc_batch32   # -- Begin function mp_pool1_nchw_to_nhwc_batch32
	.p2align	1
	.type	mp_pool1_nchw_to_nhwc_batch32,@function
mp_pool1_nchw_to_nhwc_batch32:          # @mp_pool1_nchw_to_nhwc_batch32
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
	li	a3, 0
	li	t0, 8
	li	s8, 32
	lui	s7, 1
	li	s2, 16
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	a3, 0(sp)                       # 8-byte Folded Spill
	mv	t2, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	t3, 0
	slli	t4, t2, 17
	slli	t6, t2, 15
	add	t4, t4, a0
	add	t5, a1, t6
	add	t6, t6, a2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s6, 0
	slli	s3, t3, 8
	slli	s5, t3, 11
	add	s3, s3, t4
	add	s4, t5, s5
	add	s5, s5, t6
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	a5, 0
	slli	s1, s6, 3
	slli	a3, s6, 7
	add	s9, s3, s1
	add	s10, s4, a3
	add	s11, s5, a3
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	sub	a4, s8, a5
	slli	s1, a5, 12
	slli	s0, a5, 2
	#APP
	vsetvli	ra, a4, e32, m1, ta, ma
	#NO_APP
	add	s1, s1, s9
	add	a3, s10, s0
	add	s0, s0, s11
	addi	a4, s1, 128
	addi	t1, s1, 4
	addi	a6, s1, 132
	#APP
	vlse32.v	v1, (s1), s7
	vmv.v.i	v3, 0
	vlse32.v	v2, (t1), s7
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a4), s7
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a6), s7
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (a3)
	vse32.v	v3, (s0)
	#NO_APP
	add	a5, a5, ra
	bltu	a5, s8, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s6, s6, 1
	bne	s6, s2, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t3, t3, 1
	bne	t3, s2, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	t2, t2, 1
	bne	t2, t0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 0(sp)                       # 8-byte Folded Reload
	addiw	a3, a3, 1
	addi	a7, a7, 8
	addi	t0, t0, 8
	li	a4, 4
	bne	a3, a4, .LBB0_1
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
	.size	mp_pool1_nchw_to_nhwc_batch32, .Lfunc_end0-mp_pool1_nchw_to_nhwc_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
