// Functions of Havok/animation/animation/animation/predictivecompressed/hkaPredictiveCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "havok_base.h"
#include <intrin.h>
#include <new>

// @f4 0x141fa3a80
namespace ns_hkaPredictiveCompressedAnimation_ctor_hkaAnimationBinding_hkaSkeleton {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    void* m38; // +0x38
    int m40; // +0x40
    unsigned int m44; // +0x44
    void* m48; // +0x48
    int m50; // +0x50
    unsigned int m54; // +0x54
    uint8_t pad58[0x28];
    void* m80; // +0x80
    int m88; // +0x88
    unsigned int m8c; // +0x8c
};

extern unsigned char hkaPredictiveCompressedAnimation_vftable[];
void hkaAnimation_ctor_hkaAnimation(void*, void*, void*);
void hkaPredictiveCompressedAnimation_build(void*, void*, void*, void*);
void hkaPredictiveCompressedAnimation_CompressionParams_dtor(void*);
void hkaPredictiveCompressedAnimation_CompressionParams_ctor(void*);

void* hkaPredictiveCompressedAnimation_ctor_hkaAnimationBinding_hkaSkeleton(Object2* apArg1, Object* apArg2, void* apArg3)
{
    unsigned char tmp[48];
    hkaAnimation_ctor_hkaAnimation(apArg1, apArg2->m18, apArg3);
    apArg1->m0 = hkaPredictiveCompressedAnimation_vftable;
    apArg1->m44 = 0x80000000;
    apArg1->m38 = 0;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m50 = 0;
    (&apArg1->m54)[0] = 0x80000000;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m8c = 0x80000000;
    hkaPredictiveCompressedAnimation_CompressionParams_ctor(tmp);
    hkaPredictiveCompressedAnimation_build(apArg1, apArg2, apArg3, tmp);
    hkaPredictiveCompressedAnimation_CompressionParams_dtor(tmp);
    return apArg1;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_ctor_hkaAnimationBinding_hkaSkeleton

// @f4 0x141fa3b20
namespace ns_hkaPredictiveCompressedAnimation_ctor_hkaPredictiveCompressedAnimationCtor {
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

class hkaAnimationBinding;
class hkaSkeleton;

class hkaAnimation
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    char pad[0x30];
protected:
    hkaAnimation(const hkaAnimation& other);
};

class hkaAnimationBinding
{
public:
    char pad[0x18];
    hkaAnimation* m_animation;
};

class hkaPredictiveCompressedAnimation : public hkaAnimation
{
public:
    struct CompressionParams;
    hkaPredictiveCompressedAnimation(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params);

    hkArray<unsigned char> m_compressedData;
    hkArray<unsigned short> m_intData;
    int m_intArrayOffsets[10];
    hkArray<float> m_floatData;
private:
    void build(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params);
};

// src: PC_PDB_2019 0x141fa3b20
hkaPredictiveCompressedAnimation::hkaPredictiveCompressedAnimation(const hkaAnimationBinding& binding, const hkaSkeleton& skeleton, const CompressionParams& params)
    : hkaAnimation(*binding.m_animation)
{
    build(binding, skeleton, params);
}
}   // namespace ns_hkaPredictiveCompressedAnimation_ctor_hkaPredictiveCompressedAnimationCtor

// @f4 0x141fa3bc0
namespace ns_hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaPredictiveCompressedAnimation_vftable[];
void hkaPredictiveCompressedAnimation_computeMaxCompressedBytesPerFrame(Object*, int);

void* hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkaPredictiveCompressedAnimation_vftable;
    if (apArg2 != 0)
    {
        hkaPredictiveCompressedAnimation_computeMaxCompressedBytesPerFrame(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag
