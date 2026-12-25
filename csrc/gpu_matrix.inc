// Made from gpu/kernels.cu by gpu/build.py.
R"ptx(.version 8.5
.target sm_80
.address_size 64
	// .globl	int_pack
.global .align 4 .u32 _ZN41_INTERNAL_00000000_10_kernels_cu_int_pack10neighbours7missingE = -1610612736;
.visible .entry int_pack(
	.param .align 8 .b8 int_pack_param_0[72],
	.param .u64 int_pack_param_1
)
{
	.reg .pred 	%p<60>;
	.reg .f32 	%f<79>;
	.reg .b32 	%r<145>;
	.reg .f64 	%fd<255>;
	.reg .b64 	%rd<35>;
	ld.param.v2.u32 	{%r54, %r55}, [int_pack_param_0+56];
	ld.param.v2.u32 	{%r56, %r57}, [int_pack_param_0+64];
	ld.param.u64 	%rd16, [int_pack_param_1];
	ld.param.f64 	%fd34, [int_pack_param_0+48];
	ld.param.u64 	%rd15, [int_pack_param_0+40];
	ld.param.u64 	%rd14, [int_pack_param_0+32];
	ld.param.u64 	%rd13, [int_pack_param_0+24];
	ld.param.u64 	%rd12, [int_pack_param_0+16];
	ld.param.u64 	%rd11, [int_pack_param_0+8];
	ld.param.u64 	%rd10, [int_pack_param_0];
	cvta.to.global.u64 	%rd1, %rd10;
	cvta.to.global.u64 	%rd2, %rd11;
	cvta.to.global.u64 	%rd3, %rd15;
	mov.u32 	%r58, %ctaid.x;
	shl.b32 	%r59, %r58, 8;
	mov.u32 	%r60, %tid.x;
	add.s32 	%r134, %r59, %r60;
	shr.s32 	%r61, %r134, 31;
	shr.u32 	%r62, %r61, 30;
	add.s32 	%r63, %r134, %r62;
	shr.s32 	%r3, %r63, 2;
	and.b32  	%r64, %r63, -4;
	sub.s32 	%r4, %r134, %r64;
	shl.b32 	%r137, %r4, 2;
	setp.lt.s32 	%p1, %r57, 1;
	mov.f32 	%f78, 0f00000000;
	mov.u32 	%r144, 0;
	@%p1 bra 	$L__BB0_38;
	shl.b32 	%r9, %r55, 2;
	setp.eq.s64 	%p2, %rd12, 0;
	@%p2 bra 	$L__BB0_20;
	cvta.to.global.u64 	%rd5, %rd12;
	mul.lo.s32 	%r10, %r56, %r3;
	add.s32 	%r67, %r4, 4;
	mad.lo.s32 	%r136, %r55, %r67, %r3;
	shl.b32 	%r12, %r55, 3;
	mad.lo.s32 	%r135, %r55, %r4, %r3;
	mov.u32 	%r138, 0;
	mov.f32 	%f78, 0f00000000;
	mov.u32 	%r144, %r138;
$L__BB0_3:
	setp.ge.s32 	%p3, %r137, %r56;
	setp.ge.s32 	%p4, %r3, %r54;
	add.s32 	%r68, %r10, %r137;
	mul.wide.s32 	%rd17, %r68, 4;
	add.s64 	%rd6, %rd1, %rd17;
	mul.wide.s32 	%rd18, %r137, 8;
	add.s64 	%rd7, %rd3, %rd18;
	mov.f64 	%fd240, 0d0000000000000000;
	or.pred  	%p5, %p4, %p3;
	mov.f64 	%fd239, %fd240;
	@%p5 bra 	$L__BB0_5;
	ld.global.f32 	%f22, [%rd6];
	cvt.f64.f32 	%fd36, %f22;
	ld.global.f64 	%fd37, [%rd7];
	sub.rn.f64 	%fd38, %fd36, %fd37;
	mul.rn.f64 	%fd39, %fd38, %fd34;
	mov.f64 	%fd40, 0d405FC00000000000;
	mul.rn.f64 	%fd239, %fd39, %fd40;
$L__BB0_5:
	mov.f64 	%fd42, 0d405FC00000000000;
	min.f64 	%fd43, %fd42, %fd239;
	mov.f64 	%fd44, 0dC05FC00000000000;
	max.f64 	%fd45, %fd44, %fd43;
	cvt.rni.s32.f64 	%r20, %fd45;
	cvt.rn.f64.s32 	%fd46, %r20;
	sub.f64 	%fd47, %fd239, %fd46;
	abs.f64 	%fd48, %fd47;
	cvt.rp.f32.f64 	%f23, %fd48;
	mul.rp.f32 	%f24, %f23, %f23;
	add.rp.f32 	%f2, %f78, %f24;
	add.s32 	%r69, %r137, 1;
	setp.ge.s32 	%p6, %r69, %r56;
	or.pred  	%p8, %p4, %p6;
	@%p8 bra 	$L__BB0_7;
	ld.global.f32 	%f25, [%rd6+4];
	cvt.f64.f32 	%fd49, %f25;
	ld.global.f64 	%fd50, [%rd7+8];
	sub.rn.f64 	%fd51, %fd49, %fd50;
	mul.rn.f64 	%fd52, %fd51, %fd34;
	mul.rn.f64 	%fd240, %fd52, %fd42;
$L__BB0_7:
	min.f64 	%fd56, %fd42, %fd240;
	max.f64 	%fd58, %fd44, %fd56;
	cvt.rni.s32.f64 	%r21, %fd58;
	cvt.rn.f64.s32 	%fd59, %r21;
	sub.f64 	%fd60, %fd240, %fd59;
	abs.f64 	%fd61, %fd60;
	cvt.rp.f32.f64 	%f26, %fd61;
	mul.rp.f32 	%f27, %f26, %f26;
	add.rp.f32 	%f3, %f2, %f27;
	add.s32 	%r70, %r137, 2;
	setp.ge.s32 	%p9, %r70, %r56;
	mov.f64 	%fd242, 0d0000000000000000;
	or.pred  	%p11, %p4, %p9;
	mov.f64 	%fd241, %fd242;
	@%p11 bra 	$L__BB0_9;
	ld.global.f32 	%f28, [%rd6+8];
	cvt.f64.f32 	%fd62, %f28;
	ld.global.f64 	%fd63, [%rd7+16];
	sub.rn.f64 	%fd64, %fd62, %fd63;
	mul.rn.f64 	%fd65, %fd64, %fd34;
	mov.f64 	%fd66, 0d405FC00000000000;
	mul.rn.f64 	%fd241, %fd65, %fd66;
$L__BB0_9:
	mov.f64 	%fd68, 0d405FC00000000000;
	min.f64 	%fd69, %fd68, %fd241;
	mov.f64 	%fd70, 0dC05FC00000000000;
	max.f64 	%fd71, %fd70, %fd69;
	cvt.rni.s32.f64 	%r22, %fd71;
	cvt.rn.f64.s32 	%fd72, %r22;
	sub.f64 	%fd73, %fd241, %fd72;
	abs.f64 	%fd74, %fd73;
	cvt.rp.f32.f64 	%f29, %fd74;
	mul.rp.f32 	%f30, %f29, %f29;
	add.rp.f32 	%f4, %f3, %f30;
	add.s32 	%r71, %r137, 3;
	setp.ge.s32 	%p12, %r71, %r56;
	or.pred  	%p14, %p4, %p12;
	@%p14 bra 	$L__BB0_11;
	ld.global.f32 	%f31, [%rd6+12];
	cvt.f64.f32 	%fd75, %f31;
	ld.global.f64 	%fd76, [%rd7+24];
	sub.rn.f64 	%fd77, %fd75, %fd76;
	mul.rn.f64 	%fd78, %fd77, %fd34;
	mul.rn.f64 	%fd242, %fd78, %fd68;
$L__BB0_11:
	min.f64 	%fd82, %fd68, %fd242;
	max.f64 	%fd84, %fd70, %fd82;
	cvt.rni.s32.f64 	%r23, %fd84;
	cvt.rn.f64.s32 	%fd85, %r23;
	sub.f64 	%fd86, %fd242, %fd85;
	abs.f64 	%fd87, %fd86;
	cvt.rp.f32.f64 	%f32, %fd87;
	mul.rp.f32 	%f33, %f32, %f32;
	add.rp.f32 	%f5, %f4, %f33;
	add.s32 	%r72, %r137, 16;
	setp.ge.s32 	%p15, %r72, %r56;
	mov.f64 	%fd244, 0d0000000000000000;
	or.pred  	%p17, %p4, %p15;
	mov.f64 	%fd243, %fd244;
	@%p17 bra 	$L__BB0_13;
	ld.global.f32 	%f34, [%rd6+64];
	cvt.f64.f32 	%fd88, %f34;
	ld.global.f64 	%fd89, [%rd7+128];
	sub.rn.f64 	%fd90, %fd88, %fd89;
	mul.rn.f64 	%fd91, %fd90, %fd34;
	mov.f64 	%fd92, 0d405FC00000000000;
	mul.rn.f64 	%fd243, %fd91, %fd92;
$L__BB0_13:
	mov.f64 	%fd94, 0d405FC00000000000;
	min.f64 	%fd95, %fd94, %fd243;
	mov.f64 	%fd96, 0dC05FC00000000000;
	max.f64 	%fd97, %fd96, %fd95;
	cvt.rni.s32.f64 	%r24, %fd97;
	cvt.rn.f64.s32 	%fd98, %r24;
	sub.f64 	%fd99, %fd243, %fd98;
	abs.f64 	%fd100, %fd99;
	cvt.rp.f32.f64 	%f35, %fd100;
	mul.rp.f32 	%f36, %f35, %f35;
	add.rp.f32 	%f6, %f5, %f36;
	add.s32 	%r73, %r137, 17;
	setp.ge.s32 	%p18, %r73, %r56;
	or.pred  	%p20, %p4, %p18;
	@%p20 bra 	$L__BB0_15;
	ld.global.f32 	%f37, [%rd6+68];
	cvt.f64.f32 	%fd101, %f37;
	ld.global.f64 	%fd102, [%rd7+136];
	sub.rn.f64 	%fd103, %fd101, %fd102;
	mul.rn.f64 	%fd104, %fd103, %fd34;
	mul.rn.f64 	%fd244, %fd104, %fd94;
$L__BB0_15:
	min.f64 	%fd108, %fd94, %fd244;
	max.f64 	%fd110, %fd96, %fd108;
	cvt.rni.s32.f64 	%r25, %fd110;
	cvt.rn.f64.s32 	%fd111, %r25;
	sub.f64 	%fd112, %fd244, %fd111;
	abs.f64 	%fd113, %fd112;
	cvt.rp.f32.f64 	%f38, %fd113;
	mul.rp.f32 	%f39, %f38, %f38;
	add.rp.f32 	%f7, %f6, %f39;
	add.s32 	%r74, %r137, 18;
	setp.ge.s32 	%p21, %r74, %r56;
	mov.f64 	%fd246, 0d0000000000000000;
	or.pred  	%p23, %p4, %p21;
	mov.f64 	%fd245, %fd246;
	@%p23 bra 	$L__BB0_17;
	ld.global.f32 	%f40, [%rd6+72];
	cvt.f64.f32 	%fd114, %f40;
	ld.global.f64 	%fd115, [%rd7+144];
	sub.rn.f64 	%fd116, %fd114, %fd115;
	mul.rn.f64 	%fd117, %fd116, %fd34;
	mov.f64 	%fd118, 0d405FC00000000000;
	mul.rn.f64 	%fd245, %fd117, %fd118;
$L__BB0_17:
	add.s32 	%r75, %r137, 19;
	setp.ge.s32 	%p24, %r75, %r56;
	or.pred  	%p26, %p4, %p24;
	@%p26 bra 	$L__BB0_19;
	ld.global.f32 	%f41, [%rd6+76];
	cvt.f64.f32 	%fd120, %f41;
	ld.global.f64 	%fd121, [%rd7+152];
	sub.rn.f64 	%fd122, %fd120, %fd121;
	mul.rn.f64 	%fd123, %fd122, %fd34;
	mov.f64 	%fd124, 0d405FC00000000000;
	mul.rn.f64 	%fd246, %fd123, %fd124;
$L__BB0_19:
	mov.f64 	%fd125, 0d405FC00000000000;
	min.f64 	%fd126, %fd125, %fd245;
	mov.f64 	%fd127, 0dC05FC00000000000;
	max.f64 	%fd128, %fd127, %fd126;
	cvt.rni.s32.f64 	%r84, %fd128;
	cvt.rn.f64.s32 	%fd129, %r84;
	sub.f64 	%fd130, %fd245, %fd129;
	abs.f64 	%fd131, %fd130;
	cvt.rp.f32.f64 	%f42, %fd131;
	min.f64 	%fd132, %fd125, %fd246;
	max.f64 	%fd133, %fd127, %fd132;
	cvt.rni.s32.f64 	%r85, %fd133;
	cvt.rn.f64.s32 	%fd134, %r85;
	sub.f64 	%fd135, %fd246, %fd134;
	abs.f64 	%fd136, %fd135;
	cvt.rp.f32.f64 	%f43, %fd136;
	mul.rp.f32 	%f44, %f43, %f43;
	mul.rp.f32 	%f45, %f42, %f42;
	add.rp.f32 	%f46, %f7, %f45;
	add.rp.f32 	%f78, %f46, %f44;
	mov.u32 	%r86, 64;
	prmt.b32 	%r87, %r20, %r21, %r86;
	mov.u32 	%r88, 1040;
	prmt.b32 	%r89, %r87, %r22, %r88;
	mov.u32 	%r90, 16912;
	prmt.b32 	%r91, %r24, %r25, %r86;
	prmt.b32 	%r92, %r91, %r84, %r88;
	prmt.b32 	%r78, %r92, %r85, %r90;
	// begin inline asm
	dp4a.s32.s32 %r76, %r78, %r78, %r144;
	// end inline asm
	prmt.b32 	%r82, %r89, %r23, %r90;
	// begin inline asm
	dp4a.s32.s32 %r144, %r82, %r82, %r76;
	// end inline asm
	mul.wide.s32 	%rd19, %r134, 8;
	add.s64 	%rd20, %rd2, %rd19;
	st.global.v2.u32 	[%rd20], {%r82, %r78};
	mul.wide.s32 	%rd21, %r135, 4;
	add.s64 	%rd22, %rd5, %rd21;
	st.global.u32 	[%rd22], %r82;
	mul.wide.s32 	%rd23, %r136, 4;
	add.s64 	%rd24, %rd5, %rd23;
	st.global.u32 	[%rd24], %r78;
	add.s32 	%r137, %r137, 32;
	add.s32 	%r136, %r136, %r12;
	add.s32 	%r135, %r135, %r12;
	add.s32 	%r134, %r134, %r9;
	add.s32 	%r138, %r138, 1;
	setp.lt.s32 	%p27, %r138, %r57;
	@%p27 bra 	$L__BB0_3;
	bra.uni 	$L__BB0_38;
$L__BB0_20:
	mul.lo.s32 	%r32, %r56, %r3;
	mov.u32 	%r142, 0;
	mov.f32 	%f78, 0f00000000;
	mov.u32 	%r144, %r142;
$L__BB0_21:
	setp.ge.s32 	%p28, %r137, %r56;
	setp.ge.s32 	%p29, %r3, %r54;
	add.s32 	%r95, %r32, %r137;
	mul.wide.s32 	%rd25, %r95, 4;
	add.s64 	%rd8, %rd1, %rd25;
	mul.wide.s32 	%rd26, %r137, 8;
	add.s64 	%rd9, %rd3, %rd26;
	mov.f64 	%fd248, 0d0000000000000000;
	or.pred  	%p30, %p29, %p28;
	mov.f64 	%fd247, %fd248;
	@%p30 bra 	$L__BB0_23;
	ld.global.f32 	%f48, [%rd8];
	cvt.f64.f32 	%fd138, %f48;
	ld.global.f64 	%fd139, [%rd9];
	sub.rn.f64 	%fd140, %fd138, %fd139;
	mul.rn.f64 	%fd141, %fd140, %fd34;
	mov.f64 	%fd142, 0d405FC00000000000;
	mul.rn.f64 	%fd247, %fd141, %fd142;
$L__BB0_23:
	mov.f64 	%fd144, 0d405FC00000000000;
	min.f64 	%fd145, %fd144, %fd247;
	mov.f64 	%fd146, 0dC05FC00000000000;
	max.f64 	%fd147, %fd146, %fd145;
	cvt.rni.s32.f64 	%r37, %fd147;
	cvt.rn.f64.s32 	%fd148, %r37;
	sub.f64 	%fd149, %fd247, %fd148;
	abs.f64 	%fd150, %fd149;
	cvt.rp.f32.f64 	%f49, %fd150;
	mul.rp.f32 	%f50, %f49, %f49;
	add.rp.f32 	%f10, %f78, %f50;
	add.s32 	%r96, %r137, 1;
	setp.ge.s32 	%p31, %r96, %r56;
	or.pred  	%p33, %p29, %p31;
	@%p33 bra 	$L__BB0_25;
	ld.global.f32 	%f51, [%rd8+4];
	cvt.f64.f32 	%fd151, %f51;
	ld.global.f64 	%fd152, [%rd9+8];
	sub.rn.f64 	%fd153, %fd151, %fd152;
	mul.rn.f64 	%fd154, %fd153, %fd34;
	mul.rn.f64 	%fd248, %fd154, %fd144;
$L__BB0_25:
	min.f64 	%fd158, %fd144, %fd248;
	max.f64 	%fd160, %fd146, %fd158;
	cvt.rni.s32.f64 	%r38, %fd160;
	cvt.rn.f64.s32 	%fd161, %r38;
	sub.f64 	%fd162, %fd248, %fd161;
	abs.f64 	%fd163, %fd162;
	cvt.rp.f32.f64 	%f52, %fd163;
	mul.rp.f32 	%f53, %f52, %f52;
	add.rp.f32 	%f11, %f10, %f53;
	add.s32 	%r97, %r137, 2;
	setp.ge.s32 	%p34, %r97, %r56;
	mov.f64 	%fd250, 0d0000000000000000;
	or.pred  	%p36, %p29, %p34;
	mov.f64 	%fd249, %fd250;
	@%p36 bra 	$L__BB0_27;
	ld.global.f32 	%f54, [%rd8+8];
	cvt.f64.f32 	%fd164, %f54;
	ld.global.f64 	%fd165, [%rd9+16];
	sub.rn.f64 	%fd166, %fd164, %fd165;
	mul.rn.f64 	%fd167, %fd166, %fd34;
	mov.f64 	%fd168, 0d405FC00000000000;
	mul.rn.f64 	%fd249, %fd167, %fd168;
$L__BB0_27:
	mov.f64 	%fd170, 0d405FC00000000000;
	min.f64 	%fd171, %fd170, %fd249;
	mov.f64 	%fd172, 0dC05FC00000000000;
	max.f64 	%fd173, %fd172, %fd171;
	cvt.rni.s32.f64 	%r39, %fd173;
	cvt.rn.f64.s32 	%fd174, %r39;
	sub.f64 	%fd175, %fd249, %fd174;
	abs.f64 	%fd176, %fd175;
	cvt.rp.f32.f64 	%f55, %fd176;
	mul.rp.f32 	%f56, %f55, %f55;
	add.rp.f32 	%f12, %f11, %f56;
	add.s32 	%r98, %r137, 3;
	setp.ge.s32 	%p37, %r98, %r56;
	or.pred  	%p39, %p29, %p37;
	@%p39 bra 	$L__BB0_29;
	ld.global.f32 	%f57, [%rd8+12];
	cvt.f64.f32 	%fd177, %f57;
	ld.global.f64 	%fd178, [%rd9+24];
	sub.rn.f64 	%fd179, %fd177, %fd178;
	mul.rn.f64 	%fd180, %fd179, %fd34;
	mul.rn.f64 	%fd250, %fd180, %fd170;
$L__BB0_29:
	min.f64 	%fd184, %fd170, %fd250;
	max.f64 	%fd186, %fd172, %fd184;
	cvt.rni.s32.f64 	%r40, %fd186;
	cvt.rn.f64.s32 	%fd187, %r40;
	sub.f64 	%fd188, %fd250, %fd187;
	abs.f64 	%fd189, %fd188;
	cvt.rp.f32.f64 	%f58, %fd189;
	mul.rp.f32 	%f59, %f58, %f58;
	add.rp.f32 	%f13, %f12, %f59;
	add.s32 	%r99, %r137, 16;
	setp.ge.s32 	%p40, %r99, %r56;
	mov.f64 	%fd252, 0d0000000000000000;
	or.pred  	%p42, %p29, %p40;
	mov.f64 	%fd251, %fd252;
	@%p42 bra 	$L__BB0_31;
	ld.global.f32 	%f60, [%rd8+64];
	cvt.f64.f32 	%fd190, %f60;
	ld.global.f64 	%fd191, [%rd9+128];
	sub.rn.f64 	%fd192, %fd190, %fd191;
	mul.rn.f64 	%fd193, %fd192, %fd34;
	mov.f64 	%fd194, 0d405FC00000000000;
	mul.rn.f64 	%fd251, %fd193, %fd194;
$L__BB0_31:
	mov.f64 	%fd196, 0d405FC00000000000;
	min.f64 	%fd197, %fd196, %fd251;
	mov.f64 	%fd198, 0dC05FC00000000000;
	max.f64 	%fd199, %fd198, %fd197;
	cvt.rni.s32.f64 	%r41, %fd199;
	cvt.rn.f64.s32 	%fd200, %r41;
	sub.f64 	%fd201, %fd251, %fd200;
)ptx"
R"ptx(	abs.f64 	%fd202, %fd201;
	cvt.rp.f32.f64 	%f61, %fd202;
	mul.rp.f32 	%f62, %f61, %f61;
	add.rp.f32 	%f14, %f13, %f62;
	add.s32 	%r100, %r137, 17;
	setp.ge.s32 	%p43, %r100, %r56;
	or.pred  	%p45, %p29, %p43;
	@%p45 bra 	$L__BB0_33;
	ld.global.f32 	%f63, [%rd8+68];
	cvt.f64.f32 	%fd203, %f63;
	ld.global.f64 	%fd204, [%rd9+136];
	sub.rn.f64 	%fd205, %fd203, %fd204;
	mul.rn.f64 	%fd206, %fd205, %fd34;
	mul.rn.f64 	%fd252, %fd206, %fd196;
$L__BB0_33:
	min.f64 	%fd210, %fd196, %fd252;
	max.f64 	%fd212, %fd198, %fd210;
	cvt.rni.s32.f64 	%r42, %fd212;
	cvt.rn.f64.s32 	%fd213, %r42;
	sub.f64 	%fd214, %fd252, %fd213;
	abs.f64 	%fd215, %fd214;
	cvt.rp.f32.f64 	%f64, %fd215;
	mul.rp.f32 	%f65, %f64, %f64;
	add.rp.f32 	%f15, %f14, %f65;
	add.s32 	%r101, %r137, 18;
	setp.ge.s32 	%p46, %r101, %r56;
	mov.f64 	%fd254, 0d0000000000000000;
	or.pred  	%p48, %p29, %p46;
	mov.f64 	%fd253, %fd254;
	@%p48 bra 	$L__BB0_35;
	ld.global.f32 	%f66, [%rd8+72];
	cvt.f64.f32 	%fd216, %f66;
	ld.global.f64 	%fd217, [%rd9+144];
	sub.rn.f64 	%fd218, %fd216, %fd217;
	mul.rn.f64 	%fd219, %fd218, %fd34;
	mov.f64 	%fd220, 0d405FC00000000000;
	mul.rn.f64 	%fd253, %fd219, %fd220;
$L__BB0_35:
	add.s32 	%r102, %r137, 19;
	setp.ge.s32 	%p49, %r102, %r56;
	or.pred  	%p51, %p29, %p49;
	@%p51 bra 	$L__BB0_37;
	ld.global.f32 	%f67, [%rd8+76];
	cvt.f64.f32 	%fd222, %f67;
	ld.global.f64 	%fd223, [%rd9+152];
	sub.rn.f64 	%fd224, %fd222, %fd223;
	mul.rn.f64 	%fd225, %fd224, %fd34;
	mov.f64 	%fd226, 0d405FC00000000000;
	mul.rn.f64 	%fd254, %fd225, %fd226;
$L__BB0_37:
	mov.f64 	%fd227, 0d405FC00000000000;
	min.f64 	%fd228, %fd227, %fd253;
	mov.f64 	%fd229, 0dC05FC00000000000;
	max.f64 	%fd230, %fd229, %fd228;
	cvt.rni.s32.f64 	%r111, %fd230;
	cvt.rn.f64.s32 	%fd231, %r111;
	sub.f64 	%fd232, %fd253, %fd231;
	abs.f64 	%fd233, %fd232;
	cvt.rp.f32.f64 	%f68, %fd233;
	min.f64 	%fd234, %fd227, %fd254;
	max.f64 	%fd235, %fd229, %fd234;
	cvt.rni.s32.f64 	%r112, %fd235;
	cvt.rn.f64.s32 	%fd236, %r112;
	sub.f64 	%fd237, %fd254, %fd236;
	abs.f64 	%fd238, %fd237;
	cvt.rp.f32.f64 	%f69, %fd238;
	mul.rp.f32 	%f70, %f69, %f69;
	mul.rp.f32 	%f71, %f68, %f68;
	add.rp.f32 	%f72, %f15, %f71;
	add.rp.f32 	%f78, %f72, %f70;
	mov.u32 	%r113, 64;
	prmt.b32 	%r114, %r37, %r38, %r113;
	mov.u32 	%r115, 1040;
	prmt.b32 	%r116, %r114, %r39, %r115;
	mov.u32 	%r117, 16912;
	prmt.b32 	%r118, %r41, %r42, %r113;
	prmt.b32 	%r119, %r118, %r111, %r115;
	prmt.b32 	%r105, %r119, %r112, %r117;
	// begin inline asm
	dp4a.s32.s32 %r103, %r105, %r105, %r144;
	// end inline asm
	prmt.b32 	%r109, %r116, %r40, %r117;
	// begin inline asm
	dp4a.s32.s32 %r144, %r109, %r109, %r103;
	// end inline asm
	mul.wide.s32 	%rd27, %r134, 8;
	add.s64 	%rd28, %rd2, %rd27;
	st.global.v2.u32 	[%rd28], {%r109, %r105};
	add.s32 	%r134, %r134, %r9;
	add.s32 	%r137, %r137, 32;
	add.s32 	%r142, %r142, 1;
	setp.lt.s32 	%p52, %r142, %r57;
	@%p52 bra 	$L__BB0_21;
$L__BB0_38:
	mov.u32 	%r120, 7199;
	mov.u32 	%r121, 2;
	mov.u32 	%r122, -1;
	shfl.sync.down.b32 	%r123|%p53, %r144, %r121, %r120, %r122;
	add.s32 	%r124, %r123, %r144;
	mov.b32 	%r125, %f78;
	shfl.sync.down.b32 	%r126|%p54, %r125, %r121, %r120, %r122;
	mov.b32 	%f73, %r126;
	add.rp.f32 	%f74, %f78, %f73;
	mov.u32 	%r127, 1;
	shfl.sync.down.b32 	%r128|%p55, %r124, %r127, %r120, %r122;
	add.s32 	%r48, %r128, %r124;
	mov.b32 	%r129, %f74;
	shfl.sync.down.b32 	%r130|%p56, %r129, %r127, %r120, %r122;
	mov.b32 	%f75, %r130;
	add.rp.f32 	%f18, %f74, %f75;
	setp.ne.s32 	%p57, %r4, 0;
	@%p57 bra 	$L__BB0_41;
	setp.lt.s32 	%p58, %r3, %r54;
	selp.b32 	%r131, %r48, 1073741824, %p58;
	cvta.to.global.u64 	%rd29, %rd13;
	mul.wide.s32 	%rd30, %r3, 4;
	add.s64 	%rd31, %rd29, %rd30;
	st.global.u32 	[%rd31], %r131;
	cvta.to.global.u64 	%rd32, %rd14;
	add.s64 	%rd33, %rd32, %rd30;
	sqrt.rp.f32 	%f19, %f18;
	st.global.f32 	[%rd33], %f19;
	setp.eq.s64 	%p59, %rd16, 0;
	@%p59 bra 	$L__BB0_41;
	mov.b32 	%r132, %f19;
	cvta.to.global.u64 	%rd34, %rd16;
	atom.global.max.u32 	%r133, [%rd34], %r132;
$L__BB0_41:
	ret;
}
	// .globl	int_stripe
