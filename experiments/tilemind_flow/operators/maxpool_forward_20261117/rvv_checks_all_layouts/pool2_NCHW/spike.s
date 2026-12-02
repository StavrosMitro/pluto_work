	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool2_nchw_batch32,"ax",@progbits
	.globl	mp_pool2_nchw_batch32           # -- Begin function mp_pool2_nchw_batch32
	.p2align	1
	.type	mp_pool2_nchw_batch32,@function
mp_pool2_nchw_batch32:                  # @mp_pool2_nchw_batch32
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
	li	a6, 1
	li	t0, 16
	li	s6, 8
	li	t2, 64
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	mv	t1, a7
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	t6, 0
	slli	t3, t1, 16
	slli	t5, t1, 14
	add	t3, t3, a0
	add	t4, a1, t5
	add	t5, t5, a2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s5, 0
	slli	s2, t6, 10
	slli	s4, t6, 8
	add	s2, s2, t3
	add	s3, t4, s4
	add	s4, s4, t5
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	a4, 0
	slli	s0, s5, 7
	slli	a3, s5, 5
	add	s7, s2, s0
	add	s8, s3, a3
	add	s9, s4, a3
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	sub	a5, s6, a4
	slli	s0, a4, 3
	slli	s1, a4, 2
	#APP
	vsetvli	s10, a5, e32, m1, ta, ma
	#NO_APP
	add	s0, s0, s7
	add	s11, s8, s1
	add	ra, s9, s1
	addi	a5, s0, 64
	addi	a3, s0, 4
	addi	s1, s0, 68
	#APP
	vlse32.v	v1, (s0), s6
	vmv.v.i	v3, 0
	vlse32.v	v2, (a3), s6
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a5), s6
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (s1), s6
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (s11)
	vse32.v	v3, (ra)
	#NO_APP
	add	a4, a4, s10
	bltu	a4, s6, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s5, s5, 1
	bne	s5, s6, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t6, t6, 1
	bne	t6, t2, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	t1, t1, 1
	bne	t1, t0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a7, a7, 16
	andi	a3, a6, 1
	addi	t0, t0, 16
	li	a6, 0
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
	.size	mp_pool2_nchw_batch32, .Lfunc_end0-mp_pool2_nchw_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
