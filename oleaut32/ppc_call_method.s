/* PowerPC NT ABI dynamic call thunk for oleaut32 DispCallFunc.
 *
 * LONGLONG ppc_call_method(void *func, int nwords, const DWORD *words, const double *fregs);
 * float    ppc_call_float_method(void *func, int nwords, const DWORD *words, const double *fregs);
 * double   ppc_call_double_method(void *func, int nwords, const DWORD *words, const double *fregs);
 *
 * All three share one implementation because the epilogue does not touch r3, r4, or f1.
 */

	.section .rdata,"dr"
	.p2align 2
	.globl ppc_call_method
ppc_call_method:
	.long ..ppc_call_method
	.long .toc

	.globl ppc_call_float_method
ppc_call_float_method:
	.long ..ppc_call_method
	.long .toc

	.globl ppc_call_double_method
ppc_call_double_method:
	.long ..ppc_call_method
	.long .toc

	.text
	.p2align 2
	.globl ..ppc_call_method
	.globl ..ppc_call_float_method
	.globl ..ppc_call_double_method
	.def ..ppc_call_method; .scl 2; .type 32; .endef
..ppc_call_method:
..ppc_call_float_method:
..ppc_call_double_method:
	mflr    0
	mr      12, 31
	mr      31, 1

	/* Ensure at least 8 parameter words (32-byte home area). */
	cmpwi   4, 8
	bge     1f
	li      4, 8
1:
	/* framesize = align16(24 + nwords*4 + 16) */
	slwi    7, 4, 2
	addi    7, 7, 55
	rlwinm  7, 7, 0, 0, 27
	neg     7, 7
	stwux   1, 1, 7

	/* Save LR and old r31 inside our newly allocated frame (no red zone on NT). */
	stw     0, -4(31)
	stw     12, -8(31)
	stw     2, 20(1)

	/* Copy extra stack arguments words[8..nwords-1] to 56(sp)... */
	subic.  7, 4, 8
	ble     2f
	mtctr   7
	addi    8, 5, 28
	addi    9, 1, 52
3:
	lwzu    0, 4(8)
	stwu    0, 4(9)
	bdnz    3b
2:
	/* Load FPRs f1..f13 from fregs[0..12]. */
	lfd     1,  0(6)
	lfd     2,  8(6)
	lfd     3,  16(6)
	lfd     4,  24(6)
	lfd     5,  32(6)
	lfd     6,  40(6)
	lfd     7,  48(6)
	lfd     8,  56(6)
	lfd     9,  64(6)
	lfd     10, 72(6)
	lfd     11, 80(6)
	lfd     12, 88(6)
	lfd     13, 96(6)

	/* Load target entry + TOC from function descriptor in r3. */
	lwz     0, 0(3)
	lwz     2, 4(3)
	mtctr   0

	/* Load GPRs r3..r10 from words[0..7]. */
	mr      11, 5
	lwz     3,  0(11)
	lwz     4,  4(11)
	lwz     5,  8(11)
	lwz     6,  12(11)
	lwz     7,  16(11)
	lwz     8,  20(11)
	lwz     9,  24(11)
	lwz     10, 28(11)

	bctrl

	/* Restore TOC, LR, r31, and sp without touching r3, r4, or f1. */
	lwz     2, 20(1)
	lwz     0, -4(31)
	lwz     12, -8(31)
	mr      1, 31
	mr      31, 12
	mtlr    0
	blr
.Lppc_call_method_end:

	.section .pdata,"dr"
	.p2align 2
	.long ..ppc_call_method
	.long .Lppc_call_method_end
	.long 0
	.long 0
	.long ..ppc_call_method
