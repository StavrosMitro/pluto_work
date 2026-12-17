	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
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
	.quad	0x3ee4f8b588e368f1              # double 1.0000000000000001E-5
	.section	.text.forward_relu_bn_pool,"ax",@progbits
	.globl	forward_relu_bn_pool
	.p2align	1
	.type	forward_relu_bn_pool,@function
forward_relu_bn_pool:                   # @forward_relu_bn_pool
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H3_simple" "source.c" md5 0xa863031165b7ef30a7f522a311aa99dd
	.loc	0 27 0                          # source.c:27:0
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	addi	sp, sp, -448
	.cfi_def_cfa_offset 448
	sd	ra, 440(sp)                     # 8-byte Folded Spill
	sd	s0, 432(sp)                     # 8-byte Folded Spill
	sd	s1, 424(sp)                     # 8-byte Folded Spill
	sd	s2, 416(sp)                     # 8-byte Folded Spill
	sd	s3, 408(sp)                     # 8-byte Folded Spill
	sd	s4, 400(sp)                     # 8-byte Folded Spill
	sd	s5, 392(sp)                     # 8-byte Folded Spill
	sd	s6, 384(sp)                     # 8-byte Folded Spill
	sd	s7, 376(sp)                     # 8-byte Folded Spill
	sd	s8, 368(sp)                     # 8-byte Folded Spill
	sd	s9, 360(sp)                     # 8-byte Folded Spill
	sd	s10, 352(sp)                    # 8-byte Folded Spill
	sd	s11, 344(sp)                    # 8-byte Folded Spill
	fsd	fs0, 336(sp)                    # 8-byte Folded Spill
	fsd	fs1, 328(sp)                    # 8-byte Folded Spill
	fsd	fs2, 320(sp)                    # 8-byte Folded Spill
	fsd	fs3, 312(sp)                    # 8-byte Folded Spill
	fsd	fs4, 304(sp)                    # 8-byte Folded Spill
	fsd	fs5, 296(sp)                    # 8-byte Folded Spill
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
	.cfi_offset fs0, -112
	.cfi_offset fs1, -120
	.cfi_offset fs2, -128
	.cfi_offset fs3, -136
	.cfi_offset fs4, -144
	.cfi_offset fs5, -152
	li	a5, 0
	li	s1, 0
.Ltmp0:
	.loc	0 70 9 prologue_end             # source.c:70:9
	#APP
	vsetivli	zero, 16, e32, m1, tu, ma
	#NO_APP
	li	a0, 4
	sd	a0, 56(sp)                      # 8-byte Folded Spill
.Lpcrel_hi0:
	auipc	a0, %pcrel_hi(O)
.Lpcrel_hi1:
	auipc	a1, %pcrel_hi(R)
	li	a2, 9
	lui	s0, 20
.Lpcrel_hi2:
	auipc	a3, %pcrel_hi(I)
	li	a4, 256
	fmv.w.x	fs0, zero
	addi	s6, a0, %pcrel_lo(.Lpcrel_hi0)
	addi	s5, a1, %pcrel_lo(.Lpcrel_hi1)
	slli	a2, a2, 9
	sd	a2, 88(sp)                      # 8-byte Folded Spill
	addi	a2, a3, %pcrel_lo(.Lpcrel_hi2)
	sd	a2, 48(sp)                      # 8-byte Folded Spill
	addiw	a2, s0, 1024
	sd	a2, 40(sp)                      # 8-byte Folded Spill
.LBB0_1:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_2 Depth 2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	sd	s5, 8(sp)                       # 8-byte Folded Spill
	sd	s6, 16(sp)                      # 8-byte Folded Spill
	sd	a5, 32(sp)                      # 8-byte Folded Spill
.LBB0_2:                                #   Parent Loop BB0_1 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_3 Depth 3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s1, 0
	ld	a0, 40(sp)                      # 8-byte Folded Reload
	sd	a5, 64(sp)                      # 8-byte Folded Spill
	mul	a0, a5, a0
	ld	a1, 48(sp)                      # 8-byte Folded Reload
	add	a0, a0, a1
	sd	a0, 96(sp)                      # 8-byte Folded Spill
	sd	s5, 80(sp)                      # 8-byte Folded Spill
	sd	s6, 72(sp)                      # 8-byte Folded Spill
.LBB0_3:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_4 Depth 4
                                        #           Child Loop BB0_5 Depth 5
	li	s0, 0
	addi	a1, s1, 2
	ld	a3, 88(sp)                      # 8-byte Folded Reload
	mul	a2, s1, a3
	.loc	0 77 43 is_stmt 1               # source.c:77:43
	addi	a0, s1, 1
	mul	s1, a1, a3
	ld	a5, 96(sp)                      # 8-byte Folded Reload
	add	a2, a2, a5
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	sd	a0, 104(sp)                     # 8-byte Folded Spill
	mul	a1, a0, a3
	add	s1, s1, a5
	sd	s1, 136(sp)                     # 8-byte Folded Spill
	add	a1, a1, a5
	sd	a1, 128(sp)                     # 8-byte Folded Spill
	sd	s5, 120(sp)                     # 8-byte Folded Spill
	sd	s6, 112(sp)                     # 8-byte Folded Spill
.LBB0_4:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        # =>      This Loop Header: Depth=4
                                        #           Child Loop BB0_5 Depth 5
	.loc	0 0 43 is_stmt 0                # source.c:0:43
	li	s3, 0
	slli	a5, s0, 8
	.loc	0 80 47 is_stmt 1               # source.c:80:47
	addi	a0, s0, 1
	.loc	0 157 69                        # source.c:157:69
	addi	ra, a5, 512
	ld	a7, 144(sp)                     # 8-byte Folded Reload
	add	a3, a7, a5
	sd	a0, 152(sp)                     # 8-byte Folded Spill
	slli	t4, a0, 8
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	add	s9, a2, a5
	ld	a0, 136(sp)                     # 8-byte Folded Reload
	add	a5, a5, a0
	add	a1, a0, ra
	addi	s1, a3, 64
	sd	s1, 280(sp)                     # 8-byte Folded Spill
	addi	s1, a3, 128
	sd	s1, 272(sp)                     # 8-byte Folded Spill
	sd	a3, 288(sp)                     # 8-byte Folded Spill
	addi	a3, a3, 192
	sd	a3, 264(sp)                     # 8-byte Folded Spill
	add	s1, a7, t4
	add	a7, a7, ra
	addi	a3, s9, 64
	sd	a3, 256(sp)                     # 8-byte Folded Spill
	addi	a3, s9, 128
	sd	a3, 248(sp)                     # 8-byte Folded Spill
	addi	a3, s9, 192
	sd	a3, 240(sp)                     # 8-byte Folded Spill
	add	t0, a2, t4
	add	ra, ra, a2
	addi	a2, a5, 64
	sd	a2, 232(sp)                     # 8-byte Folded Spill
	addi	a2, a5, 128
	sd	a2, 224(sp)                     # 8-byte Folded Spill
	addi	a2, a5, 192
	sd	a2, 216(sp)                     # 8-byte Folded Spill
	add	t4, t4, a0
	addi	a0, s1, 64
	sd	a0, 208(sp)                     # 8-byte Folded Spill
	addi	a0, s1, 128
	sd	a0, 200(sp)                     # 8-byte Folded Spill
	addi	a0, s1, 192
	sd	a0, 192(sp)                     # 8-byte Folded Spill
	addi	a0, a7, 64
	sd	a0, 184(sp)                     # 8-byte Folded Spill
	addi	a0, a7, 128
	sd	a0, 176(sp)                     # 8-byte Folded Spill
	addi	a0, a7, 192
	sd	a0, 168(sp)                     # 8-byte Folded Spill
	addi	a0, t0, 64
	sd	a0, 160(sp)                     # 8-byte Folded Spill
	addi	a3, t0, 128
	addi	s10, t0, 192
	addi	s11, ra, 64
	addi	a6, ra, 128
	addi	t1, ra, 192
	addi	t2, t4, 64
	addi	t3, t4, 128
	addi	s8, t4, 192
	addi	t5, a1, 64
	addi	t6, a1, 128
	addi	s2, a1, 192
