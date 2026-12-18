/* libvu0_002f45f0.c: Sony PS2 Runtime Library 3.0.0 libvu0: drop-shadow matrix, 0x2f45f0-0x2f4780.
 * ee-gcc 2.9-991111-01 -O2 -G0 (the 2.9 release that puts nop;nop before div.s), linked unit
 * (part of the original libvu0 object). mode != 0: parallel light, else point light.
 * Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libvu0: unnamed helpers (func_002f45f0).
 */

/* ---- 0x2f45f0 */
typedef float V4[4] __attribute__((aligned(16)));
void func_002f45f0(V4 *m, float *lp, float a, float b, float c, int mode)
{
    if (mode) {
        float x = lp[0], y = lp[1], z = lp[2];
        float e = 1.0f - (a * x + b * y + c * z);
        m[0][0] = a * x + e;
        m[1][0] = b * x;
        m[2][0] = c * x;
        m[3][0] = -x;
        m[0][1] = a * y;
        m[1][1] = b * y + e;
        m[2][1] = c * y;
        m[3][1] = -y;
        m[0][2] = a * z;
        m[1][2] = b * z;
        m[2][2] = c * z + e;
        m[3][2] = -z;
        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = e - 1.0f;
    } else {
        float x = lp[0], y = lp[1], z = lp[2];
        float d = a * x + b * y + c * z;
        float f = -1.0f / d;
        m[0][0] = f * (a * x - d);
        m[1][0] = f * (b * x);
        m[2][0] = f * (c * x);
        m[3][0] = f * -x;
        m[0][1] = f * (a * y);
        m[1][1] = f * (b * y - d);
        m[2][1] = f * (c * y);
        m[3][1] = f * -y;
        m[0][2] = f * (a * z);
        m[1][2] = f * (b * z);
        m[2][2] = f * (c * z - d);
        m[3][2] = f * -z;
        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = f * -d;
    }
}
