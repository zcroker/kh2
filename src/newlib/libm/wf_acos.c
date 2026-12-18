/* wf_acos.c: newlib libm (libm/math/wf_acos.c, fdlibm), the copy the game links from the toolchain's libm.a.
 * Linked unit 0x2f8aa0-0x2f8ab8. Built with ee-gcc 3.2 -O2 -G0 -fno-builtin (see fdlibm.h).
 * Third-party code notice: rebuilt to match; it is not covered by this project's MIT License.
 * Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
 * Developed at SunPro, a Sun Microsystems, Inc. business.
 * Permission to use, copy, modify, and distribute this software is freely granted,
 * provided that this notice is preserved.
 */
/*
 * System overview: newlib libm (fdlibm) rebuild, wrapper that adds the errno/matherr handling
 *   (float): acosf.
 */
#include "fdlibm.h"

float acosf(float x)
{
	return __ieee754_acosf(x);
}
