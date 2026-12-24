// Functions of Havok/common/visualize/shape/hkDisplayCapsule in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141928e60
namespace ns_hkDisplayCapsule_ctor {
struct hkDisplayCapsule;
struct Object2;
struct Object3;

struct hkDisplayCapsule
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    int m60; // +0x60
    uint8_t pad64[0xc];
    __m128 m70; // +0x70
    __m128 m80; // +0x80
    float m_radius; // +0x90
    int m_numSides; // +0x94
    int m_numHeightSegments; // +0x98
};

struct Object2
{
    __m128 m0; // +0x0
};

struct Object3
{
    __m128 m0; // +0x0
};


extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;
extern unsigned char hkDisplayGeometry_vftable[];
extern unsigned char hkDisplayCapsule_vftable[];

hkDisplayCapsule* hkDisplayCapsule_ctor(hkDisplayCapsule* apThis, Object2* top, Object3* bottom, float radius, int numSides, int numHeightSegments)
{
    apThis->m8 = 0xffff0001;
    apThis->m10 = 0;
    apThis->m60 = 8;
    (&apThis->m0)[0] = hkDisplayGeometry_vftable;
    apThis->m20 = g_vectorfConstants_29_m128_f32_0;
    apThis->m30 = g_vectorfConstants_30_m128_f32_0;
    apThis->m40 = g_vectorfConstants_31_m128_f32_0;
    apThis->m50 = _mm_setzero_ps();
    (&apThis->m0)[0] = hkDisplayCapsule_vftable;
    apThis->m_numSides = numSides;
    apThis->m_numHeightSegments = numHeightSegments;
    apThis->m70 = (&top->m0)[0];
    __m128 value2 = (&bottom->m0)[0];
    apThis->m_radius = radius;
    apThis->m80 = value2;
    return apThis;
}
}   // namespace ns_hkDisplayCapsule_ctor

// @f4 0x141928ef0
namespace ns_hkDisplayCapsule_buildGeometry {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x58];
    Object2* __restrict m58;
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* __restrict m0;
    unsigned int m8;
    uint8_t padc[0x4];
    void* m10;
    int m18;
    unsigned int m1c;
    void* __restrict m20;
    int m28;
    int m2c;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
    uint8_t pad18[0x58];
    uint8_t m70;
    uint8_t pad71[0xf];
    uint8_t m80;
    uint8_t pad81[0xf];
    float m90;
    int m98;
    int m94;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkGeometry_vftable[];
extern unsigned char g_vectorfConstants_29_m128_f32_0[];
void hkGeometryUtils_createCapsuleGeometry(void*, void*, float, int, int, void*, Object3*);
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

void hkDisplayCapsule_buildGeometry(Object4* apArg1)
{
    Object3* __restrict value3;
    Object3* __restrict result2 = (Object3*)((Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->m58->vf1(0x30);
    if (0 != result2) {
        result2->m8 = 0xffff0001;
        result2->m0 = hkGeometry_vftable;
        (&result2->m1c)[0] = 0x80000000;
        (&result2->m10)[0] = 0;
        result2->m18 = 0;
        result2->m20 = 0;
        result2->m28 = 0;
        (&result2->m2c)[0] = 0x80000000;
        value3 = result2;
    } else {
        value3 = 0;
    }
    int value4 = apArg1->m98;
    float value5 = apArg1->m90;
    apArg1->m10 = value3;
    hkGeometryUtils_createCapsuleGeometry(&apArg1->m70, &apArg1->m80, value5, (apArg1->m94), value4, (g_vectorfConstants_29_m128_f32_0), value3);
}
}   // namespace ns_hkDisplayCapsule_buildGeometry