.LBB0_5:                                #   Parent Loop BB0_1 Depth=1
                                        #     Parent Loop BB0_2 Depth=2
                                        #       Parent Loop BB0_3 Depth=3
                                        #         Parent Loop BB0_4 Depth=4
                                        # =>        This Inner Loop Header: Depth=5
.Lpcrel_hi3:
	.loc	0 90 65                         # source.c:90:65
	auipc	s0, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi4:
	.loc	0 94 27                         # source.c:94:27
	auipc	a0, %pcrel_hi(W)
	.loc	0 90 65                         # source.c:90:65
	addi	s4, s0, %pcrel_lo(.Lpcrel_hi3)
	add	s0, s4, s3
	flw	fa5, 0(s0)
	lui	s0, 20
	.loc	0 94 27                         # source.c:94:27
	addi	s7, a0, %pcrel_lo(.Lpcrel_hi4)
	add	s7, s7, s3
	lui	a0, 1
	add	a0, a0, s7
	.loc	0 90 25                         # source.c:90:25
	#APP
	vfmv.v.f	v0, fa5
	#NO_APP
	ld	a2, 288(sp)                     # 8-byte Folded Reload
	.loc	0 93 27                         # source.c:93:27
	#APP
	vle32.v	v1, (a2)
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
	ld	a2, 280(sp)                     # 8-byte Folded Reload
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
	ld	a2, 272(sp)                     # 8-byte Folded Reload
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
	ld	a2, 264(sp)                     # 8-byte Folded Reload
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
	vle32.v	v1, (s1)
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
	ld	a2, 208(sp)                     # 8-byte Folded Reload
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
	ld	a2, 200(sp)                     # 8-byte Folded Reload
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
	ld	a2, 192(sp)                     # 8-byte Folded Reload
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
	ld	a2, 184(sp)                     # 8-byte Folded Reload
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
	ld	a2, 176(sp)                     # 8-byte Folded Reload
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
	ld	a2, 168(sp)                     # 8-byte Folded Reload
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
	ld	a2, 256(sp)                     # 8-byte Folded Reload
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
	ld	a2, 248(sp)                     # 8-byte Folded Reload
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
	ld	a2, 240(sp)                     # 8-byte Folded Reload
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
	ld	a2, 160(sp)                     # 8-byte Folded Reload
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
	.loc	0 125 27                        # source.c:125:27
	#APP
	vle32.v	v1, (a3)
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
	vle32.v	v1, (s10)
	#NO_APP
	.loc	0 126 27                        # source.c:126:27
	#APP
	vlse32.v	v2, (a0), a4
	#NO_APP
	.loc	0 134 27                        # source.c:134:27
	add	a0, s7, s0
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
	vle32.v	v1, (s11)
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
	vle32.v	v1, (a6)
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
	vle32.v	v1, (t1)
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
	ld	a2, 232(sp)                     # 8-byte Folded Reload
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
	ld	a2, 224(sp)                     # 8-byte Folded Reload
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
	ld	a2, 216(sp)                     # 8-byte Folded Reload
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
	vle32.v	v1, (t2)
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
	vle32.v	v1, (t3)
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
	vle32.v	v1, (s8)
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
	vle32.v	v1, (t5)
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
	vle32.v	v1, (t6)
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
	vle32.v	v1, (s2)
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
	add	a0, s6, s3
	fsw	fa5, 0(a0)
	.loc	0 164 25                        # source.c:164:25
	#APP
	vfmax.vf	v0, v0, fs0
	#NO_APP
	.loc	0 165 25                        # source.c:165:25
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	add	a0, s5, s3
	.loc	0 83 41                         # source.c:83:41
	addi	s3, s3, 4
	.loc	0 165 25                        # source.c:165:25
	fsw	fa5, 0(a0)
	.loc	0 83 23                         # source.c:83:23
	bne	s3, a4, .LBB0_5
# %bb.6:                                #   in Loop: Header=BB0_4 Depth=4
	.loc	0 80 19                         # source.c:80:19
	addi	s6, s6, 256
	addi	s5, s5, 256
	li	a0, 16
	ld	s0, 152(sp)                     # 8-byte Folded Reload
	bne	s0, a0, .LBB0_4
# %bb.7:                                #   in Loop: Header=BB0_3 Depth=3
	.loc	0 0 19 is_stmt 0                # source.c:0:19
	lui	a0, 1
	ld	s6, 112(sp)                     # 8-byte Folded Reload
	.loc	0 77 15 is_stmt 1               # source.c:77:15
	add	s6, s6, a0
	ld	s5, 120(sp)                     # 8-byte Folded Reload
	add	s5, s5, a0
	li	a0, 16
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	bne	s1, a0, .LBB0_3
# %bb.8:                                #   in Loop: Header=BB0_2 Depth=2
	.loc	0 0 15 is_stmt 0                # source.c:0:15
	ld	a5, 64(sp)                      # 8-byte Folded Reload
	.loc	0 74 56 is_stmt 1               # source.c:74:56
	addi	a5, a5, 1
	lui	a0, 16
	ld	s6, 72(sp)                      # 8-byte Folded Reload
	.loc	0 74 11 is_stmt 0               # source.c:74:11
	add	s6, s6, a0
	ld	s5, 80(sp)                      # 8-byte Folded Reload
	add	s5, s5, a0
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	bne	a5, a0, .LBB0_2
# %bb.9:                                #   in Loop: Header=BB0_1 Depth=1
	.loc	0 0 11                          # source.c:0:11
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	.loc	0 71 25 is_stmt 1               # source.c:71:25
	addiw	s1, s1, 1
	ld	a5, 32(sp)                      # 8-byte Folded Reload
	.loc	0 71 7 is_stmt 0                # source.c:71:7
	addi	a5, a5, 4
	ld	a0, 56(sp)                      # 8-byte Folded Reload
	addi	a0, a0, 4
	sd	a0, 56(sp)                      # 8-byte Folded Spill
	ld	s6, 16(sp)                      # 8-byte Folded Reload
	lui	a2, 64
	add	s6, s6, a2
	ld	s5, 8(sp)                       # 8-byte Folded Reload
	add	s5, s5, a2
	li	a2, 8
	bne	s1, a2, .LBB0_1
# %bb.10:
	.loc	0 0 7                           # source.c:0:7
	li	t2, 0
	li	t3, 0
	li	t4, 0
.Lpcrel_hi5:
	auipc	a6, %pcrel_hi(R)
	lui	s9, 1
.Lpcrel_hi6:
	auipc	a7, %pcrel_hi(Xnorm)
.Lpcrel_hi7:
	auipc	t0, %pcrel_hi(Y)
	lui	s6, 16
	addi	t6, s4, 768
.Lpcrel_hi8:
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
.Lpcrel_hi9:
	auipc	t1, %pcrel_hi(bn_invstd)
	li	s8, 256
	lui	t5, 2
	lui	s10, 3
	lui	ra, 4
	lui	s0, 5
	lui	a1, 6
	lui	a4, 7
	lui	s3, 14
	lui	s2, 15
	lui	a5, 233472
	fmv.w.x	fs1, a5
	lui	a5, 260096
	fmv.w.x	fs2, a5
	li	s5, 63
	addi	a6, a6, %pcrel_lo(.Lpcrel_hi5)
	addi	a7, a7, %pcrel_lo(.Lpcrel_hi6)
	addi	a5, t0, %pcrel_lo(.Lpcrel_hi7)
	addi	t0, a3, %pcrel_lo(.Lpcrel_hi8)
	addi	t1, t1, %pcrel_lo(.Lpcrel_hi9)
	li	s7, 94
	add	a0, a6, s9
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	add	a0, a7, s9
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	add	a0, a5, s9
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	add	a0, a6, s6
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	add	a0, a7, s6
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	add	a0, a5, s6
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	addi	a2, a5, 256
	sd	a7, 120(sp)                     # 8-byte Folded Spill
	addi	s1, a7, 256
	sd	a6, 272(sp)                     # 8-byte Folded Spill
	addi	a3, a6, 256
	li	a0, 8
	sd	a0, 288(sp)                     # 8-byte Folded Spill
	sd	a5, 280(sp)                     # 8-byte Folded Spill
