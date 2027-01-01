// Functions of shared/havok/RagdollFurnitureListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <string.h>
#include "NiExtraData.h"
#include "NiObject.h"
#include "Setting.h"
#include "havok_base.h"
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "enums/BSVisit.h"

// @f4 0x14063af40  shared/havok/RagdollFurnitureListener.cpp:51
namespace ns_RagdollFurnitureModifier_manifoldProcessCallback {
// RagdollFurnitureModifier::manifoldProcessCallback: for the non-ragdoll body of a contact, flags the manifold's
// collision cache as "resting" (0x200) unless the body is dynamic and still moving.
// src: symbol map (?manifoldProcessCallback@RagdollFurnitureModifier@@UEAAX...@Z)

class hknpSimulationThreadContext;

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
    hknpBodyQuality* m_quality;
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
                                                       const hknpCdBody& arCdBodyA, const hknpCdBody& arCdBodyB,
                                                       hknpManifold* __restrict apManifold)
{
    const hknpCdBody* rCdBody = &arCdBodyA;
    if (arCdBodyA.m_body->m_flags & 0x20000)
        rCdBody = &arCdBodyB;
    uint32_t flags = rCdBody->m_body->m_flags;
    if (~(flags >> 17) & 1)
    {
        if ((flags & 8) && !(AllEqual3(rCdBody->m_motion->m_linearVelocity, g_vectorfConstants_2_m128_f32_0, xmm_3dcccccd3dcccccd3dcccccd3dcccccd) &&
                             AllEqual3(rCdBody->m_motion->m_angularVelocity, g_vectorfConstants_2_m128_f32_0, xmm_40000000400000004000000040000000)))
            apManifold->m_collisionCache->m_flags &= ~0x200u;
        else
            apManifold->m_collisionCache->m_flags |= 0x200;
    }
}
}   // namespace ns_RagdollFurnitureModifier_manifoldProcessCallback

// @f4 0x14063aff0  shared/havok/RagdollFurnitureListener.cpp:28
void BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(void* b, const bool* flag);

void RagdollFurnitureModifier_SetRagdollInFurnitureForScene(void* unused, void* arObject, bool abInFurniture)
{
    bool copy = abInFurniture;
    BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(arObject, &copy);
}

// @f4 0x14063b030  shared/havok/RagdollFurnitureListener.cpp:30
namespace ns_RagdollFurnitureListener_lambda_cf1d6310_operator_call {
struct Local10;
struct hknpBodyId;
struct Object;
struct hknpBody;

struct Local10
{
	char pad00[0x8];
};

struct hknpBodyId
{
	unsigned int m_value;
};

struct Object
{
	unsigned char abInFurniture;
};

struct hknpBody
{
	char pad00[0x40];
	unsigned int m_flags;
};

hknpBodyId* bhkNPCollisionObject_GetBodyId(unsigned __int64, void*);
hknpBody* bhkNPCollisionObject_AccessBody(unsigned __int64);

unsigned int RagdollFurnitureListener_lambda_cf1d6310_operator_call(Object* apThis, unsigned __int64 apColObj)
{
	Local10 kLocal10;
	if (apColObj)
	{
	hknpBodyId* bodyId = bhkNPCollisionObject_GetBodyId(apColObj, &kLocal10);
	if (bodyId->m_value != 0x7fffffff)
	{
	hknpBody* accessBody = bhkNPCollisionObject_AccessBody(apColObj);
	if (accessBody)
	{
	if (apThis->abInFurniture)
	{
	accessBody->m_flags = accessBody->m_flags | 0x20000;
	return BSVisit::Continue;
	}
	accessBody->m_flags = accessBody->m_flags & 0xfffdffff;
	}
	}
	}
	return BSVisit::Continue;
}
}   // namespace ns_RagdollFurnitureListener_lambda_cf1d6310_operator_call

// @f4 0x14063b0a0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*IsNode)(Node* self);
    void* slots_28_c7[20];
    void* (*IsbhkNPCollisionObject)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int RagdollFurnitureListener_lambda_cf1d6310_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(Node* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        Node* pcolObj = apAVObject->child;
        if (pcolObj && pcolObj->vtable->IsbhkNPCollisionObject(pcolObj)) {
            econtrol = RagdollFurnitureListener_lambda_cf1d6310_operator_call(visitor, pcolObj);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            Node* pnode = apAVObject->vtable->IsNode(apAVObject);
            if (pnode) {
                unsigned int icount = pnode->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    Node* item = pnode->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cf1d6310
