// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiAVObject.h"
#include "types/BSFaceGenPendingHeadData.h"

// @f4 0x140679c10  shared/facegen/BSFaceGenManager.cpp:1045
namespace ns_BSFaceGenManager_UpdatePendingCustomizationTextures {
// BSFaceGenManager_UpdatePendingCustomizationTextures: per-frame update of a queued actor appearance request. Under the manager's lock and a global
// spin lock it steps a small state machine: starts the next request (copies the actor's tints and hands them to
// the builder), waits for the build, finishes it, or works through an indexed list of actors.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern __declspec(thread) uint32_t etMemContextS;
extern long UpdateLock_BSFaceGenManager;

struct Entry {
    virtual ~Entry();
};

struct TintArray : BSTArrayHeapAllocator, BSTArrayBase {
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayBase_dtor(BSTArrayBase* p);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* p);

struct Actor {
    uint8_t unk000[0x300];
    TintArray* tints;                // +0x300
};

struct PlayerData {
    uint8_t unk000[0xd00];
    TintArray* tints;                // +0xd00
};
extern PlayerData* pPlayer_2;
Actor* Actor_GetNPC(PlayerData* p);
void BGSCharacterTint_Entries_CopyFrom(TintArray* dst, TintArray* src);
void* TESNPC_GetTintingTemplate(Actor* actor);
void BGSCharacterTint_Entries_MakeContiguous(TintArray* dst, void* src);


struct PendingCustomizationData {
    Actor* actor;                    // +0x00
    void* unk08;                     // +0x08
    BSFaceGenPendingHeadData* owner;             // +0x10
    void (*callback)(void* arg);     // +0x18
    void* callbackArg;               // +0x20
    uint16_t unk28;                  // +0x28
    bool merged;                     // +0x2a
    void* builder;                   // +0x30
    PendingCustomizationData() : actor(0), unk08(0), owner(0), callback(0), callbackArg(0), unk28(0), merged(false), builder(0) {}
};
void BSFaceGenManager_PendingCustomizationData_operator_assign(PendingCustomizationData* dst, PendingCustomizationData* src);
void BSFaceGenManager_PendingCustomizationData_dtor(PendingCustomizationData* p);

bool BSFaceGenUtils_PollFaceCustomizationLoads(void* builder);
void BSFaceGenUtils_RenderFaceCustomizationTextures(void* builder, void* target);
void BSFaceGenUtils_GenerateFaceCustomizationForNPC(Actor* actor, TintArray* tints, void* a, void* b);
bool BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(Actor* actor, TintArray* tints, void* builder, void* target, uint32_t flags, bool queued);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unk);
void BSFaceGenUtils_FaceGenData_Reset(void* p);

struct BSFaceGenManager;
struct ManagerRef {
    BSFaceGenManager* __this;
};
bool BSFaceGenManager_lambda_dbaf74d6_operator_call(ManagerRef* ref, PendingCustomizationData* request);

struct BSFaceGenManager {
    uint8_t unk0000[0x80];
    uint8_t unk0080[0x3130];         // +0x80
    uint32_t PendingCustomizationOverflowA_Size;             // +0x31b0
    uint32_t unk31b4;
    PendingCustomizationData CurrentPendingCustomization;                 // +0x31b8
    PendingCustomizationData NextPendingCustomization;                    // +0x31f0
    BSSpinLock PendingCustomizationTextureUpdateLock;                 // +0x3228
    void* pCustomizationBuffer;                    // +0x3230
    uint8_t unk3238[0x240];          // +0x3238
    void* spCachedFaceGenData;               // +0x3478
    Actor** CachedNPCsA_pBuffer;                  // +0x3480
    uint8_t unk3488[0x10];
    int32_t uiCurrentPresetPreloading;                   // +0x3498
    uint32_t uiPresetPreloadingPivot;
    uint32_t ePendingState;                  // +0x34a0
    uint8_t unk34a4[0x55];
    bool bPlayerIsGeneratingTextures;                   // +0x34f9

    void BSFaceGenManager_UpdatePendingCustomizationTextures();
};
bool BSFaceGenManager_HasNextPendingCustomization(BSFaceGenManager* p);
void BSFaceGenManager_OnFinishUpdateCustomization(BSFaceGenManager* p, PendingCustomizationData* request);
int32_t BSFaceGenManager_GetNextPreloadingIndex(BSFaceGenManager* p, int32_t index);
uint32_t BSTCommonStaticMessageQueue_QCount(void* p);

struct ContextSave {
    explicit ContextSave(uint32_t value) : old(etMemContextS) { etMemContextS = value; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct TintIterator {
    Entry** p;
    TintIterator(Entry** at) : p(at) {}
    bool operator!=(const TintIterator& other) const { return p != other.p; }
    void operator++() { ++p; }
    Entry* operator*() const { return *p; }
};

static inline void ClearTints(TintArray* a)
{
    if (a->data) {
        a->Deallocate();
        a->size = 0;
    }
}

static inline void InitTints(TintArray* a)
{
    BSTArrayHeapAllocator_ctor(a);
    BSTArrayBase_ctor(a);
    a->size = 0;
}

static inline void GatherTints(TintArray* tints, Actor* actor)
{
    TintArray* src = actor == Actor_GetNPC(pPlayer_2) ? pPlayer_2->tints : actor->tints;
    if (src)
        BGSCharacterTint_Entries_CopyFrom(tints, src);
    BGSCharacterTint_Entries_MakeContiguous(tints, TESNPC_GetTintingTemplate(actor));
}

static inline void CancelRequest(PendingCustomizationData* r)
{
    if (r->owner)
        r->owner->bCustomizationPending = false;
    if (r->callback)
        r->callback(r->callbackArg);
}

void BSFaceGenManager::BSFaceGenManager_UpdatePendingCustomizationTextures()
{
    ContextSave context(0x4e);

    BSSpinLock* held = &PendingCustomizationTextureUpdateLock;
    BSSpinLock_Lock(held, 0);
    uint32_t spins = 0;
    if (_InterlockedCompareExchange(&UpdateLock_BSFaceGenManager, 1, 0) != 0) {
        do {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        } while (_InterlockedCompareExchange(&UpdateLock_BSFaceGenManager, 1, 0) != 0);
    }
    _mm_mfence();
    switch (ePendingState) {
    case 0: {
        ManagerRef popItem = { this };
        if (NextPendingCustomization.actor && NextPendingCustomization.unk08) {
            BSFaceGenManager_PendingCustomizationData_operator_assign(&CurrentPendingCustomization, &NextPendingCustomization);
            PendingCustomizationData empty;
            BSFaceGenManager_PendingCustomizationData_operator_assign(&NextPendingCustomization, &empty);
            BSFaceGenManager_PendingCustomizationData_dtor(&empty);
        } else if (!BSFaceGenManager_lambda_dbaf74d6_operator_call(&popItem, &CurrentPendingCustomization)) {
            goto list;
        }
        if (CurrentPendingCustomization.actor && CurrentPendingCustomization.unk08) {
            if (CurrentPendingCustomization.merged) {
                uint32_t extra = PendingCustomizationOverflowA_Size;
                for (uint32_t uimaxProc = BSTCommonStaticMessageQueue_QCount(unk0080) + extra; uimaxProc; --uimaxProc) {
                    if (!BSFaceGenManager_lambda_dbaf74d6_operator_call(&popItem, &NextPendingCustomization))
                        break;
                    if (NextPendingCustomization.actor != CurrentPendingCustomization.actor)
                        break;
                    BSFaceGenManager_PendingCustomizationData_operator_assign(&CurrentPendingCustomization, &NextPendingCustomization);
                    PendingCustomizationData empty;
                    BSFaceGenManager_PendingCustomizationData_operator_assign(&NextPendingCustomization, &empty);
                    BSFaceGenManager_PendingCustomizationData_dtor(&empty);
                    CurrentPendingCustomization.merged = true;
                }
            }
            TintArray tintingArray;
            InitTints(&tintingArray);
            Actor* actor = CurrentPendingCustomization.actor;
            GatherTints(&tintingArray, actor);
            if (CurrentPendingCustomization.merged) {
                BSFaceGenUtils_GenerateFaceCustomizationForNPC(CurrentPendingCustomization.actor, &tintingArray, 0, 0);
                BSFaceGenManager_OnFinishUpdateCustomization(this, &CurrentPendingCustomization);
                PendingCustomizationData empty;
                BSFaceGenManager_PendingCustomizationData_operator_assign(&CurrentPendingCustomization, &empty);
                BSFaceGenManager_PendingCustomizationData_dtor(&empty);
            } else if (BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(CurrentPendingCustomization.actor, &tintingArray, CurrentPendingCustomization.builder, pCustomizationBuffer, 0, false)) {
                ePendingState = 1;
                bPlayerIsGeneratingTextures = CurrentPendingCustomization.actor == Actor_GetNPC(pPlayer_2);
            } else {
                CancelRequest(&CurrentPendingCustomization);
                PendingCustomizationData empty;
                BSFaceGenManager_PendingCustomizationData_operator_assign(&CurrentPendingCustomization, &empty);
                BSFaceGenManager_PendingCustomizationData_dtor(&empty);
            }
            {
                TintIterator it(tintingArray.size == 0 ? 0 : (Entry**)tintingArray.data);
                TintIterator end(tintingArray.size == 0 ? 0 : (Entry**)tintingArray.data + tintingArray.size);
                auto destroy = [&]() {
                    if (*it)
                        delete *it;
                };
                for (; it != end; ++it)
                    destroy();
                ClearTints(&tintingArray);
                ClearTints(&tintingArray);
                BSTArrayBase_dtor(&tintingArray);
                BSTArrayHeapAllocator_dtor(&tintingArray);
            }
            break;
        }
    list:
        if (uiCurrentPresetPreloading != -1) {
            uiCurrentPresetPreloading = BSFaceGenManager_GetNextPreloadingIndex(this, uiCurrentPresetPreloading);
            if (uiCurrentPresetPreloading != -1) {
                Actor* actor = CachedNPCsA_pBuffer[(uint32_t)uiCurrentPresetPreloading];
                TintArray tintingArray;
                InitTints(&tintingArray);
                GatherTints(&tintingArray, actor);
                BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(actor, &tintingArray, spCachedFaceGenData, pCustomizationBuffer, 0, true);
                ePendingState = 3;
                {
                TintIterator it(tintingArray.size == 0 ? 0 : (Entry**)tintingArray.data);
                TintIterator end(tintingArray.size == 0 ? 0 : (Entry**)tintingArray.data + tintingArray.size);
                auto destroy = [&]() {
                    if (*it)
                        delete *it;
                };
                for (; it != end; ++it)
                    destroy();
                ClearTints(&tintingArray);
                ClearTints(&tintingArray);
                BSTArrayBase_dtor(&tintingArray);
                BSTArrayHeapAllocator_dtor(&tintingArray);
            }
            }
        } else {
            BSFaceGenUtils_FaceGenData_Reset(unk3238);
        }
        break;
    }
    case 1:
        if (!CurrentPendingCustomization.builder) {
            ePendingState = 0;
        } else if (BSFaceGenUtils_PollFaceCustomizationLoads(CurrentPendingCustomization.builder)) {
            BSFaceGenUtils_RenderFaceCustomizationTextures(CurrentPendingCustomization.builder, pCustomizationBuffer);
            ePendingState = 2;
        }
        break;
    case 2: {
        if (!BSFaceGenManager_HasNextPendingCustomization(this)) {
            BSFaceGenManager_OnFinishUpdateCustomization(this, &CurrentPendingCustomization);
            BSFaceGenUtils_FaceGenData_Reset(unk3238);
        } else {
            CancelRequest(&CurrentPendingCustomization);
        }
        PendingCustomizationData empty;
        BSFaceGenManager_PendingCustomizationData_operator_assign(&CurrentPendingCustomization, &empty);
        BSFaceGenManager_PendingCustomizationData_dtor(&empty);
        ePendingState = 0;
        bPlayerIsGeneratingTextures = false;
        break;
    }
    case 3:
        if (!spCachedFaceGenData || BSFaceGenUtils_PollFaceCustomizationLoads(spCachedFaceGenData))
            ePendingState = 0;
        break;
    }
    held->Unlock();
    _mm_mfence();
    _InterlockedExchange(&UpdateLock_BSFaceGenManager, 0);
    context.Restore();
}
}   // namespace ns_BSFaceGenManager_UpdatePendingCustomizationTextures

// @f4 0x14067a630  shared/facegen/BSFaceGenManager.cpp:924
namespace ns_BSFaceGenManager_UpdateCustomizationTexturesForNPC {
namespace BGSCharacterTint {
struct Entry {
    virtual ~Entry() throw();
    void Delete() throw() { delete this; }
};
}
namespace BSFaceGenUtils {
class FaceGenData;
}

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();

struct EntryIterator {
    BGSCharacterTint::Entry **ptr;
    explicit EntryIterator(BGSCharacterTint::Entry **p) : ptr(p) {}
    BGSCharacterTint::Entry *operator*() const { return *ptr; }
    EntryIterator &operator++() { ++ptr; return *this; }
    bool operator!=(BGSCharacterTint::Entry **end) const { return ptr != end; }
};

struct Entries : BSTArrayHeapAllocator, BSTArrayBase {
    Entries() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        size = 0;
    }
    ~Entries() throw() {
        if (data) {
            Free();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    void Free() throw() { Deallocate(); }
    void Clear() throw() {
        BGSCharacterTint::Entry **entries = (BGSCharacterTint::Entry **)data;
        uint32_t count = size;
        BGSCharacterTint::Entry **first = count == 0 ? 0 : entries;
        BGSCharacterTint::Entry **last = count == 0 ? 0 : entries + count;
        for (EntryIterator it(first); it != last; ++it)
            if (*it)
                (*it)->Delete();
        if (data) {
            Free();
            size = 0;
        }
    }
};

class TESNPC {
    char formState[0x300];
public:
    Entries *pTintingData;
};
class Actor {
    char actorState[0xd00];
public:
    Entries *pTintingEntries;
};

extern TESNPC *Actor_GetNPC(const Actor *self) throw();
extern void BGSCharacterTint_Entries_CopyFrom(Entries *self, Entries *arEntries) throw();
extern void *TESNPC_GetTintingTemplate(const TESNPC *self) throw();
extern void BGSCharacterTint_Entries_MakeContiguous(Entries *self, void *apGroups) throw();
extern bool BSFaceGenUtils_GenerateFaceCustomizationForNPC(TESNPC &arNPC, const Entries &arData, BSFaceGenUtils::FaceGenData *apFaceGenData, bool abForceMaxLayers) throw();

extern Actor *pPlayer_2;
extern __declspec(thread) bool BSFaceGenManager_bForceCustomizationIsBlocking;

struct NiRefObject {
    void *vtable;
    long refCount;
};
struct NiPointer_NiAVObject {
    NiAVObject *m_pObject;
    NiPointer_NiAVObject(NiAVObject *geom) : m_pObject(geom) {
        if (m_pObject)
            _InterlockedIncrement(&((NiRefObject *)m_pObject)->refCount);
    }
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC *pNPC;
        NiPointer_NiAVObject spGeom;
        void *spPendingHeadData, *pOnFinish, *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        BSFaceGenUtils::FaceGenData *spFaceGenData;
        PendingCustomizationData(TESNPC *npc, NiAVObject *geom, bool updateBodyTint, bool initialize, bool blocking)
            : pNPC(npc), spGeom(geom), spPendingHeadData(0), pOnFinish(0), pOnFinishData(0),
              bUpdateBodyTint(updateBodyTint), bInitialize(initialize), bBlocking(blocking), spFaceGenData(0) {}
        ~PendingCustomizationData() throw();
    };
    void UpdateCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize);
private:
    void OnFinishUpdateCustomization(const PendingCustomizationData &arData) throw();
    char managerState[0x3238];
    BSFaceGenUtils::FaceGenData *ownCustomizationData;
};


// src: PC_PDB_2019 0x14067a630
void BSFaceGenManager::UpdateCustomizationTexturesForNPC(TESNPC *apNPC, NiAVObject *ap3D, bool abUpdateBodyTint, bool abInitialize) {
    if (!apNPC || !ap3D)
        return;
    Entries tintingArray;
    Entries *source = apNPC == Actor_GetNPC(pPlayer_2) ? pPlayer_2->pTintingEntries : apNPC->pTintingData;
    if (source)
        BGSCharacterTint_Entries_CopyFrom(&tintingArray, source);
    BGSCharacterTint_Entries_MakeContiguous(&tintingArray, TESNPC_GetTintingTemplate(apNPC));
    BSFaceGenUtils_GenerateFaceCustomizationForNPC(*apNPC, tintingArray, (BSFaceGenUtils::FaceGenData *)&ownCustomizationData, false);
    OnFinishUpdateCustomization(PendingCustomizationData(apNPC, ap3D, abUpdateBodyTint, abInitialize, BSFaceGenManager_bForceCustomizationIsBlocking));
    tintingArray.Clear();
}
}   // namespace ns_BSFaceGenManager_UpdateCustomizationTexturesForNPC

// @f4 0x14067e590  bscore/BSTArray.inl:451
namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_TESNPC_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_TESNPC_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_TESNPC_BSTArrayHeapAllocator_SetAllocSize