.LBB0_11:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_12 Depth 2
                                        #       Child Loop BB0_13 Depth 3
                                        #     Child Loop BB0_16 Depth 2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
                                        #     Child Loop BB0_30 Depth 2
                                        #     Child Loop BB0_32 Depth 2
                                        #       Child Loop BB0_33 Depth 3
                                        #     Child Loop BB0_36 Depth 2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
	sd	t6, 216(sp)                     # 8-byte Folded Spill
	sd	a3, 168(sp)                     # 8-byte Folded Spill
	sd	s1, 176(sp)                     # 8-byte Folded Spill
	sd	a2, 184(sp)                     # 8-byte Folded Spill
	sd	t1, 192(sp)                     # 8-byte Folded Spill
	sd	t0, 200(sp)                     # 8-byte Folded Spill
	.loc	0 212 11 is_stmt 1              # source.c:212:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 215 55                        # source.c:215:55
	slli	a0, t3, 5
	.loc	0 214 13                        # source.c:214:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 215 55                        # source.c:215:55
	add	a0, a0, s4
	addi	a2, a0, 256
	sd	a2, 144(sp)                     # 8-byte Folded Spill
	.loc	0 215 13 is_stmt 0              # source.c:215:13
	#APP
	vse32.v	v1, (a2)
	#NO_APP
	.loc	0 225 13 is_stmt 1              # source.c:225:13
	#APP
	vfmv.v.f	v1, fs0
	#NO_APP
	.loc	0 226 55                        # source.c:226:55
	addi	a0, a0, 512
	sd	a0, 136(sp)                     # 8-byte Folded Spill
	.loc	0 226 13 is_stmt 0              # source.c:226:13
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 234 11 is_stmt 1              # source.c:234:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	sd	t3, 152(sp)                     # 8-byte Folded Spill
	.loc	0 209 16                        # source.c:209:16
	slli	s1, t3, 3
	sd	s1, 128(sp)                     # 8-byte Folded Spill
	sd	t2, 160(sp)                     # 8-byte Folded Spill
	sd	t4, 208(sp)                     # 8-byte Folded Spill
.LBB0_12:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_13 Depth 3
	.loc	0 242 51                        # source.c:242:51
	slli	a5, t4, 2
	add	a5, a5, s4
	flw	fa5, 512(a5)
	.loc	0 242 11 is_stmt 0              # source.c:242:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	a0, 32
	mv	a2, t2
	lui	a6, 8
	lui	a7, 9
	lui	t0, 10
	lui	t6, 11
	lui	t3, 12
	lui	t1, 13
.LBB0_13:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_12 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
.Lpcrel_hi10:
	.loc	0 249 17 is_stmt 1              # source.c:249:17
	auipc	a3, %pcrel_hi(R)
	addi	s11, a3, %pcrel_lo(.Lpcrel_hi10)
	add	a3, s11, a2
	#APP
	vlse32.v	v1, (a3), s8
	#NO_APP
	add	s1, a3, s9
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, t5
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, s10
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, ra
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, s0
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, a1
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, a4
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, a6
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, a7
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, t0
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, t6
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, t3
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, t1
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	add	s1, a3, s3
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 249 17                        # source.c:249:17
	add	a3, a3, s2
	#APP
	vlse32.v	v1, (a3), s8
	#NO_APP
	.loc	0 250 17                        # source.c:250:17
	#APP
	vfredosum.vs	v0, v1, v0
	#NO_APP
	.loc	0 243 27                        # source.c:243:27
	addi	a0, a0, -1
	add	a2, a2, s6
	.loc	0 243 11 is_stmt 0              # source.c:243:11
	bnez	a0, .LBB0_13
# %bb.14:                               #   in Loop: Header=BB0_12 Depth=2
	.loc	0 257 11 is_stmt 1              # source.c:257:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 235 40                        # source.c:235:40
	addi	t4, t4, 1
	.loc	0 257 11                        # source.c:257:11
	fsw	fa5, 512(a5)
	.loc	0 235 9                         # source.c:235:9
	addi	t2, t2, 4
	ld	a0, 288(sp)                     # 8-byte Folded Reload
	bne	t4, a0, .LBB0_12
# %bb.15:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 265 11                        # source.c:265:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	ld	a7, 128(sp)                     # 8-byte Folded Reload
	.loc	0 270 55                        # source.c:270:55
	slli	a7, a7, 2
.Lpcrel_hi11:
	auipc	a0, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi12:
	auipc	a1, %pcrel_hi(.LCPI0_1)
	ld	a2, 136(sp)                     # 8-byte Folded Reload
	.loc	0 267 13                        # source.c:267:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 270 55                        # source.c:270:55
	add	a6, s4, a7
	flw	fs4, %pcrel_lo(.Lpcrel_hi11)(a0)
	flw	fs3, %pcrel_lo(.Lpcrel_hi12)(a1)
	.loc	0 268 13                        # source.c:268:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 270 55                        # source.c:270:55
	addi	t1, a6, 768
	.loc	0 269 13                        # source.c:269:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 270 13                        # source.c:270:13
	#APP
	vse32.v	v3, (t1)
	#NO_APP
	.loc	0 280 13                        # source.c:280:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 281 55                        # source.c:281:55
	addi	a0, a6, 1024
	.loc	0 281 13 is_stmt 0              # source.c:281:13
	#APP
	vle32.v	v2, (a0)
	#NO_APP
	.loc	0 282 13 is_stmt 1              # source.c:282:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 283 13                        # source.c:283:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 284 13                        # source.c:284:13
	#APP
	vle32.v	v2, (t1)
	#NO_APP
	.loc	0 285 13                        # source.c:285:13
	#APP
	vfmul.vv	v4, v1, v2
	#NO_APP
	.loc	0 286 13                        # source.c:286:13
	#APP
	vfadd.vv	v1, v3, v4
	#NO_APP
	.loc	0 287 13                        # source.c:287:13
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 295 11                        # source.c:295:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	s1, 272(sp)                     # 8-byte Folded Reload
	ld	t3, 208(sp)                     # 8-byte Folded Reload
	mv	a1, t3
	ld	s0, 288(sp)                     # 8-byte Folded Reload
.LBB0_16:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_17 Depth 3
                                        #         Child Loop BB0_18 Depth 4
	.loc	0 303 51                        # source.c:303:51
	slli	a2, a1, 2
	add	a2, a2, s4
	flw	fa5, 256(a2)
	.loc	0 303 11 is_stmt 0              # source.c:303:11
	#APP
	vfmv.s.f	v0, fa5
	#NO_APP
	li	a3, 31
	mv	a0, s1
.LBB0_17:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_18 Depth 4
	.loc	0 0 11                          # source.c:0:11
	li	a5, 16
	mv	a4, a0
.LBB0_18:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_16 Depth=2
                                        #       Parent Loop BB0_17 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 310 17 is_stmt 1              # source.c:310:17
	#APP
	vlse32.v	v1, (a4), s8
	#NO_APP
	.loc	0 311 61                        # source.c:311:61
	flw	fa5, 768(a2)
	.loc	0 311 17 is_stmt 0              # source.c:311:17
	#APP
	vfsub.vf	v3, v1, fa5
	#NO_APP
	.loc	0 312 17 is_stmt 1              # source.c:312:17
	#APP
	vfmul.vv	v3, v3, v3
	#NO_APP
	.loc	0 313 17                        # source.c:313:17
	#APP
	vfredosum.vs	v0, v3, v0
	#NO_APP
	.loc	0 306 30                        # source.c:306:30
	addi	a5, a5, -1
	add	a4, a4, s9
	.loc	0 306 13 is_stmt 0              # source.c:306:13
	bnez	a5, .LBB0_18
