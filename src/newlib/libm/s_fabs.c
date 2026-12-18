/* s_fabs.c: newlib libm (libm/math/s_fabs.c, fdlibm), the copy the game links from the toolchain's libm.a.
 * Linked unit 0x2f83f0-0x2f8420. Built with ee-gcc 3.2 -O2 -G0 -fno-builtin (see fdlibm.h).
 * Third-party code notice: rebuilt to match; it is not covered by this project's MIT License.
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this software is freely granted,
 * provided that this notice is preserved.
 */
/*
 * System overview: newlib libm (fdlibm) rebuild, basic routine: fabs.
 */
#include "fdlibm.h"

double fabs(double x)
{
	__uint32_t high;
	GET_HIGH_WORD(high,x);
	SET_HIGH_WORD(x,high&0x7fffffff);
        return x;
}
