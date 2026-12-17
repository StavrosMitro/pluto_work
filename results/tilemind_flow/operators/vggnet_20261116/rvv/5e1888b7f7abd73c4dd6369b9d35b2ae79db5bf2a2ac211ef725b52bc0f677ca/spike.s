	.attribute	4, 16
	.attribute	5, "rv64i2p1_m2p0_a2p1_f2p2_d2p2_c2p0_v1p0_zicsr2p0_zifencei2p0_zmmul1p0_zaamo1p0_zalrsc1p0_zfh1p0_zfhmin1p0_zve32f1p0_zve32x1p0_zve64d1p0_zve64f1p0_zve64x1p0_zvfh1p0_zvfhmin1p0_zvl128b1p0_zvl32b1p0_zvl64b1p0"
	.file	"source.c"
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function kernel
.LCPI0_0:
	.word	0x42b0c0a5                      # float 88.3762589
.LCPI0_1:
	.word	0xc2b0c0a5                      # float -88.3762589
.LCPI0_2:
	.word	0x3fb8aa3b                      # float 1.44269502
.LCPI0_3:
	.word	0xb95e8083                      # float -2.12194442E-4
.LCPI0_4:
	.word	0x39506967                      # float 1.98756912E-4
.LCPI0_5:
	.word	0x3ab743ce                      # float 0.00139819994
.LCPI0_6:
	.word	0x3c088908                      # float 0.00833345205
.LCPI0_7:
	.word	0x3d2aa9c1                      # float 0.0416657962
.LCPI0_8:
	.word	0x3e2aaaaa                      # float 0.166666657
	.section	.text.kernel,"ax",@progbits
	.globl	kernel
	.p2align	1
	.type	kernel,@function
kernel:                                 # @kernel
.Lfunc_begin0:
	.file	0 "/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/5e1888b7f7abd73c4dd6369b9d35b2ae79db5bf2a2ac211ef725b52bc0f677ca" "source.c" md5 0x09746553d845f2c21f361fd3e2b17f3f
	.cfi_sections .debug_frame
	.cfi_startproc
# %bb.0:
	.loc	0 32 9 prologue_end             # source.c:32:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
.Lpcrel_hi0:
	.loc	0 37 11                         # source.c:37:11
	auipc	a0, %pcrel_hi(I)
	li	a1, 400
.Lpcrel_hi1:
	.loc	0 38 11                         # source.c:38:11
	auipc	a2, %pcrel_hi(.L_MergedGlobals)
	li	a3, 25
	.loc	0 37 11                         # source.c:37:11
	addi	a6, a0, %pcrel_lo(.Lpcrel_hi0)
	.loc	0 38 11                         # source.c:38:11
	addi	a0, a2, %pcrel_lo(.Lpcrel_hi1)
	slli	a3, a3, 8
	.loc	0 37 11                         # source.c:37:11
	#APP
	vlse32.v	v1, (a6), a1
	#NO_APP
	add	a3, a3, a6
	.loc	0 38 11                         # source.c:38:11
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 37 11                         # source.c:37:11
	#APP
	vlse32.v	v1, (a3), a1
	#NO_APP
	.loc	0 38 11                         # source.c:38:11
	addi	a1, a0, 64
	#APP
	vse32.v	v1, (a1)
	#NO_APP
	addi	a1, a6, 388
	li	a2, 3
	addi	a3, a0, 128
.LBB0_1:                                # =>This Inner Loop Header: Depth=1
	.loc	0 57 7                          # source.c:57:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 58 48                         # source.c:58:48
	flw	fa5, 0(a0)
	.loc	0 66 15                         # source.c:66:15
	addi	a4, a1, -384
	.loc	0 58 7                          # source.c:58:7
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 66 15                         # source.c:66:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a1, -320
	.loc	0 67 15                         # source.c:67:15
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 66 15                         # source.c:66:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a1, -256
	.loc	0 67 15                         # source.c:67:15
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 66 15                         # source.c:66:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a1, -192
	.loc	0 67 15                         # source.c:67:15
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 66 15                         # source.c:66:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a1, -128
	.loc	0 67 15                         # source.c:67:15
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 66 15                         # source.c:66:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a1, -64
	.loc	0 67 15                         # source.c:67:15
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 66 15                         # source.c:66:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 67 15                         # source.c:67:15
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 75 11                         # source.c:75:11
	#APP
	vsetvli	a4, a2, e32, m1, ta, ma
	#NO_APP
	.loc	0 77 13                         # source.c:77:13
	#APP
	vle32.v	v1, (a1)
	#NO_APP
	.loc	0 78 13                         # source.c:78:13
	#APP
	vfredmax.vs	v31, v1, v31
	#NO_APP
	.loc	0 83 7                          # source.c:83:7
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a0)
	.loc	0 54 19                         # source.c:54:19
	addi	a0, a0, 4
	addi	a1, a1, 400
	.loc	0 54 3 is_stmt 0                # source.c:54:3
	bne	a0, a3, .LBB0_1
