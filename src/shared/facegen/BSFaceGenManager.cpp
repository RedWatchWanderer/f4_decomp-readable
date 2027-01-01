// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "shared/Bucket.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/Group.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/QueuedFile.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "Setting.h"
#include "TESForm.h"
#include "shared/BGSChangeFlags.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/TargetHandle.h"
#include "shared/NiColorA.h"
#include "fields/TESNPC.h"
#include "types/BSFaceGenPendingHeadData.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BSFaceGenNiNode.h"
#include "NiPointer.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_TriData.h"

// @f4 0x1406784e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_3917b636_operator_call

// @f4 0x140678530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenManager_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_4b841932_operator_call

// @f4 0x140678780  shared/facegen/BSFaceGenManager.cpp:288
namespace ns_BSFaceGenManager_dtor {
struct BSFaceGenManager;
struct FaceGenData;

struct BSFaceGenManager
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    uint8_t pad88[0x3078];
    void* PendingCustomizationQueue_pLLQueue; // +0x3100
    uint8_t pad3108[0x78];
    unsigned char m3180; // +0x3180
    uint8_t pad3181[0x37];
    unsigned char m31b8; // +0x31b8
    uint8_t pad31b9[0x37];
    unsigned char m31f0; // +0x31f0
    uint8_t pad31f1[0x3f];
    void* pCustomizationBuffer; // +0x3230
    int OwnCustomizationData_uiRefCount; // +0x3238
    uint8_t pad323c[0x23c];
    FaceGenData* spCachedFaceGenData_pPtr; // +0x3478
    void* CachedNPCsA_pBuffer; // +0x3480
    uint8_t pad3488[0x8];
    int CachedNPCsA_iSize; // +0x3490
    uint8_t pad3494[0x1c];
    unsigned char m34b0; // +0x34b0
};

struct FaceGenData
{
    int uiRefCount; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
void* BSFaceGenManager_PendingCustomizationData_dtor(void*);
void* BSTObjectArena_dtor_BSFaceGenManager(void*);
void* BSFaceGenUtils_FaceGenData_dtor(void*);
void* BSFaceGenModelMap_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BSFaceGenManager_dtor(BSFaceGenManager* apThis)
{
    void* value5 = apThis->pCustomizationBuffer;
    if (apThis->pCustomizationBuffer != 0)
    {
        void* value3 = apThis->pCustomizationBuffer;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apThis->pCustomizationBuffer;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value3 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 1);
        value5 = value3;
    }
    _InterlockedDecrement((long*)&apThis->OwnCustomizationData_uiRefCount);
    BSFaceGenModelMap_dtor(&apThis->m34b0);
    if (apThis->CachedNPCsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->CachedNPCsA_pBuffer);
        apThis->CachedNPCsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->CachedNPCsA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->CachedNPCsA_pBuffer);
    void* value14 = apThis->spCachedFaceGenData_pPtr;
    if (apThis->spCachedFaceGenData_pPtr != 0)
    {
        void* value10 = apThis->spCachedFaceGenData_pPtr;
        if (_InterlockedDecrement((long*)&apThis->spCachedFaceGenData_pPtr->uiRefCount) == 0)
        {
            BSFaceGenUtils_FaceGenData_dtor(value10);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value10, 0);
        }
        value14 = value10;
    }
    BSFaceGenUtils_FaceGenData_dtor(&apThis->OwnCustomizationData_uiRefCount);
    BSFaceGenManager_PendingCustomizationData_dtor(&apThis->m31f0);
    BSFaceGenManager_PendingCustomizationData_dtor(&apThis->m31b8);
    BSTObjectArena_dtor_BSFaceGenManager(&apThis->m3180);
    apThis->PendingCustomizationQueue_pLLQueue = 0;
    apThis->m80 = BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;
    BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = 0;
    return BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;
}
}   // namespace ns_BSFaceGenManager_dtor

// @f4 0x140678a70  shared/facegen/BSFaceGenManager.cpp:339
namespace ns_BSFaceGenManager_ClearModelCache {
struct CellPool;
struct CellSlots;
void BSResource_EntryBucketQueue_Process_lambda_6a6bb7de(CellSlots* slots, CellPool** pool);

struct CellPoolBlock {
    uint8_t unk00[0x11600];
    CellSlots* slots;
};

struct CellManager {
    uint8_t unk00[0x100];
    CellPoolBlock block;
};

extern CellManager* BSTSingletonSDMBase_pinstanceS_TRI;

struct BSFaceGenModelMap {
    void BSFaceGenModelMap_RemoveAllUnusedModels();
};

struct BSFaceGenManager {
    void BSFaceGenManager_ClearModelCache();

    uint8_t unk00[0x34b0];
    BSFaceGenModelMap queue;
};

// Resets the queue and fills 32 slots from the global pool.
void BSFaceGenManager::BSFaceGenManager_ClearModelCache() {
    queue.BSFaceGenModelMap_RemoveAllUnusedModels();
    CellPoolBlock* block = &BSTSingletonSDMBase_pinstanceS_TRI->block;
    CellPool* pool = reinterpret_cast<CellPool*>(block);
    CellSlots* slots = reinterpret_cast<CellSlots*>(&block->slots);
    for (int32_t i = 0; i < 0x20; ++i) {
        BSResource_EntryBucketQueue_Process_lambda_6a6bb7de(slots, &pool);
    }
}
}   // namespace ns_BSFaceGenManager_ClearModelCache

// @f4 0x140678ae0  shared/facegen/BSFaceGenManager.cpp:347
namespace ns_BSFaceGenManager_UnloadAllCachedFaceGenData {
extern void BSFaceGenDB_FlushReleases(bool flag);
void BSFaceGenManager_UnloadAllCachedFaceGenData()
{
    BSFaceGenDB_FlushReleases(true);
}
}   // namespace ns_BSFaceGenManager_UnloadAllCachedFaceGenData

// @f4 0x140678af0  shared/facegen/BSFaceGenManager.cpp:353
namespace ns_BSFaceGenManager_UnloadAllCachedModelMeshData {
class BSFaceGenManager;
extern "C" void BSFaceGenModelMap_UnloadAllMeshData(void* arg1);
extern "C" void BSFaceGenDB_FlushReleases(uint8_t arg1);

extern "C" void BSFaceGenManager_UnloadAllCachedModelMeshData(BSFaceGenManager* self)
{
    BSFaceGenModelMap_UnloadAllMeshData((uint8_t*)self + 0x34b0);
    BSFaceGenDB_FlushReleases(1);
}
}   // namespace ns_BSFaceGenManager_UnloadAllCachedModelMeshData

// @f4 0x140678b20  shared/facegen/BSFaceGenManager.cpp:944
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenManager_PreLoadPresetsTextures {
#define BSTARRAY_SPECIAL_MEMBERS

class TESNPC;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    const BSTSmartPointer &operator=(const BSTSmartPointer &);
    T *pPtr;
};
namespace BSFaceGenUtils { class FaceGenData; }
typedef BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount> FaceDataPtr;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T *current;
        iterator(T *entry) : current(entry) {}
        T &operator*() const { return *current; }
        iterator &operator++() { ++current; return *this; }
        bool operator!=(const iterator &rhs) const { return current != rhs.current; }
    };
    iterator begin() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p;
    }
    iterator end() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p + n;
    }
    BSTArray() { size = 0; }
    ~BSTArray() { Clear(); }
    void Clear() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    void Push(const T &value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1)) {
            T *slot = static_cast<T *>(this->data) + index;
            if (slot) new (slot) T(value);
        }
    }
};
typedef BSTArray<TESNPC *,BSTArrayHeapAllocator> NPCArray;
namespace BGSCharacterTint {
class Entry { public: virtual ~Entry(); };
namespace Template {class Groups;}
class Entries : public BSTArray<Entry *,BSTArrayHeapAllocator> {
public:
    __forceinline ~Entries() {
        for (Entry *entry : *this) delete entry;
        Clear();
    }
    void MakeContiguous(const Template::Groups *);
};
}
class TESNPC {
public:
    char actorBaseData[0x300];
    BGSCharacterTint::Entries *pTintingData;
    const BGSCharacterTint::Template::Groups *GetTintingTemplate() const;
};
class Actor {
public:
    TESNPC *GetNPC() const;
};
class PlayerCharacter : public Actor {
public:
    char playerState[0xd00];
    BGSCharacterTint::Entries *pTintingData;
};
class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC *pNPC;
        void *spGeom;
        BSFaceGenPendingHeadData *spPendingHeadData;
        void (*pOnFinish)(void *);
        void *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        FaceDataPtr spFaceGenData;
    };
    char pendingQueues[0x31b8];
    PendingCustomizationData CurrentPendingCustomization, NextPendingCustomization;
    BSSpinLock PendingCustomizationTextureUpdateLock;
    void *pCustomizationBuffer;
    char OwnCustomizationData[0x238];
    TESNPC *pCachedNPC;
    FaceDataPtr spCachedFaceGenData;
    NPCArray CachedNPCsA;
    unsigned uiCurrentPresetPreloading, uiPresetPreloadingPivot;
    enum PendingTextureState { Loading = 3 } ePendingState;

    void PreLoadPresetsTextures(const FaceDataPtr &, TESNPC *, const NPCArray *, unsigned) throw(); // Q14: nonthrowing preload
};
extern bool BSTArray_AppendTo_TESNPC(const NPCArray *, NPCArray &);
extern bool BSFaceGenUtils_PollFaceCustomizationLoads(const BSFaceGenUtils::FaceGenData &);
extern void BGSCharacterTint_Entries_CopyFrom(BGSCharacterTint::Entries *, const BGSCharacterTint::Entries *);
extern bool BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(TESNPC &, const BGSCharacterTint::Entries &, BSFaceGenUtils::FaceGenData &, void *, unsigned, bool);
extern PlayerCharacter *pPlayer;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    ~MemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140678b20
void BSFaceGenManager::PreLoadPresetsTextures(const FaceDataPtr &aspFaceGenData, TESNPC *apNPC,
    const NPCArray *pCharacterPresetsA, unsigned uiPivotIndex) throw() {
    MemoryContext context(78);
    if (CurrentPendingCustomization.spPendingHeadData)
        CurrentPendingCustomization.spPendingHeadData->bCustomizationPending = false;
    if (CurrentPendingCustomization.pOnFinish)
        CurrentPendingCustomization.pOnFinish(CurrentPendingCustomization.pOnFinishData);
    pCachedNPC = apNPC;
    spCachedFaceGenData = aspFaceGenData;
    if (pCharacterPresetsA)
        BSTArray_AppendTo_TESNPC(pCharacterPresetsA, CachedNPCsA);
    else
        CachedNPCsA.Push(apNPC);
    uiPresetPreloadingPivot = uiPivotIndex < CachedNPCsA.size ? uiPivotIndex : 0;
    if (!BSFaceGenUtils_PollFaceCustomizationLoads(*spCachedFaceGenData.pPtr)) ePendingState = Loading;
    if (ePendingState != Loading) {
        TESNPC *preset = static_cast<TESNPC **>(CachedNPCsA.data)[uiPresetPreloadingPivot];
        BGSCharacterTint::Entries tintingArray;
        const BGSCharacterTint::Entries *tints = preset == pPlayer->GetNPC() ?
            pPlayer->pTintingData : preset->pTintingData;
        if (tints) BGSCharacterTint_Entries_CopyFrom(&tintingArray, tints);
        tintingArray.MakeContiguous(preset->GetTintingTemplate());
        BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(*preset, tintingArray, *spCachedFaceGenData.pPtr, pCustomizationBuffer, 0, true);
        uiCurrentPresetPreloading = uiPresetPreloadingPivot;
        ePendingState = Loading;
    } else {
        uiCurrentPresetPreloading = static_cast<unsigned>(-2);
    }
}
}   // namespace ns_BSFaceGenManager_PreLoadPresetsTextures
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140678db0  shared/facegen/BSFaceGenManager.cpp:996
namespace ns_BSFaceGenManager_UnloadPresetsTextures {
// addr: 0x140678db0
// src: reasoned; PC_PDB_2019 0x140678db0 (BSFaceGenManager::UnloadPresetsTextures)

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, int* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* p, bool a);

struct FaceGenData {
    long uiRefCount;
};

extern "C" void BSFaceGenUtils_FaceGenData_dtor(FaceGenData* self);

struct BSTSmartPointer_BSFaceGenUtils_FaceGenData {
    FaceGenData* pPtr;
};

class TESNPC;
struct BSFaceGenManager {
    char pad[0x3470];
    TESNPC* pCachedNPC;
    BSTSmartPointer_BSFaceGenUtils_FaceGenData spCachedFaceGenData;
    void* CachedNPCsA_pBuffer;
    unsigned int CachedNPCsA_iAllocSize;
    unsigned int pad348c;
    unsigned int CachedNPCsA_iSize;
    unsigned int pad3494;
    unsigned int uiCurrentPresetPreloading;
    void UnloadPresetsTextures();
};

void BSFaceGenManager::UnloadPresetsTextures() {
    if (CachedNPCsA_pBuffer) {
        CachedNPCsA_iSize = 0;
    }
    uiCurrentPresetPreloading = 0xFFFFFFFF;
    pCachedNPC = 0;

    BSTSmartPointer_BSFaceGenUtils_FaceGenData* holder = &spCachedFaceGenData;
    FaceGenData* p = holder->pPtr;
    if (p) {
        holder->pPtr = 0;
        if (_InterlockedDecrement(&p->uiRefCount) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
}
}   // namespace ns_BSFaceGenManager_UnloadPresetsTextures

// @f4 0x140678fa0  shared/facegen/BSFaceGenManager.cpp:471
namespace ns_BSFaceGenManager_ApplyHairMorph {
struct BSTriShape;
struct BSFaceGenMorphDataHair;

BSFaceGenMorphDataHair* BSFaceGenUtils_GetFaceGenMorphDataHair(BSTriShape* obj);
void BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(void* self, BSTriShape* obj);
void BSFaceGenMorphDataHair_ApplyMorph(BSFaceGenMorphDataHair* h, BSTriShape* obj, float t);

struct BSFaceGenManager
{
    void BSFaceGenManager_ApplyHairMorph(BSTriShape* obj, float t);
};

void BSFaceGenManager::BSFaceGenManager_ApplyHairMorph(BSTriShape* apGeom, float afModifierValue)
{
    if (apGeom && afModifierValue >= 0.0f)
    {
        BSFaceGenMorphDataHair* pmorphHair = BSFaceGenUtils_GetFaceGenMorphDataHair(apGeom);
        if (pmorphHair)
        {
            BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(this, apGeom);
            BSFaceGenMorphDataHair_ApplyMorph(pmorphHair, apGeom, afModifierValue);
        }
    }
}
}   // namespace ns_BSFaceGenManager_ApplyHairMorph

// @f4 0x140679010  shared/facegen/BSFaceGenManager.cpp:419
namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead {
class BSFaceGenManager;
class BSFaceGenNiNode;
extern "C" bool TESNPC_QUsingAlternateHeadPartList(void* self);
extern "C" void* TESNPC_GetAlternateHeadPartList(void* self);
extern "C" uint32_t TESNPC_GetAlternateHeadPartListSize(void* self);
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* a, void* b, void* c, void* d, float e);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

struct TESNPC {
    uint8_t unk00[0x2d0];
    void** pHeadPartsA;
    uint8_t unk2d8[0x10];
    uint8_t uiNumHeadParts;
};

extern "C" void BSFaceGenManager_ApplyCharGenMorphToHead(BSFaceGenManager* a, BSFaceGenNiNode* apHeadNode, TESNPC* apNPC, void* arsMorphName, float afModifierValue)
{
    void** rbx = apNPC->pHeadPartsA;
    uint64_t rdi = apNPC->uiNumHeadParts;
    void* rbp = arsMorphName;
    void* r14 = apHeadNode;
    if (TESNPC_QUsingAlternateHeadPartList(apNPC)) {
        rbx = static_cast<void**>(TESNPC_GetAlternateHeadPartList(apNPC));
        rdi = TESNPC_GetAlternateHeadPartListSize(apNPC);
    }
    if ((uint32_t)rdi != 0) {
        do {
            void* r8 = *rbx;
            if (r8 != nullptr) {
                BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager, r14, r8, rbp, afModifierValue);
            }
            ++rbx;
            --rdi;
        } while (rdi != 0);
    }
}
}   // namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead

// @f4 0x1406790d0  shared/facegen/BSFaceGenManager.cpp:426
namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray {
class BSFaceGenNiNode;
class TESNPC;

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESForm** begin()
    {
        TESForm** first = 0;
        if (size)
            first = static_cast<TESForm**>(data);
        return first;
    }

    TESForm** end()
    {
        TESForm** last = 0;
        if (size)
            last = static_cast<TESForm**>(data) + size;
        return last;
    }
};

struct ItemList
{
    const void* const* pScrapHeap;
    ItemArray items;
};

struct ItemManager
{
    void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* target, TESForm* item, void* context, float value);
};

extern ItemManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

struct BSFaceGenManager
{
    void BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray(ItemList* list, BSFaceGenNiNode* target, const TESNPC* unused, void* context, float value);
};

void BSFaceGenManager::BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray(ItemList* arHeadPartA, BSFaceGenNiNode* apHeadNode, const TESNPC* apNPC, void* arsMorphName, float afModifierValue)
{
    for (TESForm* item : arHeadPartA->items)
    {
        if (item)
            BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->BSFaceGenManager_ApplyCharGenMorphToHeadPart(apHeadNode, item, arsMorphName, afModifierValue);
    }
}
}   // namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray

// @f4 0x140679160  shared/facegen/BSFaceGenManager.cpp:433
namespace ns_BSFaceGenManager_ApplyCharGenMorphToHeadPart {
class BSFaceGenManager;
struct RefObject {
    void** vtbl;
    long refCount;
};

static inline void AddRef(RefObject* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}

static inline void ReleaseRef(RefObject* object)
{
    if (object) {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            ((void (*)(RefObject*))object->vtbl[1])(object);
    }
}

struct Provider {
    void** vtbl;
};

typedef RefObject* (*GetRefFn)(void* self);

struct RefSource {
    void** vtbl;
};

struct TESModelTri {
    uint8_t unk00[8];
    uint64_t cModel;
};

struct BGSHeadPart {
    uint8_t unk00[0x30];
    RefSource refSource;
    uint64_t cModel;
    uint8_t unk40[0xe8];
    TESModelTri nested128;
    uint8_t unk138[0x38];
    uint64_t cFormEditorID;
};

struct BSFaceGenNiNode {
    void** vtbl;
};

typedef Provider* (*GetProviderFn)(BSFaceGenNiNode* self, void* arg);

struct Locals {
    RefObject* local;
    RefObject* ref2;
};

int BSFixedString_QLength(void* state);
void BSFaceGenManager_GetFaceGenModel(void* controller, RefObject* ref, int mode,
                   RefObject** out, bool flag1, bool flag2, bool flag3, void* extra);
void BSFaceGenModel_ApplyMorphToExistingMesh(RefObject* effect, void* argument, TESModelTri* nested,
                   RefObject** ref, float value, bool flag);

void BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSFaceGenManager* controller, BSFaceGenNiNode* apHeadNode, BGSHeadPart* apHeadPart,
                   void* arsMorphName, float afModifierValue)
{
    if (apHeadPart == 0)
        return;

    if (!BSFixedString_QLength(&apHeadPart->cModel))
        return;

    if (apHeadNode == 0)
        return;

    Provider* pobj = ((GetProviderFn)apHeadNode->vtbl[0x2e])(apHeadNode, &apHeadPart->cFormEditorID);
    if (pobj == 0)
        return;

    Locals pmodelFG;
    pmodelFG.ref2 = ((GetRefFn)pobj->vtbl[0x0a])(pobj);
    AddRef(pmodelFG.ref2);

    pmodelFG.local = 0;
    RefObject* ref1 = ((GetRefFn)apHeadPart->refSource.vtbl[0x07])(&apHeadPart->refSource);
    BSFaceGenManager_GetFaceGenModel(controller, ref1, 0, &pmodelFG.local, true, false, false, 0);

    if (pmodelFG.local != 0) {
        TESModelTri* nested = &apHeadPart->nested128;
        if (nested != 0 && BSFixedString_QLength(&nested->cModel)) {
            BSFaceGenModel_ApplyMorphToExistingMesh(pmodelFG.local, arsMorphName, nested, &pmodelFG.ref2, afModifierValue, true);
        }
    }

    ReleaseRef(pmodelFG.local);
    ReleaseRef(pmodelFG.ref2);
}
}   // namespace ns_BSFaceGenManager_ApplyCharGenMorphToHeadPart

// @f4 0x1406792a0  shared/facegen/BSFaceGenManager.cpp:488
namespace ns_BSFaceGenManager_GetCameraPosition {
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xa0.  src: reasoned name
struct NiCamera {
    char unknown000[0xa0];
    NiPoint3 m_kWorld_m_Translate;
};

// src: PDB 1.10.155 (name)
struct BSFaceGenManager {
    char unknown000[0x34a8];
    NiCamera* pWorldCamera;

    NiPoint3* BSFaceGenManager_GetCameraPosition() const;
};

// The part's member, or the default when there is no part.
NiPoint3* BSFaceGenManager::BSFaceGenManager_GetCameraPosition() const
{
    return pWorldCamera ? &pWorldCamera->m_kWorld_m_Translate : &NiPoint3_ZERO;
}
}   // namespace ns_BSFaceGenManager_GetCameraPosition

// @f4 0x140679b20  shared/facegen/BSFaceGenManager.cpp:579
namespace ns_BSFaceGenManager_CheckNPCUsesPreCalcFace {
class TESFile {
public:
    bool GetMaster() const;
    unsigned char GetCompileIndex();
    char padToFilename[0x70];
    char m_Filename[260];
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    char padToFormID[0x14 - sizeof(void*)];
    unsigned int formID;
    char padToKeywords[0x160 - 0x18];
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class TESNPC : public TESForm, public BGSKeywordForm {
public:
    char padToFaceNPC[0x270 - 0x168];
    TESNPC* pFaceNPC;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm*, BGSChangeFlags);
};
class BSGameDataSystemUtility {
public:
    static bool IsDLCMasterOrCCFile(const char*);
};

extern TESNPC* PlayerSpouseFemale_pForm;
extern TESNPC* PlayerSpouseMale_pForm;
extern BGSKeyword* PlayerChildKeyword_pForm;
extern BGSSaveLoadGame* pSaveLoadGame;

class BSFaceGenManager {
public:
    static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC);
};

// src: PC_PDB_2019 0x140679b20
bool BSFaceGenManager::CheckNPCUsesPreCalcFace(TESNPC* apNPC)
{
    const BGSChangeFlags appearanceChange = { 0x800 };
    while (apNPC && apNPC->pFaceNPC)
        apNPC = apNPC->pFaceNPC;

    bool usesPrecalc = apNPC && apNPC->formID != 7 && apNPC != PlayerSpouseFemale_pForm &&
        apNPC != PlayerSpouseMale_pForm && !apNPC->HasKeyword(PlayerChildKeyword_pForm, 0) &&
        !pSaveLoadGame->GetChange(apNPC, appearanceChange);

    TESFile* file = apNPC ? apNPC->GetFile(-1) : 0;
    if (usesPrecalc && file)
        usesPrecalc = file->GetMaster() && (!file->GetCompileIndex() ||
            BSGameDataSystemUtility::IsDLCMasterOrCCFile(file->m_Filename));
    return usesPrecalc;
}
}   // namespace ns_BSFaceGenManager_CheckNPCUsesPreCalcFace

// @f4 0x14067a350  shared/facegen/BSFaceGenManager.cpp:799
namespace ns_BSFaceGenManager_PendingCustomizationData_ctor {
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSFaceGenManager_PendingCustomizationData_ctor(uint64_t self, uint64_t arRhs)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arRhs);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arRhs + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value61;
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arRhs + 0x8);
    if (!(value141 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value141)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = value141;
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arRhs + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value311;
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arRhs + 0x10);
    if (!(value391 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At30*>(value391)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x10) = value391;
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arRhs + 0x18);
    *reinterpret_cast<uint64_t*>(self + 0x18) = value561;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arRhs + 0x20);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value641;
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arRhs + 0x28);
    *reinterpret_cast<uint8_t*>(self + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value721));
    const uint8_t value791 = *reinterpret_cast<const uint8_t*>(arRhs + 0x29);
    *reinterpret_cast<uint8_t*>(self + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value791));
    const uint8_t value861 = *reinterpret_cast<const uint8_t*>(arRhs + 0x2a);
    *reinterpret_cast<uint8_t*>(self + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value861));
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arRhs + 0x30);
    *reinterpret_cast<uint64_t*>(self + 0x30) = value931;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arRhs + 0x30);
    if (!(value1011 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1011)->value);
    }
    return self;
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_ctor

// @f4 0x14067a3d0  shared/facegen/BSFaceGenManager.cpp:802
namespace ns_BSFaceGenManager_PendingCustomizationData_dtor {
// src: PC_PDB_2019 0x14067a3d0
extern "C" void BSFaceGenUtils_FaceGenData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool free);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
struct FaceGenData { volatile long uiRefCount; };
struct IOTask {
    uint8_t pad[0x28];
    volatile long iRefCount;   // +0x30
    virtual ~IOTask() {}
};
struct NiAVObject { void* vtable; volatile long m_uiRefCount; };
struct PendingCustomizationData { uint8_t pad[8]; NiAVObject* spGeom; IOTask* spPendingHeadData; uint8_t pad2[0x18]; FaceGenData* spFaceGenData; };
void BSFaceGenManager_PendingCustomizationData_dtor(PendingCustomizationData* self)
{
    FaceGenData* f = self->spFaceGenData;
    if (f) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&f->uiRefCount);
        if (left == 0) {
            BSFaceGenUtils_FaceGenData_dtor(f);
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, f, false);
        }
    }
    IOTask* a = self->spPendingHeadData;
    if (a) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&a->iRefCount);
        if (left == 0) delete a;
    }
    NiAVObject* b = self->spGeom;
    if (b) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&b->m_uiRefCount);
        if (left == 0) {
            void** vt = *(void***)b;
            ((void(__cdecl*)(NiAVObject*))vt[1])(b);
        }
    }
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_dtor

// @f4 0x14067a470  shared/facegen/BSFaceGenManager.cpp:806
namespace ns_BSFaceGenManager_PendingCustomizationData_operator_assign {
struct NiRefObject {
    virtual ~NiRefObject() {}
    virtual void DeleteThis() {}
    uint32_t m_uiRefCount; // +8
};

struct IOTask {
    virtual ~IOTask() {}
    uint8_t pad[0x28];
    uint32_t iRefCount; // +0x30
};

struct CopyPart {
    uint8_t pPtr[8];
};

struct BSFaceGenManager_PendingCustomizationData {
    uint64_t pNPC;     // +0
    NiRefObject* spGeom;   // +8
    IOTask* spPendingHeadData;   // +0x10
    uint64_t pOnFinish; // +0x18
    uint64_t pOnFinishData; // +0x20
    uint8_t bUpdateBodyTint;
    uint8_t bInitialize;
    uint8_t bBlocking;
    uint8_t pad2b[5];
    CopyPart spFaceGenData;    // +0x30
};

extern void BSTSmartPointer_operator_assign_BSFaceGenManager(CopyPart* dst, const CopyPart* src);

BSFaceGenManager_PendingCustomizationData* BSFaceGenManager_PendingCustomizationData_operator_assign(BSFaceGenManager_PendingCustomizationData* self, const BSFaceGenManager_PendingCustomizationData* arRhs)
{
    self->pNPC = arRhs->pNPC;
    NiRefObject* oldA = self->spGeom;
    NiRefObject* newA = arRhs->spGeom;
    if (oldA != newA) {
        if (newA) _InterlockedIncrement((long*)&newA->m_uiRefCount);
        self->spGeom = newA;
        if (oldA) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldA->m_uiRefCount);
            if (remaining == 0) oldA->DeleteThis();
        }
    }
    IOTask* oldB = self->spPendingHeadData;
    IOTask* newB = arRhs->spPendingHeadData;
    if (oldB != newB) {
        if (newB) _InterlockedIncrement((long*)&newB->iRefCount);
        self->spPendingHeadData = newB;
        if (oldB) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldB->iRefCount);
            if (remaining == 0) delete oldB;
        }
    }
    self->pOnFinish = arRhs->pOnFinish;
    self->pOnFinishData = arRhs->pOnFinishData;
    self->bUpdateBodyTint = arRhs->bUpdateBodyTint;
    self->bInitialize = arRhs->bInitialize;
    self->bBlocking = arRhs->bBlocking;
    BSTSmartPointer_operator_assign_BSFaceGenManager(&self->spFaceGenData, &arRhs->spFaceGenData);
    return self;
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_operator_assign

// @f4 0x14067a530  shared/facegen/BSFaceGenManager.cpp:852
namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData {
class BSFaceGenManager;
class BSFaceGenPendingHeadData;
class NiAVObject;
class TESNPC;
// Forwards a pending-entry record to BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2: three register-held
// references pass through, while six trailing values are laid down as stack
// arguments (flag, value, three zeroed fields and an entry reference).
void BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(void* manager, void* key, void* ref, bool flag,
                   unsigned char inFlag, void* inValue, void* unusedA,
                   void* unusedB, void* unusedC, void* inTracker);

void BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData(BSFaceGenManager* manager, TESNPC* apNPC, NiAVObject* ap3D, bool abUpdateBodyTint,
                   bool abInitialize, BSFaceGenPendingHeadData* apPendingHeadData, void* aspFaceGenData)
{
    BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(manager, apNPC, ap3D, abUpdateBodyTint, abInitialize, apPendingHeadData, 0, 0, 0, aspFaceGenData);
}
}   // namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData

// @f4 0x14067a580  shared/facegen/BSFaceGenManager.cpp:862
namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC {
void BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSFaceGenManager_QueueCustomizationTexturesForNPC(unsigned __int64 auiArg0, unsigned __int64 apNPC, unsigned __int64 ap3D, unsigned __int64 abUpdateBodyTint, bool abInitialize, unsigned __int64 aspFaceGenData)
{
	BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(auiArg0, apNPC, ap3D, abUpdateBodyTint, (unsigned char)((unsigned char)abInitialize), 0, 0, 0, 0, aspFaceGenData);
}
}   // namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC

// @f4 0x14067a5d0  shared/facegen/BSFaceGenManager.cpp:857
namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_2 {
class BSFaceGenManager;
class NiAVObject;
class TESNPC;
void* BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(void* target, void* arg1, void* arg2, void* arg3, bool flag, void* extra, void* arg5, void* arg6,
                    void* arg7, void* arg8);

// Forwards every argument, with a null sixth argument inserted.
void BSFaceGenManager_QueueCustomizationTexturesForNPC_2(BSFaceGenManager* target, TESNPC* apNPC, NiAVObject* ap3D, void* abUpdateBodyTint, bool abInitialize, void* apOnQueued, void* apOnFinish, void* apData,
                    void* aspFaceGenData)
{
    BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(target, apNPC, ap3D, abUpdateBodyTint, abInitialize, 0, apOnQueued, apOnFinish, apData, aspFaceGenData);
}
}   // namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_2

