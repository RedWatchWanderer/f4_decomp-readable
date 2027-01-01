// Functions of shared/animation/BSLimbIKModifierUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkcdRay.h"
#include <intrin.h>

// @f4 0x14081c630  shared/animation/BSLimbIKModifierUtility.cpp:133
extern const float fBS2HkScaleSC_BSLimbIKModifierUtility; // fBS2HkScaleSC
extern const hkSimdFloat32 g_vectorfConstants_3_m128_f32_0; // hkVector4f 1.0f

class bhkPickData;

class bhkWorld
{
public:
    bool PickObject(bhkPickData& arData);
};

struct hknpQuery
{
    const void* m_filter;             // 0x00
    hkUint16 m_filterData;            // 0x08
    hkUint32 m_collisionFilterInfo;   // 0x0C
    const void* m_shapeTagCodec;      // 0x10
    hkUint8 m_levelOfDetail;          // 0x18

    __forceinline hknpQuery()
    {
        m_shapeTagCodec = 0;
        m_filter = 0;
        m_filterData = 0xFFFF;
        m_collisionFilterInfo = 0;
        m_levelOfDetail = 0;
    }
};

struct hknpRayCastQuery : public hknpQuery
{
    hkcdRay m_ray;                    // 0x20
    hkUint32 m_flags;                 // 0x50

    __forceinline hknpRayCastQuery()
        : m_flags(0)
    {
    }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;                 // 0x00
        hkUint16 m_shapeMaterialId;             // 0x04
        hkUint32 m_shapeKey;               // 0x08
        hkUint32 m_shapeCollisionFilterInfo; // 0x0C
        hkUlong m_shapeUserData;           // 0x10

        __forceinline void reset()
        {
            m_bodyId = 0x7FFFFFFF;
            m_shapeMaterialId = 0xFFFF;
            m_shapeKey = 0xFFFFFFFF;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;            // 0x00 (0x60)
    hkVector4f m_normal;              // 0x10 (0x70)
    float m_fraction;                 // 0x20 (0x80)
    BodyInfo m_queryBodyInfo;         // 0x28 (0x88)
    BodyInfo m_hitBodyInfo;           // 0x40 (0xA0)
    hkUlong m_userData;               // 0x58 (0xB8)

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_userData = 0;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class bhkPickData
{
public:
    hknpRayCastQuery npCastQuery;                 // 0x00
    hknpCollisionResult npResult;             // 0x60
    hkRefPtr<hkReferencedObject> spCastWorld;   // 0xC0
    hkUint64 CustomCollideLayers;                         // 0xC8
    hkUlong pnpCollector;                          // 0xD0
    hkUint32 eCollectorType;                         // 0xD8
    bool IncrementPickTime;                             // 0xDC
    bool AllowFailedPicks;                             // 0xDD
    bool bPickFailed;                             // 0xDE

    __forceinline bhkPickData()
        : pnpCollector(0)
        , eCollectorType(3)
        , IncrementPickTime(true)
        , AllowFailedPicks(true)
        , bPickFailed(false)
    {
    }

    __forceinline void SetRay(const hkVector4f& arStart, const hkVector4f& arEnd)
    {
        npCastQuery.m_ray.m_direction.setAll(fBS2HkScaleSC_BSLimbIKModifierUtility);
        npCastQuery.m_ray.m_direction.mul(arStart);
        hkVector4f start = npCastQuery.m_ray.m_direction;
        hkVector4f end;
        end.setAll(fBS2HkScaleSC_BSLimbIKModifierUtility);
        end.mul(arEnd);
        hkVector4f dir;
        dir.setSub(end, start);
        dir.setW(g_vectorfConstants_3_m128_f32_0);
        dir.zeroIfTrue(dir.equalZero());
        npCastQuery.m_ray.m_direction = dir;
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        npCastQuery.m_ray.m_invDirection = invDir;
        npCastQuery.m_ray.m_origin = start;
    }

    bool HasHit() const;
    float GetHitFraction() const;
};

class BSLimbIKModifierCastInfo
{
public:
    virtual ~BSLimbIKModifierCastInfo();
    hkUint32 m_layer;     // 0x08
    bhkWorld* m_world;    // 0x10
};

class BSLimbIKModifierUtility
{
private:
    virtual hkBool CastRayImpl(
        BSLimbIKModifierCastInfo* apCastInfo,
        const hkVector4f& arFromWS,
        const hkVector4f& arToWS,
        float& arHitFractionOut,
        hkVector4f& arNormalWSOut);
};

// src: PC_PDB_2019 0x14081c630
hkBool BSLimbIKModifierUtility::CastRayImpl(
    BSLimbIKModifierCastInfo* apCastInfo,
    const hkVector4f& arFromWS,
    const hkVector4f& arToWS,
    float& arHitFractionOut,
    hkVector4f& arNormalWSOut)
{
    bool bcastResult = false;
    bhkWorld* world = apCastInfo->m_world;
    if (world)
    {
        bhkPickData pickData;
        pickData.npCastQuery.m_collisionFilterInfo = apCastInfo->m_layer << 16;
        pickData.SetRay(arFromWS, arToWS);
        pickData.CustomCollideLayers = 0x000000010002200EULL;
        world->PickObject(pickData);
        bcastResult = pickData.HasHit();
        if (bcastResult)
        {
            arHitFractionOut = pickData.GetHitFraction();
            arNormalWSOut = pickData.npResult.m_normal;
            arNormalWSOut.normalize<3>();
        }
    }
    return bcastResult;
}
