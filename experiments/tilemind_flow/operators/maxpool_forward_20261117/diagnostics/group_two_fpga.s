	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.text.mp_pool1_nchw_batch32,"ax",@progbits
	.globl	mp_pool1_nchw_batch32           # -- Begin function mp_pool1_nchw_batch32
	.p2align	1
	.type	mp_pool1_nchw_batch32,@function
mp_pool1_nchw_batch32:                  # @mp_pool1_nchw_batch32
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
	mv	t1, a2
	mv	t3, a1
	li	a3, 0
	li	a4, 16
	addi	a7, a0, 388
	li	a5, 8
	li	t6, 14
	lui	t0, 1
	li	t2, 32
	#APP
	vsetvli	s2, a4, e32, m1, ta, ma
	#NO_APP
	slli	a0, s2, 2
	slli	s0, s2, 3
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	sd	a3, 16(sp)                      # 8-byte Folded Spill
	li	s3, 0
	sd	a7, 8(sp)                       # 8-byte Folded Spill
	sd	t3, 24(sp)                      # 8-byte Folded Spill
	sd	t1, 32(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s7, 0
	mv	s4, a7
	mv	s5, t3
	mv	s6, t1
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s1, 0
	mv	s8, s4
	mv	s9, s5
	mv	s10, s6
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	li	a3, 0
	mv	t5, s1
	mv	s11, s8
	mv	ra, s9
	mv	s1, s10
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
	addi	a6, s11, -388
	addi	t4, s11, -132
	#APP
	vlse32.v	v1, (a6), a5
	vmv.v.i	v3, 0

	#NO_APP
	addi	a2, s11, -384
	#APP
	vlse32.v	v2, (t4), a5
	vmv.v.i	v4, 0

	#NO_APP
	addi	a1, s11, -128
	#APP
	vlse32.v	v31, (a2), a5
	vmflt.vv	v0, v1, v31
	vmerge.vim	v3, v3, 1, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	addi	a2, s11, -260
	#APP
	vlse32.v	v31, (a1), a5
	vmflt.vv	v0, v2, v31
	vmerge.vim	v4, v4, 1, v0
	vmerge.vvm	v2, v2, v31, v0

	#NO_APP
	addi	a1, s11, -4
	#APP
	vlse32.v	v31, (a2), a5
	vmflt.vv	v0, v1, v31
	vmerge.vim	v3, v3, 2, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	addi	a2, s11, -256
	#APP
	vlse32.v	v31, (a1), a5
	vmflt.vv	v0, v2, v31
	vmerge.vim	v4, v4, 2, v0
	vmerge.vvm	v2, v2, v31, v0

	#NO_APP
	addi	a1, ra, 64
	#APP
	vlse32.v	v31, (a2), a5
	vmflt.vv	v0, v1, v31
	vmerge.vim	v3, v3, 3, v0
	vmerge.vvm	v1, v1, v31, v0

	#NO_APP
	addi	a2, s1, 64
	#APP
	vlse32.v	v31, (s11), a5
	vmflt.vv	v0, v2, v31
	vmerge.vim	v4, v4, 3, v0
	vmerge.vvm	v2, v2, v31, v0

	#NO_APP
	#APP
	vse32.v	v1, (ra)
	vse32.v	v3, (s1)

	#NO_APP
	#APP
	vse32.v	v2, (a1)
	vse32.v	v4, (a2)

	#NO_APP
	add	a3, a3, s2
	add	s1, s1, a0
	add	ra, ra, a0
	add	s11, s11, s0
	bltu	a3, a4, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	addi	s1, t5, 2
	addi	s10, s10, 128
	addi	s9, s9, 128
	addi	s8, s8, 512
	bltu	t5, t6, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	addi	s7, s7, 1
	addi	s6, s6, 1024
	addi	s5, s5, 1024
	add	s4, s4, t0
	bne	s7, t2, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	addi	s3, s3, 1
	lui	a1, 8
	add	t1, t1, a1
	add	t3, t3, a1
	lui	a1, 32
	add	a7, a7, a1
	bne	s3, a5, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	ld	a3, 16(sp)                      # 8-byte Folded Reload
	addi	a3, a3, 1
	ld	t1, 32(sp)                      # 8-byte Folded Reload
	lui	s1, 64
	add	t1, t1, s1
	ld	t3, 24(sp)                      # 8-byte Folded Reload
	add	t3, t3, s1
	ld	a7, 8(sp)                       # 8-byte Folded Reload
	lui	s1, 256
	add	a7, a7, s1
	li	s1, 4
	bne	a3, s1, .LBB0_1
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
	.size	mp_pool1_nchw_batch32, .Lfunc_end0-mp_pool1_nchw_batch32
                                        # -- End function
	.section	.text.kernel,"ax",@progbits
	.globl	kernel                          # -- Begin function kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
# %bb.0:
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(input)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(output)
.Lpcrel_hi2:
	auipc	a2, %pcrel_hi(indices)
	addi	a0, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	a1, a1, %pcrel_lo(.Lpcrel_hi1)
	addi	a2, a2, %pcrel_lo(.Lpcrel_hi2)
	tail	mp_pool1_nchw_batch32
.Lfunc_end1:
	.size	kernel, .Lfunc_end1-kernel
                                        # -- End function
	.type	input,@object                   # @input
	.section	.bss.input,"aw",@nobits
	.globl	input
	.p2align	2, 0x0
input:
	.zero	4194304
	.size	input, 4194304

	.type	output,@object                  # @output
	.section	.bss.output,"aw",@nobits
	.globl	output
	.p2align	2, 0x0
output:
	.zero	1048576
	.size	output, 1048576

	.type	indices,@object                 # @indices
	.section	.bss.indices,"aw",@nobits
	.globl	indices
	.p2align	2, 0x0
indices:
	.zero	1048576
	.size	indices, 1048576

	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym input
	.addrsig_sym output
	.addrsig_sym indices
