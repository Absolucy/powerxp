/*
 * Abstract IEEE-754 floating-point control and status routines for PowerPC.
 */

#include <trans.h>
#include <float.h>

extern unsigned int _get_fsr(void);
extern void _set_fsr(unsigned int);
extern void _FPreset(void);

#define PPC_FPSCR_FX         0x80000000U
#define PPC_FPSCR_FS         0x00000004U
#define PPC_FPSCR_STATUSMASK (PPC_FPSCR_FX | IMCW_SW | IMCW_VX)
#define PPC_FPSCR_CWMASK     (PPC_FPSCR_FS | PPC_FPSCR_STATUSMASK | IMCW_EM | IMCW_RC)

static unsigned int
abstract_cw(unsigned int cw)
{
	unsigned int abstr = 0;

	if ((cw & IEM_INVALID) == 0) {
		abstr |= _EM_INVALID;
	}
	if ((cw & IEM_ZERODIVIDE) == 0) {
		abstr |= _EM_ZERODIVIDE;
	}
	if ((cw & IEM_OVERFLOW) == 0) {
		abstr |= _EM_OVERFLOW;
	}
	if ((cw & IEM_UNDERFLOW) == 0) {
		abstr |= _EM_UNDERFLOW;
	}
	if ((cw & IEM_INEXACT) == 0) {
		abstr |= _EM_INEXACT;
	}

	switch (cw & IMCW_RC) {
	case IRC_NEAR:
		abstr |= _RC_NEAR;
		break;
	case IRC_UP:
		abstr |= _RC_UP;
		break;
	case IRC_DOWN:
		abstr |= _RC_DOWN;
		break;
	case IRC_CHOP:
		abstr |= _RC_CHOP;
		break;
	}

	if (cw & PPC_FPSCR_FS) {
		abstr |= _DN_FLUSH;
	}

	return abstr;
}

static unsigned int
hw_cw(unsigned int abstr)
{
	unsigned int cw = 0;

	if ((abstr & _EM_INVALID) == 0) {
		cw |= IEM_INVALID;
	}
	if ((abstr & _EM_ZERODIVIDE) == 0) {
		cw |= IEM_ZERODIVIDE;
	}
	if ((abstr & _EM_OVERFLOW) == 0) {
		cw |= IEM_OVERFLOW;
	}
	if ((abstr & _EM_UNDERFLOW) == 0) {
		cw |= IEM_UNDERFLOW;
	}
	if ((abstr & _EM_INEXACT) == 0) {
		cw |= IEM_INEXACT;
	}

	switch (abstr & _MCW_RC) {
	case _RC_NEAR:
		cw |= IRC_NEAR;
		break;
	case _RC_UP:
		cw |= IRC_UP;
		break;
	case _RC_DOWN:
		cw |= IRC_DOWN;
		break;
	case _RC_CHOP:
		cw |= IRC_CHOP;
		break;
	}

	if ((abstr & _MCW_DN) == _DN_FLUSH) {
		cw |= PPC_FPSCR_FS;
	}

	return cw;
}

static unsigned int
abstract_sw(unsigned int sw)
{
	unsigned int abstr = 0;

	if (sw & ISW_INVALID) {
		abstr |= _SW_INVALID;
	}
	if (sw & ISW_ZERODIVIDE) {
		abstr |= _SW_ZERODIVIDE;
	}
	if (sw & ISW_OVERFLOW) {
		abstr |= _SW_OVERFLOW;
	}
	if (sw & ISW_UNDERFLOW) {
		abstr |= _SW_UNDERFLOW;
	}
	if (sw & ISW_INEXACT) {
		abstr |= _SW_INEXACT;
	}

	return abstr;
}

unsigned int
_statusfp(void)
{
	return abstract_sw(_get_fsr());
}

unsigned int
_clearfp(void)
{
	unsigned int old_status = _get_fsr();
	_set_fsr(old_status & ~PPC_FPSCR_STATUSMASK);
	return abstract_sw(old_status);
}

unsigned int
_controlfp(unsigned int newctrl, unsigned int mask)
{
	unsigned int old_cw = _get_fsr();
	unsigned int old_abs = abstract_cw(old_cw);
	unsigned int new_abs = (newctrl & mask) | (old_abs & ~mask);
	unsigned int new_cw = (hw_cw(new_abs) & PPC_FPSCR_CWMASK) | (old_cw & ~PPC_FPSCR_CWMASK);
	_set_fsr(new_cw);
	return new_abs;
}

unsigned int
_control87(unsigned int newctrl, unsigned int mask)
{
	return _controlfp(newctrl, mask);
}

void
_fpreset(void)
{
	_FPreset();
}
