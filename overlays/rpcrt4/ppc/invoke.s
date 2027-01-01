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
	# Loading the third argument overwrites r5. Keep the count separately.
	mr	12, 5
	cmpwi	12, 0
	ble	.LInvoke_call
	lwz	3, 0(28)
	cmpwi	12, 1
	ble	.LInvoke_call
	lwz	4, 4(28)
	cmpwi	12, 2
	ble	.LInvoke_call
	lwz	5, 8(28)
	cmpwi	12, 3
	ble	.LInvoke_call
	lwz	6, 12(28)
	cmpwi	12, 4
	ble	.LInvoke_call
	lwz	7, 16(28)
	cmpwi	12, 5
	ble	.LInvoke_call
	lwz	8, 20(28)
	cmpwi	12, 6
	ble	.LInvoke_call
	lwz	9, 24(28)
	cmpwi	12, 7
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