.visible .entry int_stripe(
	.param .align 8 .b8 int_stripe_param_0[72],
	.param .align 8 .b8 int_stripe_param_1[72],
	.param .u64 int_stripe_param_2
)
{
	.reg .pred 	%p<81>;
	.reg .b32 	%r<1532>;
	.reg .b64 	%rd<66>;
	// demoted variable
	.shared .align 4 .b8 _ZZ10int_stripeE3out[1056];
	ld.param.v2.u32 	{%r405, %r406}, [int_stripe_param_0+64];
	ld.param.v2.u32 	{%r407, %r408}, [int_stripe_param_0+56];
	ld.param.v2.u32 	{%r409, %r410}, [int_stripe_param_1+56];
	ld.param.u64 	%rd6, [int_stripe_param_1+24];
	ld.param.u64 	%rd7, [int_stripe_param_1+8];
	ld.param.u64 	%rd8, [int_stripe_param_0+8];
	cvta.to.global.u64 	%rd1, %rd8;
	cvta.to.global.u64 	%rd2, %rd7;
	cvta.to.global.u64 	%rd9, %rd6;
	mov.u32 	%r411, %tid.x;
	shr.s32 	%r412, %r411, 31;
	shr.u32 	%r413, %r412, 27;
	add.s32 	%r414, %r411, %r413;
	and.b32  	%r415, %r414, -32;
	sub.s32 	%r4, %r411, %r415;
	shr.s32 	%r5, %r414, 5;
	mov.u32 	%r416, %ctaid.x;
	shl.b32 	%r417, %r416, 9;
	shl.b32 	%r418, %r5, 6;
	add.s32 	%r419, %r418, %r417;
	add.s32 	%r420, %r419, %r4;
	mul.wide.s32 	%rd10, %r420, 4;
	add.s64 	%rd11, %rd9, %rd10;
	ld.global.u32 	%r421, [%rd11];
	shr.s32 	%r422, %r421, 1;
	neg.s32 	%r423, %r422;
	ld.global.u32 	%r424, [%rd11+128];
	shr.s32 	%r425, %r424, 1;
	neg.s32 	%r426, %r425;
	shr.s32 	%r427, %r4, 31;
	shr.u32 	%r428, %r427, 30;
	add.s32 	%r429, %r4, %r428;
	and.b32  	%r430, %r429, 2147483644;
	sub.s32 	%r431, %r4, %r430;
	shl.b32 	%r432, %r431, 1;
	mov.u32 	%r433, 31;
	mov.u32 	%r434, -1;
	shfl.sync.idx.b32 	%r1400|%p1, %r423, %r432, %r433, %r434;
	or.b32  	%r435, %r432, 1;
	shfl.sync.idx.b32 	%r1399|%p2, %r423, %r435, %r433, %r434;
	shfl.sync.idx.b32 	%r1398|%p3, %r423, %r432, %r433, %r434;
	shfl.sync.idx.b32 	%r1397|%p4, %r423, %r435, %r433, %r434;
	add.s32 	%r436, %r432, 8;
	shfl.sync.idx.b32 	%r1396|%p5, %r423, %r436, %r433, %r434;
	add.s32 	%r437, %r432, 9;
	shfl.sync.idx.b32 	%r1395|%p6, %r423, %r437, %r433, %r434;
	shfl.sync.idx.b32 	%r1394|%p7, %r423, %r436, %r433, %r434;
	shfl.sync.idx.b32 	%r1393|%p8, %r423, %r437, %r433, %r434;
	add.s32 	%r438, %r432, 16;
	shfl.sync.idx.b32 	%r1392|%p9, %r423, %r438, %r433, %r434;
	add.s32 	%r439, %r432, 17;
	shfl.sync.idx.b32 	%r1391|%p10, %r423, %r439, %r433, %r434;
	shfl.sync.idx.b32 	%r1390|%p11, %r423, %r438, %r433, %r434;
	shfl.sync.idx.b32 	%r1389|%p12, %r423, %r439, %r433, %r434;
	add.s32 	%r440, %r432, 24;
	shfl.sync.idx.b32 	%r1388|%p13, %r423, %r440, %r433, %r434;
	add.s32 	%r441, %r432, 25;
	shfl.sync.idx.b32 	%r1387|%p14, %r423, %r441, %r433, %r434;
	shfl.sync.idx.b32 	%r1386|%p15, %r423, %r440, %r433, %r434;
	shfl.sync.idx.b32 	%r1385|%p16, %r423, %r441, %r433, %r434;
	shfl.sync.idx.b32 	%r1384|%p17, %r426, %r432, %r433, %r434;
	shfl.sync.idx.b32 	%r1383|%p18, %r426, %r435, %r433, %r434;
	shfl.sync.idx.b32 	%r1382|%p19, %r426, %r432, %r433, %r434;
	shfl.sync.idx.b32 	%r1381|%p20, %r426, %r435, %r433, %r434;
	shfl.sync.idx.b32 	%r1380|%p21, %r426, %r436, %r433, %r434;
	shfl.sync.idx.b32 	%r1379|%p22, %r426, %r437, %r433, %r434;
	shfl.sync.idx.b32 	%r1378|%p23, %r426, %r436, %r433, %r434;
	shfl.sync.idx.b32 	%r1377|%p24, %r426, %r437, %r433, %r434;
	shfl.sync.idx.b32 	%r1376|%p25, %r426, %r438, %r433, %r434;
	shfl.sync.idx.b32 	%r1375|%p26, %r426, %r439, %r433, %r434;
	shfl.sync.idx.b32 	%r1374|%p27, %r426, %r438, %r433, %r434;
	shfl.sync.idx.b32 	%r1373|%p28, %r426, %r439, %r433, %r434;
	shfl.sync.idx.b32 	%r1372|%p29, %r426, %r440, %r433, %r434;
	shfl.sync.idx.b32 	%r1371|%p30, %r426, %r441, %r433, %r434;
	shfl.sync.idx.b32 	%r1370|%p31, %r426, %r440, %r433, %r434;
	shfl.sync.idx.b32 	%r1369|%p32, %r426, %r441, %r433, %r434;
	shfl.sync.idx.b32 	%r1368|%p33, %r423, %r432, %r433, %r434;
	shfl.sync.idx.b32 	%r1367|%p34, %r423, %r435, %r433, %r434;
	shfl.sync.idx.b32 	%r1366|%p35, %r423, %r432, %r433, %r434;
	shfl.sync.idx.b32 	%r1365|%p36, %r423, %r435, %r433, %r434;
	shfl.sync.idx.b32 	%r1364|%p37, %r423, %r436, %r433, %r434;
	shfl.sync.idx.b32 	%r1363|%p38, %r423, %r437, %r433, %r434;
	shfl.sync.idx.b32 	%r1362|%p39, %r423, %r436, %r433, %r434;
	shfl.sync.idx.b32 	%r1361|%p40, %r423, %r437, %r433, %r434;
	shfl.sync.idx.b32 	%r1360|%p41, %r423, %r438, %r433, %r434;
	shfl.sync.idx.b32 	%r1359|%p42, %r423, %r439, %r433, %r434;
	shfl.sync.idx.b32 	%r1358|%p43, %r423, %r438, %r433, %r434;
	shfl.sync.idx.b32 	%r1357|%p44, %r423, %r439, %r433, %r434;
	shfl.sync.idx.b32 	%r1356|%p45, %r423, %r440, %r433, %r434;
	shfl.sync.idx.b32 	%r1355|%p46, %r423, %r441, %r433, %r434;
	shfl.sync.idx.b32 	%r1354|%p47, %r423, %r440, %r433, %r434;
	shfl.sync.idx.b32 	%r1353|%p48, %r423, %r441, %r433, %r434;
	shfl.sync.idx.b32 	%r1352|%p49, %r426, %r432, %r433, %r434;
	shfl.sync.idx.b32 	%r1351|%p50, %r426, %r435, %r433, %r434;
	shfl.sync.idx.b32 	%r1350|%p51, %r426, %r432, %r433, %r434;
	shfl.sync.idx.b32 	%r1349|%p52, %r426, %r435, %r433, %r434;
	shfl.sync.idx.b32 	%r1348|%p53, %r426, %r436, %r433, %r434;
	shfl.sync.idx.b32 	%r1347|%p54, %r426, %r437, %r433, %r434;
	shfl.sync.idx.b32 	%r1346|%p55, %r426, %r436, %r433, %r434;
	shfl.sync.idx.b32 	%r1345|%p56, %r426, %r437, %r433, %r434;
	shfl.sync.idx.b32 	%r1344|%p57, %r426, %r438, %r433, %r434;
	shfl.sync.idx.b32 	%r1343|%p58, %r426, %r439, %r433, %r434;
	shfl.sync.idx.b32 	%r1342|%p59, %r426, %r438, %r433, %r434;
	shfl.sync.idx.b32 	%r1341|%p60, %r426, %r439, %r433, %r434;
	shfl.sync.idx.b32 	%r1340|%p61, %r426, %r440, %r433, %r434;
	shfl.sync.idx.b32 	%r1339|%p62, %r426, %r441, %r433, %r434;
	shfl.sync.idx.b32 	%r1338|%p63, %r426, %r440, %r433, %r434;
	shfl.sync.idx.b32 	%r1337|%p64, %r426, %r441, %r433, %r434;
	setp.lt.s32 	%p65, %r406, 1;
	@%p65 bra 	$L__BB1_6;
	and.b32  	%r70, %r406, 1;
	setp.eq.s32 	%p66, %r406, 1;
	mov.u32 	%r1467, 0;
	@%p66 bra 	$L__BB1_4;
	sub.s32 	%r1402, %r406, %r70;
	cvt.s64.s32 	%rd3, %r4;
	mov.u32 	%r444, %ctaid.y;
	shl.b32 	%r72, %r444, 5;
	mov.u32 	%r1467, 0;
$L__BB1_3:
	mad.lo.s32 	%r896, %r1467, %r408, %r72;
	shl.b32 	%r897, %r896, 2;
	cvt.s64.s32 	%rd12, %r897;
	add.s64 	%rd13, %rd12, %rd3;
	mad.lo.s32 	%r898, %r1467, %r410, %r419;
	shl.b32 	%r899, %r898, 2;
	cvt.s64.s32 	%rd14, %r899;
	shl.b64 	%rd15, %rd13, 3;
	add.s64 	%rd16, %rd1, %rd15;
	ld.global.v2.u32 	{%r900, %r901}, [%rd16];
	ld.global.v2.u32 	{%r902, %r903}, [%rd16+256];
	ld.global.v2.u32 	{%r904, %r905}, [%rd16+512];
	ld.global.v2.u32 	{%r906, %r907}, [%rd16+768];
	add.s64 	%rd17, %rd14, %rd3;
	shl.b64 	%rd18, %rd17, 3;
	add.s64 	%rd19, %rd2, %rd18;
	ld.global.v2.u32 	{%r908, %r909}, [%rd19];
	ld.global.v2.u32 	{%r910, %r911}, [%rd19+256];
	ld.global.v2.u32 	{%r912, %r913}, [%rd19+512];
	ld.global.v2.u32 	{%r914, %r915}, [%rd19+768];
	ld.global.v2.u32 	{%r916, %r917}, [%rd19+1024];
	ld.global.v2.u32 	{%r918, %r919}, [%rd19+1280];
	ld.global.v2.u32 	{%r920, %r921}, [%rd19+1536];
	ld.global.v2.u32 	{%r922, %r923}, [%rd19+1792];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1400, %r1399, %r1398, %r1397}, {%r900, %r902, %r901, %r903}, {%r908, %r909}, {%r1400, %r1399, %r1398, %r1397};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1396, %r1395, %r1394, %r1393}, {%r900, %r902, %r901, %r903}, {%r910, %r911}, {%r1396, %r1395, %r1394, %r1393};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1392, %r1391, %r1390, %r1389}, {%r900, %r902, %r901, %r903}, {%r912, %r913}, {%r1392, %r1391, %r1390, %r1389};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1388, %r1387, %r1386, %r1385}, {%r900, %r902, %r901, %r903}, {%r914, %r915}, {%r1388, %r1387, %r1386, %r1385};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1384, %r1383, %r1382, %r1381}, {%r900, %r902, %r901, %r903}, {%r916, %r917}, {%r1384, %r1383, %r1382, %r1381};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1380, %r1379, %r1378, %r1377}, {%r900, %r902, %r901, %r903}, {%r918, %r919}, {%r1380, %r1379, %r1378, %r1377};
)ptx"
R"ptx(	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1376, %r1375, %r1374, %r1373}, {%r900, %r902, %r901, %r903}, {%r920, %r921}, {%r1376, %r1375, %r1374, %r1373};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1372, %r1371, %r1370, %r1369}, {%r900, %r902, %r901, %r903}, {%r922, %r923}, {%r1372, %r1371, %r1370, %r1369};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1368, %r1367, %r1366, %r1365}, {%r904, %r906, %r905, %r907}, {%r908, %r909}, {%r1368, %r1367, %r1366, %r1365};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1364, %r1363, %r1362, %r1361}, {%r904, %r906, %r905, %r907}, {%r910, %r911}, {%r1364, %r1363, %r1362, %r1361};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1360, %r1359, %r1358, %r1357}, {%r904, %r906, %r905, %r907}, {%r912, %r913}, {%r1360, %r1359, %r1358, %r1357};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1356, %r1355, %r1354, %r1353}, {%r904, %r906, %r905, %r907}, {%r914, %r915}, {%r1356, %r1355, %r1354, %r1353};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1352, %r1351, %r1350, %r1349}, {%r904, %r906, %r905, %r907}, {%r916, %r917}, {%r1352, %r1351, %r1350, %r1349};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1348, %r1347, %r1346, %r1345}, {%r904, %r906, %r905, %r907}, {%r918, %r919}, {%r1348, %r1347, %r1346, %r1345};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1344, %r1343, %r1342, %r1341}, {%r904, %r906, %r905, %r907}, {%r920, %r921}, {%r1344, %r1343, %r1342, %r1341};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1340, %r1339, %r1338, %r1337}, {%r904, %r906, %r905, %r907}, {%r922, %r923}, {%r1340, %r1339, %r1338, %r1337};
	// end inline asm
	add.s32 	%r924, %r896, %r408;
	shl.b32 	%r925, %r924, 2;
	cvt.s64.s32 	%rd20, %r925;
	add.s64 	%rd21, %rd20, %rd3;
	add.s32 	%r926, %r898, %r410;
	shl.b32 	%r927, %r926, 2;
	cvt.s64.s32 	%rd22, %r927;
	shl.b64 	%rd23, %rd21, 3;
	add.s64 	%rd24, %rd1, %rd23;
	ld.global.v2.u32 	{%r928, %r929}, [%rd24];
	ld.global.v2.u32 	{%r930, %r931}, [%rd24+256];
	ld.global.v2.u32 	{%r932, %r933}, [%rd24+512];
	ld.global.v2.u32 	{%r934, %r935}, [%rd24+768];
	add.s64 	%rd25, %rd22, %rd3;
	shl.b64 	%rd26, %rd25, 3;
	add.s64 	%rd27, %rd2, %rd26;
	ld.global.v2.u32 	{%r936, %r937}, [%rd27];
	ld.global.v2.u32 	{%r938, %r939}, [%rd27+256];
	ld.global.v2.u32 	{%r940, %r941}, [%rd27+512];
	ld.global.v2.u32 	{%r942, %r943}, [%rd27+768];
	ld.global.v2.u32 	{%r944, %r945}, [%rd27+1024];
	ld.global.v2.u32 	{%r946, %r947}, [%rd27+1280];
	ld.global.v2.u32 	{%r948, %r949}, [%rd27+1536];
	ld.global.v2.u32 	{%r950, %r951}, [%rd27+1792];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1400, %r1399, %r1398, %r1397}, {%r928, %r930, %r929, %r931}, {%r936, %r937}, {%r1400, %r1399, %r1398, %r1397};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1396, %r1395, %r1394, %r1393}, {%r928, %r930, %r929, %r931}, {%r938, %r939}, {%r1396, %r1395, %r1394, %r1393};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1392, %r1391, %r1390, %r1389}, {%r928, %r930, %r929, %r931}, {%r940, %r941}, {%r1392, %r1391, %r1390, %r1389};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1388, %r1387, %r1386, %r1385}, {%r928, %r930, %r929, %r931}, {%r942, %r943}, {%r1388, %r1387, %r1386, %r1385};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1384, %r1383, %r1382, %r1381}, {%r928, %r930, %r929, %r931}, {%r944, %r945}, {%r1384, %r1383, %r1382, %r1381};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1380, %r1379, %r1378, %r1377}, {%r928, %r930, %r929, %r931}, {%r946, %r947}, {%r1380, %r1379, %r1378, %r1377};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1376, %r1375, %r1374, %r1373}, {%r928, %r930, %r929, %r931}, {%r948, %r949}, {%r1376, %r1375, %r1374, %r1373};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1372, %r1371, %r1370, %r1369}, {%r928, %r930, %r929, %r931}, {%r950, %r951}, {%r1372, %r1371, %r1370, %r1369};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1368, %r1367, %r1366, %r1365}, {%r932, %r934, %r933, %r935}, {%r936, %r937}, {%r1368, %r1367, %r1366, %r1365};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1364, %r1363, %r1362, %r1361}, {%r932, %r934, %r933, %r935}, {%r938, %r939}, {%r1364, %r1363, %r1362, %r1361};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1360, %r1359, %r1358, %r1357}, {%r932, %r934, %r933, %r935}, {%r940, %r941}, {%r1360, %r1359, %r1358, %r1357};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1356, %r1355, %r1354, %r1353}, {%r932, %r934, %r933, %r935}, {%r942, %r943}, {%r1356, %r1355, %r1354, %r1353};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1352, %r1351, %r1350, %r1349}, {%r932, %r934, %r933, %r935}, {%r944, %r945}, {%r1352, %r1351, %r1350, %r1349};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1348, %r1347, %r1346, %r1345}, {%r932, %r934, %r933, %r935}, {%r946, %r947}, {%r1348, %r1347, %r1346, %r1345};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1344, %r1343, %r1342, %r1341}, {%r932, %r934, %r933, %r935}, {%r948, %r949}, {%r1344, %r1343, %r1342, %r1341};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1340, %r1339, %r1338, %r1337}, {%r932, %r934, %r933, %r935}, {%r950, %r951}, {%r1340, %r1339, %r1338, %r1337};
	// end inline asm
	add.s32 	%r1467, %r1467, 2;
	add.s32 	%r1402, %r1402, -2;
	setp.ne.s32 	%p67, %r1402, 0;
	@%p67 bra 	$L__BB1_3;
$L__BB1_4:
	setp.eq.s32 	%p68, %r70, 0;
	@%p68 bra 	$L__BB1_6;
	mov.u32 	%r1176, %ctaid.y;
	shl.b32 	%r1177, %r1176, 5;
	mad.lo.s32 	%r1178, %r1467, %r408, %r1177;
	shl.b32 	%r1179, %r1178, 2;
	cvt.s64.s32 	%rd28, %r1179;
	cvt.s64.s32 	%rd29, %r4;
	add.s64 	%rd30, %rd28, %rd29;
	mad.lo.s32 	%r1184, %r1467, %r410, %r419;
	shl.b32 	%r1185, %r1184, 2;
	cvt.s64.s32 	%rd31, %r1185;
	shl.b64 	%rd32, %rd30, 3;
	add.s64 	%rd33, %rd1, %rd32;
	ld.global.v2.u32 	{%r1186, %r1187}, [%rd33];
	ld.global.v2.u32 	{%r1188, %r1189}, [%rd33+256];
	ld.global.v2.u32 	{%r1190, %r1191}, [%rd33+512];
	ld.global.v2.u32 	{%r1192, %r1193}, [%rd33+768];
	add.s64 	%rd34, %rd31, %rd29;
	shl.b64 	%rd35, %rd34, 3;
	add.s64 	%rd36, %rd2, %rd35;
	ld.global.v2.u32 	{%r1194, %r1195}, [%rd36];
	ld.global.v2.u32 	{%r1196, %r1197}, [%rd36+256];
	ld.global.v2.u32 	{%r1198, %r1199}, [%rd36+512];
	ld.global.v2.u32 	{%r1200, %r1201}, [%rd36+768];
	ld.global.v2.u32 	{%r1202, %r1203}, [%rd36+1024];
	ld.global.v2.u32 	{%r1204, %r1205}, [%rd36+1280];
	ld.global.v2.u32 	{%r1206, %r1207}, [%rd36+1536];
	ld.global.v2.u32 	{%r1208, %r1209}, [%rd36+1792];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1400, %r1399, %r1398, %r1397}, {%r1186, %r1188, %r1187, %r1189}, {%r1194, %r1195}, {%r1400, %r1399, %r1398, %r1397};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1396, %r1395, %r1394, %r1393}, {%r1186, %r1188, %r1187, %r1189}, {%r1196, %r1197}, {%r1396, %r1395, %r1394, %r1393};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1392, %r1391, %r1390, %r1389}, {%r1186, %r1188, %r1187, %r1189}, {%r1198, %r1199}, {%r1392, %r1391, %r1390, %r1389};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1388, %r1387, %r1386, %r1385}, {%r1186, %r1188, %r1187, %r1189}, {%r1200, %r1201}, {%r1388, %r1387, %r1386, %r1385};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1384, %r1383, %r1382, %r1381}, {%r1186, %r1188, %r1187, %r1189}, {%r1202, %r1203}, {%r1384, %r1383, %r1382, %r1381};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1380, %r1379, %r1378, %r1377}, {%r1186, %r1188, %r1187, %r1189}, {%r1204, %r1205}, {%r1380, %r1379, %r1378, %r1377};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1376, %r1375, %r1374, %r1373}, {%r1186, %r1188, %r1187, %r1189}, {%r1206, %r1207}, {%r1376, %r1375, %r1374, %r1373};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1372, %r1371, %r1370, %r1369}, {%r1186, %r1188, %r1187, %r1189}, {%r1208, %r1209}, {%r1372, %r1371, %r1370, %r1369};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1368, %r1367, %r1366, %r1365}, {%r1190, %r1192, %r1191, %r1193}, {%r1194, %r1195}, {%r1368, %r1367, %r1366, %r1365};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1364, %r1363, %r1362, %r1361}, {%r1190, %r1192, %r1191, %r1193}, {%r1196, %r1197}, {%r1364, %r1363, %r1362, %r1361};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1360, %r1359, %r1358, %r1357}, {%r1190, %r1192, %r1191, %r1193}, {%r1198, %r1199}, {%r1360, %r1359, %r1358, %r1357};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1356, %r1355, %r1354, %r1353}, {%r1190, %r1192, %r1191, %r1193}, {%r1200, %r1201}, {%r1356, %r1355, %r1354, %r1353};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1352, %r1351, %r1350, %r1349}, {%r1190, %r1192, %r1191, %r1193}, {%r1202, %r1203}, {%r1352, %r1351, %r1350, %r1349};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1348, %r1347, %r1346, %r1345}, {%r1190, %r1192, %r1191, %r1193}, {%r1204, %r1205}, {%r1348, %r1347, %r1346, %r1345};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1344, %r1343, %r1342, %r1341}, {%r1190, %r1192, %r1191, %r1193}, {%r1206, %r1207}, {%r1344, %r1343, %r1342, %r1341};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1340, %r1339, %r1338, %r1337}, {%r1190, %r1192, %r1191, %r1193}, {%r1208, %r1209}, {%r1340, %r1339, %r1338, %r1337};
	// end inline asm
$L__BB1_6:
	mov.u32 	%r1336, %tid.x;
	mov.u32 	%r1335, -1;
	shr.s32 	%r1334, %r1336, 31;
	shr.u32 	%r1333, %r1334, 27;
	add.s32 	%r1332, %r1336, %r1333;
	shr.s32 	%r1331, %r1332, 5;
	and.b32  	%r399, %r4, 3;
	setp.ne.s32 	%p69, %r399, 0;
	cvt.s64.s32 	%rd4, %r1331;
	shr.s32 	%r400, %r429, 2;
	max.s32 	%r1213, %r1400, %r1399;
	max.s32 	%r1214, %r1213, -1073741824;
	max.s32 	%r1215, %r1396, %r1395;
	max.s32 	%r1216, %r1214, %r1215;
	max.s32 	%r1217, %r1392, %r1391;
	max.s32 	%r1218, %r1216, %r1217;
	max.s32 	%r1219, %r1388, %r1387;
	max.s32 	%r1220, %r1218, %r1219;
	max.s32 	%r1221, %r1384, %r1383;
	max.s32 	%r1222, %r1220, %r1221;
	max.s32 	%r1223, %r1380, %r1379;
	max.s32 	%r1224, %r1222, %r1223;
	max.s32 	%r1225, %r1376, %r1375;
	max.s32 	%r1226, %r1224, %r1225;
	max.s32 	%r1227, %r1372, %r1371;
	max.s32 	%r1228, %r1226, %r1227;
	mov.u32 	%r1229, 7199;
	mov.u32 	%r1230, 2;
	shfl.sync.down.b32 	%r1232|%p70, %r1228, %r1230, %r1229, %r1335;
	max.s32 	%r1233, %r1228, %r1232;
	mov.u32 	%r1234, 1;
	shfl.sync.down.b32 	%r1235|%p71, %r1233, %r1234, %r1229, %r1335;
	max.s32 	%r401, %r1233, %r1235;
	@%p69 bra 	$L__BB1_8;
	mul.lo.s64 	%rd37, %rd4, 132;
	mov.u64 	%rd38, _ZZ10int_stripeE3out;
	add.s64 	%rd39, %rd38, %rd37;
)ptx"
R"ptx(	mul.wide.s32 	%rd40, %r400, 4;
	add.s64 	%rd41, %rd39, %rd40;
	st.shared.u32 	[%rd41], %r401;
$L__BB1_8:
	max.s32 	%r1236, %r1398, %r1397;
	max.s32 	%r1237, %r1236, -1073741824;
	max.s32 	%r1238, %r1394, %r1393;
	max.s32 	%r1239, %r1237, %r1238;
	max.s32 	%r1240, %r1390, %r1389;
	max.s32 	%r1241, %r1239, %r1240;
	max.s32 	%r1242, %r1386, %r1385;
	max.s32 	%r1243, %r1241, %r1242;
	max.s32 	%r1244, %r1382, %r1381;
	max.s32 	%r1245, %r1243, %r1244;
	max.s32 	%r1246, %r1378, %r1377;
	max.s32 	%r1247, %r1245, %r1246;
	max.s32 	%r1248, %r1374, %r1373;
	max.s32 	%r1249, %r1247, %r1248;
	max.s32 	%r1250, %r1370, %r1369;
	max.s32 	%r1251, %r1249, %r1250;
	mov.u32 	%r1254, -1;
	shfl.sync.down.b32 	%r1255|%p73, %r1251, %r1230, %r1229, %r1254;
	max.s32 	%r1256, %r1251, %r1255;
	shfl.sync.down.b32 	%r1258|%p74, %r1256, %r1234, %r1229, %r1254;
	max.s32 	%r402, %r1256, %r1258;
	@%p69 bra 	$L__BB1_10;
	add.s32 	%r1259, %r400, 8;
	mul.lo.s64 	%rd42, %rd4, 132;
	mov.u64 	%rd43, _ZZ10int_stripeE3out;
	add.s64 	%rd44, %rd43, %rd42;
	mul.wide.s32 	%rd45, %r1259, 4;
	add.s64 	%rd46, %rd44, %rd45;
	st.shared.u32 	[%rd46], %r402;
$L__BB1_10:
	max.s32 	%r1260, %r1368, %r1367;
	max.s32 	%r1261, %r1260, -1073741824;
	max.s32 	%r1262, %r1364, %r1363;
	max.s32 	%r1263, %r1261, %r1262;
	max.s32 	%r1264, %r1360, %r1359;
	max.s32 	%r1265, %r1263, %r1264;
	max.s32 	%r1266, %r1356, %r1355;
	max.s32 	%r1267, %r1265, %r1266;
	max.s32 	%r1268, %r1352, %r1351;
	max.s32 	%r1269, %r1267, %r1268;
	max.s32 	%r1270, %r1348, %r1347;
	max.s32 	%r1271, %r1269, %r1270;
	max.s32 	%r1272, %r1344, %r1343;
	max.s32 	%r1273, %r1271, %r1272;
	max.s32 	%r1274, %r1340, %r1339;
	max.s32 	%r1275, %r1273, %r1274;
	mov.u32 	%r1276, 7199;
	mov.u32 	%r1277, 2;
	shfl.sync.down.b32 	%r1279|%p76, %r1275, %r1277, %r1276, %r1254;
	max.s32 	%r1280, %r1275, %r1279;
	mov.u32 	%r1281, 1;
	shfl.sync.down.b32 	%r1282|%p77, %r1280, %r1281, %r1276, %r1254;
	max.s32 	%r403, %r1280, %r1282;
	@%p69 bra 	$L__BB1_12;
	add.s32 	%r1283, %r400, 16;
	mul.lo.s64 	%rd47, %rd4, 132;
	mov.u64 	%rd48, _ZZ10int_stripeE3out;
	add.s64 	%rd49, %rd48, %rd47;
	mul.wide.s32 	%rd50, %r1283, 4;
	add.s64 	%rd51, %rd49, %rd50;
	st.shared.u32 	[%rd51], %r403;
$L__BB1_12:
	max.s32 	%r1284, %r1366, %r1365;
	max.s32 	%r1285, %r1284, -1073741824;
	max.s32 	%r1286, %r1362, %r1361;
	max.s32 	%r1287, %r1285, %r1286;
	max.s32 	%r1288, %r1358, %r1357;
	max.s32 	%r1289, %r1287, %r1288;
	max.s32 	%r1290, %r1354, %r1353;
	max.s32 	%r1291, %r1289, %r1290;
	max.s32 	%r1292, %r1350, %r1349;
	max.s32 	%r1293, %r1291, %r1292;
	max.s32 	%r1294, %r1346, %r1345;
	max.s32 	%r1295, %r1293, %r1294;
	max.s32 	%r1296, %r1342, %r1341;
	max.s32 	%r1297, %r1295, %r1296;
	max.s32 	%r1298, %r1338, %r1337;
	max.s32 	%r1299, %r1297, %r1298;
	mov.u32 	%r1302, -1;
	shfl.sync.down.b32 	%r1303|%p79, %r1299, %r1277, %r1276, %r1302;
	max.s32 	%r1304, %r1299, %r1303;
	shfl.sync.down.b32 	%r1306|%p80, %r1304, %r1281, %r1276, %r1302;
	max.s32 	%r404, %r1304, %r1306;
	@%p69 bra 	$L__BB1_14;
	add.s32 	%r1307, %r400, 24;
	mul.lo.s64 	%rd52, %rd4, 132;
	mov.u64 	%rd53, _ZZ10int_stripeE3out;
	add.s64 	%rd54, %rd53, %rd52;
	mul.wide.s32 	%rd55, %r1307, 4;
	add.s64 	%rd56, %rd54, %rd55;
	st.shared.u32 	[%rd56], %r404;
$L__BB1_14:
	ld.param.u64 	%rd65, [int_stripe_param_2];
	mov.u32 	%r1330, %ctaid.x;
	mov.u32 	%r1329, %tid.x;
	mov.u32 	%r1328, %tid.x;
	shr.s32 	%r1327, %r1328, 31;
	bar.sync 	0;
	shr.u32 	%r1310, %r1327, 29;
	add.s32 	%r1311, %r1328, %r1310;
	and.b32  	%r1312, %r1311, -8;
	sub.s32 	%r1313, %r1328, %r1312;
	shr.s32 	%r1314, %r1311, 3;
	mul.wide.s32 	%rd57, %r1313, 132;
	mov.u64 	%rd58, _ZZ10int_stripeE3out;
	add.s64 	%rd59, %rd58, %rd57;
	mul.wide.s32 	%rd60, %r1314, 4;
	add.s64 	%rd61, %rd59, %rd60;
	ld.shared.u32 	%r1315, [%rd61];
	mov.u32 	%r1316, %ctaid.y;
	shl.b32 	%r1317, %r1316, 5;
	add.s32 	%r1318, %r1317, %r1314;
	shr.s32 	%r1319, %r410, 31;
	shr.u32 	%r1320, %r1319, 26;
	add.s32 	%r1321, %r410, %r1320;
	shr.s32 	%r1322, %r1321, 6;
	shl.b32 	%r1324, %r1330, 3;
	add.s32 	%r1325, %r1313, %r1324;
	mad.lo.s32 	%r1326, %r1322, %r1318, %r1325;
	cvta.to.global.u64 	%rd62, %rd65;
	mul.wide.u32 	%rd63, %r1326, 4;
	add.s64 	%rd64, %rd62, %rd63;
	st.global.u32 	[%rd64], %r1315;
	ret;
}
	// .globl	int_settle
