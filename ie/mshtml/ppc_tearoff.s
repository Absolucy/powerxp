	.text
# PowerPC Windows NT ABI tear-off COM thunks for mshtml.dll
# Saves TEAROFF_THUNK* in thread-local TEB slot (r13 + g_dwTearoffTlsOffset).

	.globl	_GetTearoff
	.section	.rdata,"dr"
	.p2align	2, 0x0
_GetTearoff:
	.long	.._GetTearoff
	.long	.toc
	.text
	.globl	.._GetTearoff
	.def	.._GetTearoff; .scl 2; .type 32; .endef
	.p2align	2
.._GetTearoff:
	lwz	11, g_dwTearoffTlsOffset@toc(2)
	lwz	11, 0(11)
	lwzx	3, 13, 11
	blr

	.p2align	2
..TearoffDispatchCompare:
	lwz	11, g_dwTearoffTlsOffset@toc(2)
	lwz	11, 0(11)
	stwx	3, 13, 11
	stw	12, 32(3)
	li	0, 1
	slw	0, 0, 12
	lwz	11, 28(3)
	and.	0, 11, 0
	addi	11, 3, 12
	beq	1f
	addi	11, 3, 20
1:
	lwz	3, 0(11)
	lwz	11, 4(11)
	slwi	12, 12, 2
	lwzx	12, 11, 12
	lwz	0, 0(12)
	lwz	2, 4(12)
	mtctr	0
	bctr

	.p2align	2
