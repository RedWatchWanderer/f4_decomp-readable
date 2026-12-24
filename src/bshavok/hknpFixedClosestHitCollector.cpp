// Functions of bshavok/hknpFixedClosestHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <cstdint>
#include <intrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x141e1a950
namespace ns_hknpFixedClosestHitCollector_hasHit {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};


bool hknpFixedClosestHitCollector_hasHit(Object* apArg1)
{
    return (apArg1->m28 != 0);
}
}   // namespace ns_hknpFixedClosestHitCollector_hasHit

// @f4 0x141e1a960
namespace ns_hknpFixedClosestHitCollector_getNumHits {
// src: PC_PDB_2019 0x141e1a960
class hknpFixedClosestHitCollector {
public:
    virtual int getNumHits() const;
};

int hknpFixedClosestHitCollector::getNumHits() const
{
    return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x28);
}
}   // namespace ns_hknpFixedClosestHitCollector_getNumHits

// @f4 0x141e1a970
namespace ns_hknpFixedClosestHitCollector_getHits {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hknpFixedClosestHitCollector_getHits();
};

// hknpFixedClosestHitCollector_getHits: returns the pointer stored at offset 0x20 of the object.
void * Object20::hknpFixedClosestHitCollector_getHits()
{
    return this->unk20;
}
}   // namespace ns_hknpFixedClosestHitCollector_getHits

// @f4 0x141e1a980
namespace ns_hknpFixedClosestHitCollector_reset {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern __m128 g_vectorfConstants_34_m128_f32_0;

struct hknpFixedClosestHitCollector
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
    __m128 unknown010;
    uint64_t unknown020;
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
    uint32_t unknown034;
};

void hknpFixedClosestHitCollector_reset(hknpFixedClosestHitCollector* object)
{
    object->unknown028 = 0;
    __m128 value = g_vectorfConstants_34_m128_f32_0;
    object->unknown008 = 0;
    object->unknown030 = 0x7fffffff;
    object->unknown010 = value;
}
}   // namespace ns_hknpFixedClosestHitCollector_reset