# %bb.2:
	.loc	0 0 3                           # source.c:0:3
	li	t4, 0
.Lpcrel_hi2:
	auipc	t1, %pcrel_hi(E)
.Lpcrel_hi3:
	auipc	t2, %pcrel_hi(.L_MergedGlobals)
.Lpcrel_hi4:
	auipc	a2, %pcrel_hi(.LCPI0_0)
.Lpcrel_hi5:
	auipc	a3, %pcrel_hi(.LCPI0_1)
.Lpcrel_hi6:
	auipc	a4, %pcrel_hi(.LCPI0_2)
	lui	t0, 260096
	lui	a7, 258840
.Lpcrel_hi7:
	auipc	a5, %pcrel_hi(.LCPI0_3)
.Lpcrel_hi8:
	auipc	t5, %pcrel_hi(.LCPI0_4)
	flw	fa5, %pcrel_lo(.Lpcrel_hi4)(a2)
.Lpcrel_hi9:
	auipc	a2, %pcrel_hi(.LCPI0_5)
	flw	fa4, %pcrel_lo(.Lpcrel_hi5)(a3)
.Lpcrel_hi10:
	auipc	a1, %pcrel_hi(.LCPI0_6)
	flw	fa3, %pcrel_lo(.Lpcrel_hi6)(a4)
.Lpcrel_hi11:
	auipc	a4, %pcrel_hi(.LCPI0_7)
	fmv.w.x	fa2, t0
.Lpcrel_hi12:
	auipc	a0, %pcrel_hi(.LCPI0_8)
	fmv.w.x	fa1, a7
	lui	a7, 258048
	flw	fa0, %pcrel_lo(.Lpcrel_hi7)(a5)
	li	a3, 127
	addi	t3, t1, %pcrel_lo(.Lpcrel_hi2)
	addi	t2, t2, %pcrel_lo(.Lpcrel_hi3)
	flw	ft0, %pcrel_lo(.Lpcrel_hi8)(t5)
	flw	ft1, %pcrel_lo(.Lpcrel_hi9)(a2)
	flw	ft2, %pcrel_lo(.Lpcrel_hi10)(a1)
	flw	ft3, %pcrel_lo(.Lpcrel_hi11)(a4)
	flw	ft4, %pcrel_lo(.Lpcrel_hi12)(a0)
	fmv.w.x	ft5, a7
	li	a5, 100
	li	a7, 4
	li	t0, 400
	li	t1, 32
	mv	t5, t3
	mv	t6, a6
.LBB0_3:                                # =>This Loop Header: Depth=1
                                        #     Child Loop BB0_4 Depth 2
	.loc	0 93 11 is_stmt 1               # source.c:93:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	slli	a0, t4, 2
	add	a0, a0, t2
	li	a1, 12
	mv	a4, t5
	mv	a2, t6
.LBB0_4:                                #   Parent Loop BB0_3 Depth=1
                                        # =>  This Inner Loop Header: Depth=2
	.loc	0 98 13                         # source.c:98:13
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 99 61                         # source.c:99:61
	flw	ft6, 0(a0)
	.loc	0 99 13 is_stmt 0               # source.c:99:13
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 100 13 is_stmt 1              # source.c:100:13
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 101 13                        # source.c:101:13
	#APP
	vfmin.vf	v2, v3, fa5
	vfmax.vf	v2, v2, fa4
	vfmul.vf	v4, v2, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v2, v2, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v2, v2, v5
	vfmul.vv	v6, v2, v2
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v2
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v1, v7, v8
	#NO_APP
	.loc	0 102 13                        # source.c:102:13
	#APP
	vse32.v	v1, (a4)
	#NO_APP
	.loc	0 94 26                         # source.c:94:26
	addi	a2, a2, 64
	addi	a1, a1, 16
	addi	a4, a4, 64
	.loc	0 94 9 is_stmt 0                # source.c:94:9
	bltu	a1, a5, .LBB0_4