.visible .entry int_settle(
	.param .align 8 .b8 int_settle_param_0[72],
	.param .align 8 .b8 int_settle_param_1[72],
	.param .u64 int_settle_param_2,
	.param .u64 int_settle_param_3,
	.param .u64 int_settle_param_4,
	.param .u64 int_settle_param_5
)
{
	.reg .pred 	%p<96>;
	.reg .f32 	%f<31>;
	.reg .b32 	%r<382>;
	.reg .f64 	%fd<159>;
	.reg .b64 	%rd<90>;
	ld.param.v2.u32 	{%r104, %r105}, [int_settle_param_0+56];
	ld.param.v2.u32 	{%r106, %r107}, [int_settle_param_0+64];
	ld.param.v2.u32 	{%r108, %r109}, [int_settle_param_1+56];
	ld.param.v2.u32 	{%r110, %r111}, [int_settle_param_1+64];
	ld.param.u64 	%rd33, [int_settle_param_2];
	ld.param.u64 	%rd30, [int_settle_param_3];
	ld.param.u64 	%rd27, [int_settle_param_1+24];
	ld.param.u64 	%rd26, [int_settle_param_1+16];
	ld.param.u64 	%rd24, [int_settle_param_1];
	ld.param.f64 	%fd33, [int_settle_param_0+48];
	ld.param.u64 	%rd22, [int_settle_param_0+32];
	ld.param.u64 	%rd21, [int_settle_param_0+24];
	ld.param.u64 	%rd19, [int_settle_param_0+8];
	ld.param.u64 	%rd18, [int_settle_param_0];
	cvta.to.global.u64 	%rd1, %rd33;
	cvta.to.global.u64 	%rd2, %rd18;
	cvta.to.global.u64 	%rd3, %rd24;
	mov.u32 	%r112, %ctaid.x;
	shl.b32 	%r113, %r112, 3;
	mov.u32 	%r2, %tid.x;
	shr.u32 	%r114, %r2, 5;
	add.s32 	%r3, %r113, %r114;
	and.b32  	%r4, %r2, 31;
	setp.ge.s32 	%p8, %r3, %r104;
	@%p8 bra 	$L__BB2_48;
	shr.s32 	%r116, %r109, 31;
	shr.u32 	%r117, %r116, 26;
	add.s32 	%r118, %r109, %r117;
	shr.s32 	%r6, %r118, 6;
	mul.lo.s32 	%r119, %r6, %r3;
	cvt.s64.s32 	%rd4, %r119;
	setp.ge.s32 	%p9, %r4, %r6;
	mov.u32 	%r357, -1073741824;
	mov.u32 	%r356, %r357;
	@%p9 bra 	$L__BB2_7;
	not.b32 	%r122, %r4;
	add.s32 	%r123, %r6, %r122;
	shr.u32 	%r124, %r123, 5;
	add.s32 	%r7, %r124, 1;
	and.b32  	%r355, %r7, 3;
	setp.lt.u32 	%p10, %r123, 96;
	mov.u32 	%r356, -1073741824;
	mov.u32 	%r352, %r4;
	@%p10 bra 	$L__BB2_5;
	sub.s32 	%r349, %r7, %r355;
	mov.u32 	%r356, -1073741824;
	mov.u32 	%r352, %r4;
$L__BB2_4:
	cvt.s64.s32 	%rd34, %r352;
	add.s64 	%rd35, %rd34, %rd4;
	shl.b64 	%rd36, %rd35, 2;
	add.s64 	%rd37, %rd1, %rd36;
	ld.global.u32 	%r126, [%rd37];
	max.s32 	%r127, %r356, %r126;
	ld.global.u32 	%r128, [%rd37+128];
	max.s32 	%r129, %r127, %r128;
	ld.global.u32 	%r130, [%rd37+256];
	max.s32 	%r131, %r129, %r130;
	ld.global.u32 	%r132, [%rd37+384];
	max.s32 	%r356, %r131, %r132;
	add.s32 	%r352, %r352, 128;
	add.s32 	%r349, %r349, -4;
	setp.ne.s32 	%p11, %r349, 0;
	@%p11 bra 	$L__BB2_4;
$L__BB2_5:
	setp.eq.s32 	%p12, %r355, 0;
	@%p12 bra 	$L__BB2_7;
$L__BB2_6:
	.pragma "nounroll";
	cvt.s64.s32 	%rd38, %r352;
	add.s64 	%rd39, %rd38, %rd4;
	shl.b64 	%rd40, %rd39, 2;
	add.s64 	%rd41, %rd1, %rd40;
	ld.global.u32 	%r133, [%rd41];
	max.s32 	%r356, %r356, %r133;
	add.s32 	%r352, %r352, 32;
	add.s32 	%r355, %r355, -1;
	setp.ne.s32 	%p13, %r355, 0;
	@%p13 bra 	$L__BB2_6;
$L__BB2_7:
	mov.u32 	%r135, 31;
	mov.u32 	%r136, 16;
	mov.u32 	%r374, -1;
	shfl.sync.bfly.b32 	%r138|%p14, %r356, %r136, %r135, %r374;
	max.s32 	%r139, %r356, %r138;
	mov.u32 	%r140, 8;
	shfl.sync.bfly.b32 	%r141|%p15, %r139, %r140, %r135, %r374;
	max.s32 	%r142, %r139, %r141;
	mov.u32 	%r143, 4;
	shfl.sync.bfly.b32 	%r144|%p16, %r142, %r143, %r135, %r374;
	max.s32 	%r145, %r142, %r144;
	mov.u32 	%r146, 2;
	shfl.sync.bfly.b32 	%r147|%p17, %r145, %r146, %r135, %r374;
	max.s32 	%r148, %r145, %r147;
	mov.u32 	%r149, 1;
	shfl.sync.bfly.b32 	%r150|%p18, %r148, %r149, %r135, %r374;
	max.s32 	%r151, %r148, %r150;
	cvt.s64.s32 	%rd7, %r3;
	cvta.to.global.u64 	%rd42, %rd21;
	mul.wide.s32 	%rd43, %r3, 4;
	add.s64 	%rd44, %rd42, %rd43;
	cvta.to.global.u64 	%rd45, %rd22;
	add.s64 	%rd46, %rd45, %rd43;
	ld.global.f32 	%f1, [%rd46];
	cvt.f64.f32 	%fd35, %f1;
	cvta.to.global.u64 	%rd47, %rd30;
	ld.global.f32 	%f2, [%rd47];
	cvt.f64.f32 	%fd36, %f2;
	add.rp.f64 	%fd37, %fd35, %fd36;
	cvt.rn.f64.s32 	%fd38, %r106;
	sqrt.rp.f64 	%fd39, %fd38;
	mul.f64 	%fd40, %fd39, 0d4080000000000000;
	add.rp.f64 	%fd41, %fd37, %fd40;
	add.s32 	%r152, %r106, 16;
	cvt.rn.f64.s32 	%fd42, %r152;
	mul.f64 	%fd43, %fd42, 0d3CB0000000000000;
	mul.rp.f64 	%fd44, %fd43, %fd41;
	add.rp.f64 	%fd45, %fd37, %fd44;
	shl.b32 	%r153, %r151, 1;
	sub.s32 	%r154, %r149, %r153;
	ld.global.u32 	%r155, [%rd44];
	add.s32 	%r156, %r154, %r155;
	cvt.rn.f64.s32 	%fd46, %r156;
	sqrt.rp.f64 	%fd47, %fd46;
	add.f64 	%fd48, %fd45, %fd45;
	add.rp.f64 	%fd49, %fd47, %fd48;
	cvt.rn.f64.s32 	%fd50, %r155;
	mul.rp.f64 	%fd51, %fd49, %fd49;
	sub.rm.f64 	%fd52, %fd50, %fd51;
	mul.f64 	%fd2, %fd52, 0d3FE0000000000000;
	setp.leu.f64 	%p19, %fd2, 0dC1D0000000000000;
	@%p19 bra 	$L__BB2_9;
	cvt.rmi.s32.f64 	%r357, %fd2;
$L__BB2_9:
	setp.lt.s32 	%p20, %r109, 64;
	mov.f64 	%fd150, 0d7FF0000000000000;
	@%p20 bra 	$L__BB2_42;
	and.b32  	%r31, %r2, 15;
	shl.b32 	%r32, %r105, 2;
	shl.b32 	%r160, %r109, 2;
	cvt.s64.s32 	%rd8, %r160;
	not.b32 	%r161, %r31;
	mov.u32 	%r374, -1;
	add.s32 	%r33, %r106, %r161;
	shr.u32 	%r162, %r33, 4;
	add.s32 	%r163, %r162, 1;
	and.b32  	%r34, %r163, 3;
	mul.lo.s32 	%r35, %r106, %r3;
	add.s32 	%r164, %r31, %r35;
	mul.wide.s32 	%rd48, %r164, 4;
	add.s64 	%rd9, %rd2, %rd48;
	or.b32  	%r36, %r31, 16;
	or.b32  	%r37, %r31, 32;
	or.b32  	%r38, %r31, 48;
	shl.b32 	%r39, %r109, 3;
	mul.wide.s32 	%rd10, %r109, 4;
	cvta.to.global.u64 	%rd11, %rd19;
	cvta.to.global.u64 	%rd12, %rd26;
	cvta.to.global.u64 	%rd13, %rd27;
	shl.b32 	%r165, %r3, 2;
	cvt.s64.s32 	%rd14, %r165;
	mov.f64 	%fd150, 0d7FF0000000000000;
	mov.u32 	%r358, 0;
	shl.b64 	%rd63, %rd8, 2;
$L__BB2_11:
	add.s32 	%r42, %r358, %r4;
	setp.ge.s32 	%p21, %r42, %r6;
	mov.u32 	%r360, -1073741824;
	@%p21 bra 	$L__BB2_13;
	cvt.s64.s32 	%rd49, %r42;
	add.s64 	%rd50, %rd49, %rd4;
	shl.b64 	%rd51, %rd50, 2;
	add.s64 	%rd52, %rd1, %rd51;
	ld.global.u32 	%r360, [%rd52];
$L__BB2_13:
	setp.ge.s32 	%p22, %r360, %r357;
	setp.lt.s32 	%p23, %r42, %r6;
	and.pred  	%p24, %p23, %p22;
	mov.u32 	%r167, -1;
	vote.sync.ballot.b32 	%r361, %p24, %r167;
	setp.eq.s32 	%p26, %r361, 0;
	@%p26 bra 	$L__BB2_41;
$L__BB2_14:
	add.s32 	%r346, %r358, 1;
	brev.b32 	%r168, %r361;
	bfind.shiftamt.u32 	%r169, %r168;
	add.s32 	%r170, %r346, %r169;
	add.s32 	%r171, %r361, -1;
	and.b32  	%r49, %r171, %r361;
	shl.b32 	%r50, %r170, 6;
	add.s32 	%r51, %r50, -64;
	or.b32  	%r52, %r51, %r4;
	cvt.s64.s32 	%rd15, %r52;
	mul.wide.s32 	%rd53, %r52, 4;
	add.s64 	%rd54, %rd13, %rd53;
	ld.global.u32 	%r172, [%rd54];
	shr.s32 	%r173, %r172, 1;
	neg.s32 	%r368, %r173;
	ld.global.u32 	%r174, [%rd54+128];
	shr.s32 	%r175, %r174, 1;
	neg.s32 	%r369, %r175;
	setp.lt.s32 	%p27, %r107, 1;
	@%p27 bra 	$L__BB2_17;
	mov.u32 	%r363, 0;
	mov.u32 	%r364, %r363;
	mov.u32 	%r365, %r363;
$L__BB2_16:
	cvt.s64.s32 	%rd55, %r363;
	add.s64 	%rd56, %rd55, %rd14;
	shl.b64 	%rd57, %rd56, 3;
	add.s64 	%rd58, %rd11, %rd57;
	ld.global.v2.u32 	{%r243, %r244}, [%rd58];
	cvt.s64.s32 	%rd59, %r364;
	add.s64 	%rd60, %rd59, %rd15;
	shl.b64 	%rd61, %rd60, 2;
	add.s64 	%rd62, %rd12, %rd61;
	ld.global.u32 	%r181, [%rd62];
	// begin inline asm
	dp4a.s32.s32 %r179, %r243, %r181, %r368;
	// end inline asm
	add.s64 	%rd64, %rd62, %rd63;
	ld.global.u32 	%r185, [%rd64];
	// begin inline asm
	dp4a.s32.s32 %r183, %r244, %r185, %r179;
	// end inline asm
	ld.global.u32 	%r189, [%rd62+128];
	// begin inline asm
	dp4a.s32.s32 %r187, %r243, %r189, %r369;
	// end inline asm
	ld.global.u32 	%r193, [%rd64+128];
	// begin inline asm
	dp4a.s32.s32 %r191, %r244, %r193, %r187;
	// end inline asm
	ld.global.v2.u32 	{%r245, %r246}, [%rd58+8];
	add.s64 	%rd65, %rd62, %rd10;
	ld.global.u32 	%r197, [%rd65];
	// begin inline asm
	dp4a.s32.s32 %r195, %r245, %r197, %r183;
	// end inline asm
	add.s64 	%rd66, %rd64, %rd10;
	ld.global.u32 	%r201, [%rd66];
	// begin inline asm
	dp4a.s32.s32 %r199, %r246, %r201, %r195;
	// end inline asm
	ld.global.u32 	%r205, [%rd65+128];
)ptx"
R"ptx(	// begin inline asm
	dp4a.s32.s32 %r203, %r245, %r205, %r191;
	// end inline asm
	ld.global.u32 	%r209, [%rd66+128];
	// begin inline asm
	dp4a.s32.s32 %r207, %r246, %r209, %r203;
	// end inline asm
	ld.global.v2.u32 	{%r247, %r248}, [%rd58+16];
	add.s64 	%rd67, %rd65, %rd10;
	ld.global.u32 	%r213, [%rd67];
	// begin inline asm
	dp4a.s32.s32 %r211, %r247, %r213, %r199;
	// end inline asm
	add.s64 	%rd68, %rd66, %rd10;
	ld.global.u32 	%r217, [%rd68];
	// begin inline asm
	dp4a.s32.s32 %r215, %r248, %r217, %r211;
	// end inline asm
	ld.global.u32 	%r221, [%rd67+128];
	// begin inline asm
	dp4a.s32.s32 %r219, %r247, %r221, %r207;
	// end inline asm
	ld.global.u32 	%r225, [%rd68+128];
	// begin inline asm
	dp4a.s32.s32 %r223, %r248, %r225, %r219;
	// end inline asm
	ld.global.v2.u32 	{%r249, %r250}, [%rd58+24];
	add.s64 	%rd69, %rd67, %rd10;
	ld.global.u32 	%r229, [%rd69];
	// begin inline asm
	dp4a.s32.s32 %r227, %r249, %r229, %r215;
	// end inline asm
	add.s64 	%rd70, %rd68, %rd10;
	ld.global.u32 	%r233, [%rd70];
	// begin inline asm
	dp4a.s32.s32 %r368, %r250, %r233, %r227;
	// end inline asm
	ld.global.u32 	%r237, [%rd69+128];
	// begin inline asm
	dp4a.s32.s32 %r235, %r249, %r237, %r223;
	// end inline asm
	ld.global.u32 	%r241, [%rd70+128];
	// begin inline asm
	dp4a.s32.s32 %r369, %r250, %r241, %r235;
	// end inline asm
	add.s32 	%r364, %r364, %r39;
	add.s32 	%r363, %r363, %r32;
	add.s32 	%r365, %r365, 1;
	setp.lt.s32 	%p28, %r365, %r107;
	@%p28 bra 	$L__BB2_16;
$L__BB2_17:
	cvt.u32.u64 	%r251, %rd15;
	setp.lt.s32 	%p29, %r251, %r108;
	setp.ge.s32 	%p30, %r368, %r357;
	and.pred  	%p31, %p29, %p30;
	mov.u32 	%r252, -1;
	vote.sync.ballot.b32 	%r370, %p31, %r252;
	setp.eq.s32 	%p33, %r370, 0;
	@%p33 bra 	$L__BB2_28;
$L__BB2_18:
	brev.b32 	%r333, %r361;
	bfind.shiftamt.u32 	%r332, %r333;
	add.s32 	%r331, %r358, 1;
	add.s32 	%r330, %r331, %r332;
	shl.b32 	%r329, %r330, 6;
	add.s32 	%r328, %r329, -64;
	brev.b32 	%r253, %r370;
	bfind.shiftamt.u32 	%r254, %r253;
	add.s32 	%r255, %r370, -1;
	and.b32  	%r256, %r255, %r370;
	setp.eq.s32 	%p34, %r256, 0;
	brev.b32 	%r257, %r256;
	bfind.shiftamt.u32 	%r258, %r257;
	add.s32 	%r259, %r256, -1;
	and.b32  	%r370, %r259, %r256;
	setp.lt.u32 	%p35, %r4, 16;
	or.pred  	%p36, %p35, %p34;
	selp.b32 	%r260, %r254, %r258, %p36;
	add.s32 	%r71, %r328, %r260;
	setp.ge.s32 	%p37, %r31, %r106;
	mov.f64 	%fd149, 0d0000000000000000;
	@%p37 bra 	$L__BB2_25;
	setp.eq.s32 	%p38, %r34, 0;
	mul.lo.s32 	%r72, %r71, %r110;
	mov.f64 	%fd149, 0d0000000000000000;
	mov.u32 	%r372, %r31;
	@%p38 bra 	$L__BB2_23;
	setp.eq.s32 	%p39, %r34, 1;
	ld.global.f32 	%f3, [%rd9];
	cvt.f64.f32 	%fd58, %f3;
	add.s32 	%r261, %r31, %r72;
	mul.wide.s32 	%rd71, %r261, 4;
	add.s64 	%rd16, %rd3, %rd71;
	ld.global.f32 	%f4, [%rd16];
	cvt.f64.f32 	%fd59, %f4;
	sub.rn.f64 	%fd60, %fd58, %fd59;
	mul.rn.f64 	%fd61, %fd60, %fd33;
	mov.f64 	%fd62, 0d0000000000000000;
	fma.rn.f64 	%fd149, %fd61, %fd61, %fd62;
	mov.u32 	%r372, %r36;
	@%p39 bra 	$L__BB2_23;
	setp.eq.s32 	%p40, %r34, 2;
	ld.global.f32 	%f5, [%rd9+64];
	cvt.f64.f32 	%fd63, %f5;
	ld.global.f32 	%f6, [%rd16+64];
	cvt.f64.f32 	%fd64, %f6;
	sub.rn.f64 	%fd65, %fd63, %fd64;
	mul.rn.f64 	%fd66, %fd65, %fd33;
	fma.rn.f64 	%fd149, %fd66, %fd66, %fd149;
	mov.u32 	%r372, %r37;
	@%p40 bra 	$L__BB2_23;
	ld.global.f32 	%f7, [%rd9+128];
	cvt.f64.f32 	%fd67, %f7;
	ld.global.f32 	%f8, [%rd16+128];
	cvt.f64.f32 	%fd68, %f8;
	sub.rn.f64 	%fd69, %fd67, %fd68;
	mul.rn.f64 	%fd70, %fd69, %fd33;
	fma.rn.f64 	%fd149, %fd70, %fd70, %fd149;
	mov.u32 	%r372, %r38;
$L__BB2_23:
	setp.lt.u32 	%p41, %r33, 48;
	@%p41 bra 	$L__BB2_25;
$L__BB2_24:
	add.s32 	%r262, %r372, %r35;
	mul.wide.s32 	%rd72, %r262, 4;
	add.s64 	%rd73, %rd2, %rd72;
	ld.global.f32 	%f9, [%rd73];
	cvt.f64.f32 	%fd71, %f9;
	add.s32 	%r263, %r372, %r72;
	mul.wide.s32 	%rd74, %r263, 4;
	add.s64 	%rd75, %rd3, %rd74;
	ld.global.f32 	%f10, [%rd75];
	cvt.f64.f32 	%fd72, %f10;
	sub.rn.f64 	%fd73, %fd71, %fd72;
	mul.rn.f64 	%fd74, %fd73, %fd33;
	fma.rn.f64 	%fd75, %fd74, %fd74, %fd149;
	ld.global.f32 	%f11, [%rd73+64];
	cvt.f64.f32 	%fd76, %f11;
	ld.global.f32 	%f12, [%rd75+64];
	cvt.f64.f32 	%fd77, %f12;
	sub.rn.f64 	%fd78, %fd76, %fd77;
	mul.rn.f64 	%fd79, %fd78, %fd33;
	fma.rn.f64 	%fd80, %fd79, %fd79, %fd75;
	ld.global.f32 	%f13, [%rd73+128];
	cvt.f64.f32 	%fd81, %f13;
	ld.global.f32 	%f14, [%rd75+128];
	cvt.f64.f32 	%fd82, %f14;
	sub.rn.f64 	%fd83, %fd81, %fd82;
	mul.rn.f64 	%fd84, %fd83, %fd33;
	fma.rn.f64 	%fd85, %fd84, %fd84, %fd80;
	ld.global.f32 	%f15, [%rd73+192];
	cvt.f64.f32 	%fd86, %f15;
	ld.global.f32 	%f16, [%rd75+192];
	cvt.f64.f32 	%fd87, %f16;
	sub.rn.f64 	%fd88, %fd86, %fd87;
	mul.rn.f64 	%fd89, %fd88, %fd33;
	fma.rn.f64 	%fd149, %fd89, %fd89, %fd85;
	add.s32 	%r372, %r372, 64;
	setp.lt.s32 	%p42, %r372, %r106;
	@%p42 bra 	$L__BB2_24;
$L__BB2_25:
	// begin inline asm
	mov.b64 {%r264,%r265}, %fd149;
	// end inline asm
	mov.u32 	%r280, 2;
	mov.u32 	%r281, 4127;
	mov.u32 	%r282, 8;
	mov.u32 	%r283, -1;
	shfl.sync.down.b32 	%r267|%p44, %r265, %r282, %r281, %r283;
	shfl.sync.down.b32 	%r266|%p45, %r264, %r282, %r281, %r283;
	// begin inline asm
	mov.b64 %fd91, {%r266,%r267};
	// end inline asm
	add.rn.f64 	%fd92, %fd149, %fd91;
	// begin inline asm
	mov.b64 {%r268,%r269}, %fd92;
	// end inline asm
	mov.u32 	%r284, 4;
	shfl.sync.down.b32 	%r271|%p46, %r269, %r284, %r281, %r283;
	shfl.sync.down.b32 	%r270|%p47, %r268, %r284, %r281, %r283;
	// begin inline asm
	mov.b64 %fd93, {%r270,%r271};
	// end inline asm
	add.rn.f64 	%fd94, %fd92, %fd93;
	// begin inline asm
	mov.b64 {%r272,%r273}, %fd94;
	// end inline asm
	shfl.sync.down.b32 	%r275|%p48, %r273, %r280, %r281, %r283;
	shfl.sync.down.b32 	%r274|%p49, %r272, %r280, %r281, %r283;
	// begin inline asm
	mov.b64 %fd95, {%r274,%r275};
	// end inline asm
	add.rn.f64 	%fd96, %fd94, %fd95;
	// begin inline asm
	mov.b64 {%r276,%r277}, %fd96;
	// end inline asm
	mov.u32 	%r285, 1;
	shfl.sync.down.b32 	%r279|%p50, %r277, %r285, %r281, %r283;
	shfl.sync.down.b32 	%r278|%p51, %r276, %r285, %r281, %r283;
	// begin inline asm
	mov.b64 %fd97, {%r278,%r279};
	// end inline asm
	add.rn.f64 	%fd14, %fd96, %fd97;
	setp.lt.f64 	%p52, %fd14, %fd150;
	mov.pred 	%p93, -1;
	@%p52 bra 	$L__BB2_27;
	setp.eq.f64 	%p53, %fd14, %fd150;
	setp.lt.s32 	%p54, %r71, %r374;
	and.pred  	%p93, %p54, %p53;
$L__BB2_27:
	selp.f64 	%fd150, %fd14, %fd150, %p93;
	selp.b32 	%r374, %r71, %r374, %p93;
	setp.ne.s32 	%p55, %r370, 0;
	@%p55 bra 	$L__BB2_18;
$L__BB2_28:
	brev.b32 	%r340, %r361;
	bfind.shiftamt.u32 	%r339, %r340;
	add.s32 	%r338, %r358, 1;
	add.s32 	%r337, %r338, %r339;
	shl.b32 	%r336, %r337, 6;
	add.s32 	%r335, %r336, -64;
	or.b32  	%r334, %r335, %r4;
	setp.ge.s32 	%p56, %r369, %r357;
	add.s32 	%r286, %r334, 32;
	setp.lt.s32 	%p57, %r286, %r108;
	and.pred  	%p58, %p57, %p56;
	vote.sync.ballot.b32 	%r375, %p58, %r252;
	setp.eq.s32 	%p60, %r375, 0;
	@%p60 bra 	$L__BB2_40;
	brev.b32 	%r345, %r361;
	bfind.shiftamt.u32 	%r344, %r345;
	add.s32 	%r343, %r358, 1;
	add.s32 	%r342, %r343, %r344;
	shl.b32 	%r341, %r342, 6;
	add.s32 	%r79, %r341, -32;
$L__BB2_30:
	brev.b32 	%r288, %r375;
	bfind.shiftamt.u32 	%r289, %r288;
	add.s32 	%r290, %r375, -1;
	and.b32  	%r291, %r290, %r375;
	setp.eq.s32 	%p61, %r291, 0;
	brev.b32 	%r292, %r291;
	bfind.shiftamt.u32 	%r293, %r292;
	add.s32 	%r294, %r291, -1;
	and.b32  	%r375, %r294, %r291;
	setp.lt.u32 	%p62, %r4, 16;
	or.pred  	%p63, %p62, %p61;
	selp.b32 	%r295, %r289, %r293, %p63;
	add.s32 	%r83, %r79, %r295;
	setp.ge.s32 	%p64, %r31, %r106;
	mov.f64 	%fd155, 0d0000000000000000;
	@%p64 bra 	$L__BB2_37;
	setp.eq.s32 	%p65, %r34, 0;
	mul.lo.s32 	%r84, %r83, %r110;
	mov.f64 	%fd155, 0d0000000000000000;
	mov.u32 	%r377, %r31;
	@%p65 bra 	$L__BB2_35;
	setp.eq.s32 	%p66, %r34, 1;
	ld.global.f32 	%f17, [%rd9];
	cvt.f64.f32 	%fd101, %f17;
	add.s32 	%r296, %r31, %r84;
	mul.wide.s32 	%rd76, %r296, 4;
	add.s64 	%rd17, %rd3, %rd76;
	ld.global.f32 	%f18, [%rd17];
	cvt.f64.f32 	%fd102, %f18;
	sub.rn.f64 	%fd103, %fd101, %fd102;
	mul.rn.f64 	%fd104, %fd103, %fd33;
	mov.f64 	%fd105, 0d0000000000000000;
	fma.rn.f64 	%fd155, %fd104, %fd104, %fd105;
	mov.u32 	%r377, %r36;
	@%p66 bra 	$L__BB2_35;
	setp.eq.s32 	%p67, %r34, 2;
	ld.global.f32 	%f19, [%rd9+64];
	cvt.f64.f32 	%fd106, %f19;
	ld.global.f32 	%f20, [%rd17+64];
	cvt.f64.f32 	%fd107, %f20;
	sub.rn.f64 	%fd108, %fd106, %fd107;
	mul.rn.f64 	%fd109, %fd108, %fd33;
	fma.rn.f64 	%fd155, %fd109, %fd109, %fd155;
	mov.u32 	%r377, %r37;
	@%p67 bra 	$L__BB2_35;
	ld.global.f32 	%f21, [%rd9+128];
	cvt.f64.f32 	%fd110, %f21;
	ld.global.f32 	%f22, [%rd17+128];
	cvt.f64.f32 	%fd111, %f22;
	sub.rn.f64 	%fd112, %fd110, %fd111;
	mul.rn.f64 	%fd113, %fd112, %fd33;
	fma.rn.f64 	%fd155, %fd113, %fd113, %fd155;
	mov.u32 	%r377, %r38;
$L__BB2_35:
	setp.lt.u32 	%p68, %r33, 48;
	@%p68 bra 	$L__BB2_37;
$L__BB2_36:
	add.s32 	%r297, %r377, %r35;
	mul.wide.s32 	%rd77, %r297, 4;
	add.s64 	%rd78, %rd2, %rd77;
	ld.global.f32 	%f23, [%rd78];
	cvt.f64.f32 	%fd114, %f23;
	add.s32 	%r298, %r377, %r84;
	mul.wide.s32 	%rd79, %r298, 4;
	add.s64 	%rd80, %rd3, %rd79;
	ld.global.f32 	%f24, [%rd80];
	cvt.f64.f32 	%fd115, %f24;
	sub.rn.f64 	%fd116, %fd114, %fd115;
	mul.rn.f64 	%fd117, %fd116, %fd33;
	fma.rn.f64 	%fd118, %fd117, %fd117, %fd155;
	ld.global.f32 	%f25, [%rd78+64];
	cvt.f64.f32 	%fd119, %f25;
	ld.global.f32 	%f26, [%rd80+64];
	cvt.f64.f32 	%fd120, %f26;
	sub.rn.f64 	%fd121, %fd119, %fd120;
	mul.rn.f64 	%fd122, %fd121, %fd33;
	fma.rn.f64 	%fd123, %fd122, %fd122, %fd118;
	ld.global.f32 	%f27, [%rd78+128];
	cvt.f64.f32 	%fd124, %f27;
	ld.global.f32 	%f28, [%rd80+128];
	cvt.f64.f32 	%fd125, %f28;
	sub.rn.f64 	%fd126, %fd124, %fd125;
	mul.rn.f64 	%fd127, %fd126, %fd33;
	fma.rn.f64 	%fd128, %fd127, %fd127, %fd123;
	ld.global.f32 	%f29, [%rd78+192];
	cvt.f64.f32 	%fd129, %f29;
	ld.global.f32 	%f30, [%rd80+192];
	cvt.f64.f32 	%fd130, %f30;
	sub.rn.f64 	%fd131, %fd129, %fd130;
	mul.rn.f64 	%fd132, %fd131, %fd33;
	fma.rn.f64 	%fd155, %fd132, %fd132, %fd128;
	add.s32 	%r377, %r377, 64;
	setp.lt.s32 	%p69, %r377, %r106;
	@%p69 bra 	$L__BB2_36;
$L__BB2_37:
	// begin inline asm
	mov.b64 {%r299,%r300}, %fd155;
	// end inline asm
	mov.u32 	%r315, 2;
	mov.u32 	%r316, 4127;
	mov.u32 	%r317, 8;
	mov.u32 	%r318, -1;
	shfl.sync.down.b32 	%r302|%p71, %r300, %r317, %r316, %r318;
	shfl.sync.down.b32 	%r301|%p72, %r299, %r317, %r316, %r318;
	// begin inline asm
	mov.b64 %fd134, {%r301,%r302};
	// end inline asm
	add.rn.f64 	%fd135, %fd155, %fd134;
	// begin inline asm
	mov.b64 {%r303,%r304}, %fd135;
	// end inline asm
	mov.u32 	%r319, 4;
	shfl.sync.down.b32 	%r306|%p73, %r304, %r319, %r316, %r318;
	shfl.sync.down.b32 	%r305|%p74, %r303, %r319, %r316, %r318;
	// begin inline asm
	mov.b64 %fd136, {%r305,%r306};
	// end inline asm
	add.rn.f64 	%fd137, %fd135, %fd136;
	// begin inline asm
	mov.b64 {%r307,%r308}, %fd137;
	// end inline asm
	shfl.sync.down.b32 	%r310|%p75, %r308, %r315, %r316, %r318;
	shfl.sync.down.b32 	%r309|%p76, %r307, %r315, %r316, %r318;
	// begin inline asm
	mov.b64 %fd138, {%r309,%r310};
	// end inline asm
	add.rn.f64 	%fd139, %fd137, %fd138;
	// begin inline asm
	mov.b64 {%r311,%r312}, %fd139;
	// end inline asm
	mov.u32 	%r320, 1;
	shfl.sync.down.b32 	%r314|%p77, %r312, %r320, %r316, %r318;
	shfl.sync.down.b32 	%r313|%p78, %r311, %r320, %r316, %r318;
	// begin inline asm
	mov.b64 %fd140, {%r313,%r314};
	// end inline asm
	add.rn.f64 	%fd26, %fd139, %fd140;
	setp.lt.f64 	%p79, %fd26, %fd150;
	mov.pred 	%p94, -1;
	@%p79 bra 	$L__BB2_39;
	setp.eq.f64 	%p80, %fd26, %fd150;
	setp.lt.s32 	%p81, %r83, %r374;
	and.pred  	%p94, %p81, %p80;
$L__BB2_39:
	selp.f64 	%fd150, %fd26, %fd150, %p94;
	selp.b32 	%r374, %r83, %r374, %p94;
	setp.ne.s32 	%p82, %r375, 0;
	@%p82 bra 	$L__BB2_30;
$L__BB2_40:
	setp.ne.s32 	%p83, %r49, 0;
	mov.u32 	%r361, %r49;
	@%p83 bra 	$L__BB2_14;
$L__BB2_41:
	add.s32 	%r358, %r358, 32;
	setp.lt.s32 	%p84, %r358, %r6;
	@%p84 bra 	$L__BB2_11;
$L__BB2_42:
	// begin inline asm
	mov.b64 {%r321,%r322}, %fd150;
	// end inline asm
)ptx"
R"ptx(	mov.u32 	%r325, 31;
	mov.u32 	%r326, 16;
	mov.u32 	%r327, -1;
	shfl.sync.idx.b32 	%r324|%p85, %r322, %r326, %r325, %r327;
	shfl.sync.idx.b32 	%r323|%p86, %r321, %r326, %r325, %r327;
	// begin inline asm
	mov.b64 %fd142, {%r323,%r324};
	// end inline asm
	shfl.sync.idx.b32 	%r93|%p5, %r374, %r326, %r325, %r327;
	setp.ne.s32 	%p87, %r4, 0;
	@%p87 bra 	$L__BB2_48;
	setp.lt.f64 	%p89, %fd142, %fd150;
	mov.pred 	%p95, -1;
	@%p89 bra 	$L__BB2_45;
	setp.eq.f64 	%p90, %fd142, %fd150;
	setp.lt.s32 	%p91, %r93, %r374;
	and.pred  	%p95, %p90, %p91;
$L__BB2_45:
	ld.param.u64 	%rd87, [int_settle_param_5];
	selp.f64 	%fd32, %fd142, %fd150, %p95;
	selp.b32 	%r95, %r93, %r374, %p95;
	setp.eq.s64 	%p92, %rd87, 0;
	@%p92 bra 	$L__BB2_47;
	ld.param.u64 	%rd88, [int_settle_param_5];
	cvta.to.global.u64 	%rd81, %rd88;
	shl.b64 	%rd82, %rd7, 3;
	add.s64 	%rd83, %rd81, %rd82;
	st.global.f64 	[%rd83], %fd32;
$L__BB2_47:
	ld.param.u64 	%rd89, [int_settle_param_4];
	cvta.to.global.u64 	%rd84, %rd89;
	shl.b64 	%rd85, %rd7, 2;
	add.s64 	%rd86, %rd84, %rd85;
	st.global.u32 	[%rd86], %r95;
$L__BB2_48:
	ret;
}
	// .globl	refine
