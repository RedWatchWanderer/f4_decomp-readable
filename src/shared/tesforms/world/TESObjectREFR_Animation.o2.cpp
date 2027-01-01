// Functions of shared/tesforms/world/TESObjectREFR_Animation in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>
#include <new>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/NiCamera.h"
#include "ENUM_FORM_ID.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

// @f4 0x140430ae0  shared/tesforms/world/TESObjectREFR_Animation.cpp:95
namespace ns_TESObjectREFR_InitAnimation {
extern "C" {
extern __declspec(thread) int etMemContextS;
}

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct NiNode;

struct NiAVObjectVtable {
    void* slot00[4];
    NiNode* (*getNode)(void* object);
};

struct NiAVObject {
    NiAVObjectVtable* vtable;
};

struct NiNode {
    NiAVObjectVtable* vtable;
};


struct TESObjectREFR;

struct TESObjectREFRVtable {
    void* slot00[143];
    bool (*populateGraphProjectsToLoad)(TESObjectREFR* object, NiNode* node, void* updateData);
    void* slot80[18];
    void** (*getBiped)(TESObjectREFR* object);
};

struct TESObjectREFR {
    TESObjectREFRVtable* vtable;
    unsigned char gap08[8];
    uint32_t iFormFlags;
    unsigned char gap14[6];
    uint8_t cFormType;
    unsigned char gap1b[0x2d];
    IAnimationGraphManagerHolder graphManagerHolder;

protected:
    void InitAnimation(); // src: PC_PDB_2019 0x140430ae0
};

struct NiUpdateData {
    float fTime;
    uint32_t gap04;
    NiCamera* pCamera;
    uint32_t flags;
    uint32_t renderObjects;
    BSTArrayBase fadeNodeDepth;
};

struct AllocFunctor {
    void* vftable;
    void* allocator;
};

struct AllocationContext {
    uint32_t previous;
};

NiAVObject* TESObjectREFR_Get3D(TESObjectREFR* object);
bool TESObjectREFR_GetEditorDead(TESObjectREFR* object);
bool IAnimationGraphManagerHolder_HasAnimationGraphManager(IAnimationGraphManagerHolder* holder);
void BSTArrayBase_ctor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, void* functor, uint32_t count, uint32_t itemSize);
bool IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray(IAnimationGraphManagerHolder* holder, void* updateData);
void BSScrapArrayAllocator_Deallocate(void* allocatorContext);
void BSTArrayBase_dtor(BSTArrayBase* array);
void IAnimationGraphManagerHolder_SetAnimationGraphTargets(IAnimationGraphManagerHolder* holder, bool enable);
bool TESObjectREFR_InitKFAnimation(TESObjectREFR* object, NiNode* node);
void NiAVObject_Update(NiNode* node, NiUpdateData* updateData);
void TESForm_ForceChange(TESObjectREFR* object, uint32_t changeFlags);
bool TESObjectREFR_IsEditorMarker(TESObjectREFR* object);
void TESObjectREFR_ReplaceModel(TESObjectREFR* object);

void TESObjectREFR::InitAnimation()
{
    AllocationContext context;
    uint32_t flags = iFormFlags;
    TESObjectREFR* self = this;
    if (((unsigned char)(flags >> 5) & 1) != 0)
        return;

    NiAVObject* pobj = TESObjectREFR_Get3D(self);
    if (pobj != nullptr)
    {
        NiNode* obj3D = pobj->vtable->getNode(pobj);
        if (obj3D != nullptr && !TESObjectREFR_GetEditorDead(self))
        {
            bool bgraphManagerCreated = IAnimationGraphManagerHolder_HasAnimationGraphManager(&self->graphManagerHolder);
            NiUpdateData updateData;
            if (!bgraphManagerCreated)
            {
                context.previous = etMemContextS;
                etMemContextS = 115;

                *(uint64_t*)&updateData = 0;
                *((uint64_t*)&updateData + 1) = 0;
                *(uint32_t*)((unsigned char*)&updateData + 0x10) = 0;
                BSTArrayBase_ctor(&updateData.fadeNodeDepth);

                AllocFunctor functor;
                functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &updateData;
                BSTArrayBase_InitialReserve(&updateData.fadeNodeDepth, &functor, 2, 0x118);

                if (self->vtable->populateGraphProjectsToLoad(self, obj3D, &updateData))
                    bgraphManagerCreated = IAnimationGraphManagerHolder_CreateAnimationGraphManager_BSScrapArray(&self->graphManagerHolder, &updateData);

                if (updateData.pCamera != nullptr)
                {
                    size_t count = updateData.fadeNodeDepth.size;
                    if ((uint32_t)count != 0)
                    {
                        uint64_t* targetFlags = (uint64_t*)((unsigned char*)updateData.pCamera + 0x108);
                        do
                        {
                            if (*targetFlags != 0)
                                *targetFlags = 0;
                            targetFlags += 35;
                            --count;
                        } while (count != 0);
                    }
                    BSScrapArrayAllocator_Deallocate(&updateData);
                    updateData.fadeNodeDepth.size = 0;
                }
                BSTArrayBase_dtor(&updateData.fadeNodeDepth);
                etMemContextS = context.previous;
            }

            if (bgraphManagerCreated)
                IAnimationGraphManagerHolder_SetAnimationGraphTargets(&self->graphManagerHolder, true);

            if (!bgraphManagerCreated)
            {
                if (TESObjectREFR_InitKFAnimation(self, obj3D))
                    goto forceChange;
            }
            else
            {
                TESObjectREFR* actor = (self->cFormType == ACHR_ID) ? self : nullptr;
                if (actor == nullptr)
                {
                    updateData.pCamera = nullptr;
                    updateData.flags = 0x200;
                    updateData.renderObjects = 0;
                    updateData.fadeNodeDepth.size = 0;
                    updateData.fTime = 0.0f;
                    NiAVObject_Update(obj3D, &updateData);
                }
            }

            if (bgraphManagerCreated)
            {
        forceChange:
                TESForm_ForceChange(self, 0x10000000);
            }
        }
    }

    void** biped = self->vtable->getBiped(self);
    if (*biped != nullptr && !TESObjectREFR_IsEditorMarker(self))
        TESObjectREFR_ReplaceModel(self);
}
}   // namespace ns_TESObjectREFR_InitAnimation

// @f4 0x1404334f0  bscore/BSTArray.inl:584
struct BSActiveGraphIfInactiveEvent;
template unsigned int BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<BSActiveGraphIfInactiveEvent>* const&);

// @f4 0x1404335f0  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BSActiveGraphIfInactiveEvent;
template unsigned int BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1404338f0  bscore/bstevent.h:131
struct BSAnimationGraphEvent;
template void BSTEventSource<BSAnimationGraphEvent>::RegisterSink(BSTEventSink<BSAnimationGraphEvent>*);

// @f4 0x140433b90  bscore/bstevent.h:166
struct BSActiveGraphIfInactiveEvent;
template void BSTEventSource<BSActiveGraphIfInactiveEvent>::UnregisterSink(BSTEventSink<BSActiveGraphIfInactiveEvent>*);

// @f4 0x140433d30  bscore/bstevent.h:166
struct BSAnimationGraphEvent;
template void BSTEventSource<BSAnimationGraphEvent>::UnregisterSink(BSTEventSink<BSAnimationGraphEvent>*);
