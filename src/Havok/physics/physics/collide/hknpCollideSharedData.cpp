// Functions of Havok/physics/physics/collide/hknpCollideSharedData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418f2290  Havok/physics/physics/collide/hknpCollideSharedData.cpp:30
struct Source
{
    uint8_t unk000[0x170];
    void* m_spaceSplitter;
    uint8_t unk178[0x1e0 - 0x178];
    uint8_t m_collisionTolerance[16];
    uint8_t unk1f0[0x330 - 0x1f0];
    unsigned char m_solverInfo[0x140];
};

struct Result
{
    uint8_t unk00[8];
    void* m_spaceSplitter;
    uint8_t unk10[8];
    void* m_solverInfo;
    uint8_t m_collisionTolerance[16];
};

void hknpModifierSharedData_initSt(Result* result, Source* source)
{
    __m128 value = *(__m128*)source->m_collisionTolerance;
    result->m_solverInfo = source->m_solverInfo;
    result->m_spaceSplitter = source->m_spaceSplitter;
    *(__m128*)result->m_collisionTolerance = value;
}

// @f4 0x1418f22c0  Havok/physics/physics/collide/hknpCollideSharedData.cpp:16
struct Object;
struct hknpInternalCollideSharedData;

struct Object
{
    uint8_t pad0[0x20];
    void* m_bodyManager_m_bodies_m_data; // +0x20
    uint8_t pad28[0xb8];
    void* m_motionManager_m_motions_m_data; // +0xe0
    uint8_t pade8[0x88];
    void* m_spaceSplitter; // +0x170
    uint8_t pad178[0x8];
    unsigned char m180; // +0x180
    uint8_t pad181[0x5f];
    __m128 m_collisionTolerance; // +0x1e0
    uint8_t pad1f0[0x18];
    unsigned char m_contactCachingEnabled; // +0x208
    uint8_t pad209[0x7];
    unsigned char m_lastFrameContactData; // +0x210
    uint8_t pad211[0x11f];
    unsigned char m_solverInfo[0x140]; // +0x330
};

struct hknpInternalCollideSharedData
{
    void* m_lastFrameContactData; // +0x0
    void* m_spaceSplitter; // +0x8
    uint8_t pad10[0x8];
    void* __restrict m_solverInfo; // +0x18
    __m128 m_collisionTolerance; // +0x20
    void* m_bodies; // +0x30
    void* m_motions; // +0x38
    void* m_intSpaceUtil; // +0x40
    uint8_t pad48[0x20];
    unsigned int m_enableRebuildCollisionCaches1; // +0x68
    int m_enableRebuildCollisionCaches2; // +0x6c
};

hknpInternalCollideSharedData* hknpInternalCollideSharedData_ctor(hknpInternalCollideSharedData* apArg1, Object* __restrict apArg2)
{
    __m128 value = apArg2->m_collisionTolerance;
    apArg1->m_solverInfo = apArg2->m_solverInfo;
    void* spaceSplitter = apArg2->m_spaceSplitter;
    apArg1->m_collisionTolerance = value;
    apArg1->m_spaceSplitter = spaceSplitter;
    apArg1->m_intSpaceUtil = &apArg2->m180;
    auto t2 = apArg2->m_contactCachingEnabled;
    auto t1 = t2 ? &apArg2->m_lastFrameContactData : 0;
    apArg1->m_lastFrameContactData = t1;
    void* bodies = apArg2->m_bodyManager_m_bodies_m_data;
    apArg1->m_enableRebuildCollisionCaches1 = 0xffffffff;
    apArg1->m_bodies = bodies;
    void* motions = apArg2->m_motionManager_m_motions_m_data;
    apArg1->m_enableRebuildCollisionCaches2 = 0;
    apArg1->m_motions = motions;
    return apArg1;
}

// @f4 0x1418f2330  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hkBlockStream_char_operator_assign {
// src: PC_PDB_2019 0x1418f2330  void hkPadSpu<hknpBody*>::operator=(hknpBody* e)
struct hkPadSpu_hkBlockStream_char__ptr
{
    void* m_storage;                // 0x00
    void set(void* p);
};

void hkPadSpu_hkBlockStream_char__ptr::set(void* e)
{
    m_storage = e;
}
}   // namespace ns_hkPadSpu_hkBlockStream_char_operator_assign

// @f4 0x1418f2340  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hkIntSpaceUtil_operator_assign {
// src: PC_PDB_2019 0x1418f2340  void hkPadSpu<hkIntSpaceUtil*>::operator=(hkIntSpaceUtil* e)
struct hkPadSpu_hkIntSpaceUtil_ptr
{
    void* m_storage;                // 0x00
    void set(void* p);
};

void hkPadSpu_hkIntSpaceUtil_ptr::set(void* e)
{
    m_storage = e;
}
}   // namespace ns_hkPadSpu_hkIntSpaceUtil_operator_assign

// @f4 0x1418f2350  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hknpBody_operator_assign {
// src: PC_PDB_2019 0x1418f2350  void hkPadSpu<hknpMotion*>::operator=(hknpMotion* e)
struct hkPadSpu_hknpBody_ptr
{
    void* m_storage;                // 0x00
    void set(void* p);
};

void hkPadSpu_hknpBody_ptr::set(void* e)
{
    m_storage = e;
}
}   // namespace ns_hkPadSpu_hknpBody_operator_assign

// @f4 0x1418f2360  Havok/common/base/types/hkBaseTypes.h:863
namespace ns_hkPadSpu_hknpMotion_operator_assign {
// src: PC_PDB_2019 0x1418f2360  void hkPadSpu<hknpMotion*>::operator=(hknpMotion* e)
struct hkPadSpu_hknpMotion_ptr
{
    void* m_storage;                // 0x00
    void set(void* p);
};

void hkPadSpu_hknpMotion_ptr::set(void* e)
{
    m_storage = e;
}
}   // namespace ns_hkPadSpu_hknpMotion_operator_assign