# %bb.19:                               #   in Loop: Header=BB0_17 Depth=3
	.loc	0 304 37 is_stmt 1              # source.c:304:37
	addi	a3, a3, 1
	.loc	0 304 11 is_stmt 0              # source.c:304:11
	add	a0, a0, s6
	bne	a3, s5, .LBB0_17
# %bb.20:                               #   in Loop: Header=BB0_16 Depth=2
	.loc	0 320 11 is_stmt 1              # source.c:320:11
	#APP
	vfmv.f.s	fa5, v0
	#NO_APP
	.loc	0 296 40                        # source.c:296:40
	addi	a1, a1, 1
	.loc	0 320 11                        # source.c:320:11
	fsw	fa5, 256(a2)
	.loc	0 296 9                         # source.c:296:9
	addi	s1, s1, 4
	bne	a1, s0, .LBB0_16
# %bb.21:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 328 11                        # source.c:328:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 333 55                        # source.c:333:55
	addi	a0, s4, 1280
	.loc	0 340 41                        # source.c:340:41
	slli	a3, t3, 2
	ld	a1, 144(sp)                     # 8-byte Folded Reload
	.loc	0 330 13                        # source.c:330:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 333 55                        # source.c:333:55
	add	a4, a0, a7
	.loc	0 340 41                        # source.c:340:41
	add	a0, a0, a3
	.loc	0 331 13                        # source.c:331:13
	#APP
	vfmv.v.f	v2, fs1
	#NO_APP
	.loc	0 332 13                        # source.c:332:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 333 13                        # source.c:333:13
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 340 41                        # source.c:340:41
	flw	fa5, 0(a0)
.Lpcrel_hi13:
	auipc	a0, %pcrel_hi(.LCPI0_2)
	fld	fs5, %pcrel_lo(.Lpcrel_hi13)(a0)
	fcvt.d.s	fa5, fa5
	.loc	0 340 52 is_stmt 0              # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a0, fa0, fa0
	beqz	a0, .LBB0_42
.LBB0_22:                               #   in Loop: Header=BB0_11 Depth=1
	fdiv.s	fa4, fs2, fa0
	.loc	0 340 41                        # source.c:340:41
	add	a2, s4, a3
	flw	fa5, 1284(a2)
.Lpcrel_hi14:
	.loc	0 340 9                         # source.c:340:9
	auipc	a0, %pcrel_hi(bn_invstd)
	addi	s10, a0, %pcrel_lo(.Lpcrel_hi14)
	add	a0, s10, a3
	.loc	0 340 41                        # source.c:340:41
	fcvt.d.s	fa5, fa5
	.loc	0 340 52                        # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a1, fa0, fa0
	.loc	0 340 26                        # source.c:340:26
	fsw	fa4, 0(a0)
	.loc	0 340 33                        # source.c:340:33
	beqz	a1, .LBB0_43
.LBB0_23:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t3, 1
	.loc	0 340 41                        # source.c:340:41
	flw	fa5, 1288(a2)
	.loc	0 340 33                        # source.c:340:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 340 9                         # source.c:340:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 340 41                        # source.c:340:41
	fcvt.d.s	fa5, fa5
	.loc	0 340 52                        # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a1, fa0, fa0
	.loc	0 340 26                        # source.c:340:26
	fsw	fa4, 0(a0)
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	.loc	0 340 33                        # source.c:340:33
	beqz	a1, .LBB0_44
.LBB0_24:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t3, 2
	.loc	0 340 41                        # source.c:340:41
	flw	fa5, 1292(a2)
	.loc	0 340 33                        # source.c:340:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 340 9                         # source.c:340:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 340 41                        # source.c:340:41
	fcvt.d.s	fa5, fa5
	.loc	0 340 52                        # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a1, fa0, fa0
	.loc	0 340 26                        # source.c:340:26
	fsw	fa4, 0(a0)
	.loc	0 340 33                        # source.c:340:33
	beqz	a1, .LBB0_45
.LBB0_25:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t3, 3
	.loc	0 340 41                        # source.c:340:41
	flw	fa5, 1296(a2)
	.loc	0 340 33                        # source.c:340:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 340 9                         # source.c:340:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 340 41                        # source.c:340:41
	fcvt.d.s	fa5, fa5
	.loc	0 340 52                        # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a1, fa0, fa0
	.loc	0 340 26                        # source.c:340:26
	fsw	fa4, 0(a0)
	.loc	0 340 33                        # source.c:340:33
	beqz	a1, .LBB0_46
.LBB0_26:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t3, 4
	.loc	0 340 41                        # source.c:340:41
	flw	fa5, 1300(a2)
	.loc	0 340 33                        # source.c:340:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 340 9                         # source.c:340:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 340 41                        # source.c:340:41
	fcvt.d.s	fa5, fa5
	.loc	0 340 52                        # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a1, fa0, fa0
	.loc	0 340 26                        # source.c:340:26
	fsw	fa4, 0(a0)
	.loc	0 340 33                        # source.c:340:33
	beqz	a1, .LBB0_47
.LBB0_27:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t3, 5
	.loc	0 340 41                        # source.c:340:41
	flw	fa5, 1304(a2)
	.loc	0 340 33                        # source.c:340:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 340 9                         # source.c:340:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 340 41                        # source.c:340:41
	fcvt.d.s	fa5, fa5
	.loc	0 340 52                        # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a1, fa0, fa0
	.loc	0 340 26                        # source.c:340:26
	fsw	fa4, 0(a0)
	.loc	0 340 33                        # source.c:340:33
	beqz	a1, .LBB0_48
.LBB0_28:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t3, 6
	.loc	0 340 41                        # source.c:340:41
	flw	fa5, 1308(a2)
	.loc	0 340 33                        # source.c:340:33
	fdiv.s	fa4, fs2, fa0
	.loc	0 340 9                         # source.c:340:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 340 41                        # source.c:340:41
	fcvt.d.s	fa5, fa5
	.loc	0 340 52                        # source.c:340:52
	fadd.d	fa5, fa5, fs5
	.loc	0 340 41                        # source.c:340:41
	fcvt.s.d	fa5, fa5
	.loc	0 340 35                        # source.c:340:35
	fsqrt.s	fa0, fa5
	.loc	0 340 33                        # source.c:340:33
	feq.s	a1, fa0, fa0
	.loc	0 340 26                        # source.c:340:26
	fsw	fa4, 0(a0)
	.loc	0 340 33                        # source.c:340:33
	beqz	a1, .LBB0_49
.LBB0_29:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 0                           # source.c:0:0
	addi	a0, t3, 7
	.loc	0 340 33                        # source.c:340:33
	fdiv.s	fa5, fs2, fa0
	.loc	0 349 55 is_stmt 1              # source.c:349:55
	add	s11, s11, a7
	.loc	0 340 9                         # source.c:340:9
	slli	a0, a0, 2
	add	a0, a0, s10
	.loc	0 340 26 is_stmt 0              # source.c:340:26
	fsw	fa5, 0(a0)
	.loc	0 352 55 is_stmt 1              # source.c:352:55
	add	a0, s10, a7
	.loc	0 347 11                        # source.c:347:11
	#APP
	vsetivli	zero, 8, e32, m1, ta, ma
	#NO_APP
	.loc	0 349 13                        # source.c:349:13
	#APP
	vle32.v	v1, (s11)
	#NO_APP
	ld	a1, 120(sp)                     # 8-byte Folded Reload
	.loc	0 354 55                        # source.c:354:55
	add	a1, a1, a7
	.loc	0 364 55                        # source.c:364:55
	addi	a2, a6, 1536
	.loc	0 350 13                        # source.c:350:13
	#APP
	vle32.v	v2, (t1)
	#NO_APP
