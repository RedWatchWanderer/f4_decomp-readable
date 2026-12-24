// Functions of shared/havok/RagdollFurnitureListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>

// @f4 0x14063af40
namespace ns_RagdollFurnitureModifier_manifoldProcessCallback {
// RagdollFurnitureModifier::manifoldProcessCallback: for the non-ragdoll body of a contact, flags the manifold's
// collision cache as "resting" (0x200) unless the body is dynamic and still moving.
// src: symbol map (?manifoldProcessCallback@RagdollFurnitureModifier@@UEAAX...@Z)

class hknpSimulationThreadContext;
class hknpModifierSharedData;

struct hknpMotion
{
    uint8_t unk00[0x40];
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;
};

struct hknpBody
{
    uint8_t unk00[0x40];
    uint32_t m_flags;
};

struct hknpCdBody
{
    const hknpBody* m_body;
    void* unk08;
    const hknpMotion* m_motion;
};

struct hknpCollisionCache
{
    uint8_t unk00[0x24];
    uint32_t m_flags;
};

struct hknpManifold
{
    uint8_t unk00[0xa8];
    hknpCollisionCache* m_collisionCache;
};

extern const __m128 g_vectorfConstants_2_m128_f32_0;   // the zero vector
extern const __m128 xmm_3dcccccd3dcccccd3dcccccd3dcccccd;   // linear velocity tolerance
extern const __m128 xmm_40000000400000004000000040000000;   // angular velocity tolerance

// True when x, y and z of a and b differ by at most eps.
inline bool AllEqual3(__m128 a, __m128 b, __m128 eps)
{
    __m128i d = _mm_castps_si128(_mm_sub_ps(a, b));
    __m128 absDiff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(d, 1), 1));
    return (_mm_movemask_ps(_mm_cmple_ps(absDiff, eps)) & 7) == 7;
}

class RagdollFurnitureModifier
{
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& tl, const hknpModifierSharedData& sharedData,
                                         const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

void RagdollFurnitureModifier::manifoldProcessCallback(const hknpSimulationThreadContext& tl,
                                                       const hknpModifierSharedData& sharedData,
                                                       const hknpCdBody& cdBodyA, const hknpCdBody& cdBodyB,
                                                       hknpManifold* __restrict manifold)
{
    const hknpCdBody* body = &cdBodyA;
    if (cdBodyA.m_body->m_flags & 0x20000)
        body = &cdBodyB;
    uint32_t flags = body->m_body->m_flags;
    if (~(flags >> 17) & 1)
    {
        if ((flags & 8) && !(AllEqual3(body->m_motion->m_linearVelocity, g_vectorfConstants_2_m128_f32_0, xmm_3dcccccd3dcccccd3dcccccd3dcccccd) &&
                             AllEqual3(body->m_motion->m_angularVelocity, g_vectorfConstants_2_m128_f32_0, xmm_40000000400000004000000040000000)))
            manifold->m_collisionCache->m_flags &= ~0x200u;
        else
            manifold->m_collisionCache->m_flags |= 0x200;
    }
}
}   // namespace ns_RagdollFurnitureModifier_manifoldProcessCallback

// @f4 0x14063aff0
namespace ns_RagdollFurnitureModifier_SetRagdollInFurnitureForScene {
void BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(void* b, const bool* flag);

void RagdollFurnitureModifier_SetRagdollInFurnitureForScene(void* unused, void* b, bool flag)
{
    bool copy = flag;
    BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(b, &copy);
}
}   // namespace ns_RagdollFurnitureModifier_SetRagdollInFurnitureForScene
