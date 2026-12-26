/*
 * Low-level PowerPC FPSCR control and status routines for fpw32/tran.
 * Uses local stack frame storage (no red-zone writes) so kernel interrupts
 * cannot clobber the FPSCR transfer slot.
 */

#include <trans.h>

#define PPC_FPSCR_FX          0x80000000U
#define PPC_FPSCR_NI          0x00000004U
#define PPC_FPSCR_STATUSMASK  (PPC_FPSCR_FX | IMCW_SW | IMCW_VX)

unsigned int
_get_fsr(void)
{
	union {
		double d;
		unsigned int u[2];
	} slot;
	double fpscr;

	__asm__ volatile("mffs %0" : "=f"(fpscr));
	slot.d = fpscr;
	return slot.u[0];
}

void
_set_fsr(unsigned int newctrl)
{
	union {
		double d;
		unsigned int u[2];
	} slot;
	double fpscr;

	slot.u[0] = newctrl;
	slot.u[1] = 0;
	fpscr = slot.d;
	__asm__ volatile("mtfsf 0xff, %0" : : "f"(fpscr));
}

/*
 * _ctrlfp uses trans.h internal conventions where exception bits in IMCW_EM
 * are 1 = masked, while PPC hardware FPSCR uses 1 = enabled. Invert IMCW_EM
 * on both input and return value.
 */
uintptr_t
_ctrlfp(uintptr_t newctrl, uintptr_t mask)
{
	unsigned int old_hw = _get_fsr();
	unsigned int new_hw = (((unsigned int)newctrl ^ IMCW_EM) & (unsigned int)mask) |
	                      (old_hw & ~(unsigned int)mask);
	_set_fsr(new_hw);
	return (uintptr_t)(old_hw ^ IMCW_EM);
}

uintptr_t
_statfp(void)
{
	return (uintptr_t)_get_fsr();
}

uintptr_t
_clrfp(void)
{
	unsigned int old_hw = _get_fsr();
	_set_fsr(old_hw & ~PPC_FPSCR_STATUSMASK);
	return (uintptr_t)old_hw;
}

void
_FPreset(void)
{
	unsigned int old_hw = _get_fsr();
	_set_fsr(old_hw & PPC_FPSCR_NI);
}

void
_set_statfp(uintptr_t sw)
{
	unsigned int old_hw = _get_fsr();
	_set_fsr(old_hw | (unsigned int)sw);
}