# %bb.5:                                #   in Loop: Header=BB0_3 Depth=1
	.loc	0 110 9 is_stmt 1               # source.c:110:9
	#APP
	vsetvli	a1, a7, e32, m1, ta, ma
	#NO_APP
	.loc	0 112 53                        # source.c:112:53
	mul	a1, t4, t0
	add	a2, a6, a1
	addi	a2, a2, 384
	.loc	0 112 11 is_stmt 0              # source.c:112:11
	#APP
	vle32.v	v1, (a2)
	#NO_APP
	.loc	0 113 59 is_stmt 1              # source.c:113:59
	flw	ft6, 0(a0)
	.loc	0 116 53                        # source.c:116:53
	add	a1, a1, t3
	.loc	0 113 11                        # source.c:113:11
	#APP
	vfmv.v.f	v2, ft6
	#NO_APP
	.loc	0 114 11                        # source.c:114:11
	#APP
	vfsub.vv	v3, v1, v2
	#NO_APP
	.loc	0 115 11                        # source.c:115:11
	#APP
	vfmin.vf	v2, v3, fa5
	vfmax.vf	v2, v2, fa4
	vfmul.vf	v4, v2, fa3
	vfadd.vf	v4, v4, ft5
	vfcvt.rtz.x.f.v	v8, v4
	vfcvt.f.x.v	v5, v8
	vmflt.vv	v0, v4, v5
	vfsub.vf	v6, v5, fa2
	vmerge.vvm	v4, v5, v6, v0
	vfmul.vf	v5, v4, fa1
	vfsub.vv	v2, v2, v5
	vfmul.vf	v5, v4, fa0
	vfsub.vv	v2, v2, v5
	vfmul.vv	v6, v2, v2
	vfmv.v.f	v7, ft0
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft1
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft2
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft3
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft4
	vfmul.vv	v7, v7, v2
	vfadd.vf	v7, v7, ft5
	vfmul.vv	v7, v7, v6
	vfadd.vv	v7, v7, v2
	vfadd.vf	v7, v7, fa2
	vfcvt.rtz.x.f.v	v8, v4
	vadd.vx	v8, v8, a3
	vsll.vi	v8, v8, 23
	vfmul.vv	v1, v7, v8
	#NO_APP
	.loc	0 116 53                        # source.c:116:53
	addi	a0, a1, 384
	.loc	0 116 11 is_stmt 0              # source.c:116:11
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	.loc	0 87 28 is_stmt 1               # source.c:87:28
	addi	t4, t4, 1
	.loc	0 87 3 is_stmt 0                # source.c:87:3
	addi	t6, t6, 400
	addi	t5, t5, 400
	bne	t4, t1, .LBB0_3
# %bb.6:
	.loc	0 127 9 is_stmt 1               # source.c:127:9
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	fmv.w.x	fa5, zero
	.loc	0 133 11                        # source.c:133:11
	addi	a3, t2, 128
	addi	a0, t2, 192
.Lpcrel_hi13:
	auipc	a1, %pcrel_hi(E)
	.loc	0 132 11                        # source.c:132:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 133 11                        # source.c:133:11
	#APP
	vse32.v	v1, (a3)
	#NO_APP
	.loc	0 132 11                        # source.c:132:11
	#APP
	vfmv.v.f	v1, fa5
	#NO_APP
	.loc	0 133 11                        # source.c:133:11
	#APP
	vse32.v	v1, (a0)
	#NO_APP
	addi	a7, a1, %pcrel_lo(.Lpcrel_hi13)
	addi	a0, a7, 384
	li	a2, 4
	addi	a1, t2, 256
.LBB0_7:                                # =>This Inner Loop Header: Depth=1
	.loc	0 152 7                         # source.c:152:7
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 153 48                        # source.c:153:48
	flw	fa5, 0(a3)
	.loc	0 161 15                        # source.c:161:15
	addi	a4, a0, -384
	.loc	0 153 7                         # source.c:153:7
	#APP
	vfmv.s.f	v31, fa5
	#NO_APP
	.loc	0 161 15                        # source.c:161:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, -320
	.loc	0 162 15                        # source.c:162:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 161 15                        # source.c:161:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, -256
	.loc	0 162 15                        # source.c:162:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 161 15                        # source.c:161:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, -192
	.loc	0 162 15                        # source.c:162:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 161 15                        # source.c:161:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, -128
	.loc	0 162 15                        # source.c:162:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 161 15                        # source.c:161:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	addi	a4, a0, -64
	.loc	0 162 15                        # source.c:162:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 161 15                        # source.c:161:15
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 162 15                        # source.c:162:15
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 170 11                        # source.c:170:11
	#APP
	vsetvli	a4, a2, e32, m1, ta, ma
	#NO_APP
	.loc	0 172 13                        # source.c:172:13
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 173 13                        # source.c:173:13
	#APP
	vfredosum.vs	v31, v1, v31
	#NO_APP
	.loc	0 178 7                         # source.c:178:7
	#APP
	vfmv.f.s	fa5, v31
	#NO_APP
	fsw	fa5, 0(a3)
	.loc	0 149 19                        # source.c:149:19
	addi	a3, a3, 4
	addi	a0, a0, 400
	.loc	0 149 3 is_stmt 0               # source.c:149:3
	bne	a3, a1, .LBB0_7
# %bb.8:
	.loc	0 0 3                           # source.c:0:3
	li	a5, 0
	addi	a2, t2, 128
.Lpcrel_hi14:
	auipc	a0, %pcrel_hi(Y)
	addi	t0, a0, %pcrel_lo(.Lpcrel_hi14)
	li	a6, 4
.LBB0_9:                                # =>This Inner Loop Header: Depth=1
	.loc	0 188 11 is_stmt 1              # source.c:188:11
	#APP
	vsetivli	zero, 16, e32, m1, ta, ma
	#NO_APP
	.loc	0 193 13                        # source.c:193:13
	add	a0, a7, a5
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 194 61                        # source.c:194:61
	flw	fa5, 0(a2)
	.loc	0 196 13                        # source.c:196:13
	add	a3, t0, a5
	.loc	0 193 13                        # source.c:193:13
	addi	a4, a0, 64
	.loc	0 194 13                        # source.c:194:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 195 13                        # source.c:195:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 196 13                        # source.c:196:13
	#APP
	vse32.v	v3, (a3)
	#NO_APP
	.loc	0 193 13                        # source.c:193:13
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 194 61                        # source.c:194:61
	flw	fa5, 0(a2)
	.loc	0 196 13                        # source.c:196:13
	addi	a4, a3, 64
	.loc	0 194 13                        # source.c:194:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 195 13                        # source.c:195:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 196 13                        # source.c:196:13
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 193 13                        # source.c:193:13
	addi	a4, a0, 128
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 194 61                        # source.c:194:61
	flw	fa5, 0(a2)
	.loc	0 196 13                        # source.c:196:13
	addi	a4, a3, 128
	.loc	0 194 13                        # source.c:194:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 195 13                        # source.c:195:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 196 13                        # source.c:196:13
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 193 13                        # source.c:193:13
	addi	a4, a0, 192
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 194 61                        # source.c:194:61
	flw	fa5, 0(a2)
	.loc	0 196 13                        # source.c:196:13
	addi	a4, a3, 192
	.loc	0 194 13                        # source.c:194:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 195 13                        # source.c:195:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 196 13                        # source.c:196:13
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 193 13                        # source.c:193:13
	addi	a4, a0, 256
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 194 61                        # source.c:194:61
	flw	fa5, 0(a2)
	.loc	0 196 13                        # source.c:196:13
	addi	a4, a3, 256
	.loc	0 194 13                        # source.c:194:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 195 13                        # source.c:195:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 196 13                        # source.c:196:13
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 193 13                        # source.c:193:13
	addi	a4, a0, 320
	#APP
	vle32.v	v1, (a4)
	#NO_APP
	.loc	0 194 61                        # source.c:194:61
	flw	fa5, 0(a2)
	.loc	0 196 13                        # source.c:196:13
	addi	a4, a3, 320
	.loc	0 206 11                        # source.c:206:11
	addi	a0, a0, 384
	.loc	0 194 13                        # source.c:194:13
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 195 13                        # source.c:195:13
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 196 13                        # source.c:196:13
	#APP
	vse32.v	v3, (a4)
	#NO_APP
	.loc	0 204 9                         # source.c:204:9
	#APP
	vsetvli	a4, a6, e32, m1, ta, ma
	#NO_APP
	.loc	0 206 11                        # source.c:206:11
	#APP
	vle32.v	v1, (a0)
	#NO_APP
	.loc	0 207 59                        # source.c:207:59
	flw	fa5, 0(a2)
	.loc	0 207 11 is_stmt 0              # source.c:207:11
	#APP
	vfmv.v.f	v2, fa5
	#NO_APP
	.loc	0 208 11 is_stmt 1              # source.c:208:11
	#APP
	vfdiv.vv	v3, v1, v2
	#NO_APP
	.loc	0 209 11                        # source.c:209:11
	addi	a0, a3, 384
	#APP
	vse32.v	v3, (a0)
	#NO_APP
	.loc	0 182 19                        # source.c:182:19
	addi	a2, a2, 4
	addi	a5, a5, 400
	.loc	0 182 3 is_stmt 0               # source.c:182:3
	bne	a2, a1, .LBB0_9
