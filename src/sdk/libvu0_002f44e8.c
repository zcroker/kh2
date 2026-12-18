/* libvu0_002f44e8.c: Sony PS2 Runtime Library 3.0.0 libvu0: view-screen matrix, 0x2f44e8-0x2f45ec.
 * ee-gcc 2.9-991111-01 -O2 -G0 (the 2.9 release that puts nop;nop before div.s), linked unit
 * (part of the original libvu0 object).
 * Third-party code notice: this is a routine from Sony Computer
 * Entertainment's PlayStation 2 Runtime Library that the game links, rebuilt to match. It is not covered by
 * this project's MIT License. */
/*
 * System overview: Sony PS2 SDK rebuild, libvu0: sceVu0ViewScreenMatrix.
 */
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));
extern void sceVu0UnitMatrix(sceVu0FMATRIX m);
extern void sceVu0MulMatrix(sceVu0FMATRIX m0, sceVu0FMATRIX m1, sceVu0FMATRIX m2);

/* ---- 0x2f44e8 */
void sceVu0ViewScreenMatrix(sceVu0FMATRIX m, float scrz, float ax, float ay, float cx, float cy,
                            float zmin, float zmax, float nearz, float farz)
{
    float az, cz;
    sceVu0FMATRIX mt;

    cz = (-zmax * nearz + zmin * farz) / (-nearz + farz);
    az = farz * nearz * (-zmin + zmax) / (-nearz + farz);

    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;

    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;

    sceVu0MulMatrix(m, mt, m);
}
