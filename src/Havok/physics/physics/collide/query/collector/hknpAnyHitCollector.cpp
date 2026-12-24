// Functions of Havok/physics/physics/collide/query/collector/hknpAnyHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14165d110
namespace ns_hknpAnyHitCollector_addHit {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    float m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    unsigned short m4c; // +0x4c
    uint8_t pad4e[0x2];
    int m50; // +0x50
    int m54; // +0x54
    void* m58; // +0x58
    int m60; // +0x60
    unsigned short m64; // +0x64
    uint8_t pad66[0x2];
    int m68; // +0x68
    int m6c; // +0x6c
    void* m70; // +0x70
    int m78; // +0x78
    int m7c; // +0x7c
    unsigned char m80; // +0x80
};

struct Object2
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    float m20; // +0x20
    uint8_t pad24[0x4];
    int m28; // +0x28
    unsigned short m2c; // +0x2c
    uint8_t pad2e[0x2];
    int m30; // +0x30
    int m34; // +0x34
    void* m38; // +0x38
    int m40; // +0x40
    unsigned short m44; // +0x44
    uint8_t pad46[0x2];
    int m48; // +0x48
    int m4c; // +0x4c
    void* m50; // +0x50
    int m58; // +0x58
    int m5c; // +0x5c
};

void hknpAnyHitCollector_addHit(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m40 > apArg2->m20)
    {
        apArg1->m20 = apArg2->m0;
        apArg1->m30 = apArg2->m10;
        (*(int*)&apArg1->m40) = (*(int*)&apArg2->m20);
        apArg1->m48 = apArg2->m28;
        apArg1->m4c = apArg2->m2c;
        apArg1->m50 = apArg2->m30;
        apArg1->m54 = apArg2->m34;
        apArg1->m58 = apArg2->m38;
        apArg1->m60 = apArg2->m40;
        apArg1->m64 = apArg2->m44;
        apArg1->m68 = apArg2->m48;
        apArg1->m6c = apArg2->m4c;
        apArg1->m70 = apArg2->m50;
        apArg1->m78 = apArg2->m58;
        apArg1->m7c = apArg2->m5c;
        (&apArg1->m80)[0] = 1;
        apArg1->m10 = _mm_setzero_ps();
    }
}
}   // namespace ns_hknpAnyHitCollector_addHit