..TearoffDispatchSimple:
	lwz	11, g_dwTearoffTlsOffset@toc(2)
	lwz	11, 0(11)
	stwx	3, 13, 11
	stw	12, 32(3)
	lwz	11, 16(3)
	lwz	3, 12(3)
	slwi	12, 12, 2
	lwzx	12, 11, 12
	lwz	0, 0(12)
	lwz	2, 4(12)
	mtctr	0
	bctr

	.globl	TearoffThunk3
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk3:
	.long	..TearoffThunk3
	.long	.toc
	.text
	.globl	..TearoffThunk3
	.def	..TearoffThunk3; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk3:
	li	12, 3
	b	..TearoffDispatchCompare
	.globl	TearoffThunk4
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk4:
	.long	..TearoffThunk4
	.long	.toc
	.text
	.globl	..TearoffThunk4
	.def	..TearoffThunk4; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk4:
	li	12, 4
	b	..TearoffDispatchCompare
	.globl	TearoffThunk5
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk5:
	.long	..TearoffThunk5
	.long	.toc
	.text
	.globl	..TearoffThunk5
	.def	..TearoffThunk5; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk5:
	li	12, 5
	b	..TearoffDispatchCompare
	.globl	TearoffThunk6
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk6:
	.long	..TearoffThunk6
	.long	.toc
	.text
	.globl	..TearoffThunk6
	.def	..TearoffThunk6; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk6:
	li	12, 6
	b	..TearoffDispatchCompare
	.globl	TearoffThunk7
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk7:
	.long	..TearoffThunk7
	.long	.toc
	.text
	.globl	..TearoffThunk7
	.def	..TearoffThunk7; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk7:
	li	12, 7
	b	..TearoffDispatchCompare
	.globl	TearoffThunk8
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk8:
	.long	..TearoffThunk8
	.long	.toc
	.text
	.globl	..TearoffThunk8
	.def	..TearoffThunk8; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk8:
	li	12, 8
	b	..TearoffDispatchCompare
	.globl	TearoffThunk9
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk9:
	.long	..TearoffThunk9
	.long	.toc
	.text
	.globl	..TearoffThunk9
	.def	..TearoffThunk9; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk9:
	li	12, 9
	b	..TearoffDispatchCompare
	.globl	TearoffThunk10
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk10:
	.long	..TearoffThunk10
	.long	.toc
	.text
	.globl	..TearoffThunk10
	.def	..TearoffThunk10; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk10:
	li	12, 10
	b	..TearoffDispatchCompare
	.globl	TearoffThunk11
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk11:
	.long	..TearoffThunk11
	.long	.toc
	.text
	.globl	..TearoffThunk11
	.def	..TearoffThunk11; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk11:
	li	12, 11
	b	..TearoffDispatchCompare
	.globl	TearoffThunk12
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk12:
	.long	..TearoffThunk12
	.long	.toc
	.text
	.globl	..TearoffThunk12
	.def	..TearoffThunk12; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk12:
	li	12, 12
	b	..TearoffDispatchCompare
	.globl	TearoffThunk13
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk13:
	.long	..TearoffThunk13
	.long	.toc
	.text
	.globl	..TearoffThunk13
	.def	..TearoffThunk13; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk13:
	li	12, 13
	b	..TearoffDispatchCompare
	.globl	TearoffThunk14
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk14:
	.long	..TearoffThunk14
	.long	.toc
	.text
	.globl	..TearoffThunk14
	.def	..TearoffThunk14; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk14:
	li	12, 14
	b	..TearoffDispatchCompare
	.globl	TearoffThunk15
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk15:
	.long	..TearoffThunk15
	.long	.toc
	.text
	.globl	..TearoffThunk15
	.def	..TearoffThunk15; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk15:
	li	12, 15
	b	..TearoffDispatchCompare
	.globl	TearoffThunk16
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk16:
	.long	..TearoffThunk16
	.long	.toc
	.text
	.globl	..TearoffThunk16
	.def	..TearoffThunk16; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk16:
	li	12, 16
	b	..TearoffDispatchSimple
	.globl	TearoffThunk17
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk17:
	.long	..TearoffThunk17
	.long	.toc
	.text
	.globl	..TearoffThunk17
	.def	..TearoffThunk17; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk17:
	li	12, 17
	b	..TearoffDispatchSimple
	.globl	TearoffThunk18
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk18:
	.long	..TearoffThunk18
	.long	.toc
	.text
	.globl	..TearoffThunk18
	.def	..TearoffThunk18; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk18:
	li	12, 18
	b	..TearoffDispatchSimple
	.globl	TearoffThunk19
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk19:
	.long	..TearoffThunk19
	.long	.toc
	.text
	.globl	..TearoffThunk19
	.def	..TearoffThunk19; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk19:
	li	12, 19
	b	..TearoffDispatchSimple
	.globl	TearoffThunk20
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk20:
	.long	..TearoffThunk20
	.long	.toc
	.text
	.globl	..TearoffThunk20
	.def	..TearoffThunk20; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk20:
	li	12, 20
	b	..TearoffDispatchSimple
	.globl	TearoffThunk21
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk21:
	.long	..TearoffThunk21
	.long	.toc
	.text
	.globl	..TearoffThunk21
	.def	..TearoffThunk21; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk21:
	li	12, 21
	b	..TearoffDispatchSimple
	.globl	TearoffThunk22
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk22:
	.long	..TearoffThunk22
	.long	.toc
	.text
	.globl	..TearoffThunk22
	.def	..TearoffThunk22; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk22:
	li	12, 22
	b	..TearoffDispatchSimple
	.globl	TearoffThunk23
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk23:
	.long	..TearoffThunk23
	.long	.toc
	.text
	.globl	..TearoffThunk23
	.def	..TearoffThunk23; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk23:
	li	12, 23
	b	..TearoffDispatchSimple
	.globl	TearoffThunk24
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk24:
	.long	..TearoffThunk24
	.long	.toc
	.text
	.globl	..TearoffThunk24
	.def	..TearoffThunk24; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk24:
	li	12, 24
	b	..TearoffDispatchSimple
	.globl	TearoffThunk25
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk25:
	.long	..TearoffThunk25
	.long	.toc
	.text
	.globl	..TearoffThunk25
	.def	..TearoffThunk25; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk25:
	li	12, 25
	b	..TearoffDispatchSimple
	.globl	TearoffThunk26
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk26:
	.long	..TearoffThunk26
	.long	.toc
	.text
	.globl	..TearoffThunk26
	.def	..TearoffThunk26; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk26:
	li	12, 26
	b	..TearoffDispatchSimple
	.globl	TearoffThunk27
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk27:
	.long	..TearoffThunk27
	.long	.toc
	.text
	.globl	..TearoffThunk27
	.def	..TearoffThunk27; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk27:
	li	12, 27
	b	..TearoffDispatchSimple
	.globl	TearoffThunk28
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk28:
	.long	..TearoffThunk28
	.long	.toc
	.text
	.globl	..TearoffThunk28
	.def	..TearoffThunk28; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk28:
	li	12, 28
	b	..TearoffDispatchSimple
	.globl	TearoffThunk29
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk29:
	.long	..TearoffThunk29
	.long	.toc
	.text
	.globl	..TearoffThunk29
	.def	..TearoffThunk29; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk29:
	li	12, 29
	b	..TearoffDispatchSimple
	.globl	TearoffThunk30
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk30:
	.long	..TearoffThunk30
	.long	.toc
	.text
	.globl	..TearoffThunk30
	.def	..TearoffThunk30; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk30:
	li	12, 30
	b	..TearoffDispatchSimple
	.globl	TearoffThunk31
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk31:
	.long	..TearoffThunk31
	.long	.toc
	.text
	.globl	..TearoffThunk31
	.def	..TearoffThunk31; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk31:
	li	12, 31
	b	..TearoffDispatchSimple
	.globl	TearoffThunk32
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk32:
	.long	..TearoffThunk32
	.long	.toc
	.text
	.globl	..TearoffThunk32
	.def	..TearoffThunk32; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk32:
	li	12, 32
	b	..TearoffDispatchSimple
	.globl	TearoffThunk33
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk33:
	.long	..TearoffThunk33
	.long	.toc
	.text
	.globl	..TearoffThunk33
	.def	..TearoffThunk33; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk33:
	li	12, 33
	b	..TearoffDispatchSimple
	.globl	TearoffThunk34
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk34:
	.long	..TearoffThunk34
	.long	.toc
	.text
	.globl	..TearoffThunk34
	.def	..TearoffThunk34; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk34:
	li	12, 34
	b	..TearoffDispatchSimple
	.globl	TearoffThunk35
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk35:
	.long	..TearoffThunk35
	.long	.toc
	.text
	.globl	..TearoffThunk35
	.def	..TearoffThunk35; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk35:
	li	12, 35
	b	..TearoffDispatchSimple
	.globl	TearoffThunk36
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk36:
	.long	..TearoffThunk36
	.long	.toc
	.text
	.globl	..TearoffThunk36
	.def	..TearoffThunk36; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk36:
	li	12, 36
	b	..TearoffDispatchSimple
	.globl	TearoffThunk37
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk37:
	.long	..TearoffThunk37
	.long	.toc
	.text
	.globl	..TearoffThunk37
	.def	..TearoffThunk37; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk37:
	li	12, 37
	b	..TearoffDispatchSimple
	.globl	TearoffThunk38
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk38:
	.long	..TearoffThunk38
	.long	.toc
	.text
	.globl	..TearoffThunk38
	.def	..TearoffThunk38; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk38:
	li	12, 38
	b	..TearoffDispatchSimple
	.globl	TearoffThunk39
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk39:
	.long	..TearoffThunk39
	.long	.toc
	.text
	.globl	..TearoffThunk39
	.def	..TearoffThunk39; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk39:
	li	12, 39
	b	..TearoffDispatchSimple
	.globl	TearoffThunk40
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk40:
	.long	..TearoffThunk40
	.long	.toc
	.text
	.globl	..TearoffThunk40
	.def	..TearoffThunk40; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk40:
	li	12, 40
	b	..TearoffDispatchSimple
	.globl	TearoffThunk41
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk41:
	.long	..TearoffThunk41
	.long	.toc
	.text
	.globl	..TearoffThunk41
	.def	..TearoffThunk41; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk41:
	li	12, 41
	b	..TearoffDispatchSimple
	.globl	TearoffThunk42
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk42:
	.long	..TearoffThunk42
	.long	.toc
	.text
	.globl	..TearoffThunk42
	.def	..TearoffThunk42; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk42:
	li	12, 42
	b	..TearoffDispatchSimple
	.globl	TearoffThunk43
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk43:
	.long	..TearoffThunk43
	.long	.toc
	.text
	.globl	..TearoffThunk43
	.def	..TearoffThunk43; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk43:
	li	12, 43
	b	..TearoffDispatchSimple
	.globl	TearoffThunk44
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk44:
	.long	..TearoffThunk44
	.long	.toc
	.text
	.globl	..TearoffThunk44
	.def	..TearoffThunk44; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk44:
	li	12, 44
	b	..TearoffDispatchSimple
	.globl	TearoffThunk45
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk45:
	.long	..TearoffThunk45
	.long	.toc
	.text
	.globl	..TearoffThunk45
	.def	..TearoffThunk45; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk45:
	li	12, 45
	b	..TearoffDispatchSimple
	.globl	TearoffThunk46
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk46:
	.long	..TearoffThunk46
	.long	.toc
	.text
	.globl	..TearoffThunk46
	.def	..TearoffThunk46; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk46:
	li	12, 46
	b	..TearoffDispatchSimple
	.globl	TearoffThunk47
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk47:
	.long	..TearoffThunk47
	.long	.toc
	.text
	.globl	..TearoffThunk47
	.def	..TearoffThunk47; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk47:
	li	12, 47
	b	..TearoffDispatchSimple
	.globl	TearoffThunk48
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk48:
	.long	..TearoffThunk48
	.long	.toc
	.text
	.globl	..TearoffThunk48
	.def	..TearoffThunk48; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk48:
	li	12, 48
	b	..TearoffDispatchSimple
	.globl	TearoffThunk49
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk49:
	.long	..TearoffThunk49
	.long	.toc
	.text
	.globl	..TearoffThunk49
	.def	..TearoffThunk49; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk49:
	li	12, 49
	b	..TearoffDispatchSimple
	.globl	TearoffThunk50
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk50:
	.long	..TearoffThunk50
	.long	.toc
	.text
	.globl	..TearoffThunk50
	.def	..TearoffThunk50; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk50:
	li	12, 50
	b	..TearoffDispatchSimple
	.globl	TearoffThunk51
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk51:
	.long	..TearoffThunk51
	.long	.toc
	.text
	.globl	..TearoffThunk51
	.def	..TearoffThunk51; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk51:
	li	12, 51
	b	..TearoffDispatchSimple
	.globl	TearoffThunk52
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk52:
	.long	..TearoffThunk52
	.long	.toc
	.text
	.globl	..TearoffThunk52
	.def	..TearoffThunk52; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk52:
	li	12, 52
	b	..TearoffDispatchSimple
	.globl	TearoffThunk53
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk53:
	.long	..TearoffThunk53
	.long	.toc
	.text
	.globl	..TearoffThunk53
	.def	..TearoffThunk53; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk53:
	li	12, 53
	b	..TearoffDispatchSimple
	.globl	TearoffThunk54
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk54:
	.long	..TearoffThunk54
	.long	.toc
	.text
	.globl	..TearoffThunk54
	.def	..TearoffThunk54; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk54:
	li	12, 54
	b	..TearoffDispatchSimple
	.globl	TearoffThunk55
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk55:
	.long	..TearoffThunk55
	.long	.toc
	.text
	.globl	..TearoffThunk55
	.def	..TearoffThunk55; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk55:
	li	12, 55
	b	..TearoffDispatchSimple
	.globl	TearoffThunk56
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk56:
	.long	..TearoffThunk56
	.long	.toc
	.text
	.globl	..TearoffThunk56
	.def	..TearoffThunk56; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk56:
	li	12, 56
	b	..TearoffDispatchSimple
	.globl	TearoffThunk57
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk57:
	.long	..TearoffThunk57
	.long	.toc
	.text
	.globl	..TearoffThunk57
	.def	..TearoffThunk57; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk57:
	li	12, 57
	b	..TearoffDispatchSimple
	.globl	TearoffThunk58
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk58:
	.long	..TearoffThunk58
	.long	.toc
	.text
	.globl	..TearoffThunk58
	.def	..TearoffThunk58; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk58:
	li	12, 58
	b	..TearoffDispatchSimple
	.globl	TearoffThunk59
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk59:
	.long	..TearoffThunk59
	.long	.toc
	.text
	.globl	..TearoffThunk59
	.def	..TearoffThunk59; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk59:
	li	12, 59
	b	..TearoffDispatchSimple
	.globl	TearoffThunk60
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk60:
	.long	..TearoffThunk60
	.long	.toc
	.text
	.globl	..TearoffThunk60
	.def	..TearoffThunk60; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk60:
	li	12, 60
	b	..TearoffDispatchSimple
	.globl	TearoffThunk61
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk61:
	.long	..TearoffThunk61
	.long	.toc
	.text
	.globl	..TearoffThunk61
	.def	..TearoffThunk61; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk61:
	li	12, 61
	b	..TearoffDispatchSimple
	.globl	TearoffThunk62
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk62:
	.long	..TearoffThunk62
	.long	.toc
	.text
	.globl	..TearoffThunk62
	.def	..TearoffThunk62; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk62:
	li	12, 62
	b	..TearoffDispatchSimple
	.globl	TearoffThunk63
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk63:
	.long	..TearoffThunk63
	.long	.toc
	.text
	.globl	..TearoffThunk63
	.def	..TearoffThunk63; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk63:
	li	12, 63
	b	..TearoffDispatchSimple
	.globl	TearoffThunk64
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk64:
	.long	..TearoffThunk64
	.long	.toc
	.text
	.globl	..TearoffThunk64
	.def	..TearoffThunk64; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk64:
	li	12, 64
	b	..TearoffDispatchSimple
	.globl	TearoffThunk65
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk65:
	.long	..TearoffThunk65
	.long	.toc
	.text
	.globl	..TearoffThunk65
	.def	..TearoffThunk65; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk65:
	li	12, 65
	b	..TearoffDispatchSimple
	.globl	TearoffThunk66
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk66:
	.long	..TearoffThunk66
	.long	.toc
	.text
	.globl	..TearoffThunk66
	.def	..TearoffThunk66; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk66:
	li	12, 66
	b	..TearoffDispatchSimple
	.globl	TearoffThunk67
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk67:
	.long	..TearoffThunk67
	.long	.toc
	.text
	.globl	..TearoffThunk67
	.def	..TearoffThunk67; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk67:
	li	12, 67
	b	..TearoffDispatchSimple
	.globl	TearoffThunk68
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk68:
	.long	..TearoffThunk68
	.long	.toc
	.text
	.globl	..TearoffThunk68
	.def	..TearoffThunk68; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk68:
	li	12, 68
	b	..TearoffDispatchSimple
	.globl	TearoffThunk69
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk69:
	.long	..TearoffThunk69
	.long	.toc
	.text
	.globl	..TearoffThunk69
	.def	..TearoffThunk69; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk69:
	li	12, 69
	b	..TearoffDispatchSimple
	.globl	TearoffThunk70
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk70:
	.long	..TearoffThunk70
	.long	.toc
	.text
	.globl	..TearoffThunk70
	.def	..TearoffThunk70; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk70:
	li	12, 70
	b	..TearoffDispatchSimple
	.globl	TearoffThunk71
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk71:
	.long	..TearoffThunk71
	.long	.toc
	.text
	.globl	..TearoffThunk71
	.def	..TearoffThunk71; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk71:
	li	12, 71
	b	..TearoffDispatchSimple
	.globl	TearoffThunk72
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk72:
	.long	..TearoffThunk72
	.long	.toc
	.text
	.globl	..TearoffThunk72
	.def	..TearoffThunk72; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk72:
	li	12, 72
	b	..TearoffDispatchSimple
	.globl	TearoffThunk73
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk73:
	.long	..TearoffThunk73
	.long	.toc
	.text
	.globl	..TearoffThunk73
	.def	..TearoffThunk73; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk73:
	li	12, 73
	b	..TearoffDispatchSimple
	.globl	TearoffThunk74
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk74:
	.long	..TearoffThunk74
	.long	.toc
	.text
	.globl	..TearoffThunk74
	.def	..TearoffThunk74; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk74:
	li	12, 74
	b	..TearoffDispatchSimple
	.globl	TearoffThunk75
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk75:
	.long	..TearoffThunk75
	.long	.toc
	.text
	.globl	..TearoffThunk75
	.def	..TearoffThunk75; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk75:
	li	12, 75
	b	..TearoffDispatchSimple
	.globl	TearoffThunk76
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk76:
	.long	..TearoffThunk76
	.long	.toc
	.text
	.globl	..TearoffThunk76
	.def	..TearoffThunk76; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk76:
	li	12, 76
	b	..TearoffDispatchSimple
	.globl	TearoffThunk77
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk77:
	.long	..TearoffThunk77
	.long	.toc
	.text
	.globl	..TearoffThunk77
	.def	..TearoffThunk77; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk77:
	li	12, 77
	b	..TearoffDispatchSimple
	.globl	TearoffThunk78
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk78:
	.long	..TearoffThunk78
	.long	.toc
	.text
	.globl	..TearoffThunk78
	.def	..TearoffThunk78; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk78:
	li	12, 78
	b	..TearoffDispatchSimple
	.globl	TearoffThunk79
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk79:
	.long	..TearoffThunk79
	.long	.toc
	.text
	.globl	..TearoffThunk79
	.def	..TearoffThunk79; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk79:
	li	12, 79
	b	..TearoffDispatchSimple
	.globl	TearoffThunk80
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk80:
	.long	..TearoffThunk80
	.long	.toc
	.text
	.globl	..TearoffThunk80
	.def	..TearoffThunk80; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk80:
	li	12, 80
	b	..TearoffDispatchSimple
	.globl	TearoffThunk81
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk81:
	.long	..TearoffThunk81
	.long	.toc
	.text
	.globl	..TearoffThunk81
	.def	..TearoffThunk81; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk81:
	li	12, 81
	b	..TearoffDispatchSimple
	.globl	TearoffThunk82
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk82:
	.long	..TearoffThunk82
	.long	.toc
	.text
	.globl	..TearoffThunk82
	.def	..TearoffThunk82; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk82:
	li	12, 82
	b	..TearoffDispatchSimple
	.globl	TearoffThunk83
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk83:
	.long	..TearoffThunk83
	.long	.toc
	.text
	.globl	..TearoffThunk83
	.def	..TearoffThunk83; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk83:
	li	12, 83
	b	..TearoffDispatchSimple
	.globl	TearoffThunk84
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk84:
	.long	..TearoffThunk84
	.long	.toc
	.text
	.globl	..TearoffThunk84
	.def	..TearoffThunk84; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk84:
	li	12, 84
	b	..TearoffDispatchSimple
	.globl	TearoffThunk85
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk85:
	.long	..TearoffThunk85
	.long	.toc
	.text
	.globl	..TearoffThunk85
	.def	..TearoffThunk85; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk85:
	li	12, 85
	b	..TearoffDispatchSimple
	.globl	TearoffThunk86
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk86:
	.long	..TearoffThunk86
	.long	.toc
	.text
	.globl	..TearoffThunk86
	.def	..TearoffThunk86; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk86:
	li	12, 86
	b	..TearoffDispatchSimple
	.globl	TearoffThunk87
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk87:
	.long	..TearoffThunk87
	.long	.toc
	.text
	.globl	..TearoffThunk87
	.def	..TearoffThunk87; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk87:
	li	12, 87
	b	..TearoffDispatchSimple
	.globl	TearoffThunk88
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk88:
	.long	..TearoffThunk88
	.long	.toc
	.text
	.globl	..TearoffThunk88
	.def	..TearoffThunk88; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk88:
	li	12, 88
	b	..TearoffDispatchSimple
	.globl	TearoffThunk89
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk89:
	.long	..TearoffThunk89
	.long	.toc
	.text
	.globl	..TearoffThunk89
	.def	..TearoffThunk89; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk89:
	li	12, 89
	b	..TearoffDispatchSimple
	.globl	TearoffThunk90
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk90:
	.long	..TearoffThunk90
	.long	.toc
	.text
	.globl	..TearoffThunk90
	.def	..TearoffThunk90; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk90:
	li	12, 90
	b	..TearoffDispatchSimple
	.globl	TearoffThunk91
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk91:
	.long	..TearoffThunk91
	.long	.toc
	.text
	.globl	..TearoffThunk91
	.def	..TearoffThunk91; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk91:
	li	12, 91
	b	..TearoffDispatchSimple
	.globl	TearoffThunk92
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk92:
	.long	..TearoffThunk92
	.long	.toc
	.text
	.globl	..TearoffThunk92
	.def	..TearoffThunk92; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk92:
	li	12, 92
	b	..TearoffDispatchSimple
	.globl	TearoffThunk93
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk93:
	.long	..TearoffThunk93
	.long	.toc
	.text
	.globl	..TearoffThunk93
	.def	..TearoffThunk93; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk93:
	li	12, 93
	b	..TearoffDispatchSimple
	.globl	TearoffThunk94
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk94:
	.long	..TearoffThunk94
	.long	.toc
	.text
	.globl	..TearoffThunk94
	.def	..TearoffThunk94; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk94:
	li	12, 94
	b	..TearoffDispatchSimple
	.globl	TearoffThunk95
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk95:
	.long	..TearoffThunk95
	.long	.toc
	.text
	.globl	..TearoffThunk95
	.def	..TearoffThunk95; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk95:
	li	12, 95
	b	..TearoffDispatchSimple
	.globl	TearoffThunk96
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk96:
	.long	..TearoffThunk96
	.long	.toc
	.text
	.globl	..TearoffThunk96
	.def	..TearoffThunk96; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk96:
	li	12, 96
	b	..TearoffDispatchSimple
	.globl	TearoffThunk97
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk97:
	.long	..TearoffThunk97
	.long	.toc
	.text
	.globl	..TearoffThunk97
	.def	..TearoffThunk97; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk97:
	li	12, 97
	b	..TearoffDispatchSimple
	.globl	TearoffThunk98
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk98:
	.long	..TearoffThunk98
	.long	.toc
	.text
	.globl	..TearoffThunk98
	.def	..TearoffThunk98; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk98:
	li	12, 98
	b	..TearoffDispatchSimple
	.globl	TearoffThunk99
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk99:
	.long	..TearoffThunk99
	.long	.toc
	.text
	.globl	..TearoffThunk99
	.def	..TearoffThunk99; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk99:
	li	12, 99
	b	..TearoffDispatchSimple
	.globl	TearoffThunk100
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk100:
	.long	..TearoffThunk100
	.long	.toc
	.text
	.globl	..TearoffThunk100
	.def	..TearoffThunk100; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk100:
	li	12, 100
	b	..TearoffDispatchSimple
	.globl	TearoffThunk101
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk101:
	.long	..TearoffThunk101
	.long	.toc
	.text
	.globl	..TearoffThunk101
	.def	..TearoffThunk101; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk101:
	li	12, 101
	b	..TearoffDispatchSimple
	.globl	TearoffThunk102
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk102:
	.long	..TearoffThunk102
	.long	.toc
	.text
	.globl	..TearoffThunk102
	.def	..TearoffThunk102; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk102:
	li	12, 102
	b	..TearoffDispatchSimple
	.globl	TearoffThunk103
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk103:
	.long	..TearoffThunk103
	.long	.toc
	.text
	.globl	..TearoffThunk103
	.def	..TearoffThunk103; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk103:
	li	12, 103
	b	..TearoffDispatchSimple
	.globl	TearoffThunk104
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk104:
	.long	..TearoffThunk104
	.long	.toc
	.text
	.globl	..TearoffThunk104
	.def	..TearoffThunk104; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk104:
	li	12, 104
	b	..TearoffDispatchSimple
	.globl	TearoffThunk105
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk105:
	.long	..TearoffThunk105
	.long	.toc
	.text
	.globl	..TearoffThunk105
	.def	..TearoffThunk105; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk105:
	li	12, 105
	b	..TearoffDispatchSimple
	.globl	TearoffThunk106
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk106:
	.long	..TearoffThunk106
	.long	.toc
	.text
	.globl	..TearoffThunk106
	.def	..TearoffThunk106; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk106:
	li	12, 106
	b	..TearoffDispatchSimple
	.globl	TearoffThunk107
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk107:
	.long	..TearoffThunk107
	.long	.toc
	.text
	.globl	..TearoffThunk107
	.def	..TearoffThunk107; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk107:
	li	12, 107
	b	..TearoffDispatchSimple
	.globl	TearoffThunk108
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk108:
	.long	..TearoffThunk108
	.long	.toc
	.text
	.globl	..TearoffThunk108
	.def	..TearoffThunk108; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk108:
	li	12, 108
	b	..TearoffDispatchSimple
	.globl	TearoffThunk109
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk109:
	.long	..TearoffThunk109
	.long	.toc
	.text
	.globl	..TearoffThunk109
	.def	..TearoffThunk109; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk109:
	li	12, 109
	b	..TearoffDispatchSimple
	.globl	TearoffThunk110
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk110:
	.long	..TearoffThunk110
	.long	.toc
	.text
	.globl	..TearoffThunk110
	.def	..TearoffThunk110; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk110:
	li	12, 110
	b	..TearoffDispatchSimple
	.globl	TearoffThunk111
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk111:
	.long	..TearoffThunk111
	.long	.toc
	.text
	.globl	..TearoffThunk111
	.def	..TearoffThunk111; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk111:
	li	12, 111
	b	..TearoffDispatchSimple
	.globl	TearoffThunk112
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk112:
	.long	..TearoffThunk112
	.long	.toc
	.text
	.globl	..TearoffThunk112
	.def	..TearoffThunk112; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk112:
	li	12, 112
	b	..TearoffDispatchSimple
	.globl	TearoffThunk113
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk113:
	.long	..TearoffThunk113
	.long	.toc
	.text
	.globl	..TearoffThunk113
	.def	..TearoffThunk113; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk113:
	li	12, 113
	b	..TearoffDispatchSimple
	.globl	TearoffThunk114
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk114:
	.long	..TearoffThunk114
	.long	.toc
	.text
	.globl	..TearoffThunk114
	.def	..TearoffThunk114; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk114:
	li	12, 114
	b	..TearoffDispatchSimple
	.globl	TearoffThunk115
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk115:
	.long	..TearoffThunk115
	.long	.toc
	.text
	.globl	..TearoffThunk115
	.def	..TearoffThunk115; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk115:
	li	12, 115
	b	..TearoffDispatchSimple
	.globl	TearoffThunk116
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk116:
	.long	..TearoffThunk116
	.long	.toc
	.text
	.globl	..TearoffThunk116
	.def	..TearoffThunk116; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk116:
	li	12, 116
	b	..TearoffDispatchSimple
	.globl	TearoffThunk117
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk117:
	.long	..TearoffThunk117
	.long	.toc
	.text
	.globl	..TearoffThunk117
	.def	..TearoffThunk117; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk117:
	li	12, 117
	b	..TearoffDispatchSimple
	.globl	TearoffThunk118
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk118:
	.long	..TearoffThunk118
	.long	.toc
	.text
	.globl	..TearoffThunk118
	.def	..TearoffThunk118; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk118:
	li	12, 118
	b	..TearoffDispatchSimple
	.globl	TearoffThunk119
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk119:
	.long	..TearoffThunk119
	.long	.toc
	.text
	.globl	..TearoffThunk119
	.def	..TearoffThunk119; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk119:
	li	12, 119
	b	..TearoffDispatchSimple
	.globl	TearoffThunk120
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk120:
	.long	..TearoffThunk120
	.long	.toc
	.text
	.globl	..TearoffThunk120
	.def	..TearoffThunk120; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk120:
	li	12, 120
	b	..TearoffDispatchSimple
	.globl	TearoffThunk121
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk121:
	.long	..TearoffThunk121
	.long	.toc
	.text
	.globl	..TearoffThunk121
	.def	..TearoffThunk121; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk121:
	li	12, 121
	b	..TearoffDispatchSimple
	.globl	TearoffThunk122
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk122:
	.long	..TearoffThunk122
	.long	.toc
	.text
	.globl	..TearoffThunk122
	.def	..TearoffThunk122; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk122:
	li	12, 122
	b	..TearoffDispatchSimple
	.globl	TearoffThunk123
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk123:
	.long	..TearoffThunk123
	.long	.toc
	.text
	.globl	..TearoffThunk123
	.def	..TearoffThunk123; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk123:
	li	12, 123
	b	..TearoffDispatchSimple
	.globl	TearoffThunk124
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk124:
	.long	..TearoffThunk124
	.long	.toc
	.text
	.globl	..TearoffThunk124
	.def	..TearoffThunk124; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk124:
	li	12, 124
	b	..TearoffDispatchSimple
	.globl	TearoffThunk125
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk125:
	.long	..TearoffThunk125
	.long	.toc
	.text
	.globl	..TearoffThunk125
	.def	..TearoffThunk125; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk125:
	li	12, 125
	b	..TearoffDispatchSimple
	.globl	TearoffThunk126
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk126:
	.long	..TearoffThunk126
	.long	.toc
	.text
	.globl	..TearoffThunk126
	.def	..TearoffThunk126; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk126:
	li	12, 126
	b	..TearoffDispatchSimple
	.globl	TearoffThunk127
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk127:
	.long	..TearoffThunk127
	.long	.toc
	.text
	.globl	..TearoffThunk127
	.def	..TearoffThunk127; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk127:
	li	12, 127
	b	..TearoffDispatchSimple
	.globl	TearoffThunk128
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk128:
	.long	..TearoffThunk128
	.long	.toc
	.text
	.globl	..TearoffThunk128
	.def	..TearoffThunk128; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk128:
	li	12, 128
	b	..TearoffDispatchSimple
	.globl	TearoffThunk129
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk129:
	.long	..TearoffThunk129
	.long	.toc
	.text
	.globl	..TearoffThunk129
	.def	..TearoffThunk129; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk129:
	li	12, 129
	b	..TearoffDispatchSimple
	.globl	TearoffThunk130
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk130:
	.long	..TearoffThunk130
	.long	.toc
	.text
	.globl	..TearoffThunk130
	.def	..TearoffThunk130; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk130:
	li	12, 130
	b	..TearoffDispatchSimple
	.globl	TearoffThunk131
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk131:
	.long	..TearoffThunk131
	.long	.toc
	.text
	.globl	..TearoffThunk131
	.def	..TearoffThunk131; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk131:
	li	12, 131
	b	..TearoffDispatchSimple
	.globl	TearoffThunk132
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk132:
	.long	..TearoffThunk132
	.long	.toc
	.text
	.globl	..TearoffThunk132
	.def	..TearoffThunk132; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk132:
	li	12, 132
	b	..TearoffDispatchSimple
	.globl	TearoffThunk133
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk133:
	.long	..TearoffThunk133
	.long	.toc
	.text
	.globl	..TearoffThunk133
	.def	..TearoffThunk133; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk133:
	li	12, 133
	b	..TearoffDispatchSimple
	.globl	TearoffThunk134
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk134:
	.long	..TearoffThunk134
	.long	.toc
	.text
	.globl	..TearoffThunk134
	.def	..TearoffThunk134; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk134:
	li	12, 134
	b	..TearoffDispatchSimple
	.globl	TearoffThunk135
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk135:
	.long	..TearoffThunk135
	.long	.toc
	.text
	.globl	..TearoffThunk135
	.def	..TearoffThunk135; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk135:
	li	12, 135
	b	..TearoffDispatchSimple
	.globl	TearoffThunk136
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk136:
	.long	..TearoffThunk136
	.long	.toc
	.text
	.globl	..TearoffThunk136
	.def	..TearoffThunk136; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk136:
	li	12, 136
	b	..TearoffDispatchSimple
	.globl	TearoffThunk137
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk137:
	.long	..TearoffThunk137
	.long	.toc
	.text
	.globl	..TearoffThunk137
	.def	..TearoffThunk137; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk137:
	li	12, 137
	b	..TearoffDispatchSimple
	.globl	TearoffThunk138
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk138:
	.long	..TearoffThunk138
	.long	.toc
	.text
	.globl	..TearoffThunk138
	.def	..TearoffThunk138; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk138:
	li	12, 138
	b	..TearoffDispatchSimple
	.globl	TearoffThunk139
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk139:
	.long	..TearoffThunk139
	.long	.toc
	.text
	.globl	..TearoffThunk139
	.def	..TearoffThunk139; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk139:
	li	12, 139
	b	..TearoffDispatchSimple
	.globl	TearoffThunk140
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk140:
	.long	..TearoffThunk140
	.long	.toc
	.text
	.globl	..TearoffThunk140
	.def	..TearoffThunk140; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk140:
	li	12, 140
	b	..TearoffDispatchSimple
	.globl	TearoffThunk141
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk141:
	.long	..TearoffThunk141
	.long	.toc
	.text
	.globl	..TearoffThunk141
	.def	..TearoffThunk141; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk141:
	li	12, 141
	b	..TearoffDispatchSimple
	.globl	TearoffThunk142
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk142:
	.long	..TearoffThunk142
	.long	.toc
	.text
	.globl	..TearoffThunk142
	.def	..TearoffThunk142; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk142:
	li	12, 142
	b	..TearoffDispatchSimple
	.globl	TearoffThunk143
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk143:
	.long	..TearoffThunk143
	.long	.toc
	.text
	.globl	..TearoffThunk143
	.def	..TearoffThunk143; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk143:
	li	12, 143
	b	..TearoffDispatchSimple
	.globl	TearoffThunk144
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk144:
	.long	..TearoffThunk144
	.long	.toc
	.text
	.globl	..TearoffThunk144
	.def	..TearoffThunk144; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk144:
	li	12, 144
	b	..TearoffDispatchSimple
	.globl	TearoffThunk145
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk145:
	.long	..TearoffThunk145
	.long	.toc
	.text
	.globl	..TearoffThunk145
	.def	..TearoffThunk145; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk145:
	li	12, 145
	b	..TearoffDispatchSimple
	.globl	TearoffThunk146
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk146:
	.long	..TearoffThunk146
	.long	.toc
	.text
	.globl	..TearoffThunk146
	.def	..TearoffThunk146; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk146:
	li	12, 146
	b	..TearoffDispatchSimple
	.globl	TearoffThunk147
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk147:
	.long	..TearoffThunk147
	.long	.toc
	.text
	.globl	..TearoffThunk147
	.def	..TearoffThunk147; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk147:
	li	12, 147
	b	..TearoffDispatchSimple
	.globl	TearoffThunk148
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk148:
	.long	..TearoffThunk148
	.long	.toc
	.text
	.globl	..TearoffThunk148
	.def	..TearoffThunk148; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk148:
	li	12, 148
	b	..TearoffDispatchSimple
	.globl	TearoffThunk149
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk149:
	.long	..TearoffThunk149
	.long	.toc
	.text
	.globl	..TearoffThunk149
	.def	..TearoffThunk149; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk149:
	li	12, 149
	b	..TearoffDispatchSimple
	.globl	TearoffThunk150
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk150:
	.long	..TearoffThunk150
	.long	.toc
	.text
	.globl	..TearoffThunk150
	.def	..TearoffThunk150; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk150:
	li	12, 150
	b	..TearoffDispatchSimple
	.globl	TearoffThunk151
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk151:
	.long	..TearoffThunk151
	.long	.toc
	.text
	.globl	..TearoffThunk151
	.def	..TearoffThunk151; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk151:
	li	12, 151
	b	..TearoffDispatchSimple
	.globl	TearoffThunk152
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk152:
	.long	..TearoffThunk152
	.long	.toc
	.text
	.globl	..TearoffThunk152
	.def	..TearoffThunk152; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk152:
	li	12, 152
	b	..TearoffDispatchSimple
	.globl	TearoffThunk153
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk153:
	.long	..TearoffThunk153
	.long	.toc
	.text
	.globl	..TearoffThunk153
	.def	..TearoffThunk153; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk153:
	li	12, 153
	b	..TearoffDispatchSimple
	.globl	TearoffThunk154
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk154:
	.long	..TearoffThunk154
	.long	.toc
	.text
	.globl	..TearoffThunk154
	.def	..TearoffThunk154; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk154:
	li	12, 154
	b	..TearoffDispatchSimple
	.globl	TearoffThunk155
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk155:
	.long	..TearoffThunk155
	.long	.toc
	.text
	.globl	..TearoffThunk155
	.def	..TearoffThunk155; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk155:
	li	12, 155
	b	..TearoffDispatchSimple
	.globl	TearoffThunk156
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk156:
	.long	..TearoffThunk156
	.long	.toc
	.text
	.globl	..TearoffThunk156
	.def	..TearoffThunk156; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk156:
	li	12, 156
	b	..TearoffDispatchSimple
	.globl	TearoffThunk157
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk157:
	.long	..TearoffThunk157
	.long	.toc
	.text
	.globl	..TearoffThunk157
	.def	..TearoffThunk157; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk157:
	li	12, 157
	b	..TearoffDispatchSimple
	.globl	TearoffThunk158
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk158:
	.long	..TearoffThunk158
	.long	.toc
	.text
	.globl	..TearoffThunk158
	.def	..TearoffThunk158; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk158:
	li	12, 158
	b	..TearoffDispatchSimple
	.globl	TearoffThunk159
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk159:
	.long	..TearoffThunk159
	.long	.toc
	.text
	.globl	..TearoffThunk159
	.def	..TearoffThunk159; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk159:
	li	12, 159
	b	..TearoffDispatchSimple
	.globl	TearoffThunk160
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk160:
	.long	..TearoffThunk160
	.long	.toc
	.text
	.globl	..TearoffThunk160
	.def	..TearoffThunk160; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk160:
	li	12, 160
	b	..TearoffDispatchSimple
	.globl	TearoffThunk161
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk161:
	.long	..TearoffThunk161
	.long	.toc
	.text
	.globl	..TearoffThunk161
	.def	..TearoffThunk161; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk161:
	li	12, 161
	b	..TearoffDispatchSimple
	.globl	TearoffThunk162
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk162:
	.long	..TearoffThunk162
	.long	.toc
	.text
	.globl	..TearoffThunk162
	.def	..TearoffThunk162; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk162:
	li	12, 162
	b	..TearoffDispatchSimple
	.globl	TearoffThunk163
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk163:
	.long	..TearoffThunk163
	.long	.toc
	.text
	.globl	..TearoffThunk163
	.def	..TearoffThunk163; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk163:
	li	12, 163
	b	..TearoffDispatchSimple
	.globl	TearoffThunk164
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk164:
	.long	..TearoffThunk164
	.long	.toc
	.text
	.globl	..TearoffThunk164
	.def	..TearoffThunk164; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk164:
	li	12, 164
	b	..TearoffDispatchSimple
	.globl	TearoffThunk165
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk165:
	.long	..TearoffThunk165
	.long	.toc
	.text
	.globl	..TearoffThunk165
	.def	..TearoffThunk165; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk165:
	li	12, 165
	b	..TearoffDispatchSimple
	.globl	TearoffThunk166
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk166:
	.long	..TearoffThunk166
	.long	.toc
	.text
	.globl	..TearoffThunk166
	.def	..TearoffThunk166; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk166:
	li	12, 166
	b	..TearoffDispatchSimple
	.globl	TearoffThunk167
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk167:
	.long	..TearoffThunk167
	.long	.toc
	.text
	.globl	..TearoffThunk167
	.def	..TearoffThunk167; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk167:
	li	12, 167
	b	..TearoffDispatchSimple
	.globl	TearoffThunk168
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk168:
	.long	..TearoffThunk168
	.long	.toc
	.text
	.globl	..TearoffThunk168
	.def	..TearoffThunk168; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk168:
	li	12, 168
	b	..TearoffDispatchSimple
	.globl	TearoffThunk169
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk169:
	.long	..TearoffThunk169
	.long	.toc
	.text
	.globl	..TearoffThunk169
	.def	..TearoffThunk169; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk169:
	li	12, 169
	b	..TearoffDispatchSimple
	.globl	TearoffThunk170
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk170:
	.long	..TearoffThunk170
	.long	.toc
	.text
	.globl	..TearoffThunk170
	.def	..TearoffThunk170; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk170:
	li	12, 170
	b	..TearoffDispatchSimple
	.globl	TearoffThunk171
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk171:
	.long	..TearoffThunk171
	.long	.toc
	.text
	.globl	..TearoffThunk171
	.def	..TearoffThunk171; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk171:
	li	12, 171
	b	..TearoffDispatchSimple
	.globl	TearoffThunk172
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk172:
	.long	..TearoffThunk172
	.long	.toc
	.text
	.globl	..TearoffThunk172
	.def	..TearoffThunk172; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk172:
	li	12, 172
	b	..TearoffDispatchSimple
	.globl	TearoffThunk173
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk173:
	.long	..TearoffThunk173
	.long	.toc
	.text
	.globl	..TearoffThunk173
	.def	..TearoffThunk173; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk173:
	li	12, 173
	b	..TearoffDispatchSimple
	.globl	TearoffThunk174
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk174:
	.long	..TearoffThunk174
	.long	.toc
	.text
	.globl	..TearoffThunk174
	.def	..TearoffThunk174; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk174:
	li	12, 174
	b	..TearoffDispatchSimple
	.globl	TearoffThunk175
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk175:
	.long	..TearoffThunk175
	.long	.toc
	.text
	.globl	..TearoffThunk175
	.def	..TearoffThunk175; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk175:
	li	12, 175
	b	..TearoffDispatchSimple
	.globl	TearoffThunk176
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk176:
	.long	..TearoffThunk176
	.long	.toc
	.text
	.globl	..TearoffThunk176
	.def	..TearoffThunk176; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk176:
	li	12, 176
	b	..TearoffDispatchSimple
	.globl	TearoffThunk177
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk177:
	.long	..TearoffThunk177
	.long	.toc
	.text
	.globl	..TearoffThunk177
	.def	..TearoffThunk177; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk177:
	li	12, 177
	b	..TearoffDispatchSimple
	.globl	TearoffThunk178
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk178:
	.long	..TearoffThunk178
	.long	.toc
	.text
	.globl	..TearoffThunk178
	.def	..TearoffThunk178; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk178:
	li	12, 178
	b	..TearoffDispatchSimple
	.globl	TearoffThunk179
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk179:
	.long	..TearoffThunk179
	.long	.toc
	.text
	.globl	..TearoffThunk179
	.def	..TearoffThunk179; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk179:
	li	12, 179
	b	..TearoffDispatchSimple
	.globl	TearoffThunk180
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk180:
	.long	..TearoffThunk180
	.long	.toc
	.text
	.globl	..TearoffThunk180
	.def	..TearoffThunk180; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk180:
	li	12, 180
	b	..TearoffDispatchSimple
	.globl	TearoffThunk181
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk181:
	.long	..TearoffThunk181
	.long	.toc
	.text
	.globl	..TearoffThunk181
	.def	..TearoffThunk181; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk181:
	li	12, 181
	b	..TearoffDispatchSimple
	.globl	TearoffThunk182
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk182:
	.long	..TearoffThunk182
	.long	.toc
	.text
	.globl	..TearoffThunk182
	.def	..TearoffThunk182; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk182:
	li	12, 182
	b	..TearoffDispatchSimple
	.globl	TearoffThunk183
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk183:
	.long	..TearoffThunk183
	.long	.toc
	.text
	.globl	..TearoffThunk183
	.def	..TearoffThunk183; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk183:
	li	12, 183
	b	..TearoffDispatchSimple
	.globl	TearoffThunk184
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk184:
	.long	..TearoffThunk184
	.long	.toc
	.text
	.globl	..TearoffThunk184
	.def	..TearoffThunk184; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk184:
	li	12, 184
	b	..TearoffDispatchSimple
	.globl	TearoffThunk185
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk185:
	.long	..TearoffThunk185
	.long	.toc
	.text
	.globl	..TearoffThunk185
	.def	..TearoffThunk185; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk185:
	li	12, 185
	b	..TearoffDispatchSimple
	.globl	TearoffThunk186
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk186:
	.long	..TearoffThunk186
	.long	.toc
	.text
	.globl	..TearoffThunk186
	.def	..TearoffThunk186; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk186:
	li	12, 186
	b	..TearoffDispatchSimple
	.globl	TearoffThunk187
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk187:
	.long	..TearoffThunk187
	.long	.toc
	.text
	.globl	..TearoffThunk187
	.def	..TearoffThunk187; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk187:
	li	12, 187
	b	..TearoffDispatchSimple
	.globl	TearoffThunk188
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk188:
	.long	..TearoffThunk188
	.long	.toc
	.text
	.globl	..TearoffThunk188
	.def	..TearoffThunk188; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk188:
	li	12, 188
	b	..TearoffDispatchSimple
	.globl	TearoffThunk189
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk189:
	.long	..TearoffThunk189
	.long	.toc
	.text
	.globl	..TearoffThunk189
	.def	..TearoffThunk189; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk189:
	li	12, 189
	b	..TearoffDispatchSimple
	.globl	TearoffThunk190
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk190:
	.long	..TearoffThunk190
	.long	.toc
	.text
	.globl	..TearoffThunk190
	.def	..TearoffThunk190; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk190:
	li	12, 190
	b	..TearoffDispatchSimple
	.globl	TearoffThunk191
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk191:
	.long	..TearoffThunk191
	.long	.toc
	.text
	.globl	..TearoffThunk191
	.def	..TearoffThunk191; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk191:
	li	12, 191
	b	..TearoffDispatchSimple
	.globl	TearoffThunk192
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk192:
	.long	..TearoffThunk192
	.long	.toc
	.text
	.globl	..TearoffThunk192
	.def	..TearoffThunk192; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk192:
	li	12, 192
	b	..TearoffDispatchSimple
	.globl	TearoffThunk193
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk193:
	.long	..TearoffThunk193
	.long	.toc
	.text
	.globl	..TearoffThunk193
	.def	..TearoffThunk193; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk193:
	li	12, 193
	b	..TearoffDispatchSimple
	.globl	TearoffThunk194
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk194:
	.long	..TearoffThunk194
	.long	.toc
	.text
	.globl	..TearoffThunk194
	.def	..TearoffThunk194; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk194:
	li	12, 194
	b	..TearoffDispatchSimple
	.globl	TearoffThunk195
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk195:
	.long	..TearoffThunk195
	.long	.toc
	.text
	.globl	..TearoffThunk195
	.def	..TearoffThunk195; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk195:
	li	12, 195
	b	..TearoffDispatchSimple
	.globl	TearoffThunk196
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk196:
	.long	..TearoffThunk196
	.long	.toc
	.text
	.globl	..TearoffThunk196
	.def	..TearoffThunk196; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk196:
	li	12, 196
	b	..TearoffDispatchSimple
	.globl	TearoffThunk197
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk197:
	.long	..TearoffThunk197
	.long	.toc
	.text
	.globl	..TearoffThunk197
	.def	..TearoffThunk197; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk197:
	li	12, 197
	b	..TearoffDispatchSimple
	.globl	TearoffThunk198
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk198:
	.long	..TearoffThunk198
	.long	.toc
	.text
	.globl	..TearoffThunk198
	.def	..TearoffThunk198; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk198:
	li	12, 198
	b	..TearoffDispatchSimple
	.globl	TearoffThunk199
	.section	.rdata,"dr"
	.p2align	2, 0x0
TearoffThunk199:
	.long	..TearoffThunk199
	.long	.toc
	.text
	.globl	..TearoffThunk199
	.def	..TearoffThunk199; .scl 2; .type 32; .endef
	.p2align	2
..TearoffThunk199:
	li	12, 199
	b	..TearoffDispatchSimple
