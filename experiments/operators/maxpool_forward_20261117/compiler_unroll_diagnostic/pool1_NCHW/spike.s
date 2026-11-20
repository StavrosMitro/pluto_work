	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"simple.c"
	.section	.text.mp_pool1_nchw_batch32,"ax",@progbits
	.globl	mp_pool1_nchw_batch32           # -- Begin function mp_pool1_nchw_batch32
	.p2align	1
	.type	mp_pool1_nchw_batch32,@function
mp_pool1_nchw_batch32:                  # @mp_pool1_nchw_batch32
# %bb.0:
	addi	sp, sp, -96
	sd	s0, 88(sp)                      # 8-byte Folded Spill
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	sd	s2, 72(sp)                      # 8-byte Folded Spill
	sd	s3, 64(sp)                      # 8-byte Folded Spill
	sd	s4, 56(sp)                      # 8-byte Folded Spill
	sd	s5, 48(sp)                      # 8-byte Folded Spill
	sd	s6, 40(sp)                      # 8-byte Folded Spill
	sd	s7, 32(sp)                      # 8-byte Folded Spill
	sd	s8, 24(sp)                      # 8-byte Folded Spill
	sd	s9, 16(sp)                      # 8-byte Folded Spill
	sd	s10, 8(sp)                      # 8-byte Folded Spill
	sd	s11, 0(sp)                      # 8-byte Folded Spill
	li	a6, 0
	li	s4, 16
	li	s3, 8
	li	a7, 32
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	t3, 0
	slli	t0, a6, 17
	slli	t2, a6, 15
	add	t0, t0, a0
	add	t1, a1, t2
	add	t2, t2, a2
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
	li	s2, 0
	slli	t4, t3, 12
	slli	t6, t3, 10
	add	t4, t4, t0
	add	t5, t1, t6
	add	t6, t6, t2
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
	li	s0, 0
	slli	s1, s2, 8
	slli	a5, s2, 6
	add	s5, t4, s1
	add	s6, t5, a5
	add	s7, t6, a5
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	sub	a4, s4, s0
	slli	s1, s0, 3
	slli	a3, s0, 2
	#APP
	vsetvli	s8, a4, e32, m1, ta, ma
	#NO_APP
	add	s1, s1, s5
	add	s9, s6, a3
	add	s10, s7, a3
	addi	a4, s1, 128
	addi	a5, s1, 4
	addi	a3, s1, 132
	#APP
	vlse32.v	v1, (s1), s3
	vmv.v.i	v3, 0
	vlse32.v	v2, (a5), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a4), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a3), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (s9)
	vse32.v	v3, (s10)
	#NO_APP
	add	s0, s0, s8
	bltu	s0, s4, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s2, s2, 1
	bne	s2, s4, .LBB0_3
# %bb.6:                                #   in Loop: Header=BB0_2 Depth=2
	addi	t3, t3, 1
	bne	t3, a7, .LBB0_2
# %bb.7:                                #   in Loop: Header=BB0_1 Depth=1
	addi	a6, a6, 1
	bne	a6, s3, .LBB0_1
# %bb.8:
	li	s3, 8
	li	s4, 16
	li	a7, 32
	li	a6, 8
.LBB0_9:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_10 Depth 2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	t3, 0
	slli	t0, a6, 17
	slli	t2, a6, 15
	add	t0, t0, a0
	add	t1, a1, t2
	add	t2, t2, a2
.LBB0_10:                               #   Parent Loop BB0_9 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_11 Depth 3
                                        #         Child Loop BB0_12 Depth 4
	li	s2, 0
	slli	t4, t3, 12
	slli	t6, t3, 10
	add	t4, t4, t0
	add	t5, t1, t6
	add	t6, t6, t2
.LBB0_11:                               #   Parent Loop BB0_9 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_12 Depth 4
	li	s0, 0
	slli	s1, s2, 8
	slli	a3, s2, 6
	add	s5, t4, s1
	add	s6, t5, a3
	add	s7, t6, a3
.LBB0_12:                               #   Parent Loop BB0_9 Depth=1
                                        #     Parent Loop BB0_10 Depth=2
                                        #       Parent Loop BB0_11 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	sub	a4, s4, s0
	slli	s1, s0, 3
	slli	a5, s0, 2
	#APP
	vsetvli	s8, a4, e32, m1, ta, ma
	#NO_APP
	add	s1, s1, s5
	add	s9, s6, a5
	add	s10, s7, a5
	addi	a4, s1, 128
	addi	a3, s1, 4
	addi	a5, s1, 132
	#APP
	vlse32.v	v1, (s1), s3
	vmv.v.i	v3, 0
	vlse32.v	v2, (a3), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a4), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a5), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (s9)
	vse32.v	v3, (s10)
	#NO_APP
	add	s0, s0, s8
	bltu	s0, s4, .LBB0_12
# %bb.13:                               #   in Loop: Header=BB0_11 Depth=3
	addi	s2, s2, 1
	bne	s2, s4, .LBB0_11
# %bb.14:                               #   in Loop: Header=BB0_10 Depth=2
	addi	t3, t3, 1
	bne	t3, a7, .LBB0_10
# %bb.15:                               #   in Loop: Header=BB0_9 Depth=1
	addi	a6, a6, 1
	bne	a6, s4, .LBB0_9
# %bb.16:
	li	s5, 16
	li	s4, 8
	li	t0, 32
	li	a6, 24
	li	a7, 16
