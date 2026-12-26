	.text
# REGISTER_TYPE Invoke(MANAGER_FUNCTION pFunction, REGISTER_TYPE *pArgumentList, ulong cArguments)
#   r3 = pFunction descriptor, r4 = pArgumentList, r5 = cArguments
	.globl	Invoke
	.section	.rdata,"dr"
	.p2align	2, 0x0
Invoke:
	.long	..Invoke
	.long	.toc
	.text
	.globl	..Invoke
	.def	..Invoke;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..Invoke:
	stw	28, -16(1)
	stw	29, -12(1)
	stw	30, -8(1)
	stw	31, -4(1)
	stw	2, 8(1)
	mflr	30
	slwi	10, 5, 2
	addi	10, 10, 0x5f
	rlwinm	10, 10, 0, 0, 27
	neg	12, 10
	stwux	1, 1, 12
.LInvoke_prolog_end:
	mr	11, 3
	mr	28, 4
	subic.	8, 5, 8
	ble	.LInvoke_reg_args
	addi	10, 1, 52
	addi	7, 28, 28
	mtctr	8
.LInvoke_copy:
	lwzu	9, 4(7)
	stwu	9, 4(10)
	bdnz	.LInvoke_copy
	li	5, 8
.LInvoke_reg_args:
	cmpwi	5, 0
	ble	.LInvoke_call
	lwz	3, 0(28)
	cmpwi	5, 1
	ble	.LInvoke_call
	lwz	4, 4(28)
	cmpwi	5, 2
	ble	.LInvoke_call
	lwz	5, 8(28)
	cmpwi	5, 3
	ble	.LInvoke_call
	lwz	6, 12(28)
	cmpwi	5, 4
	ble	.LInvoke_call
	lwz	7, 16(28)
	cmpwi	5, 5
	ble	.LInvoke_call
	lwz	8, 20(28)
	cmpwi	5, 6
	ble	.LInvoke_call
	lwz	9, 24(28)
	cmpwi	5, 7
	ble	.LInvoke_call
	lwz	10, 28(28)
.LInvoke_call:
	lwz	12, 0(11)
	mtlr	12
	lwz	2, 4(11)
	blrl
	lwz	1, 0(1)
	mtlr	30
	lwz	28, -16(1)
	lwz	29, -12(1)
	lwz	30, -8(1)
	lwz	31, -4(1)
	lwz	2, 8(1)
	blr