.Lpcrel_hi15:
	.loc	0 367 55                        # source.c:367:55
	auipc	a3, %pcrel_hi(.L_MergedGlobals.1)
	.loc	0 351 13                        # source.c:351:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 352 13                        # source.c:352:13
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	ld	a0, 280(sp)                     # 8-byte Folded Reload
	.loc	0 369 55                        # source.c:369:55
	add	a0, a0, a7
	.loc	0 353 13                        # source.c:353:13
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 354 13                        # source.c:354:13
	#APP
	vse32.v	v2, (a1)
	#NO_APP
	.loc	0 364 13                        # source.c:364:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
.Lpcrel_hi16:
	auipc	a2, %pcrel_hi(.LCPI0_3)
	.loc	0 367 55                        # source.c:367:55
	addi	a6, a3, %pcrel_lo(.Lpcrel_hi15)
	add	a3, a6, a7
	.loc	0 365 13                        # source.c:365:13
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	.loc	0 380 55                        # source.c:380:55
	addi	a1, a3, 256
	.loc	0 366 13                        # source.c:366:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 367 13                        # source.c:367:13
	#APP
	vle32.v	v1, (a3)
	#NO_APP
	.loc	0 368 13                        # source.c:368:13
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 369 13                        # source.c:369:13
	#APP
	vse32.v	v2, (a0)
	#NO_APP
	.loc	0 379 13                        # source.c:379:13
	#APP
	vfmv.v.f	v1, fs4
	#NO_APP
	.loc	0 380 13                        # source.c:380:13
	#APP
	vle32.v	v2, (a1)
	#NO_APP
	flw	fa5, %pcrel_lo(.Lpcrel_hi16)(a2)
	.loc	0 381 13                        # source.c:381:13
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 382 13                        # source.c:382:13
	#APP
	vfmv.v.f	v1, fs3
	#NO_APP
	.loc	0 383 13                        # source.c:383:13
	#APP
	vle32.v	v2, (a4)
	#NO_APP
	.loc	0 384 13                        # source.c:384:13
	#APP
	vfmv.v.f	v4, fa5
	#NO_APP
	.loc	0 385 13                        # source.c:385:13
	#APP
	vfmul.vv	v5, v2, v4
	#NO_APP
	.loc	0 386 13                        # source.c:386:13
	#APP
	vfmul.vv	v2, v1, v5
	#NO_APP
	.loc	0 387 13                        # source.c:387:13
	#APP
	vfadd.vv	v1, v3, v2
	#NO_APP
	.loc	0 388 13                        # source.c:388:13
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	.loc	0 396 11                        # source.c:396:11
	#APP
	vsetivli	zero, 15, e32, m1, ta, ma
	#NO_APP
	li	a0, 0
	ld	a3, 200(sp)                     # 8-byte Folded Reload
	ld	a4, 192(sp)                     # 8-byte Folded Reload
	li	a7, 32
	ld	s1, 184(sp)                     # 8-byte Folded Reload
	ld	s0, 176(sp)                     # 8-byte Folded Reload
	ld	a5, 168(sp)                     # 8-byte Folded Reload
.LBB0_30:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 404 17                        # source.c:404:17
	add	a1, a5, a0
	.loc	0 405 65                        # source.c:405:65
	add	a2, t0, a0
	.loc	0 404 17                        # source.c:404:17
	#APP
	vlse32.v	v1, (a1), s8
	#NO_APP
	.loc	0 405 65                        # source.c:405:65
	flw	fa5, 0(a2)
	.loc	0 407 65                        # source.c:407:65
	add	a1, a4, a0
	.loc	0 405 17                        # source.c:405:17
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 406 17                        # source.c:406:17
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 407 65                        # source.c:407:65
	flw	fa5, 0(a1)
	.loc	0 409 17                        # source.c:409:17
	add	a1, s0, a0
	.loc	0 407 17                        # source.c:407:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 408 17                        # source.c:408:17
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 409 17                        # source.c:409:17
	#APP
	vsse32.v	v2, (a1), s8
	#NO_APP
	.loc	0 410 65                        # source.c:410:65
	flw	fa5, 768(a2)
	.loc	0 412 65                        # source.c:412:65
	add	a1, a3, a0
	.loc	0 410 17                        # source.c:410:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 411 17                        # source.c:411:17
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 412 65                        # source.c:412:65
	flw	fa5, 0(a1)
	.loc	0 412 17 is_stmt 0              # source.c:412:17
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 413 17 is_stmt 1              # source.c:413:17
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 414 17                        # source.c:414:17
	add	a1, s1, a0
	#APP
	vsse32.v	v2, (a1), s8
	#NO_APP
	.loc	0 397 19                        # source.c:397:19
	addi	a0, a0, 4
	.loc	0 397 9 is_stmt 0               # source.c:397:9
	bne	a0, a7, .LBB0_30
# %bb.31:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 425 11 is_stmt 1              # source.c:425:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a7, 248(sp)                     # 8-byte Folded Reload
	ld	t0, 256(sp)                     # 8-byte Folded Reload
	ld	t1, 264(sp)                     # 8-byte Folded Reload
	mv	t2, t3
	ld	s0, 288(sp)                     # 8-byte Folded Reload
.LBB0_32:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_33 Depth 3
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	a0, t2, 2
	add	a4, s4, a0
	add	a5, s10, a0
	add	a0, a0, a6
	li	a1, 15
	mv	a2, a7
	mv	a3, t0
	mv	s1, t1
.LBB0_33:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_32 Depth=2
                                        # =>    This Inner Loop Header: Depth=3
	.loc	0 436 21 is_stmt 1              # source.c:436:21
	#APP
	vlse32.v	v1, (s1), s8
	#NO_APP
	.loc	0 437 69                        # source.c:437:69
	flw	fa5, 768(a4)
	.loc	0 437 21 is_stmt 0              # source.c:437:21
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 438 21 is_stmt 1              # source.c:438:21
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 439 69                        # source.c:439:69
	flw	fa5, 0(a5)
	.loc	0 439 21 is_stmt 0              # source.c:439:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 440 21 is_stmt 1              # source.c:440:21
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 441 21                        # source.c:441:21
	#APP
	vsse32.v	v2, (a3), s8
	#NO_APP
	.loc	0 442 69                        # source.c:442:69
	flw	fa5, 1536(a4)
	.loc	0 442 21 is_stmt 0              # source.c:442:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 443 21 is_stmt 1              # source.c:443:21
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 444 69                        # source.c:444:69
	flw	fa5, 0(a0)
	.loc	0 444 21 is_stmt 0              # source.c:444:21
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 445 21 is_stmt 1              # source.c:445:21
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 446 21                        # source.c:446:21
	#APP
	vsse32.v	v2, (a2), s8
	#NO_APP
	.loc	0 429 30                        # source.c:429:30
	add	s1, s1, s9
	add	a3, a3, s9
	addi	a1, a1, -1
	add	a2, a2, s9
	.loc	0 429 13 is_stmt 0              # source.c:429:13
	bnez	a1, .LBB0_33
# %bb.34:                               #   in Loop: Header=BB0_32 Depth=2
	.loc	0 426 40 is_stmt 1              # source.c:426:40
	addi	t2, t2, 1
	.loc	0 426 9 is_stmt 0               # source.c:426:9
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	bne	t2, s0, .LBB0_32
# %bb.35:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 460 11 is_stmt 1              # source.c:460:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	ld	a7, 224(sp)                     # 8-byte Folded Reload
	ld	t0, 232(sp)                     # 8-byte Folded Reload
	ld	t1, 240(sp)                     # 8-byte Folded Reload
	mv	t2, t3
.LBB0_36:                               #   Parent Loop BB0_11 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_37 Depth 3
                                        #         Child Loop BB0_38 Depth 4
	.loc	0 0 11 is_stmt 0                # source.c:0:11
	slli	t4, t2, 2
	add	t3, s10, t4
	add	a5, s4, t4
	add	a0, a6, t4
	li	ra, 63
	mv	t5, a7
	mv	t6, t0
	mv	s11, t1