.LBB0_17:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_18 Depth 2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
	li	t4, 0
	slli	t1, a7, 17
	slli	t3, a7, 15
	add	t1, t1, a0
	add	t2, a1, t3
	add	t3, t3, a2
.LBB0_18:                               #   Parent Loop BB0_17 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_19 Depth 3
                                        #         Child Loop BB0_20 Depth 4
	li	s3, 0
	slli	t5, t4, 12
	slli	s2, t4, 10
	add	t5, t5, t1
	add	t6, t2, s2
	add	s2, s2, t3
.LBB0_19:                               #   Parent Loop BB0_17 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_20 Depth 4
	li	s1, 0
	slli	s0, s3, 8
	slli	a4, s3, 6
	add	s6, t5, s0
	add	s7, t6, a4
	add	s8, s2, a4
.LBB0_20:                               #   Parent Loop BB0_17 Depth=1
                                        #     Parent Loop BB0_18 Depth=2
                                        #       Parent Loop BB0_19 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	sub	a3, s5, s1
	slli	s0, s1, 3
	slli	a5, s1, 2
	#APP
	vsetvli	s9, a3, e32, m1, ta, ma
	#NO_APP
	add	s0, s0, s6
	add	s10, s7, a5
	add	s11, s8, a5
	addi	a3, s0, 128
	addi	a4, s0, 4
	addi	a5, s0, 132
	#APP
	vlse32.v	v1, (s0), s4
	vmv.v.i	v3, 0
	vlse32.v	v2, (a4), s4
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a3), s4
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a5), s4
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (s10)
	vse32.v	v3, (s11)
	#NO_APP
	add	s1, s1, s9
	bltu	s1, s5, .LBB0_20
# %bb.21:                               #   in Loop: Header=BB0_19 Depth=3
	addi	s3, s3, 1
	bne	s3, s5, .LBB0_19
# %bb.22:                               #   in Loop: Header=BB0_18 Depth=2
	addi	t4, t4, 1
	bne	t4, t0, .LBB0_18
# %bb.23:                               #   in Loop: Header=BB0_17 Depth=1
	addi	a7, a7, 1
	bne	a7, a6, .LBB0_17
# %bb.24:
	li	a6, 24
	li	s4, 16
	li	s3, 8
	li	a7, 32
.LBB0_25:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_26 Depth 2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
	li	t3, 0
	slli	t0, a6, 17
	slli	t2, a6, 15
	add	t0, t0, a0
	add	t1, a1, t2
	add	t2, t2, a2
.LBB0_26:                               #   Parent Loop BB0_25 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_27 Depth 3
                                        #         Child Loop BB0_28 Depth 4
	li	s2, 0
	slli	t4, t3, 12
	slli	t6, t3, 10
	add	t4, t4, t0
	add	t5, t1, t6
	add	t6, t6, t2
.LBB0_27:                               #   Parent Loop BB0_25 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_28 Depth 4
	li	s1, 0
	slli	s0, s2, 8
	slli	a5, s2, 6
	add	s5, t4, s0
	add	s6, t5, a5
	add	s7, t6, a5
.LBB0_28:                               #   Parent Loop BB0_25 Depth=1
                                        #     Parent Loop BB0_26 Depth=2
                                        #       Parent Loop BB0_27 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	sub	a4, s4, s1
	slli	s0, s1, 3
	slli	a3, s1, 2
	#APP
	vsetvli	s8, a4, e32, m1, ta, ma
	#NO_APP
	add	s0, s0, s5
	add	s9, s6, a3
	add	s10, s7, a3
	addi	a4, s0, 128
	addi	a5, s0, 4
	addi	a3, s0, 132
	#APP
	vlse32.v	v1, (s0), s3
	vmv.v.i	v3, 0
	vlse32.v	v2, (a5), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a4), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v2, v0
	vlse32.v	v2, (a3), s3
	vmflt.vv	v0, v1, v2
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v2, v0
	vse32.v	v1, (s9)
	vse32.v	v3, (s10)
	#NO_APP
	add	s1, s1, s8
	bltu	s1, s4, .LBB0_28
# %bb.29:                               #   in Loop: Header=BB0_27 Depth=3
	addi	s2, s2, 1
	bne	s2, s4, .LBB0_27
# %bb.30:                               #   in Loop: Header=BB0_26 Depth=2
	addi	t3, t3, 1
	bne	t3, a7, .LBB0_26
# %bb.31:                               #   in Loop: Header=BB0_25 Depth=1
	addi	a6, a6, 1
	bne	a6, a7, .LBB0_25
# %bb.32:
	ld	s0, 88(sp)                      # 8-byte Folded Reload
	ld	s1, 80(sp)                      # 8-byte Folded Reload
	ld	s2, 72(sp)                      # 8-byte Folded Reload
	ld	s3, 64(sp)                      # 8-byte Folded Reload
	ld	s4, 56(sp)                      # 8-byte Folded Reload
	ld	s5, 48(sp)                      # 8-byte Folded Reload
	ld	s6, 40(sp)                      # 8-byte Folded Reload
	ld	s7, 32(sp)                      # 8-byte Folded Reload
	ld	s8, 24(sp)                      # 8-byte Folded Reload
	ld	s9, 16(sp)                      # 8-byte Folded Reload
	ld	s10, 8(sp)                      # 8-byte Folded Reload
	ld	s11, 0(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 96
	ret
.Lfunc_end0:
	.size	mp_pool1_nchw_batch32, .Lfunc_end0-mp_pool1_nchw_batch32
                                        # -- End function
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
