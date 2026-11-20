	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool2_nhwc_batch32,"ax",@progbits
	.globl	mp_pool2_nhwc_batch32           # -- Begin function mp_pool2_nhwc_batch32
	.p2align	1
	.type	mp_pool2_nhwc_batch32,@function
mp_pool2_nhwc_batch32:                  # @mp_pool2_nhwc_batch32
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
	li	t2, 0
	li	a5, 1
	li	t0, 16
	li	s7, 64
	lui	a7, 1
	li	a4, 17
	slli	s8, a4, 8
	li	t1, 8
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	a5, 8(sp)                       # 8-byte Folded Spill
	sd	t2, 16(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	t3, 0
	slli	t4, t2, 16
	slli	t6, t2, 14
	add	t4, t4, a0
	add	t5, a1, t6
	add	t6, t6, a2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s5, 0
	slli	s2, t3, 13
	slli	s4, t3, 11
	add	s2, s2, t4
	add	s3, t5, s4
	add	s4, s4, t6
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	s1, 0
	slli	s0, s5, 9
	slli	a5, s5, 8
	add	s9, s2, s0
	add	s10, s3, a5
	add	s11, s4, a5
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	sub	a4, s7, s1
	slli	s0, s1, 2
	#APP
	vsetvli	ra, a4, e32, m1, ta, ma
	#NO_APP
	add	a4, s9, s0
	add	a5, s10, s0
	add	s0, s0, s11
	add	s6, a4, a7
	addi	a6, a4, 256
	add	a3, a4, s8
	#APP
	vle32.v	v1, (a4)
	vmv.v.i	v3, 0
	vle32.v	v2, (a6)
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vle32.v	v2, (s6)
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vle32.v	v2, (a3)
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (a5)
	vse32.v	v3, (s0)
	#NO_APP
	add	s1, s1, ra
	bltu	s1, s7, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s5, s5, 1
	bne	s5, t1, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	t3, t3, 1
	bne	t3, t1, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	t2, t2, 1
	bne	t2, t0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	t2, 16(sp)                      # 8-byte Folded Reload
	addi	t2, t2, 16
	ld	a3, 8(sp)                       # 8-byte Folded Reload
	andi	a3, a3, 1
	addi	t0, t0, 16
	li	a5, 0
	bnez	a3, .LBB0_1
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
	.size	mp_pool2_nhwc_batch32, .Lfunc_end0-mp_pool2_nhwc_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