.LBB0_37:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_38 Depth 4
	.loc	0 466 40 is_stmt 1              # source.c:466:40
	flw	fa5, 0(t3)
	.loc	0 466 28 is_stmt 0              # source.c:466:28
	addi	a1, ra, -62
	.loc	0 466 15                        # source.c:466:15
	add	a4, s10, t4
	slli	a1, a1, 8
	add	a4, a4, a1
	.loc	0 466 38                        # source.c:466:38
	fsw	fa5, 0(a4)
	li	a2, 16
	mv	a1, t5
	mv	s1, t6
	mv	a3, s11
.LBB0_38:                               #   Parent Loop BB0_11 Depth=1
                                        #     Parent Loop BB0_36 Depth=2
                                        #       Parent Loop BB0_37 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 475 25 is_stmt 1              # source.c:475:25
	#APP
	vlse32.v	v1, (a3), s8
	#NO_APP
	.loc	0 476 73                        # source.c:476:73
	flw	fa5, 768(a5)
	.loc	0 476 25 is_stmt 0              # source.c:476:25
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 477 25 is_stmt 1              # source.c:477:25
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 478 73                        # source.c:478:73
	flw	fa5, 0(a4)
	.loc	0 478 25 is_stmt 0              # source.c:478:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 479 25 is_stmt 1              # source.c:479:25
	#APP
	vfmul.vv	v2, v3, v1
	#NO_APP
	.loc	0 480 25                        # source.c:480:25
	#APP
	vsse32.v	v2, (s1), s8
	#NO_APP
	.loc	0 481 73                        # source.c:481:73
	flw	fa5, 1536(a5)
	.loc	0 481 25 is_stmt 0              # source.c:481:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 482 25 is_stmt 1              # source.c:482:25
	#APP
	vfmul.vv	v3, v1, v2
	#NO_APP
	.loc	0 483 73                        # source.c:483:73
	flw	fa5, 0(a0)
	.loc	0 483 25 is_stmt 0              # source.c:483:25
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 484 25 is_stmt 1              # source.c:484:25
	#APP
	vfadd.vv	v2, v3, v1
	#NO_APP
	.loc	0 485 25                        # source.c:485:25
	#APP
	vsse32.v	v2, (a1), s8
	#NO_APP
	.loc	0 468 34                        # source.c:468:34
	add	a3, a3, s9
	add	s1, s1, s9
	addi	a2, a2, -1
	add	a1, a1, s9
	.loc	0 468 17 is_stmt 0              # source.c:468:17
	bnez	a2, .LBB0_38
# %bb.39:                               #   in Loop: Header=BB0_37 Depth=3
	.loc	0 464 39 is_stmt 1              # source.c:464:39
	addi	ra, ra, 1
	.loc	0 464 13 is_stmt 0              # source.c:464:13
	add	s11, s11, s6
	add	t6, t6, s6
	add	t5, t5, s6
	bne	ra, s7, .LBB0_37
# %bb.40:                               #   in Loop: Header=BB0_36 Depth=2
	.loc	0 461 40 is_stmt 1              # source.c:461:40
	addi	t2, t2, 1
	.loc	0 461 9 is_stmt 0               # source.c:461:9
	addi	t1, t1, 4
	addi	t0, t0, 4
	addi	a7, a7, 4
	bne	t2, s0, .LBB0_36
