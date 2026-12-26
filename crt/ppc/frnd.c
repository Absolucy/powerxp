/*
 * Round a double to an integer value using the current FPSCR rounding mode.
 */

double
_frnd(double x)
{
	static const double two_to_52 = 4503599627370496.0;
	volatile double tmp;
	double abs_x;

	if (x == 0.0) {
		return x;
	}

	abs_x = x < 0.0 ? -x : x;
	if (!(abs_x < two_to_52)) {
		return x;
	}

	if (x > 0.0) {
		tmp = x + two_to_52;
		return tmp - two_to_52;
	}

	tmp = x - two_to_52;
	return tmp + two_to_52;
}