.visible .entry refine(
	.param .u64 refine_param_0,
	.param .u64 refine_param_1,
	.param .u32 refine_param_2,
	.param .f64 refine_param_3,
	.param .u64 refine_param_4,
	.param .u64 refine_param_5,
	.param .u32 refine_param_6,
	.param .u32 refine_param_7,
	.param .u32 refine_param_8,
	.param .u64 refine_param_9,
	.param .u64 refine_param_10
)
{
	.reg .pred 	%p<52>;
	.reg .b32 	%r<123>;
	.reg .f64 	%fd<74>;
	.reg .b64 	%rd<147>;
	// demoted variable
	.shared .align 4 .b8 _ZZ6refineE3ids[2048];
	// demoted variable
	.shared .align 8 .b8 _ZZ6refineE3key[4096];
	ld.param.u64 	%rd58, [refine_param_0];
	ld.param.u64 	%rd56, [refine_param_1];
	ld.param.u32 	%r46, [refine_param_2];
	ld.param.f64 	%fd14, [refine_param_3];
	ld.param.u64 	%rd57, [refine_param_4];
	ld.param.u64 	%rd59, [refine_param_5];
	ld.param.u32 	%r47, [refine_param_6];
	ld.param.u32 	%r48, [refine_param_7];
	ld.param.u32 	%r49, [refine_param_8];
	cvta.to.global.u64 	%rd1, %rd58;
	cvta.to.global.u64 	%rd2, %rd56;
	mov.u32 	%r121, %tid.x;
	and.b32  	%r2, %r121, 15;
	mov.u32 	%r50, %ctaid.x;
	cvt.s64.s32 	%rd5, %r50;
	cvta.to.global.u64 	%rd62, %rd59;
	mul.wide.s32 	%rd63, %r50, 4;
	add.s64 	%rd6, %rd62, %rd63;
	ld.global.u32 	%r3, [%rd6];
	setp.gt.u32 	%p3, %r3, 512;
	setp.gt.u32 	%p4, %r3, %r48;
	or.pred  	%p5, %p3, %p4;
	@%p5 bra 	$L__BB3_41;
	bra.uni 	$L__BB3_1;
$L__BB3_41:
	setp.ne.s32 	%p49, %r121, 0;
	@%p49 bra 	$L__BB3_43;
	add.s32 	%r106, %r48, 1;
	st.global.u32 	[%rd6], %r106;
	bra.uni 	$L__BB3_43;
$L__BB3_1:
	cvt.u32.u64 	%r51, %rd5;
	add.s32 	%r52, %r51, %r47;
	cvt.s64.s32 	%rd7, %r52;
	cvt.s64.s32 	%rd8, %r46;
	mul.wide.s32 	%rd9, %r52, %r46;
	setp.lt.u32 	%p6, %r3, 257;
	selp.b32 	%r53, 256, 512, %p6;
	setp.lt.u32 	%p7, %r3, 129;
	selp.b32 	%r4, 128, %r53, %p7;
	setp.ge.s32 	%p8, %r121, %r4;
	@%p8 bra 	$L__BB3_8;
	not.b32 	%r54, %r121;
	add.s32 	%r5, %r4, %r54;
	shr.u32 	%r55, %r5, 8;
	add.s32 	%r56, %r55, 1;
	and.b32  	%r110, %r56, 3;
	setp.eq.s32 	%p9, %r110, 0;
	mov.u32 	%r111, %r121;
	@%p9 bra 	$L__BB3_5;
	mov.u64 	%rd65, _ZZ6refineE3ids;
	mov.u64 	%rd68, _ZZ6refineE3key;
	mov.u32 	%r111, %r121;
$L__BB3_4:
	.pragma "nounroll";
	mul.wide.s32 	%rd64, %r111, 4;
	add.s64 	%rd66, %rd65, %rd64;
	mov.u32 	%r57, -1;
	st.shared.u32 	[%rd66], %r57;
	mul.wide.s32 	%rd67, %r111, 8;
	add.s64 	%rd69, %rd68, %rd67;
	mov.u64 	%rd70, 9218868437227405312;
	st.shared.u64 	[%rd69], %rd70;
	add.s32 	%r111, %r111, 256;
	add.s32 	%r110, %r110, -1;
	setp.ne.s32 	%p10, %r110, 0;
	@%p10 bra 	$L__BB3_4;
$L__BB3_5:
	setp.lt.u32 	%p11, %r5, 768;
	@%p11 bra 	$L__BB3_8;
	mov.u64 	%rd72, _ZZ6refineE3ids;
	mov.u64 	%rd75, _ZZ6refineE3key;
$L__BB3_7:
	mul.wide.s32 	%rd71, %r111, 4;
	add.s64 	%rd73, %rd72, %rd71;
	mov.u32 	%r58, -1;
	st.shared.u32 	[%rd73], %r58;
	mul.wide.s32 	%rd74, %r111, 8;
	add.s64 	%rd76, %rd75, %rd74;
	mov.u64 	%rd77, 9218868437227405312;
	st.shared.u64 	[%rd76], %rd77;
	st.shared.u32 	[%rd73+1024], %r58;
	st.shared.u64 	[%rd76+2048], %rd77;
	st.shared.u32 	[%rd73+2048], %r58;
	st.shared.u64 	[%rd76+4096], %rd77;
	st.shared.u32 	[%rd73+3072], %r58;
	st.shared.u64 	[%rd76+6144], %rd77;
	add.s32 	%r111, %r111, 1024;
	setp.lt.s32 	%p12, %r111, %r4;
	@%p12 bra 	$L__BB3_7;
$L__BB3_8:
	bar.sync 	0;
	add.s32 	%r59, %r3, 15;
	and.b32  	%r14, %r59, -16;
	shr.s32 	%r60, %r121, 31;
	shr.u32 	%r61, %r60, 28;
	add.s32 	%r62, %r121, %r61;
	shr.s32 	%r113, %r62, 4;
	setp.ge.s32 	%p13, %r113, %r14;
	@%p13 bra 	$L__BB3_25;
	cvt.s64.s32 	%rd78, %r48;
	mul.lo.s64 	%rd10, %rd78, %rd5;
	shl.b64 	%rd79, %rd7, 3;
	add.s64 	%rd11, %rd2, %rd79;
	not.b32 	%r63, %r2;
	add.s32 	%r16, %r63, %r46;
	shr.u32 	%r64, %r16, 4;
	add.s32 	%r65, %r64, 1;
	and.b32  	%r17, %r65, 3;
	cvt.u64.u32 	%rd12, %r2;
	add.s64 	%rd80, %rd9, %rd12;
	shl.b64 	%rd81, %rd80, 3;
	add.s64 	%rd13, %rd1, %rd81;
	or.b32  	%r18, %r2, 16;
	or.b32  	%r19, %r2, 32;
	or.b32  	%r20, %r2, 48;
	add.s64 	%rd14, %rd1, 256;
	cvta.to.global.u64 	%rd15, %rd57;
$L__BB3_10:
	setp.ge.s32 	%p14, %r113, %r3;
	mov.u32 	%r114, 0;
	@%p14 bra 	$L__BB3_12;
	cvt.s64.s32 	%rd82, %r113;
	add.s64 	%rd83, %rd10, %rd82;
	shl.b64 	%rd84, %rd83, 2;
	add.s64 	%rd85, %rd15, %rd84;
	ld.global.u32 	%r114, [%rd85];
$L__BB3_12:
	cvt.u64.u32 	%rd16, %r114;
	mul.lo.s64 	%rd17, %rd16, %rd8;
	setp.ge.s32 	%p15, %r2, %r46;
	mov.f64 	%fd72, 0d0000000000000000;
	@%p15 bra 	$L__BB3_20;
	setp.eq.s32 	%p16, %r17, 0;
	mov.f64 	%fd72, 0d0000000000000000;
	mov.u32 	%r115, %r2;
	@%p16 bra 	$L__BB3_17;
	setp.eq.s32 	%p17, %r17, 1;
	add.s64 	%rd86, %rd17, %rd12;
	shl.b64 	%rd87, %rd86, 3;
	add.s64 	%rd18, %rd1, %rd87;
	ld.global.f64 	%fd18, [%rd18];
	ld.global.f64 	%fd19, [%rd13];
	sub.rn.f64 	%fd20, %fd19, %fd18;
	mul.rn.f64 	%fd21, %fd20, %fd14;
	mov.f64 	%fd22, 0d0000000000000000;
	fma.rn.f64 	%fd72, %fd21, %fd21, %fd22;
	mov.u32 	%r115, %r18;
	@%p17 bra 	$L__BB3_17;
	setp.eq.s32 	%p18, %r17, 2;
	ld.global.f64 	%fd23, [%rd18+128];
	ld.global.f64 	%fd24, [%rd13+128];
	sub.rn.f64 	%fd25, %fd24, %fd23;
	mul.rn.f64 	%fd26, %fd25, %fd14;
	fma.rn.f64 	%fd72, %fd26, %fd26, %fd72;
	mov.u32 	%r115, %r19;
	@%p18 bra 	$L__BB3_17;
	ld.global.f64 	%fd27, [%rd18+256];
	ld.global.f64 	%fd28, [%rd13+256];
	sub.rn.f64 	%fd29, %fd28, %fd27;
	mul.rn.f64 	%fd30, %fd29, %fd14;
	fma.rn.f64 	%fd72, %fd30, %fd30, %fd72;
	mov.u32 	%r115, %r20;
$L__BB3_17:
	setp.lt.u32 	%p19, %r16, 48;
	@%p19 bra 	$L__BB3_20;
	cvt.u64.u32 	%rd88, %r115;
	add.s64 	%rd89, %rd17, %rd88;
	shl.b64 	%rd90, %rd89, 3;
	add.s64 	%rd138, %rd14, %rd90;
	add.s64 	%rd91, %rd9, %rd88;
	shl.b64 	%rd92, %rd91, 3;
	add.s64 	%rd137, %rd14, %rd92;
$L__BB3_19:
	ld.global.f64 	%fd31, [%rd138+-256];
	ld.global.f64 	%fd32, [%rd137+-256];
	sub.rn.f64 	%fd33, %fd32, %fd31;
	mul.rn.f64 	%fd34, %fd33, %fd14;
	fma.rn.f64 	%fd35, %fd34, %fd34, %fd72;
	ld.global.f64 	%fd36, [%rd138+-128];
	ld.global.f64 	%fd37, [%rd137+-128];
	sub.rn.f64 	%fd38, %fd37, %fd36;
	mul.rn.f64 	%fd39, %fd38, %fd14;
	fma.rn.f64 	%fd40, %fd39, %fd39, %fd35;
	ld.global.f64 	%fd41, [%rd138];
	ld.global.f64 	%fd42, [%rd137];
	sub.rn.f64 	%fd43, %fd42, %fd41;
	mul.rn.f64 	%fd44, %fd43, %fd14;
	fma.rn.f64 	%fd45, %fd44, %fd44, %fd40;
	ld.global.f64 	%fd46, [%rd138+128];
	ld.global.f64 	%fd47, [%rd137+128];
	sub.rn.f64 	%fd48, %fd47, %fd46;
	mul.rn.f64 	%fd49, %fd48, %fd14;
	fma.rn.f64 	%fd72, %fd49, %fd49, %fd45;
	add.s64 	%rd138, %rd138, 512;
	add.s64 	%rd137, %rd137, 512;
	add.s32 	%r115, %r115, 64;
	setp.lt.s32 	%p20, %r115, %r46;
	@%p20 bra 	$L__BB3_19;
$L__BB3_20:
	setp.ge.s32 	%p50, %r113, %r3;
	// begin inline asm
	mov.b64 {%r67,%r68}, %fd72;
	// end inline asm
	mov.u32 	%r83, 2;
	mov.u32 	%r84, 4127;
	mov.u32 	%r85, 8;
	mov.u32 	%r86, -1;
	shfl.sync.down.b32 	%r70|%p21, %r68, %r85, %r84, %r86;
	shfl.sync.down.b32 	%r69|%p22, %r67, %r85, %r84, %r86;
	// begin inline asm
	mov.b64 %fd51, {%r69,%r70};
	// end inline asm
	add.rn.f64 	%fd52, %fd72, %fd51;
	// begin inline asm
	mov.b64 {%r71,%r72}, %fd52;
	// end inline asm
	mov.u32 	%r87, 4;
	shfl.sync.down.b32 	%r74|%p23, %r72, %r87, %r84, %r86;
	shfl.sync.down.b32 	%r73|%p24, %r71, %r87, %r84, %r86;
	// begin inline asm
	mov.b64 %fd53, {%r73,%r74};
	// end inline asm
	add.rn.f64 	%fd54, %fd52, %fd53;
	// begin inline asm
	mov.b64 {%r75,%r76}, %fd54;
	// end inline asm
	shfl.sync.down.b32 	%r78|%p25, %r76, %r83, %r84, %r86;
	shfl.sync.down.b32 	%r77|%p26, %r75, %r83, %r84, %r86;
	// begin inline asm
	mov.b64 %fd55, {%r77,%r78};
	// end inline asm
	add.rn.f64 	%fd56, %fd54, %fd55;
	// begin inline asm
	mov.b64 {%r79,%r80}, %fd56;
	// end inline asm
	mov.u32 	%r88, 1;
	shfl.sync.down.b32 	%r82|%p27, %r80, %r88, %r84, %r86;
	shfl.sync.down.b32 	%r81|%p28, %r79, %r88, %r84, %r86;
	// begin inline asm
	mov.b64 %fd57, {%r81,%r82};
	// end inline asm
	add.rn.f64 	%fd9, %fd56, %fd57;
	setp.ne.s32 	%p29, %r2, 0;
	or.pred  	%p31, %p29, %p50;
	@%p31 bra 	$L__BB3_24;
	setp.eq.s64 	%p32, %rd56, 0;
	cvt.s64.s32 	%rd26, %r113;
	mul.wide.s32 	%rd93, %r113, 4;
	mov.u64 	%rd94, _ZZ6refineE3ids;
	add.s64 	%rd95, %rd94, %rd93;
	st.shared.u32 	[%rd95], %r114;
	mov.f64 	%fd73, 0d0000000000000000;
	@%p32 bra 	$L__BB3_23;
	cvt.u64.u32 	%rd130, %r114;
	ld.global.f64 	%fd59, [%rd11];
	shl.b64 	%rd96, %rd130, 3;
	add.s64 	%rd97, %rd2, %rd96;
	ld.global.f64 	%fd60, [%rd97];
	add.f64 	%fd73, %fd59, %fd60;
$L__BB3_23:
	shl.b64 	%rd98, %rd26, 3;
	mov.u64 	%rd99, _ZZ6refineE3key;
	add.s64 	%rd100, %rd99, %rd98;
	add.f64 	%fd61, %fd9, %fd73;
	st.shared.f64 	[%rd100], %fd61;
$L__BB3_24:
	add.s32 	%r113, %r113, 16;
	setp.lt.s32 	%p33, %r113, %r14;
	@%p33 bra 	$L__BB3_10;
$L__BB3_25:
	bar.sync 	0;
	shr.u32 	%r28, %r4, 1;
	mov.u32 	%r117, 2;
	mov.u64 	%rd143, _ZZ6refineE3key;
	mov.u64 	%rd105, _ZZ6refineE3ids;
$L__BB3_26:
	add.s32 	%r90, %r117, 1;
	setp.lt.u32 	%p34, %r90, 3;
	@%p34 bra 	$L__BB3_33;
	shr.u32 	%r91, %r117, 31;
	add.s32 	%r92, %r117, %r91;
	shr.s32 	%r118, %r92, 1;
$L__BB3_28:
	setp.ge.s32 	%p35, %r121, %r28;
	@%p35 bra 	$L__BB3_32;
	neg.s32 	%r93, %r118;
	and.b32  	%r94, %r121, %r93;
	add.s32 	%r32, %r94, %r121;
	mul.wide.s32 	%rd101, %r32, 8;
	add.s64 	%rd27, %rd143, %rd101;
	mul.wide.s32 	%rd103, %r118, 8;
	add.s64 	%rd28, %rd27, %rd103;
	mul.wide.s32 	%rd104, %r32, 4;
	add.s64 	%rd29, %rd105, %rd104;
	ld.shared.u32 	%r33, [%rd29];
	mul.wide.s32 	%rd106, %r118, 4;
	add.s64 	%rd30, %rd29, %rd106;
	ld.shared.u32 	%r34, [%rd30];
	ld.shared.f64 	%fd12, [%rd28];
	ld.shared.f64 	%fd13, [%rd27];
	setp.lt.f64 	%p37, %fd12, %fd13;
	mov.pred 	%p51, -1;
	@%p37 bra 	$L__BB3_31;
	setp.eq.f64 	%p38, %fd13, %fd12;
	setp.lt.u32 	%p39, %r34, %r33;
	and.pred  	%p51, %p38, %p39;
$L__BB3_31:
	and.b32  	%r95, %r32, %r117;
	setp.ne.s32 	%p40, %r95, 0;
	xor.pred  	%p41, %p40, %p51;
	selp.f64 	%fd62, %fd12, %fd13, %p41;
	st.shared.f64 	[%rd27], %fd62;
	selp.f64 	%fd63, %fd13, %fd12, %p41;
	st.shared.f64 	[%rd28], %fd63;
	selp.b32 	%r96, %r34, %r33, %p41;
	st.shared.u32 	[%rd29], %r96;
	selp.b32 	%r97, %r33, %r34, %p41;
	st.shared.u32 	[%rd30], %r97;
$L__BB3_32:
	bar.sync 	0;
	shr.s32 	%r118, %r118, 1;
	setp.ne.s32 	%p42, %r118, 0;
	@%p42 bra 	$L__BB3_28;
$L__BB3_33:
	shl.b32 	%r117, %r117, 1;
	setp.le.s32 	%p43, %r117, %r4;
	@%p43 bra 	$L__BB3_26;
	setp.ge.s32 	%p44, %r121, %r49;
	@%p44 bra 	$L__BB3_43;
	cvt.s64.s32 	%rd31, %r49;
	not.b32 	%r98, %r121;
	add.s32 	%r37, %r98, %r49;
	shr.u32 	%r99, %r37, 8;
	add.s32 	%r100, %r99, 1;
	and.b32  	%r120, %r100, 3;
	setp.eq.s32 	%p45, %r120, 0;
	@%p45 bra 	$L__BB3_38;
	mov.u32 	%r107, %ctaid.x;
	cvt.s64.s32 	%rd135, %r107;
	ld.param.u64 	%rd132, [refine_param_9];
	cvta.to.global.u64 	%rd131, %rd132;
	ld.param.u64 	%rd127, [refine_param_10];
	cvta.to.global.u64 	%rd126, %rd127;
	cvt.s64.s32 	%rd107, %r121;
	mul.wide.s32 	%rd108, %r121, 8;
	mov.u64 	%rd109, _ZZ6refineE3key;
	add.s64 	%rd142, %rd109, %rd108;
	mul.lo.s64 	%rd110, %rd135, %rd31;
	add.s64 	%rd111, %rd110, %rd107;
	shl.b64 	%rd112, %rd111, 3;
	add.s64 	%rd141, %rd126, %rd112;
	shl.b64 	%rd113, %rd111, 2;
	add.s64 	%rd140, %rd131, %rd113;
)ptx"
R"ptx(	mul.wide.s32 	%rd114, %r121, 4;
	add.s64 	%rd139, %rd105, %rd114;
$L__BB3_37:
	.pragma "nounroll";
	ld.shared.u32 	%r101, [%rd139];
	st.global.u32 	[%rd140], %r101;
	ld.shared.f64 	%fd64, [%rd142];
	st.global.f64 	[%rd141], %fd64;
	add.s32 	%r121, %r121, 256;
	add.s64 	%rd142, %rd142, 2048;
	add.s64 	%rd141, %rd141, 2048;
	add.s64 	%rd140, %rd140, 1024;
	add.s64 	%rd139, %rd139, 1024;
	add.s32 	%r120, %r120, -1;
	setp.ne.s32 	%p46, %r120, 0;
	@%p46 bra 	$L__BB3_37;
$L__BB3_38:
	setp.lt.u32 	%p47, %r37, 768;
	@%p47 bra 	$L__BB3_43;
	mov.u32 	%r108, %ctaid.x;
	cvt.s64.s32 	%rd136, %r108;
	ld.param.u64 	%rd134, [refine_param_9];
	cvta.to.global.u64 	%rd133, %rd134;
	ld.param.u64 	%rd129, [refine_param_10];
	cvta.to.global.u64 	%rd128, %rd129;
	mul.lo.s64 	%rd118, %rd136, %rd31;
	shl.b64 	%rd119, %rd118, 3;
	add.s64 	%rd146, %rd128, %rd119;
	shl.b64 	%rd120, %rd118, 2;
	add.s64 	%rd145, %rd133, %rd120;
	mul.wide.s32 	%rd46, %r121, 8;
	add.s64 	%rd144, %rd105, 3072;
	mul.wide.s32 	%rd47, %r121, 4;
$L__BB3_40:
	add.s64 	%rd122, %rd144, %rd47;
	ld.shared.u32 	%r102, [%rd122+-3072];
	add.s64 	%rd123, %rd145, %rd47;
	st.global.u32 	[%rd123], %r102;
	add.s64 	%rd124, %rd143, %rd46;
	ld.shared.f64 	%fd65, [%rd124];
	add.s64 	%rd125, %rd146, %rd46;
	st.global.f64 	[%rd125], %fd65;
	ld.shared.u32 	%r103, [%rd122+-2048];
	st.global.u32 	[%rd123+1024], %r103;
	ld.shared.f64 	%fd66, [%rd124+2048];
	st.global.f64 	[%rd125+2048], %fd66;
	ld.shared.u32 	%r104, [%rd122+-1024];
	st.global.u32 	[%rd123+2048], %r104;
	ld.shared.f64 	%fd67, [%rd124+4096];
	st.global.f64 	[%rd125+4096], %fd67;
	ld.shared.u32 	%r105, [%rd122];
	st.global.u32 	[%rd123+3072], %r105;
	ld.shared.f64 	%fd68, [%rd124+6144];
	st.global.f64 	[%rd125+6144], %fd68;
	add.s64 	%rd146, %rd146, 8192;
	add.s64 	%rd145, %rd145, 4096;
	add.s64 	%rd144, %rd144, 4096;
	add.s64 	%rd143, %rd143, 8192;
	add.s32 	%r121, %r121, 1024;
	setp.lt.s32 	%p48, %r121, %r49;
	@%p48 bra 	$L__BB3_40;
$L__BB3_43:
	ret;
}
	// .globl	digits
.visible .entry digits(
	.param .align 8 .b8 digits_param_0[88],
	.param .u64 digits_param_1
)
{
	.reg .pred 	%p<48>;
	.reg .f32 	%f<36>;
	.reg .b32 	%r<149>;
	.reg .f64 	%fd<227>;
	.reg .b64 	%rd<47>;
	ld.param.v2.u32 	{%r47, %r48}, [digits_param_0+64];
	ld.param.v2.u32 	{%r49, %r50}, [digits_param_0+72];
	ld.param.u64 	%rd17, [digits_param_1];
	ld.param.f64 	%fd42, [digits_param_0+80];
	ld.param.u64 	%rd13, [digits_param_0+32];
	ld.param.u64 	%rd12, [digits_param_0+24];
	ld.param.u64 	%rd10, [digits_param_0+8];
	ld.param.u64 	%rd9, [digits_param_0];
	cvta.to.global.u64 	%rd1, %rd17;
	mov.u32 	%r51, %ctaid.x;
	shl.b32 	%r52, %r51, 8;
	mov.u32 	%r53, %tid.x;
	add.s32 	%r144, %r52, %r53;
	shr.s32 	%r54, %r144, 31;
	shr.u32 	%r55, %r54, 30;
	add.s32 	%r56, %r144, %r55;
	shr.s32 	%r5, %r56, 2;
	and.b32  	%r57, %r56, -4;
	sub.s32 	%r6, %r144, %r57;
	setp.lt.s32 	%p2, %r50, 1;
	mov.f64 	%fd224, 0d0000000000000000;
	mov.f32 	%f35, 0f00000000;
	@%p2 bra 	$L__BB4_35;
	cvta.to.global.u64 	%rd2, %rd12;
	cvta.to.global.u64 	%rd3, %rd13;
	shl.b32 	%r147, %r6, 2;
	shr.s32 	%r59, %r48, 31;
	shr.u32 	%r60, %r59, 26;
	add.s32 	%r61, %r48, %r60;
	shr.s32 	%r62, %r61, 6;
	div.s32 	%r63, %r5, %r62;
	mul.lo.s32 	%r64, %r63, %r62;
	sub.s32 	%r65, %r5, %r64;
	mul.lo.s32 	%r9, %r49, %r5;
	add.s32 	%r66, %r48, %r63;
	shl.b32 	%r67, %r65, 6;
	add.s32 	%r68, %r66, %r67;
	shl.b32 	%r69, %r68, 2;
	add.s32 	%r146, %r6, %r69;
	shl.b32 	%r70, %r48, 2;
	add.s32 	%r145, %r144, %r70;
	shl.b32 	%r71, %r65, 8;
	add.s32 	%r72, %r6, %r71;
	shl.b32 	%r73, %r63, 2;
	add.s32 	%r143, %r72, %r73;
	cvta.to.global.u64 	%rd4, %rd10;
	cvta.to.global.u64 	%rd5, %rd9;
	mov.u32 	%r148, 0;
	mov.f32 	%f35, 0f00000000;
	mov.f64 	%fd224, 0d0000000000000000;
$L__BB4_2:
	mov.f64 	%fd216, 0d0000000000000000;
	setp.ge.s32 	%p3, %r147, %r49;
	setp.ge.s32 	%p4, %r5, %r47;
	add.s32 	%r74, %r9, %r147;
	mul.wide.s32 	%rd18, %r74, 8;
	add.s64 	%rd6, %rd5, %rd18;
	mul.wide.s32 	%rd19, %r147, 8;
	add.s64 	%rd7, %rd4, %rd19;
	or.pred  	%p5, %p4, %p3;
	@%p5 bra 	$L__BB4_4;
	ld.global.f64 	%fd46, [%rd6];
	ld.global.f64 	%fd47, [%rd7];
	sub.rn.f64 	%fd48, %fd46, %fd47;
	mul.rn.f64 	%fd49, %fd48, %fd42;
	mov.f64 	%fd50, 0d405FC00000000000;
	mul.rn.f64 	%fd216, %fd49, %fd50;
$L__BB4_4:
	mov.f64 	%fd51, 0d405FC00000000000;
	min.f64 	%fd52, %fd51, %fd216;
	mov.f64 	%fd53, 0dC05FC00000000000;
	max.f64 	%fd54, %fd53, %fd52;
	cvt.rni.s32.f64 	%r20, %fd54;
	cvt.rn.f64.s32 	%fd55, %r20;
	sub.f64 	%fd56, %fd216, %fd55;
	mul.f64 	%fd57, %fd56, 0d4070000000000000;
	min.f64 	%fd58, %fd51, %fd57;
	mov.f64 	%fd59, 0dC060000000000000;
	max.f64 	%fd60, %fd59, %fd58;
	cvt.rni.s32.f64 	%r21, %fd60;
	cvt.rn.f64.s32 	%fd61, %r21;
	fma.rn.f64 	%fd5, %fd61, 0d3F70000000000000, %fd55;
	abs.f64 	%fd62, %fd216;
	setp.le.f64 	%p6, %fd62, 0d4060000000000000;
	@%p6 bra 	$L__BB4_6;
	atom.global.or.b32 	%r75, [%rd1], 1;
$L__BB4_6:
	fma.rn.f64 	%fd6, %fd5, %fd5, %fd224;
	sub.f64 	%fd64, %fd216, %fd5;
	abs.f64 	%fd65, %fd64;
	cvt.rp.f32.f64 	%f15, %fd65;
	mul.rp.f32 	%f16, %f15, %f15;
	add.rp.f32 	%f2, %f35, %f16;
	add.s32 	%r76, %r147, 1;
	setp.ge.s32 	%p8, %r76, %r49;
	mov.f64 	%fd217, 0d0000000000000000;
	or.pred  	%p9, %p4, %p8;
	@%p9 bra 	$L__BB4_8;
	ld.global.f64 	%fd66, [%rd7+8];
	ld.global.f64 	%fd67, [%rd6+8];
	sub.rn.f64 	%fd68, %fd67, %fd66;
	mul.rn.f64 	%fd69, %fd68, %fd42;
	mov.f64 	%fd70, 0d405FC00000000000;
	mul.rn.f64 	%fd217, %fd69, %fd70;
$L__BB4_8:
	mov.f64 	%fd71, 0d405FC00000000000;
	min.f64 	%fd72, %fd71, %fd217;
	mov.f64 	%fd73, 0dC05FC00000000000;
	max.f64 	%fd74, %fd73, %fd72;
	cvt.rni.s32.f64 	%r22, %fd74;
	cvt.rn.f64.s32 	%fd75, %r22;
	sub.f64 	%fd76, %fd217, %fd75;
	mul.f64 	%fd77, %fd76, 0d4070000000000000;
	min.f64 	%fd78, %fd71, %fd77;
	mov.f64 	%fd79, 0dC060000000000000;
	max.f64 	%fd80, %fd79, %fd78;
	cvt.rni.s32.f64 	%r23, %fd80;
	cvt.rn.f64.s32 	%fd81, %r23;
	fma.rn.f64 	%fd9, %fd81, 0d3F70000000000000, %fd75;
	abs.f64 	%fd82, %fd217;
	setp.le.f64 	%p10, %fd82, 0d4060000000000000;
	@%p10 bra 	$L__BB4_10;
	atom.global.or.b32 	%r77, [%rd1], 1;
$L__BB4_10:
	fma.rn.f64 	%fd10, %fd9, %fd9, %fd6;
	sub.f64 	%fd84, %fd217, %fd9;
	abs.f64 	%fd85, %fd84;
	cvt.rp.f32.f64 	%f17, %fd85;
	mul.rp.f32 	%f18, %f17, %f17;
	add.rp.f32 	%f3, %f2, %f18;
	add.s32 	%r78, %r147, 2;
	setp.ge.s32 	%p12, %r78, %r49;
	mov.f64 	%fd218, 0d0000000000000000;
	or.pred  	%p13, %p4, %p12;
	@%p13 bra 	$L__BB4_12;
	ld.global.f64 	%fd86, [%rd7+16];
	ld.global.f64 	%fd87, [%rd6+16];
	sub.rn.f64 	%fd88, %fd87, %fd86;
	mul.rn.f64 	%fd89, %fd88, %fd42;
	mov.f64 	%fd90, 0d405FC00000000000;
	mul.rn.f64 	%fd218, %fd89, %fd90;
$L__BB4_12:
	mov.f64 	%fd91, 0d405FC00000000000;
	min.f64 	%fd92, %fd91, %fd218;
	mov.f64 	%fd93, 0dC05FC00000000000;
	max.f64 	%fd94, %fd93, %fd92;
	cvt.rni.s32.f64 	%r24, %fd94;
	cvt.rn.f64.s32 	%fd95, %r24;
	sub.f64 	%fd96, %fd218, %fd95;
	mul.f64 	%fd97, %fd96, 0d4070000000000000;
	min.f64 	%fd98, %fd91, %fd97;
	mov.f64 	%fd99, 0dC060000000000000;
	max.f64 	%fd100, %fd99, %fd98;
	cvt.rni.s32.f64 	%r25, %fd100;
	cvt.rn.f64.s32 	%fd101, %r25;
	fma.rn.f64 	%fd13, %fd101, 0d3F70000000000000, %fd95;
	abs.f64 	%fd102, %fd218;
	setp.le.f64 	%p14, %fd102, 0d4060000000000000;
	@%p14 bra 	$L__BB4_14;
	atom.global.or.b32 	%r79, [%rd1], 1;
$L__BB4_14:
	fma.rn.f64 	%fd14, %fd13, %fd13, %fd10;
	sub.f64 	%fd104, %fd218, %fd13;
	abs.f64 	%fd105, %fd104;
	cvt.rp.f32.f64 	%f19, %fd105;
	mul.rp.f32 	%f20, %f19, %f19;
	add.rp.f32 	%f4, %f3, %f20;
	add.s32 	%r80, %r147, 3;
	setp.ge.s32 	%p16, %r80, %r49;
	mov.f64 	%fd219, 0d0000000000000000;
	or.pred  	%p17, %p4, %p16;
	@%p17 bra 	$L__BB4_16;
	ld.global.f64 	%fd106, [%rd7+24];
	ld.global.f64 	%fd107, [%rd6+24];
	sub.rn.f64 	%fd108, %fd107, %fd106;
	mul.rn.f64 	%fd109, %fd108, %fd42;
	mov.f64 	%fd110, 0d405FC00000000000;
	mul.rn.f64 	%fd219, %fd109, %fd110;
$L__BB4_16:
	mov.f64 	%fd111, 0d405FC00000000000;
	min.f64 	%fd112, %fd111, %fd219;
	mov.f64 	%fd113, 0dC05FC00000000000;
	max.f64 	%fd114, %fd113, %fd112;
	cvt.rni.s32.f64 	%r26, %fd114;
	cvt.rn.f64.s32 	%fd115, %r26;
	sub.f64 	%fd116, %fd219, %fd115;
	mul.f64 	%fd117, %fd116, 0d4070000000000000;
	min.f64 	%fd118, %fd111, %fd117;
	mov.f64 	%fd119, 0dC060000000000000;
	max.f64 	%fd120, %fd119, %fd118;
	cvt.rni.s32.f64 	%r27, %fd120;
	cvt.rn.f64.s32 	%fd121, %r27;
	fma.rn.f64 	%fd17, %fd121, 0d3F70000000000000, %fd115;
	abs.f64 	%fd122, %fd219;
	setp.le.f64 	%p18, %fd122, 0d4060000000000000;
	@%p18 bra 	$L__BB4_18;
	atom.global.or.b32 	%r81, [%rd1], 1;
$L__BB4_18:
	fma.rn.f64 	%fd18, %fd17, %fd17, %fd14;
	sub.f64 	%fd124, %fd219, %fd17;
	abs.f64 	%fd125, %fd124;
	cvt.rp.f32.f64 	%f21, %fd125;
	mul.rp.f32 	%f22, %f21, %f21;
	add.rp.f32 	%f5, %f4, %f22;
	add.s32 	%r82, %r147, 16;
	setp.ge.s32 	%p20, %r82, %r49;
	mov.f64 	%fd220, 0d0000000000000000;
	or.pred  	%p21, %p4, %p20;
	@%p21 bra 	$L__BB4_20;
	ld.global.f64 	%fd126, [%rd7+128];
	ld.global.f64 	%fd127, [%rd6+128];
	sub.rn.f64 	%fd128, %fd127, %fd126;
	mul.rn.f64 	%fd129, %fd128, %fd42;
	mov.f64 	%fd130, 0d405FC00000000000;
	mul.rn.f64 	%fd220, %fd129, %fd130;
$L__BB4_20:
	mov.f64 	%fd131, 0d405FC00000000000;
	min.f64 	%fd132, %fd131, %fd220;
	mov.f64 	%fd133, 0dC05FC00000000000;
	max.f64 	%fd134, %fd133, %fd132;
	cvt.rni.s32.f64 	%r28, %fd134;
	cvt.rn.f64.s32 	%fd135, %r28;
	sub.f64 	%fd136, %fd220, %fd135;
	mul.f64 	%fd137, %fd136, 0d4070000000000000;
	min.f64 	%fd138, %fd131, %fd137;
	mov.f64 	%fd139, 0dC060000000000000;
	max.f64 	%fd140, %fd139, %fd138;
	cvt.rni.s32.f64 	%r29, %fd140;
	cvt.rn.f64.s32 	%fd141, %r29;
	fma.rn.f64 	%fd21, %fd141, 0d3F70000000000000, %fd135;
	abs.f64 	%fd142, %fd220;
	setp.le.f64 	%p22, %fd142, 0d4060000000000000;
	@%p22 bra 	$L__BB4_22;
	atom.global.or.b32 	%r83, [%rd1], 1;
$L__BB4_22:
	fma.rn.f64 	%fd22, %fd21, %fd21, %fd18;
	sub.f64 	%fd144, %fd220, %fd21;
	abs.f64 	%fd145, %fd144;
	cvt.rp.f32.f64 	%f23, %fd145;
	mul.rp.f32 	%f24, %f23, %f23;
	add.rp.f32 	%f6, %f5, %f24;
	add.s32 	%r84, %r147, 17;
	setp.ge.s32 	%p24, %r84, %r49;
	mov.f64 	%fd221, 0d0000000000000000;
	or.pred  	%p25, %p4, %p24;
	@%p25 bra 	$L__BB4_24;
	ld.global.f64 	%fd146, [%rd7+136];
	ld.global.f64 	%fd147, [%rd6+136];
	sub.rn.f64 	%fd148, %fd147, %fd146;
	mul.rn.f64 	%fd149, %fd148, %fd42;
	mov.f64 	%fd150, 0d405FC00000000000;
	mul.rn.f64 	%fd221, %fd149, %fd150;
$L__BB4_24:
	mov.f64 	%fd151, 0d405FC00000000000;
	min.f64 	%fd152, %fd151, %fd221;
	mov.f64 	%fd153, 0dC05FC00000000000;
	max.f64 	%fd154, %fd153, %fd152;
	cvt.rni.s32.f64 	%r30, %fd154;
	cvt.rn.f64.s32 	%fd155, %r30;
	sub.f64 	%fd156, %fd221, %fd155;
	mul.f64 	%fd157, %fd156, 0d4070000000000000;
	min.f64 	%fd158, %fd151, %fd157;
	mov.f64 	%fd159, 0dC060000000000000;
	max.f64 	%fd160, %fd159, %fd158;
	cvt.rni.s32.f64 	%r31, %fd160;
	cvt.rn.f64.s32 	%fd161, %r31;
	fma.rn.f64 	%fd25, %fd161, 0d3F70000000000000, %fd155;
	abs.f64 	%fd162, %fd221;
	setp.le.f64 	%p26, %fd162, 0d4060000000000000;
	@%p26 bra 	$L__BB4_26;
	atom.global.or.b32 	%r85, [%rd1], 1;
$L__BB4_26:
	fma.rn.f64 	%fd26, %fd25, %fd25, %fd22;
	sub.f64 	%fd164, %fd221, %fd25;
	abs.f64 	%fd165, %fd164;
	cvt.rp.f32.f64 	%f25, %fd165;
	mul.rp.f32 	%f26, %f25, %f25;
	add.rp.f32 	%f7, %f6, %f26;
	add.s32 	%r86, %r147, 18;
	setp.ge.s32 	%p28, %r86, %r49;
	mov.f64 	%fd222, 0d0000000000000000;
	or.pred  	%p29, %p4, %p28;
	@%p29 bra 	$L__BB4_28;
	ld.global.f64 	%fd166, [%rd7+144];
	ld.global.f64 	%fd167, [%rd6+144];
	sub.rn.f64 	%fd168, %fd167, %fd166;
	mul.rn.f64 	%fd169, %fd168, %fd42;
	mov.f64 	%fd170, 0d405FC00000000000;
	mul.rn.f64 	%fd222, %fd169, %fd170;
$L__BB4_28:
	mov.f64 	%fd171, 0d405FC00000000000;
	min.f64 	%fd172, %fd171, %fd222;
	mov.f64 	%fd173, 0dC05FC00000000000;
	max.f64 	%fd174, %fd173, %fd172;
	cvt.rni.s32.f64 	%r32, %fd174;
	cvt.rn.f64.s32 	%fd175, %r32;
	sub.f64 	%fd176, %fd222, %fd175;
	mul.f64 	%fd177, %fd176, 0d4070000000000000;
	min.f64 	%fd178, %fd171, %fd177;
	mov.f64 	%fd179, 0dC060000000000000;
	max.f64 	%fd180, %fd179, %fd178;
	cvt.rni.s32.f64 	%r33, %fd180;
	cvt.rn.f64.s32 	%fd181, %r33;
	fma.rn.f64 	%fd29, %fd181, 0d3F70000000000000, %fd175;
)ptx"
R"ptx(	abs.f64 	%fd182, %fd222;
	setp.le.f64 	%p30, %fd182, 0d4060000000000000;
	@%p30 bra 	$L__BB4_30;
	atom.global.or.b32 	%r87, [%rd1], 1;