// @f4 0x14067a7e0  shared/facegen/BSFaceGenManager.cpp:1033
namespace ns_BSFaceGenManager_HasNextPendingCustomization {
class TESNPC;
namespace BSFaceGenUtils { class FaceGenData; }
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { T* ptr; };

namespace BSTLocklessQueue {
struct Cursor { __declspec(align(128)) volatile uint32_t position; };

template <class T, unsigned Capacity, unsigned Policy> class PtrMultiProdCons {
    T* QueueA[Capacity];
    Cursor readClaim, readCommit, writeCommit, writeClaim;
public:
    unsigned Count() const {
        const uint32_t committed = writeCommit.position;
        const uint32_t claimed = readClaim.position;
        const int read = claimed % Capacity;
        const int write = committed % Capacity;
        return write >= read ? write - read : Capacity + write - read;
    }
};
template <class Queue, class T, unsigned Capacity, unsigned Policy> class ObjQueueBase {
    T ObjectA[Capacity];
public:
    Queue Queued, Free;
};
}

template <class T, unsigned Capacity> class BSTCommonStaticMessageQueue {
    typedef BSTLocklessQueue::PtrMultiProdCons<T, 2 * Capacity, 0> Ring;
    typedef BSTLocklessQueue::ObjQueueBase<Ring, T, Capacity, 0> Pool;
    Pool QueueBuffer;
public:
    virtual ~BSTCommonStaticMessageQueue();
    Pool* pLLQueue;
};

template <class T, class Allocator, unsigned Capacity> class BSTObjectArena {
    struct Page { T records[Capacity]; Page* next; };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
public:
    unsigned Size;
};

class BSFaceGenManager {
    struct PendingCustomizationData {
        TESNPC* pNPC;
        NiPointer<NiAVObject> spGeom;
        NiPointer<BSFaceGenPendingHeadData> spPendingHeadData;
        void (*pOnFinish)(void*);
        void* pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> spFaceGenData;
    };
    bool disableCustomFaceGeneration;
    unsigned numActorsAllowedToMorph;
    long pendingLock;
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> queue;
    BSTObjectArena<PendingCustomizationData, BSTObjectArenaHeapAlloc, 128> overflow;
    PendingCustomizationData current, next;
    bool HasNextPendingCustomization();
};

// src: PC_PDB_2019 0x14067a7e0
bool BSFaceGenManager::HasNextPendingCustomization() {
    return (next.pNPC && next.spGeom) || queue.pLLQueue->Queued.Count() || overflow.Size;
}
}   // namespace ns_BSFaceGenManager_HasNextPendingCustomization

// @f4 0x14067aaf0  shared/facegen/BSFaceGenManager.cpp:909
namespace ns_BSFaceGenManager_OnFinishUpdateCustomization {
// src: PC_PDB_2019 0x14067aaf0


class NiColorA {
public:
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r;
    float g;
    float b;
    float a;
};

class BGSCharacterTint {
public:
    class Entry;
};

class TESNPC {
public:
    void CalculateBodyTintColor(NiColorA& arColor, BGSCharacterTint::Entry* apEntry, bool abA, bool abB);
};

namespace BSFaceGenUtils {
void UpdateFaceCustomizationTexturesOnScene(NiAVObject* apRoot, TESNPC* apNPC, bool abA, bool abB);
void UpdateBodyTintColorsOnScene(NiAVObject* apRoot, const NiColorA& arColor);
}

// Marks the geometry of a scene for a later update.
struct UpdateVisitor {
    bool bChanged;
};

void BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(NiAVObject* apRoot, UpdateVisitor& arVisitor);

struct BSFaceGenPendingHeadData {
    uint8_t unk00[0x83];
    bool bCustomizationPending;
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC* pNPC;
        NiAVObject* spGeom;
        BSFaceGenPendingHeadData* spPendingHeadData;
        void (*pOnFinish)(void*);
        void* pOnFinishData;
        bool bUpdateBodyTint;
        bool bInitialize;
    };

private:
    void OnFinishUpdateCustomization(const PendingCustomizationData& arData);
};

// Finishes a face customization: applies the textures, runs the callback and refreshes the body tint when asked.
void BSFaceGenManager::OnFinishUpdateCustomization(const PendingCustomizationData& arData)
{
    BSFaceGenUtils::UpdateFaceCustomizationTexturesOnScene(arData.spGeom, arData.pNPC, arData.bInitialize, false);
    if (arData.spPendingHeadData)
        arData.spPendingHeadData->bCustomizationPending = false;
    if (arData.pOnFinish)
        arData.pOnFinish(arData.pOnFinishData);
    if (arData.bUpdateBodyTint) {
        NiAVObject* p3D = arData.spGeom;
        NiColorA kColor(0.0f, 0.0f, 0.0f, 0.0f);
        arData.pNPC->CalculateBodyTintColor(kColor, 0, true, false);
        BSFaceGenUtils::UpdateBodyTintColorsOnScene(p3D, kColor);
        UpdateVisitor kVisitor = UpdateVisitor();
        BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(p3D, kVisitor);
    }
}
}   // namespace ns_BSFaceGenManager_OnFinishUpdateCustomization

// @f4 0x14067aba0  shared/facegen/BSFaceGenManager.cpp:1007
namespace ns_BSFaceGenManager_GetNextPreloadingIndex {
struct BSFaceGenManager {
    char pad[0x3490];
    uint32_t CachedNPCsA_iSize;
    int pad2;
    int uiCurrentPresetPreloading;
    uint32_t uiPresetPreloadingPivot;

    uint32_t BSFaceGenManager_GetNextPreloadingIndex(uint32_t index);
};

uint32_t BSFaceGenManager::BSFaceGenManager_GetNextPreloadingIndex(uint32_t aCurrent)
{
    if (uiCurrentPresetPreloading == -2)
        return uiPresetPreloadingPivot;
    if (uiPresetPreloadingPivot != 0 && aCurrent > uiPresetPreloadingPivot && aCurrent != 0)
        return aCurrent - 1;
    uiPresetPreloadingPivot = 0;
    if (aCurrent < CachedNPCsA_iSize - 1)
        return aCurrent + 1;
    return 0xffffffff;
}
}   // namespace ns_BSFaceGenManager_GetNextPreloadingIndex

// @f4 0x14067abf0  shared/facegen/BSFaceGenManager.cpp:1236
namespace ns_BSFaceGenPendingHeadData_ctor {
// addr: 0x14067abf0
// src: public symbol name, PC_PDB_2019 0x14067abf0
// BSFaceGenPendingHeadData::BSFaceGenPendingHeadData(apNPC, ahActor, abChargen, abPrepareForShaders, abUpdateBodyTint, aePriority, apParent)

enum LocalIO_TASK_PRIORITY {
    IO_TASK_PRIORITY_DEFAULT = 0
};

class TESNPC;

extern void* BSFaceGenPendingHeadData_vftable[];             // BSFaceGenPendingHeadData vftable

// QueuedFile::QueuedFile(IO_TASK_PRIORITY, QueuedFile*, bool)
void QueuedFile_ctor(void* apThis, LocalIO_TASK_PRIORITY aePriority, void* apParent, bool abFlag);

class LocalQueuedFile {
public:
    LocalQueuedFile(LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent, bool abFlag)
    {
        QueuedFile_ctor(this, aePriority, apParent, abFlag);
    }

    void* vftable;
    uint8_t pad08[0x58];
};

// Base construction followed by the vftable install for the derived class.
class QueuedFileVtbl : public LocalQueuedFile {
public:
    QueuedFileVtbl(LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent)
        : LocalQueuedFile(aePriority, apParent, true)
    {
        vftable = BSFaceGenPendingHeadData_vftable;
    }
};

class BSPointerHandle {
public:
    uint32_t iBits;
    BSPointerHandle(const BSPointerHandle& other) : iBits(other.iBits) {}
};

class RHandleType {
public:
    void* pEntry;
    RHandleType() : pEntry(0) {}
};


class BSFaceGenPendingHeadData : public QueuedFileVtbl {
public:
    BSFaceGenPendingHeadData(TESNPC* apNPC, BSPointerHandle ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent);

    TESNPC* pNPC;
    BSPointerHandle hActor;
    RHandleType hFaceGenGeom;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bForceBake;
    bool bUpdateBodyTint;
};

BSFaceGenPendingHeadData::BSFaceGenPendingHeadData(TESNPC* apNPC, BSPointerHandle ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent)
    : QueuedFileVtbl(aePriority, apParent),
      pNPC(apNPC),
      hActor(ahActor)
{
    bChargen = abChargen;
    bPrepareForShaders = abPrepareForShaders;
    bCreated = false;
    bCustomizationPending = false;
    bForceBake = false;
    bUpdateBodyTint = abUpdateBodyTint;
}
}   // namespace ns_BSFaceGenPendingHeadData_ctor

// @f4 0x14067aca0  shared/facegen/BSFaceGenManager.cpp:1473
namespace ns_BSFaceGenPendingHeadData_GetDescription {
// The reference header every form carries at +0x20: the deleting virtual and
// the reference count.  src: PDB 1.10.155 (name) (shared release code)
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    long m_uiRefCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    NiRefObject header;  // +0x20
};

// The form component that holds a form's display name.  src: reasoned name
struct TESFullName {
    virtual void Unknown00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void GetFullNameLength();
    virtual const char* GetFullName();  // slot 8
};

// An NPC form: its full-name component sits at +0x120.  src: reasoned name
struct TESNPC {
    char pad00[0x120];
    TESFullName fullName;  // +0x120
};

// The queued head data base: the NPC it belongs to and the form handle it was
// created from.  src: RTTI (BSFaceGenPendingHeadData)
struct BSFaceGenPendingHeadData {
    char pad00[0x60];
    TESNPC* pNPC;      // +0x60
    uint32_t formID;  // +0x68
};

// Holds the form resolved from a handle and releases it when done.  src: reasoned name
struct FormRefHolder {
    FormRef* form;

    void Release()
    {
        if (form)
            form->header.Release();
    }
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, FormRef** out);
extern "C" void BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

// Writes a description of the queued head into the caller's buffer.
// src: reasoned name
bool BSFaceGenPendingHeadData_Describe(BSFaceGenPendingHeadData* self, char* apDescription, uint32_t auiBufferSize)
{
    FormRefHolder holder;
    holder.form = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&self->formID, &holder.form);

    if (self->pNPC)
        BSsprintf_char_uint64(apDescription, auiBufferSize, "Queued head for NPC %s", self->pNPC->fullName.GetFullName());
    else
        BSsprintf_char_uint64(apDescription, auiBufferSize, "Invalid QueuedHead");

    holder.Release();

    return true;
}
}   // namespace ns_BSFaceGenPendingHeadData_GetDescription

// @f4 0x14067ad50  shared/facegen/BSFaceGenManager.cpp:1464
namespace ns_BSFaceGenPendingHeadData_Attach_BSFaceGenManager {
struct NiRefObject
{
    virtual void Reserved();
    virtual void ReleaseObject();

    volatile long m_uiRefCount;

    void Release()
    {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
        {
            ReleaseObject();
        }
    }
};

struct TESObjectREFR
{
    uint64_t objectState[4];
    NiRefObject reference;
};

struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;

    void Release()
    {
        if (m_pObject)
        {
            m_pObject->reference.Release();
        }
    }
};


struct BSFaceGenPendingHeadData
{
    uint64_t actionState[13];
    TargetHandle target;

    void BSFaceGenPendingHeadData_Attach_BSFaceGenManager();
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(TargetHandle* handle, TESObjectREFR** result);
void BSFaceGenPendingHeadData_Attach_TESObjectREFR(BSFaceGenPendingHeadData* action, TESObjectREFR* target);

void BSFaceGenPendingHeadData::BSFaceGenPendingHeadData_Attach_BSFaceGenManager()
{
    BSPointerHandleSmartPointer spref = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&target, &spref.m_pObject);
    BSPointerHandleSmartPointer object = spref;
    BSFaceGenPendingHeadData_Attach_TESObjectREFR(this, object.m_pObject);
    object.Release();
}
}   // namespace ns_BSFaceGenPendingHeadData_Attach_BSFaceGenManager

// @f4 0x14067b390  shared/facegen/BSFaceGenManager.cpp:1348
void BSFaceGenPendingHeadData_UpdateLoadState();

void BSFaceGenPendingHeadData_TryCompleteTask(void)
{
    BSFaceGenPendingHeadData_UpdateLoadState();
    return;
}

// @f4 0x14067b4a0  shared/facegen/BSFaceGenManager.cpp:1269
extern "C" {
    extern void* pIOManager;
    extern void IOManager_AddTask(void* rcx, void* rdx);
}

struct BSFaceGenPendingHeadData_DoOnChildrenFinished_Object
{
    uint8_t unk00[0x34];
    uint32_t eState;
};

extern "C" void BSFaceGenPendingHeadData_DoOnChildrenFinished(BSFaceGenPendingHeadData_DoOnChildrenFinished_Object* self)
{
    if (self->eState == 0)
    {
        void* arg_rcx = pIOManager;
        void* arg_rdx = self;
        IOManager_AddTask(arg_rcx, arg_rdx);
    }
}

// @f4 0x14067b4c0  shared/facegen/BSFaceGenManager.cpp:1275
namespace ns_BSFaceGenPendingHeadData_DoOnTaskFinished {
class BSFaceGenPendingHeadData;

// The face generation manager; it queues pending head data.
class BSFaceGenManager {
public:
    void IOManager_AddPostProcessTask(BSFaceGenPendingHeadData* data);  // queues the head data
};

extern BSFaceGenManager* pIOManager;  // the face generation manager

// src: RTTI .?AVBSFaceGenPendingHeadData@@; slot 12 of its vtable (inherited unchanged by derived tasks such as
// ReplaceHeadTask) hands the head data to the face generation manager.
class BSFaceGenPendingHeadData {
public:
    virtual void DoOnTaskFinished();  // vtable slot 12
};

// Queues this head data with the face generation manager.
void BSFaceGenPendingHeadData::DoOnTaskFinished()
{
    pIOManager->IOManager_AddPostProcessTask(this);
}
}   // namespace ns_BSFaceGenPendingHeadData_DoOnTaskFinished

// @f4 0x14067b4e0  game/ai/AIProcess.h:1380
void* BSFaceGenManager_lambda_8a583364_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14067b4f0  game/ai/AIProcess.h:1380
namespace ns_BSFaceGenManager_lambda_8a583364_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenManager_lambda_8a583364_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_8a583364_operator_call

// @f4 0x14067b520  game/ai/AIProcess.h:1395
namespace ns_BSFaceGenManager_lambda_5c82d53b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenManager_lambda_5c82d53b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_5c82d53b_operator_call

// @f4 0x14067b540  shared/facegen/BSFaceGenManager.cpp:139
namespace ns_UpdateBodyTintHelper {
// src: PDB 1.10.155
struct TESNPC;
// src: PDB 1.10.155


// Geometry visitor that does nothing; it carries no state.
struct TintVisitor
{
    unsigned char ucUnused;
};

void TESNPC_CalculateBodyTintColor(TESNPC* apNPC, NiColorA* apColor, NiColorA* apInColor, bool abCanUseCache, bool abUnk);
void BSFaceGenUtils_UpdateBodyTintColorsOnScene(NiAVObject* apRoot, NiColorA* apColor);
void BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(NiAVObject* apRoot, TintVisitor* apVisitor);

// src: PC_PDB_2019 0x14067b540
void UpdateBodyTintHelper(TESNPC* apNPC, NiAVObject* apRoot)
{
    NiColorA kbodyTint;
    kbodyTint.r = 0.0f;
    kbodyTint.g = 0.0f;
    kbodyTint.b = 0.0f;
    kbodyTint.a = 0.0f;
    TESNPC_CalculateBodyTintColor(apNPC, &kbodyTint, 0, true, false);
    BSFaceGenUtils_UpdateBodyTintColorsOnScene(apRoot, &kbodyTint);
    TintVisitor visitor = {};
    BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(apRoot, &visitor);
}
}   // namespace ns_UpdateBodyTintHelper

