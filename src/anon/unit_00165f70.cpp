/*
 * System overview: one query of the octree collision file (dk::OctCollFile).
 * What it does in the game: dk::OctCollFile::selectOcclusionFrustum collects the collision polygons
 *   that fall inside an occlusion frustum: for each candidate triangle it builds a prism and its
 *   planes and writes the hits to an output list with a count. Probably used to decide what blocks
 *   the camera's view.
 * Connections: the occlusion objects (dk::ObjOcc, unit_00165db8.cpp) and the rest of the collision
 *   file code in unit_001664c0.cpp.
 */
// Unit 0x165f70-0x166148: polygon gather (one function). 0x166148 (whole asm, batch_w3933.s) follows; the
// rest of the file is unit_001664c0.cpp.
#include "../common/types.h"

// ---- 00165f70 from src/anon/batch_w1964.cpp
namespace n00165f70 {
struct V5 { f32 x, y, z, w; V5() {} ~V5() {} } __attribute__((aligned(16)));
struct P5 { f32 x, y, z, d; } __attribute__((aligned(16)));
struct X5 { u8 b[32]; } __attribute__((aligned(16)));
struct G5 { u8 p[28]; u16 start, end; };
struct I5 { u8 p[12]; u16 start, end; u8 flag; u8 q[3]; };
struct T5 { u8 p[10]; u16 idx; u8 q[4]; };
struct O5 {
    s32 f0;
    G5* grp;        
    I5* item;       
    T5* tri;        
    s32 f10, f14;
    P5* pl;          
    s32 f1c;
    s32 n;           
};
void dk__OctCollFile__createPolygon(O5*, T5*, X5*) asm("dk__OctCollFile__createPolygon");
void poly_to_prism_vertices(X5*, V5*) asm("poly_to_prism_vertices");
s32 mat4_transform_vecs(void*, V5*) asm("mat4_transform_vecs");
void pyramid_corners_to_planes(u8*, P5*, V5*) asm("pyramid_corners_to_planes");
static inline __attribute__((always_inline)) f32 dot(const P5* a, const P5* b) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(r) : "r"(a), "r"(b) : "$8", "memory");
    return r;
}
// Collects the collision polygons that fall inside an occlusion frustum: for each
// candidate triangle builds a prism and its planes and writes hits to `out`, counting
// them in `cnt`.
void dk__OctCollFile__selectOcclusionFrustum(O5* o, P5* p, u8* out, s32* cnt, void* a4) asm("dk__OctCollFile__selectOcclusionFrustum");
void dk__OctCollFile__selectOcclusionFrustum(O5* o, P5* p, u8* out, s32* cnt, void* a4) {
    V5 poly[8];
    X5 x;
    s32 n = o->n;
    for (s32 i = 0; i < n; i++) {
        G5* g = &o->grp[i];
        s32 je = g->end;
        s32 j = g->start;
        for (; j < je; j++) {
            I5* it = &o->item[j];
            if (it->flag) {
                s32 ke = it->end;
                s32 k = it->start;
                for (; k < ke; k++) {
                    T5* t = &o->tri[k];
                    P5* pl = &o->pl[t->idx];
                    if (dot(p, pl) + pl->d < 0.0f) continue;
                    dk__OctCollFile__createPolygon(o, t, &x);
                    poly_to_prism_vertices(&x, poly);
                    if (mat4_transform_vecs(a4, poly)) {
                        pyramid_corners_to_planes(out, p, poly);
                        out += 80;
                        (*cnt)++;
                    }
                }
            }
        }
    }
}
}  // namespace n00165f70