$L__BB4_30:
	fma.rn.f64 	%fd30, %fd29, %fd29, %fd26;
	sub.f64 	%fd184, %fd222, %fd29;
	abs.f64 	%fd185, %fd184;
	cvt.rp.f32.f64 	%f27, %fd185;
	mul.rp.f32 	%f28, %f27, %f27;
	add.rp.f32 	%f8, %f7, %f28;
	add.s32 	%r88, %r147, 19;
	setp.ge.s32 	%p32, %r88, %r49;
	mov.f64 	%fd223, 0d0000000000000000;
	or.pred  	%p33, %p4, %p32;
	@%p33 bra 	$L__BB4_32;
	ld.global.f64 	%fd186, [%rd7+152];
	ld.global.f64 	%fd187, [%rd6+152];
	sub.rn.f64 	%fd188, %fd187, %fd186;
	mul.rn.f64 	%fd189, %fd188, %fd42;
	mov.f64 	%fd190, 0d405FC00000000000;
	mul.rn.f64 	%fd223, %fd189, %fd190;
$L__BB4_32:
	mov.f64 	%fd191, 0d405FC00000000000;
	min.f64 	%fd192, %fd191, %fd223;
	mov.f64 	%fd193, 0dC05FC00000000000;
	max.f64 	%fd194, %fd193, %fd192;
	cvt.rni.s32.f64 	%r34, %fd194;
	cvt.rn.f64.s32 	%fd195, %r34;
	sub.f64 	%fd196, %fd223, %fd195;
	mul.f64 	%fd197, %fd196, 0d4070000000000000;
	min.f64 	%fd198, %fd191, %fd197;
	mov.f64 	%fd199, 0dC060000000000000;
	max.f64 	%fd200, %fd199, %fd198;
	cvt.rni.s32.f64 	%r35, %fd200;
	cvt.rn.f64.s32 	%fd201, %r35;
	fma.rn.f64 	%fd33, %fd201, 0d3F70000000000000, %fd195;
	abs.f64 	%fd202, %fd223;
	setp.le.f64 	%p34, %fd202, 0d4060000000000000;
	@%p34 bra 	$L__BB4_34;
	atom.global.or.b32 	%r89, [%rd1], 1;
$L__BB4_34:
	shl.b32 	%r133, %r48, 3;
	fma.rn.f64 	%fd224, %fd33, %fd33, %fd30;
	sub.f64 	%fd203, %fd223, %fd33;
	abs.f64 	%fd204, %fd203;
	cvt.rp.f32.f64 	%f29, %fd204;
	mul.rp.f32 	%f30, %f29, %f29;
	add.rp.f32 	%f35, %f8, %f30;
	mov.u32 	%r90, 64;
	prmt.b32 	%r91, %r20, %r22, %r90;
	mov.u32 	%r92, 1040;
	prmt.b32 	%r93, %r91, %r24, %r92;
	mov.u32 	%r94, 16912;
	prmt.b32 	%r95, %r28, %r30, %r90;
	prmt.b32 	%r96, %r95, %r32, %r92;
	mul.wide.s32 	%rd20, %r144, 8;
	add.s64 	%rd21, %rd2, %rd20;
	prmt.b32 	%r97, %r96, %r34, %r94;
	prmt.b32 	%r98, %r93, %r26, %r94;
	st.global.v2.u32 	[%rd21], {%r98, %r97};
	prmt.b32 	%r99, %r21, %r23, %r90;
	prmt.b32 	%r100, %r99, %r25, %r92;
	prmt.b32 	%r101, %r29, %r31, %r90;
	prmt.b32 	%r102, %r101, %r33, %r92;
	mul.wide.s32 	%rd22, %r145, 8;
	add.s64 	%rd23, %rd2, %rd22;
	prmt.b32 	%r103, %r102, %r35, %r94;
	prmt.b32 	%r104, %r100, %r27, %r94;
	st.global.v2.u32 	[%rd23], {%r104, %r103};
	mul.wide.s32 	%rd24, %r143, 8;
	add.s64 	%rd25, %rd3, %rd24;
	st.global.v2.u32 	[%rd25], {%r98, %r97};
	mul.wide.s32 	%rd26, %r146, 8;
	add.s64 	%rd27, %rd3, %rd26;
	st.global.v2.u32 	[%rd27], {%r104, %r103};
	add.s32 	%r147, %r147, 32;
	add.s32 	%r146, %r146, %r133;
	add.s32 	%r145, %r145, %r133;
	add.s32 	%r144, %r144, %r133;
	add.s32 	%r143, %r143, %r133;
	add.s32 	%r148, %r148, 1;
	setp.lt.s32 	%p35, %r148, %r50;
	@%p35 bra 	$L__BB4_2;
$L__BB4_35:
	mov.u32 	%r142, %ctaid.x;
	mov.u32 	%r141, %tid.x;
	shl.b32 	%r140, %r142, 8;
	add.s32 	%r139, %r140, %r141;
	shr.s32 	%r138, %r139, 31;
	shr.u32 	%r137, %r138, 30;
	add.s32 	%r136, %r139, %r137;
	and.b32  	%r135, %r136, -4;
	sub.s32 	%r134, %r139, %r135;
	// begin inline asm
	mov.b64 {%r105,%r106}, %fd224;
	// end inline asm
	mov.u32 	%r113, 7199;
	mov.u32 	%r114, 2;
	mov.u32 	%r115, -1;
	shfl.sync.down.b32 	%r108|%p36, %r106, %r114, %r113, %r115;
	shfl.sync.down.b32 	%r107|%p37, %r105, %r114, %r113, %r115;
	// begin inline asm
	mov.b64 %fd206, {%r107,%r108};
	// end inline asm
	add.f64 	%fd207, %fd224, %fd206;
	mov.b32 	%r116, %f35;
	shfl.sync.down.b32 	%r117|%p38, %r116, %r114, %r113, %r115;
	mov.b32 	%f31, %r117;
	add.rp.f32 	%f11, %f35, %f31;
	// begin inline asm
	mov.b64 {%r109,%r110}, %fd207;
	// end inline asm
	mov.u32 	%r118, 1;
	shfl.sync.down.b32 	%r112|%p39, %r110, %r118, %r113, %r115;
	shfl.sync.down.b32 	%r111|%p40, %r109, %r118, %r113, %r115;
	// begin inline asm
	mov.b64 %fd208, {%r111,%r112};
	// end inline asm
	mov.b32 	%r119, %f11;
	shfl.sync.down.b32 	%r42|%p1, %r119, %r118, %r113, %r115;
	setp.ne.s32 	%p41, %r134, 0;
	@%p41 bra 	$L__BB4_41;
	ld.param.u64 	%rd45, [digits_param_0+16];
	add.f64 	%fd38, %fd207, %fd208;
	setp.ge.s32 	%p42, %r5, %r47;
	setp.eq.s64 	%p43, %rd45, 0;
	mov.b32 	%f32, %r42;
	add.rp.f32 	%f12, %f11, %f32;
	mov.f64 	%fd226, 0d0000000000000000;
	or.pred  	%p44, %p42, %p43;
	@%p44 bra 	$L__BB4_38;
	ld.param.u64 	%rd46, [digits_param_0+16];
	cvta.to.global.u64 	%rd28, %rd46;
	mul.wide.s32 	%rd29, %r5, 8;
	add.s64 	%rd30, %rd28, %rd29;
	ld.global.f64 	%fd226, [%rd30];
$L__BB4_38:
	cvt.rn.f64.s32 	%fd210, %r49;
	setp.le.f64 	%p45, %fd226, %fd210;
	setp.ge.f64 	%p46, %fd226, 0d0000000000000000;
	and.pred  	%p47, %p45, %p46;
	@%p47 bra 	$L__BB4_40;
	atom.global.or.b32 	%r120, [%rd1], 1;
	mov.f64 	%fd226, 0d0000000000000000;
$L__BB4_40:
	ld.param.u64 	%rd44, [digits_param_0+40];
	ld.param.u64 	%rd43, [digits_param_0+48];
	ld.param.u64 	%rd42, [digits_param_0+56];
	cvta.to.global.u64 	%rd31, %rd42;
	cvta.to.global.u64 	%rd32, %rd43;
	mul.wide.s32 	%rd33, %r5, 8;
	add.s64 	%rd34, %rd32, %rd33;
	st.global.f64 	[%rd34], %fd38;
	mul.wide.s32 	%rd35, %r5, 4;
	add.s64 	%rd36, %rd31, %rd35;
	sqrt.rp.f32 	%f33, %f12;
	st.global.f32 	[%rd36], %f33;
	mul.wide.s32 	%rd37, %r48, 4;
	add.s64 	%rd38, %rd31, %rd37;
	mov.b32 	%r121, %f33;
	atom.global.max.u32 	%r122, [%rd38], %r121;
	fma.rn.f64 	%fd212, %fd226, 0d40CF808000000000, %fd38;
	mul.f64 	%fd213, %fd212, 0d4060000000000000;
	cvt.rni.s32.f64 	%r123, %fd213;
	shr.s32 	%r124, %r48, 31;
	shr.u32 	%r125, %r124, 26;
	add.s32 	%r126, %r48, %r125;
	shr.s32 	%r127, %r126, 6;
	div.s32 	%r128, %r5, %r127;
	mul.lo.s32 	%r129, %r128, %r127;
	sub.s32 	%r130, %r5, %r129;
	shl.b32 	%r131, %r130, 6;
	add.s32 	%r132, %r131, %r128;
	cvta.to.global.u64 	%rd39, %rd44;
	mul.wide.s32 	%rd40, %r132, 4;
	add.s64 	%rd41, %rd39, %rd40;
	st.global.u32 	[%rd41], %r123;
$L__BB4_41:
	ret;
}
	// .globl	stripe_best
.visible .entry stripe_best(
	.param .align 8 .b8 stripe_best_param_0[88],
	.param .align 8 .b8 stripe_best_param_1[48]
)
{
	.reg .pred 	%p<110>;
	.reg .b32 	%r<1508>;
	.reg .f64 	%fd<2>;
	.reg .b64 	%rd<41>;
	ld.param.v2.u32 	{%r374, %r375}, [stripe_best_param_0+64];
	ld.param.v2.u32 	{%r376, %r377}, [stripe_best_param_0+72];
	ld.param.v2.u32 	{%r378, %r379}, [stripe_best_param_1];
	ld.param.u64 	%rd13, [stripe_best_param_0+32];
	ld.param.u64 	%rd12, [stripe_best_param_0+24];
	mov.u32 	%r4, %tid.x;
	shr.u32 	%r380, %r4, 5;
	mov.u32 	%r381, %ctaid.y;
	shl.b32 	%r382, %r381, 3;
	add.s32 	%r383, %r382, %r380;
	shl.b32 	%r5, %r383, 4;
	setp.ge.s32 	%p1, %r5, %r379;
	@%p1 bra 	$L__BB5_9;
	setp.lt.s32 	%p2, %r377, 1;
	mov.u32 	%r1412, 0;
	mov.u32 	%r1413, %r1412;
	mov.u32 	%r1414, %r1412;
	mov.u32 	%r1415, %r1412;
	mov.u32 	%r1416, %r1412;
	mov.u32 	%r1417, %r1412;
	mov.u32 	%r1418, %r1412;
	mov.u32 	%r1419, %r1412;
	mov.u32 	%r1420, %r1412;
	mov.u32 	%r1421, %r1412;
	mov.u32 	%r1422, %r1412;
	mov.u32 	%r1423, %r1412;
	mov.u32 	%r1424, %r1412;
	mov.u32 	%r1425, %r1412;
	mov.u32 	%r1426, %r1412;
	mov.u32 	%r1427, %r1412;
	mov.u32 	%r1428, %r1412;
	mov.u32 	%r1429, %r1412;
	mov.u32 	%r1430, %r1412;
	mov.u32 	%r1431, %r1412;
	mov.u32 	%r1432, %r1412;
	mov.u32 	%r1433, %r1412;
	mov.u32 	%r1434, %r1412;
	mov.u32 	%r1435, %r1412;
	mov.u32 	%r1436, %r1412;
	mov.u32 	%r1437, %r1412;
	mov.u32 	%r1438, %r1412;
	mov.u32 	%r1439, %r1412;
	mov.u32 	%r1440, %r1412;
	mov.u32 	%r1441, %r1412;
	mov.u32 	%r1442, %r1412;
	mov.u32 	%r1443, %r1412;
	mov.u32 	%r1347, %r1412;
	mov.u32 	%r1348, %r1412;
	mov.u32 	%r1349, %r1412;
	mov.u32 	%r1350, %r1412;
	mov.u32 	%r1351, %r1412;
	mov.u32 	%r1352, %r1412;
	mov.u32 	%r1353, %r1412;
	mov.u32 	%r1354, %r1412;
	mov.u32 	%r1355, %r1412;
	mov.u32 	%r1356, %r1412;
	mov.u32 	%r1357, %r1412;
	mov.u32 	%r1358, %r1412;
	mov.u32 	%r1359, %r1412;
	mov.u32 	%r1360, %r1412;
	mov.u32 	%r1361, %r1412;
	mov.u32 	%r1362, %r1412;
	mov.u32 	%r1363, %r1412;
	mov.u32 	%r1364, %r1412;
	mov.u32 	%r1365, %r1412;
	mov.u32 	%r1366, %r1412;
	mov.u32 	%r1367, %r1412;
	mov.u32 	%r1368, %r1412;
	mov.u32 	%r1369, %r1412;
	mov.u32 	%r1370, %r1412;
	mov.u32 	%r1371, %r1412;
	mov.u32 	%r1372, %r1412;
	mov.u32 	%r1373, %r1412;
	mov.u32 	%r1374, %r1412;
	mov.u32 	%r1375, %r1412;
	mov.u32 	%r1376, %r1412;
	mov.u32 	%r1377, %r1412;
	mov.u32 	%r1378, %r1412;
	mov.u32 	%r1476, %r1412;
	mov.u32 	%r1477, %r1412;
	mov.u32 	%r1478, %r1412;
	mov.u32 	%r1479, %r1412;
	mov.u32 	%r1480, %r1412;
	mov.u32 	%r1481, %r1412;
	mov.u32 	%r1482, %r1412;
	mov.u32 	%r1483, %r1412;
	mov.u32 	%r1484, %r1412;
	mov.u32 	%r1485, %r1412;
	mov.u32 	%r1486, %r1412;
	mov.u32 	%r1487, %r1412;
	mov.u32 	%r1488, %r1412;
	mov.u32 	%r1489, %r1412;
	mov.u32 	%r1490, %r1412;
	mov.u32 	%r1491, %r1412;
	mov.u32 	%r1492, %r1412;
	mov.u32 	%r1493, %r1412;
	mov.u32 	%r1494, %r1412;
	mov.u32 	%r1495, %r1412;
	mov.u32 	%r1496, %r1412;
	mov.u32 	%r1497, %r1412;
	mov.u32 	%r1498, %r1412;
	mov.u32 	%r1499, %r1412;
	mov.u32 	%r1500, %r1412;
	mov.u32 	%r1501, %r1412;
	mov.u32 	%r1502, %r1412;
	mov.u32 	%r1503, %r1412;
	mov.u32 	%r1504, %r1412;
	mov.u32 	%r1505, %r1412;
	mov.u32 	%r1506, %r1412;
	mov.u32 	%r1507, %r1412;
	@%p2 bra 	$L__BB5_5;
	shl.b32 	%r8, %r375, 3;
	and.b32  	%r577, %r4, 31;
	cvt.u64.u32 	%rd3, %r577;
	add.s32 	%r578, %r378, %r5;
	shl.b32 	%r579, %r578, 2;
	cvt.s64.s32 	%rd4, %r579;
	shl.b32 	%r580, %r375, 2;
	cvt.s64.s32 	%rd5, %r580;
	mov.u32 	%r581, %ctaid.x;
	shl.b32 	%r582, %r581, 8;
	cvt.s64.s32 	%rd6, %r582;
	cvta.to.global.u64 	%rd7, %rd12;
	cvta.to.global.u64 	%rd8, %rd13;
	mov.u32 	%r1315, 0;
	shl.b64 	%rd23, %rd5, 3;
	mov.u32 	%r1316, %r1315;
	mov.u32 	%r1317, %r1315;
	mov.u32 	%r1318, %r1315;
	mov.u32 	%r1319, %r1315;
	mov.u32 	%r1320, %r1315;
	mov.u32 	%r1321, %r1315;
	mov.u32 	%r1322, %r1315;
	mov.u32 	%r1323, %r1315;
	mov.u32 	%r1324, %r1315;
	mov.u32 	%r1325, %r1315;
	mov.u32 	%r1326, %r1315;
	mov.u32 	%r1327, %r1315;
	mov.u32 	%r1328, %r1315;
	mov.u32 	%r1329, %r1315;
	mov.u32 	%r1330, %r1315;
	mov.u32 	%r1331, %r1315;
	mov.u32 	%r1332, %r1315;
	mov.u32 	%r1333, %r1315;
	mov.u32 	%r1334, %r1315;
	mov.u32 	%r1335, %r1315;
	mov.u32 	%r1336, %r1315;
	mov.u32 	%r1337, %r1315;
	mov.u32 	%r1338, %r1315;
	mov.u32 	%r1339, %r1315;
	mov.u32 	%r1340, %r1315;
	mov.u32 	%r1341, %r1315;
	mov.u32 	%r1342, %r1315;
	mov.u32 	%r1343, %r1315;
	mov.u32 	%r1344, %r1315;
	mov.u32 	%r1345, %r1315;
	mov.u32 	%r1346, %r1315;
	mov.u32 	%r1347, %r1315;
	mov.u32 	%r1348, %r1315;
	mov.u32 	%r1349, %r1315;
	mov.u32 	%r1350, %r1315;
	mov.u32 	%r1351, %r1315;
	mov.u32 	%r1352, %r1315;
	mov.u32 	%r1353, %r1315;
	mov.u32 	%r1354, %r1315;
	mov.u32 	%r1355, %r1315;
	mov.u32 	%r1356, %r1315;
	mov.u32 	%r1357, %r1315;
	mov.u32 	%r1358, %r1315;
	mov.u32 	%r1359, %r1315;
	mov.u32 	%r1360, %r1315;
	mov.u32 	%r1361, %r1315;
	mov.u32 	%r1362, %r1315;
	mov.u32 	%r1363, %r1315;
	mov.u32 	%r1364, %r1315;
	mov.u32 	%r1365, %r1315;
	mov.u32 	%r1366, %r1315;
	mov.u32 	%r1367, %r1315;
	mov.u32 	%r1368, %r1315;
	mov.u32 	%r1369, %r1315;
	mov.u32 	%r1370, %r1315;
	mov.u32 	%r1371, %r1315;
	mov.u32 	%r1372, %r1315;
	mov.u32 	%r1373, %r1315;
	mov.u32 	%r1374, %r1315;
	mov.u32 	%r1375, %r1315;
	mov.u32 	%r1376, %r1315;
	mov.u32 	%r1377, %r1315;
	mov.u32 	%r1378, %r1315;
	mov.u32 	%r1379, %r1315;
	mov.u32 	%r1380, %r1315;
	mov.u32 	%r1381, %r1315;
	mov.u32 	%r1382, %r1315;
	mov.u32 	%r1383, %r1315;
	mov.u32 	%r1384, %r1315;
	mov.u32 	%r1385, %r1315;
	mov.u32 	%r1386, %r1315;
	mov.u32 	%r1387, %r1315;
	mov.u32 	%r1388, %r1315;
	mov.u32 	%r1389, %r1315;
	mov.u32 	%r1390, %r1315;
	mov.u32 	%r1391, %r1315;
	mov.u32 	%r1392, %r1315;
	mov.u32 	%r1393, %r1315;
	mov.u32 	%r1394, %r1315;
	mov.u32 	%r1395, %r1315;
	mov.u32 	%r1396, %r1315;
	mov.u32 	%r1397, %r1315;
	mov.u32 	%r1398, %r1315;
	mov.u32 	%r1399, %r1315;
	mov.u32 	%r1400, %r1315;
	mov.u32 	%r1401, %r1315;
	mov.u32 	%r1402, %r1315;
	mov.u32 	%r1403, %r1315;
	mov.u32 	%r1404, %r1315;
	mov.u32 	%r1405, %r1315;
	mov.u32 	%r1406, %r1315;
	mov.u32 	%r1407, %r1315;
	mov.u32 	%r1408, %r1315;
	mov.u32 	%r1409, %r1315;
	mov.u32 	%r1410, %r1315;
	mov.u32 	%r1411, %r1315;
$L__BB5_3:
	mul.lo.s32 	%r1031, %r8, %r1411;
	cvt.s64.s32 	%rd18, %r1031;
	add.s64 	%rd19, %rd18, %rd3;
)ptx"
R"ptx(	add.s64 	%rd20, %rd19, %rd4;
	shl.b64 	%rd21, %rd20, 3;
	add.s64 	%rd22, %rd7, %rd21;
	ld.global.v2.u32 	{%r1032, %r1033}, [%rd22];
	ld.global.v2.u32 	{%r1034, %r1035}, [%rd22+256];
	add.s64 	%rd24, %rd22, %rd23;
	ld.global.v2.u32 	{%r1036, %r1037}, [%rd24];
	ld.global.v2.u32 	{%r1038, %r1039}, [%rd24+256];
	add.s64 	%rd25, %rd19, %rd6;
	shl.b64 	%rd26, %rd25, 3;
	add.s64 	%rd27, %rd8, %rd26;
	ld.global.v2.u32 	{%r1040, %r1041}, [%rd27];
	add.s64 	%rd28, %rd27, %rd23;
	ld.global.v2.u32 	{%r1042, %r1043}, [%rd28];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1346, %r1345, %r1344, %r1343}, {%r1032, %r1034, %r1033, %r1035}, {%r1040, %r1041}, {%r1346, %r1345, %r1344, %r1343};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1378, %r1377, %r1376, %r1375}, {%r1032, %r1034, %r1033, %r1035}, {%r1042, %r1043}, {%r1378, %r1377, %r1376, %r1375};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1378, %r1377, %r1376, %r1375}, {%r1036, %r1038, %r1037, %r1039}, {%r1040, %r1041}, {%r1378, %r1377, %r1376, %r1375};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1410, %r1409, %r1408, %r1407}, {%r1036, %r1038, %r1037, %r1039}, {%r1042, %r1043}, {%r1410, %r1409, %r1408, %r1407};
	// end inline asm
	ld.global.v2.u32 	{%r1044, %r1045}, [%rd27+256];
	ld.global.v2.u32 	{%r1046, %r1047}, [%rd28+256];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1342, %r1341, %r1340, %r1339}, {%r1032, %r1034, %r1033, %r1035}, {%r1044, %r1045}, {%r1342, %r1341, %r1340, %r1339};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1374, %r1373, %r1372, %r1371}, {%r1032, %r1034, %r1033, %r1035}, {%r1046, %r1047}, {%r1374, %r1373, %r1372, %r1371};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1374, %r1373, %r1372, %r1371}, {%r1036, %r1038, %r1037, %r1039}, {%r1044, %r1045}, {%r1374, %r1373, %r1372, %r1371};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1406, %r1405, %r1404, %r1403}, {%r1036, %r1038, %r1037, %r1039}, {%r1046, %r1047}, {%r1406, %r1405, %r1404, %r1403};
	// end inline asm
	ld.global.v2.u32 	{%r1048, %r1049}, [%rd27+512];
	ld.global.v2.u32 	{%r1050, %r1051}, [%rd28+512];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1338, %r1337, %r1336, %r1335}, {%r1032, %r1034, %r1033, %r1035}, {%r1048, %r1049}, {%r1338, %r1337, %r1336, %r1335};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1370, %r1369, %r1368, %r1367}, {%r1032, %r1034, %r1033, %r1035}, {%r1050, %r1051}, {%r1370, %r1369, %r1368, %r1367};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1370, %r1369, %r1368, %r1367}, {%r1036, %r1038, %r1037, %r1039}, {%r1048, %r1049}, {%r1370, %r1369, %r1368, %r1367};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1402, %r1401, %r1400, %r1399}, {%r1036, %r1038, %r1037, %r1039}, {%r1050, %r1051}, {%r1402, %r1401, %r1400, %r1399};
	// end inline asm
	ld.global.v2.u32 	{%r1052, %r1053}, [%rd27+768];
	ld.global.v2.u32 	{%r1054, %r1055}, [%rd28+768];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1334, %r1333, %r1332, %r1331}, {%r1032, %r1034, %r1033, %r1035}, {%r1052, %r1053}, {%r1334, %r1333, %r1332, %r1331};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1366, %r1365, %r1364, %r1363}, {%r1032, %r1034, %r1033, %r1035}, {%r1054, %r1055}, {%r1366, %r1365, %r1364, %r1363};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1366, %r1365, %r1364, %r1363}, {%r1036, %r1038, %r1037, %r1039}, {%r1052, %r1053}, {%r1366, %r1365, %r1364, %r1363};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1398, %r1397, %r1396, %r1395}, {%r1036, %r1038, %r1037, %r1039}, {%r1054, %r1055}, {%r1398, %r1397, %r1396, %r1395};
	// end inline asm
	ld.global.v2.u32 	{%r1056, %r1057}, [%rd27+1024];
	ld.global.v2.u32 	{%r1058, %r1059}, [%rd28+1024];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1330, %r1329, %r1328, %r1327}, {%r1032, %r1034, %r1033, %r1035}, {%r1056, %r1057}, {%r1330, %r1329, %r1328, %r1327};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1362, %r1361, %r1360, %r1359}, {%r1032, %r1034, %r1033, %r1035}, {%r1058, %r1059}, {%r1362, %r1361, %r1360, %r1359};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1362, %r1361, %r1360, %r1359}, {%r1036, %r1038, %r1037, %r1039}, {%r1056, %r1057}, {%r1362, %r1361, %r1360, %r1359};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1394, %r1393, %r1392, %r1391}, {%r1036, %r1038, %r1037, %r1039}, {%r1058, %r1059}, {%r1394, %r1393, %r1392, %r1391};
	// end inline asm
	ld.global.v2.u32 	{%r1060, %r1061}, [%rd27+1280];
	ld.global.v2.u32 	{%r1062, %r1063}, [%rd28+1280];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1326, %r1325, %r1324, %r1323}, {%r1032, %r1034, %r1033, %r1035}, {%r1060, %r1061}, {%r1326, %r1325, %r1324, %r1323};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1358, %r1357, %r1356, %r1355}, {%r1032, %r1034, %r1033, %r1035}, {%r1062, %r1063}, {%r1358, %r1357, %r1356, %r1355};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1358, %r1357, %r1356, %r1355}, {%r1036, %r1038, %r1037, %r1039}, {%r1060, %r1061}, {%r1358, %r1357, %r1356, %r1355};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1390, %r1389, %r1388, %r1387}, {%r1036, %r1038, %r1037, %r1039}, {%r1062, %r1063}, {%r1390, %r1389, %r1388, %r1387};
	// end inline asm
	ld.global.v2.u32 	{%r1064, %r1065}, [%rd27+1536];
	ld.global.v2.u32 	{%r1066, %r1067}, [%rd28+1536];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1322, %r1321, %r1320, %r1319}, {%r1032, %r1034, %r1033, %r1035}, {%r1064, %r1065}, {%r1322, %r1321, %r1320, %r1319};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1354, %r1353, %r1352, %r1351}, {%r1032, %r1034, %r1033, %r1035}, {%r1066, %r1067}, {%r1354, %r1353, %r1352, %r1351};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1354, %r1353, %r1352, %r1351}, {%r1036, %r1038, %r1037, %r1039}, {%r1064, %r1065}, {%r1354, %r1353, %r1352, %r1351};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1386, %r1385, %r1384, %r1383}, {%r1036, %r1038, %r1037, %r1039}, {%r1066, %r1067}, {%r1386, %r1385, %r1384, %r1383};
	// end inline asm
	ld.global.v2.u32 	{%r1068, %r1069}, [%rd27+1792];
	ld.global.v2.u32 	{%r1070, %r1071}, [%rd28+1792];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1318, %r1317, %r1316, %r1315}, {%r1032, %r1034, %r1033, %r1035}, {%r1068, %r1069}, {%r1318, %r1317, %r1316, %r1315};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1350, %r1349, %r1348, %r1347}, {%r1032, %r1034, %r1033, %r1035}, {%r1070, %r1071}, {%r1350, %r1349, %r1348, %r1347};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1350, %r1349, %r1348, %r1347}, {%r1036, %r1038, %r1037, %r1039}, {%r1068, %r1069}, {%r1350, %r1349, %r1348, %r1347};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1382, %r1381, %r1380, %r1379}, {%r1036, %r1038, %r1037, %r1039}, {%r1070, %r1071}, {%r1382, %r1381, %r1380, %r1379};
	// end inline asm
	add.s32 	%r1411, %r1411, 1;
	setp.lt.s32 	%p3, %r1411, %r377;
	@%p3 bra 	$L__BB5_3;
	shl.b32 	%r1424, %r1327, 8;
	shr.s32 	%r1488, %r1391, 8;
	shl.b32 	%r1423, %r1326, 8;
	shr.s32 	%r1487, %r1390, 8;
	shl.b32 	%r1421, %r1324, 8;
	shr.s32 	%r1485, %r1388, 8;
	shl.b32 	%r1422, %r1325, 8;
	shr.s32 	%r1486, %r1389, 8;
	shl.b32 	%r1420, %r1323, 8;
	shr.s32 	%r1484, %r1387, 8;
	shl.b32 	%r1419, %r1322, 8;
	shr.s32 	%r1483, %r1386, 8;
	shl.b32 	%r1417, %r1320, 8;
	shr.s32 	%r1481, %r1384, 8;
	shl.b32 	%r1418, %r1321, 8;
	shr.s32 	%r1482, %r1385, 8;
	shl.b32 	%r1416, %r1319, 8;
	shr.s32 	%r1480, %r1383, 8;
	shl.b32 	%r1415, %r1318, 8;
	shr.s32 	%r1479, %r1382, 8;
	shl.b32 	%r1413, %r1316, 8;
	shr.s32 	%r1477, %r1380, 8;
	shl.b32 	%r1414, %r1317, 8;
	shr.s32 	%r1478, %r1381, 8;
	shl.b32 	%r1412, %r1315, 8;
	shr.s32 	%r1476, %r1379, 8;
	shl.b32 	%r1443, %r1346, 8;
	shr.s32 	%r1507, %r1410, 8;
	shl.b32 	%r1441, %r1344, 8;
	shr.s32 	%r1505, %r1408, 8;
	shl.b32 	%r1442, %r1345, 8;
	shr.s32 	%r1506, %r1409, 8;
	shl.b32 	%r1440, %r1343, 8;
	shr.s32 	%r1504, %r1407, 8;
	shl.b32 	%r1439, %r1342, 8;
	shr.s32 	%r1503, %r1406, 8;
	shl.b32 	%r1437, %r1340, 8;
	shr.s32 	%r1501, %r1404, 8;
	shl.b32 	%r1438, %r1341, 8;
	shr.s32 	%r1502, %r1405, 8;
	shl.b32 	%r1436, %r1339, 8;
	shr.s32 	%r1500, %r1403, 8;
	shl.b32 	%r1435, %r1338, 8;
	shr.s32 	%r1499, %r1402, 8;
	shl.b32 	%r1433, %r1336, 8;
	shr.s32 	%r1497, %r1400, 8;
	shl.b32 	%r1434, %r1337, 8;
	shr.s32 	%r1498, %r1401, 8;
	shl.b32 	%r1432, %r1335, 8;
	shr.s32 	%r1496, %r1399, 8;
	shl.b32 	%r1431, %r1334, 8;
	shr.s32 	%r1495, %r1398, 8;
	shl.b32 	%r1429, %r1332, 8;
	shr.s32 	%r1493, %r1396, 8;
	shl.b32 	%r1430, %r1333, 8;
	shr.s32 	%r1494, %r1397, 8;
	shl.b32 	%r1428, %r1331, 8;
	shr.s32 	%r1492, %r1395, 8;
	shl.b32 	%r1427, %r1330, 8;
	shr.s32 	%r1491, %r1394, 8;
	shl.b32 	%r1425, %r1328, 8;
	shr.s32 	%r1489, %r1392, 8;
	shl.b32 	%r1426, %r1329, 8;
	shr.s32 	%r1490, %r1393, 8;
$L__BB5_5:
	mov.u32 	%r1314, %tid.x;
	ld.param.u64 	%rd36, [stripe_best_param_0+40];
	mov.u32 	%r1313, %ctaid.y;
	shr.u32 	%r1312, %r1314, 5;
	shl.b32 	%r1311, %r1313, 3;
	add.s32 	%r1310, %r1311, %r1312;
	shl.b32 	%r1309, %r1310, 4;
	and.b32  	%r1073, %r1314, 31;
	mov.u32 	%r1074, 31;
	mov.u32 	%r1075, %ctaid.x;
	bfi.b32 	%r1076, %r1075, %r1073, 6, 26;
	cvta.to.global.u64 	%rd29, %rd36;
	mul.wide.s32 	%rd30, %r1076, 4;
	add.s64 	%rd31, %rd29, %rd30;
	ld.global.u32 	%r1077, [%rd31];
	ld.global.u32 	%r1078, [%rd31+128];
	and.b32  	%r363, %r1314, 3;
	shl.b32 	%r1079, %r1314, 1;
	and.b32  	%r1080, %r1079, 6;
	mov.u32 	%r1081, 1;
	shr.u32 	%r1082, %r1073, 2;
	mov.u32 	%r1083, 2;
	or.b32  	%r364, %r1309, %r1082;
	add.s32 	%r1089, %r364, %r378;
	mov.u32 	%r1090, -1;
	shfl.sync.idx.b32 	%r1091|%p4, %r1077, %r1080, %r1074, %r1090;
	shr.s32 	%r1092, %r375, 31;
	shr.u32 	%r1093, %r1092, 26;
	add.s32 	%r1094, %r375, %r1093;
	shr.s32 	%r365, %r1094, 6;
	mad.lo.s32 	%r1095, %r1080, %r365, %r1075;
	setp.ge.s32 	%p5, %r1095, %r374;
	setp.eq.s32 	%p6, %r1095, %r1089;
	or.pred  	%p7, %p5, %p6;
	sub.s32 	%r1096, %r1378, %r1091;
	add.s32 	%r1097, %r1096, %r1443;
	add.s32 	%r1098, %r1097, %r1507;
	selp.b32 	%r1099, -1610612736, %r1098, %p7;
	max.s32 	%r1100, %r1099, -1610612736;
	add.s32 	%r1101, %r1089, 8;
	setp.eq.s32 	%p8, %r1095, %r1101;
	or.pred  	%p9, %p5, %p8;
	sub.s32 	%r1102, %r1376, %r1091;
	add.s32 	%r1103, %r1102, %r1441;
	add.s32 	%r1104, %r1103, %r1505;
	selp.b32 	%r1105, -1610612736, %r1104, %p9;
	max.s32 	%r1106, %r1105, -1610612736;
	or.b32  	%r1107, %r1080, 1;
	shfl.sync.idx.b32 	%r1108|%p10, %r1077, %r1107, %r1074, %r1090;
	add.s32 	%r1109, %r1095, %r365;
	setp.ge.s32 	%p11, %r1109, %r374;
	setp.eq.s32 	%p12, %r1109, %r1089;
	or.pred  	%p13, %p11, %p12;
	sub.s32 	%r1110, %r1377, %r1108;
	add.s32 	%r1111, %r1110, %r1442;
	add.s32 	%r1112, %r1111, %r1506;
	selp.b32 	%r1113, -1610612736, %r1112, %p13;
	max.s32 	%r1114, %r1100, %r1113;
	setp.eq.s32 	%p14, %r1109, %r1101;
	or.pred  	%p15, %p11, %p14;
	sub.s32 	%r1115, %r1375, %r1108;
	add.s32 	%r1116, %r1115, %r1440;
	add.s32 	%r1117, %r1116, %r1504;
	selp.b32 	%r1118, -1610612736, %r1117, %p15;
)ptx"
R"ptx(	max.s32 	%r1119, %r1106, %r1118;
	or.b32  	%r1120, %r1080, 8;
	shfl.sync.idx.b32 	%r1121|%p16, %r1077, %r1120, %r1074, %r1090;
	mul.lo.s32 	%r1122, %r365, 7;
	add.s32 	%r1123, %r1109, %r1122;
	setp.ge.s32 	%p17, %r1123, %r374;
	setp.eq.s32 	%p18, %r1123, %r1089;
	or.pred  	%p19, %p17, %p18;
	sub.s32 	%r1124, %r1374, %r1121;
	add.s32 	%r1125, %r1124, %r1439;
	add.s32 	%r1126, %r1125, %r1503;
	selp.b32 	%r1127, -1610612736, %r1126, %p19;
	max.s32 	%r1128, %r1114, %r1127;
	setp.eq.s32 	%p20, %r1123, %r1101;
	or.pred  	%p21, %p17, %p20;
	sub.s32 	%r1129, %r1372, %r1121;
	add.s32 	%r1130, %r1129, %r1437;
	add.s32 	%r1131, %r1130, %r1501;
	selp.b32 	%r1132, -1610612736, %r1131, %p21;
	max.s32 	%r1133, %r1119, %r1132;
	or.b32  	%r1134, %r1080, 9;
	shfl.sync.idx.b32 	%r1135|%p22, %r1077, %r1134, %r1074, %r1090;
	add.s32 	%r1136, %r1123, %r365;
	setp.ge.s32 	%p23, %r1136, %r374;
	setp.eq.s32 	%p24, %r1136, %r1089;
	or.pred  	%p25, %p23, %p24;
	sub.s32 	%r1137, %r1373, %r1135;
	add.s32 	%r1138, %r1137, %r1438;
	add.s32 	%r1139, %r1138, %r1502;
	selp.b32 	%r1140, -1610612736, %r1139, %p25;
	max.s32 	%r1141, %r1128, %r1140;
	setp.eq.s32 	%p26, %r1136, %r1101;
	or.pred  	%p27, %p23, %p26;
	sub.s32 	%r1142, %r1371, %r1135;
	add.s32 	%r1143, %r1142, %r1436;
	add.s32 	%r1144, %r1143, %r1500;
	selp.b32 	%r1145, -1610612736, %r1144, %p27;
	max.s32 	%r1146, %r1133, %r1145;
	or.b32  	%r1147, %r1080, 16;
	shfl.sync.idx.b32 	%r1148|%p28, %r1077, %r1147, %r1074, %r1090;
	add.s32 	%r1149, %r1136, %r1122;
	setp.ge.s32 	%p29, %r1149, %r374;
	setp.eq.s32 	%p30, %r1149, %r1089;
	or.pred  	%p31, %p29, %p30;
	sub.s32 	%r1150, %r1370, %r1148;
	add.s32 	%r1151, %r1150, %r1435;
	add.s32 	%r1152, %r1151, %r1499;
	selp.b32 	%r1153, -1610612736, %r1152, %p31;
	max.s32 	%r1154, %r1141, %r1153;
	setp.eq.s32 	%p32, %r1149, %r1101;
	or.pred  	%p33, %p29, %p32;
	sub.s32 	%r1155, %r1368, %r1148;
	add.s32 	%r1156, %r1155, %r1433;
	add.s32 	%r1157, %r1156, %r1497;
	selp.b32 	%r1158, -1610612736, %r1157, %p33;
	max.s32 	%r1159, %r1146, %r1158;
	or.b32  	%r1160, %r1080, 17;
	shfl.sync.idx.b32 	%r1161|%p34, %r1077, %r1160, %r1074, %r1090;
	add.s32 	%r1162, %r1149, %r365;
	setp.ge.s32 	%p35, %r1162, %r374;
	setp.eq.s32 	%p36, %r1162, %r1089;
	or.pred  	%p37, %p35, %p36;
	sub.s32 	%r1163, %r1369, %r1161;
	add.s32 	%r1164, %r1163, %r1434;
	add.s32 	%r1165, %r1164, %r1498;
	selp.b32 	%r1166, -1610612736, %r1165, %p37;
	max.s32 	%r1167, %r1154, %r1166;
	setp.eq.s32 	%p38, %r1162, %r1101;
	or.pred  	%p39, %p35, %p38;
	sub.s32 	%r1168, %r1367, %r1161;
	add.s32 	%r1169, %r1168, %r1432;
	add.s32 	%r1170, %r1169, %r1496;
	selp.b32 	%r1171, -1610612736, %r1170, %p39;
	max.s32 	%r1172, %r1159, %r1171;
	or.b32  	%r1173, %r1080, 24;
	shfl.sync.idx.b32 	%r1174|%p40, %r1077, %r1173, %r1074, %r1090;
	add.s32 	%r1175, %r1162, %r1122;
	setp.ge.s32 	%p41, %r1175, %r374;
	setp.eq.s32 	%p42, %r1175, %r1089;
	or.pred  	%p43, %p41, %p42;
	sub.s32 	%r1176, %r1366, %r1174;
	add.s32 	%r1177, %r1176, %r1431;
	add.s32 	%r1178, %r1177, %r1495;
	selp.b32 	%r1179, -1610612736, %r1178, %p43;
	max.s32 	%r1180, %r1167, %r1179;
	setp.eq.s32 	%p44, %r1175, %r1101;
	or.pred  	%p45, %p41, %p44;
	sub.s32 	%r1181, %r1364, %r1174;
	add.s32 	%r1182, %r1181, %r1429;
	add.s32 	%r1183, %r1182, %r1493;
	selp.b32 	%r1184, -1610612736, %r1183, %p45;
	max.s32 	%r1185, %r1172, %r1184;
	or.b32  	%r1186, %r1080, 25;
	shfl.sync.idx.b32 	%r1187|%p46, %r1077, %r1186, %r1074, %r1090;
	add.s32 	%r1188, %r1175, %r365;
	setp.ge.s32 	%p47, %r1188, %r374;
	setp.eq.s32 	%p48, %r1188, %r1089;
	or.pred  	%p49, %p47, %p48;
	sub.s32 	%r1189, %r1365, %r1187;
	add.s32 	%r1190, %r1189, %r1430;
	add.s32 	%r1191, %r1190, %r1494;
	selp.b32 	%r1192, -1610612736, %r1191, %p49;
	max.s32 	%r1193, %r1180, %r1192;
	setp.eq.s32 	%p50, %r1188, %r1101;
	or.pred  	%p51, %p47, %p50;
	sub.s32 	%r1194, %r1363, %r1187;
	add.s32 	%r1195, %r1194, %r1428;
	add.s32 	%r1196, %r1195, %r1492;
	selp.b32 	%r1197, -1610612736, %r1196, %p51;
	max.s32 	%r1198, %r1185, %r1197;
	shfl.sync.idx.b32 	%r1199|%p52, %r1078, %r1080, %r1074, %r1090;
	add.s32 	%r1200, %r1188, %r1122;
	setp.ge.s32 	%p53, %r1200, %r374;
	setp.eq.s32 	%p54, %r1200, %r1089;
	or.pred  	%p55, %p53, %p54;
	sub.s32 	%r1201, %r1362, %r1199;
	add.s32 	%r1202, %r1201, %r1427;
	add.s32 	%r1203, %r1202, %r1491;
	selp.b32 	%r1204, -1610612736, %r1203, %p55;
	max.s32 	%r1205, %r1193, %r1204;
	setp.eq.s32 	%p56, %r1200, %r1101;
	or.pred  	%p57, %p53, %p56;
	sub.s32 	%r1206, %r1360, %r1199;
	add.s32 	%r1207, %r1206, %r1425;
	add.s32 	%r1208, %r1207, %r1489;
	selp.b32 	%r1209, -1610612736, %r1208, %p57;
	max.s32 	%r1210, %r1198, %r1209;
	shfl.sync.idx.b32 	%r1211|%p58, %r1078, %r1107, %r1074, %r1090;
	add.s32 	%r1212, %r1200, %r365;
	setp.ge.s32 	%p59, %r1212, %r374;
	setp.eq.s32 	%p60, %r1212, %r1089;
	or.pred  	%p61, %p59, %p60;
	sub.s32 	%r1213, %r1361, %r1211;
	add.s32 	%r1214, %r1213, %r1426;
	add.s32 	%r1215, %r1214, %r1490;
	selp.b32 	%r1216, -1610612736, %r1215, %p61;
	max.s32 	%r1217, %r1205, %r1216;
	setp.eq.s32 	%p62, %r1212, %r1101;
	or.pred  	%p63, %p59, %p62;
	sub.s32 	%r1218, %r1359, %r1211;
	add.s32 	%r1219, %r1218, %r1424;
	add.s32 	%r1220, %r1219, %r1488;
	selp.b32 	%r1221, -1610612736, %r1220, %p63;
	max.s32 	%r1222, %r1210, %r1221;
	shfl.sync.idx.b32 	%r1223|%p64, %r1078, %r1120, %r1074, %r1090;
	add.s32 	%r1224, %r1212, %r1122;
	setp.ge.s32 	%p65, %r1224, %r374;
	setp.eq.s32 	%p66, %r1224, %r1089;
	or.pred  	%p67, %p65, %p66;
	sub.s32 	%r1225, %r1358, %r1223;
	add.s32 	%r1226, %r1225, %r1423;
	add.s32 	%r1227, %r1226, %r1487;
	selp.b32 	%r1228, -1610612736, %r1227, %p67;
	max.s32 	%r1229, %r1217, %r1228;
	setp.eq.s32 	%p68, %r1224, %r1101;
	or.pred  	%p69, %p65, %p68;
	sub.s32 	%r1230, %r1356, %r1223;
	add.s32 	%r1231, %r1230, %r1421;
	add.s32 	%r1232, %r1231, %r1485;
	selp.b32 	%r1233, -1610612736, %r1232, %p69;
	max.s32 	%r1234, %r1222, %r1233;
	shfl.sync.idx.b32 	%r1235|%p70, %r1078, %r1134, %r1074, %r1090;
	add.s32 	%r1236, %r1224, %r365;
	setp.ge.s32 	%p71, %r1236, %r374;
	setp.eq.s32 	%p72, %r1236, %r1089;
	or.pred  	%p73, %p71, %p72;
	sub.s32 	%r1237, %r1357, %r1235;
	add.s32 	%r1238, %r1237, %r1422;
	add.s32 	%r1239, %r1238, %r1486;
	selp.b32 	%r1240, -1610612736, %r1239, %p73;
	max.s32 	%r1241, %r1229, %r1240;
	setp.eq.s32 	%p74, %r1236, %r1101;
	or.pred  	%p75, %p71, %p74;
	sub.s32 	%r1242, %r1355, %r1235;
	add.s32 	%r1243, %r1242, %r1420;
	add.s32 	%r1244, %r1243, %r1484;
	selp.b32 	%r1245, -1610612736, %r1244, %p75;
	max.s32 	%r1246, %r1234, %r1245;
	shfl.sync.idx.b32 	%r1247|%p76, %r1078, %r1147, %r1074, %r1090;
	add.s32 	%r1248, %r1236, %r1122;
	setp.ge.s32 	%p77, %r1248, %r374;
	setp.eq.s32 	%p78, %r1248, %r1089;
	or.pred  	%p79, %p77, %p78;
	sub.s32 	%r1249, %r1354, %r1247;
	add.s32 	%r1250, %r1249, %r1419;
	add.s32 	%r1251, %r1250, %r1483;
	selp.b32 	%r1252, -1610612736, %r1251, %p79;
	max.s32 	%r1253, %r1241, %r1252;
	setp.eq.s32 	%p80, %r1248, %r1101;
	or.pred  	%p81, %p77, %p80;
	sub.s32 	%r1254, %r1352, %r1247;
	add.s32 	%r1255, %r1254, %r1417;
	add.s32 	%r1256, %r1255, %r1481;
	selp.b32 	%r1257, -1610612736, %r1256, %p81;
	max.s32 	%r1258, %r1246, %r1257;
	shfl.sync.idx.b32 	%r1259|%p82, %r1078, %r1160, %r1074, %r1090;
	add.s32 	%r1260, %r1248, %r365;
	setp.ge.s32 	%p83, %r1260, %r374;
	setp.eq.s32 	%p84, %r1260, %r1089;
	or.pred  	%p85, %p83, %p84;
	sub.s32 	%r1261, %r1353, %r1259;
	add.s32 	%r1262, %r1261, %r1418;
	add.s32 	%r1263, %r1262, %r1482;
	selp.b32 	%r1264, -1610612736, %r1263, %p85;
	max.s32 	%r1265, %r1253, %r1264;
	setp.eq.s32 	%p86, %r1260, %r1101;
	or.pred  	%p87, %p83, %p86;
	sub.s32 	%r1266, %r1351, %r1259;
	add.s32 	%r1267, %r1266, %r1416;
	add.s32 	%r1268, %r1267, %r1480;
	selp.b32 	%r1269, -1610612736, %r1268, %p87;
	max.s32 	%r1270, %r1258, %r1269;
	shfl.sync.idx.b32 	%r1271|%p88, %r1078, %r1173, %r1074, %r1090;
	add.s32 	%r1272, %r1260, %r1122;
	setp.ge.s32 	%p89, %r1272, %r374;
	setp.eq.s32 	%p90, %r1272, %r1089;
	or.pred  	%p91, %p89, %p90;
	sub.s32 	%r1273, %r1350, %r1271;
	add.s32 	%r1274, %r1273, %r1415;
	add.s32 	%r1275, %r1274, %r1479;
	selp.b32 	%r1276, -1610612736, %r1275, %p91;
	max.s32 	%r1277, %r1265, %r1276;
	setp.eq.s32 	%p92, %r1272, %r1101;
	or.pred  	%p93, %p89, %p92;
	sub.s32 	%r1278, %r1348, %r1271;
	add.s32 	%r1279, %r1278, %r1413;
	add.s32 	%r1280, %r1279, %r1477;
	selp.b32 	%r1281, -1610612736, %r1280, %p93;
	max.s32 	%r1282, %r1270, %r1281;
	shfl.sync.idx.b32 	%r1283|%p94, %r1078, %r1186, %r1074, %r1090;
	add.s32 	%r1284, %r1272, %r365;
	setp.ge.s32 	%p95, %r1284, %r374;
	setp.eq.s32 	%p96, %r1284, %r1089;
	or.pred  	%p97, %p95, %p96;
	sub.s32 	%r1285, %r1349, %r1283;
	add.s32 	%r1286, %r1285, %r1414;
	add.s32 	%r1287, %r1286, %r1478;
	selp.b32 	%r1288, -1610612736, %r1287, %p97;
	max.s32 	%r1289, %r1277, %r1288;
	setp.eq.s32 	%p98, %r1284, %r1101;
	or.pred  	%p99, %p95, %p98;
	sub.s32 	%r1290, %r1347, %r1283;
	add.s32 	%r1291, %r1290, %r1412;
	add.s32 	%r1292, %r1291, %r1476;
	selp.b32 	%r1293, -1610612736, %r1292, %p99;
	max.s32 	%r366, %r1282, %r1293;
	setp.ne.s32 	%p100, %r363, 0;
	mov.u32 	%r1294, 7199;
	shfl.sync.down.b32 	%r1295|%p101, %r1289, %r1083, %r1294, %r1090;
	max.s32 	%r1296, %r1289, %r1295;
	shfl.sync.down.b32 	%r1297|%p102, %r1296, %r1081, %r1294, %r1090;
	max.s32 	%r367, %r1296, %r1297;
	setp.ge.s32 	%p103, %r364, %r379;
	or.pred  	%p104, %p100, %p103;
	@%p104 bra 	$L__BB5_7;
	ld.param.u64 	%rd40, [stripe_best_param_1+16];
	cvta.to.global.u64 	%rd39, %rd40;
	mad.lo.s32 	%r1299, %r364, %r365, %r1075;
	mul.wide.u32 	%rd32, %r1299, 4;
	add.s64 	%rd33, %rd39, %rd32;
	st.global.u32 	[%rd33], %r367;
$L__BB5_7:
	shfl.sync.down.b32 	%r1303|%p106, %r366, %r1083, %r1294, %r1090;
	max.s32 	%r1304, %r366, %r1303;
	shfl.sync.down.b32 	%r1306|%p107, %r1304, %r1081, %r1294, %r1090;
	max.s32 	%r368, %r1304, %r1306;
	add.s32 	%r369, %r364, 8;
	setp.ge.s32 	%p108, %r369, %r379;
	or.pred  	%p109, %p100, %p108;
	@%p109 bra 	$L__BB5_9;
	ld.param.u64 	%rd38, [stripe_best_param_1+16];
	cvta.to.global.u64 	%rd37, %rd38;
	mad.lo.s32 	%r1308, %r369, %r365, %r1075;
	mul.wide.u32 	%rd34, %r1308, 4;
	add.s64 	%rd35, %rd37, %rd34;
	st.global.u32 	[%rd35], %r368;
$L__BB5_9:
	ret;
}
	// .globl	stripe_emit
.visible .entry stripe_emit(
	.param .align 8 .b8 stripe_emit_param_0[88],
	.param .align 8 .b8 stripe_emit_param_1[48]
)
{
	.reg .pred 	%p<246>;
	.reg .b32 	%r<1563>;
	.reg .f64 	%fd<2>;
	.reg .b64 	%rd<168>;
	ld.param.v2.u32 	{%r414, %r415}, [stripe_emit_param_0+64];
	ld.param.v2.u32 	{%r416, %r417}, [stripe_emit_param_0+72];
	ld.param.v2.u32 	{%r418, %r419}, [stripe_emit_param_1];
	ld.param.v2.u32 	{%r420, %r421}, [stripe_emit_param_1+8];
	ld.param.u64 	%rd21, [stripe_emit_param_1+40];
	ld.param.u64 	%rd20, [stripe_emit_param_1+32];
	ld.param.u64 	%rd14, [stripe_emit_param_0+32];
	ld.param.u64 	%rd13, [stripe_emit_param_0+24];
	cvta.to.global.u64 	%rd1, %rd20;
	cvta.to.global.u64 	%rd2, %rd21;
	mov.u32 	%r1, %tid.x;
	and.b32  	%r2, %r1, 31;
	shr.u32 	%r422, %r1, 5;
	mov.u32 	%r3, %ctaid.x;
	mov.u32 	%r423, %ctaid.y;
	shl.b32 	%r424, %r423, 3;
	add.s32 	%r425, %r424, %r422;
	shl.b32 	%r4, %r425, 4;
	setp.ge.s32 	%p1, %r4, %r419;
	@%p1 bra 	$L__BB6_105;
	setp.lt.s32 	%p2, %r417, 1;
	mov.u32 	%r1465, 0;
	mov.u32 	%r1466, %r1465;
	mov.u32 	%r1467, %r1465;
	mov.u32 	%r1468, %r1465;
	mov.u32 	%r1469, %r1465;
	mov.u32 	%r1470, %r1465;
	mov.u32 	%r1471, %r1465;
	mov.u32 	%r1472, %r1465;
	mov.u32 	%r1473, %r1465;
	mov.u32 	%r1474, %r1465;
	mov.u32 	%r1475, %r1465;
	mov.u32 	%r1476, %r1465;
	mov.u32 	%r1477, %r1465;
	mov.u32 	%r1478, %r1465;
	mov.u32 	%r1479, %r1465;
	mov.u32 	%r1480, %r1465;
	mov.u32 	%r1481, %r1465;
	mov.u32 	%r1482, %r1465;
	mov.u32 	%r1483, %r1465;
	mov.u32 	%r1484, %r1465;
	mov.u32 	%r1485, %r1465;
	mov.u32 	%r1486, %r1465;
	mov.u32 	%r1487, %r1465;
	mov.u32 	%r1488, %r1465;
	mov.u32 	%r1489, %r1465;
	mov.u32 	%r1490, %r1465;
	mov.u32 	%r1491, %r1465;
	mov.u32 	%r1492, %r1465;
	mov.u32 	%r1493, %r1465;
	mov.u32 	%r1494, %r1465;
	mov.u32 	%r1495, %r1465;
	mov.u32 	%r1496, %r1465;
)ptx"
R"ptx(	mov.u32 	%r1400, %r1465;
	mov.u32 	%r1401, %r1465;
	mov.u32 	%r1402, %r1465;
	mov.u32 	%r1403, %r1465;
	mov.u32 	%r1404, %r1465;
	mov.u32 	%r1405, %r1465;
	mov.u32 	%r1406, %r1465;
	mov.u32 	%r1407, %r1465;
	mov.u32 	%r1408, %r1465;
	mov.u32 	%r1409, %r1465;
	mov.u32 	%r1410, %r1465;
	mov.u32 	%r1411, %r1465;
	mov.u32 	%r1412, %r1465;
	mov.u32 	%r1413, %r1465;
	mov.u32 	%r1414, %r1465;
	mov.u32 	%r1415, %r1465;
	mov.u32 	%r1416, %r1465;
	mov.u32 	%r1417, %r1465;
	mov.u32 	%r1418, %r1465;
	mov.u32 	%r1419, %r1465;
	mov.u32 	%r1420, %r1465;
	mov.u32 	%r1421, %r1465;
	mov.u32 	%r1422, %r1465;
	mov.u32 	%r1423, %r1465;
	mov.u32 	%r1424, %r1465;
	mov.u32 	%r1425, %r1465;
	mov.u32 	%r1426, %r1465;
	mov.u32 	%r1427, %r1465;
	mov.u32 	%r1428, %r1465;
	mov.u32 	%r1429, %r1465;
	mov.u32 	%r1430, %r1465;
	mov.u32 	%r1431, %r1465;
	mov.u32 	%r1529, %r1465;
	mov.u32 	%r1530, %r1465;
	mov.u32 	%r1531, %r1465;
	mov.u32 	%r1532, %r1465;
	mov.u32 	%r1533, %r1465;
	mov.u32 	%r1534, %r1465;
	mov.u32 	%r1535, %r1465;
	mov.u32 	%r1536, %r1465;
	mov.u32 	%r1537, %r1465;
	mov.u32 	%r1538, %r1465;
	mov.u32 	%r1539, %r1465;
	mov.u32 	%r1540, %r1465;
	mov.u32 	%r1541, %r1465;
	mov.u32 	%r1542, %r1465;
	mov.u32 	%r1543, %r1465;
	mov.u32 	%r1544, %r1465;
	mov.u32 	%r1545, %r1465;
	mov.u32 	%r1546, %r1465;
	mov.u32 	%r1547, %r1465;
	mov.u32 	%r1548, %r1465;
	mov.u32 	%r1549, %r1465;
	mov.u32 	%r1550, %r1465;
	mov.u32 	%r1551, %r1465;
	mov.u32 	%r1552, %r1465;
	mov.u32 	%r1553, %r1465;
	mov.u32 	%r1554, %r1465;
	mov.u32 	%r1555, %r1465;
	mov.u32 	%r1556, %r1465;
	mov.u32 	%r1557, %r1465;
	mov.u32 	%r1558, %r1465;
	mov.u32 	%r1559, %r1465;
	mov.u32 	%r1560, %r1465;
	@%p2 bra 	$L__BB6_5;
	shl.b32 	%r9, %r415, 3;
	cvt.u64.u32 	%rd3, %r2;
	add.s32 	%r619, %r418, %r4;
	shl.b32 	%r620, %r619, 2;
	cvt.s64.s32 	%rd4, %r620;
	shl.b32 	%r621, %r415, 2;
	cvt.s64.s32 	%rd5, %r621;
	shl.b32 	%r622, %r3, 8;
	cvt.s64.s32 	%rd6, %r622;
	cvta.to.global.u64 	%rd7, %rd13;
	cvta.to.global.u64 	%rd8, %rd14;
	mov.u32 	%r1368, 0;
	shl.b64 	%rd27, %rd5, 3;
	mov.u32 	%r1369, %r1368;
	mov.u32 	%r1370, %r1368;
	mov.u32 	%r1371, %r1368;
	mov.u32 	%r1372, %r1368;
	mov.u32 	%r1373, %r1368;
	mov.u32 	%r1374, %r1368;
	mov.u32 	%r1375, %r1368;
	mov.u32 	%r1376, %r1368;
	mov.u32 	%r1474, %r1368;
	mov.u32 	%r1378, %r1368;
	mov.u32 	%r1476, %r1368;
	mov.u32 	%r1477, %r1368;
	mov.u32 	%r1478, %r1368;
	mov.u32 	%r1479, %r1368;
	mov.u32 	%r1480, %r1368;
	mov.u32 	%r1481, %r1368;
	mov.u32 	%r1482, %r1368;
	mov.u32 	%r1483, %r1368;
	mov.u32 	%r1484, %r1368;
	mov.u32 	%r1485, %r1368;
	mov.u32 	%r1486, %r1368;
	mov.u32 	%r1487, %r1368;
	mov.u32 	%r1488, %r1368;
	mov.u32 	%r1489, %r1368;
	mov.u32 	%r1490, %r1368;
	mov.u32 	%r1491, %r1368;
	mov.u32 	%r1492, %r1368;
	mov.u32 	%r1493, %r1368;
	mov.u32 	%r1494, %r1368;
	mov.u32 	%r1495, %r1368;
	mov.u32 	%r1496, %r1368;
	mov.u32 	%r1400, %r1368;
	mov.u32 	%r1401, %r1368;
	mov.u32 	%r1402, %r1368;
	mov.u32 	%r1403, %r1368;
	mov.u32 	%r1404, %r1368;
	mov.u32 	%r1405, %r1368;
	mov.u32 	%r1406, %r1368;
	mov.u32 	%r1407, %r1368;
	mov.u32 	%r1408, %r1368;
	mov.u32 	%r1409, %r1368;
	mov.u32 	%r1410, %r1368;
	mov.u32 	%r1411, %r1368;
	mov.u32 	%r1412, %r1368;
	mov.u32 	%r1413, %r1368;
	mov.u32 	%r1414, %r1368;
	mov.u32 	%r1415, %r1368;
	mov.u32 	%r1416, %r1368;
	mov.u32 	%r1417, %r1368;
	mov.u32 	%r1418, %r1368;
	mov.u32 	%r1419, %r1368;
	mov.u32 	%r1420, %r1368;
	mov.u32 	%r1421, %r1368;
	mov.u32 	%r1422, %r1368;
	mov.u32 	%r1423, %r1368;
	mov.u32 	%r1424, %r1368;
	mov.u32 	%r1425, %r1368;
	mov.u32 	%r1426, %r1368;
	mov.u32 	%r1427, %r1368;
	mov.u32 	%r1428, %r1368;
	mov.u32 	%r1429, %r1368;
	mov.u32 	%r1430, %r1368;
	mov.u32 	%r1431, %r1368;
	mov.u32 	%r1432, %r1368;
	mov.u32 	%r1433, %r1368;
	mov.u32 	%r1434, %r1368;
	mov.u32 	%r1435, %r1368;
	mov.u32 	%r1436, %r1368;
	mov.u32 	%r1437, %r1368;
	mov.u32 	%r1438, %r1368;
	mov.u32 	%r1439, %r1368;
	mov.u32 	%r1440, %r1368;
	mov.u32 	%r1538, %r1368;
	mov.u32 	%r1442, %r1368;
	mov.u32 	%r1540, %r1368;
	mov.u32 	%r1541, %r1368;
	mov.u32 	%r1542, %r1368;
	mov.u32 	%r1543, %r1368;
	mov.u32 	%r1544, %r1368;
	mov.u32 	%r1545, %r1368;
	mov.u32 	%r1546, %r1368;
	mov.u32 	%r1547, %r1368;
	mov.u32 	%r1548, %r1368;
	mov.u32 	%r1549, %r1368;
	mov.u32 	%r1550, %r1368;
	mov.u32 	%r1551, %r1368;
	mov.u32 	%r1552, %r1368;
	mov.u32 	%r1553, %r1368;
	mov.u32 	%r1554, %r1368;
	mov.u32 	%r1555, %r1368;
	mov.u32 	%r1556, %r1368;
	mov.u32 	%r1557, %r1368;
	mov.u32 	%r1558, %r1368;
	mov.u32 	%r1559, %r1368;
	mov.u32 	%r1560, %r1368;
	mov.u32 	%r1464, %r1368;
