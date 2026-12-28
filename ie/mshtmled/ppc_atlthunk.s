# PowerPC Windows NT ATL WndProc thunk.
# _stdcallthunk is a valid PPC function descriptor: { .._AtlPpcWndProcThunk, &m_proc }.
# On entry r2 = &m_proc (m_proc at 0(r2), m_this at 4(r2)); r3 = hWnd (replaced by m_this).
	.text
	.globl .._AtlPpcWndProcThunk
	.align 2
.._AtlPpcWndProcThunk:
	lwz 11, 0(2)
	lwz 3, 4(2)
	lwz 12, 0(11)
	lwz 2, 4(11)
	mtctr 12
	bctr