# %bb.41:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 0 9                           # source.c:0:9
	ld	t3, 152(sp)                     # 8-byte Folded Reload
	.loc	0 206 29 is_stmt 1              # source.c:206:29
	addi	t3, t3, 1
	ld	t4, 208(sp)                     # 8-byte Folded Reload
	.loc	0 206 5 is_stmt 0               # source.c:206:5
	addi	t4, t4, 8
	addi	s0, s0, 8
	sd	s0, 288(sp)                     # 8-byte Folded Spill
	ld	t2, 160(sp)                     # 8-byte Folded Reload
	addi	t2, t2, 32
	ld	a0, 272(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 272(sp)                     # 8-byte Folded Spill
	ld	a2, 184(sp)                     # 8-byte Folded Reload
	addi	a2, a2, 32
	ld	t0, 200(sp)                     # 8-byte Folded Reload
	addi	t0, t0, 32
	ld	s1, 176(sp)                     # 8-byte Folded Reload
	addi	s1, s1, 32
	ld	t1, 192(sp)                     # 8-byte Folded Reload
	addi	t1, t1, 32
	ld	t6, 216(sp)                     # 8-byte Folded Reload
	addi	t6, t6, 32
	ld	a3, 168(sp)                     # 8-byte Folded Reload
	addi	a3, a3, 32
	ld	a0, 264(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 264(sp)                     # 8-byte Folded Spill
	ld	a0, 256(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 256(sp)                     # 8-byte Folded Spill
	ld	a0, 248(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 248(sp)                     # 8-byte Folded Spill
	ld	a0, 240(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 240(sp)                     # 8-byte Folded Spill
	ld	a0, 232(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 232(sp)                     # 8-byte Folded Spill
	ld	a0, 224(sp)                     # 8-byte Folded Reload
	addi	a0, a0, 32
	sd	a0, 224(sp)                     # 8-byte Folded Spill
	ld	a5, 280(sp)                     # 8-byte Folded Reload
	li	a0, 8
	lui	t5, 2
	lui	s10, 3
	lui	ra, 4
	lui	s0, 5
	lui	a1, 6
	lui	a4, 7
	bne	t3, a0, .LBB0_11
	j	.LBB0_50
.LBB0_42:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33 is_stmt 1              # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	mv	s0, a7
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	mv	s10, t1
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a3, 136(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp1:
	.loc	0 0 33 is_stmt 0                # source.c:0:33
	ld	a3, 136(sp)                     # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	mv	t1, s10
	ld	a6, 112(sp)                     # 8-byte Folded Reload
	mv	a7, s0
	mv	t3, s1
	j	.LBB0_22
.LBB0_43:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33                        # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	mv	s0, a7
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	sd	t1, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp2:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	ld	a6, 112(sp)                     # 8-byte Folded Reload
	mv	a7, s0
	mv	t3, s1
	j	.LBB0_23
.LBB0_44:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33                        # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	mv	s0, a7
	sd	a6, 112(sp)                     # 8-byte Folded Spill
	sd	t1, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp3:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	ld	a6, 112(sp)                     # 8-byte Folded Reload
	mv	a7, s0
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	mv	t3, s1
	j	.LBB0_24
.LBB0_45:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33                        # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	mv	s0, a6
	sd	t1, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp4:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	mv	a6, s0
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	mv	t3, s1
	j	.LBB0_25
.LBB0_46:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33                        # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	mv	s0, a6
	sd	t1, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp5:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	mv	a6, s0
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	mv	t3, s1
	j	.LBB0_26
.LBB0_47:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33                        # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	mv	s0, a6
	sd	t1, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp6:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	mv	a6, s0
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	mv	t3, s1
	j	.LBB0_27
.LBB0_48:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33                        # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	mv	s0, a6
	sd	t1, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	sd	a2, 128(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp7:
	.loc	0 0 33                          # source.c:0:33
	ld	a2, 128(sp)                     # 8-byte Folded Reload
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	mv	a6, s0
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	mv	t3, s1
	j	.LBB0_28
.LBB0_49:                               #   in Loop: Header=BB0_11 Depth=1
	.loc	0 340 33                        # source.c:340:33
	fmv.s	fa0, fa5
	mv	s1, t3
	sd	a7, 112(sp)                     # 8-byte Folded Spill
	mv	s0, a6
	sd	t1, 136(sp)                     # 8-byte Folded Spill
	sd	a4, 144(sp)                     # 8-byte Folded Spill
	call	sqrtf
.Ltmp8:
	.loc	0 0 33                          # source.c:0:33
	ld	a4, 144(sp)                     # 8-byte Folded Reload
	ld	t1, 136(sp)                     # 8-byte Folded Reload
	mv	a6, s0
	ld	a7, 112(sp)                     # 8-byte Folded Reload
	ld	t0, 216(sp)                     # 8-byte Folded Reload
	mv	t3, s1
	j	.LBB0_29
.LBB0_50:
	li	a0, 0
	lui	a1, 1
	.loc	0 530 9 is_stmt 1               # source.c:530:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi17:
	auipc	s0, %pcrel_hi(P)
.Lpcrel_hi18:
	auipc	s1, %pcrel_hi(PoolIdx)
	li	t1, 2
	li	a2, 1
	li	a3, 3
	li	a4, 48
	li	s7, 8
	lui	t3, 2
	li	t5, 4
	add	a6, a5, a1
	addi	a7, s0, %pcrel_lo(.Lpcrel_hi17)
	addi	t0, s1, %pcrel_lo(.Lpcrel_hi18)
	li	t4, 0
.LBB0_51:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_52 Depth 2
                                        #       Child Loop BB0_53 Depth 3
                                        #         Child Loop BB0_54 Depth 4
	.loc	0 0 9 is_stmt 0                 # source.c:0:9
	li	s2, 0
	mv	s3, t0
	mv	s4, a7
	sd	a6, 288(sp)                     # 8-byte Folded Spill
	sd	a5, 280(sp)                     # 8-byte Folded Spill
	mv	t6, a5
.LBB0_52:                               #   Parent Loop BB0_51 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_53 Depth 3
                                        #         Child Loop BB0_54 Depth 4
	li	s8, 0
	mv	s9, s3
	mv	s10, s4
	mv	s5, a6
	mv	s6, t6
.LBB0_53:                               #   Parent Loop BB0_51 Depth=1
                                        #     Parent Loop BB0_52 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_54 Depth 4
	li	a5, -16
	mv	s1, s9
	mv	s0, s10
	mv	s11, s5
	mv	ra, s6
.LBB0_54:                               #   Parent Loop BB0_51 Depth=1
                                        #     Parent Loop BB0_52 Depth=2
                                        #       Parent Loop BB0_53 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 550 31 is_stmt 1              # source.c:550:31
	#APP
	vle32.v	v1, (ra)
	#NO_APP
	.loc	0 554 31                        # source.c:554:31
	addi	t2, ra, 256
	.loc	0 551 31                        # source.c:551:31
	#APP
	vle32.v	v2, (s11)
	#NO_APP
	.loc	0 552 31                        # source.c:552:31
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 553 31                        # source.c:553:31
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 554 31                        # source.c:554:31
	#APP
	vle32.v	v4, (t2)
	#NO_APP
	.loc	0 555 31                        # source.c:555:31
	addi	a1, s11, 256
	.loc	0 545 36                        # source.c:545:36
	addi	a5, a5, 16
	.loc	0 555 31                        # source.c:555:31
	#APP
	vle32.v	v5, (a1)
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 557 31                        # source.c:557:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 559 31                        # source.c:559:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 560 31                        # source.c:560:31
	#APP
	vse32.v	v7, (s0)
	#NO_APP
	.loc	0 561 31                        # source.c:561:31
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 562 31                        # source.c:562:31
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 563 31                        # source.c:563:31
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 564 31                        # source.c:564:31
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 565 31                        # source.c:565:31
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 567 31                        # source.c:567:31
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 568 31                        # source.c:568:31
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 569 31                        # source.c:569:31
	#APP
	vmv.v.x	v2, t1
	#NO_APP
	.loc	0 570 31                        # source.c:570:31
	#APP
	vmv.v.x	v3, a2
	#NO_APP
	.loc	0 571 31                        # source.c:571:31
	#APP
	vmv.v.x	v4, a3
	#NO_APP
	.loc	0 572 31                        # source.c:572:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 573 31                        # source.c:573:31
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vse32.v	v2, (s1)
	#NO_APP
	.loc	0 545 36                        # source.c:545:36
	addi	ra, ra, 64
	addi	s11, s11, 64
	addi	s0, s0, 64
	addi	s1, s1, 64
	.loc	0 545 25 is_stmt 0              # source.c:545:25
	bltu	a5, a4, .LBB0_54
# %bb.55:                               #   in Loop: Header=BB0_53 Depth=3
	.loc	0 540 46 is_stmt 1              # source.c:540:46
	addi	s8, s8, 1
	.loc	0 540 19 is_stmt 0              # source.c:540:19
	addi	s6, s6, 512
	addi	s5, s5, 512
	addi	s10, s10, 256
	addi	s9, s9, 256
	bne	s8, s7, .LBB0_53
# %bb.56:                               #   in Loop: Header=BB0_52 Depth=2
	.loc	0 537 60 is_stmt 1              # source.c:537:60
	addi	s2, s2, 1
	.loc	0 537 15 is_stmt 0              # source.c:537:15
	add	t6, t6, t3
	add	a6, a6, t3
	slli	a1, a2, 11
	add	s4, s4, a1
	add	s3, s3, a1
	bne	s2, t5, .LBB0_52
# %bb.57:                               #   in Loop: Header=BB0_51 Depth=1
	.loc	0 534 36 is_stmt 1              # source.c:534:36
	addi	t4, t4, 1
	ld	a5, 280(sp)                     # 8-byte Folded Reload
	lui	a1, 16
	.loc	0 534 11 is_stmt 0              # source.c:534:11
	add	a5, a5, a1
	ld	a6, 288(sp)                     # 8-byte Folded Reload
	add	a6, a6, a1
	lui	a1, 4
	add	a7, a7, a1
	add	t0, t0, a1
	li	a1, 32
	bne	t4, a1, .LBB0_51
# %bb.58:
	.loc	0 0 11                          # source.c:0:11
	li	a0, 0
.Lpcrel_hi19:
	auipc	a1, %pcrel_hi(PoolIdx)
	lui	t6, 2
.Lpcrel_hi20:
	auipc	s1, %pcrel_hi(P)
.Lpcrel_hi21:
	auipc	s0, %pcrel_hi(Y)
	lui	t2, 8
	lui	a6, 9
	li	t3, 2
	li	a3, 1
	li	a4, 3
	li	a5, 48
	li	s7, 8
	addi	a2, a1, %pcrel_lo(.Lpcrel_hi19)
	addi	a1, s1, %pcrel_lo(.Lpcrel_hi20)
	addi	t4, s0, %pcrel_lo(.Lpcrel_hi21)
	addiw	s1, a6, 256
	add	t0, a2, t6
	add	a6, a1, t6
	add	t2, t2, t4
	add	t4, t4, s1
	li	t5, 0
.LBB0_59:                               # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_60 Depth 2
                                        #       Child Loop BB0_61 Depth 3
                                        #         Child Loop BB0_62 Depth 4
	li	s2, 4
	mv	s3, t2
	mv	s4, t4
	mv	t1, a6
	sd	t0, 288(sp)                     # 8-byte Folded Spill
.LBB0_60:                               #   Parent Loop BB0_59 Depth=1
                                        # =>  This Loop Header: Depth=2
                                        #       Child Loop BB0_61 Depth 3
                                        #         Child Loop BB0_62 Depth 4
	li	s8, 0
	mv	s9, s3
	mv	s10, s4
	mv	s5, t1
	mv	s6, t0
.LBB0_61:                               #   Parent Loop BB0_59 Depth=1
                                        #     Parent Loop BB0_60 Depth=2
                                        # =>    This Loop Header: Depth=3
                                        #         Child Loop BB0_62 Depth 4
	li	s1, -16
	mv	a1, s9
	mv	s0, s10
	mv	s11, s5
	mv	ra, s6
.LBB0_62:                               #   Parent Loop BB0_59 Depth=1
                                        #     Parent Loop BB0_60 Depth=2
                                        #       Parent Loop BB0_61 Depth=3
                                        # =>      This Inner Loop Header: Depth=4
	.loc	0 550 31 is_stmt 1              # source.c:550:31
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 551 31                        # source.c:551:31
	addi	a7, s0, -256
	#APP
	vle32.v	v2, (a7)
	#NO_APP
	.loc	0 554 31                        # source.c:554:31
	addi	a2, a1, 256
	.loc	0 545 36                        # source.c:545:36
	addi	s1, s1, 16
	.loc	0 552 31                        # source.c:552:31
	#APP
	vmfle.vv	v31, v2, v1
	#NO_APP
	.loc	0 553 31                        # source.c:553:31
	#APP
	vmmv.m	v0, v31
	vmerge.vvm	v3, v2, v1, v0
	#NO_APP
	.loc	0 554 31                        # source.c:554:31
	#APP
	vle32.v	v4, (a2)
	#NO_APP
	.loc	0 555 31                        # source.c:555:31
	#APP
	vle32.v	v5, (s0)
	#NO_APP
	.loc	0 556 31                        # source.c:556:31
	#APP
	vmfle.vv	v30, v5, v4
	#NO_APP
	.loc	0 557 31                        # source.c:557:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v6, v5, v4, v0
	#NO_APP
	.loc	0 558 31                        # source.c:558:31
	#APP
	vmfle.vv	v29, v6, v3
	#NO_APP
	.loc	0 559 31                        # source.c:559:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v7, v6, v3, v0
	#NO_APP
	.loc	0 560 31                        # source.c:560:31
	#APP
	vse32.v	v7, (s11)
	#NO_APP
	.loc	0 561 31                        # source.c:561:31
	#APP
	vmfle.vv	v29, v4, v1
	#NO_APP
	.loc	0 562 31                        # source.c:562:31
	#APP
	vmand.mm	v28, v31, v29
	#NO_APP
	.loc	0 563 31                        # source.c:563:31
	#APP
	vmfle.vv	v31, v5, v1
	#NO_APP
	.loc	0 564 31                        # source.c:564:31
	#APP
	vmand.mm	v29, v28, v31
	#NO_APP
	.loc	0 565 31                        # source.c:565:31
	#APP
	vmv.v.x	v1, a0
	#NO_APP
	.loc	0 566 31                        # source.c:566:31
	#APP
	vmfle.vv	v31, v4, v2
	#NO_APP
	.loc	0 567 31                        # source.c:567:31
	#APP
	vmfle.vv	v28, v5, v2
	#NO_APP
	.loc	0 568 31                        # source.c:568:31
	#APP
	vmand.mm	v27, v31, v28
	#NO_APP
	.loc	0 569 31                        # source.c:569:31
	#APP
	vmv.v.x	v2, t3
	#NO_APP
	.loc	0 570 31                        # source.c:570:31
	#APP
	vmv.v.x	v3, a3
	#NO_APP
	.loc	0 571 31                        # source.c:571:31
	#APP
	vmv.v.x	v4, a4
	#NO_APP
	.loc	0 572 31                        # source.c:572:31
	#APP
	vmmv.m	v0, v30
	vmerge.vvm	v5, v4, v3, v0
	#NO_APP
	.loc	0 573 31                        # source.c:573:31
	#APP
	vmmv.m	v0, v27
	vmerge.vvm	v3, v5, v2, v0
	#NO_APP
	.loc	0 574 31                        # source.c:574:31
	#APP
	vmmv.m	v0, v29
	vmerge.vvm	v2, v3, v1, v0
	#NO_APP
	.loc	0 575 31                        # source.c:575:31
	#APP
	vse32.v	v2, (ra)
	#NO_APP
	.loc	0 545 36                        # source.c:545:36
	addi	ra, ra, 64
	addi	s11, s11, 64
	addi	s0, s0, 64
	addi	a1, a1, 64
	.loc	0 545 25 is_stmt 0              # source.c:545:25
	bltu	s1, a5, .LBB0_62
# %bb.63:                               #   in Loop: Header=BB0_61 Depth=3
	.loc	0 540 46 is_stmt 1              # source.c:540:46
	addi	s8, s8, 1
	.loc	0 540 19 is_stmt 0              # source.c:540:19
	addi	s6, s6, 256
	addi	s5, s5, 256
	addi	s10, s10, 512
	addi	s9, s9, 512
	bne	s8, s7, .LBB0_61
# %bb.64:                               #   in Loop: Header=BB0_60 Depth=2
	.loc	0 537 60 is_stmt 1              # source.c:537:60
	addi	s2, s2, 1
	slli	a1, a3, 11
	.loc	0 537 15 is_stmt 0              # source.c:537:15
	add	s4, s4, t6
	add	t0, t0, a1
	add	t1, t1, a1
	add	s3, s3, t6
	bne	s2, s7, .LBB0_60
# %bb.65:                               #   in Loop: Header=BB0_59 Depth=1
	.loc	0 534 36 is_stmt 1              # source.c:534:36
	addi	t5, t5, 1
	lui	a1, 4
	ld	t0, 288(sp)                     # 8-byte Folded Reload
	.loc	0 534 11 is_stmt 0              # source.c:534:11
	add	t0, t0, a1
	add	a6, a6, a1
	lui	a1, 16
	add	t4, t4, a1
	add	t2, t2, a1
	li	a1, 32
	bne	t5, a1, .LBB0_59
# %bb.66:
	.loc	0 595 1 epilogue_begin is_stmt 1 # source.c:595:1
	ld	ra, 440(sp)                     # 8-byte Folded Reload
	ld	s0, 432(sp)                     # 8-byte Folded Reload
	ld	s1, 424(sp)                     # 8-byte Folded Reload
	ld	s2, 416(sp)                     # 8-byte Folded Reload
	ld	s3, 408(sp)                     # 8-byte Folded Reload
	ld	s4, 400(sp)                     # 8-byte Folded Reload
	ld	s5, 392(sp)                     # 8-byte Folded Reload
	ld	s6, 384(sp)                     # 8-byte Folded Reload
	ld	s7, 376(sp)                     # 8-byte Folded Reload
	ld	s8, 368(sp)                     # 8-byte Folded Reload
	ld	s9, 360(sp)                     # 8-byte Folded Reload
	ld	s10, 352(sp)                    # 8-byte Folded Reload
	ld	s11, 344(sp)                    # 8-byte Folded Reload
	fld	fs0, 336(sp)                    # 8-byte Folded Reload
	fld	fs1, 328(sp)                    # 8-byte Folded Reload
	fld	fs2, 320(sp)                    # 8-byte Folded Reload
	fld	fs3, 312(sp)                    # 8-byte Folded Reload
	fld	fs4, 304(sp)                    # 8-byte Folded Reload
	fld	fs5, 296(sp)                    # 8-byte Folded Reload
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
	.cfi_restore fs0
	.cfi_restore fs1
	.cfi_restore fs2
	.cfi_restore fs3
	.cfi_restore fs4
	.cfi_restore fs5
	addi	sp, sp, 448
	.cfi_def_cfa_offset 0
	ret
.Ltmp9:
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

	.type	P,@object                       # @P
	.section	.bss.P,"aw",@nobits
	.globl	P
	.p2align	2, 0x0
P:
	.zero	524288
	.size	P, 524288

	.type	PoolIdx,@object                 # @PoolIdx
	.section	.bss.PoolIdx,"aw",@nobits
	.globl	PoolIdx
	.p2align	2, 0x0
PoolIdx:
	.zero	524288
	.size	PoolIdx, 524288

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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/fusion/four_variants_20261116/validation_simple_placement/NHWC_H3_simple" # string offset=114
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
	.addrsig_sym P
	.addrsig_sym PoolIdx
	.addrsig_sym .L_MergedGlobals
	.addrsig_sym .L_MergedGlobals.1
	.section	.debug_line,"",@progbits
.Lline_table_start0:
