	.text
# PowerPC Windows NT ABI helper for ATL 3.0 CComStdCallThunk<T>:
#   r3 = pThunk { void *pVTable; void *pThis; TMFP pfn; void (*pfnHelper)(); }
#   Replaces r3 with pThunk->pThis and tail-calls pThunk->pfn.
	.globl	CComStdCallThunkHelper
	.section	.rdata,"dr"
	.p2align	2, 0x0
CComStdCallThunkHelper:
	.long	..CComStdCallThunkHelper
	.long	.toc
	.text
	.globl	..CComStdCallThunkHelper
	.def	..CComStdCallThunkHelper;
	.scl	2;
	.type	32;
	.endef
	.p2align	2
..CComStdCallThunkHelper:
	lwz	12, 8(3)
	lwz	3, 4(3)
	lwz	2, 4(12)
	lwz	12, 0(12)
	mtctr	12
	bctr