# %bb.10:
	.loc	0 216 1 is_stmt 1               # source.c:216:1
	ret
.Ltmp0:
.Lfunc_end0:
	.size	kernel, .Lfunc_end0-kernel
	.cfi_endproc
                                        # -- End function
	.type	I,@object                       # @I
	.section	.bss.I,"aw",@nobits
	.globl	I
	.p2align	2, 0x0
I:
	.zero	12800
	.size	I, 12800

	.type	E,@object                       # @E
	.section	.bss.E,"aw",@nobits
	.globl	E
	.p2align	2, 0x0
E:
	.zero	12800
	.size	E, 12800

	.type	Y,@object                       # @Y
	.section	.bss.Y,"aw",@nobits
	.globl	Y
	.p2align	2, 0x0
Y:
	.zero	12800
	.size	Y, 12800

	.type	DY,@object                      # @DY
	.section	.bss.DY,"aw",@nobits
	.globl	DY
	.p2align	2, 0x0
DY:
	.zero	12800
	.size	DY, 12800

	.type	DX,@object                      # @DX
	.section	.bss.DX,"aw",@nobits
	.globl	DX
	.p2align	2, 0x0
DX:
	.zero	12800
	.size	DX, 12800

	.type	dot,@object                     # @dot
	.section	.bss.dot,"aw",@nobits
	.globl	dot
	.p2align	2, 0x0
dot:
	.zero	128
	.size	dot, 128

	.type	loss,@object                    # @loss
	.section	.bss.loss,"aw",@nobits
	.globl	loss
	.p2align	2, 0x0
loss:
	.zero	128
	.size	loss, 128

	.type	labels,@object                  # @labels
	.section	.bss.labels,"aw",@nobits
	.globl	labels
	.p2align	2, 0x0
labels:
	.zero	128
	.size	labels, 128

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.section	.bss..L_MergedGlobals,"aw",@nobits
	.p2align	2, 0x0
.L_MergedGlobals:
	.zero	256
	.size	.L_MergedGlobals, 256

	.globl	maximum
.set maximum, .L_MergedGlobals
	.size	maximum, 128
	.globl	total
.set total, .L_MergedGlobals+128
	.size	total, 128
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
	.asciz	"/home/smitropoulos/pluto_work_runs/minivgg_vsetvli_20261112/project/experiments/operators/vggnet_20261116/validation_rvv/5e1888b7f7abd73c4dd6369b9d35b2ae79db5bf2a2ac211ef725b52bc0f677ca" # string offset=114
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
	.addrsig_sym E
	.addrsig_sym Y
	.addrsig_sym .L_MergedGlobals
	.section	.debug_line,"",@progbits
.Lline_table_start0:
