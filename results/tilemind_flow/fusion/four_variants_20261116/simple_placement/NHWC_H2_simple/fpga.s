	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_c2p0_zicsr2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zve32f1p0_zve32x1p0_zve64f1p0_zve64x1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function forward_relu_bn_pool
.LCPI0_0:
	.word	0x3f666666                      # float 0.899999976
.LCPI0_1:
	.word	0x3dcccccd                      # float 0.100000001
.LCPI0_3:
	.word	0x3f800400                      # float 1.00012207
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0
.LCPI0_2:
	.quad	4532020583610935537             # 0x3ee4f8b588e368f1
	.section	.text.forward_relu_bn_pool,"ax",@progbits
	.globl	forward_relu_bn_pool
	.p2align	1
	.type	forward_relu_bn_pool,@function
forward_relu_bn_pool:                   # @forward_relu_bn_pool
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H2_simple" "source.c" md5 0xc2e6d53e48f0feefb55d3199b2251ec6
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -480
	.cfi_def_cfa_offset 480
	sd	ra, 472(sp)                     # 8-byte Folded Spill
	sd	s0, 464(sp)                     # 8-byte Folded Spill
	sd	s1, 456(sp)                     # 8-byte Folded Spill
	sd	s2, 448(sp)                     # 8-byte Folded Spill
	sd	s3, 440(sp)                     # 8-byte Folded Spill
	sd	s4, 432(sp)                     # 8-byte Folded Spill
	sd	s5, 424(sp)                     # 8-byte Folded Spill
	sd	s6, 416(sp)                     # 8-byte Folded Spill
	sd	s7, 408(sp)                     # 8-byte Folded Spill
	sd	s8, 400(sp)                     # 8-byte Folded Spill
	sd	s9, 392(sp)                     # 8-byte Folded Spill
	sd	s10, 384(sp)                    # 8-byte Folded Spill
	sd	s11, 376(sp)                    # 8-byte Folded Spill
	.cfi_offset ra, -8
	.cfi_offset s0, -16
	.cfi_offset s1, -24
	.cfi_offset s2, -32
	.cfi_offset s3, -40
	.cfi_offset s4, -48
	.cfi_offset s5, -56
	.cfi_offset s6, -64
	.cfi_offset s7, -72
	.cfi_offset s8, -80
	.cfi_offset s9, -88
	.cfi_offset s10, -96
	.cfi_offset s11, -104
	li	a5, 0
	li	s1, 0
