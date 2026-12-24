// Functions of bshavok/bhkCharacterPointCollector in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141e1ae70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_bhkCharacterPointCollector_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define BSTARRAY_SPECIAL_MEMBERS

extern const hkSingleFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult() : m_hitResult(0)
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    __forceinline hknpCollisionQueryCollector() throw() : m_hints(0) { m_earlyOutThreshold.m_real = g_vectorfConstants_34_m128_f32_0; }
    virtual void reset() throw() = 0;
    virtual void addHit(const hknpCollisionResult& arResult) = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpAllHitsCollector() throw() { reset(); }
    virtual void reset() throw()
    {
        m_earlyOutThreshold.m_real = g_vectorfConstants_34_m128_f32_0;
        m_hits.clear();
    }
    virtual void addHit(const hknpCollisionResult& arResult);

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    BSTAlignedHeapArrayAllocatorBase() throw();
    ~BSTAlignedHeapArrayAllocatorBase() throw();

    void* pBuffer;
    hkUint32 uiBufferSize;
};

template <int Align>
struct BSTAlignedHeapArrayAllocator
{
    typedef BSTAlignedHeapArrayAllocatorBase Allocator;
};

template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase
{
public:
    ~BSTArray() throw();
};

class bhkWorld;

class bhkCharacterPointCollector : public hknpAllHitsCollector
{
public:
    struct CollisionData;

    bhkCharacterPointCollector(hknpBodyId aCharBodyId, bhkWorld* apWorld, bhkCharacterPointCollector* apStartCollector) throw();

    hknpBodyId CharBodyId;
    const bhkCharacterPointCollector* pStartCollector;
    const bhkWorld* pWorld;
    BSTArray<CollisionData, BSTAlignedHeapArrayAllocator<16>::Allocator> CollisionA;
};

// src: PC_PDB_2019 0x141e1ae70
bhkCharacterPointCollector::bhkCharacterPointCollector(hknpBodyId aCharBodyId, bhkWorld* apWorld,
    bhkCharacterPointCollector* apStartCollector) throw()
    : CharBodyId(aCharBodyId), pStartCollector(apStartCollector), pWorld(apWorld)
{
    reset();
}
}   // namespace ns_bhkCharacterPointCollector_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
