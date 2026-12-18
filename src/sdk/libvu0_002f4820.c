/* libvu0_002f4820.c: Sony PS2 Runtime Library 3.0.0 libvu0: copy x, y, z of a vector, 0x2f4820-0x2f483c.
 * ee-gcc 2.9-991111 -O2 -G0, linked unit (part of the original libvu0 object).
 * Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libvu0: vec3_copy.
 */

/* ---- 0x2f4820 */
void vec3_copy(float *v0, float *v1)
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
}