.Ltmp0:
	.loc	0 70 9 prologue_end             # source.c:70:9
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a0, 4
	sd	a0, 120(sp)                     # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(O)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(R)
	li	a2, 9
	lui	s0, 20
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(I)
	li	a4, 256
	fmv.w.x	fa4, zero
	addi	s6, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s5, a1, %pcrel_lo(.Lpcrel_hi1)
	slli	a2, a2, 9
	sd	a2, 160(sp)                     # 8-byte Folded Spill
	addi	a2, a3, %pcrel_lo(.Lpcrel_hi2)
	sd	a2, 112(sp)                     # 8-byte Folded Spill
	addiw	a2, s0, 1024
	sd	a2, 104(sp)                     # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	s1, 88(sp)                      # 8-byte Folded Spill
	sd	s5, 72(sp)                      # 8-byte Folded Spill
	sd	s6, 80(sp)                      # 8-byte Folded Spill
	sd	a5, 96(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s1, 0
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	sd	a5, 128(sp)                     # 8-byte Folded Spill
	mul	a0, a5, a0
	ld	a1, 112(sp)                     # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	sd	s5, 144(sp)                     # 8-byte Folded Spill
	sd	s6, 136(sp)                     # 8-byte Folded Spill
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s0, 0
	addi	a1, s1, 2
	ld	a3, 160(sp)                     # 8-byte Folded Reload
	mul	a2, s1, a3
	.loc	0 77 43 is_stmt 1               # source.c:77:43
	addi	a0, s1, 1
	mul	s1, a1, a3
	ld	a5, 168(sp)                     # 8-byte Folded Reload
	add	a2, a2, a5
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	mul	a1, a0, a3
	add	s1, s1, a5
	sd	s1, 208(sp)                     # 8-byte Folded Spill
	add	a1, a1, a5
	sd	a1, 200(sp)                     # 8-byte Folded Spill
	sd	s5, 192(sp)                     # 8-byte Folded Spill
	sd	s6, 184(sp)                     # 8-byte Folded Spill
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 43 is_stmt 0                # source.c:0:43
	li	s2, 0
	slli	a5, s0, 8
	.loc	0 80 47 is_stmt 1               # source.c:80:47
	addi	a0, s0, 1
	.loc	0 157 69                        # source.c:157:69
	addi	ra, a5, 512
	ld	a7, 216(sp)                     # 8-byte Folded Reload
	add	a3, a7, a5
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	slli	t4, a0, 8
	ld	a2, 200(sp)                     # 8-byte Folded Reload
	add	s9, a2, a5
	ld	a0, 208(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	add	a1, a0, ra
	addi	s1, a3, 64
	sd	s1, 360(sp)                     # 8-byte Folded Spill
	addi	s1, a3, 128
	sd	s1, 352(sp)                     # 8-byte Folded Spill
	sd	a3, 368(sp)                     # 8-byte Folded Spill
	addi	a3, a3, 192
	sd	a3, 344(sp)                     # 8-byte Folded Spill
	add	s0, a7, t4
	add	a7, a7, ra
	addi	a3, s9, 64
	sd	a3, 336(sp)                     # 8-byte Folded Spill
	addi	a3, s9, 128
	sd	a3, 328(sp)                     # 8-byte Folded Spill
	addi	a3, s9, 192
	sd	a3, 320(sp)                     # 8-byte Folded Spill
	add	t0, a2, t4
	add	ra, ra, a2
	addi	a2, a5, 64
	sd	a2, 312(sp)                     # 8-byte Folded Spill
	addi	a2, a5, 128
	sd	a2, 304(sp)                     # 8-byte Folded Spill
	addi	a2, a5, 192
	sd	a2, 296(sp)                     # 8-byte Folded Spill
	add	t4, t4, a0
	addi	a0, s0, 64
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	addi	a0, s0, 128
	sd	a0, 280(sp)                     # 8-byte Folded Spill
	addi	a0, s0, 192
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	addi	a0, a7, 64
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	addi	a0, a7, 128
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	addi	a0, a7, 192
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	addi	a0, t0, 64
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	addi	a0, t0, 128
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	addi	a3, t0, 192
	addi	s10, ra, 64
	addi	s11, ra, 128
	addi	a6, ra, 192
	addi	t1, t4, 64
	addi	t2, t4, 128
	addi	t3, t4, 192
	addi	s3, a1, 64
	addi	t5, a1, 128
	addi	t6, a1, 192
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
.Lpcrel_hi3:
	.loc	0 90 65                         # source.c:90:65
	auipc	s1, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi4:
	.loc	0 94 27                         # source.c:94:27
	auipc	a0, %pcrel_hi(W)
	.loc	0 90 65                         # source.c:90:65
	addi	s8, s1, %pcrel_lo(.Lpcrel_hi3)
	add	s1, s8, s2
	flw	fa5, 0(s1)
	lui	s1, 1
	.loc	0 94 27                         # source.c:94:27
	addi	s7, a0, %pcrel_lo(.Lpcrel_hi4)
	add	s7, s7, s2
	add	a0, s7, s1
	.loc	0 90 25                         # source.c:90:25
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	ld	s4, 368(sp)                     # 8-byte Folded Reload
	.loc	0 93 27                         # source.c:93:27
	#APP
	vle32.v	v1, (s4)
	#NO_APP
	.loc	0 94 27                         # source.c:94:27
	#APP
	vlse32.v	v2, (s7), a4
	#NO_APP
	.loc	0 95 27                         # source.c:95:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 96 27                         # source.c:96:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	.loc	0 93 27                         # source.c:93:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 94 27                         # source.c:94:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 2
	add	a0, a0, s7
	.loc	0 95 27                         # source.c:95:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 96 27                         # source.c:96:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 352(sp)                     # 8-byte Folded Reload
	.loc	0 93 27                         # source.c:93:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 94 27                         # source.c:94:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 3
	add	a0, a0, s7
	.loc	0 95 27                         # source.c:95:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 96 27                         # source.c:96:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 344(sp)                     # 8-byte Folded Reload
	.loc	0 93 27                         # source.c:93:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 94 27                         # source.c:94:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 102 27                        # source.c:102:27
	lui	a0, 4
	add	a0, a0, s7
	.loc	0 95 27                         # source.c:95:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 96 27                         # source.c:96:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 101 27                        # source.c:101:27
	#APP
	vle32.v	v1, (s0)
	#NO_APP
	.loc	0 102 27                        # source.c:102:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 5
	add	a0, a0, s7
	.loc	0 103 27                        # source.c:103:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 104 27                        # source.c:104:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	.loc	0 101 27                        # source.c:101:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 102 27                        # source.c:102:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 6
	add	a0, a0, s7
	.loc	0 103 27                        # source.c:103:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 104 27                        # source.c:104:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 280(sp)                     # 8-byte Folded Reload
	.loc	0 101 27                        # source.c:101:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 102 27                        # source.c:102:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 7
	add	a0, a0, s7
	.loc	0 103 27                        # source.c:103:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 104 27                        # source.c:104:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	.loc	0 101 27                        # source.c:101:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 102 27                        # source.c:102:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 110 27                        # source.c:110:27
	lui	a0, 8
	add	a0, a0, s7
	.loc	0 103 27                        # source.c:103:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 104 27                        # source.c:104:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 109 27                        # source.c:109:27
	#APP
	vle32.v	v1, (a7)
	#NO_APP
	.loc	0 110 27                        # source.c:110:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 9
	add	a0, a0, s7
	.loc	0 111 27                        # source.c:111:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 112 27                        # source.c:112:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 264(sp)                     # 8-byte Folded Reload
	.loc	0 109 27                        # source.c:109:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 110 27                        # source.c:110:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 10
	add	a0, a0, s7
	.loc	0 111 27                        # source.c:111:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 112 27                        # source.c:112:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 256(sp)                     # 8-byte Folded Reload
	.loc	0 109 27                        # source.c:109:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 110 27                        # source.c:110:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 11
	add	a0, a0, s7
	.loc	0 111 27                        # source.c:111:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 112 27                        # source.c:112:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 248(sp)                     # 8-byte Folded Reload
	.loc	0 109 27                        # source.c:109:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 110 27                        # source.c:110:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 118 27                        # source.c:118:27
	lui	a0, 12
	add	a0, a0, s7
	.loc	0 111 27                        # source.c:111:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 112 27                        # source.c:112:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 117 27                        # source.c:117:27
	#APP
	vle32.v	v1, (s9)
	#NO_APP
	.loc	0 118 27                        # source.c:118:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 13
	add	a0, a0, s7
	.loc	0 119 27                        # source.c:119:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 120 27                        # source.c:120:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 336(sp)                     # 8-byte Folded Reload
	.loc	0 117 27                        # source.c:117:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 118 27                        # source.c:118:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 14
	add	a0, a0, s7
	.loc	0 119 27                        # source.c:119:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 120 27                        # source.c:120:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 328(sp)                     # 8-byte Folded Reload
	.loc	0 117 27                        # source.c:117:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 118 27                        # source.c:118:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 15
	add	a0, a0, s7
	.loc	0 119 27                        # source.c:119:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 120 27                        # source.c:120:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 320(sp)                     # 8-byte Folded Reload
	.loc	0 117 27                        # source.c:117:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 118 27                        # source.c:118:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 126 27                        # source.c:126:27
	lui	a0, 16
	add	a0, a0, s7
	.loc	0 119 27                        # source.c:119:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 120 27                        # source.c:120:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 125 27                        # source.c:125:27
	#APP
	vle32.v	v1, (t0)
	#NO_APP
	.loc	0 126 27                        # source.c:126:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 17
	add	a0, a0, s7
	.loc	0 127 27                        # source.c:127:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 128 27                        # source.c:128:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 240(sp)                     # 8-byte Folded Reload
	.loc	0 125 27                        # source.c:125:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 126 27                        # source.c:126:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 18
	add	a0, a0, s7
	.loc	0 127 27                        # source.c:127:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 128 27                        # source.c:128:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 232(sp)                     # 8-byte Folded Reload
	.loc	0 125 27                        # source.c:125:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 126 27                        # source.c:126:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 19
	add	a0, a0, s7
	.loc	0 127 27                        # source.c:127:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 128 27                        # source.c:128:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 125 27                        # source.c:125:27
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 126 27                        # source.c:126:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 134 27                        # source.c:134:27
	lui	a0, 20
	add	a0, a0, s7
	.loc	0 127 27                        # source.c:127:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 128 27                        # source.c:128:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 133 27                        # source.c:133:27
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	.loc	0 134 27                        # source.c:134:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 21
	add	a0, a0, s7
	.loc	0 135 27                        # source.c:135:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 136 27                        # source.c:136:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 133 27                        # source.c:133:27
	#APP
	vle32.v	v1, (s10)
	#NO_APP
	.loc	0 134 27                        # source.c:134:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 22
	add	a0, a0, s7
	.loc	0 135 27                        # source.c:135:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 136 27                        # source.c:136:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 133 27                        # source.c:133:27
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	.loc	0 134 27                        # source.c:134:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 23
	add	a0, a0, s7
	.loc	0 135 27                        # source.c:135:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 136 27                        # source.c:136:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 133 27                        # source.c:133:27
	#APP
	vle32.v	v1, (a6)
	#NO_APP
	.loc	0 134 27                        # source.c:134:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 142 27                        # source.c:142:27
	lui	a0, 24
	add	a0, a0, s7
	.loc	0 135 27                        # source.c:135:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 136 27                        # source.c:136:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 141 27                        # source.c:141:27
	#APP
	vle32.v	v1, (a5)
	#NO_APP
	.loc	0 142 27                        # source.c:142:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 25
	add	a0, a0, s7
	.loc	0 143 27                        # source.c:143:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 144 27                        # source.c:144:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	.loc	0 141 27                        # source.c:141:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 142 27                        # source.c:142:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 26
	add	a0, a0, s7
	.loc	0 143 27                        # source.c:143:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 144 27                        # source.c:144:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 304(sp)                     # 8-byte Folded Reload
	.loc	0 141 27                        # source.c:141:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 142 27                        # source.c:142:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 27
	add	a0, a0, s7
	.loc	0 143 27                        # source.c:143:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 144 27                        # source.c:144:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	ld	a2, 296(sp)                     # 8-byte Folded Reload
	.loc	0 141 27                        # source.c:141:27
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 142 27                        # source.c:142:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 150 27                        # source.c:150:27
	lui	a0, 28
	add	a0, a0, s7
	.loc	0 143 27                        # source.c:143:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 144 27                        # source.c:144:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 149 27                        # source.c:149:27
	#APP
	vle32.v	v1, (t4)
	#NO_APP
	.loc	0 150 27                        # source.c:150:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 29
	add	a0, a0, s7
	.loc	0 151 27                        # source.c:151:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 152 27                        # source.c:152:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 149 27                        # source.c:149:27
	#APP
	vle32.v	v1, (t1)
	#NO_APP
	.loc	0 150 27                        # source.c:150:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 30
	add	a0, a0, s7
	.loc	0 151 27                        # source.c:151:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 152 27                        # source.c:152:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 149 27                        # source.c:149:27
	#APP
	vle32.v	v1, (t2)
	#NO_APP
	.loc	0 150 27                        # source.c:150:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 31
	add	a0, a0, s7
	.loc	0 151 27                        # source.c:151:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 152 27                        # source.c:152:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 149 27                        # source.c:149:27
	#APP
	vle32.v	v1, (t3)
	#NO_APP
	.loc	0 150 27                        # source.c:150:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 158 27                        # source.c:158:27
	lui	a0, 32
	add	a0, a0, s7
	.loc	0 151 27                        # source.c:151:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 152 27                        # source.c:152:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 157 27                        # source.c:157:27
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 158 27                        # source.c:158:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 33
	add	a0, a0, s7
	.loc	0 159 27                        # source.c:159:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 160 27                        # source.c:160:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 157 27                        # source.c:157:27
	#APP
	vle32.v	v1, (s3)
	#NO_APP
	.loc	0 158 27                        # source.c:158:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	lui	a0, 34
	add	a0, a0, s7
	.loc	0 159 27                        # source.c:159:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 160 27                        # source.c:160:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 157 27                        # source.c:157:27
	#APP
	vle32.v	v1, (t5)
	#NO_APP
	.loc	0 158 27                        # source.c:158:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 159 27                        # source.c:159:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 160 27                        # source.c:160:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 157 27                        # source.c:157:27
	#APP
	vle32.v	v1, (t6)
	#NO_APP
	.loc	0 158 27                        # source.c:158:27
	lui	a0, 35
	add	s7, s7, a0
	#APP
	vlse32.v	v2, (s7), a4
	#NO_APP
	.loc	0 159 27                        # source.c:159:27
	#APP
	vfmul.vv	v5, v1, v2
	#NO_APP
	.loc	0 160 27                        # source.c:160:27
	#APP
	vfredosum.vs	v0, v5, v0
	#NO_APP
	.loc	0 163 25                        # source.c:163:25
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a0, s6, s2
	fsw	fa5, 0(a0)
	.loc	0 164 25                        # source.c:164:25
	#APP
	vfmax.vf	v0, v0, fa4
	#NO_APP
	.loc	0 165 25                        # source.c:165:25
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a0, s5, s2
	.loc	0 83 41                         # source.c:83:41
	addi	s2, s2, 4
	.loc	0 165 25                        # source.c:165:25
	fsw	fa5, 0(a0)
	.loc	0 83 23                         # source.c:83:23
	bne	s2, a4, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 80 19                         # source.c:80:19
	addi	s6, s6, 256
	addi	s5, s5, 256
	li	a0, 16
	ld	s0, 224(sp)                     # 8-byte Folded Reload
	bne	s0, a0, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 0 19 is_stmt 0                # source.c:0:19
	ld	s6, 184(sp)                     # 8-byte Folded Reload
	.loc	0 77 15 is_stmt 1               # source.c:77:15
	add	s6, s6, s1
	ld	s5, 192(sp)                     # 8-byte Folded Reload
	add	s5, s5, s1
	li	a0, 16
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	bne	s1, a0, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 0 15 is_stmt 0                # source.c:0:15
	ld	a5, 128(sp)                     # 8-byte Folded Reload
	.loc	0 74 56 is_stmt 1               # source.c:74:56
	addi	a5, a5, 1
	lui	a0, 16
	ld	s6, 136(sp)                     # 8-byte Folded Reload
	.loc	0 74 11 is_stmt 0               # source.c:74:11
	add	s6, s6, a0
	ld	s5, 144(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	bne	a5, a0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 11                          # source.c:0:11
	ld	s1, 88(sp)                      # 8-byte Folded Reload
	.loc	0 71 25 is_stmt 1               # source.c:71:25
	addiw	s1, s1, 1
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	.loc	0 71 7 is_stmt 0                # source.c:71:7
	addi	a5, a5, 4
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	s6, 80(sp)                      # 8-byte Folded Reload
	lui	a2, 64
	add	s6, s6, a2
	ld	s5, 72(sp)                      # 8-byte Folded Reload
	add	s5, s5, a2
	li	a2, 8
	bne	s1, a2, .LBB0_1
# %bb.10:
.Lpcrel_hi5:
	.loc	0 0 7                           # source.c:0:7
	auipc	t2, %pcrel_hi(R)
	lui	s7, 1
.Lpcrel_hi6:
	auipc	a3, %pcrel_hi(Xnorm)
.Lpcrel_hi7:
	auipc	a0, %pcrel_hi(Y)
	lui	t1, 16
.Lpcrel_hi8:
	auipc	a1, %pcrel_hi(PoolIdx)
	lui	a2, 4
.Lpcrel_hi9:
	auipc	a4, %pcrel_hi(P)
	lui	a6, 25
	lui	a7, 17
	li	a5, 4
	sd	a5, 304(sp)                     # 8-byte Folded Spill
	li	s0, 256
	lui	s11, 2
	lui	t3, 3
	lui	t4, 5
	lui	t5, 6
	lui	t6, 7
	lui	s3, 8
	lui	s5, 9
	lui	s9, 10
	lui	ra, 11
	lui	s2, 233472
	lui	s4, 260096
	addi	a5, t2, %pcrel_lo(.Lpcrel_hi5)
	addi	a3, a3, %pcrel_lo(.Lpcrel_hi6)
	addi	s1, a0, %pcrel_lo(.Lpcrel_hi7)
	addi	t2, a1, %pcrel_lo(.Lpcrel_hi8)
	addi	s6, a4, %pcrel_lo(.Lpcrel_hi9)
	addiw	a1, a6, -2048
	addiw	a6, a7, 256
	fmv.w.x	fa3, s2
	fmv.w.x	fa2, s4
	add	a0, a5, a1
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	add	a0, a3, a1
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	add	a1, a1, s1
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	add	a6, a6, s1
	sd	a6, 120(sp)                     # 8-byte Folded Spill
	li	s2, 512
	add	s10, a5, s7
	add	a0, a3, s7
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	add	a0, s1, s7
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	add	a0, a5, t1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	sd	a3, 208(sp)                     # 8-byte Folded Spill
	add	a3, a3, t1
	sd	a3, 88(sp)                      # 8-byte Folded Spill
	sd	s1, 200(sp)                     # 8-byte Folded Spill
	add	s1, s1, t1
	sd	s1, 80(sp)                      # 8-byte Folded Spill
	sd	t2, 192(sp)                     # 8-byte Folded Spill
	add	t2, t2, a2
	sd	t2, 72(sp)                      # 8-byte Folded Spill
	sd	s6, 184(sp)                     # 8-byte Folded Spill
	add	s6, s6, a2
	sd	s6, 64(sp)                      # 8-byte Folded Spill
	addi	a0, a5, 4
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	addi	a0, a5, 8
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	sd	a5, 160(sp)                     # 8-byte Folded Spill
	addi	a5, a5, 12
	sd	a5, 40(sp)                      # 8-byte Folded Spill
	li	t2, 0
	li	a1, 0
	li	a3, 0
	sd	s8, 152(sp)                     # 8-byte Folded Spill
	fsw	fa4, 12(sp)                     # 4-byte Folded Spill
	sd	zero, 328(sp)                   # 8-byte Folded Spill
	fsw	fa3, 8(sp)                      # 4-byte Folded Spill
	fsw	fa2, 168(sp)                    # 4-byte Folded Spill
.LBB0_11:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
                                        #     Child Loop BB0_16 Depth 2
                                        #       Child Loop BB0_17 Depth 3
                                        #     Child Loop BB0_20 Depth 2
                                        #       Child Loop BB0_21 Depth 3
                                        #     Child Loop BB0_24 Depth 2
                                        #       Child Loop BB0_25 Depth 3
                                        #     Child Loop BB0_28 Depth 2
                                        #       Child Loop BB0_29 Depth 3
                                        #     Child Loop BB0_36 Depth 2
                                        #       Child Loop BB0_37 Depth 3
                                        #     Child Loop BB0_40 Depth 2
                                        #       Child Loop BB0_41 Depth 3
                                        #     Child Loop BB0_44 Depth 2
                                        #       Child Loop BB0_45 Depth 3
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
	.loc	0 214 11 is_stmt 1              # source.c:214:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 217 55                        # source.c:217:55
	slli	a0, a1, 4
	.loc	0 216 13                        # source.c:216:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a4, 152(sp)                     # 8-byte Folded Reload
	.loc	0 217 55                        # source.c:217:55
	add	a0, a0, a4
	addi	a4, a0, 256
	sd	a4, 368(sp)                     # 8-byte Folded Spill
	.loc	0 217 13 is_stmt 0              # source.c:217:13
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	.loc	0 227 13 is_stmt 1              # source.c:227:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 228 55                        # source.c:228:55
	addi	a0, a0, 512
	sd	a0, 360(sp)                     # 8-byte Folded Spill
	.loc	0 228 13 is_stmt 0              # source.c:228:13
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 236 11 is_stmt 1              # source.c:236:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	a1, 16(sp)                      # 8-byte Folded Spill
	.loc	0 211 16                        # source.c:211:16
	slli	a1, a1, 2
	sd	a1, 352(sp)                     # 8-byte Folded Spill
	sd	t2, 24(sp)                      # 8-byte Folded Spill
	sd	a3, 176(sp)                     # 8-byte Folded Spill
	mv	a4, a3
.LBB0_12:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	.loc	0 244 51                        # source.c:244:51
	slli	a5, a4, 2
	ld	a0, 152(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	flw	fa5, 512(a5)
	.loc	0 244 11 is_stmt 0              # source.c:244:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	s1, 32
	mv	a0, t2
	lui	a6, 12
	lui	a7, 13
	lui	t0, 14
	lui	s4, 15
.LBB0_13:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
.Lpcrel_hi10:
	.loc	0 251 17 is_stmt 1              # source.c:251:17
	auipc	a3, %pcrel_hi(R)
	addi	s6, a3, %pcrel_lo(.Lpcrel_hi10)
	add	a3, s6, a0
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	add	a1, a3, s7
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s11
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t3
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, a2
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t4
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t5
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t6
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s3
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s5
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, s9
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, ra
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, a6
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, a7
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	add	a1, a3, t0
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 251 17                        # source.c:251:17
	add	a3, a3, s4
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 252 17                        # source.c:252:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 245 27                        # source.c:245:27
	addi	s1, s1, -1
	add	a0, a0, t1
	.loc	0 245 11 is_stmt 0              # source.c:245:11
	bnez	s1, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	.loc	0 259 11 is_stmt 1              # source.c:259:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 237 40                        # source.c:237:40
	addi	a4, a4, 1
	.loc	0 259 11                        # source.c:259:11
	fsw	fa5, 512(a5)
	.loc	0 237 9                         # source.c:237:9
	addi	t2, t2, 4
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	bne	a4, a0, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 267 11                        # source.c:267:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a6, 352(sp)                     # 8-byte Folded Reload
	.loc	0 272 55                        # source.c:272:55
	slli	a6, a6, 2
	ld	s9, 152(sp)                     # 8-byte Folded Reload
	addi	a0, s9, 768
.Lpcrel_hi11:
	auipc	a1, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi12:
	auipc	a2, %pcrel_hi(.LCPI0_1)
	ld	a5, 176(sp)                     # 8-byte Folded Reload
	.loc	0 305 51                        # source.c:305:51
	slli	s3, a5, 2
	ld	a3, 360(sp)                     # 8-byte Folded Reload
	.loc	0 269 13                        # source.c:269:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 272 55                        # source.c:272:55
	add	a3, a0, a6
	flw	fa1, %pcrel_lo(.Lpcrel_hi11)(a1)
	.loc	0 283 55                        # source.c:283:55
	add	a1, s9, a6
	flw	fa5, %pcrel_lo(.Lpcrel_hi12)(a2)
	.loc	0 270 13                        # source.c:270:13
	#APP
	vfmv.v.f	v2, fa3
	#NO_APP
	.loc	0 283 55                        # source.c:283:55
	addi	a1, a1, 1024
	.loc	0 271 13                        # source.c:271:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 272 13                        # source.c:272:13
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	fsw	fa1, 336(sp)                    # 4-byte Folded Spill
	.loc	0 282 13                        # source.c:282:13
	#APP
	vfmv.v.f	v1, fa1
	#NO_APP
	.loc	0 283 13                        # source.c:283:13
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 284 13                        # source.c:284:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	fsw	fa5, 344(sp)                    # 4-byte Folded Spill
	.loc	0 285 13                        # source.c:285:13
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	sd	a3, 312(sp)                     # 8-byte Folded Spill
	.loc	0 286 13                        # source.c:286:13
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 287 13                        # source.c:287:13
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 288 13                        # source.c:288:13
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 289 13                        # source.c:289:13
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 297 11                        # source.c:297:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 305 51                        # source.c:305:51
	add	s5, s9, s3
	flw	fa5, 256(s5)
	.loc	0 305 11 is_stmt 0              # source.c:305:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	add	a0, a0, s3
	li	s1, 31
	ld	a1, 160(sp)                     # 8-byte Folded Reload
	li	a4, 63
.LBB0_16:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
	.loc	0 0 11                          # source.c:0:11
	li	a2, 16
	mv	a3, a1
.LBB0_17:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 312 17 is_stmt 1              # source.c:312:17
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 313 61                        # source.c:313:61
	flw	fa5, 0(a0)
	.loc	0 313 17 is_stmt 0              # source.c:313:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 314 17 is_stmt 1              # source.c:314:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 315 17                        # source.c:315:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 308 30                        # source.c:308:30
	addi	a2, a2, -1
	add	a3, a3, s7
	.loc	0 308 13 is_stmt 0              # source.c:308:13
	bnez	a2, .LBB0_17
# %bb.18:                               #   in Loop: Header=BB0_16 Depth=2
	.loc	0 306 37 is_stmt 1              # source.c:306:37
	addi	s1, s1, 1
	.loc	0 306 11 is_stmt 0              # source.c:306:11
	add	a1, a1, t1
	bne	s1, a4, .LBB0_16
# %bb.19:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 322 11 is_stmt 1              # source.c:322:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 305 51                        # source.c:305:51
	flw	fa4, 260(s5)
	.loc	0 322 11                        # source.c:322:11
	fsw	fa5, 256(s5)
	.loc	0 305 11                        # source.c:305:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 298 40                        # source.c:298:40
	addi	s4, a5, 1
	li	s1, 31
	ld	a1, 56(sp)                      # 8-byte Folded Reload
.LBB0_20:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_21 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a2, 16
	mv	a3, a1
.LBB0_21:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_20 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 312 17 is_stmt 1              # source.c:312:17
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 313 61                        # source.c:313:61
	flw	fa5, 772(s5)
	.loc	0 313 17 is_stmt 0              # source.c:313:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 314 17 is_stmt 1              # source.c:314:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 315 17                        # source.c:315:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 308 30                        # source.c:308:30
	addi	a2, a2, -1
	add	a3, a3, s7
	.loc	0 308 13 is_stmt 0              # source.c:308:13
	bnez	a2, .LBB0_21
# %bb.22:                               #   in Loop: Header=BB0_20 Depth=2
	.loc	0 306 37 is_stmt 1              # source.c:306:37
	addi	s1, s1, 1
	.loc	0 306 11 is_stmt 0              # source.c:306:11
	add	a1, a1, t1
	bne	s1, a4, .LBB0_20
# %bb.23:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 322 11 is_stmt 1              # source.c:322:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 305 51                        # source.c:305:51
	flw	fa4, 264(s5)
	.loc	0 322 11                        # source.c:322:11
	fsw	fa5, 260(s5)
	.loc	0 305 11                        # source.c:305:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 298 40                        # source.c:298:40
	addi	a1, a5, 2
	sd	a1, 296(sp)                     # 8-byte Folded Spill
	li	s1, 31
	ld	a1, 48(sp)                      # 8-byte Folded Reload
.LBB0_24:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_25 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a2, 16
	mv	a3, a1
.LBB0_25:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_24 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 312 17 is_stmt 1              # source.c:312:17
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 313 61                        # source.c:313:61
	flw	fa5, 776(s5)
	.loc	0 313 17 is_stmt 0              # source.c:313:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 314 17 is_stmt 1              # source.c:314:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 315 17                        # source.c:315:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 308 30                        # source.c:308:30
	addi	a2, a2, -1
	add	a3, a3, s7
	.loc	0 308 13 is_stmt 0              # source.c:308:13
	bnez	a2, .LBB0_25
# %bb.26:                               #   in Loop: Header=BB0_24 Depth=2
	.loc	0 306 37 is_stmt 1              # source.c:306:37
	addi	s1, s1, 1
	.loc	0 306 11 is_stmt 0              # source.c:306:11
	add	a1, a1, t1
	bne	s1, a4, .LBB0_24
# %bb.27:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 322 11 is_stmt 1              # source.c:322:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 305 51                        # source.c:305:51
	flw	fa4, 268(s5)
	.loc	0 322 11                        # source.c:322:11
	fsw	fa5, 264(s5)
	.loc	0 305 11                        # source.c:305:11
	#APP
	vfmv.s.f	v0, fa4
	#NO_APP
	.loc	0 298 40                        # source.c:298:40
	addi	a1, a5, 3
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	li	s1, 31
	ld	a1, 40(sp)                      # 8-byte Folded Reload
.LBB0_28:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_29 Depth 3
	.loc	0 0 40 is_stmt 0                # source.c:0:40
	li	a2, 16
	mv	a3, a1
.LBB0_29:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_28 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 312 17 is_stmt 1              # source.c:312:17
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 313 61                        # source.c:313:61
	flw	fa5, 780(s5)
	.loc	0 313 17 is_stmt 0              # source.c:313:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 314 17 is_stmt 1              # source.c:314:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 315 17                        # source.c:315:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 308 30                        # source.c:308:30
	addi	a2, a2, -1
	add	a3, a3, s7
	.loc	0 308 13 is_stmt 0              # source.c:308:13
	bnez	a2, .LBB0_29
# %bb.30:                               #   in Loop: Header=BB0_28 Depth=2
	.loc	0 306 37 is_stmt 1              # source.c:306:37
	addi	s1, s1, 1
	.loc	0 306 11 is_stmt 0              # source.c:306:11
	add	a1, a1, t1
	bne	s1, a4, .LBB0_28
# %bb.31:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 11                          # source.c:0:11
	sd	a0, 320(sp)                     # 8-byte Folded Spill
	.loc	0 322 11 is_stmt 1              # source.c:322:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 335 55                        # source.c:335:55
	addi	a0, s9, 1280
	.loc	0 322 11                        # source.c:322:11
	fsw	fa5, 268(s5)
	.loc	0 330 11                        # source.c:330:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	.loc	0 332 13                        # source.c:332:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	sd	a6, 352(sp)                     # 8-byte Folded Spill
	.loc	0 335 55                        # source.c:335:55
	add	a6, a6, a0
	.loc	0 333 13                        # source.c:333:13
	#APP
	vfmv.v.f	v2, fa3
	#NO_APP
	.loc	0 334 13                        # source.c:334:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	sd	a6, 288(sp)                     # 8-byte Folded Spill
	.loc	0 335 13                        # source.c:335:13
	#APP
	vse32.v	v3, (a6)
	#NO_APP
	.loc	0 342 41                        # source.c:342:41
	add	a0, a0, s3
	lw	a0, 0(a0)
	call	__extendsfdf2
.Ltmp1:
.Lpcrel_hi13:
	.loc	0 0 41 is_stmt 0                # source.c:0:41
	auipc	a1, %pcrel_hi(.LCPI0_2)
	ld	a1, %pcrel_lo(.Lpcrel_hi13)(a1)
	sd	a1, 368(sp)                     # 8-byte Folded Spill
	.loc	0 342 52                        # source.c:342:52
	call	__adddf3
.Ltmp2:
	.loc	0 342 41                        # source.c:342:41
	call	__truncdfsf2
.Ltmp3:
	fmv.w.x	fa4, a0
	.loc	0 342 35                        # source.c:342:35
	fsqrt.s	fa5, fa4
	.loc	0 342 33                        # source.c:342:33
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_52
.LBB0_32:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	sd	s10, 32(sp)                     # 8-byte Folded Spill
	flw	fa4, 168(sp)                    # 4-byte Folded Reload
	.loc	0 342 33                        # source.c:342:33
	fdiv.s	fa5, fa4, fa5
.Lpcrel_hi14:
	.loc	0 342 9                         # source.c:342:9
	auipc	a1, %pcrel_hi(bn_invstd)
	.loc	0 342 41                        # source.c:342:41
	slli	s1, s4, 2
	add	a0, s9, s1
	lw	a0, 1280(a0)
	.loc	0 342 9                         # source.c:342:9
	addi	s4, a1, %pcrel_lo(.Lpcrel_hi14)
	add	a1, s4, s3
	sd	a1, 280(sp)                     # 8-byte Folded Spill
	.loc	0 342 26                        # source.c:342:26
	fsw	fa5, 0(a1)
	.loc	0 342 41                        # source.c:342:41
	call	__extendsfdf2
.Ltmp4:
	.loc	0 0 41                          # source.c:0:41
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	.loc	0 342 52                        # source.c:342:52
	call	__adddf3
.Ltmp5:
	.loc	0 342 41                        # source.c:342:41
	call	__truncdfsf2
.Ltmp6:
	fmv.w.x	fa4, a0
	.loc	0 342 35                        # source.c:342:35
	fsqrt.s	fa5, fa4
	.loc	0 342 33                        # source.c:342:33
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_53
.LBB0_33:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	sd	s3, 360(sp)                     # 8-byte Folded Spill
	ld	s10, 296(sp)                    # 8-byte Folded Reload
	.loc	0 342 41                        # source.c:342:41
	slli	s10, s10, 2
	add	a0, s9, s10
	lw	a0, 1280(a0)
	flw	fa4, 168(sp)                    # 4-byte Folded Reload
	.loc	0 342 33                        # source.c:342:33
	fdiv.s	fa5, fa4, fa5
	.loc	0 342 9                         # source.c:342:9
	add	a1, s4, s1
	sd	a1, 272(sp)                     # 8-byte Folded Spill
	.loc	0 342 26                        # source.c:342:26
	fsw	fa5, 0(a1)
	.loc	0 342 41                        # source.c:342:41
	call	__extendsfdf2
.Ltmp7:
	.loc	0 0 41                          # source.c:0:41
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	.loc	0 342 52                        # source.c:342:52
	call	__adddf3
.Ltmp8:
	.loc	0 342 41                        # source.c:342:41
	call	__truncdfsf2
.Ltmp9:
	fmv.w.x	fa4, a0
	.loc	0 342 35                        # source.c:342:35
	fsqrt.s	fa5, fa4
	.loc	0 342 33                        # source.c:342:33
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_54
.LBB0_34:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	sd	s1, 296(sp)                     # 8-byte Folded Spill
	ld	s3, 264(sp)                     # 8-byte Folded Reload
	.loc	0 342 41                        # source.c:342:41
	slli	s3, s3, 2
	add	a0, s9, s3
	lw	a0, 1280(a0)
	flw	fa4, 168(sp)                    # 4-byte Folded Reload
	.loc	0 342 33                        # source.c:342:33
	fdiv.s	fa5, fa4, fa5
	.loc	0 342 9                         # source.c:342:9
	add	a1, s4, s10
	sd	a1, 264(sp)                     # 8-byte Folded Spill
	.loc	0 342 26                        # source.c:342:26
	fsw	fa5, 0(a1)
	.loc	0 342 41                        # source.c:342:41
	call	__extendsfdf2
.Ltmp10:
	.loc	0 0 41                          # source.c:0:41
	ld	a1, 368(sp)                     # 8-byte Folded Reload
	.loc	0 342 52                        # source.c:342:52
	call	__adddf3
.Ltmp11:
	.loc	0 342 41                        # source.c:342:41
	call	__truncdfsf2
.Ltmp12:
	fmv.w.x	fa4, a0
	.loc	0 342 35                        # source.c:342:35
	fsqrt.s	fa5, fa4
	.loc	0 342 33                        # source.c:342:33
	feq.s	a0, fa5, fa5
	beqz	a0, .LBB0_55
.LBB0_35:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 33                          # source.c:0:33
	flw	fa2, 168(sp)                    # 4-byte Folded Reload
	.loc	0 342 33                        # source.c:342:33
	fdiv.s	fa5, fa2, fa5
	.loc	0 342 9                         # source.c:342:9
	add	a6, s4, s3
	ld	a4, 352(sp)                     # 8-byte Folded Reload
	.loc	0 351 55 is_stmt 1              # source.c:351:55
	add	a1, s6, a4
.Lpcrel_hi16:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	.loc	0 342 26                        # source.c:342:26
	fsw	fa5, 0(a6)
	flw	fa5, %pcrel_lo(.Lpcrel_hi16)(a2)
	.loc	0 354 55                        # source.c:354:55
	add	a2, s4, a4
	.loc	0 349 11                        # source.c:349:11
	#APP
	vsetivli	zero, 4, e32, m1, ta, ma
	#NO_APP
	.loc	0 351 13                        # source.c:351:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	ld	a5, 208(sp)                     # 8-byte Folded Reload
	.loc	0 356 55                        # source.c:356:55
	add	a3, a5, a4
	ld	a0, 312(sp)                     # 8-byte Folded Reload
	.loc	0 352 13                        # source.c:352:13
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 366 55                        # source.c:366:55
	addi	a7, s9, 1536
	.loc	0 353 13                        # source.c:353:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 354 13                        # source.c:354:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 366 55                        # source.c:366:55
	add	a2, a7, a4
	.loc	0 355 13                        # source.c:355:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 356 13                        # source.c:356:13
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 366 13                        # source.c:366:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
.Lpcrel_hi15:
	.loc	0 369 55                        # source.c:369:55
	auipc	a2, %pcrel_hi(.L_MergedGlobals.1)
	.loc	0 367 13                        # source.c:367:13
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	ld	a1, 200(sp)                     # 8-byte Folded Reload
	.loc	0 371 55                        # source.c:371:55
	add	a3, a1, a4
	.loc	0 369 55                        # source.c:369:55
	addi	s1, a2, %pcrel_lo(.Lpcrel_hi15)
	add	a4, a4, s1
	.loc	0 368 13                        # source.c:368:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 369 13                        # source.c:369:13
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 370 13                        # source.c:370:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 371 13                        # source.c:371:13
	#APP
	vse32.v	v2, (a3)
	#NO_APP
	.loc	0 406 64                        # source.c:406:64
	addi	a0, s6, 256
	.loc	0 382 55                        # source.c:382:55
	addi	a3, a4, 256
	flw	fa4, 336(sp)                    # 4-byte Folded Reload
	.loc	0 381 13                        # source.c:381:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	.loc	0 382 13                        # source.c:382:13
	#APP
	vle32.v	v2, (a3)
	#NO_APP
	.loc	0 383 13                        # source.c:383:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	flw	fa4, 344(sp)                    # 4-byte Folded Reload
	.loc	0 384 13                        # source.c:384:13
	#APP
	vfmv.v.f	v1, fa4
	#NO_APP
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	.loc	0 385 13                        # source.c:385:13
	#APP
	vle32.v	v2, (a2)
	#NO_APP
	ld	a2, 360(sp)                     # 8-byte Folded Reload
	.loc	0 406 64                        # source.c:406:64
	add	a4, a0, a2
	.loc	0 386 13                        # source.c:386:13
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 387 13                        # source.c:387:13
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 388 13                        # source.c:388:13
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 389 13                        # source.c:389:13
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 390 13                        # source.c:390:13
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 398 11                        # source.c:398:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	.loc	0 406 17                        # source.c:406:17
	#APP
	vlse32.v	v1, (a4), s0
	#NO_APP
	ld	a3, 320(sp)                     # 8-byte Folded Reload
	.loc	0 407 65                        # source.c:407:65
	flw	fa5, 0(a3)
	.loc	0 407 17 is_stmt 0              # source.c:407:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 408 17 is_stmt 1              # source.c:408:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a3, 280(sp)                     # 8-byte Folded Reload
	.loc	0 409 65                        # source.c:409:65
	flw	fa5, 0(a3)
	.loc	0 411 64                        # source.c:411:64
	addi	a3, a5, 256
	add	a4, a3, a2
	.loc	0 412 65                        # source.c:412:65
	add	a5, a7, a2
	.loc	0 409 17                        # source.c:409:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 410 17                        # source.c:410:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 411 17                        # source.c:411:17
	#APP
	vsse32.v	v2, (a4), s0
	#NO_APP
	.loc	0 412 65                        # source.c:412:65
	flw	fa5, 0(a5)
	.loc	0 414 65                        # source.c:414:65
	add	a4, s1, a2
	.loc	0 412 17                        # source.c:412:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 413 17                        # source.c:413:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 414 65                        # source.c:414:65
	flw	fa5, 0(a4)
	.loc	0 416 64                        # source.c:416:64
	addi	a4, a1, 256
	add	a5, a4, a2
	ld	a1, 296(sp)                     # 8-byte Folded Reload
	.loc	0 406 64                        # source.c:406:64
	add	a2, a0, a1
	.loc	0 414 17                        # source.c:414:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 415 17                        # source.c:415:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 416 17                        # source.c:416:17
	#APP
	vsse32.v	v2, (a5), s0
	#NO_APP
	.loc	0 406 17                        # source.c:406:17
	#APP
	vlse32.v	v1, (a2), s0
	#NO_APP
	.loc	0 407 65                        # source.c:407:65
	flw	fa5, 772(s5)
	.loc	0 407 17 is_stmt 0              # source.c:407:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 408 17 is_stmt 1              # source.c:408:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a2, 272(sp)                     # 8-byte Folded Reload
	.loc	0 409 65                        # source.c:409:65
	flw	fa5, 0(a2)
	.loc	0 411 64                        # source.c:411:64
	add	a2, a3, a1
	.loc	0 412 65                        # source.c:412:65
	add	a5, a7, a1
	.loc	0 409 17                        # source.c:409:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 410 17                        # source.c:410:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 411 17                        # source.c:411:17
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 412 65                        # source.c:412:65
	flw	fa5, 0(a5)
	.loc	0 414 65                        # source.c:414:65
	add	a2, s1, a1
	.loc	0 412 17                        # source.c:412:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 413 17                        # source.c:413:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 414 65                        # source.c:414:65
	flw	fa5, 0(a2)
	.loc	0 416 64                        # source.c:416:64
	add	a2, a4, a1
	.loc	0 406 64                        # source.c:406:64
	add	a5, a0, s10
	.loc	0 414 17                        # source.c:414:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 415 17                        # source.c:415:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 416 17                        # source.c:416:17
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 406 17                        # source.c:406:17
	#APP
	vlse32.v	v1, (a5), s0
	#NO_APP
	.loc	0 407 65                        # source.c:407:65
	flw	fa5, 776(s5)
	.loc	0 407 17 is_stmt 0              # source.c:407:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 408 17 is_stmt 1              # source.c:408:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	ld	a1, 264(sp)                     # 8-byte Folded Reload
	.loc	0 409 65                        # source.c:409:65
	flw	fa5, 0(a1)
	.loc	0 411 64                        # source.c:411:64
	add	a2, a3, s10
	.loc	0 412 65                        # source.c:412:65
	add	a5, a7, s10
	.loc	0 409 17                        # source.c:409:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 410 17                        # source.c:410:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 411 17                        # source.c:411:17
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 412 65                        # source.c:412:65
	flw	fa5, 0(a5)
	.loc	0 414 65                        # source.c:414:65
	add	a2, s1, s10
	.loc	0 412 17                        # source.c:412:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 413 17                        # source.c:413:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 414 65                        # source.c:414:65
	flw	fa5, 0(a2)
	.loc	0 416 64                        # source.c:416:64
	add	a2, a4, s10
	.loc	0 406 64                        # source.c:406:64
	add	a0, a0, s3
	.loc	0 414 17                        # source.c:414:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 415 17                        # source.c:415:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 416 17                        # source.c:416:17
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 406 17                        # source.c:406:17
	#APP
	vlse32.v	v1, (a0), s0
	#NO_APP
	.loc	0 407 65                        # source.c:407:65
	flw	fa5, 780(s5)
	.loc	0 407 17 is_stmt 0              # source.c:407:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 408 17 is_stmt 1              # source.c:408:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 409 65                        # source.c:409:65
	flw	fa5, 0(a6)
	.loc	0 411 64                        # source.c:411:64
	add	a3, a3, s3
	.loc	0 412 65                        # source.c:412:65
	add	a1, a7, s3
	.loc	0 409 17                        # source.c:409:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 410 17                        # source.c:410:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 411 17                        # source.c:411:17
	#APP
	vsse32.v	v2, (a3), s0
	#NO_APP
	.loc	0 412 65                        # source.c:412:65
	flw	fa5, 0(a1)
	sd	s1, 296(sp)                     # 8-byte Folded Spill
	.loc	0 414 65                        # source.c:414:65
	add	a0, s1, s3
	.loc	0 412 17                        # source.c:412:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 413 17                        # source.c:413:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 414 65                        # source.c:414:65
	flw	fa5, 0(a0)
	.loc	0 414 17 is_stmt 0              # source.c:414:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 415 17 is_stmt 1              # source.c:415:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 416 64                        # source.c:416:64
	add	a4, a4, s3
	.loc	0 416 17 is_stmt 0              # source.c:416:17
	#APP
	vsse32.v	v2, (a4), s0
	#NO_APP
	.loc	0 427 11 is_stmt 1              # source.c:427:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a6, 104(sp)                     # 8-byte Folded Reload
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 32(sp)                      # 8-byte Folded Reload
	ld	t4, 176(sp)                     # 8-byte Folded Reload
	mv	t1, t4
	flw	fa4, 12(sp)                     # 4-byte Folded Reload
	flw	fa3, 8(sp)                      # 4-byte Folded Reload
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	ld	t3, 304(sp)                     # 8-byte Folded Reload
.LBB0_36:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	s1, t1, 2
	add	a4, s9, s1
	add	a5, s4, s1
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	add	s1, s1, a0
	li	a0, 7
	mv	a1, a6
	mv	a2, a7
	mv	a3, t0
.LBB0_37:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 438 21 is_stmt 1              # source.c:438:21
	#APP
	vlse32.v	v1, (a3), s0
	#NO_APP
	.loc	0 439 69                        # source.c:439:69
	flw	fa5, 768(a4)
	.loc	0 439 21 is_stmt 0              # source.c:439:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 440 21 is_stmt 1              # source.c:440:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 441 69                        # source.c:441:69
	flw	fa5, 0(a5)
	.loc	0 441 21 is_stmt 0              # source.c:441:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 442 21 is_stmt 1              # source.c:442:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 443 21                        # source.c:443:21
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 444 69                        # source.c:444:69
	flw	fa5, 1536(a4)
	.loc	0 444 21 is_stmt 0              # source.c:444:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 445 21 is_stmt 1              # source.c:445:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 446 69                        # source.c:446:69
	flw	fa5, 0(s1)
	.loc	0 446 21 is_stmt 0              # source.c:446:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 447 21 is_stmt 1              # source.c:447:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 448 21                        # source.c:448:21
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	.loc	0 431 30                        # source.c:431:30
	add	a3, a3, s7
	add	a2, a2, s7
	addi	a0, a0, -1
	add	a1, a1, s7
	.loc	0 431 13 is_stmt 0              # source.c:431:13
	bnez	a0, .LBB0_37
# %bb.38:                               #   in Loop: Header=BB0_36 Depth=2
	.loc	0 428 40 is_stmt 1              # source.c:428:40
	addi	t1, t1, 1
	.loc	0 428 9 is_stmt 0               # source.c:428:9
	addi	t0, t0, 4
	addi	a7, a7, 4
	addi	a6, a6, 4
	bne	t1, t3, .LBB0_36
# %bb.39:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9                           # source.c:0:9
	sd	s4, 336(sp)                     # 8-byte Folded Spill
	.loc	0 462 11 is_stmt 1              # source.c:462:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	mv	a5, t2
.LBB0_40:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_41 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	sd	t4, 368(sp)                     # 8-byte Folded Spill
	slli	t4, t4, 2
	lui	t3, 8
	add	t1, s6, t3
	ld	s5, 208(sp)                     # 8-byte Folded Reload
	add	t2, s5, t3
	ld	a4, 200(sp)                     # 8-byte Folded Reload
	add	t3, t3, a4
	add	t5, a4, s7
	li	s3, 17
	slli	ra, s3, 11
	slli	s3, s3, 8
	add	t0, s9, t4
	ld	a7, 336(sp)                     # 8-byte Folded Reload
	add	a7, a7, t4
	add	t6, s6, ra
	add	s5, s5, ra
	add	ra, ra, a4
	add	s3, s3, a4
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	add	t4, t4, a0
	li	s1, 8
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	ld	a3, 192(sp)                     # 8-byte Folded Reload
	ld	s9, 328(sp)                     # 8-byte Folded Reload
	li	s4, 2
	li	s10, 1
	li	a6, 3
.LBB0_41:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_40 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 473 21 is_stmt 1              # source.c:473:21
	add	a1, t1, a5
	#APP
	vlse32.v	v1, (a1), s0
	#NO_APP
	.loc	0 474 69                        # source.c:474:69
	flw	fa5, 768(t0)
	.loc	0 474 21 is_stmt 0              # source.c:474:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 475 21 is_stmt 1              # source.c:475:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 476 69                        # source.c:476:69
	flw	fa5, 0(a7)
	.loc	0 478 21                        # source.c:478:21
	add	a1, t2, a5
	.loc	0 476 21                        # source.c:476:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 477 21                        # source.c:477:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 478 21                        # source.c:478:21
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	.loc	0 479 69                        # source.c:479:69
	flw	fa5, 1536(t0)
	.loc	0 479 21 is_stmt 0              # source.c:479:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 480 21 is_stmt 1              # source.c:480:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 481 69                        # source.c:481:69
	flw	fa5, 0(t4)
	.loc	0 483 21                        # source.c:483:21
	add	a1, t3, a5
	.loc	0 493 21                        # source.c:493:21
	add	a0, t6, a5
	.loc	0 481 21                        # source.c:481:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 482 21                        # source.c:482:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 483 21                        # source.c:483:21
	#APP
	vsse32.v	v2, (a1), s0
	#NO_APP
	.loc	0 493 21                        # source.c:493:21
	#APP
	vlse32.v	v1, (a0), s0
	#NO_APP
	.loc	0 494 69                        # source.c:494:69
	flw	fa5, 768(t0)
	.loc	0 494 21 is_stmt 0              # source.c:494:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 495 21 is_stmt 1              # source.c:495:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 496 69                        # source.c:496:69
	flw	fa5, 0(a7)
	.loc	0 498 21                        # source.c:498:21
	add	a0, s5, a5
	.loc	0 496 21                        # source.c:496:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 497 21                        # source.c:497:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 498 21                        # source.c:498:21
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	.loc	0 499 69                        # source.c:499:69
	flw	fa5, 1536(t0)
	.loc	0 499 21 is_stmt 0              # source.c:499:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 500 21 is_stmt 1              # source.c:500:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 501 69                        # source.c:501:69
	flw	fa5, 0(t4)
	.loc	0 503 21                        # source.c:503:21
	add	a0, ra, a5
	.loc	0 504 21                        # source.c:504:21
	add	a1, a4, a5
	.loc	0 501 21                        # source.c:501:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 502 21                        # source.c:502:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 503 21                        # source.c:503:21
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	.loc	0 505 21                        # source.c:505:21
	add	a0, t5, a5
	.loc	0 504 21                        # source.c:504:21
	#APP
	vlse32.v	v1, (a1), s2
	#NO_APP
	.loc	0 505 21                        # source.c:505:21
	#APP
	vlse32.v	v2, (a0), s2
	#NO_APP
	.loc	0 510 21                        # source.c:510:21
	add	a0, s3, a5
	.loc	0 507 21                        # source.c:507:21
	addi	a1, a1, 256
	.loc	0 506 21                        # source.c:506:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 507 21                        # source.c:507:21
	#APP
	vlse32.v	v3, (a1), s2
	#NO_APP
	.loc	0 524 21                        # source.c:524:21
	add	a1, a3, a5
	.loc	0 508 21                        # source.c:508:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 509 21                        # source.c:509:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 510 21                        # source.c:510:21
	#APP
	vlse32.v	v4, (a0), s2
	#NO_APP
	.loc	0 529 21                        # source.c:529:21
	add	a0, a2, a5
	.loc	0 466 30                        # source.c:466:30
	add	t6, t6, s7
	add	t1, t1, s7
	add	s5, s5, s7
	add	t2, t2, s7
	add	ra, ra, s7
	add	t3, t3, s7
	add	s3, s3, s11
	add	t5, t5, s11
	add	a4, a4, s11
	.loc	0 511 21                        # source.c:511:21
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 512 21                        # source.c:512:21
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 513 21                        # source.c:513:21
	#APP
	vmv.v.x	v5, s9
	#NO_APP
	.loc	0 514 21                        # source.c:514:21
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 515 21                        # source.c:515:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 516 21                        # source.c:516:21
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 517 21                        # source.c:517:21
	#APP
	vmv.v.x	v6, s4
	#NO_APP
	.loc	0 518 21                        # source.c:518:21
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 519 21                        # source.c:519:21
	#APP
	vmv.v.x	v7, s10
	#NO_APP
	.loc	0 520 21                        # source.c:520:21
	#APP
	vmv.v.x	v8, a6
	#NO_APP
	.loc	0 521 21                        # source.c:521:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 522 21                        # source.c:522:21
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 523 21                        # source.c:523:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 524 21                        # source.c:524:21
	#APP
	vsse32.v	v6, (a1), s0
	#NO_APP
	.loc	0 525 21                        # source.c:525:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 526 21                        # source.c:526:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 527 21                        # source.c:527:21
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 528 21                        # source.c:528:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 529 21                        # source.c:529:21
	#APP
	vsse32.v	v2, (a0), s0
	#NO_APP
	slli	a1, s10, 11
	.loc	0 466 30                        # source.c:466:30
	add	a3, a3, a1
	addi	s1, s1, -1
	add	a2, a2, a1
	.loc	0 466 13 is_stmt 0              # source.c:466:13
	bnez	s1, .LBB0_41
# %bb.42:                               #   in Loop: Header=BB0_40 Depth=2
	.loc	0 0 13                          # source.c:0:13
	ld	t4, 368(sp)                     # 8-byte Folded Reload
	.loc	0 463 40 is_stmt 1              # source.c:463:40
	addi	t4, t4, 1
	.loc	0 463 9 is_stmt 0               # source.c:463:9
	addi	a5, a5, 4
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	ld	s9, 152(sp)                     # 8-byte Folded Reload
	bne	t4, a0, .LBB0_40
# %bb.43:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9                           # source.c:0:9
	ld	a3, 64(sp)                      # 8-byte Folded Reload
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	ld	a6, 120(sp)                     # 8-byte Folded Reload
	ld	t0, 128(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	ld	s11, 144(sp)                    # 8-byte Folded Reload
	ld	s4, 80(sp)                      # 8-byte Folded Reload
	ld	t6, 88(sp)                      # 8-byte Folded Reload
	ld	s5, 96(sp)                      # 8-byte Folded Reload
	ld	a5, 176(sp)                     # 8-byte Folded Reload
	ld	a7, 336(sp)                     # 8-byte Folded Reload
	sd	a0, 304(sp)                     # 8-byte Folded Spill
.LBB0_44:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_45 Depth 3
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
	sd	a5, 216(sp)                     # 8-byte Folded Spill
	slli	a2, a5, 2
	add	a0, a7, a2
	sd	a0, 312(sp)                     # 8-byte Folded Spill
	add	a5, s9, a2
	ld	a0, 296(sp)                     # 8-byte Folded Reload
	sd	a2, 320(sp)                     # 8-byte Folded Spill
	add	a0, a0, a2
	li	s3, 63
	sd	a3, 288(sp)                     # 8-byte Folded Spill
	mv	t2, a3
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	mv	t3, s1
	sd	a6, 272(sp)                     # 8-byte Folded Spill
	sd	t0, 264(sp)                     # 8-byte Folded Spill
	mv	t4, t0
	sd	t1, 256(sp)                     # 8-byte Folded Spill
	mv	s9, t1
	sd	s11, 248(sp)                    # 8-byte Folded Spill
	sd	s4, 240(sp)                     # 8-byte Folded Spill
	sd	t6, 232(sp)                     # 8-byte Folded Spill
	sd	s5, 224(sp)                     # 8-byte Folded Spill
.LBB0_45:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_46 Depth 4
                                        #         Child Loop BB0_48 Depth 4
	ld	a2, 312(sp)                     # 8-byte Folded Reload
	.loc	0 544 36 is_stmt 1              # source.c:544:36
	flw	fa5, 0(a2)
	.loc	0 544 24 is_stmt 0              # source.c:544:24
	addi	a2, s3, -62
	.loc	0 544 11                        # source.c:544:11
	slli	a2, a2, 8
	ld	a3, 320(sp)                     # 8-byte Folded Reload
	add	a7, a7, a3
	add	a7, a7, a2
	.loc	0 544 34                        # source.c:544:34
	fsw	fa5, 0(a7)
	.loc	0 548 15 is_stmt 1              # source.c:548:15
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	li	a3, 8
	mv	s1, s4
	mv	a2, t6
	mv	a4, s5
.LBB0_46:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        #       Parent Loop BB0_45 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 556 21                        # source.c:556:21
	#APP
	vlse32.v	v1, (a4), s0
	#NO_APP
	.loc	0 557 69                        # source.c:557:69
	flw	fa5, 768(a5)
	.loc	0 557 21 is_stmt 0              # source.c:557:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 558 21 is_stmt 1              # source.c:558:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 559 69                        # source.c:559:69
	flw	fa5, 0(a7)
	.loc	0 559 21 is_stmt 0              # source.c:559:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 560 21 is_stmt 1              # source.c:560:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 561 21                        # source.c:561:21
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 562 69                        # source.c:562:69
	flw	fa5, 1536(a5)
	.loc	0 562 21 is_stmt 0              # source.c:562:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 563 21 is_stmt 1              # source.c:563:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 564 69                        # source.c:564:69
	flw	fa5, 0(a0)
	.loc	0 564 21 is_stmt 0              # source.c:564:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 565 21 is_stmt 1              # source.c:565:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 566 21                        # source.c:566:21
	#APP
	vsse32.v	v2, (s1), s0
	#NO_APP
	.loc	0 549 23                        # source.c:549:23
	add	a4, a4, s7
	add	a2, a2, s7
	addi	a3, a3, -1
	add	s1, s1, s7
	.loc	0 549 13 is_stmt 0              # source.c:549:13
	bnez	a3, .LBB0_46
# %bb.47:                               #   in Loop: Header=BB0_45 Depth=3
	.loc	0 577 15 is_stmt 1              # source.c:577:15
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	li	t0, 8
	sd	t2, 368(sp)                     # 8-byte Folded Spill
	mv	s1, t2
	sd	t3, 360(sp)                     # 8-byte Folded Spill
	mv	a3, t3
	mv	t5, s4
	sd	a6, 352(sp)                     # 8-byte Folded Spill
	mv	t1, a6
	sd	t4, 344(sp)                     # 8-byte Folded Spill
	mv	t2, t4
	mv	t3, s9
	mv	t4, s11
	ld	a4, 328(sp)                     # 8-byte Folded Reload
	lui	a6, 2
	li	s6, 2
	li	ra, 1
	li	s10, 3
.LBB0_48:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_44 Depth=2
                                        #       Parent Loop BB0_45 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 585 21                        # source.c:585:21
	addi	a2, t4, -2048
	#APP
	vlse32.v	v1, (a2), s0
	#NO_APP
	.loc	0 586 69                        # source.c:586:69
	flw	fa5, 768(a5)
	.loc	0 586 21 is_stmt 0              # source.c:586:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 587 21 is_stmt 1              # source.c:587:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 588 69                        # source.c:588:69
	flw	fa5, 0(a7)
	.loc	0 590 21                        # source.c:590:21
	addi	a2, t3, -2048
	.loc	0 588 21                        # source.c:588:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 589 21                        # source.c:589:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 590 21                        # source.c:590:21
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 591 69                        # source.c:591:69
	flw	fa5, 1536(a5)
	.loc	0 591 21 is_stmt 0              # source.c:591:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 592 21 is_stmt 1              # source.c:592:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 593 69                        # source.c:593:69
	flw	fa5, 0(a0)
	.loc	0 595 21                        # source.c:595:21
	addi	a2, t2, -2048
	.loc	0 593 21                        # source.c:593:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 594 21                        # source.c:594:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 595 21                        # source.c:595:21
	#APP
	vsse32.v	v2, (a2), s0
	#NO_APP
	.loc	0 605 21                        # source.c:605:21
	#APP
	vlse32.v	v1, (t4), s0
	#NO_APP
	.loc	0 606 69                        # source.c:606:69
	flw	fa5, 768(a5)
	.loc	0 606 21 is_stmt 0              # source.c:606:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 607 21 is_stmt 1              # source.c:607:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 608 69                        # source.c:608:69
	flw	fa5, 0(a7)
	.loc	0 608 21 is_stmt 0              # source.c:608:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 609 21 is_stmt 1              # source.c:609:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 610 21                        # source.c:610:21
	#APP
	vsse32.v	v2, (t3), s0
	#NO_APP
	.loc	0 611 69                        # source.c:611:69
	flw	fa5, 1536(a5)
	.loc	0 611 21 is_stmt 0              # source.c:611:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 612 21 is_stmt 1              # source.c:612:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 613 69                        # source.c:613:69
	flw	fa5, 0(a0)
	.loc	0 617 21                        # source.c:617:21
	addi	a2, t1, -256
	.loc	0 613 21                        # source.c:613:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 614 21                        # source.c:614:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 615 21                        # source.c:615:21
	#APP
	vsse32.v	v2, (t2), s0
	#NO_APP
	.loc	0 616 21                        # source.c:616:21
	#APP
	vlse32.v	v1, (t5), s2
	#NO_APP
	.loc	0 617 21                        # source.c:617:21
	#APP
	vlse32.v	v2, (a2), s2
	#NO_APP
	.loc	0 619 21                        # source.c:619:21
	addi	a2, t5, 256
	.loc	0 578 23                        # source.c:578:23
	add	t4, t4, s7
	add	t3, t3, s7
	add	t2, t2, s7
	.loc	0 618 21                        # source.c:618:21
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 619 21                        # source.c:619:21
	#APP
	vlse32.v	v3, (a2), s2
	#NO_APP
	.loc	0 620 21                        # source.c:620:21
	#APP
	vmfle.vv	v30, v3, v1
	#NO_APP
	.loc	0 621 21                        # source.c:621:21
	#APP
	vmand.mm	v29, v31, v30
	#NO_APP
	.loc	0 622 21                        # source.c:622:21
	#APP
	vlse32.v	v4, (t1), s2
	#NO_APP
	.loc	0 578 23                        # source.c:578:23
	add	t1, t1, a6
	.loc	0 623 21                        # source.c:623:21
	#APP
	vmfle.vv	v30, v4, v1
	#NO_APP
	.loc	0 624 21                        # source.c:624:21
	#APP
	vmand.mm	v28, v29, v30
	#NO_APP
	.loc	0 625 21                        # source.c:625:21
	#APP
	vmv.v.x	v5, a4
	#NO_APP
	.loc	0 626 21                        # source.c:626:21
	#APP
	vmfle.vv	v30, v3, v2
	#NO_APP
	.loc	0 627 21                        # source.c:627:21
	#APP
	vmfle.vv	v29, v4, v2
	#NO_APP
	.loc	0 628 21                        # source.c:628:21
	#APP
	vmand.mm	v27, v30, v29
	#NO_APP
	.loc	0 629 21                        # source.c:629:21
	#APP
	vmv.v.x	v6, s6
	#NO_APP
	.loc	0 630 21                        # source.c:630:21
	#APP
	vmfle.vv	v30, v4, v3
	#NO_APP
	.loc	0 631 21                        # source.c:631:21
	#APP
	vmv.v.x	v7, ra
	#NO_APP
	.loc	0 632 21                        # source.c:632:21
	#APP
	vmv.v.x	v8, s10
	#NO_APP
	.loc	0 633 21                        # source.c:633:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v9, v8, v7, v0
	#NO_APP
	.loc	0 634 21                        # source.c:634:21
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v7, v9, v6, v0
	#NO_APP
	.loc	0 635 21                        # source.c:635:21
	#APP
	vmmv.m	v0, v28
	vmerge.vvm	v6, v7, v5, v0
	#NO_APP
	.loc	0 636 21                        # source.c:636:21
	#APP
	vsse32.v	v6, (a3), s0
	#NO_APP
	.loc	0 637 21                        # source.c:637:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v5, v2, v1, v0
	#NO_APP
	.loc	0 638 21                        # source.c:638:21
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v1, v4, v3, v0
	#NO_APP
	.loc	0 639 21                        # source.c:639:21
	#APP
	vmfle.vv	v31, v1, v5
	#NO_APP
	.loc	0 640 21                        # source.c:640:21
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v2, v1, v5, v0
	#NO_APP
	.loc	0 641 21                        # source.c:641:21
	#APP
	vsse32.v	v2, (s1), s0
	#NO_APP
	.loc	0 578 23                        # source.c:578:23
	add	t5, t5, a6
	add	a3, a3, a1
	addi	t0, t0, -1
	add	s1, s1, a1
	.loc	0 578 13 is_stmt 0              # source.c:578:13
	bnez	t0, .LBB0_48
# %bb.49:                               #   in Loop: Header=BB0_45 Depth=3
	.loc	0 542 35 is_stmt 1              # source.c:542:35
	addi	s3, s3, 1
	lui	a2, 16
	.loc	0 542 9 is_stmt 0               # source.c:542:9
	add	s5, s5, a2
	add	t6, t6, a2
	add	s4, s4, a2
	add	s11, s11, a2
	add	s9, s9, a2
	ld	t4, 344(sp)                     # 8-byte Folded Reload
	add	t4, t4, a2
	ld	a6, 352(sp)                     # 8-byte Folded Reload
	add	a6, a6, a2
	lui	a2, 4
	ld	t3, 360(sp)                     # 8-byte Folded Reload
	add	t3, t3, a2
	ld	t2, 368(sp)                     # 8-byte Folded Reload
	add	t2, t2, a2
	li	a3, 94
	ld	a7, 336(sp)                     # 8-byte Folded Reload
	bne	s3, a3, .LBB0_45
# %bb.50:                               #   in Loop: Header=BB0_44 Depth=2
	.loc	0 0 9                           # source.c:0:9
	ld	a5, 216(sp)                     # 8-byte Folded Reload
	.loc	0 540 49 is_stmt 1              # source.c:540:49
	addi	a5, a5, 1
	ld	s5, 224(sp)                     # 8-byte Folded Reload
	.loc	0 540 7 is_stmt 0               # source.c:540:7
	addi	s5, s5, 4
	ld	t6, 232(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 4
	ld	s4, 240(sp)                     # 8-byte Folded Reload
	addi	s4, s4, 4
	ld	s11, 248(sp)                    # 8-byte Folded Reload
	addi	s11, s11, 4
	ld	t1, 256(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 4
	ld	t0, 264(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 4
	ld	a6, 272(sp)                     # 8-byte Folded Reload
	addi	a6, a6, 4
	ld	s1, 280(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 4
	ld	a3, 288(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 4
	mv	s9, s8
	ld	a0, 304(sp)                     # 8-byte Folded Reload
	bne	a5, a0, .LBB0_44
# %bb.51:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 7                           # source.c:0:7
	ld	a1, 16(sp)                      # 8-byte Folded Reload
	.loc	0 208 30 is_stmt 1              # source.c:208:30
	addi	a1, a1, 1
	ld	a3, 176(sp)                     # 8-byte Folded Reload
	.loc	0 208 5 is_stmt 0               # source.c:208:5
	addi	a3, a3, 4
	addi	a0, a0, 4
	sd	a0, 304(sp)                     # 8-byte Folded Spill
	ld	t2, 24(sp)                      # 8-byte Folded Reload
	addi	t2, t2, 16
	ld	a0, 160(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	a0, 48(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 48(sp)                      # 8-byte Folded Spill
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 40(sp)                      # 8-byte Folded Spill
	ld	s10, 32(sp)                     # 8-byte Folded Reload
	addi	s10, s10, 16
	ld	a0, 112(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 112(sp)                     # 8-byte Folded Spill
	ld	a0, 104(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	ld	a0, 96(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	ld	a0, 88(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 88(sp)                      # 8-byte Folded Spill
	ld	a0, 80(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 80(sp)                      # 8-byte Folded Spill
	ld	a0, 144(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 144(sp)                     # 8-byte Folded Spill
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	ld	a0, 128(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 128(sp)                     # 8-byte Folded Spill
	ld	a0, 120(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 120(sp)                     # 8-byte Folded Spill
	ld	a0, 72(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 72(sp)                      # 8-byte Folded Spill
	ld	a0, 64(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 16
	sd	a0, 64(sp)                      # 8-byte Folded Spill
	lui	t1, 16
	lui	s11, 2
	lui	t3, 3
	lui	t4, 5
	lui	t5, 6
	lui	t6, 7
	lui	s3, 8
	lui	s5, 9
	lui	s9, 10
	lui	ra, 11
	li	a0, 16
	bne	a1, a0, .LBB0_11
	j	.LBB0_56
.LBB0_52:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 342 33 is_stmt 1              # source.c:342:33
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp13:
	fmv.w.x	fa5, a0
	j	.LBB0_32
.LBB0_53:                               #   in Loop: Header=BB0_11 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp14:
	fmv.w.x	fa5, a0
	j	.LBB0_33
.LBB0_54:                               #   in Loop: Header=BB0_11 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp15:
	fmv.w.x	fa5, a0
	j	.LBB0_34
.LBB0_55:                               #   in Loop: Header=BB0_11 Depth=1
	fmv.x.w	a0, fa4
	call	sqrtf
.Ltmp16:
	fmv.w.x	fa5, a0
	j	.LBB0_35
.LBB0_56:
	.loc	0 656 1 epilogue_begin          # source.c:656:1
	ld	ra, 472(sp)                     # 8-byte Folded Reload
	ld	s0, 464(sp)                     # 8-byte Folded Reload
	ld	s1, 456(sp)                     # 8-byte Folded Reload
	ld	s2, 448(sp)                     # 8-byte Folded Reload
	ld	s3, 440(sp)                     # 8-byte Folded Reload
	ld	s4, 432(sp)                     # 8-byte Folded Reload
	ld	s5, 424(sp)                     # 8-byte Folded Reload
	ld	s6, 416(sp)                     # 8-byte Folded Reload
	ld	s7, 408(sp)                     # 8-byte Folded Reload
	ld	s8, 400(sp)                     # 8-byte Folded Reload
	ld	s9, 392(sp)                     # 8-byte Folded Reload
	ld	s10, 384(sp)                    # 8-byte Folded Reload
	ld	s11, 376(sp)                    # 8-byte Folded Reload
	.cfi_restore ra
	.cfi_restore s0
	.cfi_restore s1
	.cfi_restore s2
	.cfi_restore s3
	.cfi_restore s4
	.cfi_restore s5
	.cfi_restore s6
	.cfi_restore s7
	.cfi_restore s8
	.cfi_restore s9
	.cfi_restore s10
	.cfi_restore s11
	addi	sp, sp, 480
	.cfi_def_cfa_offset 0
	ret
.Ltmp17:
.Lfunc_end0:
	.size	forward_relu_bn_pool, .Lfunc_end0-forward_relu_bn_pool
	.cfi_endproc
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	2654208
	.size	I, 2654208

	.type	W,@object                       # @W
	.section	.bss.W,"aw",@nobits
	.globl	W
	.p2align	2, 0x0
W:
	.zero	147456
	.size	W, 147456

	.type	O,@object                       # @O
	.section	.bss.O,"aw",@nobits
	.globl	O
	.p2align	2, 0x0
O:
	.zero	2097152
	.size	O, 2097152

	.type	R,@object                       # @R
	.section	.bss.R,"aw",@nobits
	.globl	R
	.p2align	2, 0x0
R:
	.zero	2097152
	.size	R, 2097152

	.type	bn_invstd,@object               # @bn_invstd
	.section	.bss.bn_invstd,"aw",@nobits
	.globl	bn_invstd
	.p2align	2, 0x0
bn_invstd:
	.zero	8192
	.size	bn_invstd, 8192

	.type	Xnorm,@object                   # @Xnorm
	.section	.bss.Xnorm,"aw",@nobits
	.globl	Xnorm
	.p2align	2, 0x0
Xnorm:
	.zero	2097152
	.size	Xnorm, 2097152

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	2097152
	.size	Y, 2097152

	.type	PoolIdx,@object                 # @PoolIdx
	.section	.bss.PoolIdx,"aw",@nobits
	.globl	PoolIdx
	.p2align	2, 0x0
PoolIdx:
	.zero	524288
	.size	PoolIdx, 524288

	.type	P,@object                       # @P
	.section	.bss.P,"aw",@nobits
	.globl	P
	.p2align	2, 0x0
P:
	.zero	524288
	.size	P, 524288

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	1792
	.size	.L_MergedGlobals, 1792

	.type	.L_MergedGlobals.1,@object      # @_MergedGlobals.1
	.section	.bss..L_MergedGlobals.1,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals.1:
	.zero	512
	.size	.L_MergedGlobals.1, 512

	.globl	bias
.set bias, .L_MergedGlobals
	.size	bias, 256
	.globl	bn_sqsum
.set bn_sqsum, .L_MergedGlobals+256
	.size	bn_sqsum, 256
	.globl	bn_sum
.set bn_sum, .L_MergedGlobals+512
	.size	bn_sum, 256
	.globl	bn_mean
.set bn_mean, .L_MergedGlobals+768
	.size	bn_mean, 256
	.globl	bn_running_mean
.set bn_running_mean, .L_MergedGlobals+1024
	.size	bn_running_mean, 256
	.globl	bn_var
.set bn_var, .L_MergedGlobals+1280
	.size	bn_var, 256
	.globl	bn_gamma
.set bn_gamma, .L_MergedGlobals+1536
	.size	bn_gamma, 256
	.globl	bn_beta
.set bn_beta, .L_MergedGlobals.1
	.size	bn_beta, 256
	.globl	bn_running_var
.set bn_running_var, .L_MergedGlobals.1+256
	.size	bn_running_var, 256
	.section	.debug_abbrev,"",@progbits
	.byte	1                               # Abbreviation Code
	.byte	17                              # DW_TAG_compile_unit
	.byte	0                               # DW_CHILDREN_no
	.byte	37                              # DW_AT_producer
	.byte	37                              # DW_FORM_strx1
	.byte	19                              # DW_AT_language
	.byte	5                               # DW_FORM_data2
	.byte	3                               # DW_AT_name
	.byte	37                              # DW_FORM_strx1
	.byte	114                             # DW_AT_str_offsets_base
	.byte	23                              # DW_FORM_sec_offset
	.byte	16                              # DW_AT_stmt_list
	.byte	23                              # DW_FORM_sec_offset
	.byte	27                              # DW_AT_comp_dir
	.byte	37                              # DW_FORM_strx1
	.byte	17                              # DW_AT_low_pc
	.byte	27                              # DW_FORM_addrx
	.byte	18                              # DW_AT_high_pc
	.byte	6                               # DW_FORM_data4
	.byte	115                             # DW_AT_addr_base
	.byte	23                              # DW_FORM_sec_offset
	.byte	0                               # EOM(1)
	.byte	0                               # EOM(2)
	.byte	0                               # EOM(3)
	.section	.debug_info,"",@progbits
.Lcu_begin0:
	.word	.Ldebug_info_end0-.Ldebug_info_start0 # Length of Unit
.Ldebug_info_start0:
	.half	5                               # DWARF version number
	.byte	1                               # DWARF Unit Type
	.byte	8                               # Address Size (in bytes)
	.word	.debug_abbrev                   # Offset Into Abbrev. Section
	.byte	1                               # Abbrev [1] 0xc:0x17 DW_TAG_compile_unit
	.byte	0                               # DW_AT_producer
	.half	12                              # DW_AT_language
	.byte	1                               # DW_AT_name
	.word	.Lstr_offsets_base0             # DW_AT_str_offsets_base
	.word	.Lline_table_start0             # DW_AT_stmt_list
	.byte	2                               # DW_AT_comp_dir
	.byte	0                               # DW_AT_low_pc
	.word	.Lfunc_end0-.Lfunc_begin0       # DW_AT_high_pc
	.word	.Laddr_table_base0              # DW_AT_addr_base
.Ldebug_info_end0:
	.section	.debug_str_offsets,"",@progbits
	.word	16                              # Length of String Offsets Set
	.half	5
	.half	0
.Lstr_offsets_base0:
	.section	.debug_str,"MS",@progbits,1
.Linfo_string0:
	.asciz	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)" # string offset=0
.Linfo_string1:
	.asciz	"source.c"                      # string offset=105
.Linfo_string2:
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H2_simple" # string offset=114
	.section	.debug_str_offsets,"",@progbits
	.word	.Linfo_string0
	.word	.Linfo_string1
	.word	.Linfo_string2
	.section	.debug_addr,"",@progbits
	.word	.Ldebug_addr_end0-.Ldebug_addr_start0 # Length of contribution
.Ldebug_addr_start0:
	.half	5                               # DWARF version number
	.byte	8                               # Address size
	.byte	0                               # Segment selector size
.Laddr_table_base0:
	.quad	.Lfunc_begin0
.Ldebug_addr_end0:
	.ident	"clang version 20.1.0 (https://github.com/llvm/llvm-project.git 24a30daaa559829ad079f2ff7f73eb4e18095f88)"
	.section	".note.GNU-stack","",@progbits
	.addrsig
	.addrsig_sym I
	.addrsig_sym W
	.addrsig_sym R
	.addrsig_sym bn_invstd
	.addrsig_sym Xnorm
	.addrsig_sym Y
	.addrsig_sym PoolIdx
	.addrsig_sym P
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
