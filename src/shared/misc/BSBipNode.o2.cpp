// Functions of shared/misc/BSBipNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiTransform.h"

// @f4 0x1401c9c60  shared/misc/BSBipNode.cpp:156
namespace ns_BSTransCon_RemoveControlledItems {
// A polymorphic element whose fourth virtual returns the object holding its
// children.  src: reasoned name
struct ChildHolder {
    char pad00[0x128];
    void** children;   // +0x128
    char pad30[2];
    uint16_t count;    // +0x132
};

// A polymorphic element; slot 4 (offset 0x20) returns its child holder.
// src: reasoned name
struct NiAVObject {
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual ChildHolder* GetChildren();
};

// The owner keeps an array of elements at +0x50 with a word count at +0x58.
// src: PDB 1.10.155 (name)
struct BSTransCon {
    char pad00[0x50];
    NiAVObject** m_ppkTargets;  // +0x50
    uint16_t m_usNumInterps;      // +0x58
};

// The reserved "no slot" index compared against the found index.
// src: reasoned name
extern "C" uint16_t NiInterpController_INVALID_INDEX;

// Removes the element from the owner's array and walks its children the same
// way.  src: reasoned name
extern "C" void BSTransCon_RemoveControlledItems(BSTransCon* self, NiAVObject* apObject)
{
    if (apObject == NULL)
        return;

    uint16_t m_usNumInterps = self->m_usNumInterps;
    for (uint16_t i = 0; i < m_usNumInterps; ++i)
    {
        if (self->m_ppkTargets[i] == apObject)
        {
            if (i != NiInterpController_INVALID_INDEX)
                self->m_ppkTargets[i] = NULL;
            break;
        }
    }

    ChildHolder* holder = apObject->GetChildren();
    if (holder != NULL)
    {
        for (uint32_t j = 0; j < holder->count; ++j)
            BSTransCon_RemoveControlledItems(self, static_cast<NiAVObject*>(holder->children[j]));
    }
}
}   // namespace ns_BSTransCon_RemoveControlledItems

// @f4 0x1401c9d20  shared/misc/BSBipNode.cpp:189
namespace ns_BSTransCon_RemoveTreadControlledItems {
struct NiRTTI;
struct NiNode;
struct NiAVObject;
struct NiTimeController;
struct NiExtraDataContainer;
struct NiCollisionObject;

struct NiObject
{
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    uint32_t referenceCount;
};



struct NiAVObject : NiObject
{
    const void* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uintptr_t uiUserData;
    float fFadeAmount;
    int8_t eMultType;
    int8_t cMeshLODFadingLevel;
    int8_t ucCurrentMeshLODLevel;
    int8_t ucPreviousMeshLODLevel;
};

struct ChildArray
{
    const void* vtable;
    NiAVObject** entries;
    uint16_t capacity;
    uint16_t length;
};

struct NiNode : NiAVObject
{
    ChildArray children;
};


struct AnimationTargets;
extern uint16_t NiInterpController_INVALID_INDEX;

uint16_t BSMultiTargetTreadTransfController_GetInterpolatorTargetIndex(AnimationTargets* targets, NiAVObject* object);
void BSMultiTargetTreadTransfController_SetInterpolatorTarget(AnimationTargets* targets, uint16_t index, NiAVObject* replacement);

void BSTransCon_RemoveTreadControlledItems(AnimationTargets* targets, NiAVObject* apObject)
{
    if (apObject)
    {
        const uint16_t index = BSMultiTargetTreadTransfController_GetInterpolatorTargetIndex(targets, apObject);
        if (index != NiInterpController_INVALID_INDEX)
            BSMultiTargetTreadTransfController_SetInterpolatorTarget(targets, index, 0);

        if (NiNode* node = apObject->IsNode())
        {
            for (uint32_t child = 0; child < node->children.length; ++child)
                BSTransCon_RemoveTreadControlledItems(targets, node->children.entries[child]);
        }
    }
}
}   // namespace ns_BSTransCon_RemoveTreadControlledItems
