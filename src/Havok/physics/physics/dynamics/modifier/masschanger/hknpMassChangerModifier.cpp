// Functions of Havok/physics/physics/dynamics/modifier/masschanger/hknpMassChangerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstddef>

// @f4 0x14177e840
namespace ns_hknpMassChangerModifier_manifoldProcessCallback {
class hknpSimulationThreadContext;
class hknpModifierSharedData;

class hkHalf {
public:
    operator float() const
    {
        int bits = static_cast<int>(m_value) << 16;
        return *reinterpret_cast<const float*>(&bits);
    }

    int16_t m_value;
};

struct hknpMaterial {
    uint8_t unk00[0x24];
    uint8_t m_massChangerCategory;      // +0x24
    uint8_t unk25;
    hkHalf m_massChangerHeavyObjectFactor; // +0x26
};

struct hknpCdBody {
    void* unk00[4];
    const hknpMaterial* m_material; // +0x20
};

struct hknpManifold {
    uint8_t unk00[0xe0];
    __m128 m_massChangerScaleA; // +0xE0
    __m128 m_massChangerScaleB; // +0xF0
};

class hknpModifier {
public:
    virtual ~hknpModifier();
};

class hknpMassChangerModifier : public hknpModifier {
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                         const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB, hknpManifold* manifold);
};

// Scales the contact masses so the debris body of a debris/heavy pair yields to the other body.
void hknpMassChangerModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl,
                                                      const hknpModifierSharedData& sharedData,
                                                      const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
                                                      hknpManifold* manifold)
// src: PC_PDB_2019 0x14177e840
{
    bool debrisA = cdBodyA.m_material->m_massChangerCategory == 1;
    bool debrisB = cdBodyB.m_material->m_massChangerCategory == 1;
    const hknpMaterial* heavy = debrisB ? cdBodyA.m_material : cdBodyB.m_material;
    float factor = heavy->m_massChangerHeavyObjectFactor;
    float ratio = (factor - 1.0f) / (factor + 1.0f);
    __m128 debrisScale = _mm_set1_ps(1.0f + ratio);
    __m128 heavyScale = _mm_set1_ps(1.0f - ratio);
    if (debrisA) {
        manifold->m_massChangerScaleA = debrisScale;
        manifold->m_massChangerScaleB = heavyScale;
    } else if (debrisB) {
        manifold->m_massChangerScaleA = heavyScale;
        manifold->m_massChangerScaleB = debrisScale;
    }
}
}   // namespace ns_hknpMassChangerModifier_manifoldProcessCallback
