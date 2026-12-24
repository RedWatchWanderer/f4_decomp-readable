// Functions of game/ai/AttractionObjectLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140836480
namespace ns_SpecificItemCollector_ctor_CFilter {
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> hknpBodyId;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

extern const hkSingleFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionResult {
    struct BodyInfo {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = ~hkUint32(0);
            m_materialId = hknpMaterialId::invalid();
            m_collisionFilterInfo = 0;
            m_userData = 0;
        }

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    __forceinline hknpCollisionResult() { reset(); }
    __forceinline void reset()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 0;
        m_hitFlags = 0;
        m_fraction = 3.402820018375656e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkPadSpu<hkUint32> m_queryType;
    hkPadSpu<hkUint32> m_hitFlags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    __forceinline hknpCollisionQueryCollector()
        : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::convert(g_vectorfConstants_34_m128_f32_0))
    {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

protected:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    __forceinline hknpClosestHitCollector() { reset(); }
    __forceinline void reset() override
    {
        m_earlyOutThreshold = hkSimdFloat32::convert(g_vectorfConstants_34_m128_f32_0);
        m_hit.reset();
        m_hasHit = false;
    }
    void addHit(const hknpCollisionResult& hit) override;
    bool hasHit() const override;
    int getNumHits() const override;
    const hknpCollisionResult* getHits() const override;

private:
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class CFilter {
public:
    CFilter() : uiFilter(0) {}

private:
    unsigned int uiFilter;
};

class SpecificItemCollector : public hknpClosestHitCollector {
public:
    SpecificItemCollector(CFilter& arFilter);
    void addHit(const hknpCollisionResult& hit) override;

protected:
    void Init(CFilter& arFilter);

private:
    CFilter iFilter;
    float fMinHitFraction;
};

// src: PC_PDB_2019 0x140836480
SpecificItemCollector::SpecificItemCollector(CFilter& arFilter)
{
    Init(arFilter);
}
}   // namespace ns_SpecificItemCollector_ctor_CFilter