.LInvoke_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..Invoke
	.long	.LInvoke_end
	.long	0
	.long	0
	.long	.LInvoke_prolog_end
	.text
	.globl	ObjectStublessClient3
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient3:
	.long	..ObjectStublessClient3
	.long	.toc
	.text
	.globl	..ObjectStublessClient3
	.def	..ObjectStublessClient3;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient3:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient3_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 3
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient3_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient3
	.long	.LObjectStublessClient3_end
	.long	0
	.long	0
	.long	.LObjectStublessClient3_prolog
	.text
	.globl	ObjectStublessClient4
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient4:
	.long	..ObjectStublessClient4
	.long	.toc
	.text
	.globl	..ObjectStublessClient4
	.def	..ObjectStublessClient4;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient4:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient4_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 4
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient4_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient4
	.long	.LObjectStublessClient4_end
	.long	0
	.long	0
	.long	.LObjectStublessClient4_prolog
	.text
	.globl	ObjectStublessClient5
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient5:
	.long	..ObjectStublessClient5
	.long	.toc
	.text
	.globl	..ObjectStublessClient5
	.def	..ObjectStublessClient5;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient5:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient5_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 5
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient5_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient5
	.long	.LObjectStublessClient5_end
	.long	0
	.long	0
	.long	.LObjectStublessClient5_prolog
	.text
	.globl	ObjectStublessClient6
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient6:
	.long	..ObjectStublessClient6
	.long	.toc
	.text
	.globl	..ObjectStublessClient6
	.def	..ObjectStublessClient6;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient6:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient6_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 6
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient6_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient6
	.long	.LObjectStublessClient6_end
	.long	0
	.long	0
	.long	.LObjectStublessClient6_prolog
	.text
	.globl	ObjectStublessClient7
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient7:
	.long	..ObjectStublessClient7
	.long	.toc
	.text
	.globl	..ObjectStublessClient7
	.def	..ObjectStublessClient7;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient7:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient7_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 7
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient7_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient7
	.long	.LObjectStublessClient7_end
	.long	0
	.long	0
	.long	.LObjectStublessClient7_prolog
	.text
	.globl	ObjectStublessClient8
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient8:
	.long	..ObjectStublessClient8
	.long	.toc
	.text
	.globl	..ObjectStublessClient8
	.def	..ObjectStublessClient8;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient8:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient8_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 8
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient8_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient8
	.long	.LObjectStublessClient8_end
	.long	0
	.long	0
	.long	.LObjectStublessClient8_prolog
	.text
	.globl	ObjectStublessClient9
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient9:
	.long	..ObjectStublessClient9
	.long	.toc
	.text
	.globl	..ObjectStublessClient9
	.def	..ObjectStublessClient9;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient9:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient9_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 9
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient9_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient9
	.long	.LObjectStublessClient9_end
	.long	0
	.long	0
	.long	.LObjectStublessClient9_prolog
	.text
	.globl	ObjectStublessClient10
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient10:
	.long	..ObjectStublessClient10
	.long	.toc
	.text
	.globl	..ObjectStublessClient10
	.def	..ObjectStublessClient10;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient10:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient10_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 10
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient10_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient10
	.long	.LObjectStublessClient10_end
	.long	0
	.long	0
	.long	.LObjectStublessClient10_prolog
	.text
	.globl	ObjectStublessClient11
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient11:
	.long	..ObjectStublessClient11
	.long	.toc
	.text
	.globl	..ObjectStublessClient11
	.def	..ObjectStublessClient11;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient11:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient11_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 11
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient11_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient11
	.long	.LObjectStublessClient11_end
	.long	0
	.long	0
	.long	.LObjectStublessClient11_prolog
	.text
	.globl	ObjectStublessClient12
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient12:
	.long	..ObjectStublessClient12
	.long	.toc
	.text
	.globl	..ObjectStublessClient12
	.def	..ObjectStublessClient12;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient12:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient12_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 12
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient12_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient12
	.long	.LObjectStublessClient12_end
	.long	0
	.long	0
	.long	.LObjectStublessClient12_prolog
	.text
	.globl	ObjectStublessClient13
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient13:
	.long	..ObjectStublessClient13
	.long	.toc
	.text
	.globl	..ObjectStublessClient13
	.def	..ObjectStublessClient13;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient13:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient13_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 13
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient13_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient13
	.long	.LObjectStublessClient13_end
	.long	0
	.long	0
	.long	.LObjectStublessClient13_prolog
	.text
	.globl	ObjectStublessClient14
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient14:
	.long	..ObjectStublessClient14
	.long	.toc
	.text
	.globl	..ObjectStublessClient14
	.def	..ObjectStublessClient14;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient14:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient14_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 14
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient14_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient14
	.long	.LObjectStublessClient14_end
	.long	0
	.long	0
	.long	.LObjectStublessClient14_prolog
	.text
	.globl	ObjectStublessClient15
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient15:
	.long	..ObjectStublessClient15
	.long	.toc
	.text
	.globl	..ObjectStublessClient15
	.def	..ObjectStublessClient15;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient15:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient15_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 15
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient15_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient15
	.long	.LObjectStublessClient15_end
	.long	0
	.long	0
	.long	.LObjectStublessClient15_prolog
	.text
	.globl	ObjectStublessClient16
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient16:
	.long	..ObjectStublessClient16
	.long	.toc
	.text
	.globl	..ObjectStublessClient16
	.def	..ObjectStublessClient16;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient16:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient16_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 16
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient16_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient16
	.long	.LObjectStublessClient16_end
	.long	0
	.long	0
	.long	.LObjectStublessClient16_prolog
	.text
	.globl	ObjectStublessClient17
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient17:
	.long	..ObjectStublessClient17
	.long	.toc
	.text
	.globl	..ObjectStublessClient17
	.def	..ObjectStublessClient17;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient17:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient17_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 17
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient17_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient17
	.long	.LObjectStublessClient17_end
	.long	0
	.long	0
	.long	.LObjectStublessClient17_prolog
	.text
	.globl	ObjectStublessClient18
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient18:
	.long	..ObjectStublessClient18
	.long	.toc
	.text
	.globl	..ObjectStublessClient18
	.def	..ObjectStublessClient18;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient18:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient18_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 18
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient18_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient18
	.long	.LObjectStublessClient18_end
	.long	0
	.long	0
	.long	.LObjectStublessClient18_prolog
	.text
	.globl	ObjectStublessClient19
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient19:
	.long	..ObjectStublessClient19
	.long	.toc
	.text
	.globl	..ObjectStublessClient19
	.def	..ObjectStublessClient19;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient19:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient19_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 19
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient19_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient19
	.long	.LObjectStublessClient19_end
	.long	0
	.long	0
	.long	.LObjectStublessClient19_prolog
	.text
	.globl	ObjectStublessClient20
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient20:
	.long	..ObjectStublessClient20
	.long	.toc
	.text
	.globl	..ObjectStublessClient20
	.def	..ObjectStublessClient20;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient20:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient20_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 20
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient20_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient20
	.long	.LObjectStublessClient20_end
	.long	0
	.long	0
	.long	.LObjectStublessClient20_prolog
	.text
	.globl	ObjectStublessClient21
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient21:
	.long	..ObjectStublessClient21
	.long	.toc
	.text
	.globl	..ObjectStublessClient21
	.def	..ObjectStublessClient21;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient21:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient21_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 21
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient21_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient21
	.long	.LObjectStublessClient21_end
	.long	0
	.long	0
	.long	.LObjectStublessClient21_prolog
	.text
	.globl	ObjectStublessClient22
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient22:
	.long	..ObjectStublessClient22
	.long	.toc
	.text
	.globl	..ObjectStublessClient22
	.def	..ObjectStublessClient22;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient22:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient22_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 22
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient22_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient22
	.long	.LObjectStublessClient22_end
	.long	0
	.long	0
	.long	.LObjectStublessClient22_prolog
	.text
	.globl	ObjectStublessClient23
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient23:
	.long	..ObjectStublessClient23
	.long	.toc
	.text
	.globl	..ObjectStublessClient23
	.def	..ObjectStublessClient23;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient23:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient23_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 23
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient23_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient23
	.long	.LObjectStublessClient23_end
	.long	0
	.long	0
	.long	.LObjectStublessClient23_prolog
	.text
	.globl	ObjectStublessClient24
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient24:
	.long	..ObjectStublessClient24
	.long	.toc
	.text
	.globl	..ObjectStublessClient24
	.def	..ObjectStublessClient24;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient24:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient24_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 24
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient24_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient24
	.long	.LObjectStublessClient24_end
	.long	0
	.long	0
	.long	.LObjectStublessClient24_prolog
	.text
	.globl	ObjectStublessClient25
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient25:
	.long	..ObjectStublessClient25
	.long	.toc
	.text
	.globl	..ObjectStublessClient25
	.def	..ObjectStublessClient25;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient25:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient25_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 25
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient25_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient25
	.long	.LObjectStublessClient25_end
	.long	0
	.long	0
	.long	.LObjectStublessClient25_prolog
	.text
	.globl	ObjectStublessClient26
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient26:
	.long	..ObjectStublessClient26
	.long	.toc
	.text
	.globl	..ObjectStublessClient26
	.def	..ObjectStublessClient26;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient26:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient26_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 26
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient26_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient26
	.long	.LObjectStublessClient26_end
	.long	0
	.long	0
	.long	.LObjectStublessClient26_prolog
	.text
	.globl	ObjectStublessClient27
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient27:
	.long	..ObjectStublessClient27
	.long	.toc
	.text
	.globl	..ObjectStublessClient27
	.def	..ObjectStublessClient27;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient27:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient27_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 27
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient27_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient27
	.long	.LObjectStublessClient27_end
	.long	0
	.long	0
	.long	.LObjectStublessClient27_prolog
	.text
	.globl	ObjectStublessClient28
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient28:
	.long	..ObjectStublessClient28
	.long	.toc
	.text
	.globl	..ObjectStublessClient28
	.def	..ObjectStublessClient28;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient28:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient28_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 28
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient28_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient28
	.long	.LObjectStublessClient28_end
	.long	0
	.long	0
	.long	.LObjectStublessClient28_prolog
	.text
	.globl	ObjectStublessClient29
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient29:
	.long	..ObjectStublessClient29
	.long	.toc
	.text
	.globl	..ObjectStublessClient29
	.def	..ObjectStublessClient29;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient29:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient29_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 29
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient29_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient29
	.long	.LObjectStublessClient29_end
	.long	0
	.long	0
	.long	.LObjectStublessClient29_prolog
	.text
	.globl	ObjectStublessClient30
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient30:
	.long	..ObjectStublessClient30
	.long	.toc
	.text
	.globl	..ObjectStublessClient30
	.def	..ObjectStublessClient30;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient30:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient30_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 30
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient30_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient30
	.long	.LObjectStublessClient30_end
	.long	0
	.long	0
	.long	.LObjectStublessClient30_prolog
	.text
	.globl	ObjectStublessClient31
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient31:
	.long	..ObjectStublessClient31
	.long	.toc
	.text
	.globl	..ObjectStublessClient31
	.def	..ObjectStublessClient31;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient31:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient31_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 31
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient31_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient31
	.long	.LObjectStublessClient31_end
	.long	0
	.long	0
	.long	.LObjectStublessClient31_prolog
	.text
	.globl	ObjectStublessClient32
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient32:
	.long	..ObjectStublessClient32
	.long	.toc
	.text
	.globl	..ObjectStublessClient32
	.def	..ObjectStublessClient32;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient32:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient32_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 32
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient32_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient32
	.long	.LObjectStublessClient32_end
	.long	0
	.long	0
	.long	.LObjectStublessClient32_prolog
	.text
	.globl	ObjectStublessClient33
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient33:
	.long	..ObjectStublessClient33
	.long	.toc
	.text
	.globl	..ObjectStublessClient33
	.def	..ObjectStublessClient33;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient33:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient33_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 33
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient33_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient33
	.long	.LObjectStublessClient33_end
	.long	0
	.long	0
	.long	.LObjectStublessClient33_prolog
	.text
	.globl	ObjectStublessClient34
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient34:
	.long	..ObjectStublessClient34
	.long	.toc
	.text
	.globl	..ObjectStublessClient34
	.def	..ObjectStublessClient34;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient34:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient34_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 34
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient34_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient34
	.long	.LObjectStublessClient34_end
	.long	0
	.long	0
	.long	.LObjectStublessClient34_prolog
	.text
	.globl	ObjectStublessClient35
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient35:
	.long	..ObjectStublessClient35
	.long	.toc
	.text
	.globl	..ObjectStublessClient35
	.def	..ObjectStublessClient35;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient35:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient35_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 35
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient35_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient35
	.long	.LObjectStublessClient35_end
	.long	0
	.long	0
	.long	.LObjectStublessClient35_prolog
	.text
	.globl	ObjectStublessClient36
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient36:
	.long	..ObjectStublessClient36
	.long	.toc
	.text
	.globl	..ObjectStublessClient36
	.def	..ObjectStublessClient36;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient36:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient36_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 36
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient36_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient36
	.long	.LObjectStublessClient36_end
	.long	0
	.long	0
	.long	.LObjectStublessClient36_prolog
	.text
	.globl	ObjectStublessClient37
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient37:
	.long	..ObjectStublessClient37
	.long	.toc
	.text
	.globl	..ObjectStublessClient37
	.def	..ObjectStublessClient37;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient37:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient37_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 37
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient37_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient37
	.long	.LObjectStublessClient37_end
	.long	0
	.long	0
	.long	.LObjectStublessClient37_prolog
	.text
	.globl	ObjectStublessClient38
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient38:
	.long	..ObjectStublessClient38
	.long	.toc
	.text
	.globl	..ObjectStublessClient38
	.def	..ObjectStublessClient38;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient38:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient38_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 38
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient38_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient38
	.long	.LObjectStublessClient38_end
	.long	0
	.long	0
	.long	.LObjectStublessClient38_prolog
	.text
	.globl	ObjectStublessClient39
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient39:
	.long	..ObjectStublessClient39
	.long	.toc
	.text
	.globl	..ObjectStublessClient39
	.def	..ObjectStublessClient39;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient39:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient39_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 39
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient39_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient39
	.long	.LObjectStublessClient39_end
	.long	0
	.long	0
	.long	.LObjectStublessClient39_prolog
	.text
	.globl	ObjectStublessClient40
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient40:
	.long	..ObjectStublessClient40
	.long	.toc
	.text
	.globl	..ObjectStublessClient40
	.def	..ObjectStublessClient40;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient40:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient40_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 40
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient40_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient40
	.long	.LObjectStublessClient40_end
	.long	0
	.long	0
	.long	.LObjectStublessClient40_prolog
	.text
	.globl	ObjectStublessClient41
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient41:
	.long	..ObjectStublessClient41
	.long	.toc
	.text
	.globl	..ObjectStublessClient41
	.def	..ObjectStublessClient41;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient41:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient41_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 41
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient41_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient41
	.long	.LObjectStublessClient41_end
	.long	0
	.long	0
	.long	.LObjectStublessClient41_prolog
	.text
	.globl	ObjectStublessClient42
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient42:
	.long	..ObjectStublessClient42
	.long	.toc
	.text
	.globl	..ObjectStublessClient42
	.def	..ObjectStublessClient42;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient42:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient42_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 42
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient42_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient42
	.long	.LObjectStublessClient42_end
	.long	0
	.long	0
	.long	.LObjectStublessClient42_prolog
	.text
	.globl	ObjectStublessClient43
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient43:
	.long	..ObjectStublessClient43
	.long	.toc
	.text
	.globl	..ObjectStublessClient43
	.def	..ObjectStublessClient43;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient43:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient43_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 43
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient43_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient43
	.long	.LObjectStublessClient43_end
	.long	0
	.long	0
	.long	.LObjectStublessClient43_prolog
	.text
	.globl	ObjectStublessClient44
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient44:
	.long	..ObjectStublessClient44
	.long	.toc
	.text
	.globl	..ObjectStublessClient44
	.def	..ObjectStublessClient44;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient44:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient44_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 44
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient44_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient44
	.long	.LObjectStublessClient44_end
	.long	0
	.long	0
	.long	.LObjectStublessClient44_prolog
	.text
	.globl	ObjectStublessClient45
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient45:
	.long	..ObjectStublessClient45
	.long	.toc
	.text
	.globl	..ObjectStublessClient45
	.def	..ObjectStublessClient45;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient45:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient45_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 45
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient45_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient45
	.long	.LObjectStublessClient45_end
	.long	0
	.long	0
	.long	.LObjectStublessClient45_prolog
	.text
	.globl	ObjectStublessClient46
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient46:
	.long	..ObjectStublessClient46
	.long	.toc
	.text
	.globl	..ObjectStublessClient46
	.def	..ObjectStublessClient46;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient46:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient46_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 46
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient46_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient46
	.long	.LObjectStublessClient46_end
	.long	0
	.long	0
	.long	.LObjectStublessClient46_prolog
	.text
	.globl	ObjectStublessClient47
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient47:
	.long	..ObjectStublessClient47
	.long	.toc
	.text
	.globl	..ObjectStublessClient47
	.def	..ObjectStublessClient47;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient47:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient47_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 47
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient47_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient47
	.long	.LObjectStublessClient47_end
	.long	0
	.long	0
	.long	.LObjectStublessClient47_prolog
	.text
	.globl	ObjectStublessClient48
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient48:
	.long	..ObjectStublessClient48
	.long	.toc
	.text
	.globl	..ObjectStublessClient48
	.def	..ObjectStublessClient48;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient48:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient48_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 48
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient48_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient48
	.long	.LObjectStublessClient48_end
	.long	0
	.long	0
	.long	.LObjectStublessClient48_prolog
	.text
	.globl	ObjectStublessClient49
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient49:
	.long	..ObjectStublessClient49
	.long	.toc
	.text
	.globl	..ObjectStublessClient49
	.def	..ObjectStublessClient49;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient49:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient49_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 49
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient49_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient49
	.long	.LObjectStublessClient49_end
	.long	0
	.long	0
	.long	.LObjectStublessClient49_prolog
	.text
	.globl	ObjectStublessClient50
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient50:
	.long	..ObjectStublessClient50
	.long	.toc
	.text
	.globl	..ObjectStublessClient50
	.def	..ObjectStublessClient50;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient50:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient50_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 50
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient50_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient50
	.long	.LObjectStublessClient50_end
	.long	0
	.long	0
	.long	.LObjectStublessClient50_prolog
	.text
	.globl	ObjectStublessClient51
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient51:
	.long	..ObjectStublessClient51
	.long	.toc
	.text
	.globl	..ObjectStublessClient51
	.def	..ObjectStublessClient51;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient51:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient51_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 51
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient51_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient51
	.long	.LObjectStublessClient51_end
	.long	0
	.long	0
	.long	.LObjectStublessClient51_prolog
	.text
	.globl	ObjectStublessClient52
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient52:
	.long	..ObjectStublessClient52
	.long	.toc
	.text
	.globl	..ObjectStublessClient52
	.def	..ObjectStublessClient52;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient52:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient52_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 52
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient52_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient52
	.long	.LObjectStublessClient52_end
	.long	0
	.long	0
	.long	.LObjectStublessClient52_prolog
	.text
	.globl	ObjectStublessClient53
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient53:
	.long	..ObjectStublessClient53
	.long	.toc
	.text
	.globl	..ObjectStublessClient53
	.def	..ObjectStublessClient53;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient53:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient53_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 53
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient53_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient53
	.long	.LObjectStublessClient53_end
	.long	0
	.long	0
	.long	.LObjectStublessClient53_prolog
	.text
	.globl	ObjectStublessClient54
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient54:
	.long	..ObjectStublessClient54
	.long	.toc
	.text
	.globl	..ObjectStublessClient54
	.def	..ObjectStublessClient54;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient54:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient54_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 54
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient54_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient54
	.long	.LObjectStublessClient54_end
	.long	0
	.long	0
	.long	.LObjectStublessClient54_prolog
	.text
	.globl	ObjectStublessClient55
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient55:
	.long	..ObjectStublessClient55
	.long	.toc
	.text
	.globl	..ObjectStublessClient55
	.def	..ObjectStublessClient55;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient55:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient55_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 55
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient55_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient55
	.long	.LObjectStublessClient55_end
	.long	0
	.long	0
	.long	.LObjectStublessClient55_prolog
	.text
	.globl	ObjectStublessClient56
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient56:
	.long	..ObjectStublessClient56
	.long	.toc
	.text
	.globl	..ObjectStublessClient56
	.def	..ObjectStublessClient56;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient56:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient56_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 56
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient56_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient56
	.long	.LObjectStublessClient56_end
	.long	0
	.long	0
	.long	.LObjectStublessClient56_prolog
	.text
	.globl	ObjectStublessClient57
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient57:
	.long	..ObjectStublessClient57
	.long	.toc
	.text
	.globl	..ObjectStublessClient57
	.def	..ObjectStublessClient57;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient57:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient57_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 57
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient57_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient57
	.long	.LObjectStublessClient57_end
	.long	0
	.long	0
	.long	.LObjectStublessClient57_prolog
	.text
	.globl	ObjectStublessClient58
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient58:
	.long	..ObjectStublessClient58
	.long	.toc
	.text
	.globl	..ObjectStublessClient58
	.def	..ObjectStublessClient58;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient58:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient58_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 58
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient58_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient58
	.long	.LObjectStublessClient58_end
	.long	0
	.long	0
	.long	.LObjectStublessClient58_prolog
	.text
	.globl	ObjectStublessClient59
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient59:
	.long	..ObjectStublessClient59
	.long	.toc
	.text
	.globl	..ObjectStublessClient59
	.def	..ObjectStublessClient59;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient59:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient59_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 59
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient59_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient59
	.long	.LObjectStublessClient59_end
	.long	0
	.long	0
	.long	.LObjectStublessClient59_prolog
	.text
	.globl	ObjectStublessClient60
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient60:
	.long	..ObjectStublessClient60
	.long	.toc
	.text
	.globl	..ObjectStublessClient60
	.def	..ObjectStublessClient60;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient60:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient60_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 60
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient60_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient60
	.long	.LObjectStublessClient60_end
	.long	0
	.long	0
	.long	.LObjectStublessClient60_prolog
	.text
	.globl	ObjectStublessClient61
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient61:
	.long	..ObjectStublessClient61
	.long	.toc
	.text
	.globl	..ObjectStublessClient61
	.def	..ObjectStublessClient61;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient61:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient61_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 61
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient61_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient61
	.long	.LObjectStublessClient61_end
	.long	0
	.long	0
	.long	.LObjectStublessClient61_prolog
	.text
	.globl	ObjectStublessClient62
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient62:
	.long	..ObjectStublessClient62
	.long	.toc
	.text
	.globl	..ObjectStublessClient62
	.def	..ObjectStublessClient62;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient62:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient62_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 62
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient62_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient62
	.long	.LObjectStublessClient62_end
	.long	0
	.long	0
	.long	.LObjectStublessClient62_prolog
	.text
	.globl	ObjectStublessClient63
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient63:
	.long	..ObjectStublessClient63
	.long	.toc
	.text
	.globl	..ObjectStublessClient63
	.def	..ObjectStublessClient63;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient63:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient63_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 63
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient63_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient63
	.long	.LObjectStublessClient63_end
	.long	0
	.long	0
	.long	.LObjectStublessClient63_prolog
	.text
	.globl	ObjectStublessClient64
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient64:
	.long	..ObjectStublessClient64
	.long	.toc
	.text
	.globl	..ObjectStublessClient64
	.def	..ObjectStublessClient64;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient64:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient64_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 64
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient64_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient64
	.long	.LObjectStublessClient64_end
	.long	0
	.long	0
	.long	.LObjectStublessClient64_prolog
	.text
	.globl	ObjectStublessClient65
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient65:
	.long	..ObjectStublessClient65
	.long	.toc
	.text
	.globl	..ObjectStublessClient65
	.def	..ObjectStublessClient65;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient65:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient65_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 65
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient65_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient65
	.long	.LObjectStublessClient65_end
	.long	0
	.long	0
	.long	.LObjectStublessClient65_prolog
	.text
	.globl	ObjectStublessClient66
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient66:
	.long	..ObjectStublessClient66
	.long	.toc
	.text
	.globl	..ObjectStublessClient66
	.def	..ObjectStublessClient66;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient66:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient66_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 66
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient66_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient66
	.long	.LObjectStublessClient66_end
	.long	0
	.long	0
	.long	.LObjectStublessClient66_prolog
	.text
	.globl	ObjectStublessClient67
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient67:
	.long	..ObjectStublessClient67
	.long	.toc
	.text
	.globl	..ObjectStublessClient67
	.def	..ObjectStublessClient67;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient67:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient67_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 67
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient67_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient67
	.long	.LObjectStublessClient67_end
	.long	0
	.long	0
	.long	.LObjectStublessClient67_prolog
	.text
	.globl	ObjectStublessClient68
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient68:
	.long	..ObjectStublessClient68
	.long	.toc
	.text
	.globl	..ObjectStublessClient68
	.def	..ObjectStublessClient68;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient68:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient68_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 68
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient68_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient68
	.long	.LObjectStublessClient68_end
	.long	0
	.long	0
	.long	.LObjectStublessClient68_prolog
	.text
	.globl	ObjectStublessClient69
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient69:
	.long	..ObjectStublessClient69
	.long	.toc
	.text
	.globl	..ObjectStublessClient69
	.def	..ObjectStublessClient69;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient69:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient69_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 69
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient69_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient69
	.long	.LObjectStublessClient69_end
	.long	0
	.long	0
	.long	.LObjectStublessClient69_prolog
	.text
	.globl	ObjectStublessClient70
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient70:
	.long	..ObjectStublessClient70
	.long	.toc
	.text
	.globl	..ObjectStublessClient70
	.def	..ObjectStublessClient70;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient70:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient70_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 70
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient70_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient70
	.long	.LObjectStublessClient70_end
	.long	0
	.long	0
	.long	.LObjectStublessClient70_prolog
	.text
	.globl	ObjectStublessClient71
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient71:
	.long	..ObjectStublessClient71
	.long	.toc
	.text
	.globl	..ObjectStublessClient71
	.def	..ObjectStublessClient71;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient71:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient71_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 71
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient71_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient71
	.long	.LObjectStublessClient71_end
	.long	0
	.long	0
	.long	.LObjectStublessClient71_prolog
	.text
	.globl	ObjectStublessClient72
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient72:
	.long	..ObjectStublessClient72
	.long	.toc
	.text
	.globl	..ObjectStublessClient72
	.def	..ObjectStublessClient72;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient72:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient72_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 72
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient72_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient72
	.long	.LObjectStublessClient72_end
	.long	0
	.long	0
	.long	.LObjectStublessClient72_prolog
	.text
	.globl	ObjectStublessClient73
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient73:
	.long	..ObjectStublessClient73
	.long	.toc
	.text
	.globl	..ObjectStublessClient73
	.def	..ObjectStublessClient73;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient73:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient73_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 73
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient73_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient73
	.long	.LObjectStublessClient73_end
	.long	0
	.long	0
	.long	.LObjectStublessClient73_prolog
	.text
	.globl	ObjectStublessClient74
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient74:
	.long	..ObjectStublessClient74
	.long	.toc
	.text
	.globl	..ObjectStublessClient74
	.def	..ObjectStublessClient74;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient74:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient74_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 74
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient74_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient74
	.long	.LObjectStublessClient74_end
	.long	0
	.long	0
	.long	.LObjectStublessClient74_prolog
	.text
	.globl	ObjectStublessClient75
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient75:
	.long	..ObjectStublessClient75
	.long	.toc
	.text
	.globl	..ObjectStublessClient75
	.def	..ObjectStublessClient75;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient75:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient75_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 75
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient75_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient75
	.long	.LObjectStublessClient75_end
	.long	0
	.long	0
	.long	.LObjectStublessClient75_prolog
	.text
	.globl	ObjectStublessClient76
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient76:
	.long	..ObjectStublessClient76
	.long	.toc
	.text
	.globl	..ObjectStublessClient76
	.def	..ObjectStublessClient76;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient76:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient76_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 76
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient76_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient76
	.long	.LObjectStublessClient76_end
	.long	0
	.long	0
	.long	.LObjectStublessClient76_prolog
	.text
	.globl	ObjectStublessClient77
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient77:
	.long	..ObjectStublessClient77
	.long	.toc
	.text
	.globl	..ObjectStublessClient77
	.def	..ObjectStublessClient77;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient77:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient77_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 77
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient77_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient77
	.long	.LObjectStublessClient77_end
	.long	0
	.long	0
	.long	.LObjectStublessClient77_prolog
	.text
	.globl	ObjectStublessClient78
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient78:
	.long	..ObjectStublessClient78
	.long	.toc
	.text
	.globl	..ObjectStublessClient78
	.def	..ObjectStublessClient78;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient78:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient78_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 78
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient78_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient78
	.long	.LObjectStublessClient78_end
	.long	0
	.long	0
	.long	.LObjectStublessClient78_prolog
	.text
	.globl	ObjectStublessClient79
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient79:
	.long	..ObjectStublessClient79
	.long	.toc
	.text
	.globl	..ObjectStublessClient79
	.def	..ObjectStublessClient79;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient79:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient79_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 79
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient79_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient79
	.long	.LObjectStublessClient79_end
	.long	0
	.long	0
	.long	.LObjectStublessClient79_prolog
	.text
	.globl	ObjectStublessClient80
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient80:
	.long	..ObjectStublessClient80
	.long	.toc
	.text
	.globl	..ObjectStublessClient80
	.def	..ObjectStublessClient80;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient80:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient80_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 80
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient80_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient80
	.long	.LObjectStublessClient80_end
	.long	0
	.long	0
	.long	.LObjectStublessClient80_prolog
	.text
	.globl	ObjectStublessClient81
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient81:
	.long	..ObjectStublessClient81
	.long	.toc
	.text
	.globl	..ObjectStublessClient81
	.def	..ObjectStublessClient81;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient81:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient81_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 81
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient81_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient81
	.long	.LObjectStublessClient81_end
	.long	0
	.long	0
	.long	.LObjectStublessClient81_prolog
	.text
	.globl	ObjectStublessClient82
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient82:
	.long	..ObjectStublessClient82
	.long	.toc
	.text
	.globl	..ObjectStublessClient82
	.def	..ObjectStublessClient82;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient82:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient82_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 82
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient82_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient82
	.long	.LObjectStublessClient82_end
	.long	0
	.long	0
	.long	.LObjectStublessClient82_prolog
	.text
	.globl	ObjectStublessClient83
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient83:
	.long	..ObjectStublessClient83
	.long	.toc
	.text
	.globl	..ObjectStublessClient83
	.def	..ObjectStublessClient83;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient83:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient83_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 83
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient83_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient83
	.long	.LObjectStublessClient83_end
	.long	0
	.long	0
	.long	.LObjectStublessClient83_prolog
	.text
	.globl	ObjectStublessClient84
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient84:
	.long	..ObjectStublessClient84
	.long	.toc
	.text
	.globl	..ObjectStublessClient84
	.def	..ObjectStublessClient84;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient84:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient84_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 84
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient84_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient84
	.long	.LObjectStublessClient84_end
	.long	0
	.long	0
	.long	.LObjectStublessClient84_prolog
	.text
	.globl	ObjectStublessClient85
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient85:
	.long	..ObjectStublessClient85
	.long	.toc
	.text
	.globl	..ObjectStublessClient85
	.def	..ObjectStublessClient85;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient85:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient85_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 85
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient85_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient85
	.long	.LObjectStublessClient85_end
	.long	0
	.long	0
	.long	.LObjectStublessClient85_prolog
	.text
	.globl	ObjectStublessClient86
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient86:
	.long	..ObjectStublessClient86
	.long	.toc
	.text
	.globl	..ObjectStublessClient86
	.def	..ObjectStublessClient86;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient86:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient86_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 86
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient86_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient86
	.long	.LObjectStublessClient86_end
	.long	0
	.long	0
	.long	.LObjectStublessClient86_prolog
	.text
	.globl	ObjectStublessClient87
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient87:
	.long	..ObjectStublessClient87
	.long	.toc
	.text
	.globl	..ObjectStublessClient87
	.def	..ObjectStublessClient87;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient87:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient87_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 87
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient87_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient87
	.long	.LObjectStublessClient87_end
	.long	0
	.long	0
	.long	.LObjectStublessClient87_prolog
	.text
	.globl	ObjectStublessClient88
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient88:
	.long	..ObjectStublessClient88
	.long	.toc
	.text
	.globl	..ObjectStublessClient88
	.def	..ObjectStublessClient88;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient88:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient88_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 88
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient88_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient88
	.long	.LObjectStublessClient88_end
	.long	0
	.long	0
	.long	.LObjectStublessClient88_prolog
	.text
	.globl	ObjectStublessClient89
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient89:
	.long	..ObjectStublessClient89
	.long	.toc
	.text
	.globl	..ObjectStublessClient89
	.def	..ObjectStublessClient89;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient89:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient89_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 89
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient89_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient89
	.long	.LObjectStublessClient89_end
	.long	0
	.long	0
	.long	.LObjectStublessClient89_prolog
	.text
	.globl	ObjectStublessClient90
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient90:
	.long	..ObjectStublessClient90
	.long	.toc
	.text
	.globl	..ObjectStublessClient90
	.def	..ObjectStublessClient90;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient90:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient90_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 90
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient90_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient90
	.long	.LObjectStublessClient90_end
	.long	0
	.long	0
	.long	.LObjectStublessClient90_prolog
	.text
	.globl	ObjectStublessClient91
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient91:
	.long	..ObjectStublessClient91
	.long	.toc
	.text
	.globl	..ObjectStublessClient91
	.def	..ObjectStublessClient91;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient91:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient91_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 91
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient91_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient91
	.long	.LObjectStublessClient91_end
	.long	0
	.long	0
	.long	.LObjectStublessClient91_prolog
	.text
	.globl	ObjectStublessClient92
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient92:
	.long	..ObjectStublessClient92
	.long	.toc
	.text
	.globl	..ObjectStublessClient92
	.def	..ObjectStublessClient92;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient92:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient92_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 92
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient92_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient92
	.long	.LObjectStublessClient92_end
	.long	0
	.long	0
	.long	.LObjectStublessClient92_prolog
	.text
	.globl	ObjectStublessClient93
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient93:
	.long	..ObjectStublessClient93
	.long	.toc
	.text
	.globl	..ObjectStublessClient93
	.def	..ObjectStublessClient93;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient93:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient93_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 93
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient93_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient93
	.long	.LObjectStublessClient93_end
	.long	0
	.long	0
	.long	.LObjectStublessClient93_prolog
	.text
	.globl	ObjectStublessClient94
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient94:
	.long	..ObjectStublessClient94
	.long	.toc
	.text
	.globl	..ObjectStublessClient94
	.def	..ObjectStublessClient94;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient94:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient94_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 94
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient94_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient94
	.long	.LObjectStublessClient94_end
	.long	0
	.long	0
	.long	.LObjectStublessClient94_prolog
	.text
	.globl	ObjectStublessClient95
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient95:
	.long	..ObjectStublessClient95
	.long	.toc
	.text
	.globl	..ObjectStublessClient95
	.def	..ObjectStublessClient95;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient95:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient95_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 95
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient95_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient95
	.long	.LObjectStublessClient95_end
	.long	0
	.long	0
	.long	.LObjectStublessClient95_prolog
	.text
	.globl	ObjectStublessClient96
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient96:
	.long	..ObjectStublessClient96
	.long	.toc
	.text
	.globl	..ObjectStublessClient96
	.def	..ObjectStublessClient96;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient96:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient96_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 96
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient96_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient96
	.long	.LObjectStublessClient96_end
	.long	0
	.long	0
	.long	.LObjectStublessClient96_prolog
	.text
	.globl	ObjectStublessClient97
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient97:
	.long	..ObjectStublessClient97
	.long	.toc
	.text
	.globl	..ObjectStublessClient97
	.def	..ObjectStublessClient97;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient97:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient97_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 97
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient97_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient97
	.long	.LObjectStublessClient97_end
	.long	0
	.long	0
	.long	.LObjectStublessClient97_prolog
	.text
	.globl	ObjectStublessClient98
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient98:
	.long	..ObjectStublessClient98
	.long	.toc
	.text
	.globl	..ObjectStublessClient98
	.def	..ObjectStublessClient98;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient98:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient98_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 98
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient98_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient98
	.long	.LObjectStublessClient98_end
	.long	0
	.long	0
	.long	.LObjectStublessClient98_prolog
	.text
	.globl	ObjectStublessClient99
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient99:
	.long	..ObjectStublessClient99
	.long	.toc
	.text
	.globl	..ObjectStublessClient99
	.def	..ObjectStublessClient99;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient99:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient99_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 99
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient99_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient99
	.long	.LObjectStublessClient99_end
	.long	0
	.long	0
	.long	.LObjectStublessClient99_prolog
	.text
	.globl	ObjectStublessClient100
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient100:
	.long	..ObjectStublessClient100
	.long	.toc
	.text
	.globl	..ObjectStublessClient100
	.def	..ObjectStublessClient100;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient100:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient100_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 100
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient100_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient100
	.long	.LObjectStublessClient100_end
	.long	0
	.long	0
	.long	.LObjectStublessClient100_prolog
	.text
	.globl	ObjectStublessClient101
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient101:
	.long	..ObjectStublessClient101
	.long	.toc
	.text
	.globl	..ObjectStublessClient101
	.def	..ObjectStublessClient101;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient101:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient101_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 101
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient101_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient101
	.long	.LObjectStublessClient101_end
	.long	0
	.long	0
	.long	.LObjectStublessClient101_prolog
	.text
	.globl	ObjectStublessClient102
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient102:
	.long	..ObjectStublessClient102
	.long	.toc
	.text
	.globl	..ObjectStublessClient102
	.def	..ObjectStublessClient102;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient102:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient102_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 102
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient102_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient102
	.long	.LObjectStublessClient102_end
	.long	0
	.long	0
	.long	.LObjectStublessClient102_prolog
	.text
	.globl	ObjectStublessClient103
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient103:
	.long	..ObjectStublessClient103
	.long	.toc
	.text
	.globl	..ObjectStublessClient103
	.def	..ObjectStublessClient103;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient103:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient103_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 103
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient103_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient103
	.long	.LObjectStublessClient103_end
	.long	0
	.long	0
	.long	.LObjectStublessClient103_prolog
	.text
	.globl	ObjectStublessClient104
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient104:
	.long	..ObjectStublessClient104
	.long	.toc
	.text
	.globl	..ObjectStublessClient104
	.def	..ObjectStublessClient104;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient104:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient104_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 104
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient104_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient104
	.long	.LObjectStublessClient104_end
	.long	0
	.long	0
	.long	.LObjectStublessClient104_prolog
	.text
	.globl	ObjectStublessClient105
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient105:
	.long	..ObjectStublessClient105
	.long	.toc
	.text
	.globl	..ObjectStublessClient105
	.def	..ObjectStublessClient105;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient105:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient105_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 105
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient105_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient105
	.long	.LObjectStublessClient105_end
	.long	0
	.long	0
	.long	.LObjectStublessClient105_prolog
	.text
	.globl	ObjectStublessClient106
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient106:
	.long	..ObjectStublessClient106
	.long	.toc
	.text
	.globl	..ObjectStublessClient106
	.def	..ObjectStublessClient106;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient106:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient106_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 106
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient106_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient106
	.long	.LObjectStublessClient106_end
	.long	0
	.long	0
	.long	.LObjectStublessClient106_prolog
	.text
	.globl	ObjectStublessClient107
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient107:
	.long	..ObjectStublessClient107
	.long	.toc
	.text
	.globl	..ObjectStublessClient107
	.def	..ObjectStublessClient107;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient107:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient107_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 107
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient107_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient107
	.long	.LObjectStublessClient107_end
	.long	0
	.long	0
	.long	.LObjectStublessClient107_prolog
	.text
	.globl	ObjectStublessClient108
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient108:
	.long	..ObjectStublessClient108
	.long	.toc
	.text
	.globl	..ObjectStublessClient108
	.def	..ObjectStublessClient108;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient108:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient108_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 108
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient108_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient108
	.long	.LObjectStublessClient108_end
	.long	0
	.long	0
	.long	.LObjectStublessClient108_prolog
	.text
	.globl	ObjectStublessClient109
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient109:
	.long	..ObjectStublessClient109
	.long	.toc
	.text
	.globl	..ObjectStublessClient109
	.def	..ObjectStublessClient109;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient109:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient109_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 109
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient109_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient109
	.long	.LObjectStublessClient109_end
	.long	0
	.long	0
	.long	.LObjectStublessClient109_prolog
	.text
	.globl	ObjectStublessClient110
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient110:
	.long	..ObjectStublessClient110
	.long	.toc
	.text
	.globl	..ObjectStublessClient110
	.def	..ObjectStublessClient110;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient110:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient110_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 110
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient110_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient110
	.long	.LObjectStublessClient110_end
	.long	0
	.long	0
	.long	.LObjectStublessClient110_prolog
	.text
	.globl	ObjectStublessClient111
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient111:
	.long	..ObjectStublessClient111
	.long	.toc
	.text
	.globl	..ObjectStublessClient111
	.def	..ObjectStublessClient111;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient111:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient111_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 111
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient111_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient111
	.long	.LObjectStublessClient111_end
	.long	0
	.long	0
	.long	.LObjectStublessClient111_prolog
	.text
	.globl	ObjectStublessClient112
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient112:
	.long	..ObjectStublessClient112
	.long	.toc
	.text
	.globl	..ObjectStublessClient112
	.def	..ObjectStublessClient112;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient112:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient112_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 112
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient112_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient112
	.long	.LObjectStublessClient112_end
	.long	0
	.long	0
	.long	.LObjectStublessClient112_prolog
	.text
	.globl	ObjectStublessClient113
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient113:
	.long	..ObjectStublessClient113
	.long	.toc
	.text
	.globl	..ObjectStublessClient113
	.def	..ObjectStublessClient113;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient113:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient113_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 113
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient113_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient113
	.long	.LObjectStublessClient113_end
	.long	0
	.long	0
	.long	.LObjectStublessClient113_prolog
	.text
	.globl	ObjectStublessClient114
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient114:
	.long	..ObjectStublessClient114
	.long	.toc
	.text
	.globl	..ObjectStublessClient114
	.def	..ObjectStublessClient114;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient114:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient114_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 114
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient114_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient114
	.long	.LObjectStublessClient114_end
	.long	0
	.long	0
	.long	.LObjectStublessClient114_prolog
	.text
	.globl	ObjectStublessClient115
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient115:
	.long	..ObjectStublessClient115
	.long	.toc
	.text
	.globl	..ObjectStublessClient115
	.def	..ObjectStublessClient115;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient115:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient115_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 115
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient115_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient115
	.long	.LObjectStublessClient115_end
	.long	0
	.long	0
	.long	.LObjectStublessClient115_prolog
	.text
	.globl	ObjectStublessClient116
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient116:
	.long	..ObjectStublessClient116
	.long	.toc
	.text
	.globl	..ObjectStublessClient116
	.def	..ObjectStublessClient116;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient116:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient116_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 116
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient116_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient116
	.long	.LObjectStublessClient116_end
	.long	0
	.long	0
	.long	.LObjectStublessClient116_prolog
	.text
	.globl	ObjectStublessClient117
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient117:
	.long	..ObjectStublessClient117
	.long	.toc
	.text
	.globl	..ObjectStublessClient117
	.def	..ObjectStublessClient117;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient117:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient117_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 117
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient117_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient117
	.long	.LObjectStublessClient117_end
	.long	0
	.long	0
	.long	.LObjectStublessClient117_prolog
	.text
	.globl	ObjectStublessClient118
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient118:
	.long	..ObjectStublessClient118
	.long	.toc
	.text
	.globl	..ObjectStublessClient118
	.def	..ObjectStublessClient118;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient118:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient118_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 118
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient118_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient118
	.long	.LObjectStublessClient118_end
	.long	0
	.long	0
	.long	.LObjectStublessClient118_prolog
	.text
	.globl	ObjectStublessClient119
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient119:
	.long	..ObjectStublessClient119
	.long	.toc
	.text
	.globl	..ObjectStublessClient119
	.def	..ObjectStublessClient119;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient119:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient119_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 119
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient119_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient119
	.long	.LObjectStublessClient119_end
	.long	0
	.long	0
	.long	.LObjectStublessClient119_prolog
	.text
	.globl	ObjectStublessClient120
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient120:
	.long	..ObjectStublessClient120
	.long	.toc
	.text
	.globl	..ObjectStublessClient120
	.def	..ObjectStublessClient120;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient120:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient120_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 120
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient120_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient120
	.long	.LObjectStublessClient120_end
	.long	0
	.long	0
	.long	.LObjectStublessClient120_prolog
	.text
	.globl	ObjectStublessClient121
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient121:
	.long	..ObjectStublessClient121
	.long	.toc
	.text
	.globl	..ObjectStublessClient121
	.def	..ObjectStublessClient121;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient121:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient121_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 121
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient121_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient121
	.long	.LObjectStublessClient121_end
	.long	0
	.long	0
	.long	.LObjectStublessClient121_prolog
	.text
	.globl	ObjectStublessClient122
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient122:
	.long	..ObjectStublessClient122
	.long	.toc
	.text
	.globl	..ObjectStublessClient122
	.def	..ObjectStublessClient122;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient122:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient122_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 122
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient122_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient122
	.long	.LObjectStublessClient122_end
	.long	0
	.long	0
	.long	.LObjectStublessClient122_prolog
	.text
	.globl	ObjectStublessClient123
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient123:
	.long	..ObjectStublessClient123
	.long	.toc
	.text
	.globl	..ObjectStublessClient123
	.def	..ObjectStublessClient123;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient123:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient123_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 123
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient123_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient123
	.long	.LObjectStublessClient123_end
	.long	0
	.long	0
	.long	.LObjectStublessClient123_prolog
	.text
	.globl	ObjectStublessClient124
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient124:
	.long	..ObjectStublessClient124
	.long	.toc
	.text
	.globl	..ObjectStublessClient124
	.def	..ObjectStublessClient124;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient124:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient124_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 124
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient124_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient124
	.long	.LObjectStublessClient124_end
	.long	0
	.long	0
	.long	.LObjectStublessClient124_prolog
	.text
	.globl	ObjectStublessClient125
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient125:
	.long	..ObjectStublessClient125
	.long	.toc
	.text
	.globl	..ObjectStublessClient125
	.def	..ObjectStublessClient125;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient125:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient125_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 125
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient125_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient125
	.long	.LObjectStublessClient125_end
	.long	0
	.long	0
	.long	.LObjectStublessClient125_prolog
	.text
	.globl	ObjectStublessClient126
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient126:
	.long	..ObjectStublessClient126
	.long	.toc
	.text
	.globl	..ObjectStublessClient126
	.def	..ObjectStublessClient126;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient126:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient126_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 126
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient126_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient126
	.long	.LObjectStublessClient126_end
	.long	0
	.long	0
	.long	.LObjectStublessClient126_prolog
	.text
	.globl	ObjectStublessClient127
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient127:
	.long	..ObjectStublessClient127
	.long	.toc
	.text
	.globl	..ObjectStublessClient127
	.def	..ObjectStublessClient127;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient127:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient127_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 127
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient127_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient127
	.long	.LObjectStublessClient127_end
	.long	0
	.long	0
	.long	.LObjectStublessClient127_prolog
	.text
	.globl	ObjectStublessClient128
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient128:
	.long	..ObjectStublessClient128
	.long	.toc
	.text
	.globl	..ObjectStublessClient128
	.def	..ObjectStublessClient128;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient128:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient128_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 128
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient128_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient128
	.long	.LObjectStublessClient128_end
	.long	0
	.long	0
	.long	.LObjectStublessClient128_prolog
	.text
	.globl	ObjectStublessClient129
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient129:
	.long	..ObjectStublessClient129
	.long	.toc
	.text
	.globl	..ObjectStublessClient129
	.def	..ObjectStublessClient129;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient129:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient129_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 129
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient129_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient129
	.long	.LObjectStublessClient129_end
	.long	0
	.long	0
	.long	.LObjectStublessClient129_prolog
	.text
	.globl	ObjectStublessClient130
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient130:
	.long	..ObjectStublessClient130
	.long	.toc
	.text
	.globl	..ObjectStublessClient130
	.def	..ObjectStublessClient130;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient130:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient130_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 130
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient130_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient130
	.long	.LObjectStublessClient130_end
	.long	0
	.long	0
	.long	.LObjectStublessClient130_prolog
	.text
	.globl	ObjectStublessClient131
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient131:
	.long	..ObjectStublessClient131
	.long	.toc
	.text
	.globl	..ObjectStublessClient131
	.def	..ObjectStublessClient131;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient131:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient131_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 131
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient131_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient131
	.long	.LObjectStublessClient131_end
	.long	0
	.long	0
	.long	.LObjectStublessClient131_prolog
	.text
	.globl	ObjectStublessClient132
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient132:
	.long	..ObjectStublessClient132
	.long	.toc
	.text
	.globl	..ObjectStublessClient132
	.def	..ObjectStublessClient132;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient132:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient132_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 132
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient132_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient132
	.long	.LObjectStublessClient132_end
	.long	0
	.long	0
	.long	.LObjectStublessClient132_prolog
	.text
	.globl	ObjectStublessClient133
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient133:
	.long	..ObjectStublessClient133
	.long	.toc
	.text
	.globl	..ObjectStublessClient133
	.def	..ObjectStublessClient133;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient133:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient133_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 133
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient133_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient133
	.long	.LObjectStublessClient133_end
	.long	0
	.long	0
	.long	.LObjectStublessClient133_prolog
	.text
	.globl	ObjectStublessClient134
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient134:
	.long	..ObjectStublessClient134
	.long	.toc
	.text
	.globl	..ObjectStublessClient134
	.def	..ObjectStublessClient134;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient134:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient134_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 134
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient134_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient134
	.long	.LObjectStublessClient134_end
	.long	0
	.long	0
	.long	.LObjectStublessClient134_prolog
	.text
	.globl	ObjectStublessClient135
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient135:
	.long	..ObjectStublessClient135
	.long	.toc
	.text
	.globl	..ObjectStublessClient135
	.def	..ObjectStublessClient135;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient135:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient135_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 135
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient135_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient135
	.long	.LObjectStublessClient135_end
	.long	0
	.long	0
	.long	.LObjectStublessClient135_prolog
	.text
	.globl	ObjectStublessClient136
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient136:
	.long	..ObjectStublessClient136
	.long	.toc
	.text
	.globl	..ObjectStublessClient136
	.def	..ObjectStublessClient136;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient136:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient136_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 136
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient136_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient136
	.long	.LObjectStublessClient136_end
	.long	0
	.long	0
	.long	.LObjectStublessClient136_prolog
	.text
	.globl	ObjectStublessClient137
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient137:
	.long	..ObjectStublessClient137
	.long	.toc
	.text
	.globl	..ObjectStublessClient137
	.def	..ObjectStublessClient137;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient137:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient137_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 137
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient137_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient137
	.long	.LObjectStublessClient137_end
	.long	0
	.long	0
	.long	.LObjectStublessClient137_prolog
	.text
	.globl	ObjectStublessClient138
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient138:
	.long	..ObjectStublessClient138
	.long	.toc
	.text
	.globl	..ObjectStublessClient138
	.def	..ObjectStublessClient138;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient138:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient138_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 138
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient138_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient138
	.long	.LObjectStublessClient138_end
	.long	0
	.long	0
	.long	.LObjectStublessClient138_prolog
	.text
	.globl	ObjectStublessClient139
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient139:
	.long	..ObjectStublessClient139
	.long	.toc
	.text
	.globl	..ObjectStublessClient139
	.def	..ObjectStublessClient139;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient139:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient139_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 139
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient139_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient139
	.long	.LObjectStublessClient139_end
	.long	0
	.long	0
	.long	.LObjectStublessClient139_prolog
	.text
	.globl	ObjectStublessClient140
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient140:
	.long	..ObjectStublessClient140
	.long	.toc
	.text
	.globl	..ObjectStublessClient140
	.def	..ObjectStublessClient140;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient140:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient140_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 140
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient140_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient140
	.long	.LObjectStublessClient140_end
	.long	0
	.long	0
	.long	.LObjectStublessClient140_prolog
	.text
	.globl	ObjectStublessClient141
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient141:
	.long	..ObjectStublessClient141
	.long	.toc
	.text
	.globl	..ObjectStublessClient141
	.def	..ObjectStublessClient141;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient141:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient141_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 141
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient141_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient141
	.long	.LObjectStublessClient141_end
	.long	0
	.long	0
	.long	.LObjectStublessClient141_prolog
	.text
	.globl	ObjectStublessClient142
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient142:
	.long	..ObjectStublessClient142
	.long	.toc
	.text
	.globl	..ObjectStublessClient142
	.def	..ObjectStublessClient142;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient142:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient142_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 142
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient142_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient142
	.long	.LObjectStublessClient142_end
	.long	0
	.long	0
	.long	.LObjectStublessClient142_prolog
	.text
	.globl	ObjectStublessClient143
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient143:
	.long	..ObjectStublessClient143
	.long	.toc
	.text
	.globl	..ObjectStublessClient143
	.def	..ObjectStublessClient143;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient143:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient143_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 143
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient143_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient143
	.long	.LObjectStublessClient143_end
	.long	0
	.long	0
	.long	.LObjectStublessClient143_prolog
	.text
	.globl	ObjectStublessClient144
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient144:
	.long	..ObjectStublessClient144
	.long	.toc
	.text
	.globl	..ObjectStublessClient144
	.def	..ObjectStublessClient144;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient144:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient144_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 144
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient144_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient144
	.long	.LObjectStublessClient144_end
	.long	0
	.long	0
	.long	.LObjectStublessClient144_prolog
	.text
	.globl	ObjectStublessClient145
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient145:
	.long	..ObjectStublessClient145
	.long	.toc
	.text
	.globl	..ObjectStublessClient145
	.def	..ObjectStublessClient145;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient145:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient145_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 145
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient145_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient145
	.long	.LObjectStublessClient145_end
	.long	0
	.long	0
	.long	.LObjectStublessClient145_prolog
	.text
	.globl	ObjectStublessClient146
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient146:
	.long	..ObjectStublessClient146
	.long	.toc
	.text
	.globl	..ObjectStublessClient146
	.def	..ObjectStublessClient146;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient146:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient146_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 146
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient146_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient146
	.long	.LObjectStublessClient146_end
	.long	0
	.long	0
	.long	.LObjectStublessClient146_prolog
	.text
	.globl	ObjectStublessClient147
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient147:
	.long	..ObjectStublessClient147
	.long	.toc
	.text
	.globl	..ObjectStublessClient147
	.def	..ObjectStublessClient147;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient147:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient147_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 147
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient147_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient147
	.long	.LObjectStublessClient147_end
	.long	0
	.long	0
	.long	.LObjectStublessClient147_prolog
	.text
	.globl	ObjectStublessClient148
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient148:
	.long	..ObjectStublessClient148
	.long	.toc
	.text
	.globl	..ObjectStublessClient148
	.def	..ObjectStublessClient148;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient148:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient148_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 148
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient148_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient148
	.long	.LObjectStublessClient148_end
	.long	0
	.long	0
	.long	.LObjectStublessClient148_prolog
	.text
	.globl	ObjectStublessClient149
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient149:
	.long	..ObjectStublessClient149
	.long	.toc
	.text
	.globl	..ObjectStublessClient149
	.def	..ObjectStublessClient149;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient149:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient149_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 149
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient149_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient149
	.long	.LObjectStublessClient149_end
	.long	0
	.long	0
	.long	.LObjectStublessClient149_prolog
	.text
	.globl	ObjectStublessClient150
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient150:
	.long	..ObjectStublessClient150
	.long	.toc
	.text
	.globl	..ObjectStublessClient150
	.def	..ObjectStublessClient150;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient150:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient150_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 150
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient150_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient150
	.long	.LObjectStublessClient150_end
	.long	0
	.long	0
	.long	.LObjectStublessClient150_prolog
	.text
	.globl	ObjectStublessClient151
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient151:
	.long	..ObjectStublessClient151
	.long	.toc
	.text
	.globl	..ObjectStublessClient151
	.def	..ObjectStublessClient151;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient151:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient151_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 151
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient151_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient151
	.long	.LObjectStublessClient151_end
	.long	0
	.long	0
	.long	.LObjectStublessClient151_prolog
	.text
	.globl	ObjectStublessClient152
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient152:
	.long	..ObjectStublessClient152
	.long	.toc
	.text
	.globl	..ObjectStublessClient152
	.def	..ObjectStublessClient152;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient152:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient152_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 152
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient152_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient152
	.long	.LObjectStublessClient152_end
	.long	0
	.long	0
	.long	.LObjectStublessClient152_prolog
	.text
	.globl	ObjectStublessClient153
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient153:
	.long	..ObjectStublessClient153
	.long	.toc
	.text
	.globl	..ObjectStublessClient153
	.def	..ObjectStublessClient153;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient153:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient153_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 153
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient153_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient153
	.long	.LObjectStublessClient153_end
	.long	0
	.long	0
	.long	.LObjectStublessClient153_prolog
	.text
	.globl	ObjectStublessClient154
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient154:
	.long	..ObjectStublessClient154
	.long	.toc
	.text
	.globl	..ObjectStublessClient154
	.def	..ObjectStublessClient154;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient154:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient154_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 154
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient154_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient154
	.long	.LObjectStublessClient154_end
	.long	0
	.long	0
	.long	.LObjectStublessClient154_prolog
	.text
	.globl	ObjectStublessClient155
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient155:
	.long	..ObjectStublessClient155
	.long	.toc
	.text
	.globl	..ObjectStublessClient155
	.def	..ObjectStublessClient155;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient155:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient155_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 155
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient155_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient155
	.long	.LObjectStublessClient155_end
	.long	0
	.long	0
	.long	.LObjectStublessClient155_prolog
	.text
	.globl	ObjectStublessClient156
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient156:
	.long	..ObjectStublessClient156
	.long	.toc
	.text
	.globl	..ObjectStublessClient156
	.def	..ObjectStublessClient156;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient156:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient156_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 156
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient156_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient156
	.long	.LObjectStublessClient156_end
	.long	0
	.long	0
	.long	.LObjectStublessClient156_prolog
	.text
	.globl	ObjectStublessClient157
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient157:
	.long	..ObjectStublessClient157
	.long	.toc
	.text
	.globl	..ObjectStublessClient157
	.def	..ObjectStublessClient157;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient157:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient157_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 157
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient157_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient157
	.long	.LObjectStublessClient157_end
	.long	0
	.long	0
	.long	.LObjectStublessClient157_prolog
	.text
	.globl	ObjectStublessClient158
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient158:
	.long	..ObjectStublessClient158
	.long	.toc
	.text
	.globl	..ObjectStublessClient158
	.def	..ObjectStublessClient158;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient158:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient158_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 158
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient158_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient158
	.long	.LObjectStublessClient158_end
	.long	0
	.long	0
	.long	.LObjectStublessClient158_prolog
	.text
	.globl	ObjectStublessClient159
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient159:
	.long	..ObjectStublessClient159
	.long	.toc
	.text
	.globl	..ObjectStublessClient159
	.def	..ObjectStublessClient159;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient159:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient159_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 159
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient159_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient159
	.long	.LObjectStublessClient159_end
	.long	0
	.long	0
	.long	.LObjectStublessClient159_prolog
	.text
	.globl	ObjectStublessClient160
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient160:
	.long	..ObjectStublessClient160
	.long	.toc
	.text
	.globl	..ObjectStublessClient160
	.def	..ObjectStublessClient160;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient160:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient160_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 160
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient160_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient160
	.long	.LObjectStublessClient160_end
	.long	0
	.long	0
	.long	.LObjectStublessClient160_prolog
	.text
	.globl	ObjectStublessClient161
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient161:
	.long	..ObjectStublessClient161
	.long	.toc
	.text
	.globl	..ObjectStublessClient161
	.def	..ObjectStublessClient161;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient161:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient161_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 161
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient161_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient161
	.long	.LObjectStublessClient161_end
	.long	0
	.long	0
	.long	.LObjectStublessClient161_prolog
	.text
	.globl	ObjectStublessClient162
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient162:
	.long	..ObjectStublessClient162
	.long	.toc
	.text
	.globl	..ObjectStublessClient162
	.def	..ObjectStublessClient162;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient162:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient162_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 162
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient162_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient162
	.long	.LObjectStublessClient162_end
	.long	0
	.long	0
	.long	.LObjectStublessClient162_prolog
	.text
	.globl	ObjectStublessClient163
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient163:
	.long	..ObjectStublessClient163
	.long	.toc
	.text
	.globl	..ObjectStublessClient163
	.def	..ObjectStublessClient163;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient163:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient163_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 163
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient163_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient163
	.long	.LObjectStublessClient163_end
	.long	0
	.long	0
	.long	.LObjectStublessClient163_prolog
	.text
	.globl	ObjectStublessClient164
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient164:
	.long	..ObjectStublessClient164
	.long	.toc
	.text
	.globl	..ObjectStublessClient164
	.def	..ObjectStublessClient164;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient164:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient164_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 164
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient164_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient164
	.long	.LObjectStublessClient164_end
	.long	0
	.long	0
	.long	.LObjectStublessClient164_prolog
	.text
	.globl	ObjectStublessClient165
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient165:
	.long	..ObjectStublessClient165
	.long	.toc
	.text
	.globl	..ObjectStublessClient165
	.def	..ObjectStublessClient165;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient165:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient165_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 165
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient165_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient165
	.long	.LObjectStublessClient165_end
	.long	0
	.long	0
	.long	.LObjectStublessClient165_prolog
	.text
	.globl	ObjectStublessClient166
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient166:
	.long	..ObjectStublessClient166
	.long	.toc
	.text
	.globl	..ObjectStublessClient166
	.def	..ObjectStublessClient166;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient166:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient166_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 166
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient166_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient166
	.long	.LObjectStublessClient166_end
	.long	0
	.long	0
	.long	.LObjectStublessClient166_prolog
	.text
	.globl	ObjectStublessClient167
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient167:
	.long	..ObjectStublessClient167
	.long	.toc
	.text
	.globl	..ObjectStublessClient167
	.def	..ObjectStublessClient167;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient167:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient167_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 167
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient167_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient167
	.long	.LObjectStublessClient167_end
	.long	0
	.long	0
	.long	.LObjectStublessClient167_prolog
	.text
	.globl	ObjectStublessClient168
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient168:
	.long	..ObjectStublessClient168
	.long	.toc
	.text
	.globl	..ObjectStublessClient168
	.def	..ObjectStublessClient168;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient168:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient168_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 168
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient168_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient168
	.long	.LObjectStublessClient168_end
	.long	0
	.long	0
	.long	.LObjectStublessClient168_prolog
	.text
	.globl	ObjectStublessClient169
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient169:
	.long	..ObjectStublessClient169
	.long	.toc
	.text
	.globl	..ObjectStublessClient169
	.def	..ObjectStublessClient169;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient169:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient169_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 169
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient169_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient169
	.long	.LObjectStublessClient169_end
	.long	0
	.long	0
	.long	.LObjectStublessClient169_prolog
	.text
	.globl	ObjectStublessClient170
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient170:
	.long	..ObjectStublessClient170
	.long	.toc
	.text
	.globl	..ObjectStublessClient170
	.def	..ObjectStublessClient170;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient170:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient170_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 170
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient170_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient170
	.long	.LObjectStublessClient170_end
	.long	0
	.long	0
	.long	.LObjectStublessClient170_prolog
	.text
	.globl	ObjectStublessClient171
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient171:
	.long	..ObjectStublessClient171
	.long	.toc
	.text
	.globl	..ObjectStublessClient171
	.def	..ObjectStublessClient171;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient171:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient171_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 171
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient171_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient171
	.long	.LObjectStublessClient171_end
	.long	0
	.long	0
	.long	.LObjectStublessClient171_prolog
	.text
	.globl	ObjectStublessClient172
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient172:
	.long	..ObjectStublessClient172
	.long	.toc
	.text
	.globl	..ObjectStublessClient172
	.def	..ObjectStublessClient172;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient172:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient172_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 172
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient172_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient172
	.long	.LObjectStublessClient172_end
	.long	0
	.long	0
	.long	.LObjectStublessClient172_prolog
	.text
	.globl	ObjectStublessClient173
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient173:
	.long	..ObjectStublessClient173
	.long	.toc
	.text
	.globl	..ObjectStublessClient173
	.def	..ObjectStublessClient173;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient173:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient173_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 173
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient173_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient173
	.long	.LObjectStublessClient173_end
	.long	0
	.long	0
	.long	.LObjectStublessClient173_prolog
	.text
	.globl	ObjectStublessClient174
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient174:
	.long	..ObjectStublessClient174
	.long	.toc
	.text
	.globl	..ObjectStublessClient174
	.def	..ObjectStublessClient174;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient174:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient174_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 174
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient174_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient174
	.long	.LObjectStublessClient174_end
	.long	0
	.long	0
	.long	.LObjectStublessClient174_prolog
	.text
	.globl	ObjectStublessClient175
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient175:
	.long	..ObjectStublessClient175
	.long	.toc
	.text
	.globl	..ObjectStublessClient175
	.def	..ObjectStublessClient175;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient175:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient175_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 175
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient175_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient175
	.long	.LObjectStublessClient175_end
	.long	0
	.long	0
	.long	.LObjectStublessClient175_prolog
	.text
	.globl	ObjectStublessClient176
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient176:
	.long	..ObjectStublessClient176
	.long	.toc
	.text
	.globl	..ObjectStublessClient176
	.def	..ObjectStublessClient176;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient176:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient176_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 176
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient176_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient176
	.long	.LObjectStublessClient176_end
	.long	0
	.long	0
	.long	.LObjectStublessClient176_prolog
	.text
	.globl	ObjectStublessClient177
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient177:
	.long	..ObjectStublessClient177
	.long	.toc
	.text
	.globl	..ObjectStublessClient177
	.def	..ObjectStublessClient177;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient177:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient177_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 177
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient177_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient177
	.long	.LObjectStublessClient177_end
	.long	0
	.long	0
	.long	.LObjectStublessClient177_prolog
	.text
	.globl	ObjectStublessClient178
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient178:
	.long	..ObjectStublessClient178
	.long	.toc
	.text
	.globl	..ObjectStublessClient178
	.def	..ObjectStublessClient178;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient178:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient178_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 178
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient178_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient178
	.long	.LObjectStublessClient178_end
	.long	0
	.long	0
	.long	.LObjectStublessClient178_prolog
	.text
	.globl	ObjectStublessClient179
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient179:
	.long	..ObjectStublessClient179
	.long	.toc
	.text
	.globl	..ObjectStublessClient179
	.def	..ObjectStublessClient179;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient179:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient179_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 179
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient179_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient179
	.long	.LObjectStublessClient179_end
	.long	0
	.long	0
	.long	.LObjectStublessClient179_prolog
	.text
	.globl	ObjectStublessClient180
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient180:
	.long	..ObjectStublessClient180
	.long	.toc
	.text
	.globl	..ObjectStublessClient180
	.def	..ObjectStublessClient180;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient180:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient180_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 180
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient180_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient180
	.long	.LObjectStublessClient180_end
	.long	0
	.long	0
	.long	.LObjectStublessClient180_prolog
	.text
	.globl	ObjectStublessClient181
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient181:
	.long	..ObjectStublessClient181
	.long	.toc
	.text
	.globl	..ObjectStublessClient181
	.def	..ObjectStublessClient181;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient181:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient181_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 181
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient181_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient181
	.long	.LObjectStublessClient181_end
	.long	0
	.long	0
	.long	.LObjectStublessClient181_prolog
	.text
	.globl	ObjectStublessClient182
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient182:
	.long	..ObjectStublessClient182
	.long	.toc
	.text
	.globl	..ObjectStublessClient182
	.def	..ObjectStublessClient182;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient182:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient182_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 182
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient182_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient182
	.long	.LObjectStublessClient182_end
	.long	0
	.long	0
	.long	.LObjectStublessClient182_prolog
	.text
	.globl	ObjectStublessClient183
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient183:
	.long	..ObjectStublessClient183
	.long	.toc
	.text
	.globl	..ObjectStublessClient183
	.def	..ObjectStublessClient183;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient183:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient183_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 183
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient183_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient183
	.long	.LObjectStublessClient183_end
	.long	0
	.long	0
	.long	.LObjectStublessClient183_prolog
	.text
	.globl	ObjectStublessClient184
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient184:
	.long	..ObjectStublessClient184
	.long	.toc
	.text
	.globl	..ObjectStublessClient184
	.def	..ObjectStublessClient184;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient184:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient184_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 184
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient184_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient184
	.long	.LObjectStublessClient184_end
	.long	0
	.long	0
	.long	.LObjectStublessClient184_prolog
	.text
	.globl	ObjectStublessClient185
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient185:
	.long	..ObjectStublessClient185
	.long	.toc
	.text
	.globl	..ObjectStublessClient185
	.def	..ObjectStublessClient185;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient185:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient185_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 185
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient185_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient185
	.long	.LObjectStublessClient185_end
	.long	0
	.long	0
	.long	.LObjectStublessClient185_prolog
	.text
	.globl	ObjectStublessClient186
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient186:
	.long	..ObjectStublessClient186
	.long	.toc
	.text
	.globl	..ObjectStublessClient186
	.def	..ObjectStublessClient186;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient186:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient186_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 186
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient186_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient186
	.long	.LObjectStublessClient186_end
	.long	0
	.long	0
	.long	.LObjectStublessClient186_prolog
	.text
	.globl	ObjectStublessClient187
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient187:
	.long	..ObjectStublessClient187
	.long	.toc
	.text
	.globl	..ObjectStublessClient187
	.def	..ObjectStublessClient187;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient187:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient187_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 187
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient187_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient187
	.long	.LObjectStublessClient187_end
	.long	0
	.long	0
	.long	.LObjectStublessClient187_prolog
	.text
	.globl	ObjectStublessClient188
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient188:
	.long	..ObjectStublessClient188
	.long	.toc
	.text
	.globl	..ObjectStublessClient188
	.def	..ObjectStublessClient188;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient188:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient188_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 188
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient188_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient188
	.long	.LObjectStublessClient188_end
	.long	0
	.long	0
	.long	.LObjectStublessClient188_prolog
	.text
	.globl	ObjectStublessClient189
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient189:
	.long	..ObjectStublessClient189
	.long	.toc
	.text
	.globl	..ObjectStublessClient189
	.def	..ObjectStublessClient189;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient189:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient189_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 189
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient189_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient189
	.long	.LObjectStublessClient189_end
	.long	0
	.long	0
	.long	.LObjectStublessClient189_prolog
	.text
	.globl	ObjectStublessClient190
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient190:
	.long	..ObjectStublessClient190
	.long	.toc
	.text
	.globl	..ObjectStublessClient190
	.def	..ObjectStublessClient190;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient190:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient190_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 190
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient190_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient190
	.long	.LObjectStublessClient190_end
	.long	0
	.long	0
	.long	.LObjectStublessClient190_prolog
	.text
	.globl	ObjectStublessClient191
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient191:
	.long	..ObjectStublessClient191
	.long	.toc
	.text
	.globl	..ObjectStublessClient191
	.def	..ObjectStublessClient191;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient191:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient191_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 191
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient191_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient191
	.long	.LObjectStublessClient191_end
	.long	0
	.long	0
	.long	.LObjectStublessClient191_prolog
	.text
	.globl	ObjectStublessClient192
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient192:
	.long	..ObjectStublessClient192
	.long	.toc
	.text
	.globl	..ObjectStublessClient192
	.def	..ObjectStublessClient192;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient192:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient192_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 192
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient192_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient192
	.long	.LObjectStublessClient192_end
	.long	0
	.long	0
	.long	.LObjectStublessClient192_prolog
	.text
	.globl	ObjectStublessClient193
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient193:
	.long	..ObjectStublessClient193
	.long	.toc
	.text
	.globl	..ObjectStublessClient193
	.def	..ObjectStublessClient193;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient193:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient193_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 193
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient193_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient193
	.long	.LObjectStublessClient193_end
	.long	0
	.long	0
	.long	.LObjectStublessClient193_prolog
	.text
	.globl	ObjectStublessClient194
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient194:
	.long	..ObjectStublessClient194
	.long	.toc
	.text
	.globl	..ObjectStublessClient194
	.def	..ObjectStublessClient194;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient194:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient194_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 194
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient194_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient194
	.long	.LObjectStublessClient194_end
	.long	0
	.long	0
	.long	.LObjectStublessClient194_prolog
	.text
	.globl	ObjectStublessClient195
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient195:
	.long	..ObjectStublessClient195
	.long	.toc
	.text
	.globl	..ObjectStublessClient195
	.def	..ObjectStublessClient195;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient195:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient195_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 195
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient195_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient195
	.long	.LObjectStublessClient195_end
	.long	0
	.long	0
	.long	.LObjectStublessClient195_prolog
	.text
	.globl	ObjectStublessClient196
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient196:
	.long	..ObjectStublessClient196
	.long	.toc
	.text
	.globl	..ObjectStublessClient196
	.def	..ObjectStublessClient196;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient196:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient196_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 196
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient196_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient196
	.long	.LObjectStublessClient196_end
	.long	0
	.long	0
	.long	.LObjectStublessClient196_prolog
	.text
	.globl	ObjectStublessClient197
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient197:
	.long	..ObjectStublessClient197
	.long	.toc
	.text
	.globl	..ObjectStublessClient197
	.def	..ObjectStublessClient197;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient197:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient197_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 197
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient197_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient197
	.long	.LObjectStublessClient197_end
	.long	0
	.long	0
	.long	.LObjectStublessClient197_prolog
	.text
	.globl	ObjectStublessClient198
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient198:
	.long	..ObjectStublessClient198
	.long	.toc
	.text
	.globl	..ObjectStublessClient198
	.def	..ObjectStublessClient198;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient198:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient198_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 198
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient198_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient198
	.long	.LObjectStublessClient198_end
	.long	0
	.long	0
	.long	.LObjectStublessClient198_prolog
	.text
	.globl	ObjectStublessClient199
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient199:
	.long	..ObjectStublessClient199
	.long	.toc
	.text
	.globl	..ObjectStublessClient199
	.def	..ObjectStublessClient199;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient199:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient199_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 199
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient199_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient199
	.long	.LObjectStublessClient199_end
	.long	0
	.long	0
	.long	.LObjectStublessClient199_prolog
	.text
	.globl	ObjectStublessClient200
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient200:
	.long	..ObjectStublessClient200
	.long	.toc
	.text
	.globl	..ObjectStublessClient200
	.def	..ObjectStublessClient200;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient200:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient200_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 200
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient200_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient200
	.long	.LObjectStublessClient200_end
	.long	0
	.long	0
	.long	.LObjectStublessClient200_prolog
	.text
	.globl	ObjectStublessClient201
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient201:
	.long	..ObjectStublessClient201
	.long	.toc
	.text
	.globl	..ObjectStublessClient201
	.def	..ObjectStublessClient201;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient201:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient201_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 201
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient201_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient201
	.long	.LObjectStublessClient201_end
	.long	0
	.long	0
	.long	.LObjectStublessClient201_prolog
	.text
	.globl	ObjectStublessClient202
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient202:
	.long	..ObjectStublessClient202
	.long	.toc
	.text
	.globl	..ObjectStublessClient202
	.def	..ObjectStublessClient202;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient202:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient202_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 202
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient202_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient202
	.long	.LObjectStublessClient202_end
	.long	0
	.long	0
	.long	.LObjectStublessClient202_prolog
	.text
	.globl	ObjectStublessClient203
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient203:
	.long	..ObjectStublessClient203
	.long	.toc
	.text
	.globl	..ObjectStublessClient203
	.def	..ObjectStublessClient203;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient203:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient203_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 203
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient203_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient203
	.long	.LObjectStublessClient203_end
	.long	0
	.long	0
	.long	.LObjectStublessClient203_prolog
	.text
	.globl	ObjectStublessClient204
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient204:
	.long	..ObjectStublessClient204
	.long	.toc
	.text
	.globl	..ObjectStublessClient204
	.def	..ObjectStublessClient204;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient204:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient204_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 204
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient204_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient204
	.long	.LObjectStublessClient204_end
	.long	0
	.long	0
	.long	.LObjectStublessClient204_prolog
	.text
	.globl	ObjectStublessClient205
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient205:
	.long	..ObjectStublessClient205
	.long	.toc
	.text
	.globl	..ObjectStublessClient205
	.def	..ObjectStublessClient205;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient205:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient205_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 205
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient205_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient205
	.long	.LObjectStublessClient205_end
	.long	0
	.long	0
	.long	.LObjectStublessClient205_prolog
	.text
	.globl	ObjectStublessClient206
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient206:
	.long	..ObjectStublessClient206
	.long	.toc
	.text
	.globl	..ObjectStublessClient206
	.def	..ObjectStublessClient206;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient206:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient206_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 206
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient206_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient206
	.long	.LObjectStublessClient206_end
	.long	0
	.long	0
	.long	.LObjectStublessClient206_prolog
	.text
	.globl	ObjectStublessClient207
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient207:
	.long	..ObjectStublessClient207
	.long	.toc
	.text
	.globl	..ObjectStublessClient207
	.def	..ObjectStublessClient207;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient207:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient207_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 207
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient207_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient207
	.long	.LObjectStublessClient207_end
	.long	0
	.long	0
	.long	.LObjectStublessClient207_prolog
	.text
	.globl	ObjectStublessClient208
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient208:
	.long	..ObjectStublessClient208
	.long	.toc
	.text
	.globl	..ObjectStublessClient208
	.def	..ObjectStublessClient208;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient208:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient208_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 208
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient208_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient208
	.long	.LObjectStublessClient208_end
	.long	0
	.long	0
	.long	.LObjectStublessClient208_prolog
	.text
	.globl	ObjectStublessClient209
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient209:
	.long	..ObjectStublessClient209
	.long	.toc
	.text
	.globl	..ObjectStublessClient209
	.def	..ObjectStublessClient209;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient209:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient209_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 209
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient209_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient209
	.long	.LObjectStublessClient209_end
	.long	0
	.long	0
	.long	.LObjectStublessClient209_prolog
	.text
	.globl	ObjectStublessClient210
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient210:
	.long	..ObjectStublessClient210
	.long	.toc
	.text
	.globl	..ObjectStublessClient210
	.def	..ObjectStublessClient210;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient210:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient210_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 210
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient210_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient210
	.long	.LObjectStublessClient210_end
	.long	0
	.long	0
	.long	.LObjectStublessClient210_prolog
	.text
	.globl	ObjectStublessClient211
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient211:
	.long	..ObjectStublessClient211
	.long	.toc
	.text
	.globl	..ObjectStublessClient211
	.def	..ObjectStublessClient211;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient211:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient211_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 211
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient211_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient211
	.long	.LObjectStublessClient211_end
	.long	0
	.long	0
	.long	.LObjectStublessClient211_prolog
	.text
	.globl	ObjectStublessClient212
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient212:
	.long	..ObjectStublessClient212
	.long	.toc
	.text
	.globl	..ObjectStublessClient212
	.def	..ObjectStublessClient212;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient212:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient212_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 212
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient212_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient212
	.long	.LObjectStublessClient212_end
	.long	0
	.long	0
	.long	.LObjectStublessClient212_prolog
	.text
	.globl	ObjectStublessClient213
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient213:
	.long	..ObjectStublessClient213
	.long	.toc
	.text
	.globl	..ObjectStublessClient213
	.def	..ObjectStublessClient213;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient213:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient213_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 213
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient213_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient213
	.long	.LObjectStublessClient213_end
	.long	0
	.long	0
	.long	.LObjectStublessClient213_prolog
	.text
	.globl	ObjectStublessClient214
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient214:
	.long	..ObjectStublessClient214
	.long	.toc
	.text
	.globl	..ObjectStublessClient214
	.def	..ObjectStublessClient214;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient214:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient214_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 214
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient214_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient214
	.long	.LObjectStublessClient214_end
	.long	0
	.long	0
	.long	.LObjectStublessClient214_prolog
	.text
	.globl	ObjectStublessClient215
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient215:
	.long	..ObjectStublessClient215
	.long	.toc
	.text
	.globl	..ObjectStublessClient215
	.def	..ObjectStublessClient215;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient215:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient215_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 215
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient215_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient215
	.long	.LObjectStublessClient215_end
	.long	0
	.long	0
	.long	.LObjectStublessClient215_prolog
	.text
	.globl	ObjectStublessClient216
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient216:
	.long	..ObjectStublessClient216
	.long	.toc
	.text
	.globl	..ObjectStublessClient216
	.def	..ObjectStublessClient216;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient216:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient216_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 216
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient216_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient216
	.long	.LObjectStublessClient216_end
	.long	0
	.long	0
	.long	.LObjectStublessClient216_prolog
	.text
	.globl	ObjectStublessClient217
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient217:
	.long	..ObjectStublessClient217
	.long	.toc
	.text
	.globl	..ObjectStublessClient217
	.def	..ObjectStublessClient217;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient217:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient217_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 217
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient217_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient217
	.long	.LObjectStublessClient217_end
	.long	0
	.long	0
	.long	.LObjectStublessClient217_prolog
	.text
	.globl	ObjectStublessClient218
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient218:
	.long	..ObjectStublessClient218
	.long	.toc
	.text
	.globl	..ObjectStublessClient218
	.def	..ObjectStublessClient218;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient218:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient218_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 218
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient218_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient218
	.long	.LObjectStublessClient218_end
	.long	0
	.long	0
	.long	.LObjectStublessClient218_prolog
	.text
	.globl	ObjectStublessClient219
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient219:
	.long	..ObjectStublessClient219
	.long	.toc
	.text
	.globl	..ObjectStublessClient219
	.def	..ObjectStublessClient219;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient219:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient219_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 219
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient219_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient219
	.long	.LObjectStublessClient219_end
	.long	0
	.long	0
	.long	.LObjectStublessClient219_prolog
	.text
	.globl	ObjectStublessClient220
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient220:
	.long	..ObjectStublessClient220
	.long	.toc
	.text
	.globl	..ObjectStublessClient220
	.def	..ObjectStublessClient220;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient220:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient220_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 220
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient220_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient220
	.long	.LObjectStublessClient220_end
	.long	0
	.long	0
	.long	.LObjectStublessClient220_prolog
	.text
	.globl	ObjectStublessClient221
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient221:
	.long	..ObjectStublessClient221
	.long	.toc
	.text
	.globl	..ObjectStublessClient221
	.def	..ObjectStublessClient221;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient221:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient221_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 221
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient221_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient221
	.long	.LObjectStublessClient221_end
	.long	0
	.long	0
	.long	.LObjectStublessClient221_prolog
	.text
	.globl	ObjectStublessClient222
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient222:
	.long	..ObjectStublessClient222
	.long	.toc
	.text
	.globl	..ObjectStublessClient222
	.def	..ObjectStublessClient222;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient222:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient222_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 222
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient222_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient222
	.long	.LObjectStublessClient222_end
	.long	0
	.long	0
	.long	.LObjectStublessClient222_prolog
	.text
	.globl	ObjectStublessClient223
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient223:
	.long	..ObjectStublessClient223
	.long	.toc
	.text
	.globl	..ObjectStublessClient223
	.def	..ObjectStublessClient223;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient223:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient223_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 223
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient223_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient223
	.long	.LObjectStublessClient223_end
	.long	0
	.long	0
	.long	.LObjectStublessClient223_prolog
	.text
	.globl	ObjectStublessClient224
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient224:
	.long	..ObjectStublessClient224
	.long	.toc
	.text
	.globl	..ObjectStublessClient224
	.def	..ObjectStublessClient224;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient224:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient224_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 224
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient224_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient224
	.long	.LObjectStublessClient224_end
	.long	0
	.long	0
	.long	.LObjectStublessClient224_prolog
	.text
	.globl	ObjectStublessClient225
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient225:
	.long	..ObjectStublessClient225
	.long	.toc
	.text
	.globl	..ObjectStublessClient225
	.def	..ObjectStublessClient225;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient225:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient225_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 225
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient225_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient225
	.long	.LObjectStublessClient225_end
	.long	0
	.long	0
	.long	.LObjectStublessClient225_prolog
	.text
	.globl	ObjectStublessClient226
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient226:
	.long	..ObjectStublessClient226
	.long	.toc
	.text
	.globl	..ObjectStublessClient226
	.def	..ObjectStublessClient226;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient226:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient226_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 226
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient226_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient226
	.long	.LObjectStublessClient226_end
	.long	0
	.long	0
	.long	.LObjectStublessClient226_prolog
	.text
	.globl	ObjectStublessClient227
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient227:
	.long	..ObjectStublessClient227
	.long	.toc
	.text
	.globl	..ObjectStublessClient227
	.def	..ObjectStublessClient227;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient227:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient227_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 227
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient227_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient227
	.long	.LObjectStublessClient227_end
	.long	0
	.long	0
	.long	.LObjectStublessClient227_prolog
	.text
	.globl	ObjectStublessClient228
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient228:
	.long	..ObjectStublessClient228
	.long	.toc
	.text
	.globl	..ObjectStublessClient228
	.def	..ObjectStublessClient228;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient228:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient228_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 228
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient228_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient228
	.long	.LObjectStublessClient228_end
	.long	0
	.long	0
	.long	.LObjectStublessClient228_prolog
	.text
	.globl	ObjectStublessClient229
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient229:
	.long	..ObjectStublessClient229
	.long	.toc
	.text
	.globl	..ObjectStublessClient229
	.def	..ObjectStublessClient229;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient229:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient229_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 229
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient229_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient229
	.long	.LObjectStublessClient229_end
	.long	0
	.long	0
	.long	.LObjectStublessClient229_prolog
	.text
	.globl	ObjectStublessClient230
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient230:
	.long	..ObjectStublessClient230
	.long	.toc
	.text
	.globl	..ObjectStublessClient230
	.def	..ObjectStublessClient230;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient230:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient230_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 230
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient230_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient230
	.long	.LObjectStublessClient230_end
	.long	0
	.long	0
	.long	.LObjectStublessClient230_prolog
	.text
	.globl	ObjectStublessClient231
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient231:
	.long	..ObjectStublessClient231
	.long	.toc
	.text
	.globl	..ObjectStublessClient231
	.def	..ObjectStublessClient231;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient231:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient231_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 231
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient231_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient231
	.long	.LObjectStublessClient231_end
	.long	0
	.long	0
	.long	.LObjectStublessClient231_prolog
	.text
	.globl	ObjectStublessClient232
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient232:
	.long	..ObjectStublessClient232
	.long	.toc
	.text
	.globl	..ObjectStublessClient232
	.def	..ObjectStublessClient232;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient232:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient232_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 232
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient232_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient232
	.long	.LObjectStublessClient232_end
	.long	0
	.long	0
	.long	.LObjectStublessClient232_prolog
	.text
	.globl	ObjectStublessClient233
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient233:
	.long	..ObjectStublessClient233
	.long	.toc
	.text
	.globl	..ObjectStublessClient233
	.def	..ObjectStublessClient233;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient233:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient233_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 233
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient233_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient233
	.long	.LObjectStublessClient233_end
	.long	0
	.long	0
	.long	.LObjectStublessClient233_prolog
	.text
	.globl	ObjectStublessClient234
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient234:
	.long	..ObjectStublessClient234
	.long	.toc
	.text
	.globl	..ObjectStublessClient234
	.def	..ObjectStublessClient234;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient234:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient234_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 234
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient234_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient234
	.long	.LObjectStublessClient234_end
	.long	0
	.long	0
	.long	.LObjectStublessClient234_prolog
	.text
	.globl	ObjectStublessClient235
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient235:
	.long	..ObjectStublessClient235
	.long	.toc
	.text
	.globl	..ObjectStublessClient235
	.def	..ObjectStublessClient235;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient235:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient235_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 235
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient235_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient235
	.long	.LObjectStublessClient235_end
	.long	0
	.long	0
	.long	.LObjectStublessClient235_prolog
	.text
	.globl	ObjectStublessClient236
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient236:
	.long	..ObjectStublessClient236
	.long	.toc
	.text
	.globl	..ObjectStublessClient236
	.def	..ObjectStublessClient236;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient236:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient236_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 236
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient236_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient236
	.long	.LObjectStublessClient236_end
	.long	0
	.long	0
	.long	.LObjectStublessClient236_prolog
	.text
	.globl	ObjectStublessClient237
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient237:
	.long	..ObjectStublessClient237
	.long	.toc
	.text
	.globl	..ObjectStublessClient237
	.def	..ObjectStublessClient237;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient237:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient237_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 237
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient237_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient237
	.long	.LObjectStublessClient237_end
	.long	0
	.long	0
	.long	.LObjectStublessClient237_prolog
	.text
	.globl	ObjectStublessClient238
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient238:
	.long	..ObjectStublessClient238
	.long	.toc
	.text
	.globl	..ObjectStublessClient238
	.def	..ObjectStublessClient238;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient238:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient238_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 238
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient238_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient238
	.long	.LObjectStublessClient238_end
	.long	0
	.long	0
	.long	.LObjectStublessClient238_prolog
	.text
	.globl	ObjectStublessClient239
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient239:
	.long	..ObjectStublessClient239
	.long	.toc
	.text
	.globl	..ObjectStublessClient239
	.def	..ObjectStublessClient239;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient239:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient239_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 239
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient239_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient239
	.long	.LObjectStublessClient239_end
	.long	0
	.long	0
	.long	.LObjectStublessClient239_prolog
	.text
	.globl	ObjectStublessClient240
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient240:
	.long	..ObjectStublessClient240
	.long	.toc
	.text
	.globl	..ObjectStublessClient240
	.def	..ObjectStublessClient240;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient240:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient240_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 240
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient240_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient240
	.long	.LObjectStublessClient240_end
	.long	0
	.long	0
	.long	.LObjectStublessClient240_prolog
	.text
	.globl	ObjectStublessClient241
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient241:
	.long	..ObjectStublessClient241
	.long	.toc
	.text
	.globl	..ObjectStublessClient241
	.def	..ObjectStublessClient241;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient241:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient241_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 241
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient241_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient241
	.long	.LObjectStublessClient241_end
	.long	0
	.long	0
	.long	.LObjectStublessClient241_prolog
	.text
	.globl	ObjectStublessClient242
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient242:
	.long	..ObjectStublessClient242
	.long	.toc
	.text
	.globl	..ObjectStublessClient242
	.def	..ObjectStublessClient242;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient242:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient242_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 242
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient242_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient242
	.long	.LObjectStublessClient242_end
	.long	0
	.long	0
	.long	.LObjectStublessClient242_prolog
	.text
	.globl	ObjectStublessClient243
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient243:
	.long	..ObjectStublessClient243
	.long	.toc
	.text
	.globl	..ObjectStublessClient243
	.def	..ObjectStublessClient243;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient243:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient243_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 243
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient243_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient243
	.long	.LObjectStublessClient243_end
	.long	0
	.long	0
	.long	.LObjectStublessClient243_prolog
	.text
	.globl	ObjectStublessClient244
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient244:
	.long	..ObjectStublessClient244
	.long	.toc
	.text
	.globl	..ObjectStublessClient244
	.def	..ObjectStublessClient244;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient244:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient244_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 244
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient244_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient244
	.long	.LObjectStublessClient244_end
	.long	0
	.long	0
	.long	.LObjectStublessClient244_prolog
	.text
	.globl	ObjectStublessClient245
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient245:
	.long	..ObjectStublessClient245
	.long	.toc
	.text
	.globl	..ObjectStublessClient245
	.def	..ObjectStublessClient245;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient245:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient245_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 245
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient245_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient245
	.long	.LObjectStublessClient245_end
	.long	0
	.long	0
	.long	.LObjectStublessClient245_prolog
	.text
	.globl	ObjectStublessClient246
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient246:
	.long	..ObjectStublessClient246
	.long	.toc
	.text
	.globl	..ObjectStublessClient246
	.def	..ObjectStublessClient246;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient246:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient246_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 246
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient246_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient246
	.long	.LObjectStublessClient246_end
	.long	0
	.long	0
	.long	.LObjectStublessClient246_prolog
	.text
	.globl	ObjectStublessClient247
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient247:
	.long	..ObjectStublessClient247
	.long	.toc
	.text
	.globl	..ObjectStublessClient247
	.def	..ObjectStublessClient247;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient247:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient247_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 247
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient247_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient247
	.long	.LObjectStublessClient247_end
	.long	0
	.long	0
	.long	.LObjectStublessClient247_prolog
	.text
	.globl	ObjectStublessClient248
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient248:
	.long	..ObjectStublessClient248
	.long	.toc
	.text
	.globl	..ObjectStublessClient248
	.def	..ObjectStublessClient248;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient248:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient248_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 248
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient248_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient248
	.long	.LObjectStublessClient248_end
	.long	0
	.long	0
	.long	.LObjectStublessClient248_prolog
	.text
	.globl	ObjectStublessClient249
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient249:
	.long	..ObjectStublessClient249
	.long	.toc
	.text
	.globl	..ObjectStublessClient249
	.def	..ObjectStublessClient249;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient249:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient249_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 249
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient249_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient249
	.long	.LObjectStublessClient249_end
	.long	0
	.long	0
	.long	.LObjectStublessClient249_prolog
	.text
	.globl	ObjectStublessClient250
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient250:
	.long	..ObjectStublessClient250
	.long	.toc
	.text
	.globl	..ObjectStublessClient250
	.def	..ObjectStublessClient250;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient250:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient250_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 250
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient250_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient250
	.long	.LObjectStublessClient250_end
	.long	0
	.long	0
	.long	.LObjectStublessClient250_prolog
	.text
	.globl	ObjectStublessClient251
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient251:
	.long	..ObjectStublessClient251
	.long	.toc
	.text
	.globl	..ObjectStublessClient251
	.def	..ObjectStublessClient251;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient251:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient251_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 251
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient251_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient251
	.long	.LObjectStublessClient251_end
	.long	0
	.long	0
	.long	.LObjectStublessClient251_prolog
	.text
	.globl	ObjectStublessClient252
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient252:
	.long	..ObjectStublessClient252
	.long	.toc
	.text
	.globl	..ObjectStublessClient252
	.def	..ObjectStublessClient252;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient252:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient252_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 252
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient252_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient252
	.long	.LObjectStublessClient252_end
	.long	0
	.long	0
	.long	.LObjectStublessClient252_prolog
	.text
	.globl	ObjectStublessClient253
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient253:
	.long	..ObjectStublessClient253
	.long	.toc
	.text
	.globl	..ObjectStublessClient253
	.def	..ObjectStublessClient253;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient253:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient253_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 253
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient253_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient253
	.long	.LObjectStublessClient253_end
	.long	0
	.long	0
	.long	.LObjectStublessClient253_prolog
	.text
	.globl	ObjectStublessClient254
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient254:
	.long	..ObjectStublessClient254
	.long	.toc
	.text
	.globl	..ObjectStublessClient254
	.def	..ObjectStublessClient254;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient254:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient254_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 254
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient254_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient254
	.long	.LObjectStublessClient254_end
	.long	0
	.long	0
	.long	.LObjectStublessClient254_prolog
	.text
	.globl	ObjectStublessClient255
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient255:
	.long	..ObjectStublessClient255
	.long	.toc
	.text
	.globl	..ObjectStublessClient255
	.def	..ObjectStublessClient255;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient255:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient255_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 255
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient255_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient255
	.long	.LObjectStublessClient255_end
	.long	0
	.long	0
	.long	.LObjectStublessClient255_prolog
	.text
	.globl	ObjectStublessClient256
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient256:
	.long	..ObjectStublessClient256
	.long	.toc
	.text
	.globl	..ObjectStublessClient256
	.def	..ObjectStublessClient256;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient256:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient256_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 256
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient256_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient256
	.long	.LObjectStublessClient256_end
	.long	0
	.long	0
	.long	.LObjectStublessClient256_prolog
	.text
	.globl	ObjectStublessClient257
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient257:
	.long	..ObjectStublessClient257
	.long	.toc
	.text
	.globl	..ObjectStublessClient257
	.def	..ObjectStublessClient257;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient257:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient257_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 257
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient257_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient257
	.long	.LObjectStublessClient257_end
	.long	0
	.long	0
	.long	.LObjectStublessClient257_prolog
	.text
	.globl	ObjectStublessClient258
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient258:
	.long	..ObjectStublessClient258
	.long	.toc
	.text
	.globl	..ObjectStublessClient258
	.def	..ObjectStublessClient258;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient258:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient258_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 258
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient258_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient258
	.long	.LObjectStublessClient258_end
	.long	0
	.long	0
	.long	.LObjectStublessClient258_prolog
	.text
	.globl	ObjectStublessClient259
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient259:
	.long	..ObjectStublessClient259
	.long	.toc
	.text
	.globl	..ObjectStublessClient259
	.def	..ObjectStublessClient259;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient259:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient259_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 259
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient259_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient259
	.long	.LObjectStublessClient259_end
	.long	0
	.long	0
	.long	.LObjectStublessClient259_prolog
	.text
	.globl	ObjectStublessClient260
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient260:
	.long	..ObjectStublessClient260
	.long	.toc
	.text
	.globl	..ObjectStublessClient260
	.def	..ObjectStublessClient260;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient260:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient260_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 260
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient260_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient260
	.long	.LObjectStublessClient260_end
	.long	0
	.long	0
	.long	.LObjectStublessClient260_prolog
	.text
	.globl	ObjectStublessClient261
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient261:
	.long	..ObjectStublessClient261
	.long	.toc
	.text
	.globl	..ObjectStublessClient261
	.def	..ObjectStublessClient261;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient261:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient261_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 261
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient261_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient261
	.long	.LObjectStublessClient261_end
	.long	0
	.long	0
	.long	.LObjectStublessClient261_prolog
	.text
	.globl	ObjectStublessClient262
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient262:
	.long	..ObjectStublessClient262
	.long	.toc
	.text
	.globl	..ObjectStublessClient262
	.def	..ObjectStublessClient262;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient262:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient262_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 262
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient262_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient262
	.long	.LObjectStublessClient262_end
	.long	0
	.long	0
	.long	.LObjectStublessClient262_prolog
	.text
	.globl	ObjectStublessClient263
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient263:
	.long	..ObjectStublessClient263
	.long	.toc
	.text
	.globl	..ObjectStublessClient263
	.def	..ObjectStublessClient263;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient263:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient263_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 263
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient263_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient263
	.long	.LObjectStublessClient263_end
	.long	0
	.long	0
	.long	.LObjectStublessClient263_prolog
	.text
	.globl	ObjectStublessClient264
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient264:
	.long	..ObjectStublessClient264
	.long	.toc
	.text
	.globl	..ObjectStublessClient264
	.def	..ObjectStublessClient264;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient264:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient264_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 264
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient264_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient264
	.long	.LObjectStublessClient264_end
	.long	0
	.long	0
	.long	.LObjectStublessClient264_prolog
	.text
	.globl	ObjectStublessClient265
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient265:
	.long	..ObjectStublessClient265
	.long	.toc
	.text
	.globl	..ObjectStublessClient265
	.def	..ObjectStublessClient265;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient265:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient265_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 265
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient265_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient265
	.long	.LObjectStublessClient265_end
	.long	0
	.long	0
	.long	.LObjectStublessClient265_prolog
	.text
	.globl	ObjectStublessClient266
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient266:
	.long	..ObjectStublessClient266
	.long	.toc
	.text
	.globl	..ObjectStublessClient266
	.def	..ObjectStublessClient266;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient266:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient266_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 266
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient266_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient266
	.long	.LObjectStublessClient266_end
	.long	0
	.long	0
	.long	.LObjectStublessClient266_prolog
	.text
	.globl	ObjectStublessClient267
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient267:
	.long	..ObjectStublessClient267
	.long	.toc
	.text
	.globl	..ObjectStublessClient267
	.def	..ObjectStublessClient267;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient267:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient267_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 267
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient267_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient267
	.long	.LObjectStublessClient267_end
	.long	0
	.long	0
	.long	.LObjectStublessClient267_prolog
	.text
	.globl	ObjectStublessClient268
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient268:
	.long	..ObjectStublessClient268
	.long	.toc
	.text
	.globl	..ObjectStublessClient268
	.def	..ObjectStublessClient268;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient268:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient268_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 268
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient268_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient268
	.long	.LObjectStublessClient268_end
	.long	0
	.long	0
	.long	.LObjectStublessClient268_prolog
	.text
	.globl	ObjectStublessClient269
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient269:
	.long	..ObjectStublessClient269
	.long	.toc
	.text
	.globl	..ObjectStublessClient269
	.def	..ObjectStublessClient269;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient269:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient269_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 269
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient269_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient269
	.long	.LObjectStublessClient269_end
	.long	0
	.long	0
	.long	.LObjectStublessClient269_prolog
	.text
	.globl	ObjectStublessClient270
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient270:
	.long	..ObjectStublessClient270
	.long	.toc
	.text
	.globl	..ObjectStublessClient270
	.def	..ObjectStublessClient270;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient270:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient270_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 270
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient270_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient270
	.long	.LObjectStublessClient270_end
	.long	0
	.long	0
	.long	.LObjectStublessClient270_prolog
	.text
	.globl	ObjectStublessClient271
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient271:
	.long	..ObjectStublessClient271
	.long	.toc
	.text
	.globl	..ObjectStublessClient271
	.def	..ObjectStublessClient271;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient271:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient271_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 271
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient271_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient271
	.long	.LObjectStublessClient271_end
	.long	0
	.long	0
	.long	.LObjectStublessClient271_prolog
	.text
	.globl	ObjectStublessClient272
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient272:
	.long	..ObjectStublessClient272
	.long	.toc
	.text
	.globl	..ObjectStublessClient272
	.def	..ObjectStublessClient272;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient272:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient272_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 272
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient272_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient272
	.long	.LObjectStublessClient272_end
	.long	0
	.long	0
	.long	.LObjectStublessClient272_prolog
	.text
	.globl	ObjectStublessClient273
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient273:
	.long	..ObjectStublessClient273
	.long	.toc
	.text
	.globl	..ObjectStublessClient273
	.def	..ObjectStublessClient273;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient273:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient273_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 273
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient273_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient273
	.long	.LObjectStublessClient273_end
	.long	0
	.long	0
	.long	.LObjectStublessClient273_prolog
	.text
	.globl	ObjectStublessClient274
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient274:
	.long	..ObjectStublessClient274
	.long	.toc
	.text
	.globl	..ObjectStublessClient274
	.def	..ObjectStublessClient274;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient274:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient274_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 274
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient274_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient274
	.long	.LObjectStublessClient274_end
	.long	0
	.long	0
	.long	.LObjectStublessClient274_prolog
	.text
	.globl	ObjectStublessClient275
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient275:
	.long	..ObjectStublessClient275
	.long	.toc
	.text
	.globl	..ObjectStublessClient275
	.def	..ObjectStublessClient275;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient275:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient275_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 275
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient275_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient275
	.long	.LObjectStublessClient275_end
	.long	0
	.long	0
	.long	.LObjectStublessClient275_prolog
	.text
	.globl	ObjectStublessClient276
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient276:
	.long	..ObjectStublessClient276
	.long	.toc
	.text
	.globl	..ObjectStublessClient276
	.def	..ObjectStublessClient276;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient276:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient276_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 276
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient276_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient276
	.long	.LObjectStublessClient276_end
	.long	0
	.long	0
	.long	.LObjectStublessClient276_prolog
	.text
	.globl	ObjectStublessClient277
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient277:
	.long	..ObjectStublessClient277
	.long	.toc
	.text
	.globl	..ObjectStublessClient277
	.def	..ObjectStublessClient277;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient277:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient277_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 277
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient277_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient277
	.long	.LObjectStublessClient277_end
	.long	0
	.long	0
	.long	.LObjectStublessClient277_prolog
	.text
	.globl	ObjectStublessClient278
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient278:
	.long	..ObjectStublessClient278
	.long	.toc
	.text
	.globl	..ObjectStublessClient278
	.def	..ObjectStublessClient278;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient278:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient278_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 278
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient278_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient278
	.long	.LObjectStublessClient278_end
	.long	0
	.long	0
	.long	.LObjectStublessClient278_prolog
	.text
	.globl	ObjectStublessClient279
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient279:
	.long	..ObjectStublessClient279
	.long	.toc
	.text
	.globl	..ObjectStublessClient279
	.def	..ObjectStublessClient279;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient279:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient279_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 279
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient279_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient279
	.long	.LObjectStublessClient279_end
	.long	0
	.long	0
	.long	.LObjectStublessClient279_prolog
	.text
	.globl	ObjectStublessClient280
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient280:
	.long	..ObjectStublessClient280
	.long	.toc
	.text
	.globl	..ObjectStublessClient280
	.def	..ObjectStublessClient280;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient280:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient280_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 280
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient280_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient280
	.long	.LObjectStublessClient280_end
	.long	0
	.long	0
	.long	.LObjectStublessClient280_prolog
	.text
	.globl	ObjectStublessClient281
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient281:
	.long	..ObjectStublessClient281
	.long	.toc
	.text
	.globl	..ObjectStublessClient281
	.def	..ObjectStublessClient281;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient281:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient281_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 281
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient281_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient281
	.long	.LObjectStublessClient281_end
	.long	0
	.long	0
	.long	.LObjectStublessClient281_prolog
	.text
	.globl	ObjectStublessClient282
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient282:
	.long	..ObjectStublessClient282
	.long	.toc
	.text
	.globl	..ObjectStublessClient282
	.def	..ObjectStublessClient282;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient282:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient282_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 282
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient282_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient282
	.long	.LObjectStublessClient282_end
	.long	0
	.long	0
	.long	.LObjectStublessClient282_prolog
	.text
	.globl	ObjectStublessClient283
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient283:
	.long	..ObjectStublessClient283
	.long	.toc
	.text
	.globl	..ObjectStublessClient283
	.def	..ObjectStublessClient283;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient283:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient283_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 283
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient283_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient283
	.long	.LObjectStublessClient283_end
	.long	0
	.long	0
	.long	.LObjectStublessClient283_prolog
	.text
	.globl	ObjectStublessClient284
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient284:
	.long	..ObjectStublessClient284
	.long	.toc
	.text
	.globl	..ObjectStublessClient284
	.def	..ObjectStublessClient284;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient284:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient284_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 284
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient284_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient284
	.long	.LObjectStublessClient284_end
	.long	0
	.long	0
	.long	.LObjectStublessClient284_prolog
	.text
	.globl	ObjectStublessClient285
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient285:
	.long	..ObjectStublessClient285
	.long	.toc
	.text
	.globl	..ObjectStublessClient285
	.def	..ObjectStublessClient285;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient285:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient285_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 285
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient285_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient285
	.long	.LObjectStublessClient285_end
	.long	0
	.long	0
	.long	.LObjectStublessClient285_prolog
	.text
	.globl	ObjectStublessClient286
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient286:
	.long	..ObjectStublessClient286
	.long	.toc
	.text
	.globl	..ObjectStublessClient286
	.def	..ObjectStublessClient286;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient286:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient286_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 286
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient286_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient286
	.long	.LObjectStublessClient286_end
	.long	0
	.long	0
	.long	.LObjectStublessClient286_prolog
	.text
	.globl	ObjectStublessClient287
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient287:
	.long	..ObjectStublessClient287
	.long	.toc
	.text
	.globl	..ObjectStublessClient287
	.def	..ObjectStublessClient287;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient287:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient287_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 287
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient287_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient287
	.long	.LObjectStublessClient287_end
	.long	0
	.long	0
	.long	.LObjectStublessClient287_prolog
	.text
	.globl	ObjectStublessClient288
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient288:
	.long	..ObjectStublessClient288
	.long	.toc
	.text
	.globl	..ObjectStublessClient288
	.def	..ObjectStublessClient288;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient288:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient288_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 288
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient288_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient288
	.long	.LObjectStublessClient288_end
	.long	0
	.long	0
	.long	.LObjectStublessClient288_prolog
	.text
	.globl	ObjectStublessClient289
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient289:
	.long	..ObjectStublessClient289
	.long	.toc
	.text
	.globl	..ObjectStublessClient289
	.def	..ObjectStublessClient289;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient289:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient289_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 289
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient289_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient289
	.long	.LObjectStublessClient289_end
	.long	0
	.long	0
	.long	.LObjectStublessClient289_prolog
	.text
	.globl	ObjectStublessClient290
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient290:
	.long	..ObjectStublessClient290
	.long	.toc
	.text
	.globl	..ObjectStublessClient290
	.def	..ObjectStublessClient290;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient290:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient290_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 290
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient290_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient290
	.long	.LObjectStublessClient290_end
	.long	0
	.long	0
	.long	.LObjectStublessClient290_prolog
	.text
	.globl	ObjectStublessClient291
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient291:
	.long	..ObjectStublessClient291
	.long	.toc
	.text
	.globl	..ObjectStublessClient291
	.def	..ObjectStublessClient291;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient291:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient291_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 291
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient291_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient291
	.long	.LObjectStublessClient291_end
	.long	0
	.long	0
	.long	.LObjectStublessClient291_prolog
	.text
	.globl	ObjectStublessClient292
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient292:
	.long	..ObjectStublessClient292
	.long	.toc
	.text
	.globl	..ObjectStublessClient292
	.def	..ObjectStublessClient292;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient292:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient292_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 292
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient292_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient292
	.long	.LObjectStublessClient292_end
	.long	0
	.long	0
	.long	.LObjectStublessClient292_prolog
	.text
	.globl	ObjectStublessClient293
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient293:
	.long	..ObjectStublessClient293
	.long	.toc
	.text
	.globl	..ObjectStublessClient293
	.def	..ObjectStublessClient293;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient293:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient293_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 293
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient293_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient293
	.long	.LObjectStublessClient293_end
	.long	0
	.long	0
	.long	.LObjectStublessClient293_prolog
	.text
	.globl	ObjectStublessClient294
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient294:
	.long	..ObjectStublessClient294
	.long	.toc
	.text
	.globl	..ObjectStublessClient294
	.def	..ObjectStublessClient294;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient294:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient294_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 294
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient294_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient294
	.long	.LObjectStublessClient294_end
	.long	0
	.long	0
	.long	.LObjectStublessClient294_prolog
	.text
	.globl	ObjectStublessClient295
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient295:
	.long	..ObjectStublessClient295
	.long	.toc
	.text
	.globl	..ObjectStublessClient295
	.def	..ObjectStublessClient295;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient295:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient295_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 295
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient295_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient295
	.long	.LObjectStublessClient295_end
	.long	0
	.long	0
	.long	.LObjectStublessClient295_prolog
	.text
	.globl	ObjectStublessClient296
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient296:
	.long	..ObjectStublessClient296
	.long	.toc
	.text
	.globl	..ObjectStublessClient296
	.def	..ObjectStublessClient296;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient296:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient296_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 296
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient296_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient296
	.long	.LObjectStublessClient296_end
	.long	0
	.long	0
	.long	.LObjectStublessClient296_prolog
	.text
	.globl	ObjectStublessClient297
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient297:
	.long	..ObjectStublessClient297
	.long	.toc
	.text
	.globl	..ObjectStublessClient297
	.def	..ObjectStublessClient297;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient297:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient297_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 297
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient297_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient297
	.long	.LObjectStublessClient297_end
	.long	0
	.long	0
	.long	.LObjectStublessClient297_prolog
	.text
	.globl	ObjectStublessClient298
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient298:
	.long	..ObjectStublessClient298
	.long	.toc
	.text
	.globl	..ObjectStublessClient298
	.def	..ObjectStublessClient298;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient298:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient298_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 298
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient298_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient298
	.long	.LObjectStublessClient298_end
	.long	0
	.long	0
	.long	.LObjectStublessClient298_prolog
	.text
	.globl	ObjectStublessClient299
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient299:
	.long	..ObjectStublessClient299
	.long	.toc
	.text
	.globl	..ObjectStublessClient299
	.def	..ObjectStublessClient299;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient299:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient299_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 299
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient299_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient299
	.long	.LObjectStublessClient299_end
	.long	0
	.long	0
	.long	.LObjectStublessClient299_prolog
	.text
	.globl	ObjectStublessClient300
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient300:
	.long	..ObjectStublessClient300
	.long	.toc
	.text
	.globl	..ObjectStublessClient300
	.def	..ObjectStublessClient300;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient300:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient300_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 300
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient300_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient300
	.long	.LObjectStublessClient300_end
	.long	0
	.long	0
	.long	.LObjectStublessClient300_prolog
	.text
	.globl	ObjectStublessClient301
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient301:
	.long	..ObjectStublessClient301
	.long	.toc
	.text
	.globl	..ObjectStublessClient301
	.def	..ObjectStublessClient301;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient301:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient301_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 301
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient301_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient301
	.long	.LObjectStublessClient301_end
	.long	0
	.long	0
	.long	.LObjectStublessClient301_prolog
	.text
	.globl	ObjectStublessClient302
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient302:
	.long	..ObjectStublessClient302
	.long	.toc
	.text
	.globl	..ObjectStublessClient302
	.def	..ObjectStublessClient302;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient302:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient302_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 302
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient302_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient302
	.long	.LObjectStublessClient302_end
	.long	0
	.long	0
	.long	.LObjectStublessClient302_prolog
	.text
	.globl	ObjectStublessClient303
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient303:
	.long	..ObjectStublessClient303
	.long	.toc
	.text
	.globl	..ObjectStublessClient303
	.def	..ObjectStublessClient303;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient303:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient303_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 303
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient303_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient303
	.long	.LObjectStublessClient303_end
	.long	0
	.long	0
	.long	.LObjectStublessClient303_prolog
	.text
	.globl	ObjectStublessClient304
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient304:
	.long	..ObjectStublessClient304
	.long	.toc
	.text
	.globl	..ObjectStublessClient304
	.def	..ObjectStublessClient304;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient304:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient304_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 304
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient304_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient304
	.long	.LObjectStublessClient304_end
	.long	0
	.long	0
	.long	.LObjectStublessClient304_prolog
	.text
	.globl	ObjectStublessClient305
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient305:
	.long	..ObjectStublessClient305
	.long	.toc
	.text
	.globl	..ObjectStublessClient305
	.def	..ObjectStublessClient305;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient305:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient305_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 305
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient305_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient305
	.long	.LObjectStublessClient305_end
	.long	0
	.long	0
	.long	.LObjectStublessClient305_prolog
	.text
	.globl	ObjectStublessClient306
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient306:
	.long	..ObjectStublessClient306
	.long	.toc
	.text
	.globl	..ObjectStublessClient306
	.def	..ObjectStublessClient306;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient306:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient306_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 306
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient306_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient306
	.long	.LObjectStublessClient306_end
	.long	0
	.long	0
	.long	.LObjectStublessClient306_prolog
	.text
	.globl	ObjectStublessClient307
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient307:
	.long	..ObjectStublessClient307
	.long	.toc
	.text
	.globl	..ObjectStublessClient307
	.def	..ObjectStublessClient307;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient307:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient307_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 307
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient307_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient307
	.long	.LObjectStublessClient307_end
	.long	0
	.long	0
	.long	.LObjectStublessClient307_prolog
	.text
	.globl	ObjectStublessClient308
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient308:
	.long	..ObjectStublessClient308
	.long	.toc
	.text
	.globl	..ObjectStublessClient308
	.def	..ObjectStublessClient308;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient308:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient308_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 308
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient308_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient308
	.long	.LObjectStublessClient308_end
	.long	0
	.long	0
	.long	.LObjectStublessClient308_prolog
	.text
	.globl	ObjectStublessClient309
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient309:
	.long	..ObjectStublessClient309
	.long	.toc
	.text
	.globl	..ObjectStublessClient309
	.def	..ObjectStublessClient309;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient309:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient309_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 309
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient309_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient309
	.long	.LObjectStublessClient309_end
	.long	0
	.long	0
	.long	.LObjectStublessClient309_prolog
	.text
	.globl	ObjectStublessClient310
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient310:
	.long	..ObjectStublessClient310
	.long	.toc
	.text
	.globl	..ObjectStublessClient310
	.def	..ObjectStublessClient310;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient310:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient310_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 310
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient310_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient310
	.long	.LObjectStublessClient310_end
	.long	0
	.long	0
	.long	.LObjectStublessClient310_prolog
	.text
	.globl	ObjectStublessClient311
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient311:
	.long	..ObjectStublessClient311
	.long	.toc
	.text
	.globl	..ObjectStublessClient311
	.def	..ObjectStublessClient311;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient311:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient311_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 311
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient311_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient311
	.long	.LObjectStublessClient311_end
	.long	0
	.long	0
	.long	.LObjectStublessClient311_prolog
	.text
	.globl	ObjectStublessClient312
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient312:
	.long	..ObjectStublessClient312
	.long	.toc
	.text
	.globl	..ObjectStublessClient312
	.def	..ObjectStublessClient312;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient312:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient312_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 312
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient312_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient312
	.long	.LObjectStublessClient312_end
	.long	0
	.long	0
	.long	.LObjectStublessClient312_prolog
	.text
	.globl	ObjectStublessClient313
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient313:
	.long	..ObjectStublessClient313
	.long	.toc
	.text
	.globl	..ObjectStublessClient313
	.def	..ObjectStublessClient313;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient313:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient313_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 313
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient313_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient313
	.long	.LObjectStublessClient313_end
	.long	0
	.long	0
	.long	.LObjectStublessClient313_prolog
	.text
	.globl	ObjectStublessClient314
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient314:
	.long	..ObjectStublessClient314
	.long	.toc
	.text
	.globl	..ObjectStublessClient314
	.def	..ObjectStublessClient314;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient314:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient314_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 314
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient314_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient314
	.long	.LObjectStublessClient314_end
	.long	0
	.long	0
	.long	.LObjectStublessClient314_prolog
	.text
	.globl	ObjectStublessClient315
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient315:
	.long	..ObjectStublessClient315
	.long	.toc
	.text
	.globl	..ObjectStublessClient315
	.def	..ObjectStublessClient315;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient315:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient315_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 315
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient315_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient315
	.long	.LObjectStublessClient315_end
	.long	0
	.long	0
	.long	.LObjectStublessClient315_prolog
	.text
	.globl	ObjectStublessClient316
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient316:
	.long	..ObjectStublessClient316
	.long	.toc
	.text
	.globl	..ObjectStublessClient316
	.def	..ObjectStublessClient316;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient316:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient316_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 316
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient316_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient316
	.long	.LObjectStublessClient316_end
	.long	0
	.long	0
	.long	.LObjectStublessClient316_prolog
	.text
	.globl	ObjectStublessClient317
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient317:
	.long	..ObjectStublessClient317
	.long	.toc
	.text
	.globl	..ObjectStublessClient317
	.def	..ObjectStublessClient317;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient317:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient317_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 317
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient317_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient317
	.long	.LObjectStublessClient317_end
	.long	0
	.long	0
	.long	.LObjectStublessClient317_prolog
	.text
	.globl	ObjectStublessClient318
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient318:
	.long	..ObjectStublessClient318
	.long	.toc
	.text
	.globl	..ObjectStublessClient318
	.def	..ObjectStublessClient318;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient318:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient318_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 318
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient318_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient318
	.long	.LObjectStublessClient318_end
	.long	0
	.long	0
	.long	.LObjectStublessClient318_prolog
	.text
	.globl	ObjectStublessClient319
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient319:
	.long	..ObjectStublessClient319
	.long	.toc
	.text
	.globl	..ObjectStublessClient319
	.def	..ObjectStublessClient319;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient319:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient319_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 319
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient319_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient319
	.long	.LObjectStublessClient319_end
	.long	0
	.long	0
	.long	.LObjectStublessClient319_prolog
	.text
	.globl	ObjectStublessClient320
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient320:
	.long	..ObjectStublessClient320
	.long	.toc
	.text
	.globl	..ObjectStublessClient320
	.def	..ObjectStublessClient320;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient320:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient320_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 320
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient320_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient320
	.long	.LObjectStublessClient320_end
	.long	0
	.long	0
	.long	.LObjectStublessClient320_prolog
	.text
	.globl	ObjectStublessClient321
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient321:
	.long	..ObjectStublessClient321
	.long	.toc
	.text
	.globl	..ObjectStublessClient321
	.def	..ObjectStublessClient321;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient321:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient321_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 321
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient321_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient321
	.long	.LObjectStublessClient321_end
	.long	0
	.long	0
	.long	.LObjectStublessClient321_prolog
	.text
	.globl	ObjectStublessClient322
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient322:
	.long	..ObjectStublessClient322
	.long	.toc
	.text
	.globl	..ObjectStublessClient322
	.def	..ObjectStublessClient322;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient322:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient322_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 322
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient322_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient322
	.long	.LObjectStublessClient322_end
	.long	0
	.long	0
	.long	.LObjectStublessClient322_prolog
	.text
	.globl	ObjectStublessClient323
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient323:
	.long	..ObjectStublessClient323
	.long	.toc
	.text
	.globl	..ObjectStublessClient323
	.def	..ObjectStublessClient323;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient323:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient323_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 323
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient323_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient323
	.long	.LObjectStublessClient323_end
	.long	0
	.long	0
	.long	.LObjectStublessClient323_prolog
	.text
	.globl	ObjectStublessClient324
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient324:
	.long	..ObjectStublessClient324
	.long	.toc
	.text
	.globl	..ObjectStublessClient324
	.def	..ObjectStublessClient324;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient324:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient324_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 324
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient324_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient324
	.long	.LObjectStublessClient324_end
	.long	0
	.long	0
	.long	.LObjectStublessClient324_prolog
	.text
	.globl	ObjectStublessClient325
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient325:
	.long	..ObjectStublessClient325
	.long	.toc
	.text
	.globl	..ObjectStublessClient325
	.def	..ObjectStublessClient325;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient325:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient325_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 325
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient325_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient325
	.long	.LObjectStublessClient325_end
	.long	0
	.long	0
	.long	.LObjectStublessClient325_prolog
	.text
	.globl	ObjectStublessClient326
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient326:
	.long	..ObjectStublessClient326
	.long	.toc
	.text
	.globl	..ObjectStublessClient326
	.def	..ObjectStublessClient326;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient326:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient326_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 326
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient326_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient326
	.long	.LObjectStublessClient326_end
	.long	0
	.long	0
	.long	.LObjectStublessClient326_prolog
	.text
	.globl	ObjectStublessClient327
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient327:
	.long	..ObjectStublessClient327
	.long	.toc
	.text
	.globl	..ObjectStublessClient327
	.def	..ObjectStublessClient327;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient327:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient327_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 327
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient327_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient327
	.long	.LObjectStublessClient327_end
	.long	0
	.long	0
	.long	.LObjectStublessClient327_prolog
	.text
	.globl	ObjectStublessClient328
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient328:
	.long	..ObjectStublessClient328
	.long	.toc
	.text
	.globl	..ObjectStublessClient328
	.def	..ObjectStublessClient328;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient328:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient328_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 328
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient328_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient328
	.long	.LObjectStublessClient328_end
	.long	0
	.long	0
	.long	.LObjectStublessClient328_prolog
	.text
	.globl	ObjectStublessClient329
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient329:
	.long	..ObjectStublessClient329
	.long	.toc
	.text
	.globl	..ObjectStublessClient329
	.def	..ObjectStublessClient329;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient329:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient329_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 329
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient329_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient329
	.long	.LObjectStublessClient329_end
	.long	0
	.long	0
	.long	.LObjectStublessClient329_prolog
	.text
	.globl	ObjectStublessClient330
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient330:
	.long	..ObjectStublessClient330
	.long	.toc
	.text
	.globl	..ObjectStublessClient330
	.def	..ObjectStublessClient330;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient330:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient330_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 330
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient330_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient330
	.long	.LObjectStublessClient330_end
	.long	0
	.long	0
	.long	.LObjectStublessClient330_prolog
	.text
	.globl	ObjectStublessClient331
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient331:
	.long	..ObjectStublessClient331
	.long	.toc
	.text
	.globl	..ObjectStublessClient331
	.def	..ObjectStublessClient331;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient331:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient331_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 331
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient331_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient331
	.long	.LObjectStublessClient331_end
	.long	0
	.long	0
	.long	.LObjectStublessClient331_prolog
	.text
	.globl	ObjectStublessClient332
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient332:
	.long	..ObjectStublessClient332
	.long	.toc
	.text
	.globl	..ObjectStublessClient332
	.def	..ObjectStublessClient332;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient332:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient332_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 332
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient332_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient332
	.long	.LObjectStublessClient332_end
	.long	0
	.long	0
	.long	.LObjectStublessClient332_prolog
	.text
	.globl	ObjectStublessClient333
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient333:
	.long	..ObjectStublessClient333
	.long	.toc
	.text
	.globl	..ObjectStublessClient333
	.def	..ObjectStublessClient333;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient333:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient333_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 333
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient333_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient333
	.long	.LObjectStublessClient333_end
	.long	0
	.long	0
	.long	.LObjectStublessClient333_prolog
	.text
	.globl	ObjectStublessClient334
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient334:
	.long	..ObjectStublessClient334
	.long	.toc
	.text
	.globl	..ObjectStublessClient334
	.def	..ObjectStublessClient334;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient334:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient334_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 334
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient334_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient334
	.long	.LObjectStublessClient334_end
	.long	0
	.long	0
	.long	.LObjectStublessClient334_prolog
	.text
	.globl	ObjectStublessClient335
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient335:
	.long	..ObjectStublessClient335
	.long	.toc
	.text
	.globl	..ObjectStublessClient335
	.def	..ObjectStublessClient335;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient335:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient335_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 335
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient335_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient335
	.long	.LObjectStublessClient335_end
	.long	0
	.long	0
	.long	.LObjectStublessClient335_prolog
	.text
	.globl	ObjectStublessClient336
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient336:
	.long	..ObjectStublessClient336
	.long	.toc
	.text
	.globl	..ObjectStublessClient336
	.def	..ObjectStublessClient336;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient336:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient336_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 336
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient336_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient336
	.long	.LObjectStublessClient336_end
	.long	0
	.long	0
	.long	.LObjectStublessClient336_prolog
	.text
	.globl	ObjectStublessClient337
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient337:
	.long	..ObjectStublessClient337
	.long	.toc
	.text
	.globl	..ObjectStublessClient337
	.def	..ObjectStublessClient337;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient337:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient337_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 337
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient337_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient337
	.long	.LObjectStublessClient337_end
	.long	0
	.long	0
	.long	.LObjectStublessClient337_prolog
	.text
	.globl	ObjectStublessClient338
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient338:
	.long	..ObjectStublessClient338
	.long	.toc
	.text
	.globl	..ObjectStublessClient338
	.def	..ObjectStublessClient338;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient338:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient338_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 338
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient338_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient338
	.long	.LObjectStublessClient338_end
	.long	0
	.long	0
	.long	.LObjectStublessClient338_prolog
	.text
	.globl	ObjectStublessClient339
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient339:
	.long	..ObjectStublessClient339
	.long	.toc
	.text
	.globl	..ObjectStublessClient339
	.def	..ObjectStublessClient339;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient339:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient339_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 339
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient339_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient339
	.long	.LObjectStublessClient339_end
	.long	0
	.long	0
	.long	.LObjectStublessClient339_prolog
	.text
	.globl	ObjectStublessClient340
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient340:
	.long	..ObjectStublessClient340
	.long	.toc
	.text
	.globl	..ObjectStublessClient340
	.def	..ObjectStublessClient340;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient340:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient340_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 340
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient340_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient340
	.long	.LObjectStublessClient340_end
	.long	0
	.long	0
	.long	.LObjectStublessClient340_prolog
	.text
	.globl	ObjectStublessClient341
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient341:
	.long	..ObjectStublessClient341
	.long	.toc
	.text
	.globl	..ObjectStublessClient341
	.def	..ObjectStublessClient341;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient341:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient341_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 341
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient341_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient341
	.long	.LObjectStublessClient341_end
	.long	0
	.long	0
	.long	.LObjectStublessClient341_prolog
	.text
	.globl	ObjectStublessClient342
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient342:
	.long	..ObjectStublessClient342
	.long	.toc
	.text
	.globl	..ObjectStublessClient342
	.def	..ObjectStublessClient342;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient342:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient342_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 342
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient342_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient342
	.long	.LObjectStublessClient342_end
	.long	0
	.long	0
	.long	.LObjectStublessClient342_prolog
	.text
	.globl	ObjectStublessClient343
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient343:
	.long	..ObjectStublessClient343
	.long	.toc
	.text
	.globl	..ObjectStublessClient343
	.def	..ObjectStublessClient343;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient343:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient343_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 343
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient343_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient343
	.long	.LObjectStublessClient343_end
	.long	0
	.long	0
	.long	.LObjectStublessClient343_prolog
	.text
	.globl	ObjectStublessClient344
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient344:
	.long	..ObjectStublessClient344
	.long	.toc
	.text
	.globl	..ObjectStublessClient344
	.def	..ObjectStublessClient344;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient344:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient344_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 344
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient344_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient344
	.long	.LObjectStublessClient344_end
	.long	0
	.long	0
	.long	.LObjectStublessClient344_prolog
	.text
	.globl	ObjectStublessClient345
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient345:
	.long	..ObjectStublessClient345
	.long	.toc
	.text
	.globl	..ObjectStublessClient345
	.def	..ObjectStublessClient345;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient345:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient345_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 345
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient345_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient345
	.long	.LObjectStublessClient345_end
	.long	0
	.long	0
	.long	.LObjectStublessClient345_prolog
	.text
	.globl	ObjectStublessClient346
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient346:
	.long	..ObjectStublessClient346
	.long	.toc
	.text
	.globl	..ObjectStublessClient346
	.def	..ObjectStublessClient346;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient346:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient346_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 346
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient346_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient346
	.long	.LObjectStublessClient346_end
	.long	0
	.long	0
	.long	.LObjectStublessClient346_prolog
	.text
	.globl	ObjectStublessClient347
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient347:
	.long	..ObjectStublessClient347
	.long	.toc
	.text
	.globl	..ObjectStublessClient347
	.def	..ObjectStublessClient347;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient347:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient347_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 347
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient347_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient347
	.long	.LObjectStublessClient347_end
	.long	0
	.long	0
	.long	.LObjectStublessClient347_prolog
	.text
	.globl	ObjectStublessClient348
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient348:
	.long	..ObjectStublessClient348
	.long	.toc
	.text
	.globl	..ObjectStublessClient348
	.def	..ObjectStublessClient348;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient348:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient348_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 348
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient348_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient348
	.long	.LObjectStublessClient348_end
	.long	0
	.long	0
	.long	.LObjectStublessClient348_prolog
	.text
	.globl	ObjectStublessClient349
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient349:
	.long	..ObjectStublessClient349
	.long	.toc
	.text
	.globl	..ObjectStublessClient349
	.def	..ObjectStublessClient349;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient349:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient349_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 349
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient349_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient349
	.long	.LObjectStublessClient349_end
	.long	0
	.long	0
	.long	.LObjectStublessClient349_prolog
	.text
	.globl	ObjectStublessClient350
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient350:
	.long	..ObjectStublessClient350
	.long	.toc
	.text
	.globl	..ObjectStublessClient350
	.def	..ObjectStublessClient350;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient350:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient350_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 350
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient350_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient350
	.long	.LObjectStublessClient350_end
	.long	0
	.long	0
	.long	.LObjectStublessClient350_prolog
	.text
	.globl	ObjectStublessClient351
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient351:
	.long	..ObjectStublessClient351
	.long	.toc
	.text
	.globl	..ObjectStublessClient351
	.def	..ObjectStublessClient351;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient351:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient351_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 351
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient351_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient351
	.long	.LObjectStublessClient351_end
	.long	0
	.long	0
	.long	.LObjectStublessClient351_prolog
	.text
	.globl	ObjectStublessClient352
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient352:
	.long	..ObjectStublessClient352
	.long	.toc
	.text
	.globl	..ObjectStublessClient352
	.def	..ObjectStublessClient352;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient352:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient352_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 352
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient352_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient352
	.long	.LObjectStublessClient352_end
	.long	0
	.long	0
	.long	.LObjectStublessClient352_prolog
	.text
	.globl	ObjectStublessClient353
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient353:
	.long	..ObjectStublessClient353
	.long	.toc
	.text
	.globl	..ObjectStublessClient353
	.def	..ObjectStublessClient353;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient353:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient353_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 353
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient353_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient353
	.long	.LObjectStublessClient353_end
	.long	0
	.long	0
	.long	.LObjectStublessClient353_prolog
	.text
	.globl	ObjectStublessClient354
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient354:
	.long	..ObjectStublessClient354
	.long	.toc
	.text
	.globl	..ObjectStublessClient354
	.def	..ObjectStublessClient354;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient354:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient354_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 354
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient354_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient354
	.long	.LObjectStublessClient354_end
	.long	0
	.long	0
	.long	.LObjectStublessClient354_prolog
	.text
	.globl	ObjectStublessClient355
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient355:
	.long	..ObjectStublessClient355
	.long	.toc
	.text
	.globl	..ObjectStublessClient355
	.def	..ObjectStublessClient355;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient355:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient355_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 355
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient355_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient355
	.long	.LObjectStublessClient355_end
	.long	0
	.long	0
	.long	.LObjectStublessClient355_prolog
	.text
	.globl	ObjectStublessClient356
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient356:
	.long	..ObjectStublessClient356
	.long	.toc
	.text
	.globl	..ObjectStublessClient356
	.def	..ObjectStublessClient356;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient356:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient356_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 356
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient356_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient356
	.long	.LObjectStublessClient356_end
	.long	0
	.long	0
	.long	.LObjectStublessClient356_prolog
	.text
	.globl	ObjectStublessClient357
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient357:
	.long	..ObjectStublessClient357
	.long	.toc
	.text
	.globl	..ObjectStublessClient357
	.def	..ObjectStublessClient357;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient357:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient357_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 357
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient357_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient357
	.long	.LObjectStublessClient357_end
	.long	0
	.long	0
	.long	.LObjectStublessClient357_prolog
	.text
	.globl	ObjectStublessClient358
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient358:
	.long	..ObjectStublessClient358
	.long	.toc
	.text
	.globl	..ObjectStublessClient358
	.def	..ObjectStublessClient358;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient358:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient358_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 358
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient358_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient358
	.long	.LObjectStublessClient358_end
	.long	0
	.long	0
	.long	.LObjectStublessClient358_prolog
	.text
	.globl	ObjectStublessClient359
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient359:
	.long	..ObjectStublessClient359
	.long	.toc
	.text
	.globl	..ObjectStublessClient359
	.def	..ObjectStublessClient359;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient359:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient359_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 359
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient359_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient359
	.long	.LObjectStublessClient359_end
	.long	0
	.long	0
	.long	.LObjectStublessClient359_prolog
	.text
	.globl	ObjectStublessClient360
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient360:
	.long	..ObjectStublessClient360
	.long	.toc
	.text
	.globl	..ObjectStublessClient360
	.def	..ObjectStublessClient360;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient360:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient360_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 360
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient360_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient360
	.long	.LObjectStublessClient360_end
	.long	0
	.long	0
	.long	.LObjectStublessClient360_prolog
	.text
	.globl	ObjectStublessClient361
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient361:
	.long	..ObjectStublessClient361
	.long	.toc
	.text
	.globl	..ObjectStublessClient361
	.def	..ObjectStublessClient361;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient361:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient361_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 361
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient361_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient361
	.long	.LObjectStublessClient361_end
	.long	0
	.long	0
	.long	.LObjectStublessClient361_prolog
	.text
	.globl	ObjectStublessClient362
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient362:
	.long	..ObjectStublessClient362
	.long	.toc
	.text
	.globl	..ObjectStublessClient362
	.def	..ObjectStublessClient362;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient362:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient362_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 362
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient362_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient362
	.long	.LObjectStublessClient362_end
	.long	0
	.long	0
	.long	.LObjectStublessClient362_prolog
	.text
	.globl	ObjectStublessClient363
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient363:
	.long	..ObjectStublessClient363
	.long	.toc
	.text
	.globl	..ObjectStublessClient363
	.def	..ObjectStublessClient363;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient363:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient363_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 363
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient363_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient363
	.long	.LObjectStublessClient363_end
	.long	0
	.long	0
	.long	.LObjectStublessClient363_prolog
	.text
	.globl	ObjectStublessClient364
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient364:
	.long	..ObjectStublessClient364
	.long	.toc
	.text
	.globl	..ObjectStublessClient364
	.def	..ObjectStublessClient364;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient364:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient364_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 364
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient364_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient364
	.long	.LObjectStublessClient364_end
	.long	0
	.long	0
	.long	.LObjectStublessClient364_prolog
	.text
	.globl	ObjectStublessClient365
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient365:
	.long	..ObjectStublessClient365
	.long	.toc
	.text
	.globl	..ObjectStublessClient365
	.def	..ObjectStublessClient365;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient365:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient365_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 365
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient365_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient365
	.long	.LObjectStublessClient365_end
	.long	0
	.long	0
	.long	.LObjectStublessClient365_prolog
	.text
	.globl	ObjectStublessClient366
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient366:
	.long	..ObjectStublessClient366
	.long	.toc
	.text
	.globl	..ObjectStublessClient366
	.def	..ObjectStublessClient366;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient366:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient366_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 366
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient366_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient366
	.long	.LObjectStublessClient366_end
	.long	0
	.long	0
	.long	.LObjectStublessClient366_prolog
	.text
	.globl	ObjectStublessClient367
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient367:
	.long	..ObjectStublessClient367
	.long	.toc
	.text
	.globl	..ObjectStublessClient367
	.def	..ObjectStublessClient367;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient367:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient367_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 367
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient367_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient367
	.long	.LObjectStublessClient367_end
	.long	0
	.long	0
	.long	.LObjectStublessClient367_prolog
	.text
	.globl	ObjectStublessClient368
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient368:
	.long	..ObjectStublessClient368
	.long	.toc
	.text
	.globl	..ObjectStublessClient368
	.def	..ObjectStublessClient368;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient368:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient368_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 368
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient368_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient368
	.long	.LObjectStublessClient368_end
	.long	0
	.long	0
	.long	.LObjectStublessClient368_prolog
	.text
	.globl	ObjectStublessClient369
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient369:
	.long	..ObjectStublessClient369
	.long	.toc
	.text
	.globl	..ObjectStublessClient369
	.def	..ObjectStublessClient369;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient369:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient369_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 369
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient369_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient369
	.long	.LObjectStublessClient369_end
	.long	0
	.long	0
	.long	.LObjectStublessClient369_prolog
	.text
	.globl	ObjectStublessClient370
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient370:
	.long	..ObjectStublessClient370
	.long	.toc
	.text
	.globl	..ObjectStublessClient370
	.def	..ObjectStublessClient370;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient370:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient370_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 370
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient370_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient370
	.long	.LObjectStublessClient370_end
	.long	0
	.long	0
	.long	.LObjectStublessClient370_prolog
	.text
	.globl	ObjectStublessClient371
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient371:
	.long	..ObjectStublessClient371
	.long	.toc
	.text
	.globl	..ObjectStublessClient371
	.def	..ObjectStublessClient371;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient371:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient371_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 371
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient371_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient371
	.long	.LObjectStublessClient371_end
	.long	0
	.long	0
	.long	.LObjectStublessClient371_prolog
	.text
	.globl	ObjectStublessClient372
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient372:
	.long	..ObjectStublessClient372
	.long	.toc
	.text
	.globl	..ObjectStublessClient372
	.def	..ObjectStublessClient372;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient372:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient372_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 372
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient372_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient372
	.long	.LObjectStublessClient372_end
	.long	0
	.long	0
	.long	.LObjectStublessClient372_prolog
	.text
	.globl	ObjectStublessClient373
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient373:
	.long	..ObjectStublessClient373
	.long	.toc
	.text
	.globl	..ObjectStublessClient373
	.def	..ObjectStublessClient373;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient373:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient373_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 373
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient373_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient373
	.long	.LObjectStublessClient373_end
	.long	0
	.long	0
	.long	.LObjectStublessClient373_prolog
	.text
	.globl	ObjectStublessClient374
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient374:
	.long	..ObjectStublessClient374
	.long	.toc
	.text
	.globl	..ObjectStublessClient374
	.def	..ObjectStublessClient374;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient374:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient374_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 374
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient374_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient374
	.long	.LObjectStublessClient374_end
	.long	0
	.long	0
	.long	.LObjectStublessClient374_prolog
	.text
	.globl	ObjectStublessClient375
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient375:
	.long	..ObjectStublessClient375
	.long	.toc
	.text
	.globl	..ObjectStublessClient375
	.def	..ObjectStublessClient375;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient375:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient375_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 375
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient375_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient375
	.long	.LObjectStublessClient375_end
	.long	0
	.long	0
	.long	.LObjectStublessClient375_prolog
	.text
	.globl	ObjectStublessClient376
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient376:
	.long	..ObjectStublessClient376
	.long	.toc
	.text
	.globl	..ObjectStublessClient376
	.def	..ObjectStublessClient376;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient376:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient376_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 376
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient376_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient376
	.long	.LObjectStublessClient376_end
	.long	0
	.long	0
	.long	.LObjectStublessClient376_prolog
	.text
	.globl	ObjectStublessClient377
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient377:
	.long	..ObjectStublessClient377
	.long	.toc
	.text
	.globl	..ObjectStublessClient377
	.def	..ObjectStublessClient377;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient377:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient377_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 377
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient377_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient377
	.long	.LObjectStublessClient377_end
	.long	0
	.long	0
	.long	.LObjectStublessClient377_prolog
	.text
	.globl	ObjectStublessClient378
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient378:
	.long	..ObjectStublessClient378
	.long	.toc
	.text
	.globl	..ObjectStublessClient378
	.def	..ObjectStublessClient378;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient378:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient378_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 378
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient378_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient378
	.long	.LObjectStublessClient378_end
	.long	0
	.long	0
	.long	.LObjectStublessClient378_prolog
	.text
	.globl	ObjectStublessClient379
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient379:
	.long	..ObjectStublessClient379
	.long	.toc
	.text
	.globl	..ObjectStublessClient379
	.def	..ObjectStublessClient379;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient379:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient379_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 379
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient379_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient379
	.long	.LObjectStublessClient379_end
	.long	0
	.long	0
	.long	.LObjectStublessClient379_prolog
	.text
	.globl	ObjectStublessClient380
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient380:
	.long	..ObjectStublessClient380
	.long	.toc
	.text
	.globl	..ObjectStublessClient380
	.def	..ObjectStublessClient380;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient380:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient380_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 380
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient380_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient380
	.long	.LObjectStublessClient380_end
	.long	0
	.long	0
	.long	.LObjectStublessClient380_prolog
	.text
	.globl	ObjectStublessClient381
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient381:
	.long	..ObjectStublessClient381
	.long	.toc
	.text
	.globl	..ObjectStublessClient381
	.def	..ObjectStublessClient381;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient381:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient381_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 381
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient381_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient381
	.long	.LObjectStublessClient381_end
	.long	0
	.long	0
	.long	.LObjectStublessClient381_prolog
	.text
	.globl	ObjectStublessClient382
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient382:
	.long	..ObjectStublessClient382
	.long	.toc
	.text
	.globl	..ObjectStublessClient382
	.def	..ObjectStublessClient382;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient382:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient382_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 382
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient382_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient382
	.long	.LObjectStublessClient382_end
	.long	0
	.long	0
	.long	.LObjectStublessClient382_prolog
	.text
	.globl	ObjectStublessClient383
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient383:
	.long	..ObjectStublessClient383
	.long	.toc
	.text
	.globl	..ObjectStublessClient383
	.def	..ObjectStublessClient383;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient383:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient383_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 383
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient383_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient383
	.long	.LObjectStublessClient383_end
	.long	0
	.long	0
	.long	.LObjectStublessClient383_prolog
	.text
	.globl	ObjectStublessClient384
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient384:
	.long	..ObjectStublessClient384
	.long	.toc
	.text
	.globl	..ObjectStublessClient384
	.def	..ObjectStublessClient384;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient384:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient384_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 384
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient384_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient384
	.long	.LObjectStublessClient384_end
	.long	0
	.long	0
	.long	.LObjectStublessClient384_prolog
	.text
	.globl	ObjectStublessClient385
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient385:
	.long	..ObjectStublessClient385
	.long	.toc
	.text
	.globl	..ObjectStublessClient385
	.def	..ObjectStublessClient385;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient385:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient385_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 385
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient385_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient385
	.long	.LObjectStublessClient385_end
	.long	0
	.long	0
	.long	.LObjectStublessClient385_prolog
	.text
	.globl	ObjectStublessClient386
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient386:
	.long	..ObjectStublessClient386
	.long	.toc
	.text
	.globl	..ObjectStublessClient386
	.def	..ObjectStublessClient386;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient386:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient386_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 386
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient386_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient386
	.long	.LObjectStublessClient386_end
	.long	0
	.long	0
	.long	.LObjectStublessClient386_prolog
	.text
	.globl	ObjectStublessClient387
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient387:
	.long	..ObjectStublessClient387
	.long	.toc
	.text
	.globl	..ObjectStublessClient387
	.def	..ObjectStublessClient387;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient387:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient387_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 387
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient387_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient387
	.long	.LObjectStublessClient387_end
	.long	0
	.long	0
	.long	.LObjectStublessClient387_prolog
	.text
	.globl	ObjectStublessClient388
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient388:
	.long	..ObjectStublessClient388
	.long	.toc
	.text
	.globl	..ObjectStublessClient388
	.def	..ObjectStublessClient388;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient388:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient388_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 388
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient388_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient388
	.long	.LObjectStublessClient388_end
	.long	0
	.long	0
	.long	.LObjectStublessClient388_prolog
	.text
	.globl	ObjectStublessClient389
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient389:
	.long	..ObjectStublessClient389
	.long	.toc
	.text
	.globl	..ObjectStublessClient389
	.def	..ObjectStublessClient389;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient389:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient389_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 389
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient389_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient389
	.long	.LObjectStublessClient389_end
	.long	0
	.long	0
	.long	.LObjectStublessClient389_prolog
	.text
	.globl	ObjectStublessClient390
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient390:
	.long	..ObjectStublessClient390
	.long	.toc
	.text
	.globl	..ObjectStublessClient390
	.def	..ObjectStublessClient390;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient390:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient390_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 390
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient390_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient390
	.long	.LObjectStublessClient390_end
	.long	0
	.long	0
	.long	.LObjectStublessClient390_prolog
	.text
	.globl	ObjectStublessClient391
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient391:
	.long	..ObjectStublessClient391
	.long	.toc
	.text
	.globl	..ObjectStublessClient391
	.def	..ObjectStublessClient391;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient391:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient391_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 391
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient391_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient391
	.long	.LObjectStublessClient391_end
	.long	0
	.long	0
	.long	.LObjectStublessClient391_prolog
	.text
	.globl	ObjectStublessClient392
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient392:
	.long	..ObjectStublessClient392
	.long	.toc
	.text
	.globl	..ObjectStublessClient392
	.def	..ObjectStublessClient392;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient392:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient392_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 392
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient392_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient392
	.long	.LObjectStublessClient392_end
	.long	0
	.long	0
	.long	.LObjectStublessClient392_prolog
	.text
	.globl	ObjectStublessClient393
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient393:
	.long	..ObjectStublessClient393
	.long	.toc
	.text
	.globl	..ObjectStublessClient393
	.def	..ObjectStublessClient393;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient393:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient393_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 393
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient393_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient393
	.long	.LObjectStublessClient393_end
	.long	0
	.long	0
	.long	.LObjectStublessClient393_prolog
	.text
	.globl	ObjectStublessClient394
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient394:
	.long	..ObjectStublessClient394
	.long	.toc
	.text
	.globl	..ObjectStublessClient394
	.def	..ObjectStublessClient394;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient394:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient394_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 394
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient394_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient394
	.long	.LObjectStublessClient394_end
	.long	0
	.long	0
	.long	.LObjectStublessClient394_prolog
	.text
	.globl	ObjectStublessClient395
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient395:
	.long	..ObjectStublessClient395
	.long	.toc
	.text
	.globl	..ObjectStublessClient395
	.def	..ObjectStublessClient395;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient395:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient395_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 395
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient395_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient395
	.long	.LObjectStublessClient395_end
	.long	0
	.long	0
	.long	.LObjectStublessClient395_prolog
	.text
	.globl	ObjectStublessClient396
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient396:
	.long	..ObjectStublessClient396
	.long	.toc
	.text
	.globl	..ObjectStublessClient396
	.def	..ObjectStublessClient396;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient396:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient396_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 396
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient396_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient396
	.long	.LObjectStublessClient396_end
	.long	0
	.long	0
	.long	.LObjectStublessClient396_prolog
	.text
	.globl	ObjectStublessClient397
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient397:
	.long	..ObjectStublessClient397
	.long	.toc
	.text
	.globl	..ObjectStublessClient397
	.def	..ObjectStublessClient397;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient397:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient397_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 397
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient397_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient397
	.long	.LObjectStublessClient397_end
	.long	0
	.long	0
	.long	.LObjectStublessClient397_prolog
	.text
	.globl	ObjectStublessClient398
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient398:
	.long	..ObjectStublessClient398
	.long	.toc
	.text
	.globl	..ObjectStublessClient398
	.def	..ObjectStublessClient398;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient398:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient398_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 398
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient398_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient398
	.long	.LObjectStublessClient398_end
	.long	0
	.long	0
	.long	.LObjectStublessClient398_prolog
	.text
	.globl	ObjectStublessClient399
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient399:
	.long	..ObjectStublessClient399
	.long	.toc
	.text
	.globl	..ObjectStublessClient399
	.def	..ObjectStublessClient399;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient399:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient399_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 399
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient399_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient399
	.long	.LObjectStublessClient399_end
	.long	0
	.long	0
	.long	.LObjectStublessClient399_prolog
	.text
	.globl	ObjectStublessClient400
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient400:
	.long	..ObjectStublessClient400
	.long	.toc
	.text
	.globl	..ObjectStublessClient400
	.def	..ObjectStublessClient400;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient400:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient400_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 400
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient400_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient400
	.long	.LObjectStublessClient400_end
	.long	0
	.long	0
	.long	.LObjectStublessClient400_prolog
	.text
	.globl	ObjectStublessClient401
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient401:
	.long	..ObjectStublessClient401
	.long	.toc
	.text
	.globl	..ObjectStublessClient401
	.def	..ObjectStublessClient401;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient401:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient401_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 401
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient401_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient401
	.long	.LObjectStublessClient401_end
	.long	0
	.long	0
	.long	.LObjectStublessClient401_prolog
	.text
	.globl	ObjectStublessClient402
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient402:
	.long	..ObjectStublessClient402
	.long	.toc
	.text
	.globl	..ObjectStublessClient402
	.def	..ObjectStublessClient402;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient402:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient402_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 402
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient402_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient402
	.long	.LObjectStublessClient402_end
	.long	0
	.long	0
	.long	.LObjectStublessClient402_prolog
	.text
	.globl	ObjectStublessClient403
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient403:
	.long	..ObjectStublessClient403
	.long	.toc
	.text
	.globl	..ObjectStublessClient403
	.def	..ObjectStublessClient403;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient403:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient403_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 403
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient403_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient403
	.long	.LObjectStublessClient403_end
	.long	0
	.long	0
	.long	.LObjectStublessClient403_prolog
	.text
	.globl	ObjectStublessClient404
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient404:
	.long	..ObjectStublessClient404
	.long	.toc
	.text
	.globl	..ObjectStublessClient404
	.def	..ObjectStublessClient404;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient404:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient404_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 404
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient404_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient404
	.long	.LObjectStublessClient404_end
	.long	0
	.long	0
	.long	.LObjectStublessClient404_prolog
	.text
	.globl	ObjectStublessClient405
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient405:
	.long	..ObjectStublessClient405
	.long	.toc
	.text
	.globl	..ObjectStublessClient405
	.def	..ObjectStublessClient405;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient405:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient405_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 405
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient405_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient405
	.long	.LObjectStublessClient405_end
	.long	0
	.long	0
	.long	.LObjectStublessClient405_prolog
	.text
	.globl	ObjectStublessClient406
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient406:
	.long	..ObjectStublessClient406
	.long	.toc
	.text
	.globl	..ObjectStublessClient406
	.def	..ObjectStublessClient406;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient406:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient406_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 406
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient406_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient406
	.long	.LObjectStublessClient406_end
	.long	0
	.long	0
	.long	.LObjectStublessClient406_prolog
	.text
	.globl	ObjectStublessClient407
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient407:
	.long	..ObjectStublessClient407
	.long	.toc
	.text
	.globl	..ObjectStublessClient407
	.def	..ObjectStublessClient407;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient407:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient407_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 407
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient407_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient407
	.long	.LObjectStublessClient407_end
	.long	0
	.long	0
	.long	.LObjectStublessClient407_prolog
	.text
	.globl	ObjectStublessClient408
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient408:
	.long	..ObjectStublessClient408
	.long	.toc
	.text
	.globl	..ObjectStublessClient408
	.def	..ObjectStublessClient408;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient408:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient408_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 408
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient408_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient408
	.long	.LObjectStublessClient408_end
	.long	0
	.long	0
	.long	.LObjectStublessClient408_prolog
	.text
	.globl	ObjectStublessClient409
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient409:
	.long	..ObjectStublessClient409
	.long	.toc
	.text
	.globl	..ObjectStublessClient409
	.def	..ObjectStublessClient409;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient409:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient409_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 409
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient409_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient409
	.long	.LObjectStublessClient409_end
	.long	0
	.long	0
	.long	.LObjectStublessClient409_prolog
	.text
	.globl	ObjectStublessClient410
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient410:
	.long	..ObjectStublessClient410
	.long	.toc
	.text
	.globl	..ObjectStublessClient410
	.def	..ObjectStublessClient410;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient410:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient410_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 410
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient410_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient410
	.long	.LObjectStublessClient410_end
	.long	0
	.long	0
	.long	.LObjectStublessClient410_prolog
	.text
	.globl	ObjectStublessClient411
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient411:
	.long	..ObjectStublessClient411
	.long	.toc
	.text
	.globl	..ObjectStublessClient411
	.def	..ObjectStublessClient411;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient411:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient411_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 411
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient411_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient411
	.long	.LObjectStublessClient411_end
	.long	0
	.long	0
	.long	.LObjectStublessClient411_prolog
	.text
	.globl	ObjectStublessClient412
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient412:
	.long	..ObjectStublessClient412
	.long	.toc
	.text
	.globl	..ObjectStublessClient412
	.def	..ObjectStublessClient412;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient412:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient412_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 412
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient412_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient412
	.long	.LObjectStublessClient412_end
	.long	0
	.long	0
	.long	.LObjectStublessClient412_prolog
	.text
	.globl	ObjectStublessClient413
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient413:
	.long	..ObjectStublessClient413
	.long	.toc
	.text
	.globl	..ObjectStublessClient413
	.def	..ObjectStublessClient413;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient413:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient413_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 413
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient413_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient413
	.long	.LObjectStublessClient413_end
	.long	0
	.long	0
	.long	.LObjectStublessClient413_prolog
	.text
	.globl	ObjectStublessClient414
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient414:
	.long	..ObjectStublessClient414
	.long	.toc
	.text
	.globl	..ObjectStublessClient414
	.def	..ObjectStublessClient414;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient414:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient414_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 414
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient414_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient414
	.long	.LObjectStublessClient414_end
	.long	0
	.long	0
	.long	.LObjectStublessClient414_prolog
	.text
	.globl	ObjectStublessClient415
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient415:
	.long	..ObjectStublessClient415
	.long	.toc
	.text
	.globl	..ObjectStublessClient415
	.def	..ObjectStublessClient415;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient415:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient415_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 415
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient415_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient415
	.long	.LObjectStublessClient415_end
	.long	0
	.long	0
	.long	.LObjectStublessClient415_prolog
	.text
	.globl	ObjectStublessClient416
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient416:
	.long	..ObjectStublessClient416
	.long	.toc
	.text
	.globl	..ObjectStublessClient416
	.def	..ObjectStublessClient416;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient416:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient416_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 416
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient416_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient416
	.long	.LObjectStublessClient416_end
	.long	0
	.long	0
	.long	.LObjectStublessClient416_prolog
	.text
	.globl	ObjectStublessClient417
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient417:
	.long	..ObjectStublessClient417
	.long	.toc
	.text
	.globl	..ObjectStublessClient417
	.def	..ObjectStublessClient417;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient417:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient417_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 417
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient417_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient417
	.long	.LObjectStublessClient417_end
	.long	0
	.long	0
	.long	.LObjectStublessClient417_prolog
	.text
	.globl	ObjectStublessClient418
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient418:
	.long	..ObjectStublessClient418
	.long	.toc
	.text
	.globl	..ObjectStublessClient418
	.def	..ObjectStublessClient418;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient418:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient418_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 418
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient418_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient418
	.long	.LObjectStublessClient418_end
	.long	0
	.long	0
	.long	.LObjectStublessClient418_prolog
	.text
	.globl	ObjectStublessClient419
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient419:
	.long	..ObjectStublessClient419
	.long	.toc
	.text
	.globl	..ObjectStublessClient419
	.def	..ObjectStublessClient419;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient419:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient419_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 419
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient419_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient419
	.long	.LObjectStublessClient419_end
	.long	0
	.long	0
	.long	.LObjectStublessClient419_prolog
	.text
	.globl	ObjectStublessClient420
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient420:
	.long	..ObjectStublessClient420
	.long	.toc
	.text
	.globl	..ObjectStublessClient420
	.def	..ObjectStublessClient420;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient420:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient420_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 420
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient420_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient420
	.long	.LObjectStublessClient420_end
	.long	0
	.long	0
	.long	.LObjectStublessClient420_prolog
	.text
	.globl	ObjectStublessClient421
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient421:
	.long	..ObjectStublessClient421
	.long	.toc
	.text
	.globl	..ObjectStublessClient421
	.def	..ObjectStublessClient421;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient421:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient421_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 421
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient421_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient421
	.long	.LObjectStublessClient421_end
	.long	0
	.long	0
	.long	.LObjectStublessClient421_prolog
	.text
	.globl	ObjectStublessClient422
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient422:
	.long	..ObjectStublessClient422
	.long	.toc
	.text
	.globl	..ObjectStublessClient422
	.def	..ObjectStublessClient422;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient422:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient422_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 422
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient422_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient422
	.long	.LObjectStublessClient422_end
	.long	0
	.long	0
	.long	.LObjectStublessClient422_prolog
	.text
	.globl	ObjectStublessClient423
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient423:
	.long	..ObjectStublessClient423
	.long	.toc
	.text
	.globl	..ObjectStublessClient423
	.def	..ObjectStublessClient423;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient423:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient423_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 423
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient423_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient423
	.long	.LObjectStublessClient423_end
	.long	0
	.long	0
	.long	.LObjectStublessClient423_prolog
	.text
	.globl	ObjectStublessClient424
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient424:
	.long	..ObjectStublessClient424
	.long	.toc
	.text
	.globl	..ObjectStublessClient424
	.def	..ObjectStublessClient424;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient424:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient424_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 424
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient424_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient424
	.long	.LObjectStublessClient424_end
	.long	0
	.long	0
	.long	.LObjectStublessClient424_prolog
	.text
	.globl	ObjectStublessClient425
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient425:
	.long	..ObjectStublessClient425
	.long	.toc
	.text
	.globl	..ObjectStublessClient425
	.def	..ObjectStublessClient425;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient425:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient425_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 425
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient425_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient425
	.long	.LObjectStublessClient425_end
	.long	0
	.long	0
	.long	.LObjectStublessClient425_prolog
	.text
	.globl	ObjectStublessClient426
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient426:
	.long	..ObjectStublessClient426
	.long	.toc
	.text
	.globl	..ObjectStublessClient426
	.def	..ObjectStublessClient426;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient426:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient426_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 426
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient426_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient426
	.long	.LObjectStublessClient426_end
	.long	0
	.long	0
	.long	.LObjectStublessClient426_prolog
	.text
	.globl	ObjectStublessClient427
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient427:
	.long	..ObjectStublessClient427
	.long	.toc
	.text
	.globl	..ObjectStublessClient427
	.def	..ObjectStublessClient427;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient427:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient427_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 427
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient427_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient427
	.long	.LObjectStublessClient427_end
	.long	0
	.long	0
	.long	.LObjectStublessClient427_prolog
	.text
	.globl	ObjectStublessClient428
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient428:
	.long	..ObjectStublessClient428
	.long	.toc
	.text
	.globl	..ObjectStublessClient428
	.def	..ObjectStublessClient428;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient428:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient428_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 428
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient428_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient428
	.long	.LObjectStublessClient428_end
	.long	0
	.long	0
	.long	.LObjectStublessClient428_prolog
	.text
	.globl	ObjectStublessClient429
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient429:
	.long	..ObjectStublessClient429
	.long	.toc
	.text
	.globl	..ObjectStublessClient429
	.def	..ObjectStublessClient429;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient429:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient429_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 429
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient429_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient429
	.long	.LObjectStublessClient429_end
	.long	0
	.long	0
	.long	.LObjectStublessClient429_prolog
	.text
	.globl	ObjectStublessClient430
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient430:
	.long	..ObjectStublessClient430
	.long	.toc
	.text
	.globl	..ObjectStublessClient430
	.def	..ObjectStublessClient430;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient430:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient430_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 430
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient430_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient430
	.long	.LObjectStublessClient430_end
	.long	0
	.long	0
	.long	.LObjectStublessClient430_prolog
	.text
	.globl	ObjectStublessClient431
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient431:
	.long	..ObjectStublessClient431
	.long	.toc
	.text
	.globl	..ObjectStublessClient431
	.def	..ObjectStublessClient431;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient431:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient431_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 431
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient431_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient431
	.long	.LObjectStublessClient431_end
	.long	0
	.long	0
	.long	.LObjectStublessClient431_prolog
	.text
	.globl	ObjectStublessClient432
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient432:
	.long	..ObjectStublessClient432
	.long	.toc
	.text
	.globl	..ObjectStublessClient432
	.def	..ObjectStublessClient432;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient432:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient432_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 432
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient432_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient432
	.long	.LObjectStublessClient432_end
	.long	0
	.long	0
	.long	.LObjectStublessClient432_prolog
	.text
	.globl	ObjectStublessClient433
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient433:
	.long	..ObjectStublessClient433
	.long	.toc
	.text
	.globl	..ObjectStublessClient433
	.def	..ObjectStublessClient433;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient433:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient433_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 433
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient433_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient433
	.long	.LObjectStublessClient433_end
	.long	0
	.long	0
	.long	.LObjectStublessClient433_prolog
	.text
	.globl	ObjectStublessClient434
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient434:
	.long	..ObjectStublessClient434
	.long	.toc
	.text
	.globl	..ObjectStublessClient434
	.def	..ObjectStublessClient434;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient434:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient434_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 434
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient434_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient434
	.long	.LObjectStublessClient434_end
	.long	0
	.long	0
	.long	.LObjectStublessClient434_prolog
	.text
	.globl	ObjectStublessClient435
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient435:
	.long	..ObjectStublessClient435
	.long	.toc
	.text
	.globl	..ObjectStublessClient435
	.def	..ObjectStublessClient435;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient435:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient435_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 435
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient435_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient435
	.long	.LObjectStublessClient435_end
	.long	0
	.long	0
	.long	.LObjectStublessClient435_prolog
	.text
	.globl	ObjectStublessClient436
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient436:
	.long	..ObjectStublessClient436
	.long	.toc
	.text
	.globl	..ObjectStublessClient436
	.def	..ObjectStublessClient436;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient436:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient436_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 436
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient436_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient436
	.long	.LObjectStublessClient436_end
	.long	0
	.long	0
	.long	.LObjectStublessClient436_prolog
	.text
	.globl	ObjectStublessClient437
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient437:
	.long	..ObjectStublessClient437
	.long	.toc
	.text
	.globl	..ObjectStublessClient437
	.def	..ObjectStublessClient437;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient437:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient437_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 437
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient437_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient437
	.long	.LObjectStublessClient437_end
	.long	0
	.long	0
	.long	.LObjectStublessClient437_prolog
	.text
	.globl	ObjectStublessClient438
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient438:
	.long	..ObjectStublessClient438
	.long	.toc
	.text
	.globl	..ObjectStublessClient438
	.def	..ObjectStublessClient438;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient438:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient438_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 438
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient438_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient438
	.long	.LObjectStublessClient438_end
	.long	0
	.long	0
	.long	.LObjectStublessClient438_prolog
	.text
	.globl	ObjectStublessClient439
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient439:
	.long	..ObjectStublessClient439
	.long	.toc
	.text
	.globl	..ObjectStublessClient439
	.def	..ObjectStublessClient439;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient439:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient439_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 439
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient439_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient439
	.long	.LObjectStublessClient439_end
	.long	0
	.long	0
	.long	.LObjectStublessClient439_prolog
	.text
	.globl	ObjectStublessClient440
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient440:
	.long	..ObjectStublessClient440
	.long	.toc
	.text
	.globl	..ObjectStublessClient440
	.def	..ObjectStublessClient440;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient440:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient440_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 440
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient440_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient440
	.long	.LObjectStublessClient440_end
	.long	0
	.long	0
	.long	.LObjectStublessClient440_prolog
	.text
	.globl	ObjectStublessClient441
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient441:
	.long	..ObjectStublessClient441
	.long	.toc
	.text
	.globl	..ObjectStublessClient441
	.def	..ObjectStublessClient441;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient441:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient441_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 441
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient441_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient441
	.long	.LObjectStublessClient441_end
	.long	0
	.long	0
	.long	.LObjectStublessClient441_prolog
	.text
	.globl	ObjectStublessClient442
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient442:
	.long	..ObjectStublessClient442
	.long	.toc
	.text
	.globl	..ObjectStublessClient442
	.def	..ObjectStublessClient442;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient442:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient442_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 442
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient442_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient442
	.long	.LObjectStublessClient442_end
	.long	0
	.long	0
	.long	.LObjectStublessClient442_prolog
	.text
	.globl	ObjectStublessClient443
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient443:
	.long	..ObjectStublessClient443
	.long	.toc
	.text
	.globl	..ObjectStublessClient443
	.def	..ObjectStublessClient443;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient443:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient443_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 443
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient443_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient443
	.long	.LObjectStublessClient443_end
	.long	0
	.long	0
	.long	.LObjectStublessClient443_prolog
	.text
	.globl	ObjectStublessClient444
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient444:
	.long	..ObjectStublessClient444
	.long	.toc
	.text
	.globl	..ObjectStublessClient444
	.def	..ObjectStublessClient444;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient444:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient444_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 444
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient444_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient444
	.long	.LObjectStublessClient444_end
	.long	0
	.long	0
	.long	.LObjectStublessClient444_prolog
	.text
	.globl	ObjectStublessClient445
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient445:
	.long	..ObjectStublessClient445
	.long	.toc
	.text
	.globl	..ObjectStublessClient445
	.def	..ObjectStublessClient445;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient445:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient445_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 445
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient445_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient445
	.long	.LObjectStublessClient445_end
	.long	0
	.long	0
	.long	.LObjectStublessClient445_prolog
	.text
	.globl	ObjectStublessClient446
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient446:
	.long	..ObjectStublessClient446
	.long	.toc
	.text
	.globl	..ObjectStublessClient446
	.def	..ObjectStublessClient446;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient446:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient446_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 446
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient446_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient446
	.long	.LObjectStublessClient446_end
	.long	0
	.long	0
	.long	.LObjectStublessClient446_prolog
	.text
	.globl	ObjectStublessClient447
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient447:
	.long	..ObjectStublessClient447
	.long	.toc
	.text
	.globl	..ObjectStublessClient447
	.def	..ObjectStublessClient447;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient447:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient447_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 447
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient447_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient447
	.long	.LObjectStublessClient447_end
	.long	0
	.long	0
	.long	.LObjectStublessClient447_prolog
	.text
	.globl	ObjectStublessClient448
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient448:
	.long	..ObjectStublessClient448
	.long	.toc
	.text
	.globl	..ObjectStublessClient448
	.def	..ObjectStublessClient448;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient448:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient448_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 448
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient448_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient448
	.long	.LObjectStublessClient448_end
	.long	0
	.long	0
	.long	.LObjectStublessClient448_prolog
	.text
	.globl	ObjectStublessClient449
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient449:
	.long	..ObjectStublessClient449
	.long	.toc
	.text
	.globl	..ObjectStublessClient449
	.def	..ObjectStublessClient449;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient449:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient449_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 449
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient449_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient449
	.long	.LObjectStublessClient449_end
	.long	0
	.long	0
	.long	.LObjectStublessClient449_prolog
	.text
	.globl	ObjectStublessClient450
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient450:
	.long	..ObjectStublessClient450
	.long	.toc
	.text
	.globl	..ObjectStublessClient450
	.def	..ObjectStublessClient450;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient450:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient450_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 450
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient450_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient450
	.long	.LObjectStublessClient450_end
	.long	0
	.long	0
	.long	.LObjectStublessClient450_prolog
	.text
	.globl	ObjectStublessClient451
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient451:
	.long	..ObjectStublessClient451
	.long	.toc
	.text
	.globl	..ObjectStublessClient451
	.def	..ObjectStublessClient451;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient451:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient451_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 451
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient451_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient451
	.long	.LObjectStublessClient451_end
	.long	0
	.long	0
	.long	.LObjectStublessClient451_prolog
	.text
	.globl	ObjectStublessClient452
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient452:
	.long	..ObjectStublessClient452
	.long	.toc
	.text
	.globl	..ObjectStublessClient452
	.def	..ObjectStublessClient452;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient452:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient452_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 452
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient452_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient452
	.long	.LObjectStublessClient452_end
	.long	0
	.long	0
	.long	.LObjectStublessClient452_prolog
	.text
	.globl	ObjectStublessClient453
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient453:
	.long	..ObjectStublessClient453
	.long	.toc
	.text
	.globl	..ObjectStublessClient453
	.def	..ObjectStublessClient453;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient453:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient453_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 453
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient453_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient453
	.long	.LObjectStublessClient453_end
	.long	0
	.long	0
	.long	.LObjectStublessClient453_prolog
	.text
	.globl	ObjectStublessClient454
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient454:
	.long	..ObjectStublessClient454
	.long	.toc
	.text
	.globl	..ObjectStublessClient454
	.def	..ObjectStublessClient454;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient454:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient454_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 454
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient454_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient454
	.long	.LObjectStublessClient454_end
	.long	0
	.long	0
	.long	.LObjectStublessClient454_prolog
	.text
	.globl	ObjectStublessClient455
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient455:
	.long	..ObjectStublessClient455
	.long	.toc
	.text
	.globl	..ObjectStublessClient455
	.def	..ObjectStublessClient455;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient455:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient455_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 455
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient455_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient455
	.long	.LObjectStublessClient455_end
	.long	0
	.long	0
	.long	.LObjectStublessClient455_prolog
	.text
	.globl	ObjectStublessClient456
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient456:
	.long	..ObjectStublessClient456
	.long	.toc
	.text
	.globl	..ObjectStublessClient456
	.def	..ObjectStublessClient456;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient456:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient456_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 456
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient456_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient456
	.long	.LObjectStublessClient456_end
	.long	0
	.long	0
	.long	.LObjectStublessClient456_prolog
	.text
	.globl	ObjectStublessClient457
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient457:
	.long	..ObjectStublessClient457
	.long	.toc
	.text
	.globl	..ObjectStublessClient457
	.def	..ObjectStublessClient457;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient457:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient457_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 457
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient457_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient457
	.long	.LObjectStublessClient457_end
	.long	0
	.long	0
	.long	.LObjectStublessClient457_prolog
	.text
	.globl	ObjectStublessClient458
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient458:
	.long	..ObjectStublessClient458
	.long	.toc
	.text
	.globl	..ObjectStublessClient458
	.def	..ObjectStublessClient458;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient458:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient458_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 458
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient458_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient458
	.long	.LObjectStublessClient458_end
	.long	0
	.long	0
	.long	.LObjectStublessClient458_prolog
	.text
	.globl	ObjectStublessClient459
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient459:
	.long	..ObjectStublessClient459
	.long	.toc
	.text
	.globl	..ObjectStublessClient459
	.def	..ObjectStublessClient459;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient459:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient459_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 459
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient459_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient459
	.long	.LObjectStublessClient459_end
	.long	0
	.long	0
	.long	.LObjectStublessClient459_prolog
	.text
	.globl	ObjectStublessClient460
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient460:
	.long	..ObjectStublessClient460
	.long	.toc
	.text
	.globl	..ObjectStublessClient460
	.def	..ObjectStublessClient460;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient460:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient460_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 460
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient460_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient460
	.long	.LObjectStublessClient460_end
	.long	0
	.long	0
	.long	.LObjectStublessClient460_prolog
	.text
	.globl	ObjectStublessClient461
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient461:
	.long	..ObjectStublessClient461
	.long	.toc
	.text
	.globl	..ObjectStublessClient461
	.def	..ObjectStublessClient461;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient461:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient461_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 461
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient461_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient461
	.long	.LObjectStublessClient461_end
	.long	0
	.long	0
	.long	.LObjectStublessClient461_prolog
	.text
	.globl	ObjectStublessClient462
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient462:
	.long	..ObjectStublessClient462
	.long	.toc
	.text
	.globl	..ObjectStublessClient462
	.def	..ObjectStublessClient462;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient462:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient462_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 462
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient462_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient462
	.long	.LObjectStublessClient462_end
	.long	0
	.long	0
	.long	.LObjectStublessClient462_prolog
	.text
	.globl	ObjectStublessClient463
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient463:
	.long	..ObjectStublessClient463
	.long	.toc
	.text
	.globl	..ObjectStublessClient463
	.def	..ObjectStublessClient463;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient463:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient463_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 463
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient463_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient463
	.long	.LObjectStublessClient463_end
	.long	0
	.long	0
	.long	.LObjectStublessClient463_prolog
	.text
	.globl	ObjectStublessClient464
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient464:
	.long	..ObjectStublessClient464
	.long	.toc
	.text
	.globl	..ObjectStublessClient464
	.def	..ObjectStublessClient464;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient464:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient464_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 464
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient464_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient464
	.long	.LObjectStublessClient464_end
	.long	0
	.long	0
	.long	.LObjectStublessClient464_prolog
	.text
	.globl	ObjectStublessClient465
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient465:
	.long	..ObjectStublessClient465
	.long	.toc
	.text
	.globl	..ObjectStublessClient465
	.def	..ObjectStublessClient465;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient465:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient465_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 465
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient465_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient465
	.long	.LObjectStublessClient465_end
	.long	0
	.long	0
	.long	.LObjectStublessClient465_prolog
	.text
	.globl	ObjectStublessClient466
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient466:
	.long	..ObjectStublessClient466
	.long	.toc
	.text
	.globl	..ObjectStublessClient466
	.def	..ObjectStublessClient466;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient466:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient466_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 466
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient466_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient466
	.long	.LObjectStublessClient466_end
	.long	0
	.long	0
	.long	.LObjectStublessClient466_prolog
	.text
	.globl	ObjectStublessClient467
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient467:
	.long	..ObjectStublessClient467
	.long	.toc
	.text
	.globl	..ObjectStublessClient467
	.def	..ObjectStublessClient467;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient467:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient467_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 467
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient467_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient467
	.long	.LObjectStublessClient467_end
	.long	0
	.long	0
	.long	.LObjectStublessClient467_prolog
	.text
	.globl	ObjectStublessClient468
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient468:
	.long	..ObjectStublessClient468
	.long	.toc
	.text
	.globl	..ObjectStublessClient468
	.def	..ObjectStublessClient468;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient468:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient468_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 468
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient468_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient468
	.long	.LObjectStublessClient468_end
	.long	0
	.long	0
	.long	.LObjectStublessClient468_prolog
	.text
	.globl	ObjectStublessClient469
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient469:
	.long	..ObjectStublessClient469
	.long	.toc
	.text
	.globl	..ObjectStublessClient469
	.def	..ObjectStublessClient469;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient469:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient469_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 469
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient469_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient469
	.long	.LObjectStublessClient469_end
	.long	0
	.long	0
	.long	.LObjectStublessClient469_prolog
	.text
	.globl	ObjectStublessClient470
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient470:
	.long	..ObjectStublessClient470
	.long	.toc
	.text
	.globl	..ObjectStublessClient470
	.def	..ObjectStublessClient470;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient470:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient470_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 470
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient470_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient470
	.long	.LObjectStublessClient470_end
	.long	0
	.long	0
	.long	.LObjectStublessClient470_prolog
	.text
	.globl	ObjectStublessClient471
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient471:
	.long	..ObjectStublessClient471
	.long	.toc
	.text
	.globl	..ObjectStublessClient471
	.def	..ObjectStublessClient471;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient471:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient471_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 471
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient471_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient471
	.long	.LObjectStublessClient471_end
	.long	0
	.long	0
	.long	.LObjectStublessClient471_prolog
	.text
	.globl	ObjectStublessClient472
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient472:
	.long	..ObjectStublessClient472
	.long	.toc
	.text
	.globl	..ObjectStublessClient472
	.def	..ObjectStublessClient472;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient472:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient472_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 472
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient472_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient472
	.long	.LObjectStublessClient472_end
	.long	0
	.long	0
	.long	.LObjectStublessClient472_prolog
	.text
	.globl	ObjectStublessClient473
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient473:
	.long	..ObjectStublessClient473
	.long	.toc
	.text
	.globl	..ObjectStublessClient473
	.def	..ObjectStublessClient473;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient473:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient473_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 473
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient473_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient473
	.long	.LObjectStublessClient473_end
	.long	0
	.long	0
	.long	.LObjectStublessClient473_prolog
	.text
	.globl	ObjectStublessClient474
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient474:
	.long	..ObjectStublessClient474
	.long	.toc
	.text
	.globl	..ObjectStublessClient474
	.def	..ObjectStublessClient474;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient474:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient474_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 474
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient474_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient474
	.long	.LObjectStublessClient474_end
	.long	0
	.long	0
	.long	.LObjectStublessClient474_prolog
	.text
	.globl	ObjectStublessClient475
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient475:
	.long	..ObjectStublessClient475
	.long	.toc
	.text
	.globl	..ObjectStublessClient475
	.def	..ObjectStublessClient475;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient475:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient475_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 475
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient475_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient475
	.long	.LObjectStublessClient475_end
	.long	0
	.long	0
	.long	.LObjectStublessClient475_prolog
	.text
	.globl	ObjectStublessClient476
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient476:
	.long	..ObjectStublessClient476
	.long	.toc
	.text
	.globl	..ObjectStublessClient476
	.def	..ObjectStublessClient476;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient476:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient476_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 476
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient476_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient476
	.long	.LObjectStublessClient476_end
	.long	0
	.long	0
	.long	.LObjectStublessClient476_prolog
	.text
	.globl	ObjectStublessClient477
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient477:
	.long	..ObjectStublessClient477
	.long	.toc
	.text
	.globl	..ObjectStublessClient477
	.def	..ObjectStublessClient477;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient477:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient477_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 477
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient477_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient477
	.long	.LObjectStublessClient477_end
	.long	0
	.long	0
	.long	.LObjectStublessClient477_prolog
	.text
	.globl	ObjectStublessClient478
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient478:
	.long	..ObjectStublessClient478
	.long	.toc
	.text
	.globl	..ObjectStublessClient478
	.def	..ObjectStublessClient478;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient478:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient478_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 478
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient478_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient478
	.long	.LObjectStublessClient478_end
	.long	0
	.long	0
	.long	.LObjectStublessClient478_prolog
	.text
	.globl	ObjectStublessClient479
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient479:
	.long	..ObjectStublessClient479
	.long	.toc
	.text
	.globl	..ObjectStublessClient479
	.def	..ObjectStublessClient479;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient479:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient479_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 479
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient479_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient479
	.long	.LObjectStublessClient479_end
	.long	0
	.long	0
	.long	.LObjectStublessClient479_prolog
	.text
	.globl	ObjectStublessClient480
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient480:
	.long	..ObjectStublessClient480
	.long	.toc
	.text
	.globl	..ObjectStublessClient480
	.def	..ObjectStublessClient480;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient480:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient480_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 480
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient480_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient480
	.long	.LObjectStublessClient480_end
	.long	0
	.long	0
	.long	.LObjectStublessClient480_prolog
	.text
	.globl	ObjectStublessClient481
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient481:
	.long	..ObjectStublessClient481
	.long	.toc
	.text
	.globl	..ObjectStublessClient481
	.def	..ObjectStublessClient481;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient481:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient481_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 481
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient481_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient481
	.long	.LObjectStublessClient481_end
	.long	0
	.long	0
	.long	.LObjectStublessClient481_prolog
	.text
	.globl	ObjectStublessClient482
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient482:
	.long	..ObjectStublessClient482
	.long	.toc
	.text
	.globl	..ObjectStublessClient482
	.def	..ObjectStublessClient482;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient482:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient482_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 482
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient482_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient482
	.long	.LObjectStublessClient482_end
	.long	0
	.long	0
	.long	.LObjectStublessClient482_prolog
	.text
	.globl	ObjectStublessClient483
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient483:
	.long	..ObjectStublessClient483
	.long	.toc
	.text
	.globl	..ObjectStublessClient483
	.def	..ObjectStublessClient483;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient483:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient483_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 483
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient483_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient483
	.long	.LObjectStublessClient483_end
	.long	0
	.long	0
	.long	.LObjectStublessClient483_prolog
	.text
	.globl	ObjectStublessClient484
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient484:
	.long	..ObjectStublessClient484
	.long	.toc
	.text
	.globl	..ObjectStublessClient484
	.def	..ObjectStublessClient484;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient484:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient484_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 484
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient484_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient484
	.long	.LObjectStublessClient484_end
	.long	0
	.long	0
	.long	.LObjectStublessClient484_prolog
	.text
	.globl	ObjectStublessClient485
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient485:
	.long	..ObjectStublessClient485
	.long	.toc
	.text
	.globl	..ObjectStublessClient485
	.def	..ObjectStublessClient485;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient485:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient485_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 485
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient485_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient485
	.long	.LObjectStublessClient485_end
	.long	0
	.long	0
	.long	.LObjectStublessClient485_prolog
	.text
	.globl	ObjectStublessClient486
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient486:
	.long	..ObjectStublessClient486
	.long	.toc
	.text
	.globl	..ObjectStublessClient486
	.def	..ObjectStublessClient486;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient486:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient486_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 486
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient486_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient486
	.long	.LObjectStublessClient486_end
	.long	0
	.long	0
	.long	.LObjectStublessClient486_prolog
	.text
	.globl	ObjectStublessClient487
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient487:
	.long	..ObjectStublessClient487
	.long	.toc
	.text
	.globl	..ObjectStublessClient487
	.def	..ObjectStublessClient487;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient487:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient487_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 487
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient487_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient487
	.long	.LObjectStublessClient487_end
	.long	0
	.long	0
	.long	.LObjectStublessClient487_prolog
	.text
	.globl	ObjectStublessClient488
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient488:
	.long	..ObjectStublessClient488
	.long	.toc
	.text
	.globl	..ObjectStublessClient488
	.def	..ObjectStublessClient488;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient488:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient488_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 488
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient488_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient488
	.long	.LObjectStublessClient488_end
	.long	0
	.long	0
	.long	.LObjectStublessClient488_prolog
	.text
	.globl	ObjectStublessClient489
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient489:
	.long	..ObjectStublessClient489
	.long	.toc
	.text
	.globl	..ObjectStublessClient489
	.def	..ObjectStublessClient489;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient489:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient489_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 489
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient489_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient489
	.long	.LObjectStublessClient489_end
	.long	0
	.long	0
	.long	.LObjectStublessClient489_prolog
	.text
	.globl	ObjectStublessClient490
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient490:
	.long	..ObjectStublessClient490
	.long	.toc
	.text
	.globl	..ObjectStublessClient490
	.def	..ObjectStublessClient490;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient490:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient490_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 490
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient490_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient490
	.long	.LObjectStublessClient490_end
	.long	0
	.long	0
	.long	.LObjectStublessClient490_prolog
	.text
	.globl	ObjectStublessClient491
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient491:
	.long	..ObjectStublessClient491
	.long	.toc
	.text
	.globl	..ObjectStublessClient491
	.def	..ObjectStublessClient491;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient491:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient491_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 491
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient491_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient491
	.long	.LObjectStublessClient491_end
	.long	0
	.long	0
	.long	.LObjectStublessClient491_prolog
	.text
	.globl	ObjectStublessClient492
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient492:
	.long	..ObjectStublessClient492
	.long	.toc
	.text
	.globl	..ObjectStublessClient492
	.def	..ObjectStublessClient492;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient492:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient492_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 492
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient492_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient492
	.long	.LObjectStublessClient492_end
	.long	0
	.long	0
	.long	.LObjectStublessClient492_prolog
	.text
	.globl	ObjectStublessClient493
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient493:
	.long	..ObjectStublessClient493
	.long	.toc
	.text
	.globl	..ObjectStublessClient493
	.def	..ObjectStublessClient493;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient493:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient493_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 493
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient493_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient493
	.long	.LObjectStublessClient493_end
	.long	0
	.long	0
	.long	.LObjectStublessClient493_prolog
	.text
	.globl	ObjectStublessClient494
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient494:
	.long	..ObjectStublessClient494
	.long	.toc
	.text
	.globl	..ObjectStublessClient494
	.def	..ObjectStublessClient494;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient494:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient494_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 494
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient494_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient494
	.long	.LObjectStublessClient494_end
	.long	0
	.long	0
	.long	.LObjectStublessClient494_prolog
	.text
	.globl	ObjectStublessClient495
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient495:
	.long	..ObjectStublessClient495
	.long	.toc
	.text
	.globl	..ObjectStublessClient495
	.def	..ObjectStublessClient495;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient495:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient495_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 495
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient495_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient495
	.long	.LObjectStublessClient495_end
	.long	0
	.long	0
	.long	.LObjectStublessClient495_prolog
	.text
	.globl	ObjectStublessClient496
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient496:
	.long	..ObjectStublessClient496
	.long	.toc
	.text
	.globl	..ObjectStublessClient496
	.def	..ObjectStublessClient496;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient496:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient496_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 496
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient496_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient496
	.long	.LObjectStublessClient496_end
	.long	0
	.long	0
	.long	.LObjectStublessClient496_prolog
	.text
	.globl	ObjectStublessClient497
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient497:
	.long	..ObjectStublessClient497
	.long	.toc
	.text
	.globl	..ObjectStublessClient497
	.def	..ObjectStublessClient497;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient497:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient497_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 497
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient497_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient497
	.long	.LObjectStublessClient497_end
	.long	0
	.long	0
	.long	.LObjectStublessClient497_prolog
	.text
	.globl	ObjectStublessClient498
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient498:
	.long	..ObjectStublessClient498
	.long	.toc
	.text
	.globl	..ObjectStublessClient498
	.def	..ObjectStublessClient498;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient498:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient498_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 498
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient498_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient498
	.long	.LObjectStublessClient498_end
	.long	0
	.long	0
	.long	.LObjectStublessClient498_prolog
	.text
	.globl	ObjectStublessClient499
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient499:
	.long	..ObjectStublessClient499
	.long	.toc
	.text
	.globl	..ObjectStublessClient499
	.def	..ObjectStublessClient499;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient499:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient499_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 499
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient499_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient499
	.long	.LObjectStublessClient499_end
	.long	0
	.long	0
	.long	.LObjectStublessClient499_prolog
	.text
	.globl	ObjectStublessClient500
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient500:
	.long	..ObjectStublessClient500
	.long	.toc
	.text
	.globl	..ObjectStublessClient500
	.def	..ObjectStublessClient500;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient500:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient500_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 500
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient500_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient500
	.long	.LObjectStublessClient500_end
	.long	0
	.long	0
	.long	.LObjectStublessClient500_prolog
	.text
	.globl	ObjectStublessClient501
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient501:
	.long	..ObjectStublessClient501
	.long	.toc
	.text
	.globl	..ObjectStublessClient501
	.def	..ObjectStublessClient501;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient501:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient501_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 501
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient501_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient501
	.long	.LObjectStublessClient501_end
	.long	0
	.long	0
	.long	.LObjectStublessClient501_prolog
	.text
	.globl	ObjectStublessClient502
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient502:
	.long	..ObjectStublessClient502
	.long	.toc
	.text
	.globl	..ObjectStublessClient502
	.def	..ObjectStublessClient502;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient502:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient502_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 502
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient502_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient502
	.long	.LObjectStublessClient502_end
	.long	0
	.long	0
	.long	.LObjectStublessClient502_prolog
	.text
	.globl	ObjectStublessClient503
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient503:
	.long	..ObjectStublessClient503
	.long	.toc
	.text
	.globl	..ObjectStublessClient503
	.def	..ObjectStublessClient503;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient503:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient503_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 503
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient503_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient503
	.long	.LObjectStublessClient503_end
	.long	0
	.long	0
	.long	.LObjectStublessClient503_prolog
	.text
	.globl	ObjectStublessClient504
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient504:
	.long	..ObjectStublessClient504
	.long	.toc
	.text
	.globl	..ObjectStublessClient504
	.def	..ObjectStublessClient504;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient504:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient504_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 504
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient504_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient504
	.long	.LObjectStublessClient504_end
	.long	0
	.long	0
	.long	.LObjectStublessClient504_prolog
	.text
	.globl	ObjectStublessClient505
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient505:
	.long	..ObjectStublessClient505
	.long	.toc
	.text
	.globl	..ObjectStublessClient505
	.def	..ObjectStublessClient505;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient505:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient505_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 505
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient505_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient505
	.long	.LObjectStublessClient505_end
	.long	0
	.long	0
	.long	.LObjectStublessClient505_prolog
	.text
	.globl	ObjectStublessClient506
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient506:
	.long	..ObjectStublessClient506
	.long	.toc
	.text
	.globl	..ObjectStublessClient506
	.def	..ObjectStublessClient506;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient506:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient506_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 506
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient506_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient506
	.long	.LObjectStublessClient506_end
	.long	0
	.long	0
	.long	.LObjectStublessClient506_prolog
	.text
	.globl	ObjectStublessClient507
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient507:
	.long	..ObjectStublessClient507
	.long	.toc
	.text
	.globl	..ObjectStublessClient507
	.def	..ObjectStublessClient507;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient507:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient507_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 507
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient507_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient507
	.long	.LObjectStublessClient507_end
	.long	0
	.long	0
	.long	.LObjectStublessClient507_prolog
	.text
	.globl	ObjectStublessClient508
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient508:
	.long	..ObjectStublessClient508
	.long	.toc
	.text
	.globl	..ObjectStublessClient508
	.def	..ObjectStublessClient508;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient508:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient508_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 508
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient508_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient508
	.long	.LObjectStublessClient508_end
	.long	0
	.long	0
	.long	.LObjectStublessClient508_prolog
	.text
	.globl	ObjectStublessClient509
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient509:
	.long	..ObjectStublessClient509
	.long	.toc
	.text
	.globl	..ObjectStublessClient509
	.def	..ObjectStublessClient509;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient509:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient509_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 509
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient509_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient509
	.long	.LObjectStublessClient509_end
	.long	0
	.long	0
	.long	.LObjectStublessClient509_prolog
	.text
	.globl	ObjectStublessClient510
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient510:
	.long	..ObjectStublessClient510
	.long	.toc
	.text
	.globl	..ObjectStublessClient510
	.def	..ObjectStublessClient510;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient510:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient510_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 510
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient510_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient510
	.long	.LObjectStublessClient510_end
	.long	0
	.long	0
	.long	.LObjectStublessClient510_prolog
	.text
	.globl	ObjectStublessClient511
	.section	.rdata,"dr"
	.p2align	2, 0x0
ObjectStublessClient511:
	.long	..ObjectStublessClient511
	.long	.toc
	.text
	.globl	..ObjectStublessClient511
	.def	..ObjectStublessClient511;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..ObjectStublessClient511:
	mflr	0
	stwu	1, -192(1)
	stw	0, 188(1)
.LObjectStublessClient511_prolog:
	stw	3, 216(1)
	stw	4, 220(1)
	stw	5, 224(1)
	stw	6, 228(1)
	stw	7, 232(1)
	stw	8, 236(1)
	stw	9, 240(1)
	stw	10, 244(1)
	addi	3, 1, 216
	li	4, 511
	bl	..ObjectStublessClient
	nop
	lwz	0, 188(1)
	addi	1, 1, 192
	mtlr	0
	blr
.LObjectStublessClient511_end:
	.section	.pdata,"dr"
	.p2align	2, 0x0
	.long	..ObjectStublessClient511
	.long	.LObjectStublessClient511_end
	.long	0
	.long	0
	.long	.LObjectStublessClient511_prolog
	.text
