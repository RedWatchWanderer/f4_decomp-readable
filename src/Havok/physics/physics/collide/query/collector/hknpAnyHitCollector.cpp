// Functions of Havok/physics/physics/collide/query/collector/hknpAnyHitCollector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14165d110
struct hknpAnyHitCollector;
struct hknpCollisionResult;

struct hknpAnyHitCollector
{
    uint8_t pad0[0x10];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    float m_hit_m_fraction; // +0x40
    uint8_t pad44[0x4];
    int m_hit_m_queryBodyInfo_m_bodyId; // +0x48
    unsigned short m_hit_m_queryBodyInfo_m_shapeMaterialId; // +0x4c
    uint8_t pad4e[0x2];
    int m_hit_m_queryBodyInfo_m_shapeKey; // +0x50
    int m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo; // +0x54
    void* m_hit_m_queryBodyInfo_m_shapeUserData; // +0x58
    int m_hit_m_hitBodyInfo_m_bodyId; // +0x60
    unsigned short m_hit_m_hitBodyInfo_m_shapeMaterialId; // +0x64
    uint8_t pad66[0x2];
    int m_hit_m_hitBodyInfo_m_shapeKey; // +0x68
    int m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo; // +0x6c
    void* m_hit_m_hitBodyInfo_m_shapeUserData; // +0x70
    int m_hit_m_queryType; // +0x78
    int m_hit_m_hitResult; // +0x7c
    unsigned char m_hasHit; // +0x80
};

struct hknpCollisionResult
{
    __m128 m0; // +0x0
    __m128 m10; // +0x10
    float m_fraction; // +0x20
    uint8_t pad24[0x4];
    int m_queryBodyInfo_m_bodyId; // +0x28
    unsigned short m_queryBodyInfo_m_shapeMaterialId; // +0x2c
    uint8_t pad2e[0x2];
    int m_queryBodyInfo_m_shapeKey; // +0x30
    int m_queryBodyInfo_m_shapeCollisionFilterInfo; // +0x34
    void* m_queryBodyInfo_m_shapeUserData; // +0x38
    int m_hitBodyInfo_m_bodyId; // +0x40
    unsigned short m_hitBodyInfo_m_shapeMaterialId; // +0x44
    uint8_t pad46[0x2];
    int m_hitBodyInfo_m_shapeKey; // +0x48
    int m_hitBodyInfo_m_shapeCollisionFilterInfo; // +0x4c
    void* m_hitBodyInfo_m_shapeUserData; // +0x50
    int m_queryType; // +0x58
    int m_hitResult; // +0x5c
};

void hknpAnyHitCollector_addHit(hknpAnyHitCollector* apArg1, hknpCollisionResult* apArg2)
{
    if (apArg1->m_hit_m_fraction > apArg2->m_fraction)
    {
        apArg1->m20 = apArg2->m0;
        apArg1->m30 = apArg2->m10;
        (*(int*)&apArg1->m_hit_m_fraction) = (*(int*)&apArg2->m_fraction);
        apArg1->m_hit_m_queryBodyInfo_m_bodyId = apArg2->m_queryBodyInfo_m_bodyId;
        apArg1->m_hit_m_queryBodyInfo_m_shapeMaterialId = apArg2->m_queryBodyInfo_m_shapeMaterialId;
        apArg1->m_hit_m_queryBodyInfo_m_shapeKey = apArg2->m_queryBodyInfo_m_shapeKey;
        apArg1->m_hit_m_queryBodyInfo_m_shapeCollisionFilterInfo = apArg2->m_queryBodyInfo_m_shapeCollisionFilterInfo;
        apArg1->m_hit_m_queryBodyInfo_m_shapeUserData = apArg2->m_queryBodyInfo_m_shapeUserData;
        apArg1->m_hit_m_hitBodyInfo_m_bodyId = apArg2->m_hitBodyInfo_m_bodyId;
        apArg1->m_hit_m_hitBodyInfo_m_shapeMaterialId = apArg2->m_hitBodyInfo_m_shapeMaterialId;
        apArg1->m_hit_m_hitBodyInfo_m_shapeKey = apArg2->m_hitBodyInfo_m_shapeKey;
        apArg1->m_hit_m_hitBodyInfo_m_shapeCollisionFilterInfo = apArg2->m_hitBodyInfo_m_shapeCollisionFilterInfo;
        apArg1->m_hit_m_hitBodyInfo_m_shapeUserData = apArg2->m_hitBodyInfo_m_shapeUserData;
        apArg1->m_hit_m_queryType = apArg2->m_queryType;
        apArg1->m_hit_m_hitResult = apArg2->m_hitResult;
        (&apArg1->m_hasHit)[0] = 1;
        apArg1->m10 = _mm_setzero_ps();
    }
}