// @f4 0x14067b5a0  shared/facegen/BSFaceGenManager.cpp:145
namespace ns_BSFaceGenManager_lambda_32f222b5_operator_call {
struct RuntimeType;
extern const RuntimeType BSLightingShaderProperty_ms_RTTI;

struct BSLightingShaderMaterialBase
{
    virtual void Destroy();
    virtual void Release();
    virtual void Load();
    virtual void Save();
    virtual void Update();
    virtual uint32_t GetKind();
};

struct RenderProperty
{
    virtual void Destroy();
    virtual void Release();
    virtual const RuntimeType* GetRuntimeType() const;

    uint8_t propertyData[0x50];
    BSLightingShaderMaterialBase* material;
};

struct RenderObject
{
    uint8_t objectData[0x138];
    RenderProperty* property;
};

void BSShaderUtil_ClearRenderPasses(RenderObject* object);

struct RenderVisitor
{
    int32_t BSFaceGenManager_lambda_32f222b5_operator_call(RenderObject* object);
};

int32_t RenderVisitor::BSFaceGenManager_lambda_32f222b5_operator_call(RenderObject* apGeom)
{
    if (apGeom)
    {
        RenderProperty* pprop = apGeom->property;
        if (pprop && pprop->GetRuntimeType() == &BSLightingShaderProperty_ms_RTTI)
        {
            BSLightingShaderMaterialBase* material = pprop->material;
            if (material && (material->GetKind() == 5 || material->GetKind() == 4))
                BSShaderUtil_ClearRenderPasses(apGeom);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_32f222b5_operator_call

// @f4 0x14067b7b0  shared/facegen/BSFaceGenManager.cpp:871
namespace ns_PrepareTintingArrayForNPC {
template <class T> class BSTArray;

// A character's tint layers.  src: RTTI
class BGSCharacterTint {
public:
    struct Entry;
};

typedef BSTArray<BGSCharacterTint::Entry*> TintArray;

void CopyCharacterTints(TintArray* destination, TintArray* source);

class Actor;
class TESNPC;

struct PlayerTints {
    uint8_t unk00[0xd00];
    TintArray* tints;
};

extern PlayerTints* pPlayer;

struct ActorTints {
    uint8_t unk00[0x300];
    TintArray* pTintingData;
};

ActorTints* Actor_GetNPC(PlayerTints* player);
TESNPC* TESNPC_GetTintingTemplate(ActorTints* actor);
void BGSCharacterTint_Entries_MakeContiguous(TintArray* tints, TESNPC* npc);

// Copies the actor's tint layers (the player's own list for the player) and then its base form's.
void PrepareTintingArrayForNPC(TintArray* arOutTintingArray, ActorTints* apNPC) {
    TintArray* pentries = apNPC == Actor_GetNPC(pPlayer) ? pPlayer->tints : apNPC->pTintingData;
    if (pentries) {
        CopyCharacterTints(arOutTintingArray, pentries);
    }
    BGSCharacterTint_Entries_MakeContiguous(arOutTintingArray, TESNPC_GetTintingTemplate(apNPC));
}
}   // namespace ns_PrepareTintingArrayForNPC

// @f4 0x14067b830  shared/facegen/BSFaceGenManager.cpp:1059
namespace ns_BSFaceGenManager_lambda_dbaf74d6_operator_call {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSNonReentrantSpinLock {
    void Lock()
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&uiLock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&uiLock, 0);
    }

    volatile long uiLock;
};

struct Guard {
    BSNonReentrantSpinLock* pLock;
    Guard(BSNonReentrantSpinLock& lock) { lock.Lock(); pLock = &lock; }
    ~Guard() { if (pLock) pLock->Unlock(); }
};

struct Source {
    virtual void Method0();
    virtual void Push();
    virtual void TryPush();
    virtual bool Pop();
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        const PendingCustomizationData& operator=(const PendingCustomizationData& other) throw();
        ~PendingCustomizationData() throw();

        char data[0x38];
    };
};

template <class T, int N>
struct LocalQueue {
    struct Page {
        char items[N * sizeof(T)];
        Page* next;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

struct Manager {
    char pad0000[8];
    BSNonReentrantSpinLock PendingCustomizationOverflowLock;
    char pad000C[0x80 - 0xC];
    Source source;
    char pad0088[0x3180 - 0x88];
    LocalQueue<BSFaceGenManager::PendingCustomizationData, 128> PendingCustomizationOverflowA;
};

struct Lambda {
    Manager* __this;
};

// src: PC_PDB_2019 0x14067b830
bool BSFaceGenManager_lambda_dbaf74d6_operator_call(Lambda* self, BSFaceGenManager::PendingCustomizationData& arData)
{
    bool bresult = self->__this->source.Pop();
    if (!bresult) {
        Guard guard(self->__this->PendingCustomizationOverflowLock);
        if (self->__this->PendingCustomizationOverflowA.Size != 0) {
            arData = *self->__this->PendingCustomizationOverflowA.pCurrHeadPos;
            typedef BSFaceGenManager::PendingCustomizationData Item;
            typedef LocalQueue<Item, 128> Queue;
            Queue& queue = self->__this->PendingCustomizationOverflowA;
            queue.pCurrHeadPos->~Item();
            ++queue.pCurrHeadPos;
            Item* pageEnd = reinterpret_cast<Item*>(queue.pHead->items) + 128;
            if (queue.pCurrHeadPos >= pageEnd) {
                Queue::Page* next = queue.pHead->next;
                if (queue.pHead == queue.pCurr) {
                    queue.pCurrAddPos = 0;
                    queue.pCurrHeadPos = 0;
                    queue.ppTail = &queue.pHead;
                    queue.pCurr = 0;
                } else {
                    queue.pCurrHeadPos = reinterpret_cast<Item*>(next);
                }
                queue.pHead->next = queue.pAvail;
                Queue::Page* old = queue.pHead;
                queue.pHead = next;
                queue.pAvail = old;
            }
            --queue.Size;
            bresult = true;
        }
    }
    return bresult;
}
}   // namespace ns_BSFaceGenManager_lambda_dbaf74d6_operator_call

// @f4 0x14067b970  shared/facegen/BSFaceGenManager.cpp:1288
namespace ns_CreateHeadHelper {
struct TESRace {
    uint8_t unk000[0x1A0];
    uint32_t Data_iFlags;
};

struct TESNPC {
    uint8_t unk000[0x1B8];
    TESRace* pFormRace;
};

struct BSFaceGenNiNode {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct NiPointer_BSFaceGenNiNode {
    BSFaceGenNiNode* m_pObject;
};

static inline void ReleaseRef(BSFaceGenNiNode* object)
{
    long count0 = _InterlockedDecrement(&object->m_uiRefCount);
    if (count0 == 0)
        object->DeleteThis();
}

extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;

TESNPC* TESNPC_GetRootFaceNPC(TESNPC* object);
uint64_t TESNPC_GetAlternateHeadPartListSize(uint64_t);
bool BSFaceGenManager_CheckNPCUsesPreCalcFace(TESNPC* object);
bool BSFaceGenUtils_BuildHeadNodeForNPC(TESNPC* object, NiPointer_BSFaceGenNiNode* slot, void* arg);
void NiObjectGarbage_Add(BSFaceGenNiNode** object);
void BSFaceGenUtils_CreateHeadForNPC(TESNPC* object, NiPointer_BSFaceGenNiNode* slot, uint8_t flag1, uint8_t flag2, void* arg);

void CreateHeadHelper(TESNPC* apNPC, NiPointer_BSFaceGenNiNode* arspFaceNode, void* arOutHandle, uint8_t abChargen, uint8_t abPrepareForShaders, void* apPendingHeadData)
{
    TESRace* settings = apNPC->pFormRace;
    uint32_t flags = settings->Data_iFlags;
    if (((uint8_t)(flags >> 1) & 1) == 0)
        return;

    bool bpreprocessed = BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
    TESNPC* object = TESNPC_GetRootFaceNPC(apNPC);
    unsigned int uialtSize = reinterpret_cast<int32_t (*)(TESNPC*)>(&TESNPC_GetAlternateHeadPartListSize)(object);

    if (bpreprocessed)
    {
        if (BSFaceGenManager_CheckNPCUsesPreCalcFace(object) && uialtSize == 0)
        {
            if (BSFaceGenUtils_BuildHeadNodeForNPC(object, arspFaceNode, arOutHandle))
                return;
        }
        if (BSFaceGenManager_CheckNPCUsesPreCalcFace(object) && uialtSize == 0)
        {
            BSFaceGenNiNode* temp = arspFaceNode->m_pObject;
            if (temp != 0)
                _InterlockedIncrement(&temp->m_uiRefCount);
            NiObjectGarbage_Add(&temp);
            if (temp != 0)
                ReleaseRef(temp);
            BSFaceGenNiNode* next = arspFaceNode->m_pObject;
            if (next != 0)
            {
                arspFaceNode->m_pObject = 0;
                ReleaseRef(next);
            }
            return;
        }
    }
    BSFaceGenUtils_CreateHeadForNPC(object, arspFaceNode, abChargen, abPrepareForShaders, apPendingHeadData);
}
}   // namespace ns_CreateHeadHelper

// @f4 0x14067baa0  shared/facegen/BSFaceGenManager.cpp:1414
namespace ns_BSFaceGenManager_lambda_b137e7bb_operator_call {
extern unsigned char nodeName[];
extern uint32_t S2_BSFaceGenManager;
extern unsigned char BSClothExtraData_ExtraDataStr[];

void BSFixedString_ctor_char(void*, const char*);
void* NiObjectNET_GetExtraData(void*, void*);
void BSClothExtraData_TeleportToMatchBoneTransform(void*, void*);
void atexit_atonexit(void (*)());
void atexit_lambda_b137e7bb_operator_nodeName();

int BSFaceGenManager_lambda_b137e7bb_operator_call(void*, void* apObj)
{
    void* result = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (result != 0) {
        if ((S2_BSFaceGenManager & 1) == 0) {
            S2_BSFaceGenManager |= 1;
            BSFixedString_ctor_char(nodeName, "head_skin");
            atexit_atonexit(atexit_lambda_b137e7bb_operator_nodeName);
        }
        BSClothExtraData_TeleportToMatchBoneTransform(result, nodeName);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_b137e7bb_operator_call

// @f4 0x14067bb10  shared/facegen/BSFaceGenManager.cpp:1422
namespace ns_BSFaceGenManager_lambda_b137e7bb_helper_func_cdecl {
// The lazily built head-skin bone name and its initialisation guard.  src: reasoned name
extern "C" char nodeName[];
extern "C" uint32_t S2_BSFaceGenManager;

// The exit handler registered for that name.  src: reasoned name
extern "C" void atexit_lambda_b137e7bb_operator_nodeName_address();

// The name of the source table holding the data.  src: reasoned name
extern "C" char BSClothExtraData_ExtraDataStr[];

// Ownership-checked string; its character constructor stores a reference.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* value) throw();
};

extern "C" int atexit_atonexit(void (*handler)());
extern "C" void* NiObjectNET_GetExtraData(void* self, const char* table);
extern "C" void BSClothExtraData_TeleportToMatchBoneTransform(void* self, BSFixedString* name);

// Binds the head-skin transform name to the loaded skin file.  src: reasoned name
int BSFaceGenManager_lambda_b137e7bb_helper_func_cdecl(void* apObj)
{
    void* found = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (found != NULL) {
        if ((S2_BSFaceGenManager & 1) == 0) {
            S2_BSFaceGenManager |= 1;
            new (nodeName) BSFixedString("head_skin");
            atexit_atonexit(atexit_lambda_b137e7bb_operator_nodeName_address);
        }
        BSClothExtraData_TeleportToMatchBoneTransform(found, (BSFixedString*)nodeName);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_b137e7bb_helper_func_cdecl

// @f4 0x14067bba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_55eaf776_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_55eaf776_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_55eaf776_operator_call

// @f4 0x14067bc20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_ed73199a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_ed73199a_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_ed73199a_operator_call

// @f4 0x14067bca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_43311f41_operator_call {
struct lambda_43311f41 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, layout::BSResource_Entry_TriData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_43311f41_operator_call(lambda_43311f41* key, layout::BSResource_RHandleType_Entry_TriData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_43311f41_operator_call

// @f4 0x14067bd50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_57a542ab_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BSFaceGenManager_lambda_57a542ab_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_57a542ab_operator_call

// @f4 0x14067bda0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_57a542ab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenManager_lambda_57a542ab_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_57a542ab_helper_func_cdecl

// @f4 0x14067be20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSFaceGenManager_lambda_5003b07f_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14067be40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_5003b07f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSFaceGenManager_lambda_5003b07f_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_5003b07f_helper_func_cdecl

// @f4 0x14067bed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_77ea9c85_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool BSFaceGenManager_lambda_77ea9c85_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_77ea9c85_operator_call

// @f4 0x14067bf20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_77ea9c85_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenManager_lambda_77ea9c85_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_77ea9c85_helper_func_cdecl

// @f4 0x14067bfc0  game/ai/AIProcess.h:1441
namespace ns_BSFaceGenManager_lambda_a9e2ff44_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_a9e2ff44_operator_call

// @f4 0x14067c000  game/ai/AIProcess.h:1453
namespace ns_BSFaceGenManager_lambda_b6b08283_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BSFaceGenManager_lambda_b6b08283_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_b6b08283_operator_call

// @f4 0x14067c040  game/ai/AIProcess.h:1441
namespace ns_BSFaceGenManager_lambda_69a7574c_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSFaceGenManager_lambda_69a7574c_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_69a7574c_operator_call

// @f4 0x14067c190  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ApplyCharGenMorphFunctor {
struct Target;
struct ApplyCharGenMorphFunctor {
    void* pHeadNode;
    uint64_t pNPC;
    void* sMorphName;
    float fModifierValue;
};
struct TargetArray {
    Target** pBuffer;
    uint64_t pad08;
    uint32_t iSize;
    Target** begin() { Target** p = 0; if (iSize) p = pBuffer; return p; }
    Target** end() { Target** p = 0; if (iSize) p = pBuffer + iSize; return p; }
};
struct Holder {
    uint64_t pad00;
    TargetArray targets;
};
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* mgr, void* source, Target* t, void* extra, float strength);

int BSTArray_ForEach_ApplyCharGenMorphFunctor(Holder* self, ApplyCharGenMorphFunctor* functor)
{
    Target** it = self->targets.begin();
    Target** last = self->targets.end();
    for (; it != last; ++it) {
        if (*it) {
            BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager, functor->pHeadNode, *it, functor->sMorphName, functor->fModifierValue);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ApplyCharGenMorphFunctor

// @f4 0x14067c210  shared/tesforms/character/TESNPC.h:507
namespace ns_TESNPC_ForEachHeadPart_ApplyCharGenMorphFunctor {
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
uint64_t TESNPC_QUsingAlternateHeadPartList(uint64_t);
uint64_t TESNPC_GetAlternateHeadPartList(uint64_t);
uint64_t TESNPC_GetAlternateHeadPartListSize(uint64_t);
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(uint64_t, uint64_t, uint64_t, uint64_t, float);

void TESNPC_ForEachHeadPart_ApplyCharGenMorphFunctor(int64_t self,uint64_t *t)
{
  uint32_t alternateHeadPartListSize;
  uint64_t usingAlternateHeadPartList;
  int64_t *value3;
  uint64_t value4;

  value3 = *(int64_t * *)&((fields::TESNPC *)self)->pHeadPartsA;
  value4 = (uint64_t)((fields::TESNPC *)self)->uiNumHeadParts;
  usingAlternateHeadPartList = TESNPC_QUsingAlternateHeadPartList((uint64_t)(self));
  if ((char)usingAlternateHeadPartList != 0) {
    value3 = (int64_t *)TESNPC_GetAlternateHeadPartList((uint64_t)(self));
    alternateHeadPartListSize = (uint32_t)(TESNPC_GetAlternateHeadPartListSize((uint64_t)(self)));
    value4 = (uint64_t)alternateHeadPartListSize;
  }
  if ((int)value4 != 0) {
    do {
      if (*value3 != 0) {
        BSFaceGenManager_ApplyCharGenMorphToHeadPart((uint64_t)(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager), (uint64_t)(*t), (uint64_t)(*value3), (uint64_t)(t[2]), *(float *)(t + 3));
      }
      value3 = value3 + 1;
      value4 = value4 - 1;
    } while (value4 != 0);
  }
  return;
}
}   // namespace ns_TESNPC_ForEachHeadPart_ApplyCharGenMorphFunctor

// @f4 0x14067c310  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_6a6bb7de {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct BSResource_Entry {
    uint8_t field_00[0x18];
    BSResource_Entry* pNext;
};

struct BSResource_EntryQueue {
    long Lock;
    BSResource_Entry* pHead;
    BSResource_Entry** ppTail;
};

struct BSResource_EntryBucketQueue {
    BSResource_EntryQueue Buckets[32];
    long uiStep;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_TRI(void* target, BSResource_Entry* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_6a6bb7de(BSResource_EntryBucketQueue* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->uiStep;
    } while (_InterlockedCompareExchange(&ring->uiStep, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    BSResource_EntryQueue* bucket = &ring->Buckets[index];
    BSResource_Entry* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&bucket->Lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        BSResource_Entry* first = bucket->pHead;
        bool found;
        if (first) {
            node = first;
            bucket->pHead = first->pNext;
            first->pNext = 0;
            found = true;
            if (!bucket->pHead)
                bucket->ppTail = &bucket->pHead;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&bucket->Lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_TRI(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_6a6bb7de

// @f4 0x14067c4a0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41 {
struct lambda_43311f41 { int aeNewPriority; };   // the members used here

// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41(Group* self, lambda_43311f41* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t curr = *link;
    while (curr != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[curr].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[curr].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSTSmartPointer((char*)BSTSingletonSDMBase_pinstanceS_TRI + 0x200, item2, aFunctor->aeNewPriority);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[curr].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[curr].next;
            --self->count;
        }
        curr = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41

// @f4 0x14067c5c0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85 {
struct BSResource_Entry {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

struct Slot {
    BSResource_Entry* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* owner, BSResource_Entry* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            BSResource_Entry* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->Ctrl & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    BSResource_Entry* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS_TRI;
                    uint32_t kind = target->Ctrl & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(owner + 0x100, target);
                        target->Ctrl;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85

// @f4 0x14067c6e0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb {
struct TraversalVisitor;

int BSFaceGenManager_lambda_b137e7bb_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BSFaceGenManager_lambda_b137e7bb_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb

// @f4 0x14067c7b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_32f222b5 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* IsGeometry();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenManager_lambda_32f222b5_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(NiAVObject* apAVObject, void* visitor)
{
    int econtrol = 0;
    if (apAVObject) {
        if (Leaf* pgeom = apAVObject->IsGeometry()) {
            econtrol = BSFaceGenManager_lambda_32f222b5_operator_call(visitor, pgeom);
        } else if (Node* pnode = apAVObject->IsNode()) {
            uint32_t icount = pnode->count;
            for (uint32_t i = 0; i < icount; ++i) {
                if (econtrol == 1)
                    break;
                NiAVObject* child = pnode->children[i];
                econtrol = BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_32f222b5

// @f4 0x14067c890  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BSFaceGenDB {
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSFaceGenDB_TRI {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    unsigned int BusyList;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>
BSQueuedResourceCollection_BSFaceGenDB_TRI* ConstructBSQueuedResourceCollection_BSFaceGenDB_TRI(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->BusyList = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BSFaceGenDB

// @f4 0x14067c8e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSFaceGenDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_BSFaceGenDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_BSFaceGenDB

// @f4 0x14067c920  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_ctor_BSFaceGenManager {
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTCommonStaticMessageQueue_vftable_BSFaceGenManager[];

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::ObjQueueBase  // src: PDB 1.10.155
void BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(void* queueBuffer);

// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>  // src: PDB 1.10.155
struct BSTCommonStaticMessageQueue
{
    const void* vftable;                 // +0x00
    char gap0[0x78];                     // +0x08
    unsigned char QueueBuffer[0x3000];   // +0x80
    void* pLLQueue;                      // +0x3080

    BSTCommonStaticMessageQueue();
};

BSTCommonStaticMessageQueue::BSTCommonStaticMessageQueue()
{
    unsigned char* queueBuffer = QueueBuffer;
    vftable = BSTCommonStaticMessageQueue_vftable_BSFaceGenManager;
    if (queueBuffer != nullptr)
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(queueBuffer);
        pLLQueue = queueBuffer;
    }
    else
    {
        pLLQueue = nullptr;
    }
}
}   // namespace ns_BSTCommonStaticMessageQueue_ctor_BSFaceGenManager

// @f4 0x14067c9e0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSFaceGenDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor_BSFaceGenDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_ctor_BSFaceGenDB

// @f4 0x14067cad0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSFaceGenManager {
void BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSFaceGenManager(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSFaceGenManager

// @f4 0x14067caf0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager {
struct PendingCustomizationData {
  void *pNPC, *spGeom, *spPendingHeadData, *pOnFinish, *pOnFinishData;
  unsigned short index;
  bool bBlocking;
  void *spFaceGenData;
  PendingCustomizationData()
      : pNPC(0), spGeom(0), spPendingHeadData(0), pOnFinish(0), pOnFinishData(0), index(0),
        bBlocking(false), spFaceGenData(0) {}
};

struct BSTLocklessQueue_PtrMultiProdCons {
  PendingCustomizationData *QueueA[256];
  __declspec(align(128)) volatile unsigned uiQueueStart;
  __declspec(align(128)) volatile unsigned uiQueueFetched;
  __declspec(align(128)) volatile unsigned uiQueueEnd;
  __declspec(align(128)) volatile unsigned uiQueueAlloced;

  BSTLocklessQueue_PtrMultiProdCons &initialize() {
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return *this;
  }
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(BSTLocklessQueue_PtrMultiProdCons *, PendingCustomizationData *);

struct BSTLocklessQueue_ObjQueueBase {
  PendingCustomizationData ObjectA[128];
  BSTLocklessQueue_PtrMultiProdCons Queued, Free;
  BSTLocklessQueue_ObjQueueBase();
};

// src: reasoned from the FaceGen static message queue and its free-entry ring.
BSTLocklessQueue_ObjQueueBase::BSTLocklessQueue_ObjQueueBase() {
  Queued.initialize();
  Free.initialize();
  for (unsigned i = 0; i < 128; ++i)
    BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(&Free, &ObjectA[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager

// @f4 0x14067cd00  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char QueueA[0x800];
    uint32_t uiQueueStart;
    char unknown804[0x7c];
    uint32_t uiQueueFetched;
    char unknown884[0x7c];
    uint32_t uiQueueEnd;
    char unknown904[0x7c];
    uint32_t uiQueueAlloced;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSFaceGenManager();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSFaceGenManager()
{
    memset(QueueA, 0, sizeof(QueueA));
    uiQueueStart = 0;
    uiQueueEnd = 0;
    uiQueueFetched = 0;
    uiQueueAlloced = 0;
    return this;
}

// @f4 0x14067cda0  shared/facegen/BSFaceGenDB.h:125
namespace ns_BSFaceGenDB_TRI_QueuedHandles_ctor {
class QueuedFile;
// BSFaceGenDB::TRI::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t BusyList;
};

// vtables of the collection base and of BSFaceGenDB::TRI::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB[];
extern const void* const BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile[];
extern const void* const BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSFaceGenDB::TRI::QueuedHandles (BSQueuedResourceCollection constructor inlined)
QueuedHandles* ConstructBSFaceGenDB_TRI_QueuedHandles(QueuedHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, true);
    handles->vtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->BusyList = -1;
    handles->vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_ctor

// @f4 0x14067ce10  bsmain/BSQueuedResourceCollection.h:310
namespace ns_BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor {
namespace BSFaceGenDB
{
namespace TRI
{
class QueuedHandles
{
public:
    virtual ~QueuedHandles() throw();

    uint64_t queueState08;
    uint64_t queueState10;
    uint64_t queueState18;
    uint64_t queueState20;
    uint64_t queueState28;
    long references;
};
}
}

void QueuedFile_QueueMe(BSFaceGenDB::TRI::QueuedHandles* handles) throw();

template <class Handles>
struct QueuedResourcePtr
{
    Handles* pPtr;

    ~QueuedResourcePtr() throw()
    {
        Handles* current = pPtr;
        if (current && _InterlockedDecrement(&current->references) == 0)
            delete current;
    }
};

template <class Handles>
class BSAutoQueuedResourceCollection
{
public:
    __forceinline virtual ~BSAutoQueuedResourceCollection() throw()
    {
        if (spCollection.pPtr)
            QueuedFile_QueueMe(spCollection.pPtr);
    }

    QueuedResourcePtr<Handles> spCollection;
    void BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor();
};

template <>
void BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor()
{
    this->BSAutoQueuedResourceCollection::~BSAutoQueuedResourceCollection();
}
}   // namespace ns_BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor

// @f4 0x14067ce60
namespace ns_BSQueuedResourceCollection_dtor_BSFaceGenDB {
void QueuedFile_dtor(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by BSResource_IEntryDB_PostFlushNotify_dtor.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* pNext;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by BSTArray_Clear_BSFaceGenDB.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown BSTArrayBase_dtor does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void BSTArray_Clear_BSFaceGenDB(QueuedFileMember88* a_member, bool a_release);
void BSTArrayBase_dtor(QueuedFileMemberC0* a_member);
void BSResource_IEntryDB_PostFlushNotify_dtor(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 HandlesA_ExtendedBuffer;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		BSTArray_Clear_BSFaceGenDB(&HandlesA_ExtendedBuffer, true);
		BSTArrayBase_dtor(&m_memberC0);
		BSResource_IEntryDB_PostFlushNotify_dtor(&m_member60);
	}
};

class LocalQueuedFile : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void BSQueuedResourceCollection_dtor_BSFaceGenDB();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void LocalQueuedFile::BSQueuedResourceCollection_dtor_BSFaceGenDB()
{
	m_parts.Teardown();
	QueuedFile_dtor(this);
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BSFaceGenDB

// @f4 0x14067ceb0  bscore/BSTArray.inl:155
void BSTArray_Clear_BSFaceGenDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSFaceGenDB(void* apArg1)
{
    BSTArray_Clear_BSFaceGenDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}

// @f4 0x14067cf10  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSFaceGenManager {
struct QueueElem;
extern void BSFaceGenManager_PendingCustomizationData_dtor(QueueElem* elem);
struct QueueElem {
    uint64_t payload[7];
    ~QueueElem() {
        BSFaceGenManager_PendingCustomizationData_dtor(this);
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[128];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue(BSTObjectArena* q) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 128) {
            q->ReleaseHeadPage(true);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(true);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    while (q->pAvail != 0) {
        BSTObjectArena_Page* next = q->pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
        q->pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSFaceGenManager

// @f4 0x14067d040
namespace ns_BSTSmallArray_dtor_BSFaceGenDB {
void BSTArray_Clear_BSFaceGenDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSFaceGenDB(void* apArg1)
{
    BSTArray_Clear_BSFaceGenDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTSmallArray_dtor_BSFaceGenDB

// @f4 0x14067d060  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSFaceGenUtils {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FaceGenData
{
    long uiRefCount;
};

void BSFaceGenUtils_FaceGenData_dtor(FaceGenData* state);

struct BSTSmartPointer_BSFaceGenUtils_FaceGenData
{
    FaceGenData* pPtr;

    void BSTSmartPointer_dtor_BSFaceGenUtils();
};

void BSTSmartPointer_BSFaceGenUtils_FaceGenData::BSTSmartPointer_dtor_BSFaceGenUtils()
{
    FaceGenData* shared = pPtr;
    if (shared && !_InterlockedDecrement(&shared->uiRefCount))
    {
        BSFaceGenUtils_FaceGenData_dtor(shared);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSFaceGenUtils

// @f4 0x14067d120
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSFaceGenManager {
typedef uint8_t SlotStorage38[0x38];
extern void BSFaceGenManager_PendingCustomizationData_dtor(SlotStorage38*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy128SlotsInReverse(SlotStorage38* slots) {
    SlotStorage38* end = slots + 128;
    for (int remaining = 127; remaining >= 0; --remaining) {
        BSFaceGenManager_PendingCustomizationData_dtor(--end);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSFaceGenManager

// @f4 0x14067d1f0  shared/facegen/BSFaceGenDB.h:127
namespace ns_BSFaceGenDB_TRI_QueuedHandles_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile[];
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSFaceGenDB(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {

    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSFaceGenDB(this, true); }
    SmallAllocator ExtendedBuffer;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource;
    }
    HandleArray HandlesA;
};

void BSFaceGenDB_TRI_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_dtor

// @f4 0x14067d260  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager {
struct BSFaceGenUtils_FaceGenData {
    uint32_t uiRefCount;
};

struct BSTSmartPointer_BSFaceGenUtils_FaceGenData {
    BSFaceGenUtils_FaceGenData* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSFaceGenUtils_FaceGenData_dtor(BSFaceGenUtils_FaceGenData* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
BSTSmartPointer_BSFaceGenUtils_FaceGenData* BSTSmartPointer_operator_assign_BSFaceGenManager(BSTSmartPointer_BSFaceGenUtils_FaceGenData* handle, BSTSmartPointer_BSFaceGenUtils_FaceGenData* aRhs)
{
    BSFaceGenUtils_FaceGenData* incoming = aRhs->pPtr;
    BSFaceGenUtils_FaceGenData* ptmp = handle->pPtr;
    if (incoming != ptmp) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->uiRefCount));
        handle->pPtr = incoming;
        if (ptmp && _InterlockedDecrement(reinterpret_cast<long*>(&ptmp->uiRefCount)) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(ptmp);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(ptmp, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager

// @f4 0x14067d2e0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFaceGenUtils_FaceGenData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSFaceGenManager_2(void** self, long* apRhs) {
    long* old = static_cast<long*>(*self);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(apRhs);
        }
        *self = apRhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager_2

// @f4 0x14067d350  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_TRI_QueuedHandles {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct IOTask {
    virtual ~IOTask();
    char unknown008[0x28];
    volatile long iRefCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct BSTSmartPointer {
    IOTask* pPtr;

    BSTSmartPointer* BSTSmartPointer_operator_assign_TRI_QueuedHandles(IOTask* other);
};

// Takes a reference to the new object and releases the old one.
BSTSmartPointer* BSTSmartPointer::BSTSmartPointer_operator_assign_TRI_QueuedHandles(IOTask* apRhs)
{
    IOTask* old = pPtr;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->iRefCount);
        pPtr = apRhs;
        if (old && _InterlockedDecrement(&old->iRefCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TRI_QueuedHandles

// @f4 0x14067d390  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct NiPointer_BSFaceGenModel {
    NiRefObject* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
NiPointer_BSFaceGenModel* NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager(NiPointer_BSFaceGenModel* self, NiRefObject* apObject)
{
    NiRefObject* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager

// @f4 0x14067d3d0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSFaceGenNiNode_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void DeleteThis(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct NiPointer_BSFaceGenNiNode {
    NiRefObject* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
NiPointer_BSFaceGenNiNode* NiPointer_BSFaceGenNiNode_operator_assign(NiPointer_BSFaceGenNiNode* self, NiRefObject* apObject)
{
    NiRefObject* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->DeleteThis(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFaceGenNiNode_operator_assign

// @f4 0x14067d410  gamebryo/corelibs/nimain/nismartpointer.h:143
struct RefCounted
{
	virtual ~RefCounted();
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_BSFaceGenPendingHeadData_operator_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			delete pOld;
	}
	return apThis;
}

// @f4 0x14067d4d0  bsmain/BSQueuedResourceCollection.h:291
namespace ns_BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&iRefCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long iRefCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
IOTask* BSFaceGenDB_TRI_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner67d4d0
{
	void*                         unk00;     // 00
	NiPointer<IOTask> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<IOTask>& BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<IOTask>& LazyObjectOwner67d4d0::BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
		IOTask* object = memory ? BSFaceGenDB_TRI_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		IOTask* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->iRefCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB

// @f4 0x14067d5e0  shared/facegen/BSFaceGenManager.cpp:401
namespace ns_ApplyCharGenMorphFunctor_operator_call {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* a, void* b, void* c, void* d, float e);

struct ApplyCharGenMorphFunctor_operator_call_Struct {
    void* pHeadNode;
    uint64_t pNPC;
    void* sMorphName;
    float fModifierValue;
};

extern "C" int ApplyCharGenMorphFunctor_operator_call(ApplyCharGenMorphFunctor_operator_call_Struct* self, void* apPart)
{
    if (apPart != nullptr) {
        float f = self->fModifierValue;
        void* r9 = self->sMorphName;
        void* r8 = apPart;
        void* rdx = self->pHeadNode;
        void* rcx = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
        BSFaceGenManager_ApplyCharGenMorphToHeadPart(rcx, rdx, r8, r9, f);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ApplyCharGenMorphFunctor_operator_call

// @f4 0x14067d614
namespace ns_BSQueuedResourceCollection_vector_deleting_dtor_BSFaceGenDB {
// src: RTTI for the collection, database and notification interface.
namespace BSFaceGenDB {
    namespace TRI {
        struct DBTraits;
    }
}

namespace BSResource {
    template <class Traits> class EntryDB;

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

// src: PC_PDB_2019 0x141ca7bd0
enum IO_TASK_PRIORITY : int;


static_assert(sizeof(QueuedFile) == 0x60, "QueuedFile base size");

// src: PC_PDB_2019 0x141ca8880
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing);
    virtual ~BSQueuedResourceCollectionBase();
};

// src: RTTI, both base interfaces dispatch to the collection destructor.
template <class Database, int InlineCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing)
        : BSQueuedResourceCollectionBase(priority, parent, queueing) {}
    virtual ~BSQueuedResourceCollection();
};

// src: PC_PDB_2019 0x14067d6c0
template BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::BSQueuedResourceCollection(
    IO_TASK_PRIORITY, QueuedFile*, bool);
}   // namespace ns_BSQueuedResourceCollection_vector_deleting_dtor_BSFaceGenDB

// @f4 0x14067d620
namespace ns_BSFaceGenDB_TRI_QueuedHandles_vector_deleting_dtor {
namespace BSFaceGenDB {
namespace TRI {

struct QueuedHandlesPrimaryBase {
    virtual ~QueuedHandlesPrimaryBase();
    char pad[0x58];
};

struct QueuedHandlesSecondaryBase {
    virtual ~QueuedHandlesSecondaryBase();
};

class QueuedHandles : public QueuedHandlesPrimaryBase, public QueuedHandlesSecondaryBase {
public:
    // src: RTTI 0x14067d620
    virtual ~QueuedHandles();
};

} // namespace TRI
} // namespace BSFaceGenDB

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BSFaceGenDB::TRI::QueuedHandles>();
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_vector_deleting_dtor

// @f4 0x14067d630
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB {
extern "C" void* BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_vftable[];
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct IOTask {
    virtual ~IOTask();
    uint8_t pad08[0x28];
    volatile long iRefCount;
};

// Queued resource collection (QueuedHandles of TRI of BSFaceGenDB): vtable at 0, handle block at 8.
struct BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles {
    void* vtbl;
    IOTask* spCollection;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// Original: BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::scalar deleting destructor. src: reasoned name
void* BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles::DeletingDtor(uint32_t flags)
{
    vtbl = BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_vftable;
    if (spCollection) {
        QueuedFile_QueueMe(spCollection);
    }
    IOTask* block = spCollection;
    if (block && _InterlockedDecrement(&block->iRefCount) == 0) {
        delete block;
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr(), this, false);
    }
    return this;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB

// @f4 0x14067d6c0
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB {
// src: PC_PDB_2019 0x14067d6c0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::scalar deleting destructor

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSFaceGenDB(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a two-slot small array of handle entries
struct BSTArray {
    ~BSTArray() throw() {
        BSTArray_Clear_BSFaceGenDB(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>
struct FaceQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~FaceQueuedCollection() throw() {}
    BSTArray HandlesA;
    uint32_t BusyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued face collection and, when asked, returns its memory to the heap.
FaceQueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB(FaceQueuedCollection* self, unsigned int flags) {
    self->~FaceQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB

// @f4 0x14067d750
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSFaceGenManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSFaceGenManager(void** self, uint32_t flags) {
    self[1552] = nullptr;
    self[0] = BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSFaceGenManager

// @f4 0x14067d7b0
namespace ns_BSTMessageQueue_scalar_deleting_dtor_BSFaceGenManager {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_dtor_BSFaceGenManager(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTMessageQueue_scalar_deleting_dtor_BSFaceGenManager

// @f4 0x14067d800
namespace ns_BSFaceGenPendingHeadData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenPendingHeadData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenPendingHeadData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenPendingHeadData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenPendingHeadData_scalar_deleting_dtor

// @f4 0x14067d860
namespace ns_BSFaceGenUtils_FaceGenData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenUtils_FaceGenData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenUtils_FaceGenData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenUtils_FaceGenData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenUtils_FaceGenData_scalar_deleting_dtor

// @f4 0x14067d8c0
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB {
namespace BSFaceGenDB
{
    namespace TRI
    {
        struct DBTraits;
        class TriData;
    }
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy> class BSTSmartPointer
{
};

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TriEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x22e0];

        EntryBucketQueue<TriEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;

namespace
{
    class HandleEntry
    {
    public:
        void* pUnk00;
        uint64_t name;

        void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB(unsigned int uiFlags);
    };
}

// src: PC_PDB_2019 0x14067d8c0
void* HandleEntry::BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB(unsigned int uiFlags)
{
    extern void BSFixedString_dtor(void*);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(this) + 8);

    BSResource::TriEntry* pResource = reinterpret_cast<BSResource::TriEntry*>(pUnk00);
    if (pResource)
    {
        BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* pDatabase = BSTSingletonSDMBase_pinstanceS_TRI;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB

// @f4 0x14067d970
namespace ns_BSFaceGenManager_PendingCustomizationData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenManager_PendingCustomizationData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenManager_PendingCustomizationData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenManager_PendingCustomizationData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_scalar_deleting_dtor

// @f4 0x14067d9d0
namespace ns_BSFaceGenDB_TRI_QueuedHandles_scalar_deleting_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile[];
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSFaceGenDB(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// Original: BSFaceGenDB::TRI::QueuedHandles::scalar deleting destructor. src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSFaceGenDB(this, true); }
    SmallAllocator ExtendedBuffer;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource;
    }
    HandleArray HandlesA;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* BSFaceGenDB_TRI_QueuedHandles_scalar_deleting_dtor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_scalar_deleting_dtor

// @f4 0x14067dab0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSFaceGenManager {
extern "C" void* BSTObjectArena_Reserve_BSFaceGenManager(void* self);
extern "C" void BSFaceGenManager_PendingCustomizationData_ctor(void* self, void* arg);

struct BSTObjectArena {
    uint8_t unk00[0x30];
    uint32_t Size;
};

extern "C" uint32_t BSTObjectArena_Add_BSFaceGenManager(BSTObjectArena* self, void* arElem)
{
    void* p = BSTObjectArena_Reserve_BSFaceGenManager(self);
    if (p != nullptr) {
        BSFaceGenManager_PendingCustomizationData_ctor(p, arElem);
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSFaceGenManager

// @f4 0x14067daf0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[256];
    char pad800[0x80];
    volatile long uiQueueFetched;
    char pad884[0x7c];
    volatile long uiQueueEnd;
    char pad904[0x7c];
    volatile long uiQueueAlloced;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(BSTLocklessQueue_PtrMultiProdCons* ring, void* apElement)
{
    unsigned int i = ring->uiQueueAlloced;
    for (;;) {
        if (((ring->uiQueueFetched ^ (i + 1)) & 0xff) == 0) {
            Sleep(0);
            i = ring->uiQueueAlloced;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->uiQueueAlloced, i + 1, i) == i) {
            break;
        }
        i = ring->uiQueueAlloced;
    }
    ring->QueueA[i & 0xff] = apElement;
    unsigned int j = ring->uiQueueEnd;
    while (ring->QueueA[j & 0xff]) {
        if (ring->uiQueueEnd == ring->uiQueueAlloced) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->uiQueueEnd, j + 1, j) != j) {
            break;
        }
        j = ring->uiQueueEnd;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager

// @f4 0x14067dc90  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSFaceGenManager {
struct QueueElem;
extern void BSFaceGenManager_PendingCustomizationData_dtor(QueueElem* elem);
struct QueueElem {
    uint64_t payload[7];
    ~QueueElem() {
        BSFaceGenManager_PendingCustomizationData_dtor(this);
    }
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[128];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (clear object-destructed paged queue entries and optionally release page pool)
void ClearPagedQueue(BSTObjectArena* q, bool abFreeMemory) {
    while (q->Size != 0) {
        q->pCurrHeadPos->~QueueElem();
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 128) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    if (abFreeMemory) {
        while (q->pAvail != 0) {
            BSTObjectArena_Page* next = q->pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
            q->pAvail = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSFaceGenManager

// @f4 0x14067ddd0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct BSTLocklessQueue_PtrMultiProdCons {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager();

    uint64_t         QueueA[0x100];  // 000
    Bucket buckets[4];    // 800
};

void BSTLocklessQueue_PtrMultiProdCons::BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager()
{
    memset(QueueA, 0, sizeof(QueueA));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager

// @f4 0x14067de10  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSFaceGenManager {
extern "C" void BSFaceGenManager_PendingCustomizationData_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BSFaceGenManager(void* self, uint8_t flag);

struct BSTObjectArena {
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    uint64_t pCurrHeadPos;
    uint32_t Size;
};

extern "C" void BSTObjectArena_ClearFront_BSFaceGenManager(BSTObjectArena* self, uint8_t abFreeMemory)
{
    BSFaceGenManager_PendingCustomizationData_dtor(reinterpret_cast<void*>(self->pCurrHeadPos));
    uint64_t limit = self->pHead + 0x1C00;
    self->pCurrHeadPos += 0x38;
    if (self->pCurrHeadPos >= limit) {
        BSTObjectArena_RemoveHeadPage_BSFaceGenManager(self, abFreeMemory);
    }
    --self->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSFaceGenManager

// @f4 0x14067df10  bsmain/BSQueuedResourceCollection.h:237
void BSTArray_Clear_BSFaceGenDB(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSFaceGenDB(void* apArg1)
{
    BSTArray_Clear_BSFaceGenDB((uint8_t*)apArg1 + 0x88, true);
}

// @f4 0x14067df20  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSFaceGenDB {
struct BSQueuedResourceCollection { char pad00[0x78]; unsigned int uiBusyCount; };   // the members used here

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSFaceGenDB(BSQueuedResourceCollection* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(apThis, acBuffer);
	apThis->uiBusyCount = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSFaceGenDB

// @f4 0x14067df40  bsmain/BSQueuedResourceCollection.h:234
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long iKey;
    unsigned long long pLeft;
    unsigned long long pRight;
    unsigned long long ppRoot;
    unsigned long long uiParentAndBlack;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long spParent;
    unsigned long long pChildren;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long pNext;
    int uiBusyCount;                // 0x78
    unsigned int ePreviousPriority;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int BusyList;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount_BSFaceGenDB(UnkSlotList* list)
{
    unsigned int* link = &list->BusyList;
    for (unsigned int index = list->BusyList; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->uiBusyCount;
    }
    return list->uiBusyCount;
}

// @f4 0x14067dfe0  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSFaceGenDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BSFaceGenDB(void* apThis, void* aeOldPriority, int aeNewPriority)
{
	int iValue = aeNewPriority;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41(apThis, &iValue);
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSFaceGenDB

// @f4 0x14067e000  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSFaceGenDB {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BSFaceGenDB(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_TRI, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSFaceGenDB

// @f4 0x14067e020  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BSFaceGenDB {
struct BSQueuedResourceCollection { char pad00[0x78]; unsigned int uiBusyCount; };   // the members used here

void BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BSFaceGenDB(BSQueuedResourceCollection* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(apThis, acBuffer);
	apThis->uiBusyCount = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BSFaceGenDB

// @f4 0x14067e050  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BSFaceGenDB {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; } }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey iKey;
};

// src: PC_PDB_2019 0x14067e050
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = iKey.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    iKey.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSFaceGenDB

// @f4 0x14067e0a0  gamebryo/corelibs/nimain/nigeometrydataiterators.h:424
// src: PDB 1.10.155 (name)
struct NiGeometryDataIteratorNiPoint3 {
    const NiPoint3* m_pvCurrentPosition;

    void NiGeometryDataIteratorNiPoint3_Get_BSFaceGenManager(NiPoint3* kValue) const;
};

// Copies the held point out.
void NiGeometryDataIteratorNiPoint3::NiGeometryDataIteratorNiPoint3_Get_BSFaceGenManager(NiPoint3* kValue) const
{
    *kValue = *m_pvCurrentPosition;
}

// @f4 0x14067e0c0  gamebryo/corelibs/nimain/nigeometrydataiterators.h:359
struct TargetData
{
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Context
{
    uint64_t m_pvCurrentPosition;
    uint64_t m_iStride;
};

extern "C" void NiGeometryDataIteratorNiPoint3_Get_int64(Context* self, uint64_t iIndex, TargetData* kValue)
{
    uint64_t* array = (uint64_t*)self->m_iStride;
    uint64_t pcPosition = self->m_pvCurrentPosition + (iIndex * self->m_iStride);

    uint32_t* pfStoredVal = (uint32_t*)pcPosition;

    kValue->x = pfStoredVal[0];
    kValue->y = pfStoredVal[1];
    kValue->z = pfStoredVal[2];
}

// @f4 0x14067e0f0  shared/facegen/BSFaceGenModel.h:144
struct BSFaceGenModel {
    uint64_t unk00;
    uint64_t unk08;
    void* spMeshData;
    void* GetModelMeshData();
};

void* BSFaceGenModel::GetModelMeshData() {
    return &spMeshData;
}

// @f4 0x14067e100  bscore/bstlocklessqueue.h:211
// Reasoned: a 256-entry ring; the number of entries between the read (0x800) and write (0x900) positions.
struct BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager_Ring
{
    int32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager() const;

    uint8_t  unk00[0x800];
    volatile uint32_t uiQueueStart;  // 0x800
    uint8_t  unkPad[0xfc];
    volatile uint32_t uiQueueEnd; // 0x900
};

int32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager_Ring::BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager() const
{
    uint32_t write = uiQueueEnd;
    uint32_t read = uiQueueStart;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}

// @f4 0x14067e130  bscore/bstlocklessqueue.h:373
// Reasoned: a 256-entry ring; the number of entries between the read (0x2400) and write (0x2500) positions.
struct BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager_Ring
{
    int32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager() const;

    uint8_t  unk00[0x2400];
    volatile uint32_t Queued_uiQueueStart;  // 0x2400
    uint8_t  unkPad[0xfc];
    volatile uint32_t Queued_uiQueueEnd; // 0x2500
};

int32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager_Ring::BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager() const
{
    uint32_t write = Queued_uiQueueEnd;
    uint32_t read = Queued_uiQueueStart;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}

// @f4 0x14067e160  shared/tesforms/character/TESRace.h:788
namespace ns_TESRace_GetWrinkleMapPath {

struct FaceRelatedData {
    char unknown000[0x60];
    BSFixedString WrinkleMapPath;
};

void* BSFixedString_QString(BSFixedString* member);

// src: reasoned name
struct TESRace {
    char unknown000[0x698];
    FaceRelatedData* parts[1];

    void* TESRace_GetWrinkleMapPath(int index);
};

// The value of the indexed part's member, or null when the part is missing.
void* TESRace::TESRace_GetWrinkleMapPath(int aSex)
{
    FaceRelatedData* part = parts[aSex];
    if (part)
        return BSFixedString_QString(&part->WrinkleMapPath);
    return 0;
}
}   // namespace ns_TESRace_GetWrinkleMapPath

// @f4 0x14067e180  gamebryo/corelibs/nimain/BSGeometry.h:231
bool BSGeometry_HasVertexAttribute(uint64_t auiVertexDesc, uint32_t aiAttrib)
{
    uint64_t mask = 0x40100000000000ULL;
    uint64_t shifted_mask = mask << aiAttrib;

    return (auiVertexDesc & shifted_mask) != 0;
}

// @f4 0x14067e1a0  bscore/bstlocklessqueue.h:57
// Reasoned: the distance from a to b around a ring of the given (power-of-two) size.
int32_t BSTLocklessQueue_LocklessQueueSize(int32_t a, int32_t b, int32_t size)
{
    int32_t mask = size - 1;
    int32_t istart = a & mask;
    int32_t iend = b & mask;
    if (iend >= istart)
        return iend - istart;
    return iend - istart + size;
}

// @f4 0x14067e1c0  gamebryo/corelibs/nimain/nitconvertingstrideiterator.h:170
struct ObjectWithValues {
  uint64_t m_pvCurrentPosition;
  uint64_t m_iStride;
};

void NiTConvertingStrideIterator_NiPoint3_Next(ObjectWithValues *object) {
  uint64_t value = object->m_iStride;
  object->m_pvCurrentPosition += value;
}

// @f4 0x14067e1d0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct BSTLocklessQueue_PtrMultiProdCons {
    void* QueueA[256];
    volatile long uiQueueStart;
    char pad804[0x7c];
    volatile long uiQueueFetched;
    char pad884[0x7c];
    volatile long uiQueueEnd;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(BSTLocklessQueue_PtrMultiProdCons* ring)
{
    unsigned int i = ring->uiQueueStart;
    for (;;) {
        if (i == ring->uiQueueEnd)
            return 0;
        if (_InterlockedCompareExchange(&ring->uiQueueStart, i + 1, i) == i)
            break;
        i = ring->uiQueueStart;
    }
    void* pelement = ring->QueueA[i & 0xff];
    ring->QueueA[i & 0xff] = 0;
    unsigned int j = ring->uiQueueFetched;
    while (!ring->QueueA[ring->uiQueueFetched & 0xff]) {
        if (ring->uiQueueFetched == ring->uiQueueStart)
            break;
        if (_InterlockedCompareExchange(&ring->uiQueueFetched, j + 1, j) != j)
            break;
        j = ring->uiQueueFetched;
    }
    return pelement;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager

// @f4 0x14067e280  bsmain/BSQueuedResourceCollection.h:244
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSFaceGenDB()
{
}

// @f4 0x14067e290  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSFaceGenManager {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSFaceGenManager(Obj* apPage) { return (Obj*)(apPage + 0x1c00); }
}   // namespace ns_BSTObjectArena_PageEnd_BSFaceGenManager

// @f4 0x14067e2a0  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_Pop_BSFaceGenManager {
void BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager();

void BSTCommonStaticMessageQueue_Pop_BSFaceGenManager(void)
{
    BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_Pop_BSFaceGenManager

// @f4 0x14067e2b0  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSFaceGenManager {
struct Object;

struct Object
{
    uint8_t pad0[0x1c00];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSFaceGenManager(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(&apArg1->m8);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSFaceGenManager

// @f4 0x14067e2c0  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_Push_BSFaceGenManager {
// BSFaceGenManager::PendingCustomizationData  // src: PDB 1.10.155
struct PendingCustomizationData;

// BSTLocklessQueue::PtrMultiProdCons<...>::Next  // src: PDB 1.10.155
extern "C" PendingCustomizationData* BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(unsigned char* arQueue);

// BSFaceGenManager::PendingCustomizationData::PendingCustomizationData  // src: PDB 1.10.155
extern "C" PendingCustomizationData* BSFaceGenManager_PendingCustomizationData_ctor(PendingCustomizationData* apDest, const PendingCustomizationData* apSrc);

// BSTLocklessQueue::PtrMultiProdCons<...>::Add  // src: PDB 1.10.155
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(unsigned char* arQueue, PendingCustomizationData* apNode);

// BSTCommonStaticMessageQueue<PendingCustomizationData,128>  // src: PDB 1.10.155
struct BSTCommonStaticMessageQueue
{
    unsigned char pad[0x3080];
    unsigned char* pLLQueue;
};

// BSTCommonStaticMessageQueue<...>::Push  // src: PDB 1.10.155
extern "C" bool BSTCommonStaticMessageQueue_Push_BSFaceGenManager(BSTCommonStaticMessageQueue* this_, const PendingCustomizationData* aMessage)
{
    unsigned char* queues = this_->pLLQueue;
    PendingCustomizationData* node = BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(queues + 0x2600);
    bool pushed = node != nullptr;
    if (pushed)
    {
        PendingCustomizationData* placed = node ? BSFaceGenManager_PendingCustomizationData_ctor(node, aMessage) : node;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(this_->pLLQueue + 0x1c00, placed);
    }
    return pushed;
}
}   // namespace ns_BSTCommonStaticMessageQueue_Push_BSFaceGenManager

// @f4 0x14067e340  bssystem/BSTMessageQueue.h:212
struct Inner
{
    unsigned char pad00[0x2400];
    volatile unsigned int Queued_uiQueueStart;
    unsigned char pad01[0x2500 - 0x2404];
    volatile unsigned int Queued_uiQueueEnd;
};

struct Outer
{
    unsigned char pad00[0x3080];
    Inner* pLLQueue;
};

// Wrap-around byte distance from Queued_uiQueueStart to Queued_uiQueueEnd (result in 0..255).
int BSTCommonStaticMessageQueue_QCount(Outer* self)
{
    Inner* p = self->pLLQueue;
    int a = p->Queued_uiQueueEnd;
    int b = p->Queued_uiQueueStart;
    b &= 0xFF;
    a &= 0xFF;
    if (a >= b)
        return a - b;
    return a - b + 256;
}

// @f4 0x14067e370  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_BSFaceGenManager {
// BSTObjectArena_QEmpty_BSFaceGenManager: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct BSTObjectArena {
    uint64_t pHead;  // 00
    uint64_t ppTail;  // 08
    uint64_t pCurr;  // 10
    uint64_t pAvail;  // 18
    uint64_t pCurrAddPos;  // 20
    uint64_t pCurrHeadPos;  // 28
    uint32_t Size;  // 30

    bool BSTObjectArena_QEmpty_BSFaceGenManager();
};

bool BSTObjectArena::BSTObjectArena_QEmpty_BSFaceGenManager()
{
    return Size == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSFaceGenManager

// @f4 0x14067e380  shared/tesforms/character/TESNPC.h:458
namespace ns_TESNPC_QFaceDetails {
class BGSTextureSet;
struct TESNPC {
    char m_pad_0x0[0x248];
    char* pHeadRelatedData;
    void* QFaceDetails();
};

void* TESNPC::QFaceDetails() { return pHeadRelatedData ? *(void**)(pHeadRelatedData + 0x10) : 0; }
}   // namespace ns_TESNPC_QFaceDetails

// @f4 0x14067e3a0  bscore/BSTObjectArena.h:562
struct UnkObject {
    uint64_t pHead;
    uint64_t ppTail;
    uint64_t pCurr;
    uint64_t pAvail;
    uint64_t pCurrAddPos;
    void* pCurrHeadPos;
};

void* BSTObjectArena_QFront(UnkObject* self) {
    return self->pCurrHeadPos;
}

// @f4 0x14067e3b0  bscore/BSTObjectArena.h:154
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[48];
    int Size;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_BSFaceGenManager(Owner* p) { return p->Size; }

// @f4 0x14067e3c0  shared/tesforms/character/BGSHeadPart.h:131
// Reasoned: bit 5 of the signed flag byte at 0x70.
struct BGSHeadPart_QUseBodyTexture_Object
{
    uint32_t BGSHeadPart_QUseBodyTexture() const;

    uint8_t unk00[0x70];
    char    cFlags; // 0x70
};

uint32_t BGSHeadPart_QUseBodyTexture_Object::BGSHeadPart_QUseBodyTexture() const
{
    return ((uint32_t)cFlags & 0x20) >> 5;
}

// @f4 0x14067e3d0  bssystem/BSTSmartPointer.h:468
namespace ns_BSTSmartPointerGamebryoRefCount_BSFaceGenDB_TRI_QueuedHandles_Release {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct QueuedHandles {
    virtual ~QueuedHandles();
    char unknown008[0x28];
    volatile long iRefCount;
};

// Drops one reference to the object.
void BSTSmartPointerGamebryoRefCount_BSFaceGenDB_TRI_QueuedHandles_Release(QueuedHandles* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->iRefCount) == 0)
        delete apPtr;
}
}   // namespace ns_BSTSmartPointerGamebryoRefCount_BSFaceGenDB_TRI_QueuedHandles_Release

// @f4 0x14067e3f0  bssystem/BSTSmartPointer.h:428
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void BSFaceGenUtils_FaceGenData_dtor();
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

// BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Release  // src: PDB 1.10.155
void BSTSmartPointerIntrusiveRefCount_BSFaceGenUtils_FaceGenData_Release(long* apPtr)
{
    if (apPtr != nullptr && _InterlockedDecrement(apPtr) == 0)
    {
        BSFaceGenUtils_FaceGenData_dtor();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((__int64)&MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((__int64)&MemoryManager_Instance_cbuffer, (__int64)apPtr, 0);
    }
}

// @f4 0x14067e480  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSFaceGenManager {
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::RemoveHeadPage  // src: PDB 1.10.155

void Deallocate(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate


// Arena of 128 PendingCustomizationData objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x1c00];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void RemoveHeadPage(bool abFreeMemory);
};

void BSTObjectArena::RemoveHeadPage(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pnext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory)
    {
        this->Deallocate(pHead);
        this->pHead = pnext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pnext;
        this->pAvail = oldHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSFaceGenManager

// @f4 0x14067e500  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSFaceGenManager {
// Arena block: next link stored at +0x1c00 (total 0x1c08 bytes).
struct Blk132 {
    char pad1[0x1C00];      // Q4 debt
    Blk132* next;           // +0x1c00
};

extern void* BSTObjectArenaHeapAlloc_Allocate(void*, size_t);

// Stand-in (Q5 flagged until include/ has the class).
class BSTObjectArena {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    Blk132** ppTail;           // +0x08 tail-link pointer
    Blk132* pCurr;            // +0x10 current block
    Blk132* pAvail;            // +0x18 freelist head
    void* pCurrAddPos;              // +0x20 cursor
    void* pCurrHeadPos;              // +0x28 first block
    uint32_t Size;           // +0x30 count

    void* BSTObjectArena_Reserve_BSFaceGenManager();
};

void* BSTObjectArena::BSTObjectArena_Reserve_BSFaceGenManager()
{
    if (pCurr == 0 || pCurrAddPos == (void*)((char*)pCurr + 0x1c00)) {
        Blk132* b = pAvail;
        if (b) {
            pAvail = b->next;
        } else {
            b = (Blk132*)BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Blk132));
        }
        if (b) {
            b->next = 0;
            *ppTail = b;
            ppTail = &b->next;
        }
        pCurr = b;
        pCurrAddPos = b;
        if (pCurrHeadPos == 0) {
            pCurrHeadPos = b;
        }
    }
    void* presult = pCurrAddPos;
    Size++;
    pCurrAddPos = (char*)presult + 0x38;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSFaceGenManager

// @f4 0x14067e640  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(void* ring);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(void* ring, void* ptr);
extern "C" void BSFaceGenManager_PendingCustomizationData_operator_assign(void* a, void* b);
extern "C" void BSFaceGenManager_PendingCustomizationData_dtor(void* a);

struct BSTCommonStaticMessageQueue {
    uint8_t unk00[0x3080];
    uint8_t* pLLQueue;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager(BSTCommonStaticMessageQueue* self, void* aMessage)
{
    void* rbx;
    if (self->pLLQueue != nullptr) {
        rbx = BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(self->pLLQueue + 0x1c00);
    } else {
        rbx = nullptr;
    }
    bool bresult = rbx != nullptr;
    if (bresult) {
        BSFaceGenManager_PendingCustomizationData_operator_assign(aMessage, rbx);
        BSFaceGenManager_PendingCustomizationData_dtor(rbx);
        BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(self->pLLQueue + 0x2600, rbx);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager

// @f4 0x14067e6d0  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_TryPush_BSFaceGenManager {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(void* self);
extern "C" void* BSFaceGenManager_PendingCustomizationData_ctor(void* self, void* arg);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(void* self, void* arg);

struct BSTCommonStaticMessageQueue {
    uint8_t unk00[0x3080];
    uint8_t* pLLQueue;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush_BSFaceGenManager(BSTCommonStaticMessageQueue* self, void* aMessage)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(self->pLLQueue + 0x2600);
    bool bresult = rax != nullptr;
    if (bresult) {
        if (rax != nullptr) {
            rax = BSFaceGenManager_PendingCustomizationData_ctor(rax, aMessage);
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(self->pLLQueue + 0x1c00, rax);
    }
    return bresult;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPush_BSFaceGenManager

// @f4 0x142a532c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager

// @f4 0x142a532f0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSFaceGenManager(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a53300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager

// @f4 0x142a53310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager

// @f4 0x142a53320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager

// @f4 0x142a53330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager

// @f4 0x142a53340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager

// @f4 0x142a53350  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager);
}

// @f4 0x142a53360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager

// @f4 0x142a53370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager

// @f4 0x142a53380  shared/facegen/BSFaceGenManager.cpp:80
namespace ns_init_BSFaceGenManager_bApplyWrinkles {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Add(void* object);
};

extern StaticObjectRegistry* SettingT_INISettingCollection_pCollection;
extern char BSFaceGenManager_bApplyWrinkles[];

void SettingT_INISettingCollection_InitCollection();
void atexit_BSFaceGenManager_bApplyWrinkles();
int atexit_atonexit(void (*function)());

// Static initializer: registers a global object under memory context 0x63, then schedules its exit-time cleanup.
void init_BSFaceGenManager_bApplyWrinkles()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(BSFaceGenManager_bApplyWrinkles);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_BSFaceGenManager_bApplyWrinkles);
}
}   // namespace ns_init_BSFaceGenManager_bApplyWrinkles

// @f4 0x142a533e0  shared/facegen/BSFaceGenManager.cpp:73
namespace ns_init_BSFaceGenManager_bDisableCustomFaceGeneration {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bDisableCustomFaceGeneration;   // INISetting "bDisableCustomFaceGeneration:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bDisableCustomFaceGeneration();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisableCustomFaceGeneration:General": registers it with the INISettingCollection.
// src: STRING "bDisableCustomFaceGeneration:General" (the key of the setting at BSFaceGenManager_bDisableCustomFaceGeneration)
void InitINISetting_bDisableCustomFaceGeneration_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bDisableCustomFaceGeneration);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bDisableCustomFaceGeneration);
}
}   // namespace ns_init_BSFaceGenManager_bDisableCustomFaceGeneration

// @f4 0x142a53440  shared/facegen/BSFaceGenManager.cpp:92
namespace ns_init_BSFaceGenManager_bLoadBackgroundFaceGen {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bLoadBackgroundFaceGen;   // INISetting "bLoadBackgroundFaceGen:BackgroundLoad"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bLoadBackgroundFaceGen();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadBackgroundFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the key of the setting at BSFaceGenManager_bLoadBackgroundFaceGen)
void InitINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bLoadBackgroundFaceGen);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bLoadBackgroundFaceGen);
}
}   // namespace ns_init_BSFaceGenManager_bLoadBackgroundFaceGen

// @f4 0x142a534a0  shared/facegen/BSFaceGenManager.cpp:79
namespace ns_init_BSFaceGenManager_bUseCustomizationMorphs {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseCustomizationMorphs;   // INISetting "bUseCustomizationMorphs:FaceGen"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseCustomizationMorphs();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCustomizationMorphs:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseCustomizationMorphs:FaceGen" (the key of the setting at BSFaceGenManager_bUseCustomizationMorphs)
void InitINISetting_bUseCustomizationMorphs_FaceGen()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseCustomizationMorphs);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseCustomizationMorphs);
}
}   // namespace ns_init_BSFaceGenManager_bUseCustomizationMorphs

// @f4 0x142a53500  shared/facegen/BSFaceGenManager.cpp:77
namespace ns_init_BSFaceGenManager_bUseEyeEnvMapping {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseEyeEnvMapping;   // INISetting "bUseEyeEnvMapping:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseEyeEnvMapping();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseEyeEnvMapping:General": registers it with the INISettingCollection.
// src: STRING "bUseEyeEnvMapping:General" (the key of the setting at BSFaceGenManager_bUseEyeEnvMapping)
void InitINISetting_bUseEyeEnvMapping_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseEyeEnvMapping);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseEyeEnvMapping);
}
}   // namespace ns_init_BSFaceGenManager_bUseEyeEnvMapping

// @f4 0x142a53560  shared/facegen/BSFaceGenManager.cpp:72
namespace ns_init_BSFaceGenManager_bUseFaceGenPreprocessedHeads {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseFaceGenPreprocessedHeads;   // INISetting "bUseFaceGenPreprocessedHeads:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseFaceGenPreprocessedHeads:General": registers it with the INISettingCollection.
// src: STRING "bUseFaceGenPreprocessedHeads:General" (the key of the setting at BSFaceGenManager_bUseFaceGenPreprocessedHeads)
void InitINISetting_bUseFaceGenPreprocessedHeads_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseFaceGenPreprocessedHeads);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads);
}
}   // namespace ns_init_BSFaceGenManager_bUseFaceGenPreprocessedHeads

// @f4 0x142a535c0  shared/facegen/BSFaceGenManager.cpp:76


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseMultiThreadedFaceGen;   // INISetting "bUseMultiThreadedFaceGen:BackgroundLoad"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseMultiThreadedFaceGen();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseMultiThreadedFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the key of the setting at BSFaceGenManager_bUseMultiThreadedFaceGen)
void InitINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseMultiThreadedFaceGen);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseMultiThreadedFaceGen);
}

// @f4 0x142a53620  shared/facegen/BSFaceGenManager.cpp:78
namespace ns_init_BSFaceGenManager_bUseRaceMorph {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseRaceMorph;   // INISetting "bUseRaceMorph:FaceGen"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseRaceMorph();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseRaceMorph:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseRaceMorph:FaceGen" (the key of the setting at BSFaceGenManager_bUseRaceMorph)
void InitINISetting_bUseRaceMorph_FaceGen()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseRaceMorph);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseRaceMorph);
}
}   // namespace ns_init_BSFaceGenManager_bUseRaceMorph

// @f4 0x142a53760  shared/facegen/BSFaceGenManager.cpp:85
namespace ns_init_BSFaceGenManager_uiNumActorsAllowedToMorph {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Add(Registration* entry);
};

extern Registry* SettingT_INISettingCollection_pCollection;
extern Registration BSFaceGenManager_uiNumActorsAllowedToMorph;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_INISettingCollection_InitCollection();
void atexit_BSFaceGenManager_uiNumActorsAllowedToMorph();
void atexit_atonexit(void (*cleanup)());

void init_BSFaceGenManager_uiNumActorsAllowedToMorph()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_uiNumActorsAllowedToMorph);
    etMemContextS = previousContext;
    atexit_atonexit(atexit_BSFaceGenManager_uiNumActorsAllowedToMorph);
}
}   // namespace ns_init_BSFaceGenManager_uiNumActorsAllowedToMorph

// @f4 0x142a537c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSFaceGenManager {
extern float DEG_1_BSFaceGenManager;
extern float DEG_15_BSFaceGenManager;

void init_DEG_15_BSFaceGenManager()
{
	DEG_15_BSFaceGenManager = 15.0f * DEG_1_BSFaceGenManager;
}
}   // namespace ns_init_DEG_15_BSFaceGenManager

// @f4 0x142a537e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSFaceGenManager {
extern float DEG_TO_RAD_BSFaceGenManager;
extern float DEG_1_BSFaceGenManager;

void init_DEG_1_BSFaceGenManager()
{
    DEG_1_BSFaceGenManager = DEG_TO_RAD_BSFaceGenManager;
}
}   // namespace ns_init_DEG_1_BSFaceGenManager

// @f4 0x142a53800  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSFaceGenManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSFaceGenManager, 0);
}

// @f4 0x142a53810  shared/facegen/BSFaceGenManager.cpp:566
namespace ns_init_HeadModelArgs {
extern unsigned char HeadModelArgs_bPrepareAfterLoad;
void atexit_atonexit(void (*)());
void atexit_HeadModelArgs();

void init_HeadModelArgs()
{
    HeadModelArgs_bPrepareAfterLoad = (HeadModelArgs_bPrepareAfterLoad & 0xea) | 0x2a;
    atexit_atonexit(atexit_HeadModelArgs);
}
}   // namespace ns_init_HeadModelArgs

// @f4 0x142a53830  shared/facegen/BSFaceGenManager.cpp:1039
namespace ns_init_UpdateLock_BSFaceGenManager {
extern uint8_t atexit_UpdateLock;
void* atexit_atonexit(void*);

void init_UpdateLock_BSFaceGenManager(void) {
    atexit_atonexit(&atexit_UpdateLock);
}
}   // namespace ns_init_UpdateLock_BSFaceGenManager

// @f4 0x142a53960  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenManager {
extern float fHk2BSScaleSC_BSFaceGenManager;
extern float fBS2HkScaleSC_BSFaceGenManager;

void init_bhkConvert_fBS2HkScaleSC_BSFaceGenManager()
{
    fBS2HkScaleSC_BSFaceGenManager = 1.0f / fHk2BSScaleSC_BSFaceGenManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenManager

// @f4 0x142a53980  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSFaceGenManager;
extern float fMaxAngleToConsiderForwardC_BSFaceGenManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenManager()
{
    fMaxAngleToConsiderForwardC_BSFaceGenManager = DEG_15_BSFaceGenManager;
}

// @f4 0x142a539a0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager {
extern float DEG_15_BSFaceGenManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager = DEG_15_BSFaceGenManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager

// @f4 0x142a539c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSFaceGenManager {
extern float DEG_1_BSFaceGenManager;
extern float fSmallAngleS_BSFaceGenManager;

void init_Movement_Constants_fSmallAngleS_BSFaceGenManager()
{
    fSmallAngleS_BSFaceGenManager = DEG_1_BSFaceGenManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSFaceGenManager

// @f4 0x142a539e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenManager {
extern float DEG_1_BSFaceGenManager;
extern float fSmallAngleSpeedS_BSFaceGenManager;

void init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenManager()
{
    fSmallAngleSpeedS_BSFaceGenManager = DEG_1_BSFaceGenManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenManager

// @f4 0x142a53a00  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSFaceGenManager {
extern float fBS2HkScaleSC_BSFaceGenManager;
extern float vBS2HkScaleSC_BSFaceGenManager;
extern float vBS2HkScaleSC_m128_f32_1_BSFaceGenManager;
extern float vBS2HkScaleSC_m128_f32_2_BSFaceGenManager;

void init_bhkConvert_vBS2HkScaleSC_BSFaceGenManager()
{
	vBS2HkScaleSC_BSFaceGenManager = fBS2HkScaleSC_BSFaceGenManager;
	vBS2HkScaleSC_m128_f32_1_BSFaceGenManager = fBS2HkScaleSC_BSFaceGenManager;
	vBS2HkScaleSC_m128_f32_2_BSFaceGenManager = fBS2HkScaleSC_BSFaceGenManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSFaceGenManager

// @f4 0x142a53a30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenManager {
extern float fHk2BSScaleSC_BSFaceGenManager;
extern float vHk2BSScaleSC_BSFaceGenManager;
extern float vHk2BSScaleSC_m128_f32_1_BSFaceGenManager;
extern float vHk2BSScaleSC_m128_f32_2_BSFaceGenManager;

void init_bhkConvert_vHk2BSScaleSC_BSFaceGenManager()
{
	vHk2BSScaleSC_BSFaceGenManager = fHk2BSScaleSC_BSFaceGenManager;
	vHk2BSScaleSC_m128_f32_1_BSFaceGenManager = fHk2BSScaleSC_BSFaceGenManager;
	vHk2BSScaleSC_m128_f32_2_BSFaceGenManager = fHk2BSScaleSC_BSFaceGenManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenManager

// @f4 0x142bb6f70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager

// @f4 0x142bb6fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager

// @f4 0x142bb6fe0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager()
{
}

// @f4 0x142bb6ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager

// @f4 0x142bb7000
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager

// @f4 0x142bb7010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager

// @f4 0x142bb7020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::FG::CoordData,BSTSm...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager

// @f4 0x142bb7030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData,BSTSma...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager

// @f4 0x142bb7040
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager

// @f4 0x142bb7050
namespace ns_atexit_BSFaceGenManager_bApplyWrinkles {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bApplyWrinkles:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bApplyWrinkles;

// Exit-time destructor of the INI setting "bApplyWrinkles:FaceGen".  src: STRING "bApplyWrinkles:FaceGen" (the setting's key)
void DestroyINISetting_bApplyWrinkles_FaceGen()
{
    BSFaceGenManager_bApplyWrinkles.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bApplyWrinkles

// @f4 0x142bb7090
namespace ns_atexit_BSFaceGenManager_bDisableCustomFaceGeneration {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisableCustomFaceGeneration:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bDisableCustomFaceGeneration;

// Exit-time destructor of the INI setting "bDisableCustomFaceGeneration:General".  src: STRING "bDisableCustomFaceGeneration:General" (the setting's key)
void DestroyINISetting_bDisableCustomFaceGeneration_General()
{
    BSFaceGenManager_bDisableCustomFaceGeneration.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bDisableCustomFaceGeneration

// @f4 0x142bb70d0
namespace ns_atexit_BSFaceGenManager_bLoadBackgroundFaceGen {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bLoadBackgroundFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> BSFaceGenManager_bLoadBackgroundFaceGen;

// Exit-time destructor of the INI setting "bLoadBackgroundFaceGen:BackgroundLoad".  src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    BSFaceGenManager_bLoadBackgroundFaceGen.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bLoadBackgroundFaceGen

// @f4 0x142bb7110
namespace ns_atexit_BSFaceGenManager_bUseCustomizationMorphs {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseCustomizationMorphs:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseCustomizationMorphs;

// Exit-time destructor of the INI setting "bUseCustomizationMorphs:FaceGen".  src: STRING "bUseCustomizationMorphs:FaceGen" (the setting's key)
void DestroyINISetting_bUseCustomizationMorphs_FaceGen()
{
    BSFaceGenManager_bUseCustomizationMorphs.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseCustomizationMorphs

// @f4 0x142bb7150
namespace ns_atexit_BSFaceGenManager_bUseEyeEnvMapping {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseEyeEnvMapping:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseEyeEnvMapping;

// Exit-time destructor of the INI setting "bUseEyeEnvMapping:General".  src: STRING "bUseEyeEnvMapping:General" (the setting's key)
void DestroyINISetting_bUseEyeEnvMapping_General()
{
    BSFaceGenManager_bUseEyeEnvMapping.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseEyeEnvMapping

// @f4 0x142bb7190
namespace ns_atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseFaceGenPreprocessedHeads:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseFaceGenPreprocessedHeads;

// Exit-time destructor of the INI setting "bUseFaceGenPreprocessedHeads:General".  src: STRING "bUseFaceGenPreprocessedHeads:General" (the setting's key)
void DestroyINISetting_bUseFaceGenPreprocessedHeads_General()
{
    BSFaceGenManager_bUseFaceGenPreprocessedHeads.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads

// @f4 0x142bb71d0
namespace ns_atexit_BSFaceGenManager_bUseMultiThreadedFaceGen {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseMultiThreadedFaceGen;

// Exit-time destructor of the INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".  src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    BSFaceGenManager_bUseMultiThreadedFaceGen.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseMultiThreadedFaceGen

// @f4 0x142bb7210
namespace ns_atexit_BSFaceGenManager_bUseRaceMorph {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseRaceMorph:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseRaceMorph;

// Exit-time destructor of the INI setting "bUseRaceMorph:FaceGen".  src: STRING "bUseRaceMorph:FaceGen" (the setting's key)
void DestroyINISetting_bUseRaceMorph_FaceGen()
{
    BSFaceGenManager_bUseRaceMorph.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseRaceMorph

// @f4 0x142bb7250
namespace ns_atexit_BSFaceGenManager_fLodDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLodDistance:LOD".
extern SettingT<INISettingCollection> BSFaceGenManager_fLodDistance;

// Exit-time destructor of the INI setting "fLodDistance:LOD".  src: STRING "fLodDistance:LOD" (the setting's key)
void DestroyINISetting_fLodDistance_LOD()
{
    BSFaceGenManager_fLodDistance.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_fLodDistance

// @f4 0x142bb7290
namespace ns_atexit_BSFaceGenManager_fTalkingDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "fTalkingDistance:LOD".
extern SettingT<INISettingCollection> BSFaceGenManager_fTalkingDistance;

// Exit-time destructor of the INI setting "fTalkingDistance:LOD".  src: STRING "fTalkingDistance:LOD" (the setting's key)
void DestroyINISetting_fTalkingDistance_LOD()
{
    BSFaceGenManager_fTalkingDistance.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_fTalkingDistance

// @f4 0x142bb72d0
namespace ns_atexit_BSFaceGenManager_uiNumActorsAllowedToMorph {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "uiNumActorsAllowedToMorph:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_uiNumActorsAllowedToMorph;

// Exit-time destructor of the INI setting "uiNumActorsAllowedToMorph:FaceGen".  src: STRING "uiNumActorsAllowedToMorph:FaceGen" (the setting's key)
void DestroyINISetting_uiNumActorsAllowedToMorph_FaceGen()
{
    BSFaceGenManager_uiNumActorsAllowedToMorph.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_uiNumActorsAllowedToMorph

// @f4 0x142bb7310
namespace ns_atexit_HeadModelArgs {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::HeadModelArgs'

void atexit_HeadModelArgs()
{
}
}   // namespace ns_atexit_HeadModelArgs

// @f4 0x142bb7320
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::UpdateLock'

void atexit_UpdateLock()
{
}

// @f4 0x142bb73f0
namespace ns_atexit_lambda_b137e7bb_operator_nodeName {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '<lambda>::operator()::nodeName'

extern char nodeName;
void BSFixedString_dtor(void *object);

void atexit_lambda_b137e7bb_operator_nodeName() { BSFixedString_dtor(&nodeName); }
}   // namespace ns_atexit_lambda_b137e7bb_operator_nodeName
