	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool1_nhwc_batch32,"ax",@progbits
	.globl	mp_pool1_nhwc_batch32           # -- Begin function mp_pool1_nhwc_batch32
	.p2align	1
	.type	mp_pool1_nhwc_batch32,@function
mp_pool1_nhwc_batch32:                  # @mp_pool1_nhwc_batch32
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
	slli	t5, t3, 17
	slli	s2, t3, 15
	add	t5, t5, a0
	add	t6, a1, s2
	add	s2, s2, a2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s6, 0
	slli	s3, t4, 13
	slli	s5, t4, 11
	add	s3, s3, t5
	add	s4, t6, s5
	add	s5, s5, s2
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	s0, 0
	slli	s1, s6, 8
	slli	a4, s6, 7
	add	s10, s3, s1
	add	s11, s4, a4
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
	add	s7, s10, s1
	add	a4, s11, s1
	add	s1, s1, ra
	add	t2, s7, a7
	addi	a6, s7, 128
	add	a3, s7, s9
	#APP
	vle32.v	v1, (s7)
	vmv.v.i	v3, 0
	vle32.v	v2, (a6)
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vle32.v	v2, (t2)
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vle32.v	v2, (a3)
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (a4)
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
	.size	mp_pool1_nhwc_batch32, .Lfunc_end0-mp_pool1_nhwc_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