$L__BB6_3:
	mul.lo.s32 	%r1071, %r9, %r1464;
	cvt.s64.s32 	%rd22, %r1071;
	add.s64 	%rd23, %rd22, %rd3;
	add.s64 	%rd24, %rd23, %rd4;
	shl.b64 	%rd25, %rd24, 3;
	add.s64 	%rd26, %rd7, %rd25;
	ld.global.v2.u32 	{%r1072, %r1073}, [%rd26];
	ld.global.v2.u32 	{%r1074, %r1075}, [%rd26+256];
	add.s64 	%rd28, %rd26, %rd27;
	ld.global.v2.u32 	{%r1076, %r1077}, [%rd28];
	ld.global.v2.u32 	{%r1078, %r1079}, [%rd28+256];
	add.s64 	%rd29, %rd23, %rd6;
	shl.b64 	%rd30, %rd29, 3;
	add.s64 	%rd31, %rd8, %rd30;
	ld.global.v2.u32 	{%r1080, %r1081}, [%rd31];
	add.s64 	%rd32, %rd31, %rd27;
	ld.global.v2.u32 	{%r1082, %r1083}, [%rd32];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1496, %r1495, %r1494, %r1493}, {%r1072, %r1074, %r1073, %r1075}, {%r1080, %r1081}, {%r1496, %r1495, %r1494, %r1493};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1431, %r1430, %r1429, %r1428}, {%r1072, %r1074, %r1073, %r1075}, {%r1082, %r1083}, {%r1431, %r1430, %r1429, %r1428};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1431, %r1430, %r1429, %r1428}, {%r1076, %r1078, %r1077, %r1079}, {%r1080, %r1081}, {%r1431, %r1430, %r1429, %r1428};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1560, %r1559, %r1558, %r1557}, {%r1076, %r1078, %r1077, %r1079}, {%r1082, %r1083}, {%r1560, %r1559, %r1558, %r1557};
	// end inline asm
	ld.global.v2.u32 	{%r1084, %r1085}, [%rd31+256];
	ld.global.v2.u32 	{%r1086, %r1087}, [%rd32+256];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1492, %r1491, %r1490, %r1489}, {%r1072, %r1074, %r1073, %r1075}, {%r1084, %r1085}, {%r1492, %r1491, %r1490, %r1489};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1427, %r1426, %r1425, %r1424}, {%r1072, %r1074, %r1073, %r1075}, {%r1086, %r1087}, {%r1427, %r1426, %r1425, %r1424};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1427, %r1426, %r1425, %r1424}, {%r1076, %r1078, %r1077, %r1079}, {%r1084, %r1085}, {%r1427, %r1426, %r1425, %r1424};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1556, %r1555, %r1554, %r1553}, {%r1076, %r1078, %r1077, %r1079}, {%r1086, %r1087}, {%r1556, %r1555, %r1554, %r1553};
	// end inline asm
	ld.global.v2.u32 	{%r1088, %r1089}, [%rd31+512];
	ld.global.v2.u32 	{%r1090, %r1091}, [%rd32+512];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1488, %r1487, %r1486, %r1485}, {%r1072, %r1074, %r1073, %r1075}, {%r1088, %r1089}, {%r1488, %r1487, %r1486, %r1485};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1423, %r1422, %r1421, %r1420}, {%r1072, %r1074, %r1073, %r1075}, {%r1090, %r1091}, {%r1423, %r1422, %r1421, %r1420};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1423, %r1422, %r1421, %r1420}, {%r1076, %r1078, %r1077, %r1079}, {%r1088, %r1089}, {%r1423, %r1422, %r1421, %r1420};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1552, %r1551, %r1550, %r1549}, {%r1076, %r1078, %r1077, %r1079}, {%r1090, %r1091}, {%r1552, %r1551, %r1550, %r1549};
	// end inline asm
	ld.global.v2.u32 	{%r1092, %r1093}, [%rd31+768];
	ld.global.v2.u32 	{%r1094, %r1095}, [%rd32+768];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1484, %r1483, %r1482, %r1481}, {%r1072, %r1074, %r1073, %r1075}, {%r1092, %r1093}, {%r1484, %r1483, %r1482, %r1481};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1419, %r1418, %r1417, %r1416}, {%r1072, %r1074, %r1073, %r1075}, {%r1094, %r1095}, {%r1419, %r1418, %r1417, %r1416};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1419, %r1418, %r1417, %r1416}, {%r1076, %r1078, %r1077, %r1079}, {%r1092, %r1093}, {%r1419, %r1418, %r1417, %r1416};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1548, %r1547, %r1546, %r1545}, {%r1076, %r1078, %r1077, %r1079}, {%r1094, %r1095}, {%r1548, %r1547, %r1546, %r1545};
	// end inline asm
	ld.global.v2.u32 	{%r1096, %r1097}, [%rd31+1024];
	ld.global.v2.u32 	{%r1098, %r1099}, [%rd32+1024];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1480, %r1479, %r1478, %r1477}, {%r1072, %r1074, %r1073, %r1075}, {%r1096, %r1097}, {%r1480, %r1479, %r1478, %r1477};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1415, %r1414, %r1413, %r1412}, {%r1072, %r1074, %r1073, %r1075}, {%r1098, %r1099}, {%r1415, %r1414, %r1413, %r1412};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1415, %r1414, %r1413, %r1412}, {%r1076, %r1078, %r1077, %r1079}, {%r1096, %r1097}, {%r1415, %r1414, %r1413, %r1412};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1544, %r1543, %r1542, %r1541}, {%r1076, %r1078, %r1077, %r1079}, {%r1098, %r1099}, {%r1544, %r1543, %r1542, %r1541};
	// end inline asm
	ld.global.v2.u32 	{%r1100, %r1101}, [%rd31+1280];
	ld.global.v2.u32 	{%r1102, %r1103}, [%rd32+1280];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1476, %r1378, %r1474, %r1376}, {%r1072, %r1074, %r1073, %r1075}, {%r1100, %r1101}, {%r1476, %r1378, %r1474, %r1376};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1411, %r1410, %r1409, %r1408}, {%r1072, %r1074, %r1073, %r1075}, {%r1102, %r1103}, {%r1411, %r1410, %r1409, %r1408};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1411, %r1410, %r1409, %r1408}, {%r1076, %r1078, %r1077, %r1079}, {%r1100, %r1101}, {%r1411, %r1410, %r1409, %r1408};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1540, %r1442, %r1538, %r1440}, {%r1076, %r1078, %r1077, %r1079}, {%r1102, %r1103}, {%r1540, %r1442, %r1538, %r1440};
	// end inline asm
	ld.global.v2.u32 	{%r1104, %r1105}, [%rd31+1536];
	ld.global.v2.u32 	{%r1106, %r1107}, [%rd32+1536];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1375, %r1374, %r1373, %r1372}, {%r1072, %r1074, %r1073, %r1075}, {%r1104, %r1105}, {%r1375, %r1374, %r1373, %r1372};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1407, %r1406, %r1405, %r1404}, {%r1072, %r1074, %r1073, %r1075}, {%r1106, %r1107}, {%r1407, %r1406, %r1405, %r1404};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1407, %r1406, %r1405, %r1404}, {%r1076, %r1078, %r1077, %r1079}, {%r1104, %r1105}, {%r1407, %r1406, %r1405, %r1404};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1439, %r1438, %r1437, %r1436}, {%r1076, %r1078, %r1077, %r1079}, {%r1106, %r1107}, {%r1439, %r1438, %r1437, %r1436};
	// end inline asm
	ld.global.v2.u32 	{%r1108, %r1109}, [%rd31+1792];
	ld.global.v2.u32 	{%r1110, %r1111}, [%rd32+1792];
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1371, %r1370, %r1369, %r1368}, {%r1072, %r1074, %r1073, %r1075}, {%r1108, %r1109}, {%r1371, %r1370, %r1369, %r1368};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1403, %r1402, %r1401, %r1400}, {%r1072, %r1074, %r1073, %r1075}, {%r1110, %r1111}, {%r1403, %r1402, %r1401, %r1400};
)ptx"
R"ptx(	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1403, %r1402, %r1401, %r1400}, {%r1076, %r1078, %r1077, %r1079}, {%r1108, %r1109}, {%r1403, %r1402, %r1401, %r1400};
	// end inline asm
	// begin inline asm
	mma.sync.aligned.m16n8k32.row.col.s32.s8.s8.s32 {%r1435, %r1434, %r1433, %r1432}, {%r1076, %r1078, %r1077, %r1079}, {%r1110, %r1111}, {%r1435, %r1434, %r1433, %r1432};
	// end inline asm
	add.s32 	%r1464, %r1464, 1;
	setp.lt.s32 	%p3, %r1464, %r417;
	@%p3 bra 	$L__BB6_3;
	shl.b32 	%r1471, %r1374, 8;
	shr.s32 	%r1535, %r1438, 8;
	shl.b32 	%r1469, %r1372, 8;
	shr.s32 	%r1533, %r1436, 8;
	shl.b32 	%r1468, %r1371, 8;
	shr.s32 	%r1532, %r1435, 8;
	shl.b32 	%r1466, %r1369, 8;
	shr.s32 	%r1530, %r1433, 8;
	shl.b32 	%r1467, %r1370, 8;
	shr.s32 	%r1531, %r1434, 8;
	shl.b32 	%r1465, %r1368, 8;
	shr.s32 	%r1529, %r1432, 8;
	shl.b32 	%r1475, %r1378, 8;
	shr.s32 	%r1539, %r1442, 8;
	shl.b32 	%r1473, %r1376, 8;
	shr.s32 	%r1537, %r1440, 8;
	shl.b32 	%r1472, %r1375, 8;
	shr.s32 	%r1536, %r1439, 8;
	shl.b32 	%r1470, %r1373, 8;
	shr.s32 	%r1534, %r1437, 8;
$L__BB6_5:
	mov.u32 	%r1367, %tid.x;
	mov.u32 	%r1366, %ctaid.y;
	shr.u32 	%r1365, %r1367, 5;
	shl.b32 	%r1364, %r1366, 3;
	add.s32 	%r1363, %r1364, %r1365;
	shl.b32 	%r1362, %r1363, 4;
	and.b32  	%r1361, %r1367, 31;
	mov.u32 	%r1561, 0;
	ld.param.u64 	%rd167, [stripe_emit_param_1+24];
	ld.param.u64 	%rd166, [stripe_emit_param_0+40];
	mov.u32 	%r1357, %ctaid.x;
	shl.b32 	%r1113, %r1357, 6;
	or.b32  	%r1114, %r1113, %r1361;
	cvta.to.global.u64 	%rd33, %rd166;
	mul.wide.s32 	%rd34, %r1114, 4;
	add.s64 	%rd35, %rd33, %rd34;
	ld.global.u32 	%r320, [%rd35];
	ld.global.u32 	%r321, [%rd35+128];
	shr.u32 	%r1115, %r1361, 2;
	add.s32 	%r322, %r1362, %r1115;
	setp.ge.s32 	%p4, %r322, %r419;
	cvta.to.global.u64 	%rd36, %rd167;
	mul.wide.s32 	%rd37, %r322, 4;
	add.s64 	%rd9, %rd36, %rd37;
	@%p4 bra 	$L__BB6_7;
	ld.global.u32 	%r1561, [%rd9];
$L__BB6_7:
	add.s32 	%r325, %r322, 8;
	setp.ge.s32 	%p5, %r325, %r419;
	mov.u32 	%r1562, 0;
	@%p5 bra 	$L__BB6_9;
	ld.global.u32 	%r1562, [%rd9+32];
$L__BB6_9:
	mov.u32 	%r1360, %tid.x;
	mov.u32 	%r1359, %ctaid.x;
	shl.b32 	%r1117, %r1360, 1;
	and.b32  	%r330, %r1117, 6;
	mov.u32 	%r1118, 31;
	mov.u32 	%r1119, -1;
	shfl.sync.idx.b32 	%r334|%p6, %r320, %r330, %r1118, %r1119;
	shr.s32 	%r1120, %r415, 31;
	shr.u32 	%r1121, %r1120, 26;
	add.s32 	%r1122, %r415, %r1121;
	shr.s32 	%r331, %r1122, 6;
	mad.lo.s32 	%r332, %r330, %r331, %r1359;
	setp.ge.s32 	%p7, %r332, %r414;
	add.s32 	%r333, %r322, %r418;
	setp.eq.s32 	%p8, %r332, %r333;
	or.pred  	%p9, %p7, %p8;
	sub.s32 	%r1123, %r1431, %r334;
	shl.b32 	%r1124, %r1496, 8;
	add.s32 	%r1125, %r1123, %r1124;
	shr.s32 	%r1126, %r1560, 8;
	add.s32 	%r1127, %r1125, %r1126;
	selp.b32 	%r1128, -1610612736, %r1127, %p9;
	setp.lt.s32 	%p10, %r1128, %r1561;
	or.pred  	%p12, %p4, %p10;
	@%p12 bra 	$L__BB6_12;
	add.s64 	%rd39, %rd2, %rd37;
	atom.global.add.u32 	%r335, [%rd39], 1;
	setp.ge.u32 	%p13, %r335, %r421;
	@%p13 bra 	$L__BB6_12;
	mad.lo.s32 	%r1129, %r322, %r421, %r335;
	mul.wide.u32 	%rd40, %r1129, 4;
	add.s64 	%rd41, %rd1, %rd40;
	st.global.u32 	[%rd41], %r332;
$L__BB6_12:
	add.s32 	%r336, %r325, %r418;
	setp.eq.s32 	%p15, %r332, %r336;
	or.pred  	%p16, %p7, %p15;
	sub.s32 	%r1130, %r1429, %r334;
	shl.b32 	%r1131, %r1494, 8;
	add.s32 	%r1132, %r1130, %r1131;
	shr.s32 	%r1133, %r1558, 8;
	add.s32 	%r1134, %r1132, %r1133;
	selp.b32 	%r1135, -1610612736, %r1134, %p16;
	setp.lt.s32 	%p17, %r1135, %r1562;
	or.pred  	%p19, %p5, %p17;
	@%p19 bra 	$L__BB6_15;
	mul.wide.s32 	%rd42, %r325, 4;
	add.s64 	%rd43, %rd2, %rd42;
	atom.global.add.u32 	%r337, [%rd43], 1;
	setp.ge.u32 	%p20, %r337, %r421;
	@%p20 bra 	$L__BB6_15;
	mad.lo.s32 	%r1136, %r325, %r421, %r337;
	mul.wide.u32 	%rd44, %r1136, 4;
	add.s64 	%rd45, %rd1, %rd44;
	st.global.u32 	[%rd45], %r332;
$L__BB6_15:
	add.s32 	%r338, %r330, 1;
	mov.u32 	%r1137, 31;
	mov.u32 	%r1138, -1;
	shfl.sync.idx.b32 	%r340|%p22, %r320, %r338, %r1137, %r1138;
	add.s32 	%r339, %r332, %r331;
	setp.ge.s32 	%p23, %r339, %r414;
	setp.eq.s32 	%p24, %r339, %r333;
	or.pred  	%p25, %p23, %p24;
	sub.s32 	%r1139, %r1430, %r340;
	shl.b32 	%r1140, %r1495, 8;
	add.s32 	%r1141, %r1139, %r1140;
	shr.s32 	%r1142, %r1559, 8;
	add.s32 	%r1143, %r1141, %r1142;
	selp.b32 	%r1144, -1610612736, %r1143, %p25;
	setp.lt.s32 	%p26, %r1144, %r1561;
	or.pred  	%p27, %p4, %p26;
	@%p27 bra 	$L__BB6_18;
	add.s64 	%rd47, %rd2, %rd37;
	atom.global.add.u32 	%r341, [%rd47], 1;
	setp.ge.u32 	%p28, %r341, %r421;
	@%p28 bra 	$L__BB6_18;
	mad.lo.s32 	%r1145, %r322, %r421, %r341;
	mul.wide.u32 	%rd48, %r1145, 4;
	add.s64 	%rd49, %rd1, %rd48;
	st.global.u32 	[%rd49], %r339;
$L__BB6_18:
	setp.eq.s32 	%p30, %r339, %r336;
	or.pred  	%p31, %p23, %p30;
	sub.s32 	%r1146, %r1428, %r340;
	shl.b32 	%r1147, %r1493, 8;
	add.s32 	%r1148, %r1146, %r1147;
	shr.s32 	%r1149, %r1557, 8;
	add.s32 	%r1150, %r1148, %r1149;
	selp.b32 	%r1151, -1610612736, %r1150, %p31;
	setp.lt.s32 	%p32, %r1151, %r1562;
	or.pred  	%p34, %p5, %p32;
	@%p34 bra 	$L__BB6_21;
	mul.wide.s32 	%rd50, %r325, 4;
	add.s64 	%rd51, %rd2, %rd50;
	atom.global.add.u32 	%r342, [%rd51], 1;
	setp.ge.u32 	%p35, %r342, %r421;
	@%p35 bra 	$L__BB6_21;
	mad.lo.s32 	%r1152, %r325, %r421, %r342;
	mul.wide.u32 	%rd52, %r1152, 4;
	add.s64 	%rd53, %rd1, %rd52;
	st.global.u32 	[%rd53], %r339;
$L__BB6_21:
	or.b32  	%r343, %r330, 8;
	mov.u32 	%r1153, 31;
	mov.u32 	%r1154, -1;
	shfl.sync.idx.b32 	%r346|%p37, %r320, %r343, %r1153, %r1154;
	mul.lo.s32 	%r344, %r331, 7;
	add.s32 	%r345, %r339, %r344;
	setp.ge.s32 	%p38, %r345, %r414;
	setp.eq.s32 	%p39, %r345, %r333;
	or.pred  	%p40, %p38, %p39;
	sub.s32 	%r1155, %r1427, %r346;
	shl.b32 	%r1156, %r1492, 8;
	add.s32 	%r1157, %r1155, %r1156;
	shr.s32 	%r1158, %r1556, 8;
	add.s32 	%r1159, %r1157, %r1158;
	selp.b32 	%r1160, -1610612736, %r1159, %p40;
	setp.lt.s32 	%p41, %r1160, %r1561;
	or.pred  	%p42, %p4, %p41;
	@%p42 bra 	$L__BB6_24;
	add.s64 	%rd55, %rd2, %rd37;
	atom.global.add.u32 	%r347, [%rd55], 1;
	setp.ge.u32 	%p43, %r347, %r421;
	@%p43 bra 	$L__BB6_24;
	mad.lo.s32 	%r1161, %r322, %r421, %r347;
	mul.wide.u32 	%rd56, %r1161, 4;
	add.s64 	%rd57, %rd1, %rd56;
	st.global.u32 	[%rd57], %r345;
$L__BB6_24:
	setp.eq.s32 	%p45, %r345, %r336;
	or.pred  	%p46, %p38, %p45;
	sub.s32 	%r1162, %r1425, %r346;
	shl.b32 	%r1163, %r1490, 8;
	add.s32 	%r1164, %r1162, %r1163;
	shr.s32 	%r1165, %r1554, 8;
	add.s32 	%r1166, %r1164, %r1165;
	selp.b32 	%r1167, -1610612736, %r1166, %p46;
	setp.lt.s32 	%p47, %r1167, %r1562;
	or.pred  	%p49, %p5, %p47;
	@%p49 bra 	$L__BB6_27;
	mul.wide.s32 	%rd58, %r325, 4;
	add.s64 	%rd59, %rd2, %rd58;
	atom.global.add.u32 	%r348, [%rd59], 1;
	setp.ge.u32 	%p50, %r348, %r421;
	@%p50 bra 	$L__BB6_27;
	mad.lo.s32 	%r1168, %r325, %r421, %r348;
	mul.wide.u32 	%rd60, %r1168, 4;
	add.s64 	%rd61, %rd1, %rd60;
	st.global.u32 	[%rd61], %r345;
$L__BB6_27:
	add.s32 	%r349, %r330, 9;
	mov.u32 	%r1169, 31;
	mov.u32 	%r1170, -1;
	shfl.sync.idx.b32 	%r351|%p52, %r320, %r349, %r1169, %r1170;
	add.s32 	%r350, %r345, %r331;
	setp.ge.s32 	%p53, %r350, %r414;
	setp.eq.s32 	%p54, %r350, %r333;
	or.pred  	%p55, %p53, %p54;
	sub.s32 	%r1171, %r1426, %r351;
	shl.b32 	%r1172, %r1491, 8;
	add.s32 	%r1173, %r1171, %r1172;
	shr.s32 	%r1174, %r1555, 8;
	add.s32 	%r1175, %r1173, %r1174;
	selp.b32 	%r1176, -1610612736, %r1175, %p55;
	setp.lt.s32 	%p56, %r1176, %r1561;
	or.pred  	%p57, %p4, %p56;
	@%p57 bra 	$L__BB6_30;
	add.s64 	%rd63, %rd2, %rd37;
	atom.global.add.u32 	%r352, [%rd63], 1;
	setp.ge.u32 	%p58, %r352, %r421;
	@%p58 bra 	$L__BB6_30;
	mad.lo.s32 	%r1177, %r322, %r421, %r352;
	mul.wide.u32 	%rd64, %r1177, 4;
	add.s64 	%rd65, %rd1, %rd64;
	st.global.u32 	[%rd65], %r350;
$L__BB6_30:
	setp.eq.s32 	%p60, %r350, %r336;
	or.pred  	%p61, %p53, %p60;
	sub.s32 	%r1178, %r1424, %r351;
	shl.b32 	%r1179, %r1489, 8;
	add.s32 	%r1180, %r1178, %r1179;
	shr.s32 	%r1181, %r1553, 8;
	add.s32 	%r1182, %r1180, %r1181;
	selp.b32 	%r1183, -1610612736, %r1182, %p61;
	setp.lt.s32 	%p62, %r1183, %r1562;
	or.pred  	%p64, %p5, %p62;
	@%p64 bra 	$L__BB6_33;
	mul.wide.s32 	%rd66, %r325, 4;
	add.s64 	%rd67, %rd2, %rd66;
	atom.global.add.u32 	%r353, [%rd67], 1;
	setp.ge.u32 	%p65, %r353, %r421;
	@%p65 bra 	$L__BB6_33;
	mad.lo.s32 	%r1184, %r325, %r421, %r353;
	mul.wide.u32 	%rd68, %r1184, 4;
	add.s64 	%rd69, %rd1, %rd68;
	st.global.u32 	[%rd69], %r350;
$L__BB6_33:
	or.b32  	%r354, %r330, 16;
	mov.u32 	%r1185, 31;
	mov.u32 	%r1186, -1;
	shfl.sync.idx.b32 	%r356|%p67, %r320, %r354, %r1185, %r1186;
	add.s32 	%r355, %r350, %r344;
	setp.ge.s32 	%p68, %r355, %r414;
	setp.eq.s32 	%p69, %r355, %r333;
	or.pred  	%p70, %p68, %p69;
	sub.s32 	%r1187, %r1423, %r356;
	shl.b32 	%r1188, %r1488, 8;
	add.s32 	%r1189, %r1187, %r1188;
	shr.s32 	%r1190, %r1552, 8;
	add.s32 	%r1191, %r1189, %r1190;
	selp.b32 	%r1192, -1610612736, %r1191, %p70;
	setp.lt.s32 	%p71, %r1192, %r1561;
	or.pred  	%p72, %p4, %p71;
	@%p72 bra 	$L__BB6_36;
	add.s64 	%rd71, %rd2, %rd37;
	atom.global.add.u32 	%r357, [%rd71], 1;
	setp.ge.u32 	%p73, %r357, %r421;
	@%p73 bra 	$L__BB6_36;
	mad.lo.s32 	%r1193, %r322, %r421, %r357;
	mul.wide.u32 	%rd72, %r1193, 4;
	add.s64 	%rd73, %rd1, %rd72;
	st.global.u32 	[%rd73], %r355;
$L__BB6_36:
	setp.eq.s32 	%p75, %r355, %r336;
	or.pred  	%p76, %p68, %p75;
	sub.s32 	%r1194, %r1421, %r356;
	shl.b32 	%r1195, %r1486, 8;
	add.s32 	%r1196, %r1194, %r1195;
	shr.s32 	%r1197, %r1550, 8;
	add.s32 	%r1198, %r1196, %r1197;
	selp.b32 	%r1199, -1610612736, %r1198, %p76;
	setp.lt.s32 	%p77, %r1199, %r1562;
	or.pred  	%p79, %p5, %p77;
	@%p79 bra 	$L__BB6_39;
	mul.wide.s32 	%rd74, %r325, 4;
	add.s64 	%rd75, %rd2, %rd74;
	atom.global.add.u32 	%r358, [%rd75], 1;
	setp.ge.u32 	%p80, %r358, %r421;
	@%p80 bra 	$L__BB6_39;
	mad.lo.s32 	%r1200, %r325, %r421, %r358;
	mul.wide.u32 	%rd76, %r1200, 4;
	add.s64 	%rd77, %rd1, %rd76;
	st.global.u32 	[%rd77], %r355;
$L__BB6_39:
	add.s32 	%r359, %r330, 17;
	mov.u32 	%r1201, 31;
	mov.u32 	%r1202, -1;
	shfl.sync.idx.b32 	%r361|%p82, %r320, %r359, %r1201, %r1202;
	add.s32 	%r360, %r355, %r331;
	setp.ge.s32 	%p83, %r360, %r414;
	setp.eq.s32 	%p84, %r360, %r333;
	or.pred  	%p85, %p83, %p84;
	sub.s32 	%r1203, %r1422, %r361;
	shl.b32 	%r1204, %r1487, 8;
	add.s32 	%r1205, %r1203, %r1204;
	shr.s32 	%r1206, %r1551, 8;
	add.s32 	%r1207, %r1205, %r1206;
	selp.b32 	%r1208, -1610612736, %r1207, %p85;
	setp.lt.s32 	%p86, %r1208, %r1561;
	or.pred  	%p87, %p4, %p86;
	@%p87 bra 	$L__BB6_42;
	add.s64 	%rd79, %rd2, %rd37;
	atom.global.add.u32 	%r362, [%rd79], 1;
	setp.ge.u32 	%p88, %r362, %r421;
	@%p88 bra 	$L__BB6_42;
	mad.lo.s32 	%r1209, %r322, %r421, %r362;
	mul.wide.u32 	%rd80, %r1209, 4;
	add.s64 	%rd81, %rd1, %rd80;
	st.global.u32 	[%rd81], %r360;
$L__BB6_42:
	setp.eq.s32 	%p90, %r360, %r336;
	or.pred  	%p91, %p83, %p90;
	sub.s32 	%r1210, %r1420, %r361;
	shl.b32 	%r1211, %r1485, 8;
	add.s32 	%r1212, %r1210, %r1211;
	shr.s32 	%r1213, %r1549, 8;
	add.s32 	%r1214, %r1212, %r1213;
	selp.b32 	%r1215, -1610612736, %r1214, %p91;
	setp.lt.s32 	%p92, %r1215, %r1562;
	or.pred  	%p94, %p5, %p92;
	@%p94 bra 	$L__BB6_45;
	mul.wide.s32 	%rd82, %r325, 4;
	add.s64 	%rd83, %rd2, %rd82;
	atom.global.add.u32 	%r363, [%rd83], 1;
	setp.ge.u32 	%p95, %r363, %r421;
	@%p95 bra 	$L__BB6_45;
	mad.lo.s32 	%r1216, %r325, %r421, %r363;
	mul.wide.u32 	%rd84, %r1216, 4;
	add.s64 	%rd85, %rd1, %rd84;
	st.global.u32 	[%rd85], %r360;
$L__BB6_45:
	or.b32  	%r364, %r330, 24;
	mov.u32 	%r1217, 31;
	mov.u32 	%r1218, -1;
	shfl.sync.idx.b32 	%r366|%p97, %r320, %r364, %r1217, %r1218;
	add.s32 	%r365, %r360, %r344;
	setp.ge.s32 	%p98, %r365, %r414;
	setp.eq.s32 	%p99, %r365, %r333;
	or.pred  	%p100, %p98, %p99;
	sub.s32 	%r1219, %r1419, %r366;
	shl.b32 	%r1220, %r1484, 8;
	add.s32 	%r1221, %r1219, %r1220;
	shr.s32 	%r1222, %r1548, 8;
	add.s32 	%r1223, %r1221, %r1222;
	selp.b32 	%r1224, -1610612736, %r1223, %p100;
	setp.lt.s32 	%p101, %r1224, %r1561;
	or.pred  	%p102, %p4, %p101;
	@%p102 bra 	$L__BB6_48;
	add.s64 	%rd87, %rd2, %rd37;
	atom.global.add.u32 	%r367, [%rd87], 1;
)ptx"
R"ptx(	setp.ge.u32 	%p103, %r367, %r421;
	@%p103 bra 	$L__BB6_48;
	mad.lo.s32 	%r1225, %r322, %r421, %r367;
	mul.wide.u32 	%rd88, %r1225, 4;
	add.s64 	%rd89, %rd1, %rd88;
	st.global.u32 	[%rd89], %r365;
$L__BB6_48:
	setp.eq.s32 	%p105, %r365, %r336;
	or.pred  	%p106, %p98, %p105;
	sub.s32 	%r1226, %r1417, %r366;
	shl.b32 	%r1227, %r1482, 8;
	add.s32 	%r1228, %r1226, %r1227;
	shr.s32 	%r1229, %r1546, 8;
	add.s32 	%r1230, %r1228, %r1229;
	selp.b32 	%r1231, -1610612736, %r1230, %p106;
	setp.lt.s32 	%p107, %r1231, %r1562;
	or.pred  	%p109, %p5, %p107;
	@%p109 bra 	$L__BB6_51;
	mul.wide.s32 	%rd90, %r325, 4;
	add.s64 	%rd91, %rd2, %rd90;
	atom.global.add.u32 	%r368, [%rd91], 1;
	setp.ge.u32 	%p110, %r368, %r421;
	@%p110 bra 	$L__BB6_51;
	mad.lo.s32 	%r1232, %r325, %r421, %r368;
	mul.wide.u32 	%rd92, %r1232, 4;
	add.s64 	%rd93, %rd1, %rd92;
	st.global.u32 	[%rd93], %r365;
$L__BB6_51:
	add.s32 	%r369, %r330, 25;
	mov.u32 	%r1233, 31;
	mov.u32 	%r1234, -1;
	shfl.sync.idx.b32 	%r371|%p112, %r320, %r369, %r1233, %r1234;
	add.s32 	%r370, %r365, %r331;
	setp.ge.s32 	%p113, %r370, %r414;
	setp.eq.s32 	%p114, %r370, %r333;
	or.pred  	%p115, %p113, %p114;
	sub.s32 	%r1235, %r1418, %r371;
	shl.b32 	%r1236, %r1483, 8;
	add.s32 	%r1237, %r1235, %r1236;
	shr.s32 	%r1238, %r1547, 8;
	add.s32 	%r1239, %r1237, %r1238;
	selp.b32 	%r1240, -1610612736, %r1239, %p115;
	setp.lt.s32 	%p116, %r1240, %r1561;
	or.pred  	%p117, %p4, %p116;
	@%p117 bra 	$L__BB6_54;
	add.s64 	%rd95, %rd2, %rd37;
	atom.global.add.u32 	%r372, [%rd95], 1;
	setp.ge.u32 	%p118, %r372, %r421;
	@%p118 bra 	$L__BB6_54;
	mad.lo.s32 	%r1241, %r322, %r421, %r372;
	mul.wide.u32 	%rd96, %r1241, 4;
	add.s64 	%rd97, %rd1, %rd96;
	st.global.u32 	[%rd97], %r370;
$L__BB6_54:
	setp.eq.s32 	%p120, %r370, %r336;
	or.pred  	%p121, %p113, %p120;
	sub.s32 	%r1242, %r1416, %r371;
	shl.b32 	%r1243, %r1481, 8;
	add.s32 	%r1244, %r1242, %r1243;
	shr.s32 	%r1245, %r1545, 8;
	add.s32 	%r1246, %r1244, %r1245;
	selp.b32 	%r1247, -1610612736, %r1246, %p121;
	setp.lt.s32 	%p122, %r1247, %r1562;
	or.pred  	%p124, %p5, %p122;
	@%p124 bra 	$L__BB6_57;
	mul.wide.s32 	%rd98, %r325, 4;
	add.s64 	%rd99, %rd2, %rd98;
	atom.global.add.u32 	%r373, [%rd99], 1;
	setp.ge.u32 	%p125, %r373, %r421;
	@%p125 bra 	$L__BB6_57;
	mad.lo.s32 	%r1248, %r325, %r421, %r373;
	mul.wide.u32 	%rd100, %r1248, 4;
	add.s64 	%rd101, %rd1, %rd100;
	st.global.u32 	[%rd101], %r370;
$L__BB6_57:
	mov.u32 	%r1249, 31;
	mov.u32 	%r1250, -1;
	shfl.sync.idx.b32 	%r375|%p127, %r321, %r330, %r1249, %r1250;
	add.s32 	%r374, %r370, %r344;
	setp.ge.s32 	%p128, %r374, %r414;
	setp.eq.s32 	%p129, %r374, %r333;
	or.pred  	%p130, %p128, %p129;
	sub.s32 	%r1251, %r1415, %r375;
	shl.b32 	%r1252, %r1480, 8;
	add.s32 	%r1253, %r1251, %r1252;
	shr.s32 	%r1254, %r1544, 8;
	add.s32 	%r1255, %r1253, %r1254;
	selp.b32 	%r1256, -1610612736, %r1255, %p130;
	setp.lt.s32 	%p131, %r1256, %r1561;
	or.pred  	%p132, %p4, %p131;
	@%p132 bra 	$L__BB6_60;
	add.s64 	%rd103, %rd2, %rd37;
	atom.global.add.u32 	%r376, [%rd103], 1;
	setp.ge.u32 	%p133, %r376, %r421;
	@%p133 bra 	$L__BB6_60;
	mad.lo.s32 	%r1257, %r322, %r421, %r376;
	mul.wide.u32 	%rd104, %r1257, 4;
	add.s64 	%rd105, %rd1, %rd104;
	st.global.u32 	[%rd105], %r374;
$L__BB6_60:
	setp.eq.s32 	%p135, %r374, %r336;
	or.pred  	%p136, %p128, %p135;
	sub.s32 	%r1258, %r1413, %r375;
	shl.b32 	%r1259, %r1478, 8;
	add.s32 	%r1260, %r1258, %r1259;
	shr.s32 	%r1261, %r1542, 8;
	add.s32 	%r1262, %r1260, %r1261;
	selp.b32 	%r1263, -1610612736, %r1262, %p136;
	setp.lt.s32 	%p137, %r1263, %r1562;
	or.pred  	%p139, %p5, %p137;
	@%p139 bra 	$L__BB6_63;
	mul.wide.s32 	%rd106, %r325, 4;
	add.s64 	%rd107, %rd2, %rd106;
	atom.global.add.u32 	%r377, [%rd107], 1;
	setp.ge.u32 	%p140, %r377, %r421;
	@%p140 bra 	$L__BB6_63;
	mad.lo.s32 	%r1264, %r325, %r421, %r377;
	mul.wide.u32 	%rd108, %r1264, 4;
	add.s64 	%rd109, %rd1, %rd108;
	st.global.u32 	[%rd109], %r374;
$L__BB6_63:
	mov.u32 	%r1265, 31;
	mov.u32 	%r1266, -1;
	shfl.sync.idx.b32 	%r379|%p142, %r321, %r338, %r1265, %r1266;
	add.s32 	%r378, %r374, %r331;
	setp.ge.s32 	%p143, %r378, %r414;
	setp.eq.s32 	%p144, %r378, %r333;
	or.pred  	%p145, %p143, %p144;
	sub.s32 	%r1267, %r1414, %r379;
	shl.b32 	%r1268, %r1479, 8;
	add.s32 	%r1269, %r1267, %r1268;
	shr.s32 	%r1270, %r1543, 8;
	add.s32 	%r1271, %r1269, %r1270;
	selp.b32 	%r1272, -1610612736, %r1271, %p145;
	setp.lt.s32 	%p146, %r1272, %r1561;
	or.pred  	%p147, %p4, %p146;
	@%p147 bra 	$L__BB6_66;
	add.s64 	%rd111, %rd2, %rd37;
	atom.global.add.u32 	%r380, [%rd111], 1;
	setp.ge.u32 	%p148, %r380, %r421;
	@%p148 bra 	$L__BB6_66;
	mad.lo.s32 	%r1273, %r322, %r421, %r380;
	mul.wide.u32 	%rd112, %r1273, 4;
	add.s64 	%rd113, %rd1, %rd112;
	st.global.u32 	[%rd113], %r378;
$L__BB6_66:
	setp.eq.s32 	%p150, %r378, %r336;
	or.pred  	%p151, %p143, %p150;
	sub.s32 	%r1274, %r1412, %r379;
	shl.b32 	%r1275, %r1477, 8;
	add.s32 	%r1276, %r1274, %r1275;
	shr.s32 	%r1277, %r1541, 8;
	add.s32 	%r1278, %r1276, %r1277;
	selp.b32 	%r1279, -1610612736, %r1278, %p151;
	setp.lt.s32 	%p152, %r1279, %r1562;
	or.pred  	%p154, %p5, %p152;
	@%p154 bra 	$L__BB6_69;
	mul.wide.s32 	%rd114, %r325, 4;
	add.s64 	%rd115, %rd2, %rd114;
	atom.global.add.u32 	%r381, [%rd115], 1;
	setp.ge.u32 	%p155, %r381, %r421;
	@%p155 bra 	$L__BB6_69;
	mad.lo.s32 	%r1280, %r325, %r421, %r381;
	mul.wide.u32 	%rd116, %r1280, 4;
	add.s64 	%rd117, %rd1, %rd116;
	st.global.u32 	[%rd117], %r378;
$L__BB6_69:
	mov.u32 	%r1281, 31;
	mov.u32 	%r1282, -1;
	shfl.sync.idx.b32 	%r383|%p157, %r321, %r343, %r1281, %r1282;
	add.s32 	%r382, %r378, %r344;
	setp.ge.s32 	%p158, %r382, %r414;
	setp.eq.s32 	%p159, %r382, %r333;
	or.pred  	%p160, %p158, %p159;
	sub.s32 	%r1283, %r1411, %r383;
	shl.b32 	%r1284, %r1476, 8;
	add.s32 	%r1285, %r1283, %r1284;
	shr.s32 	%r1286, %r1540, 8;
	add.s32 	%r1287, %r1285, %r1286;
	selp.b32 	%r1288, -1610612736, %r1287, %p160;
	setp.lt.s32 	%p161, %r1288, %r1561;
	or.pred  	%p162, %p4, %p161;
	@%p162 bra 	$L__BB6_72;
	add.s64 	%rd119, %rd2, %rd37;
	atom.global.add.u32 	%r384, [%rd119], 1;
	setp.ge.u32 	%p163, %r384, %r421;
	@%p163 bra 	$L__BB6_72;
	mad.lo.s32 	%r1289, %r322, %r421, %r384;
	mul.wide.u32 	%rd120, %r1289, 4;
	add.s64 	%rd121, %rd1, %rd120;
	st.global.u32 	[%rd121], %r382;
$L__BB6_72:
	setp.eq.s32 	%p165, %r382, %r336;
	or.pred  	%p166, %p158, %p165;
	sub.s32 	%r1290, %r1409, %r383;
	shl.b32 	%r1291, %r1474, 8;
	add.s32 	%r1292, %r1290, %r1291;
	shr.s32 	%r1293, %r1538, 8;
	add.s32 	%r1294, %r1292, %r1293;
	selp.b32 	%r1295, -1610612736, %r1294, %p166;
	setp.lt.s32 	%p167, %r1295, %r1562;
	or.pred  	%p169, %p5, %p167;
	@%p169 bra 	$L__BB6_75;
	mul.wide.s32 	%rd122, %r325, 4;
	add.s64 	%rd123, %rd2, %rd122;
	atom.global.add.u32 	%r385, [%rd123], 1;
	setp.ge.u32 	%p170, %r385, %r421;
	@%p170 bra 	$L__BB6_75;
	mad.lo.s32 	%r1296, %r325, %r421, %r385;
	mul.wide.u32 	%rd124, %r1296, 4;
	add.s64 	%rd125, %rd1, %rd124;
	st.global.u32 	[%rd125], %r382;
$L__BB6_75:
	mov.u32 	%r1297, 31;
	mov.u32 	%r1298, -1;
	shfl.sync.idx.b32 	%r387|%p172, %r321, %r349, %r1297, %r1298;
	add.s32 	%r386, %r382, %r331;
	setp.ge.s32 	%p173, %r386, %r414;
	setp.eq.s32 	%p174, %r386, %r333;
	or.pred  	%p175, %p173, %p174;
	sub.s32 	%r1299, %r1410, %r387;
	add.s32 	%r1300, %r1299, %r1475;
	add.s32 	%r1301, %r1300, %r1539;
	selp.b32 	%r1302, -1610612736, %r1301, %p175;
	setp.lt.s32 	%p176, %r1302, %r1561;
	or.pred  	%p177, %p4, %p176;
	@%p177 bra 	$L__BB6_78;
	add.s64 	%rd127, %rd2, %rd37;
	atom.global.add.u32 	%r388, [%rd127], 1;
	setp.ge.u32 	%p178, %r388, %r421;
	@%p178 bra 	$L__BB6_78;
	mad.lo.s32 	%r1303, %r322, %r421, %r388;
	mul.wide.u32 	%rd128, %r1303, 4;
	add.s64 	%rd129, %rd1, %rd128;
	st.global.u32 	[%rd129], %r386;
$L__BB6_78:
	setp.eq.s32 	%p180, %r386, %r336;
	or.pred  	%p181, %p173, %p180;
	sub.s32 	%r1304, %r1408, %r387;
	add.s32 	%r1305, %r1304, %r1473;
	add.s32 	%r1306, %r1305, %r1537;
	selp.b32 	%r1307, -1610612736, %r1306, %p181;
	setp.lt.s32 	%p182, %r1307, %r1562;
	or.pred  	%p184, %p5, %p182;
	@%p184 bra 	$L__BB6_81;
	mul.wide.s32 	%rd130, %r325, 4;
	add.s64 	%rd131, %rd2, %rd130;
	atom.global.add.u32 	%r389, [%rd131], 1;
	setp.ge.u32 	%p185, %r389, %r421;
	@%p185 bra 	$L__BB6_81;
	mad.lo.s32 	%r1308, %r325, %r421, %r389;
	mul.wide.u32 	%rd132, %r1308, 4;
	add.s64 	%rd133, %rd1, %rd132;
	st.global.u32 	[%rd133], %r386;
$L__BB6_81:
	mov.u32 	%r1309, 31;
	mov.u32 	%r1310, -1;
	shfl.sync.idx.b32 	%r391|%p187, %r321, %r354, %r1309, %r1310;
	add.s32 	%r390, %r386, %r344;
	setp.ge.s32 	%p188, %r390, %r414;
	setp.eq.s32 	%p189, %r390, %r333;
	or.pred  	%p190, %p188, %p189;
	sub.s32 	%r1311, %r1407, %r391;
	add.s32 	%r1312, %r1311, %r1472;
	add.s32 	%r1313, %r1312, %r1536;
	selp.b32 	%r1314, -1610612736, %r1313, %p190;
	setp.lt.s32 	%p191, %r1314, %r1561;
	or.pred  	%p192, %p4, %p191;
	@%p192 bra 	$L__BB6_84;
	add.s64 	%rd135, %rd2, %rd37;
	atom.global.add.u32 	%r392, [%rd135], 1;
	setp.ge.u32 	%p193, %r392, %r421;
	@%p193 bra 	$L__BB6_84;
	mad.lo.s32 	%r1315, %r322, %r421, %r392;
	mul.wide.u32 	%rd136, %r1315, 4;
	add.s64 	%rd137, %rd1, %rd136;
	st.global.u32 	[%rd137], %r390;
$L__BB6_84:
	setp.eq.s32 	%p195, %r390, %r336;
	or.pred  	%p196, %p188, %p195;
	sub.s32 	%r1316, %r1405, %r391;
	add.s32 	%r1317, %r1316, %r1470;
	add.s32 	%r1318, %r1317, %r1534;
	selp.b32 	%r1319, -1610612736, %r1318, %p196;
	setp.lt.s32 	%p197, %r1319, %r1562;
	or.pred  	%p199, %p5, %p197;
	@%p199 bra 	$L__BB6_87;
	mul.wide.s32 	%rd138, %r325, 4;
	add.s64 	%rd139, %rd2, %rd138;
	atom.global.add.u32 	%r393, [%rd139], 1;
	setp.ge.u32 	%p200, %r393, %r421;
	@%p200 bra 	$L__BB6_87;
	mad.lo.s32 	%r1320, %r325, %r421, %r393;
	mul.wide.u32 	%rd140, %r1320, 4;
	add.s64 	%rd141, %rd1, %rd140;
	st.global.u32 	[%rd141], %r390;
$L__BB6_87:
	mov.u32 	%r1321, 31;
	mov.u32 	%r1322, -1;
	shfl.sync.idx.b32 	%r395|%p202, %r321, %r359, %r1321, %r1322;
	add.s32 	%r394, %r390, %r331;
	setp.ge.s32 	%p203, %r394, %r414;
	setp.eq.s32 	%p204, %r394, %r333;
	or.pred  	%p205, %p203, %p204;
	sub.s32 	%r1323, %r1406, %r395;
	add.s32 	%r1324, %r1323, %r1471;
	add.s32 	%r1325, %r1324, %r1535;
	selp.b32 	%r1326, -1610612736, %r1325, %p205;
	setp.lt.s32 	%p206, %r1326, %r1561;
	or.pred  	%p207, %p4, %p206;
	@%p207 bra 	$L__BB6_90;
	add.s64 	%rd143, %rd2, %rd37;
	atom.global.add.u32 	%r396, [%rd143], 1;
	setp.ge.u32 	%p208, %r396, %r421;
	@%p208 bra 	$L__BB6_90;
	mad.lo.s32 	%r1327, %r322, %r421, %r396;
	mul.wide.u32 	%rd144, %r1327, 4;
	add.s64 	%rd145, %rd1, %rd144;
	st.global.u32 	[%rd145], %r394;
$L__BB6_90:
	setp.eq.s32 	%p210, %r394, %r336;
	or.pred  	%p211, %p203, %p210;
	sub.s32 	%r1328, %r1404, %r395;
	add.s32 	%r1329, %r1328, %r1469;
	add.s32 	%r1330, %r1329, %r1533;
	selp.b32 	%r1331, -1610612736, %r1330, %p211;
	setp.lt.s32 	%p212, %r1331, %r1562;
	or.pred  	%p214, %p5, %p212;
	@%p214 bra 	$L__BB6_93;
	mul.wide.s32 	%rd146, %r325, 4;
	add.s64 	%rd147, %rd2, %rd146;
	atom.global.add.u32 	%r397, [%rd147], 1;
	setp.ge.u32 	%p215, %r397, %r421;
	@%p215 bra 	$L__BB6_93;
	mad.lo.s32 	%r1332, %r325, %r421, %r397;
	mul.wide.u32 	%rd148, %r1332, 4;
	add.s64 	%rd149, %rd1, %rd148;
	st.global.u32 	[%rd149], %r394;
$L__BB6_93:
	mov.u32 	%r1333, 31;
	mov.u32 	%r1334, -1;
	shfl.sync.idx.b32 	%r399|%p217, %r321, %r364, %r1333, %r1334;
	add.s32 	%r398, %r394, %r344;
	setp.ge.s32 	%p218, %r398, %r414;
	setp.eq.s32 	%p219, %r398, %r333;
	or.pred  	%p220, %p218, %p219;
	sub.s32 	%r1335, %r1403, %r399;
	add.s32 	%r1336, %r1335, %r1468;
	add.s32 	%r1337, %r1336, %r1532;
	selp.b32 	%r1338, -1610612736, %r1337, %p220;
	setp.lt.s32 	%p221, %r1338, %r1561;
	or.pred  	%p222, %p4, %p221;
	@%p222 bra 	$L__BB6_96;
	add.s64 	%rd151, %rd2, %rd37;
	atom.global.add.u32 	%r400, [%rd151], 1;
	setp.ge.u32 	%p223, %r400, %r421;
	@%p223 bra 	$L__BB6_96;
	mad.lo.s32 	%r1339, %r322, %r421, %r400;
	mul.wide.u32 	%rd152, %r1339, 4;
	add.s64 	%rd153, %rd1, %rd152;
	st.global.u32 	[%rd153], %r398;
$L__BB6_96:
	setp.eq.s32 	%p225, %r398, %r336;
	or.pred  	%p226, %p218, %p225;
	sub.s32 	%r1340, %r1401, %r399;
	add.s32 	%r1341, %r1340, %r1466;
)ptx"
R"ptx(	add.s32 	%r1342, %r1341, %r1530;
	selp.b32 	%r1343, -1610612736, %r1342, %p226;
	setp.lt.s32 	%p227, %r1343, %r1562;
	or.pred  	%p229, %p5, %p227;
	@%p229 bra 	$L__BB6_99;
	mul.wide.s32 	%rd154, %r325, 4;
	add.s64 	%rd155, %rd2, %rd154;
	atom.global.add.u32 	%r401, [%rd155], 1;
	setp.ge.u32 	%p230, %r401, %r421;
	@%p230 bra 	$L__BB6_99;
	mad.lo.s32 	%r1344, %r325, %r421, %r401;
	mul.wide.u32 	%rd156, %r1344, 4;
	add.s64 	%rd157, %rd1, %rd156;
	st.global.u32 	[%rd157], %r398;
$L__BB6_99:
	mov.u32 	%r1345, 31;
	mov.u32 	%r1346, -1;
	shfl.sync.idx.b32 	%r403|%p232, %r321, %r369, %r1345, %r1346;
	add.s32 	%r402, %r398, %r331;
	setp.ge.s32 	%p233, %r402, %r414;
	setp.eq.s32 	%p234, %r402, %r333;
	or.pred  	%p235, %p233, %p234;
	sub.s32 	%r1347, %r1402, %r403;
	add.s32 	%r1348, %r1347, %r1467;
	add.s32 	%r1349, %r1348, %r1531;
	selp.b32 	%r1350, -1610612736, %r1349, %p235;
	setp.lt.s32 	%p236, %r1350, %r1561;
	or.pred  	%p237, %p4, %p236;
	@%p237 bra 	$L__BB6_102;
	add.s64 	%rd159, %rd2, %rd37;
	atom.global.add.u32 	%r404, [%rd159], 1;
	setp.ge.u32 	%p238, %r404, %r421;
	@%p238 bra 	$L__BB6_102;
	mad.lo.s32 	%r1351, %r322, %r421, %r404;
	mul.wide.u32 	%rd160, %r1351, 4;
	add.s64 	%rd161, %rd1, %rd160;
	st.global.u32 	[%rd161], %r402;
$L__BB6_102:
	setp.eq.s32 	%p240, %r402, %r336;
	or.pred  	%p241, %p233, %p240;
	sub.s32 	%r1352, %r1400, %r403;
	add.s32 	%r1353, %r1352, %r1465;
	add.s32 	%r1354, %r1353, %r1529;
	selp.b32 	%r1355, -1610612736, %r1354, %p241;
	setp.lt.s32 	%p242, %r1355, %r1562;
	or.pred  	%p244, %p5, %p242;
	@%p244 bra 	$L__BB6_105;
	mul.wide.s32 	%rd162, %r325, 4;
	add.s64 	%rd163, %rd2, %rd162;
	atom.global.add.u32 	%r405, [%rd163], 1;
	setp.ge.u32 	%p245, %r405, %r421;
	@%p245 bra 	$L__BB6_105;
	mad.lo.s32 	%r1356, %r325, %r421, %r405;
	mul.wide.u32 	%rd164, %r1356, 4;
	add.s64 	%rd165, %rd1, %rd164;
	st.global.u32 	[%rd165], %r402;
$L__BB6_105:
	ret;
}
	// .globl	stripe_kth
.visible .entry stripe_kth(
	.param .align 8 .b8 stripe_kth_param_0[88],
	.param .align 8 .b8 stripe_kth_param_1[48]
)
{
	.reg .pred 	%p<33>;
	.reg .f32 	%f<3>;
	.reg .b32 	%r<169>;
	.reg .f64 	%fd<31>;
	.reg .b64 	%rd<105>;
	// demoted variable
	.shared .align 4 .b8 _ZZ10stripe_kthE3row[4096];
	// demoted variable
	.shared .align 4 .b8 _ZZ10stripe_kthE4hist[1024];
	ld.param.v2.u32 	{%r63, %r64}, [stripe_kth_param_0+64];
	ld.param.v2.u32 	{%r65, %r66}, [stripe_kth_param_0+72];
	ld.param.v2.u32 	{%r67, %r68}, [stripe_kth_param_1];
	ld.param.v2.u32 	{%r69, %r70}, [stripe_kth_param_1+8];
	ld.param.u64 	%rd26, [stripe_kth_param_1+40];
	ld.param.u64 	%rd24, [stripe_kth_param_1+24];
	ld.param.u64 	%rd23, [stripe_kth_param_1+16];
	ld.param.u64 	%rd22, [stripe_kth_param_0+56];
	ld.param.u64 	%rd21, [stripe_kth_param_0+48];
	ld.param.u64 	%rd17, [stripe_kth_param_0+16];
	cvta.to.global.u64 	%rd1, %rd23;
	mov.u32 	%r1, %ctaid.x;
	shr.s32 	%r71, %r64, 31;
	shr.u32 	%r72, %r71, 26;
	add.s32 	%r73, %r64, %r72;
	shr.s32 	%r3, %r73, 6;
	mov.u32 	%r4, %tid.x;
	setp.lt.s32 	%p1, %r4, %r3;
	@%p1 bra 	$L__BB7_1;
	bra.uni 	$L__BB7_7;
$L__BB7_1:
	mul.lo.s32 	%r5, %r3, %r1;
	not.b32 	%r74, %r4;
	add.s32 	%r6, %r3, %r74;
	shr.u32 	%r75, %r6, 8;
	add.s32 	%r76, %r75, 1;
	and.b32  	%r155, %r76, 3;
	setp.eq.s32 	%p2, %r155, 0;
	mov.u32 	%r156, %r4;
	@%p2 bra 	$L__BB7_4;
	mov.u64 	%rd30, _ZZ10stripe_kthE3row;
	mov.u32 	%r156, %r4;
$L__BB7_3:
	.pragma "nounroll";
	add.s32 	%r77, %r156, %r5;
	mul.wide.s32 	%rd27, %r77, 4;
	add.s64 	%rd28, %rd1, %rd27;
	ld.global.u32 	%r78, [%rd28];
	mov.u32 	%r79, 2147483647;
	sub.s32 	%r80, %r79, %r78;
	mul.wide.s32 	%rd29, %r156, 4;
	add.s64 	%rd31, %rd30, %rd29;
	st.shared.u32 	[%rd31], %r80;
	add.s32 	%r156, %r156, 256;
	add.s32 	%r155, %r155, -1;
	setp.ne.s32 	%p3, %r155, 0;
	@%p3 bra 	$L__BB7_3;
$L__BB7_4:
	setp.lt.u32 	%p4, %r6, 768;
	@%p4 bra 	$L__BB7_7;
	mov.u64 	%rd35, _ZZ10stripe_kthE3row;
$L__BB7_6:
	add.s32 	%r81, %r156, %r5;
	mul.wide.s32 	%rd32, %r81, 4;
	add.s64 	%rd33, %rd1, %rd32;
	ld.global.u32 	%r82, [%rd33];
	mov.u32 	%r83, 2147483647;
	sub.s32 	%r84, %r83, %r82;
	mul.wide.s32 	%rd34, %r156, 4;
	add.s64 	%rd36, %rd35, %rd34;
	st.shared.u32 	[%rd36], %r84;
	ld.global.u32 	%r85, [%rd33+1024];
	sub.s32 	%r86, %r83, %r85;
	st.shared.u32 	[%rd36+1024], %r86;
	ld.global.u32 	%r87, [%rd33+2048];
	sub.s32 	%r88, %r83, %r87;
	st.shared.u32 	[%rd36+2048], %r88;
	ld.global.u32 	%r89, [%rd33+3072];
	sub.s32 	%r90, %r83, %r89;
	st.shared.u32 	[%rd36+3072], %r90;
	add.s32 	%r156, %r156, 1024;
	setp.lt.s32 	%p5, %r156, %r3;
	@%p5 bra 	$L__BB7_6;
$L__BB7_7:
	cvta.to.global.u64 	%rd3, %rd22;
	not.b32 	%r94, %r4;
	add.s32 	%r17, %r3, %r94;
	shr.u32 	%r95, %r17, 8;
	add.s32 	%r96, %r95, 1;
	bar.sync 	0;
	mul.wide.s32 	%rd37, %r4, 4;
	mov.u64 	%rd38, _ZZ10stripe_kthE4hist;
	add.s64 	%rd4, %rd38, %rd37;
	and.b32  	%r18, %r96, 3;
	mov.u64 	%rd39, _ZZ10stripe_kthE3row;
	add.s64 	%rd5, %rd39, %rd37;
	add.s32 	%r19, %r4, 256;
	add.s32 	%r20, %r4, 512;
	add.s32 	%r21, %r4, 768;
	cvta.to.global.u64 	%rd6, %rd26;
	cvta.to.global.u64 	%rd7, %rd24;
	cvta.to.global.u64 	%rd8, %rd21;
	cvta.to.global.u64 	%rd9, %rd17;
	mov.u32 	%r93, 0;
	mov.u32 	%r158, 24;
	mov.u32 	%r167, %r93;
	mov.u32 	%r160, %r93;
$L__BB7_8:
	mov.u32 	%r23, %r158;
	st.shared.u32 	[%rd4], %r93;
	bar.sync 	0;
	setp.ge.s32 	%p6, %r4, %r3;
	@%p6 bra 	$L__BB7_36;
	setp.eq.s32 	%p7, %r23, 24;
	add.s32 	%r26, %r23, 8;
	@%p7 bra 	$L__BB7_30;
	bra.uni 	$L__BB7_10;
$L__BB7_30:
	setp.eq.s32 	%p20, %r18, 0;
	mov.u32 	%r163, %r4;
	@%p20 bra 	$L__BB7_34;
	setp.eq.s32 	%p21, %r18, 1;
	ld.shared.u8 	%r126, [%rd5+3];
	mul.wide.u32 	%rd70, %r126, 4;
	add.s64 	%rd72, %rd38, %rd70;
	atom.shared.add.u32 	%r127, [%rd72], 1;
	mov.u32 	%r163, %r19;
	@%p21 bra 	$L__BB7_34;
	setp.eq.s32 	%p22, %r18, 2;
	ld.shared.u8 	%r128, [%rd5+1027];
	mul.wide.u32 	%rd73, %r128, 4;
	add.s64 	%rd75, %rd38, %rd73;
	atom.shared.add.u32 	%r129, [%rd75], 1;
	mov.u32 	%r163, %r20;
	@%p22 bra 	$L__BB7_34;
	ld.shared.u8 	%r130, [%rd5+2051];
	mul.wide.u32 	%rd76, %r130, 4;
	add.s64 	%rd78, %rd38, %rd76;
	atom.shared.add.u32 	%r131, [%rd78], 1;
	mov.u32 	%r163, %r21;
$L__BB7_34:
	setp.lt.u32 	%p23, %r17, 768;
	@%p23 bra 	$L__BB7_36;
$L__BB7_35:
	mul.wide.s32 	%rd79, %r163, 4;
	add.s64 	%rd81, %rd39, %rd79;
	ld.shared.u8 	%r132, [%rd81+3];
	mul.wide.u32 	%rd82, %r132, 4;
	add.s64 	%rd84, %rd38, %rd82;
	atom.shared.add.u32 	%r133, [%rd84], 1;
	ld.shared.u8 	%r134, [%rd81+1027];
	mul.wide.u32 	%rd85, %r134, 4;
	add.s64 	%rd86, %rd38, %rd85;
	atom.shared.add.u32 	%r135, [%rd86], 1;
	ld.shared.u8 	%r136, [%rd81+2051];
	mul.wide.u32 	%rd87, %r136, 4;
	add.s64 	%rd88, %rd38, %rd87;
	atom.shared.add.u32 	%r137, [%rd88], 1;
	ld.shared.u8 	%r138, [%rd81+3075];
	mul.wide.u32 	%rd89, %r138, 4;
	add.s64 	%rd90, %rd38, %rd89;
	atom.shared.add.u32 	%r139, [%rd90], 1;
	add.s32 	%r163, %r163, 1024;
	setp.lt.s32 	%p24, %r163, %r3;
	@%p24 bra 	$L__BB7_35;
	bra.uni 	$L__BB7_36;
$L__BB7_10:
	setp.eq.s32 	%p8, %r18, 0;
	mov.u32 	%r161, %r4;
	@%p8 bra 	$L__BB7_19;
	ld.shared.u32 	%r27, [%rd5];
	shr.u32 	%r98, %r27, %r26;
	setp.ne.s32 	%p9, %r98, %r160;
	@%p9 bra 	$L__BB7_13;
	shr.u32 	%r99, %r27, %r23;
	shl.b32 	%r100, %r99, 2;
	cvt.u64.u32 	%rd40, %r100;
	and.b64  	%rd41, %rd40, 1020;
	add.s64 	%rd43, %rd38, %rd41;
	atom.shared.add.u32 	%r101, [%rd43], 1;
$L__BB7_13:
	setp.eq.s32 	%p10, %r18, 1;
	mov.u32 	%r161, %r19;
	@%p10 bra 	$L__BB7_19;
	ld.shared.u32 	%r28, [%rd5+1024];
	shr.u32 	%r102, %r28, %r26;
	setp.ne.s32 	%p11, %r102, %r160;
	@%p11 bra 	$L__BB7_16;
	shr.u32 	%r103, %r28, %r23;
	shl.b32 	%r104, %r103, 2;
	cvt.u64.u32 	%rd44, %r104;
	and.b64  	%rd45, %rd44, 1020;
	add.s64 	%rd47, %rd38, %rd45;
	atom.shared.add.u32 	%r105, [%rd47], 1;
$L__BB7_16:
	setp.eq.s32 	%p12, %r18, 2;
	mov.u32 	%r161, %r20;
	@%p12 bra 	$L__BB7_19;
	ld.shared.u32 	%r29, [%rd5+2048];
	shr.u32 	%r106, %r29, %r26;
	setp.ne.s32 	%p13, %r106, %r160;
	mov.u32 	%r161, %r21;
	@%p13 bra 	$L__BB7_19;
	shr.u32 	%r107, %r29, %r23;
	shl.b32 	%r108, %r107, 2;
	cvt.u64.u32 	%rd48, %r108;
	and.b64  	%rd49, %rd48, 1020;
	add.s64 	%rd51, %rd38, %rd49;
	atom.shared.add.u32 	%r109, [%rd51], 1;
	mov.u32 	%r161, %r21;
$L__BB7_19:
	setp.lt.u32 	%p14, %r17, 768;
	@%p14 bra 	$L__BB7_36;
	mul.wide.s32 	%rd52, %r161, 4;
	add.s64 	%rd104, %rd39, %rd52;
$L__BB7_21:
	ld.shared.u32 	%r32, [%rd104];
	shr.u32 	%r110, %r32, %r26;
	setp.ne.s32 	%p15, %r110, %r160;
	@%p15 bra 	$L__BB7_23;
	shr.u32 	%r111, %r32, %r23;
	shl.b32 	%r112, %r111, 2;
	cvt.u64.u32 	%rd54, %r112;
	and.b64  	%rd55, %rd54, 1020;
	add.s64 	%rd57, %rd38, %rd55;
	atom.shared.add.u32 	%r113, [%rd57], 1;
$L__BB7_23:
	ld.shared.u32 	%r33, [%rd104+1024];
	shr.u32 	%r114, %r33, %r26;
	setp.ne.s32 	%p16, %r114, %r160;
	@%p16 bra 	$L__BB7_25;
	shr.u32 	%r115, %r33, %r23;
	shl.b32 	%r116, %r115, 2;
	cvt.u64.u32 	%rd58, %r116;
	and.b64  	%rd59, %rd58, 1020;
	add.s64 	%rd61, %rd38, %rd59;
	atom.shared.add.u32 	%r117, [%rd61], 1;
$L__BB7_25:
	ld.shared.u32 	%r34, [%rd104+2048];
	shr.u32 	%r118, %r34, %r26;
	setp.ne.s32 	%p17, %r118, %r160;
	@%p17 bra 	$L__BB7_27;
	shr.u32 	%r119, %r34, %r23;
	shl.b32 	%r120, %r119, 2;
	cvt.u64.u32 	%rd62, %r120;
	and.b64  	%rd63, %rd62, 1020;
	add.s64 	%rd65, %rd38, %rd63;
	atom.shared.add.u32 	%r121, [%rd65], 1;
$L__BB7_27:
	ld.shared.u32 	%r35, [%rd104+3072];
	shr.u32 	%r122, %r35, %r26;
	setp.ne.s32 	%p18, %r122, %r160;
	@%p18 bra 	$L__BB7_29;
	shr.u32 	%r123, %r35, %r23;
	shl.b32 	%r124, %r123, 2;
	cvt.u64.u32 	%rd66, %r124;
	and.b64  	%rd67, %rd66, 1020;
	add.s64 	%rd69, %rd38, %rd67;
	atom.shared.add.u32 	%r125, [%rd69], 1;
$L__BB7_29:
	add.s64 	%rd104, %rd104, 4096;
	add.s32 	%r161, %r161, 1024;
	setp.lt.s32 	%p19, %r161, %r3;
	@%p19 bra 	$L__BB7_21;
$L__BB7_36:
	bar.sync 	0;
	mov.u32 	%r165, 0;
	bra.uni 	$L__BB7_37;
$L__BB7_48:
	add.s32 	%r165, %r165, 4;
	mov.u32 	%r167, %r48;
$L__BB7_37:
	mul.wide.s32 	%rd91, %r165, 4;
	add.s64 	%rd13, %rd38, %rd91;
	ld.shared.u32 	%r141, [%rd13];
	add.s32 	%r42, %r141, %r167;
	setp.ge.s32 	%p25, %r42, %r69;
	mov.u32 	%r168, %r165;
	@%p25 bra 	$L__BB7_42;
	add.s32 	%r168, %r165, 1;
	ld.shared.u32 	%r142, [%rd13+4];
	add.s32 	%r44, %r142, %r42;
	setp.ge.s32 	%p26, %r44, %r69;
	mov.u32 	%r167, %r42;
	@%p26 bra 	$L__BB7_42;
	add.s32 	%r168, %r165, 2;
	ld.shared.u32 	%r143, [%rd13+8];
	add.s32 	%r46, %r143, %r44;
	setp.ge.s32 	%p27, %r46, %r69;
	mov.u32 	%r167, %r44;
	@%p27 bra 	$L__BB7_42;
	add.s32 	%r168, %r165, 3;
	setp.gt.u32 	%p28, %r168, 254;
	mov.u32 	%r167, %r46;
	@%p28 bra 	$L__BB7_42;
	ld.shared.u32 	%r144, [%rd13+12];
	add.s32 	%r48, %r144, %r46;
	setp.lt.s32 	%p29, %r48, %r69;
	mov.u32 	%r167, %r46;
	@%p29 bra 	$L__BB7_48;
$L__BB7_42:
	shl.b32 	%r145, %r160, 8;
	or.b32  	%r160, %r168, %r145;
	bar.sync 	0;
	add.s32 	%r158, %r23, -8;
	setp.gt.s32 	%p30, %r23, 7;
	@%p30 bra 	$L__BB7_8;
	setp.ne.s32 	%p31, %r4, 0;
	@%p31 bra 	$L__BB7_47;
	mov.u32 	%r146, 2147483647;
	sub.s32 	%r53, %r146, %r160;
	add.s32 	%r147, %r67, %r1;
	cvt.s64.s32 	%rd14, %r147;
	mul.wide.s32 	%rd93, %r147, 4;
	add.s64 	%rd94, %rd3, %rd93;
	mul.wide.s32 	%rd95, %r64, 4;
	add.s64 	%rd96, %rd3, %rd95;
	ld.global.f32 	%f1, [%rd94];
	cvt.f64.f32 	%fd7, %f1;
	ld.global.f32 	%f2, [%rd96];
	cvt.f64.f32 	%fd8, %f2;
	add.rp.f64 	%fd9, %fd7, %fd8;
	cvt.rn.f64.s32 	%fd10, %r65;
	sqrt.rp.f64 	%fd11, %fd10;
	mul.f64 	%fd12, %fd11, 0d4080000000000000;
	add.rp.f64 	%fd13, %fd9, %fd12;
	add.s32 	%r148, %r65, 16;
	cvt.rn.f64.s32 	%fd14, %r148;
	mul.f64 	%fd15, %fd14, 0d3CB0000000000000;
	mul.rp.f64 	%fd16, %fd15, %fd13;
	add.rp.f64 	%fd1, %fd9, %fd16;
	mul.wide.s32 	%rd97, %r147, 8;
	add.s64 	%rd98, %rd8, %rd97;
	ld.global.f64 	%fd2, [%rd98];
	setp.eq.s64 	%p32, %rd17, 0;
	mov.f64 	%fd6, 0d0000000000000000;
	mov.f64 	%fd30, %fd6;
	@%p32 bra 	$L__BB7_46;
	shl.b64 	%rd99, %rd14, 3;
	add.s64 	%rd100, %rd9, %rd99;
	ld.global.f64 	%fd17, [%rd100];
	mov.f64 	%fd18, 0d40CF808000000000;
	mul.rp.f64 	%fd30, %fd18, %fd17;
$L__BB7_46:
	cvt.rn.f64.s32 	%fd19, %r53;
	add.f64 	%fd20, %fd19, 0dC000000000000000;
	mul.f64 	%fd21, %fd20, 0d3F80000000000000;
	add.rp.f64 	%fd22, %fd2, %fd30;
)ptx"
R"ptx(	sub.rp.f64 	%fd23, %fd22, %fd21;
	max.f64 	%fd25, %fd23, %fd6;
	sqrt.rp.f64 	%fd26, %fd25;
	add.rp.f64 	%fd27, %fd26, %fd1;
	mul.f64 	%fd28, %fd1, 0d4080000000000000;
	mul.rp.f64 	%fd29, %fd28, %fd27;
	cvt.rpi.s32.f64 	%r149, %fd29;
	add.s32 	%r150, %r53, -4;
	sub.s32 	%r151, %r150, %r149;
	max.s32 	%r152, %r151, -1610612735;
	mul.wide.s32 	%rd101, %r1, 4;
	add.s64 	%rd102, %rd7, %rd101;
	st.global.u32 	[%rd102], %r152;
	add.s64 	%rd103, %rd6, %rd101;
	mov.u32 	%r153, 0;
	st.global.u32 	[%rd103], %r153;
$L__BB7_47:
	ret;
}
)ptx"
