// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include <stddef.h>
#include <emmintrin.h>
#include "TESForm.h"
#include <string.h>
#include <type_traits>
#include "MemoryManager.h"
#include <atomic>
#include <utility>
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "shared/ArrayCount.h"
#include "shared/BlockPool.h"
#include "shared/BucketNode.h"
#include "shared/CollisionDetector.h"
#include "shared/CollisionQuery.h"
#include "shared/Container.h"
#include "shared/Cursor.h"
#include "shared/DatabaseHandles.h"
#include "shared/DispatchView.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashMapCtl.h"
#include "shared/HashTable.h"
#include "shared/HkReferencedObject.h"
#include "shared/IFormFactory.h"
#include "shared/InitObject.h"
#include "shared/InstancePool.h"
#include "shared/NodeQueue.h"
#include "shared/OwnedRef.h"
#include "shared/Page.h"
#include "shared/Point3.h"
#include "shared/PointerBlockPool.h"
#include "shared/PointerEntry.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolBlock.h"
#include "shared/PoolState.h"
#include "shared/Position.h"
#include "shared/QueryFilterData.h"
#include "shared/QueueNode.h"
#include "shared/RefBase.h"
#include "shared/RefCountedObject.h"
#include "shared/RefObject.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SourceStruct.h"
#include "shared/TableEntry.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "havok_base.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"
#include "shared/NoOpFunctor.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "NiPoint4.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "types/NiNode.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSLightingTemplate.h"
#include "types/TESObjectCELL.h"
#include "types/ScrapHeap.h"
#include "types/bhkNPCollisionObjectBase.h"
#include "types/BSXFlags.h"
#include "types/LOADED_CELL_DATA.h"
#include "types/BSShaderManager.h"
#include "types/NiCamera.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "NiAVObject.h"
#include "types/NiUpdateData.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/NiPointer_NiAVObject.h"
#include "layout/NiPointer_TESObjectREFR.h"
#include "layout/TESWorldSpace.h"

// @f4 0x1403cefd0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_lambda_756b4062 {
struct RunAnimationsParams;
class NiAVObject;
class TESObjectREFR;

namespace CELLJobs
{
    void Queue3D(NiAVObject* apObject, const RunAnimationsParams& arParams, bool abFlag);
}

struct TESObjectREFRVTable
{
    void (*methods[0x5b0 / sizeof(void*)])();
    void* (*GetReferenceData)(TESObjectREFR* apThis);
};

class TESObjectREFR
{
public:
    const TESObjectREFRVTable* vtable;

    void* GetReferenceData()
    {
        return vtable->GetReferenceData(this);
    }
};

class NiAVObject
{
public:
    uint8_t objectState[0x110];
    TESObjectREFR* userData;
};

class NiNode : public NiAVObject
{
public:
    uint64_t nodeFlags;
    uint64_t childArrayVtable;
    NiAVObject** childrenBase;
    uint16_t childrenCapacity;
    uint16_t childrenCount;

    bool GetChildAt(uint32_t auiIndex, NiAVObject*& arpChild) const
    {
        if (auiIndex >= childrenCount)
            return false;
        arpChild = childrenBase[auiIndex];
        return true;
    }

    int32_t ForEachChild(const RunAnimationsParams* const& arpParams);
};

int32_t NiNode::ForEachChild(const RunAnimationsParams* const& aFunctor)
{
    uint32_t uiIndex = 0;
    NiAVObject* pChild = 0;
    while (GetChildAt(uiIndex, pChild))
    {
        if (pChild)
        {
            TESObjectREFR* pRef = pChild->userData;
            if (!pRef || !pRef->GetReferenceData())
            {
                CELLJobs::Queue3D(pChild, *aFunctor, true);
            }
        }
        ++uiIndex;
    }
    return BSContainer::Continue;
}
}   // namespace ns_NiNode_ForEachChild_lambda_756b4062

// @f4 0x1403cf4e0  gamebryo/corelibs/nimain/NiNode.inl:64
namespace ns_NiNode_ForEachChild_CELLJobs_TransUpdateFunctor {
uint32_t CELLJobs_TransUpdateFunctor_operator_call(void* context, void* entry);

struct NiNode
{
    uint8_t unk000[0x128];
    void** m_kChildren_m_pBase;
    uint8_t unk130[0x2];
    uint16_t m_kChildren_m_usSize;
    uint32_t ForEachChild(void* context);
};

uint32_t NiNode::ForEachChild(void* aFunctor)
{
    uint32_t uicurChild = 0;
    uint32_t econtinue = BSContainer::Continue;
    do
    {
        if (uicurChild >= m_kChildren_m_usSize)
            break;
        void* pchild = m_kChildren_m_pBase[uicurChild];
        if (pchild != 0)
            econtinue = CELLJobs_TransUpdateFunctor_operator_call(aFunctor, pchild);
        ++uicurChild;
    } while (econtinue == BSContainer::Continue);
    return econtinue;
}
}   // namespace ns_NiNode_ForEachChild_CELLJobs_TransUpdateFunctor

// @f4 0x1403cf750  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BSMultiBoundNode {
struct BSTScatterTableEntry {
    int Key;
    uint32_t unk04;
    void* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint8_t unk08[0x18];
    BSTScatterTableEntry* pTable;
};

int TESObjectCELL_lambda_2c43fc5d_operator_call(void* context, int* value, void* payload);

static int VisitOne(void* context, int value, void* payload) {
    return TESObjectCELL_lambda_2c43fc5d_operator_call(context, &value, payload);
}

static bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* end) {
    return current < end && current->pNext == 0;
}

int BSTScatterTableBase_ForEachImpl_BSMultiBoundNode(BSTScatterTableBase* self, void* aFunctor) {
    BSTScatterTableEntry* limit = 0;
    BSTScatterTableEntry* it = 0;
    BSTScatterTableEntry* end = 0;
    if (self->pTable) {
        it = self->pTable;
        end = self->pTable + self->uiSize;
        while (IsEmpty(it, end))
            ++it;
    }
    if (self->pTable)
        limit = self->pTable + self->uiSize;
    int result = 1;
    while (it != limit && result == 1) {
        result = VisitOne(aFunctor, it->Key, &it->Value);
        do {
            ++it;
        } while (it < end && it->pNext == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSMultiBoundNode

// @f4 0x1403cf810  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_dd194855 {
class CollectedObjectData;

namespace BSContainer
{
enum ForEachResult : int
{
    kStop = 0,
    kContinue = 1
};
}

// The set of form IDs already handed on (BSTScrapSet<unsigned int>, a B-tree policy).

template <class T>
class BSTScrapSet
{
public:
    struct Entry;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int PAGE_SIZE, unsigned int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& aKey, const Value& aValue);
};

typedef BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0> FormIDSet;

// Where a successful map lookup writes the value it found.
struct ObjectDataOut
{
    CollectedObjectData** ppData;
};

// The collected geometry map: a B-tree from form ID to collected object data.
struct CollectedObjectEntry
{
    unsigned int uiKey;
    CollectedObjectData* pValue;
};

struct CollectedGeomNode
{
    CollectedObjectEntry Entries[10];
    CollectedGeomNode* pChildren[11];
    unsigned int uiUsedEntries;
};

struct CollectedGeomMap
{
    void* pAllocator;        // roles of the first two fields are not known
    unsigned __int64 uiSize;
    CollectedGeomNode* pRoot;

    bool GetAt(unsigned int aKey, ObjectDataOut aOut) const
    {
        CollectedGeomNode* pNode = pRoot;
        while (pNode) {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLow = 0;
            unsigned int uiHigh = uiUsed;
            while (uiLow < uiHigh) {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (aKey <= pNode->Entries[uiMid].uiKey)
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiUsed && pNode->Entries[uiHigh].uiKey == aKey) {
                *aOut.ppData = pNode->Entries[uiHigh].pValue;
                return true;
            }
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }
};

// The array-processing lambda the cell passes in; its body is its own function.
struct lambda_d9f67374fabd858d6f53c7d65ae3d1a3;
BSContainer::ForEachResult TESObjectCELL_lambda_d9f67374_operator_call(const lambda_d9f67374fabd858d6f53c7d65ae3d1a3* aClosure, unsigned int aFormID, CollectedObjectData* apData, NiNode* apNode);

// The node-to-reference lambda: its captures, all by reference.
struct lambda_dd194855c58ab7dd252817ac9369bf16
{
    const CollectedGeomMap& collectedgeommap;
    CollectedObjectData*& pobjdata;
    FormIDSet& addedset;
    const lambda_d9f67374fabd858d6f53c7d65ae3d1a3& processarrayfunc;

    BSContainer::ForEachResult operator()(NiNode* apNode, TESObjectREFR* apRef) const;
};

inline BSContainer::ForEachResult lambda_dd194855c58ab7dd252817ac9369bf16::operator()(NiNode* apNode, TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int uiFormID = apRef->GetFormID();
    ObjectDataOut out = { &pobjdata };
    if (collectedgeommap.GetAt(uiFormID, out)) {
        unsigned int uiAdded = apRef->GetFormID();
        addedset.SetAtImpl(uiAdded, uiAdded);
        eResult = TESObjectCELL_lambda_d9f67374_operator_call(&processarrayfunc, apRef->GetFormID(), pobjdata, apNode);
    }
    return eResult;
}

// The cell's scatter table from 3D node to reference.
struct BSTScatterTableEntry
{
    NiNode* Key;
    TESObjectREFR* Value;
    BSTScatterTableEntry* pNext;   // null for an empty slot
};

struct BSTScatterTableIterator
{
    BSTScatterTableEntry* pEntry;
    BSTScatterTableEntry* pEnd;

    bool AtEmptySlot() const { return pEntry < pEnd && pEntry->pNext == nullptr; }
};

class BSTScatterTableBase
{
public:
    void ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    BSTScatterTableEntry* pSentinel;
    void* pAllocator;
    BSTScatterTableEntry* pTable;
};

// src: PC_PDB_2019 0x1403cf810
void BSTScatterTableBase::ForEachImpl(const lambda_dd194855c58ab7dd252817ac9369bf16& aFunctor) const
{
    BSTScatterTableEntry* pIter = nullptr;
    BSTScatterTableEntry* pIterEnd = nullptr;
    if (pTable) {
        BSTScatterTableIterator begin;
        begin.pEntry = pTable;
        begin.pEnd = begin.pEntry + uiCapacity;
        while (begin.AtEmptySlot())
            ++begin.pEntry;
        pIter = begin.pEntry;
        pIterEnd = begin.pEnd;
    }

    BSTScatterTableEntry* pStop;
    if (pTable)
        pStop = pTable + uiCapacity;
    else
        pStop = nullptr;

    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (pIter != pStop) {
        if (eResult != BSContainer::kContinue)
            break;
        eResult = aFunctor(pIter->Key, pIter->Value);
        do {
            ++pIter;
        } while (pIter < pIterEnd && pIter->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_dd194855

// @f4 0x1403cf990  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager {
// addr: 0x1403cf990
// src: reasoned from PC_PDB_2019 0x1403cf990
// BSTScatterTableBase::ForEachImpl over a set of water update objects:
// visits every used slot and applies the functor, which sets the disabled
// state on each update.

struct BGSWaterUpdateI;

void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(BGSWaterUpdateI* apUpdate, bool abDisabled);

struct BSTScatterTableEntry
{
    static bool IsSlotUnused(const BSTScatterTableEntry* apEntry, const BSTScatterTableEntry* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    BGSWaterUpdateI* Item; // +0x00
    BSTScatterTableEntry* pNext;                          // +0x08
};

struct WaterUpdateFunctor
{
    const bool* rFunctor;
};

struct WaterUpdateTable
{
    unsigned int uiPad00;           // +0x00
    unsigned int uiSize;            // +0x04
    unsigned int uiFree;            // +0x08
    unsigned int uiGood;            // +0x0C
    void* pEOL;                     // +0x10
    void* pAllocPad;                // +0x18
    const BSTScatterTableEntry* pTable; // +0x20

    void BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager(WaterUpdateFunctor& aFunctor) const;
};

void WaterUpdateTable::BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager(WaterUpdateFunctor& aFunctor) const
{
    const BSTScatterTableEntry* pEntry = nullptr;
    const BSTScatterTableEntry* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (BSTScatterTableEntry::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const BSTScatterTableEntry* pLast = nullptr;
    if (pTable)
        pLast = pTable + uiSize;
    while (pEntry != pLast)
    {
        BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(pEntry->Item, *aFunctor.rFunctor);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSWaterCollisionManager

// @f4 0x1403cfa30  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27a055d1 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A reference.  src: RTTI

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::RemoveReference  // src: modding community (Buffout 4 PDB)
    void RemoveReference(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* QInstance();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        TESObjectREFR* Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_27a055d1(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// SetForEachConstShimFunctor<_lambda_27a055d12f660b1e4fab961db4ce5fd2_>: takes each reference out of the visibility manager (the lambda's type has no name in C++).
struct Visibility27a055d1 {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance()->RemoveReference(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_27a055d1<Visibility27a055d1>(Visibility27a055d1& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27a055d1

// @f4 0x1403cfad0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2f03e60b {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


class TESObjectREFR;

// A cell.  src: RTTI
class TESObjectCELL {
public:
    // TESObjectCELL::AddReference  // src: modding community (Buffout 4 PDB)
    void AddReference(TESObjectREFR* ref, bool loading);
};

// A reference.  src: RTTI; layout src: modding community (CommonLibF4 TESObjectREFR, parent cell at +0xb8)
class TESObjectREFR {
public:
    uint8_t pad000[0xb8];
    TESObjectCELL* pParentCell;
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        TESObjectREFR* Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_2f03e60b(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// SetForEachConstShimFunctor<_lambda_2f03e60bd840cd64ca8da24f58fb71d0_>: adds each reference to its cell again (the
// lambda's type has no name in C++).
struct AddToCells2f03e60b {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        if (ref && ref->pParentCell) {
            ref->pParentCell->AddReference(ref, false);
        }
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_2f03e60b<AddToCells2f03e60b>(AddToCells2f03e60b& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2f03e60b

// @f4 0x1403cfb70  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b592087f {
extern "C" {
    void* __fastcall BSTObjectArenaScrapAlloc_Allocate(void* arena, uint32_t size);
}

struct TESObjectREFR {
    uint8_t pad00[0x28];
    long m_uiRefCount;
};

struct Chunk {
    TESObjectREFR* items[64];
    Chunk* next;
};

struct Arena {
    uint64_t pad00;
    uint64_t pad08;
    Chunk** tailNext;
    Chunk* curChunk;
    Chunk* freeChunks;
    TESObjectREFR** curPos;
    Chunk* headChunk;
    uint32_t count;

    __forceinline void Push(TESObjectREFR* obj) {
        if (!curChunk || curPos == &curChunk->items[64]) {
            Chunk* c = freeChunks;
            if (c) {
                freeChunks = c->next;
            } else {
                c = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk));
            }
            if (c) {
                c->next = 0;
                *tailNext = c;
                tailNext = &c->next;
            } else {
                c = 0;
            }
            curChunk = c;
            curPos = c->items;
            if (!headChunk) {
                headChunk = c;
            }
        }
        TESObjectREFR** slot = curPos;
        ++count;
        curPos = slot + 1;
        if (slot) {
            *slot = obj;
            if (obj) {
                _InterlockedIncrement(&obj->m_uiRefCount);
            }
        }
    }
};

struct BSTScatterTableEntry {
    TESObjectREFR* Item;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    __forceinline Iter(BSTScatterTableEntry* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct Visitor {
    Arena** rFunctor;
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint64_t pad08[3];
    BSTScatterTableEntry* pTable;

    // Iterates occupied scatter table entries and pushes each reference-counted key into the visitor object arena.
    // src: PC_PDB_2019 0x1403cfb70
    void ForEach(Visitor* vis);
};

void BSTScatterTableBase::ForEach(Visitor* aFunctor) {
    Iter it(pTable, uiSize);
    BSTScatterTableEntry* endPtr = pTable ? pTable + uiSize : 0;
    while (it.cur != endPtr) {
        (*aFunctor->rFunctor)->Push(it.cur->Item);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b592087f

// @f4 0x1403cfcb0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bb39035f {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A reference.  src: RTTI

// The manager that hides objects out of sight.  src: RTTI
class BGSObjectVisibilityManager {
public:
    // BGSObjectVisibilityManager::AddReference  // src: modding community (Buffout 4 PDB)
    void AddReference(TESObjectREFR& ref);
};

// A singleton made on first use.  src: modding community (Buffout 4 PDB, name)

template <>
struct BSTSingletonImplicit<BGSObjectVisibilityManager> {
    // BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance  // src: modding community (Buffout 4 PDB)
    static BGSObjectVisibilityManager* QInstance();
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        TESObjectREFR* Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_bb39035f(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// SetForEachConstShimFunctor<_lambda_bb39035f80370dd9bc4a628a96084238_>: puts each reference in the visibility manager (the lambda's type has no name in C++).
struct Visibilitybb39035f {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& ref)
    {
        TESObjectREFR* object = ref;
        BSTSingletonImplicit<BGSObjectVisibilityManager>::QInstance()->AddReference(*object);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_bb39035f<Visibilitybb39035f>(Visibilitybb39035f& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_bb39035f

// @f4 0x1403cfd50  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e6907606 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A form.  src: RTTI; layout src: reasoned (its flags at +0x10)
class TESForm {
public:
    // TESForm::InitItem  // src: modding community (Buffout 4 PDB)
    void InitItem();

    bool IsFlag8() const { return (formFlags >> 3) & 1; }

    uint8_t pad00[0x10];
    uint32_t formFlags;
};

// A reference in the world.  src: RTTI
class TESObjectREFR : public TESForm {
};

// A hash table: a set of references.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        TESObjectREFR* Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<TESObjectREFR*,BSTScatterTableDefaultHashPolicy,BSTSca  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_e6907606(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// _lambda_e690760692bbf7265b44fc24dfeec642_: sets up each reference that is not yet set up (its type has no name in C++).
struct InitReferences {
    void operator()(TESObjectREFR* key) const
    {
        TESObjectREFR* ref = key;
        if (!ref->IsFlag8()) {
            ref->InitItem();
            ref->formFlags &= ~0x200000u;
        }
    }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor that returns nothing.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(TESObjectREFR* const& key)
    {
        functor(key);
        return BSContainer::kContinue;
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_e6907606<SetForEachConstShimFunctor<InitReferences>>(SetForEachConstShimFunctor<InitReferences>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e6907606

// @f4 0x1403cfe40  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_9d229b4f {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda
{
    char __this[8];
};

class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == ::TESObjectCELL::CS_ATTACHED; }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_lambda_9d229b4f(LocalGridCellArray* apGrid, const LoadedCellLambda& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult TESObjectCELL_lambda_9d229b4f_operator_call(const LoadedCellLambda& arFunc, TESObjectCELL* apCell);   // lambda operator()

class TES
{
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell_lambda_9d229b4f(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;
TESObjectCELL* TES_GetSkyCell(const TES* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_lambda_9d229b4f(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pskyCell = tes_2->pInteriorCell;
    if (pskyCell)
        result = TESObjectCELL_lambda_9d229b4f_operator_call(arFunc, pskyCell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_lambda_9d229b4f(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            pskyCell = TES_GetSkyCell(this);
            if (pskyCell && pskyCell->IsAttached())
                result = TESObjectCELL_lambda_9d229b4f_operator_call(arFunc, pskyCell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_9d229b4f

// @f4 0x1403cff60  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_BuildTeleportDoorsA {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int BuildTeleportDoorsA_operator_call(void* context, void* entry);

struct TESObjectCELL {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock kSpinLock;
    int ForEachReference(void* context);
};

int TESObjectCELL::ForEachReference(void* aFunc)
{
    BSSpinLock* lock = &this->kSpinLock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(this->entries.data);
        result = BuildTeleportDoorsA_operator_call(aFunc, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_BuildTeleportDoorsA

// @f4 0x1403d0000  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor {
struct Reference;
struct ReferenceVisitor;
struct ReferenceHandle
{
    Reference* m_pObject;
};

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

struct BSSpinLock
{
    uint32_t OwningThread;
    volatile long uiLockCount;

    void Release()
    {
        const long previousDepth = uiLockCount;
        const long remaining = previousDepth - 1;
        if (remaining == 0)
        {
            OwningThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&uiLockCount, remaining, previousDepth);
        }
        else
        {
            _InterlockedDecrement(&uiLockCount);
        }
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);
VisitResult PickRandomTeleportDoorInSpaceFunctor_operator_call(ReferenceVisitor* visitor, const ReferenceHandle& handle);

struct ReferenceArray
{
    ReferenceHandle* volatile entries;
    uint32_t capacity;
    uint32_t growth;
    int32_t count;

    const ReferenceHandle& At(uint32_t index) const { return entries[index]; }
};

struct TESObjectCELL
{
    uint8_t collectionHeader[0x70];
    ReferenceArray ReferencesA;
    uint8_t collectionMetadata[0x38];
    BSSpinLock kSpinLock;
    VisitResult ForEachReference(ReferenceVisitor* visitor);
};

struct ReferenceLockScope
{
    BSSpinLock* lock;
    void Enter(BSSpinLock* target)
    {
        lock = target;
        BSSpinLock_Lock(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

VisitResult TESObjectCELL::ForEachReference(ReferenceVisitor* aFunc)
{
    ReferenceLockScope scope;
    scope.Enter(&kSpinLock);
    VisitResult result = Continue;
    for (int32_t index = ReferencesA.count - 1; index >= 0 && result == Continue; --index)
        result = PickRandomTeleportDoorInSpaceFunctor_operator_call(aFunc, ReferencesA.At(index));
    scope.Leave();
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_PickRandomTeleportDoorInSpaceFunctor

// @f4 0x1403d00a0  shared/tesforms/world/TESObjectCELL.h:798
namespace ns_TESObjectCELL_ForEachReference_TestRefs {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
int TestRefs_operator_call(void* context, void* entry);

struct TESObjectCELL {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock kSpinLock;
    int ForEachReference(void* context);
};

int TESObjectCELL::ForEachReference(void* aFunc)
{
    BSSpinLock* lock = &this->kSpinLock;
    BSSpinLock_Lock(lock, NULL);

    int result = 1;
    for (uint32_t i = entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(this->entries.data);
        result = TestRefs_operator_call(aFunc, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_TestRefs

// @f4 0x1403d0320  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL {
struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pTerminator;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* apTable, uint32_t auiHashValue, const uint64_t* aKey, uint64_t* aValue) {
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* found = 0;
    if (apTable) {
        BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* nd = &apTable[(uiSize - 1) & auiHashValue];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL

// @f4 0x1403d0390  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL {
bool BSTScatterTableKernel_GetAt_TESObjectCELL(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL

// @f4 0x1403d0400  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL {
struct BSFadeNode;

struct ReferenceVtable
{
    void (*destroy)(BSFadeNode* reference);
    void (*deleteThis)(BSFadeNode* reference);
};

struct BSFadeNode
{
    const ReferenceVtable* vtable;
    volatile long m_uiRefCount;
};

struct NiPointer_BSFadeNode
{
    BSFadeNode* m_pObject;

    void Assign(BSFadeNode* next)
    {
        BSFadeNode* previous = m_pObject;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->m_uiRefCount);
            m_pObject = next;
            if (previous && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
                previous->vtable->deleteThis(previous);
        }
    }
};

struct TableKey;
struct BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode
{
    const TableKey* Key;
    NiPointer_BSFadeNode Value;
    BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* pNext;
};

struct ReferenceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* chainEnd;

    const BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* Find(BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* entries, uint32_t hash, const TableKey* const& key) const
    {
        const BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* found = 0;
        if (entries)
        {
            BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* entry = entries + ((capacity - 1) & hash);
            if (entry && entry->pNext)
            {
                do
                {
                    if (entry->Key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(const ReferenceTable* table, BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* apTable, uint32_t auiHashValue,
                   const TableKey* const& aKey, NiPointer_BSFadeNode& aValue)
{
    const BSTScatterTableEntry_BSGeometry_ptr_NiPointer_BSFadeNode* entry = table->Find(apTable, auiHashValue, aKey);
    const bool result = entry ? true : false;
    if (result)
        aValue.Assign(entry->Value.m_pObject);
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL

// @f4 0x1403d04a0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_2 {
struct BSMultiBoundNode {
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t unk04;
    BSMultiBoundNode* Value;
    BSTScatterTableEntry* pNext;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    BSTScatterTableEntry* end;
    uint64_t unk18;
    BSTScatterTableEntry* buckets;
};

bool BSTScatterTableKernel_GetAt_TESObjectCELL_2(HashTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const layout::BSPointerHandle_TESObjectREFR* aKey, BSMultiBoundNode** aValue)
{
    BSTScatterTableEntry* found = 0;
    if (apTable) {
        BSTScatterTableEntry* entry = &apTable[(table->mask - 1) & auiHashValue];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == aKey->iBits) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSMultiBoundNode* incoming = found->Value;
        BSMultiBoundNode* current = *aValue;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            *aValue = incoming;
            if (current && _InterlockedDecrement((long*)&current->m_uiRefCount) == 0)
                current->DeleteThis();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_2

// @f4 0x1403d0540  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL {
struct NiNode {
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct BSTScatterTableEntry_unsigned_int_NiPointer_NiNode {
    uint32_t Key;
    uint32_t unk04;
    NiNode* Value;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* pNext;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* end;
    uint64_t unk18;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* buckets;
};

bool BSTScatterTableKernel_GetAt_NiPointer_NiNode(HashTable* table, BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* apTable, uint32_t auiHashValue, const uint32_t* aKey, NiNode** aValue)
{
    BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* found = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* entry = &apTable[(table->mask - 1) & auiHashValue];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        NiNode* incoming = found->Value;
        NiNode* current = *aValue;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            *aValue = incoming;
            if (current && _InterlockedDecrement((long*)&current->m_uiRefCount) == 0)
                current->DeleteThis();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL

// @f4 0x1403d06a0  gamebryo/corelibs/nimain/NiObjectNET.h:107
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d3d174a3 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_d3d174a3(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) { prev = etMemContextS; etMemContextS = v; }
    ~AutoTag() { etMemContextS = prev; }
};

struct NiObjectNET {
    uint64_t unk00[4];
    SubMap* pExtra;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void NiObjectNET::Dispatch(void* arKey, void* arFunc) {
    AutoTag tag(0x3c);
    if (!pExtra) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&pExtra, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_d3d174a3(pExtra, arKey, arFunc);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_d3d174a3

// @f4 0x1403d0810  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")
namespace ns_TESForm_InitItemTT_BGSLightingTemplate {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
#define F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSLightingTemplate(FormReference<BGSLightingTemplate>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSLightingTemplate*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSLightingTemplate
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")

// @f4 0x1403d0890  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_TESObjectCELL {
typedef unsigned Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value pValue;
  TreeEntry &operator=(const TreeEntry &other) {
    key = other.key;
    pValue = other.pValue;
    return *this;
  }
  TreeEntry() : key(0), pValue(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), pValue(rhs.pValue) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry Entries[10];
  TreePage *pNodes[11];
  unsigned uiUsedEntries;
};
struct Tree;
struct Promotion {
  TreeEntry Entry;
  TreePage *pNode;
  Promotion() : pNode(0) {}
};
struct InsertResult {
  TreeEntry *rHandler;
  unsigned uiUniqueKey;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(Promotion *, TreePage *, unsigned);
extern void BSTBTreePolicy_MoveToNode_CollectedObjectData(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *BSTBTreePolicy_NewNode_CollectedObjectData(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (Entries + index) TreeEntry(p.Entry);
  pNodes[index + 1] = p.pNode;
}
extern void BSTBTreePolicy_ShiftRight_CollectedObjectData(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_TESObjectCELL(Tree *tree, TreePage *apNode, unsigned &aruiHeightModified,
                   Promotion &arAccum, const Key &arKey, const Value &arValue,
                   InsertResult &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned uiused = apNode->uiUsedEntries;
  unsigned uileft = 0, last = uiused;
  if (uiused) {
    do {
      unsigned mid = (uileft + last) / 2;
      if (arKey <= apNode->Entries[mid].key)
        last = mid;
      else
        uileft = mid + 1;
    } while (uileft < last);
    if (last < uiused && apNode->Entries[last].key == arKey) {
      arPreviousValue.uiUniqueKey = 0;
      if (!abRequireUnique) {
        apNode->Entries[last].pValue = arValue;
        return true;
      }
      return false;
    }
  }
  Promotion accum;
  if (apNode->pNodes[last]) {
    bool success = BSTBTreePolicy_InsertEntry_TESObjectCELL(tree, apNode->pNodes[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.Entry.key = arKey;
    accum.Entry.pValue = arValue;
    aruiHeightModified = 1;
  }
  if (uiused < 10) {
    BSTBTreePolicy_ShiftRight_CollectedObjectData(apNode, last, uiused);
    apNode->putEntry(last, accum);
    apNode->uiUsedEntries = uiused + 1;
    aruiHeightModified = 0;
  } else {
    TreePage *pnewNode = BSTBTreePolicy_NewNode_CollectedObjectData(tree);
    if (last < 5) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(&arAccum, apNode, 4);
      unsigned move = 4 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(apNode->Entries + last + 1, bytes, apNode->Entries + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(apNode->pNodes + 2 + last, bytes, apNode->pNodes + 1 + last,
                  bytes);
      }
      apNode->putEntry(last, accum);
      memcpy_s(pnewNode->Entries, 5 * sizeof(TreeEntry), apNode->Entries + 5,
               5 * sizeof(TreeEntry));
      memcpy_s(pnewNode->pNodes + 1, 5 * sizeof(TreePage *), apNode->pNodes + 6,
               5 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 5;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(&arAccum, apNode, 5);
        BSTBTreePolicy_MoveToNode_CollectedObjectData(pnewNode, 0, apNode, 6, distance - 1);
        pnewNode->putEntry(distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 5)
        BSTBTreePolicy_MoveToNode_CollectedObjectData(pnewNode, index, apNode, 5 + index, 5 - index);
    }
    apNode->uiUsedEntries = 5;
    pnewNode->uiUsedEntries = 5;
    pnewNode->pNodes[0] = arAccum.pNode;
    arAccum.pNode = pnewNode;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_TESObjectCELL

// @f4 0x1403d0bf0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor {
struct Node;

struct EntryAccum {
    unsigned int Entry_Key;
    void *pValue;
    Node *pNode;
};

struct PreviousValueInvokedDetect {
    void *rHandler;
    unsigned int uiUniqueKey;
};

struct Node {
    unsigned int Entries_Key;        // +0x00
    void *Entries_pValue;           // +0x08
    char pad_0x10[0x90];            // +0x10 to +0xa0
    Node *pNodes[2];      // +0xa0 (pNodes[0]), +0xa8 (pNodes[1])
    char pad_0xb0[0x48];            // +0xb0 to +0xf8
    unsigned int uiUsedEntries;     // +0xf8
};

struct LocalBSTBTreePolicy {
    char pad_0x00[0x08];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    char pad_0x10[0x04];
    Node *pAvailNodes;
};

// Callee declarations
bool BSTBTreePolicy_InsertEntry_TESObjectCELL(
    LocalBSTBTreePolicy *this_ptr,
    Node *node,
    unsigned int *uiheightModified,
    EntryAccum *accum,
    unsigned int *arKey,
    void *arValue,
    PreviousValueInvokedDetect *pvhid,
    bool abRequireUnique);

void *BSTObjectArenaScrapAlloc_Allocate(LocalBSTBTreePolicy *this_ptr, unsigned int size);

// The target function
// PDB name: BSTBTreePolicy<unsigned int, CollectedObjectData*, ...>::InsertEntry<...::NoOpFunctor>  // src: PDB 1.10.155
int BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(
    LocalBSTBTreePolicy *this_ptr,
    Node **arpNode,
    unsigned int *arKey,
    void *arValue,
    void *arPreviousValue,
    bool abRequireUnique)
{
    Node *pnode = *arpNode;

    EntryAccum accum;
    accum.Entry_Key = 0;
    accum.pValue = nullptr;
    accum.pNode = nullptr;

    unsigned int uiheightModified = 0;

    PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;

    bool bresult = BSTBTreePolicy_InsertEntry_TESObjectCELL(
        this_ptr,
        pnode,
        &uiheightModified,
        &accum,
        arKey,
        arValue,
        &pvhid,
        abRequireUnique);

    if (uiheightModified != 0) {
        Node *pAvailNodes = this_ptr->pAvailNodes;
        if (pAvailNodes != nullptr) {
            this_ptr->pAvailNodes = pAvailNodes->pNodes[0];
        } else {
            pAvailNodes = (Node *)BSTObjectArenaScrapAlloc_Allocate(this_ptr, 0x100u);
            this_ptr->uiAllocatedSize += 10;
        }
        pAvailNodes->uiUsedEntries = 1;
        pAvailNodes->pNodes[0] = pnode;
        pAvailNodes->Entries_Key = accum.Entry_Key;
        pAvailNodes->Entries_pValue = accum.pValue;
        pAvailNodes->pNodes[1] = accum.pNode;
        *arpNode = pAvailNodes;
    }

    this_ptr->uiActiveEntry += pvhid.uiUniqueKey;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor

// @f4 0x1403d0cf0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_a[0xa0];
    PoolNode *next;
    char pad_b[0x50];
    unsigned int uiUsedEntries;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_a[0xc];
    unsigned int uiAllocatedSize;
    PoolNode *pRoot;
    PoolNode *pAvailNodes;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long arKey,
                             unsigned long long arValue, unsigned long long arPreviousValue, bool abRequireUnique) {
    if (pool->pRoot == 0) {
        PoolNode *node = pool->pAvailNodes;
        if (node != 0) {
            pool->pAvailNodes = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
            pool->uiAllocatedSize += 0xa;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(pool, (void *)&pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData

// @f4 0x1403d0db0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_cf5dae61 {
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}


struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
};

// B-tree set of form IDs (order 9).
struct BSTScrapSet_unsigned_int : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        uint32_t Entries[8];
        Node* pNodes[9];
        uint32_t uiUsedEntries;
    };

    bool Contains(uint32_t auiKey) const
    {
        for (const Node* pNode = pRoot; pNode; )
        {
            const uint32_t uiCount = pNode->uiUsedEntries;
            uint32_t uiLow = 0;
            uint32_t uiHigh = uiCount;
            while (uiLow < uiHigh)
            {
                uint32_t uiMid = (uiLow + uiHigh) >> 1;
                if (auiKey <= pNode->Entries[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->Entries[uiHigh] == auiKey)
                return true;
            pNode = pNode->pNodes[uiHigh];
        }
        return false;
    }

    Node* pRoot;
    Node* pAvailNodes;
};

namespace {
struct CollectedObjectData;
}

struct CollectedObjectEntry
{
    uint32_t uiFormID;
    CollectedObjectData* pData;
};

// Handles one collected object that is not in the skip set.
struct ProcessCollectedObjectFunctor
{
    void operator()(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

// The inner functor's operator() is the separately compiled lambda.
struct ProcessCollectedObjectLambda
{
    void TESObjectCELL_lambda_d9f67374_operator_call(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

struct ForEachCollectedObjectFunctor
{
    const BSTScrapSet_unsigned_int* addedset;
    const ProcessCollectedObjectLambda* processarrayfunc;
    const TESObjectCELL* __this;

    BSContainer::ForEachResult operator()(const CollectedObjectEntry& arEntry) const
    {
        const BSTScrapSet_unsigned_int& rSkipSet = *addedset;
        CollectedObjectData* pData = arEntry.pData;
        uint32_t uiFormID = arEntry.uiFormID;
        if (!rSkipSet.Contains(uiFormID))
        {
            if (!(uiFormID & 0x40000000))
                processarrayfunc->TESObjectCELL_lambda_d9f67374_operator_call(uiFormID, pData, __this->CombinedObjectNode());
            else
                processarrayfunc->TESObjectCELL_lambda_d9f67374_operator_call(uiFormID, pData, 0);
        }
        return BSContainer::kContinue;
    }
};

struct CollectedObjectMapPolicy
{
    struct Node
    {
        CollectedObjectEntry Entries[10];
        Node* pNodes[11];
        uint32_t uiUsedEntries;
    };

    static BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_cf5dae61(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d0db0
BSContainer::ForEachResult CollectedObjectMapPolicy::BSTBTreePolicy_IterateNode_lambda_cf5dae61(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor)
{
    uint32_t uiCount = apNode->uiUsedEntries;
    if (uiCount)
    {
        Node* const* ppChild = apNode->pNodes;
        const CollectedObjectEntry* pEntry = apNode->Entries;
        do
        {
            if (*ppChild)
            {
                BSContainer::ForEachResult eResult = BSTBTreePolicy_IterateNode_lambda_cf5dae61(*ppChild, arFunctor);
                if (eResult != BSContainer::kContinue)
                    return eResult;
            }
            arFunctor(*pEntry);
            ++pEntry;
            ++ppChild;
        } while (--uiCount);

        return *ppChild ? BSTBTreePolicy_IterateNode_lambda_cf5dae61(*ppChild, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_cf5dae61

// @f4 0x1403d0ee0  bscore/bstbtree.h:1018
namespace ns_BSTBTreePolicy_IterateNode_lambda_e4265967 {

// src: reasoned names for the traversal outcome and callback state.
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace {
// src: reasoned names for the cell scene and its child array.
struct CellSceneRoot {
    std::aligned_storage<0x120, 8>::type objectState;
    const void* childArrayVtable;
    NiNode* const* m_kChildren_m_pBase;
    uint16_t m_kChildren_m_usMaxSize;
    uint16_t m_kChildren_m_usSize;
};

struct LoadedCellData {
    std::aligned_storage<0x1c0, 8>::type runtimeState;
    const CellSceneRoot* spCell3D;
};

struct CollectedObjectData;

// src: PC_PDB_2019 0x1403d0ee0
struct CollectedObjectEntry {
    enum { kUseCellChild = 1u << 30 };
    uint32_t formID;
    CollectedObjectData* data;
};

// src: reasoned name for the B-tree traversal node.
struct CollectedObjectNode {
    CollectedObjectEntry Entries[10];
    const CollectedObjectNode* pNodes[11];
    uint32_t uiUsedEntries;
};
}

// src: RTTI
class TESObjectCELL {
public:
    NiNode* CombinedObjectNode() const;

    std::aligned_storage<0xd0, 8>::type formState;
    const LoadedCellData* pLoadedData;
};

// src: reasoned name for the inner callable.
struct CollectedObjectCallback {
    BSContainer::ForEachResult TESObjectCELL_lambda_d9f67374_operator_call(uint32_t formID, CollectedObjectData* data,
                                           NiNode* node) const;
};

// src: reasoned name for the captured callback and cell.
struct CollectedObjectVisitor {
    const CollectedObjectCallback* processarrayfunc;
    const TESObjectCELL* __this;

    BSContainer::ForEachResult operator()(CollectedObjectData* data, uint32_t formID) const
    {
        NiNode* sceneNode;
        if ((formID & CollectedObjectEntry::kUseCellChild) != 0) {
            const uint16_t childIndex = 9;
            const LoadedCellData* loadedData = __this->pLoadedData;
            const CellSceneRoot* root = loadedData ? loadedData->spCell3D : 0;
            sceneNode = root && childIndex < root->m_kChildren_m_usSize ? root->m_kChildren_m_pBase[childIndex] : 0;
        } else {
            sceneNode = __this->CombinedObjectNode();
        }
        return processarrayfunc->TESObjectCELL_lambda_d9f67374_operator_call(formID, data, sceneNode);
    }
};

// src: PC_PDB_2019 0x1403d0ee0
BSContainer::ForEachResult BSTBTreePolicy_IterateNode_lambda_e4265967(const CollectedObjectNode* apNode,
                                       const CollectedObjectVisitor& arFunctor)
{
    struct Cursor {
        const CollectedObjectEntry* entry;
        const CollectedObjectNode* const* child;
        uint32_t remaining;
    };
    Cursor cursor;
    cursor.entry = apNode->Entries;
    cursor.remaining = apNode->uiUsedEntries;
    if (cursor.remaining != 0) {
        cursor.child = apNode->pNodes;
        BSContainer::ForEachResult result;
        do {
            if (*cursor.child) {
                result = BSTBTreePolicy_IterateNode_lambda_e4265967(*cursor.child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }

            result = arFunctor(cursor.entry->data, cursor.entry->formID);
            if (result != BSContainer::kContinue)
                return result;

            ++cursor.entry;
            ++cursor.child;
        } while (--cursor.remaining);

        if (*cursor.child)
            result = BSTBTreePolicy_IterateNode_lambda_e4265967(*cursor.child, arFunctor);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_lambda_e4265967

// @f4 0x1403d0fe0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSMultiBoundNode_BSPointerHandle {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSMultiBoundNode_BSPointerHandle(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t uisize = counts.capacity; uisize--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSMultiBoundNode_BSPointerHandle
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403d10a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiNode_TESObjectREFR {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr {
    uint64_t key;
    uint64_t Value;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pNext;
};
struct BSTScatterTableBase {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pTable;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_NiNode_TESObjectREFR(BSTScatterTableBase* m, DestroyFn aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pentry = m->pTable;
    if (pentry) {
        uint32_t uisize = m->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->pThreadScrapHeap, m->pTable);
            m->uiSize = 0;
            m->pTable = 0;
        }
    } else {
        m->uiSize = 0;
    }
    m->uiFree = m->uiSize;
    m->uiLastFree = m->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiNode_TESObjectREFR

// @f4 0x1403d1140  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr {
    uint64_t key;
    uint64_t Value;
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* pNext;
};
struct BSTScatterTableBase {
    uint32_t u0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    void* pThreadScrapHeap;
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* pTable;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BSTScatterTableBase* m, DestroyFn aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* pentry = m->pTable;
    if (pentry) {
        uint32_t uisize = m->uiSize;
        while (uisize) {
            --uisize;
            if (pentry->pNext) {
                aFunctor(&pentry->key, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(m->pThreadScrapHeap, m->pTable);
            m->uiSize = 0;
            m->pTable = 0;
        }
    } else {
        m->uiSize = 0;
    }
    m->uiFree = m->uiSize;
    m->uiLastFree = m->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403d11e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_NiNode {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t field_04;
    uint64_t Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_NiNode(BSTScatterTableBase* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->pTable;
    if (pentry) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    uint32_t key = pentry->Key;
                    aFunctor(&key, &pentry->Value);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            BSTScatterTableEntry* storage = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_NiNode

// @f4 0x1403d12a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_TESForm {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t field_04;
    uint64_t Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_BSPointerHandle_TESForm(BSTScatterTableBase* table, void (*aFunctor)(uint32_t* key, void* value), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->pTable;
    if (pentry) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    uint32_t key = pentry->Key;
                    aFunctor(&key, &pentry->Value);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            BSTScatterTableEntry* storage = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_TESForm

// @f4 0x1403d1360  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSMultiBoundNode {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct HashEntry
{
    uint32_t key;
    uint32_t unk04;
    NiRefObject* value;
    NiRefObject* unk10;
};

struct HashTable
{
    int unk00;
    uint32_t count;
    uint32_t limit;
    uint32_t unk0C;
    void* end;
    int m_version;
    HashEntry* buckets;
};

typedef void (*ReleaseEntryFn)(uint32_t* key, NiRefObject** value);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(uint64_t*, void*, int);

void BSTScatterTableBase_KillTable_NiPointer_BSMultiBoundNode(HashTable* table, ReleaseEntryFn aFunctor, bool abFreeMemory)
{
    HashEntry* pentry = table->buckets;
    if (pentry != 0)
    {
        uint32_t uisize = table->count;
        while (uisize != 0)
        {
            --uisize;
            if (pentry->unk10 != 0)
            {
                uint32_t key = pentry->key;
                aFunctor(&key, &pentry->value);
                NiRefObject* value = pentry->value;
                pentry->unk10 = 0;
                if (value != 0 && _InterlockedDecrement(&value->m_uiRefCount) == 0)
                    value->DeleteThis();
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            HashEntry* block = table->buckets;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), block, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_NiPointer_BSMultiBoundNode

// @f4 0x1403d1440  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSWaterCollisionManager {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

class BGSWaterUpdateI {
public:
    virtual ~BGSWaterUpdateI();

    volatile long uiRefCount;
};

struct BSTScatterTableEntry {
    BGSWaterUpdateI* Item;
    BSTScatterTableEntry* pNext;
};

typedef void (*EntryCallback)(BSTScatterTableEntry* entry, BSTScatterTableEntry* same);

struct BSTScatterTableBase {
    void BSTScatterTableBase_KillTable_BGSWaterCollisionManager(EntryCallback callback, bool release);

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry* pTable;
};

// Clears every entry (optionally freeing the storage).
void BSTScatterTableBase::BSTScatterTableBase_KillTable_BGSWaterCollisionManager(EntryCallback aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry* pentry = pTable;
    if (pentry) {
        uint32_t remaining = uiSize;
        while (remaining) {
            --remaining;
            if (pentry->pNext) {
                aFunctor(pentry, pentry);
                BGSWaterUpdateI* value = pentry->Item;
                pentry->pNext = 0;
                if (value && _InterlockedDecrement(&value->uiRefCount) == 0) {
                    delete value;
                }
            }
            ++pentry;
        }
        if (abFreeMemory) {
            BSTScatterTableEntry* block = pTable;
            GetMemoryManager()->Deallocate(block, false);
            uiSize = 0;
            pTable = 0;
        }
    } else {
        uiSize = 0;
    }
    uint32_t size = uiSize;
    uiFree = size;
    uiLastFree = size;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSWaterCollisionManager

// @f4 0x1403d1550  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR_ArrayEqualFunctor {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_NiPointer_TESObjectREFR_ArrayEqualFunctor(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR_ArrayEqualFunctor

// @f4 0x1403d15c0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR {
// Removes the first element equal to *item from a BSTArray of pointers; returns whether one was found.

struct PointerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(PointerArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_NiPointer(PointerArray* arArray, void* const* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = arArray->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->heap.data)[i] == *arValue) {
            found = i;
        }
    }
    if (found != 0xFFFFFFFF) {
        BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(arArray, found, 1);
    }
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_NiPointer_TESObjectREFR

// @f4 0x1403d1630  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_CollectedObjectData {
unsigned char BSTBTreePolicy_Search_CollectedObjectData(__int64 apNode, __int64 arKey, __int64 arFunctor)
{
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    unsigned int uileft;
    unsigned int uiright;
    unsigned int v1009;
    unsigned int v1010;
    unsigned int uiindex;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1001;
    unsigned char v1016;
    __int64 v1019;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    unsigned char v1025;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v1004 = (__int64)((__int64)(arKey));
    v1005 = (__int64)((__int64)(apNode));
    do {
        v1006 = (unsigned int)(*(int*)((char*)(v1005) + 248));
        uileft = (unsigned int)((unsigned int)0);
        uiright = (unsigned int)(v1006);
        if (v1006 != (unsigned int)0) {
            v1009 = (unsigned int)(*(int*)((char*)(v1004)));
            do {
                v1010 = (unsigned int)(uiright + uileft);
                uiindex = (unsigned int)(v1010 >> (int)1);
                v1012 = (unsigned int)(uiindex);
                v1013 = (__int64)(v1012 + v1012);
                if (v1009 <= (unsigned int)*(int*)((char*)(v1005) + (v1013)*8)) {
                    uiright = (unsigned int)(uiindex);
                } else {
                    uileft = (unsigned int)(uiindex + (unsigned int)1);
                }
            } while (uileft < uiright);
            if (uiright < v1006) {
                v1014 = (unsigned int)(uiright);
                v1015 = (__int64)(v1014 + v1014);
                if ((int)*(int*)((char*)(v1005) + (v1015)*8) == (int)(v1009)) goto LocalL;
            }
        }
        v1001 = (unsigned int)(uiright);
        v1005 = (__int64)(*(__int64*)((char*)(v1005) + (v1001)*8 + 160));
    } while (v1005 != (__int64)0);
    v1016 = (unsigned char)((unsigned char)0);
    return (unsigned char)(v1016);
    LocalL:;
    v1019 = (__int64)(*(__int64*)((char*)((__int64)(arFunctor))));
    v1022 = (unsigned int)(uiright);
    v1023 = (__int64)(v1022 + v1022);
    v1024 = (__int64)(*(__int64*)((char*)(v1005) + (v1023)*8 + 8));
    *(__int64*)((char*)(v1019)) = (__int64)(v1024);
    v1025 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1025);
}
}   // namespace ns_BSTBTreePolicy_Search_CollectedObjectData

// @f4 0x1403d16d0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSPointerHandle {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// A node of a B-tree keyed by unsigned 32-bit hashes.
struct BTreeNode
{
    uint32_t keys[8];        // 0x00
    BTreeNode* children[9];  // 0x20
    uint32_t count;          // 0x68

    bool BSTBTreePolicy_Search_BSPointerHandle(const uint32_t* key);
};

// Looks a key up in a B-tree, descending through the child at the lower bound.
bool BTreeNode::BSTBTreePolicy_Search_BSPointerHandle(const uint32_t* arKey)
{
    BTreeNode* pnode = this;
    do
    {
        uint32_t count = pnode->count;
        uint32_t low = 0;
        uint32_t uiright = pnode->count;
        if (count != 0)
        {
            uint32_t target = *arKey;
            while (low < uiright)
            {
                uint32_t uiindex = (low + uiright) / 2;
                if (target <= pnode->keys[uiindex])
                    uiright = uiindex;
                else
                    low = uiindex + 1;
            }
            if (uiright < count && pnode->keys[uiright] == target)
                return true;
        }
        pnode = pnode->children[uiright];
    } while (pnode);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSPointerHandle

// @f4 0x1403d1760  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL

// @f4 0x1403d18d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->next) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = phead;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->key, 0);
                    ScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->next);
                        phead->next = freeEntry;
                    } else {
                        while (pcoll->next != phead) {
                            pcoll = pcoll->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            phead,
                            sizeof(ScatterTableEntry));
                        pcoll->next = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x1403d1a40  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

struct BGSWaterUpdateI {
    void* vftable;
    volatile long uiRefCount;
};
struct BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI {
    BGSWaterUpdateI* pPtr;
    BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI(const BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
    }
    BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI& operator=(const BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI& arOther) {
        pPtr = arOther.pPtr;
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
        return *this;
    }
};
struct BSTScatterTableEntry {
    BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI Item;
    BSTScatterTableEntry* pNext;
};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    BSTScatterTableEntry* pSentinel;

    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager(BSTScatterTableEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_TESObjectCELL(BSTScatterTableEntry* apTable, unsigned int auiHashValue, const BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI& aKey, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d1a40
bool HandleKernel::BSTScatterTableKernel_SetAt_TESObjectCELL(BSTScatterTableEntry* apTable, unsigned int auiHashValue, const BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI& aKey, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        BSTScatterTableEntry* phead = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!phead->pNext) {
            BSTScatterTableEntry* pSent = pSentinel;
            new (&phead->Item) BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI(aKey);
            phead->pNext = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            BSTScatterTableEntry* pIter = phead;
            bool bFound = false;
            do {
                if (pIter->Item.pPtr == aKey.pPtr) {
                    bFound = true;
                    break;
                }
                pIter = pIter->pNext;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                BSTScatterTableEntry* pFree = BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(phead->Item.pPtr), 0);
                    BSTScatterTableEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (phead == pHome) {
                        BSTScatterTableEntry* pNext = phead->pNext;
                        new (&pFree->Item) BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI(aKey);
                        pFree->pNext = pNext;
                        phead->pNext = pFree;
                    } else {
                        BSTScatterTableEntry* pPrev = pHome;
                        while (pPrev->pNext != phead)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pPrev->pNext = pFree;
                        BSTScatterTableEntry* pSent = pSentinel;
                        new (&phead->Item) BSTSmartPointer_BGSWaterCollisionManager_BGSWaterUpdateI(aKey);
                                    phead->pNext = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL

// @f4 0x1403d1ba0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_CollectedObjectData(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint_CollectedObjectData_CollectedObjectEntry_BSTObjectArenaScrapAlloc_256_1_NoOpFunctor

// @f4 0x1403d1bc0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_TESObjectCELL(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSPointerHandle(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL

// @f4 0x1403d1be0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL {
void BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL

// @f4 0x1403d1c70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x1403d1d00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL {
void BSTScatterTableBase_Rehash_BGSWaterCollisionManager(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESObjectCELL(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESObjectCELL(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSWaterCollisionManager(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL

// @f4 0x1403d1d90  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55 {
struct TraversalVisitor;

int TESObjectCELL_lambda_c8770e55_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int i = 0;
    int result = 0;
    if (apAVObject) {
        result = TESObjectCELL_lambda_c8770e55_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* pnode = apAVObject->GetChildren();
            if (pnode) {
                unsigned int icount = pnode->childCount;
                for (; i < icount && result != 1; ++i) {
                    TraversalNode* child = static_cast<TraversalNode*>(pnode->children[i]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_c8770e55

// @f4 0x1403d1e60  bsmain/bsnodevisitation.h:130
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int TESObjectCELL_lambda_27a7d64a_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = TESObjectCELL_lambda_27a7d64a_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_27a7d64a

// @f4 0x1403d1f20  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int TESObjectCELL_lambda_9ff6a16c_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = TESObjectCELL_lambda_9ff6a16c_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_9ff6a16c

// @f4 0x1403d1fe0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESObjectCELL_lambda_5939b18c_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int i = 0;
    int econtrol = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            econtrol = TESObjectCELL_lambda_5939b18c_operator_call(visitor, child);
        }
        if (econtrol == 2) {
            econtrol = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int icount = owner->itemCount;
                for (; i < icount && econtrol != 1; ++i) {
                    NiAVObject* item = owner->items[i];
                    econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c(item, visitor);
                }
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_5939b18c

// @f4 0x1403d20c0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17 {
extern uint8_t g_vectorfConstants_2_m128_f32_0;

struct NiObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
};

struct NiAVObject {
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void* v4();

    int BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(void* arg2);
};

int bhkNPCollisionObject_SetVelocity(void* a, void* b, void* c);

int NiAVObject::BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(void* visitor)
{
    uint32_t i = 0;
    int econtrol = 0;
    if (this) {
        NiObject* next = *(NiObject**)((uint8_t*)this + 0x100);
        if (next) {
            if (next->IsbhkNPCollisionObject()) {
                bhkNPCollisionObject_SetVelocity(next, &g_vectorfConstants_2_m128_f32_0, &g_vectorfConstants_2_m128_f32_0);
            }
        }
        void* pnode = this->v4();
        if (pnode) {
            uint32_t icount = *(uint16_t*)((uint8_t*)pnode + 0x132);
            if (icount != 0) {
                do {
                    if (econtrol == 1) {
                        break;
                    }
                    NiAVObject* child = *(NiAVObject**)(*(uint8_t**)((uint8_t*)pnode + 0x128) + (uint64_t)i * 8);
                    econtrol = child->BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17(visitor);
                    ++i;
                } while (i < icount);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_7da93d17

// @f4 0x1403d2190  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_82343323 {
// Stand-in types for the object graph walked by BSVisit_TraverseScenegraphNPCollision_lambda_82343323.
// src: reasoned name — recursive search over a node tree.

struct NiAVObject;

struct SearchData {
    char unused[0x10];
};

// Object stored at Node+0x100.  Its vtable entry at +0xc8 is the probe below.
struct NiObject {
    virtual void p00() {}
    virtual void p01() {}
    virtual void p02() {}
    virtual void p03() {}
    virtual void p04() {}
    virtual void p05() {}
    virtual void p06() {}
    virtual void p07() {}
    virtual void p08() {}
    virtual void p09() {}
    virtual void p10() {}
    virtual void p11() {}
    virtual void p12() {}
    virtual void p13() {}
    virtual void p14() {}
    virtual void p15() {}
    virtual void p16() {}
    virtual void p17() {}
    virtual void p18() {}
    virtual void p19() {}
    virtual void p20() {}
    virtual void p21() {}
    virtual void p22() {}
    virtual void p23() {}
    virtual void p24() {}
    virtual void* IsbhkNPCollisionObject() { return 0; }
};

// The child collection returned by the Node vtable entry at +0x20.
struct ChildList {
    char pad0[0x128];
    NiAVObject** items;
    char pad1[0x2];
    uint16_t count;
};

// Recursive node.  The vtable entry at +0x20 yields the child collection.
struct NiAVObject {
    virtual void n00() {}
    virtual void n01() {}
    virtual void n02() {}
    virtual void n03() {}
    virtual ChildList* IsNode() { return 0; }
    char pad0[0xF8];
    NiObject* m_spCollisionObject;
};

void bhkNPCollisionObject_ReleaseSystemInstance(NiObject* p);

int BSVisit_TraverseScenegraphNPCollision_lambda_82343323(NiAVObject* apAVObject, SearchData* visitor) {
    uint32_t i = 0;
    int econtrol = 0;
    if (apAVObject) {
        NiObject* p = apAVObject->m_spCollisionObject;
        if (p && p->IsbhkNPCollisionObject()) bhkNPCollisionObject_ReleaseSystemInstance(p);
        ChildList* pnode = apAVObject->IsNode();
        if (pnode) {
            uint16_t count = pnode->count;
            for (; i < count; ++i) {
                if (econtrol == 1) break;
                NiAVObject* child = pnode->items[i];
                econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_82343323(child, visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_82343323

// @f4 0x1403d2250  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_afb79482 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESObjectCELL_lambda_afb79482_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_afb79482(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = TESObjectCELL_lambda_afb79482_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_afb79482(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_afb79482

// @f4 0x1403d2330  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d5143600 {
class NiNode;

class NiCollisionObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual void Unk04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();
};

void bhkNPCollisionObject_ReleaseSystemInstance(NiCollisionObject* controller);

class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk03();
    virtual NiNode* IsNode();

    uint8_t unk008[0xf8];
    NiCollisionObject* m_spCollisionObject;
};

class NiNode : public NiAVObject {
public:
    struct ChildArray {
        NiAVObject* GetAt(uint32_t index) const { return data[index]; }
        uint16_t GetSize() const { return size; }

        void* vtable;
        NiAVObject** data;
        uint16_t capacity;
        uint16_t size;
    };

    uint8_t unk108[0x18];
    ChildArray children;
};

// Updates every controller in the subtree; stops when a visit returns 1.
uint32_t BSVisit_TraverseScenegraphNPCollision_lambda_d5143600(NiAVObject* apAVObject, void* visitor) {
    uint32_t i = 0;
    uint32_t econtrol = 0;
    if (apAVObject) {
        NiCollisionObject* pcolObj = apAVObject->m_spCollisionObject;
        if (pcolObj && pcolObj->IsbhkNPCollisionObject()) {
            bhkNPCollisionObject_ReleaseSystemInstance(pcolObj);
        }
        NiNode* pnode = apAVObject->IsNode();
        if (pnode) {
            uint32_t icount = pnode->children.GetSize();
            for (; i < icount && econtrol != 1; ++i) {
                econtrol = BSVisit_TraverseScenegraphNPCollision_lambda_d5143600(pnode->children.GetAt(i), visitor);
            }
        }
    }
    return econtrol;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_d5143600

// @f4 0x1403d2400  Havok/physics/physics/collide/query/dispatcher/hknpCollisionQueryDispatcher.inl:426
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransformf
{
    hkVector4 m_rotation;
    hkVector4 m_rotation_m_col1;
    hkVector4 m_rotation_m_col2;
    hkVector4 m_translation;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutThreshold;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold.m_quad = m_childCollector->m_earlyOutThreshold.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

void hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransformf* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL(CollisionDetector* queryContext, const CollisionQuery* query, void* queryShapeInfo, void* targetShape,
                   const QueryFilterData* targetShapeFilterData, void* targetShapeInfo, const hkTransformf* queryToTarget,
                   bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hkTransformf targetToQuery;
    __m128 c0 = queryToTarget->m_rotation.m_quad;
    __m128 c1 = queryToTarget->m_rotation_m_col1.m_quad;
    __m128 c2 = queryToTarget->m_rotation_m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_rotation.m_quad = c0;
    targetToQuery.m_rotation_m_col1.m_quad = c1;
    targetToQuery.m_rotation_m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShape;
    flippedQuery.filterData.materialId = targetShapeFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetShapeFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetShapeFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(queryContext->shapeA, queryContext->shapeB);

    hknpClosestPointFuncs_compoundVsShape_TESObjectCELL(queryContext, &flippedQuery, targetShapeInfo, query->shapeInfo, &query->filterData,
                  queryShapeInfo, &targetToQuery, !queryAndTargetSwapped, &flippedCollector);

    std::swap(queryContext->shapeA, queryContext->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_TESObjectCELL

// @f4 0x1403d25c0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_FOCollisionListener {
// hkSignal2_subscribe_FOCollisionListener: subscribes a member function of an FOCollisionListener to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);


// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_FOCollisionListener(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

struct hknpEventHandlerInput;
struct hknpEvent;

// src: RTTI (class name)
class __multiple_inheritance FOCollisionListener;

typedef hkSignal2<const hknpEventHandlerInput&, const hknpEvent&> hknpEventSignal;
typedef void (FOCollisionListener::*CollisionHandler)(const hknpEventHandlerInput&, const hknpEvent&);

template hknpEventSignal::Slot* hknpEventSignal::hkSignal2_subscribe_FOCollisionListener<FOCollisionListener, CollisionHandler>(FOCollisionListener* object, CollisionHandler method, const char* name);
}   // namespace ns_hkSignal2_subscribe_FOCollisionListener

// @f4 0x1403d2650  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_Actor_ctor_TESObjectCELL {
// Stand-in (Q5 flagged until include/ has the class).
class BSScrapArray_Actor_ptr {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSScrapArray_Actor_ptr* BSScrapArray_Actor_ctor();
};

extern void BSTArrayBase_ctor(void*);

BSScrapArray_Actor_ptr* BSScrapArray_Actor_ptr::BSScrapArray_Actor_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_Actor_ctor_TESObjectCELL

// @f4 0x1403d2680  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_NiPointer {
// Stand-in (Q5 flagged until include/ has the class).
class BSScrapArray {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSScrapArray* BSScrapArray_ctor_NiPointer();
};

extern void BSTArrayBase_ctor(void*);

BSScrapArray* BSScrapArray::BSScrapArray_ctor_NiPointer()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_ctor_NiPointer

// @f4 0x1403d26b0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_ctor

// @f4 0x1403d2700  bscore/BSTArray.inl:43
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL {
// Stand-in (Q5 flagged until include/ has the class).
class BSTArray_Actor_ptr_BSScrapArrayAllocator {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSTArray_Actor_ptr_BSScrapArrayAllocator* BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL();
};

extern void BSTArrayBase_ctor(void*);

BSTArray_Actor_ptr_BSScrapArrayAllocator* BSTArray_Actor_ptr_BSScrapArrayAllocator::BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_ctor_TESObjectCELL

// @f4 0x1403d2730  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_bhkNPCollisionObjectBase {
// Stand-in (Q5 flagged until include/ has the class).
class BSTArray {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSTArray* BSTArray_ctor_bhkNPCollisionObjectBase();
};

extern void BSTArrayBase_ctor(void*);

BSTArray* BSTArray::BSTArray_ctor_bhkNPCollisionObjectBase()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_bhkNPCollisionObjectBase

// @f4 0x1403d2760  bscore/BSTArray.inl:43
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_ctor

// @f4 0x1403d2780  bscore/BSTArray.inl:43
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_ctor

// @f4 0x1403d27a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESObjectCELL {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_ctor_TESObjectCELL();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_ctor_TESObjectCELL()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_ctor_TESObjectCELL

// @f4 0x1403d27d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ctor

// @f4 0x1403d27f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_uint {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_uint(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1403d2850  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_TESObjectCELL {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_TESObjectCELL(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_ctor_TESObjectCELL

// @f4 0x1403d2950  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_TESObjectCELL {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_TESObjectCELL(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_TESObjectCELL

// @f4 0x1403d29a0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_CollectedObjectData {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t uiUsedEntries;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Result* pRoot;
    void* pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_CollectedObjectData(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->uiAllocatedSize = 0xa;
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x100);
    result->uiUsedEntries = 0;
    result->unknown0a0 = nullptr;
    object->pRoot = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_CollectedObjectData

// @f4 0x1403d2a00  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_TESObjectCELL {
struct ScrapHeap;

struct PoolBlock
{
    PoolBlock*& Next()
    {
        const size_t nextOffset = 0x20;
        return *reinterpret_cast<PoolBlock**>(
            this + nextOffset);
    }

    uint32_t& UsedCount()
    {
        const size_t usedCountOffset = 0x68;
        return *reinterpret_cast<uint32_t*>(
            this + usedCountOffset);
    }
};

struct BlockPool
{
    ScrapHeap* heap;
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* firstBlock;
    PoolBlock* spareBlock;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockPool* pool);
PoolBlock* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, uint32_t bytes);

BlockPool* BSTBTreePolicy_ctor_TESObjectCELL(BlockPool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(pool);
    pool->blockCapacity = 8;
    pool->count = 0;
    pool->firstBlock = 0;
    pool->spareBlock = 0;
    const uint32_t blockSize = 128;
    PoolBlock* block = BSTObjectArenaScrapAlloc_Allocate(pool, blockSize);
    block->UsedCount() = 0;
    block->Next() = 0;
    pool->firstBlock = block;
    return pool;
}
}   // namespace ns_BSTBTreePolicy_ctor_TESObjectCELL

// @f4 0x1403d2a50  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_CollectedObjectData {
struct Result
{
    uint8_t unknown000[0xa0];
    void* unknown0a0;
    uint8_t unknown0a8[0x50];
    uint32_t uiUsedEntries;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Result* pRoot;
    void* pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_CollectedObjectData(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->uiAllocatedSize = 0xa;
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x100);
    result->uiUsedEntries = 0;
    result->unknown0a0 = nullptr;
    object->pRoot = result;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_CollectedObjectData

// @f4 0x1403d2b30  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_NiNode_TESObjectREFR_ctor {
void BSTScatterTableBase_ctor_NiNode_TESObjectREFR(void* apThis);

void* BSTDefaultScrapScatterTable_NiNode_TESObjectREFR_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_NiNode_TESObjectREFR(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_NiNode_TESObjectREFR_ctor

// @f4 0x1403d2b50  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_bhkPhysicsSystem_bhkPhysicsSystem_ctor {
extern const char BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable* BSTDefaultScrapScatterTable_bhkPhysicsSystem_bhkPhysicsSystem_ctor(BSTDefaultScrapScatterTable* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_bhkPhysicsSystem_bhkPhysicsSystem_ctor

// @f4 0x1403d2c40  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_uint_TESObjectCELL {
struct AllocNode {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    void* unk20;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
};

struct Target {
    void* unk00;
    int unk08;
    int unk0C;
    AllocNode* unk10;
    void* unk18;
};

void BSTObjectArenaScrapAllocBase_ctor(Target* p);
AllocNode* BSTObjectArenaScrapAlloc_Allocate(Target* p, uint32_t count);

Target* BSTHashMapBase_ctor_uint_TESObjectCELL(Target* p) {
    BSTObjectArenaScrapAllocBase_ctor(p);
    p->unk08 = 0;
    p->unk0C = 8;
    p->unk10 = 0;
    p->unk18 = 0;
    AllocNode* node = BSTObjectArenaScrapAlloc_Allocate(p, 0x80);
    node->unk68 = 0;
    node->unk20 = 0;
    p->unk10 = node;
    return p;
}
}   // namespace ns_BSTHashMapBase_ctor_uint_TESObjectCELL

// @f4 0x1403d2c90  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_CollectedObjectData {
struct PoolSlot
{
    void* object;
    PoolSlot* next;
};
struct PoolPage
{
    PoolSlot Entries[10];
    PoolPage* next;
    uint8_t pageStorage[0x50];
    uint32_t uiUsedEntries;
};
struct PoolAllocator;
struct PagePool
{
    PoolAllocator* allocator;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    PoolPage* pRoot;
    PoolSlot* pAvailNodes;
};

PoolAllocator** BSTObjectArenaScrapAllocBase_ctor(PoolAllocator** allocator);
PoolPage* BSTObjectArenaScrapAlloc_Allocate(PagePool* pool, uint32_t bytes);

PagePool* BSTHashMapBase_ctor_CollectedObjectData(PagePool* pool)
{
    BSTObjectArenaScrapAllocBase_ctor(&pool->allocator);
    pool->uiAllocatedSize = 10;
    pool->uiActiveEntry = 0;
    pool->pRoot = 0;
    pool->pAvailNodes = 0;

    PoolPage* page = BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
    page->uiUsedEntries = 0;
    page->next = 0;
    pool->pRoot = page;
    return pool;
}
}   // namespace ns_BSTHashMapBase_ctor_CollectedObjectData

// @f4 0x1403d2d10  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_NiNode_TESObjectREFR {
void BSTScatterTableBase_ctor_NiNode_TESObjectREFR(void*);

void* BSTHashMapBase_ctor_NiNode_TESObjectREFR(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiNode_TESObjectREFR(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_NiNode_TESObjectREFR

// @f4 0x1403d2d30  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable {
extern unsigned char BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void*, unsigned*);
extern "C" void* MemoryManager_GetThreadScrapHeap(void*);

struct TableTail
{
    void* pThreadScrapHeap;
    void* pTable;
};

struct BSTHashMapBase
{
    char m_gap0[0xc];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    TableTail m_tail;

    BSTHashMapBase* BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable();
};

BSTHashMapBase* BSTHashMapBase::BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable()
{
    pTerminator = BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    TableTail tail = { MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), nullptr };
    m_tail = tail;
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_bhkPhysicsSystem_BSTDefaultScrapScatterTable

// @f4 0x1403d2df0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d2e30  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d2e70  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_ctor

// @f4 0x1403d2eb0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d2ef0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1403d2f30  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1403d2f70  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1403d2fb0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_ctor

// @f4 0x1403d30b0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_NiNode_TESObjectREFR {

// The engine's memory manager.  src: modding community (GetThreadScrapHeap is bound in the shared symbol map)
class MemoryManager
{
public:
	ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// The end-of-chain marker of a hash map's entries (filled with 0xDEADBEEF).
extern int BSTScatterTableKernel_deadbeef_NiNode_TESObjectREFR;

// One entry of the hash map: key, value, next entry in its chain.
struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr
{
	void* Key;                               // 00
	void* Value;                             // 08
	BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pNext;       // 10
};

// A hash map whose entries live on the thread's scrap heap.
struct BSTScatterTableBase
{
	uint32_t m_unk00;                          // 00
	uint32_t uiSize;                       // 04
	uint32_t uiFree;                           // 08
	uint32_t uiLastFree;                           // 0C
	const void* pTerminator;                    // 10
	ScrapHeap* pThreadScrapHeap;                    // 18
	BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pTable;    // 20

	BSTScatterTableBase* BSTScatterTableBase_ctor_NiNode_TESObjectREFR(uint32_t a_count);
};

// Sets the map up for a_count entries: the capacity is a_count rounded up to a power of two, the entries come from
// the thread's scrap heap with every chain link cleared; returns the map.
BSTScatterTableBase* BSTScatterTableBase::BSTScatterTableBase_ctor_NiNode_TESObjectREFR(uint32_t auiSize)
{
	uint32_t capacity;
	if (auiSize)
	{
		capacity = 1;
		int shifts = 31;
		while (capacity < auiSize)
		{
			if (shifts-- == 0)
				break;
			capacity += capacity;
		}
	}
	else
		capacity = 0;
	uiSize = capacity;
	uiFree = capacity;
	uiLastFree = capacity;
	pTerminator = &BSTScatterTableKernel_deadbeef_NiNode_TESObjectREFR;
	pThreadScrapHeap = GetMemoryManager().GetThreadScrapHeap();
	BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* entries = auiSize ? static_cast<BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr*>(pThreadScrapHeap->Allocate(uiSize * sizeof(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr), 16)) : 0;
	pTable = entries;
	if (auiSize && entries)
	{
		for (uint32_t count = uiSize; count; --count, ++entries)
			entries->pNext = 0;
	}
	return this;
}
}   // namespace ns_BSTScatterTableBase_ctor_NiNode_TESObjectREFR

// @f4 0x1403d31a0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_bhkPhysicsSystem {
extern const char BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_bhkPhysicsSystem(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_bhkPhysicsSystem

// @f4 0x1403d34c0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_NiNode_TESObjectREFR {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_NiNode_TESObjectREFR(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_NiNode_TESObjectREFR

// @f4 0x1403d3500  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_bhkPhysicsSystem {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_bhkPhysicsSystem(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_bhkPhysicsSystem

// @f4 0x1403d3540  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_NiNode_TESObjectREFR_ctor {
void BSTScatterTableBase_ctor_NiNode_TESObjectREFR(void*);

void* BSTScrapHashMap_NiNode_TESObjectREFR_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_NiNode_TESObjectREFR(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_NiNode_TESObjectREFR_ctor

// @f4 0x1403d3560  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_bhkPhysicsSystem_bhkPhysicsSystem_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_bhkPhysicsSystem_bhkPhysicsSystem_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_bhkPhysicsSystem_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_bhkPhysicsSystem_bhkPhysicsSystem_ctor

// @f4 0x1403d35c0  bscore/bstscrapset.h:49
namespace ns_BSTScrapSet_unsigned_int_ctor_TESObjectCELL {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_unsigned_int_ctor_TESObjectCELL(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTScrapSet_unsigned_int_ctor_TESObjectCELL

// @f4 0x1403d36c0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESObjectCELL_63_ctor {
class TESObjectCELL;

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(63, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_ctor

// @f4 0x1403d3970  shared/tesforms/world/TESObjectCELL.cpp:299
namespace ns_CollectedObjectData_ctor {
namespace {
    struct Arena : BSTObjectArenaScrapAllocBase {
        void* m_head;
        void** m_tail;
        void* m_a;
        void* m_b;
        void* m_c;
        void* m_d;
        unsigned int m_count;
        Arena();
    };
    Arena::Arena() : m_head(0) {
        m_tail = &m_head; m_a = 0; m_b = 0; m_c = 0; m_d = 0; m_count = 0;
    }

    struct CollectedObjectData {
        Arena m_a0, m_a1, m_a2;
        CollectedObjectData();
    };
    CollectedObjectData::CollectedObjectData() {}
}
}   // namespace ns_CollectedObjectData_ctor

// @f4 0x1403d3a90  shared/tesforms/world/TESObjectCELL.cpp:9940
extern void* DecalApplier_vftable[];
void TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(void* apThis);

void** DecalApplier_ctor(void** apThis)
{
	*apThis = DecalApplier_vftable;
	TESObjectREFR_Events_RegisterForCellReadyToApplyDecals(apThis);
	return apThis;
}

// @f4 0x1403d3ea0  shared/tesforms/world/TESObjectCELL.cpp:597
namespace ns_CELLJobs_TransUpdateFunctor_ctor {
struct AnimatedRefJobData { layout::NiPointer_NiAVObject sp3D; };   // the members used here
struct TransUpdateFunctor { const AnimatedRefJobData* rData; NiUpdateData* rUpdateData; };   // the members used here

uint64_t CELLJobs_TransUpdateFunctor_operator_call(TransUpdateFunctor*, NiAVObject*);

TransUpdateFunctor* CELLJobs_TransUpdateFunctor_ctor(TransUpdateFunctor* self, AnimatedRefJobData* arData, uint64_t arUpdateData)
{
    self->rData = arData;
    self->rUpdateData = reinterpret_cast<NiUpdateData*>(arUpdateData);
    NiAVObject* value3 = arData->sp3D.m_pObject;
    CELLJobs_TransUpdateFunctor_operator_call(self, value3);
    return self;
}
}   // namespace ns_CELLJobs_TransUpdateFunctor_ctor

// @f4 0x1403d3fa0
namespace ns_BSScrapArray_Actor_dtor {
struct Actor;  // Actor
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_Actor_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void ActorPtrArrayScrap::BSScrapArray_Actor_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_Actor_dtor

// @f4 0x1403d3fe0
namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_dtor {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::BSScrapArray()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectCELL_RunAnimations_8_AttachedRefData_dtor

// @f4 0x1403d4010  bscore/BSTArray.inl:155
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_dtor {
struct BSTArray_Actor_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_Actor_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_Actor_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_Actor_ptr_BSScrapArrayAllocator::BSTArray_Actor_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_dtor

// @f4 0x1403d4040  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkNPCollisionObjectBase {


// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};


void BSTArrayBase_dtor(BSTArrayBase* base);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1403d4040
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
}

template BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, uint32_t>, BSScrapArrayAllocator>::~BSTArray();
}   // namespace ns_BSTArray_dtor_bhkNPCollisionObjectBase

// @f4 0x1403d40b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor {
struct CELLJobs_AnimatedRefJobData { RefBase* sp3D; uint64_t unk08; uint64_t unk10; };

struct BSTArray_CELLJobs_AnimatedRefJobData {
    CELLJobs_AnimatedRefJobData* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_CELLJobs_AnimatedRefJobData::BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor() {
    CELLJobs_AnimatedRefJobData* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->sp3D) {
                    p->sp3D->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_dtor

// @f4 0x1403d4120  bscore/BSTArray.inl:155
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void LOADED_CELL_DATA_AnimatedRefObjectArray::BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_dtor

// @f4 0x1403d4160  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESObjectCELL {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_TESObjectCELL();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_TESObjectCELL()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_TESObjectCELL

// @f4 0x1403d4190  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor {
struct NiPointer_NiNode { RefBase* m_pObject; };

struct BSTArray_NiPointer_NiNode {
    NiPointer_NiNode* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_NiNode::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor() {
    NiPointer_NiNode* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor

// @f4 0x1403d4200  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ObjectReference
{
    void* formVtable;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    NiRefObject handleRef;
};

struct ReferenceArray
{
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;
};

void BSTArrayHeapAllocator_Deallocate(ReferenceArray* array);
void BSTArrayBase_dtor(uint32_t* size);
void BSTArrayHeapAllocator_dtor(ReferenceArray* array);

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor(ReferenceArray* array)
{
    ObjectReference** entry = array->entries;
    if (entry)
    {
        if (uint32_t count = array->size)
        {
            size_t remaining = count;
            do
            {
                ObjectReference* reference = *entry;
                if (reference)
                {
                    reference->handleRef.Release();
                }
                ++entry;
            } while (--remaining);
        }
        BSTArrayHeapAllocator_Deallocate(array);
        array->size = 0;
    }

    BSTArrayBase_dtor(&array->size);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_dtor

// @f4 0x1403d42f0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_CollectedObjectData {
// src: PC_PDB_2019 0x1403d42f0
struct BSTObjectArenaScrapAllocBase {
    ScrapHeap* m_heap;
    ~BSTObjectArenaScrapAllocBase() throw();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void Deallocate(void*) const throw();
};
extern "C" void BSTBTreePolicy_ClearNode_CollectedObjectData(void* self, void* node, void* functor, bool flag) throw();
namespace {
    struct NoOpFunctor {};
    struct Entry { char pad[0xa0]; void* next; };
    struct Node {
        char pad[0xa0];
        void* children[11];
        unsigned int count;
    };
    struct TreePolicy : BSTObjectArenaScrapAlloc {
        unsigned int m_scrapCount;
        unsigned int m_count;
        Node* m_root;
        void* m_scrap;
        ~TreePolicy() throw();
    };
    TreePolicy::~TreePolicy() throw() {
        Node* root = m_root;
        if (root) {
            unsigned int count = root->count;
            if (count) {
                struct ChildRef { void** p; } child = { root->children };
                NoOpFunctor functor;
                do {
                    BSTBTreePolicy_ClearNode_CollectedObjectData(this, child.p, &functor, true);
                    ++child.p;
                    --count;
                } while (count);
                BSTBTreePolicy_ClearNode_CollectedObjectData(this, child.p, &functor, true);
            }
            Deallocate(root);
            m_count -= 10;
        }
        m_root = 0;
        void** pScrap = &m_scrap;
        if (*pScrap) {
            void* scrap = *pScrap;
            do {
                void* cur = scrap;
                scrap = ((Entry*)scrap)->next;
                Deallocate(cur);
            } while (scrap);
        }
        m_scrapCount = 0;
    }
}
}   // namespace ns_BSTBTreePolicy_dtor_CollectedObjectData

// @f4 0x1403d44d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Page {
    uint64_t cBuffer[64];
    Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    uint64_t* pCurrAddPos;
    uint64_t* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        pHead = next;
    }

    ~BSTObjectArena();
};

// Drains remaining uint64 items and releases active and free-list pages.
// src: reasoned name
BSTObjectArena::~BSTObjectArena() {
    while (Size != 0) {
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[64]) {
            PopFrontPage(cur, cur->pNext);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    while (pAvail != NULL) {
        Page* next = pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
        pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d45f0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor {
// BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor  // src: PC_PDB_2019 0x1403d45f0
// BSTObjectArena<CollectedObjectData, BSTObjectArenaScrapAlloc, 64>::~BSTObjectArena

extern "C" void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
extern "C" void BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
extern "C" void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(void* arena);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* block);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* arena);

struct ArenaPage
{
    char cBuffer[0x3000];
    ArenaPage* pNext;
};

struct CollectedObjectArena
{
    void* pScrapHeap;            // 0x00 BSTObjectArenaScrapAlloc
    ArenaPage* pHead;             // 0x08
    ArenaPage** ppTail;           // 0x10
    ArenaPage* pCurr;             // 0x18
    ArenaPage* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(ArenaPage* page)
    {
        BSTObjectArenaScrapAlloc_Deallocate(this, page);
    }
};

void BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor(CollectedObjectArena* aArena)
{
    if (aArena->Size != 0)
    {
        ArenaPage** p_pHead = &aArena->pHead;
        do
        {
            char* pCurrHeadPos = aArena->pCurrHeadPos;
            BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(pCurrHeadPos + 0x80);
            BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(pCurrHeadPos + 0x40);
            BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(pCurrHeadPos);

            ArenaPage* pPage = *p_pHead;
            aArena->pCurrHeadPos += 0xC0;
            if (aArena->pCurrHeadPos >= (char*)&pPage->pNext)
            {
                ArenaPage* pNextPage = pPage->pNext;
                if (pPage == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(pPage);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    ArenaPage** pHead2 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        ArenaPage* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = pHead2;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = pHead2;
    if (aArena->pAvail != nullptr)
    {
        ArenaPage* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    BSTObjectArenaScrapAllocBase_dtor(aArena);
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d4730  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor {
// BSTObjectArena<hknpBodyCinfo,BSTObjectArenaScrapAlignAlloc<16>,32>::~BSTObjectArena  // src: PDB 1.10.155

extern "C" void hkStringPtr_dtor(void* aString);                    // hkStringPtr::~hkStringPtr // src: PDB 1.10.155
extern "C" void ScrapHeap_Deallocate(void* aHeap, void* aBlock);        // ScrapHeap::Deallocate // src: PDB 1.10.155
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* aArena);                     // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase // src: PDB 1.10.155

struct BSTObjectArena_Page
{
    char cBuffer[0xC00];
    BSTObjectArena_Page* pNext;
};

struct RefCountedObject
{
    void** pVTable;  // 0x00
    union {
        volatile long m_memSizeAndRefCount;  // 0x08
        struct {
            unsigned short m_refCount;  // 0x08
            unsigned short m_memSize;   // 0x0a
        };
    };
};

struct ArenaElement
{
    char _pad00[0x20];
    char m_stringPtr[8];  // hkStringPtr // src: PDB 1.10.155
    char _pad28[0x30];
    RefCountedObject* m_refObject;  // 0x58
};

struct BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32
{
    void* pScrapHeap;             // 0x00 BSTObjectArenaScrapAlignAlloc<16>
    BSTObjectArena_Page* pHead;             // 0x08
    BSTObjectArena_Page** ppTail;           // 0x10
    void* pCurr;                  // 0x18
    BSTObjectArena_Page* pAvail;            // 0x20
    char* pCurrAddPos;            // 0x28
    char* pCurrHeadPos;           // 0x30
    unsigned int Size;            // 0x38

    void Deallocate(BSTObjectArena_Page* page)
    {
        ScrapHeap_Deallocate(this->pScrapHeap, page);
    }
};

void BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor(BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32* aArena)
{
    if (aArena->Size != 0)
    {
        BSTObjectArena_Page** p_pHead = &aArena->pHead;
        do
        {
            ArenaElement* pElement = (ArenaElement*)aArena->pCurrHeadPos;
            RefCountedObject* pRefObject = pElement->m_refObject;
            if (pRefObject != nullptr && pRefObject->m_memSize != 0)
            {
                long previous;
                long updated;
                do
                {
                    previous = pRefObject->m_memSizeAndRefCount;
                    updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
                } while (_InterlockedCompareExchange(&pRefObject->m_memSizeAndRefCount, updated, previous) != previous);
                if ((unsigned short)updated == 0)
                {
                    ((void(__fastcall**)(RefCountedObject*))pRefObject->pVTable)[3](pRefObject);
                }
            }
            pElement->m_refObject = nullptr;
            hkStringPtr_dtor(pElement->m_stringPtr);
            BSTObjectArena_Page* v6 = *p_pHead;
            aArena->pCurrHeadPos += sizeof(ArenaElement);
            if (aArena->pCurrHeadPos >= (char*)&v6->pNext)
            {
                BSTObjectArena_Page* pNextPage = v6->pNext;
                if (v6 == aArena->pCurr)
                {
                    aArena->pCurrAddPos = nullptr;
                    aArena->pCurrHeadPos = nullptr;
                    aArena->ppTail = p_pHead;
                    aArena->pCurr = nullptr;
                }
                else
                {
                    aArena->pCurrHeadPos = (char*)pNextPage;
                }
                aArena->Deallocate(v6);
                *p_pHead = pNextPage;
            }
        } while (--aArena->Size != 0);
    }

    BSTObjectArena_Page** pHead2 = &aArena->pHead;
    while (aArena->pHead != nullptr)
    {
        BSTObjectArena_Page* pNextPage = aArena->pHead->pNext;
        if (aArena->pHead == aArena->pCurr)
        {
            aArena->pCurrAddPos = nullptr;
            aArena->pCurrHeadPos = nullptr;
            aArena->ppTail = pHead2;
            aArena->pCurr = nullptr;
        }
        else
        {
            aArena->pCurrHeadPos = (char*)pNextPage;
        }
        aArena->Deallocate(aArena->pHead);
        aArena->pHead = pNextPage;
    }

    aArena->pCurr = nullptr;
    aArena->pCurrAddPos = nullptr;
    aArena->pCurrHeadPos = nullptr;
    aArena->ppTail = pHead2;
    if (aArena->pAvail != nullptr)
    {
        BSTObjectArena_Page* pNext;
        do
        {
            pNext = aArena->pAvail->pNext;
            aArena->Deallocate(aArena->pAvail);
            aArena->pAvail = pNext;
        } while (aArena->pAvail != nullptr);
    }
    BSTObjectArenaScrapAllocBase_dtor(aArena);
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_dtor

// @f4 0x1403d48b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item cBuffer[64];
    Page* pNext;
};

struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64 {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        pHead = next;
    }

    ~BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64::~BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64() {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[64]) {
            PopFrontPage(cur, cur->pNext);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    while (pAvail != NULL) {
        Page* next = pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
        pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d49f0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    NiRefObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr cBuffer[32]; Page* pNext; };
struct BSTObjectArena {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; SmartPtr* pCurrAddPos; SmartPtr* pCurrHeadPos; uint32_t Size;
    void PopFront() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        pHead = next;
    }
    ~BSTObjectArena();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
BSTObjectArena::~BSTObjectArena() {
    while (Size != 0) { pCurrHeadPos->~SmartPtr(); ++pCurrHeadPos; if (pCurrHeadPos >= &pHead->cBuffer[32]) PopFront(); --Size; }
    while (pHead != NULL) { PopFront(); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    while (pAvail != NULL) { Page* next = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1403d4c50  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    NiRefObject ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item cBuffer[32];
    Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        pHead = next;
    }

    ~BSTObjectArena();
};

// Releases remaining handle-ref items and frees active and free-list pages.
// src: reasoned name
BSTObjectArena::~BSTObjectArena() {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[32]) {
            PopFrontPage(cur, cur->pNext);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    while (pAvail != NULL) {
        Page* next = pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
        pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x1403d4d90  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item cBuffer[64];
    Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        pHead = next;
    }

    ~BSTObjectArena();
};

// Releases queued 10-bit refcounted smart pointers and frees active and free-list pages.
// src: reasoned name
BSTObjectArena::~BSTObjectArena() {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[64]) {
            PopFrontPage(cur, cur->pNext);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    while (pAvail != NULL) {
        Page* next = pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
        pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_dtor

// @f4 0x1403d4f20  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle {
// BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle: clears a hash map. Every occupied entry is destroyed and unlinked, the entry
// block goes back to the pool, and the map is left empty.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct MapEntry
{
    void* key;
    void* value;
    MapEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle(MapEntry* a_entry, void** a_value);

struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    void* unk18;
    MapEntry* pTable;
};

void BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(BSTScatterTableBase* a_map)
{
    MapEntry* entry = a_map->pTable;
    if (entry) {
        unsigned int remaining = a_map->uiSize;
        while (remaining) {
            --remaining;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        MapEntry* block = a_map->pTable;
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        a_map->uiSize = 0;
        a_map->uiFree = 0;
        a_map->pTable = 0;
        a_map->uiLastFree = 0;
    } else {
        a_map->uiSize = 0;
        a_map->uiFree = 0;
        a_map->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403d4fe0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_NiNode_TESObjectREFR {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_NiNode_TESObjectREFR(BSTScatterTableBase* table)
{
    Entry* entry = table->pTable;
    if (entry) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
        return;
    }
    table->uiSize = 0;
    table->uiFree = 0;
    table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_NiNode_TESObjectREFR

// @f4 0x1403d5080  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BSTScatterTableBase* table)
{
    Entry* entry = table->pTable;
    if (entry) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
        return;
    }
    table->uiSize = 0;
    table->uiFree = 0;
    table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403d5120  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_NiNode {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct EntryValue
{
    void* resource;
};

struct BSTScatterTableEntry
{
    uint32_t Key;
    EntryValue Value;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    BSTScatterTableEntry* chainEnd;
    void* allocator;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode(const uint32_t* key, EntryValue* value);

void BSTScatterTableBase_dtor_BSPointerHandle_NiNode(ScatterTable* table)
{
    BSTScatterTableEntry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->pNext)
            {
                const uint32_t key = entry->Key;
                BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode(&key, &entry->Value);
                entry->pNext = 0;
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_NiNode

// @f4 0x1403d51f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_TESForm {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t field_04;
    uint64_t Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t field_10[0x10];
    BSTScatterTableEntry* pTable;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm(uint32_t* key, uint64_t* value);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);
void MemoryManager_UpdateInitState(void* heap, void* flag);

// Releases the owned pointer of every entry, frees the entry block and resets the table.
void BSTScatterTableBase_dtor_BSPointerHandle_TESForm(BSTScatterTableBase* table)
{
    BSTScatterTableEntry* entries = table->pTable;
    if (entries) {
        uint32_t remaining = table->uiSize;
        while (remaining != 0) {
            --remaining;
            if (entries->pNext) {
                uint32_t key = entries->Key;
                BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm(&key, &entries->Value);
                entries->pNext = 0;
            }
            ++entries;
        }
        void* block = table->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
    } else {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_TESForm

// @f4 0x1403d52c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

struct BSMultiBoundNode
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct NiPointer_BSMultiBoundNode
{
    BSMultiBoundNode* m_pObject;
};

struct BSTScatterTableEntry
{
    uint32_t Key;
    NiPointer_BSMultiBoundNode Value;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t allocationCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    BSTScatterTableEntry* chainEnd;
    void* allocator;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode(const uint32_t* key, NiPointer_BSMultiBoundNode* value);

void BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(ScatterTable* table)
{
    BSTScatterTableEntry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->pNext)
            {
                const uint32_t key = entry->Key;
                BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode(&key, &entry->Value);
                BSMultiBoundNode* resource = entry->Value.m_pObject;
                entry->pNext = 0;
                if (resource && _InterlockedDecrement(&resource->m_uiRefCount) == 0)
                    resource->DeleteThis();
            }
        }
        FreeAllocation(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->freeSlotHint = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->freeSlotHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode

// @f4 0x1403d5390  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSWaterCollisionManager {
struct BGSWaterUpdateI
{
    virtual void unk00(int flags) = 0;
    long uiRefCount;
};

struct BSTScatterTableEntry
{
    BGSWaterUpdateI* Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry* pTable;
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager(BSTScatterTableEntry* entry, BSTScatterTableEntry* context);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t*,void*,int);

void BSTScatterTableBase_dtor_BGSWaterCollisionManager(BSTScatterTableBase* table)
{
    BSTScatterTableEntry* entry = table->pTable;
    if (entry != 0) {
        uint32_t remaining = table->uiSize;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->pNext != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager(entry, entry);
                    BGSWaterUpdateI* object = entry->Item;
                    entry->pNext = 0;
                    if (object != 0 && _InterlockedDecrement(&object->uiRefCount) == 0)
                        object->unk00(1);
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = table->pTable;
        if ((*&MemoryManager_Instance_uiinitFence) != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (int*)(&MemoryManager_Instance_uiinitFence));
        MemoryManager_Deallocate((uint64_t*)(&MemoryManager_Instance_cbuffer), entry, false);
        table->uiSize = 0;
        table->uiFree = 0;
        table->pTable = 0;
        table->uiLastFree = 0;
    } else {
        table->uiSize = 0;
        table->uiFree = 0;
        table->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSWaterCollisionManager

// @f4 0x1403d5710  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESObjectCELL_63_dtor {
class TESObjectCELL;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory()
{
    UnregisterFormFactory(63);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_dtor

// @f4 0x1403d5840
namespace ns_CollectedObjectData_dtor {
struct Member40
{
	char data[0x40];
};

struct Member80
{
	char pScrapHeap[0x8];
};

struct CollectedObjectData
{
	char pad00[0x40];
	Member40 HavokArray;
	Member80 LeafAnimArray;
};
void BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(void* apThis);
void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(void* apThis);
void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(CollectedObjectData* apThis);

void CollectedObjectData_dtor(CollectedObjectData* apThis)
{
	BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(&apThis->LeafAnimArray);
	BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(&apThis->HavokArray);
	BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(apThis);
}
}   // namespace ns_CollectedObjectData_dtor

// @f4 0x1403d58e0  shared/tesforms/world/TESObjectCELL.cpp:9946
namespace ns_DecalApplier_dtor {
extern void* DecalApplier_vftable[];
extern void* BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable[];
void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void* apThis);

void DecalApplier_dtor(void** apThis)
{
	*apThis = DecalApplier_vftable;
	TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(apThis);
	*apThis = BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;
}
}   // namespace ns_DecalApplier_dtor

// @f4 0x1403d5920  shared/havok/ExteriorCellSingleton.h:31
namespace ns_ExteriorCellSingleton_dtor {
// src: modding community (NiRefObject: reference count at 0x08)
struct bhkWorldM
{
    virtual ~bhkWorldM();
    virtual void DeleteThis(); // slot 1

    volatile long m_uiRefCount; // 0x08
};

extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS; // the current instance

// src: reasoned
struct ExteriorCellSingleton
{
    void ExteriorCellSingleton_dtor();

    bhkWorldM* spExteriorWorld; // 0x00
};

// Drops the held reference and clears the current instance.
void ExteriorCellSingleton::ExteriorCellSingleton_dtor()
{
    bhkWorldM* o = spExteriorWorld;
    if (o && _InterlockedDecrement(&o->m_uiRefCount) == 0)
    {
        o->DeleteThis();
    }
    BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = NULL;
}
}   // namespace ns_ExteriorCellSingleton_dtor

// @f4 0x1403d5980
namespace ns_LOADED_CELL_DATA_dtor {
struct LOADED_CELL_DATA;
struct NiNode;
struct NiRefObject;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct BSPortalGraph;
struct QueuedFile;
struct Object10;
struct EntryQueue;
struct Entry;

struct LOADED_CELL_DATA
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x2f];
    unsigned char m38;
    uint8_t pad39[0x2f];
    unsigned char m68;
    uint8_t pad69[0x2f];
    unsigned char m98;
    uint8_t pad99[0x27];
    unsigned char mc0;
    uint8_t padc1[0x17];
    unsigned char md8;
    uint8_t padd9[0x17];
    void* AnimatedRefA_pBuffer;
    uint8_t padf8[0x8];
    int AnimatedRefA_iSize;
    uint8_t pad104[0x4];
    void* FlickeringLightA_pBuffer;
    uint8_t pad110[0x8];
    int FlickeringLightA_iSize;
    uint8_t pad11c[0x4];
    void* MovingRefs_pBuffer;
    uint8_t pad128[0x8];
    int MovingRefs_iSize;
    uint8_t pad134[0x4];
    void* DecalRefsA_pBuffer;
    uint8_t pad140[0x8];
    int DecalRefsA_iSize;
    uint8_t pad14c[0x4];
    void* SkyActorsA_pBuffer;
    uint8_t pad158[0x8];
    int SkyActorsA_iSize;
    uint8_t pad164[0x4];
    void* FlightAvoidAreasA_pBuffer;
    uint8_t pad170[0x8];
    int FlightAvoidAreasA_iSize;
    uint8_t pad17c[0xc];
    void* hCombinedGeometry_pEntry;
    QueuedFile* spCombinedGeometryTask_m_pObject;
    unsigned char m198;
    uint8_t pad199[0xf];
    unsigned char m1a8;
    uint8_t pad1a9[0xf];
    BSPortalGraph* spPortalGraph_m_pObject;
    Object7* spCell3D_m_pObject;
    Object6* spLightMarkerNode_m_pObject;
    Object5* spSoundMarkerNode_m_pObject;
    Object4* spMultiBoundNode_m_pObject;
    NiRefObject* spCombinedObjects_m_pObject;
    NiNode* spCombinedStaticCollision_m_pObject;
};

struct NiNode
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object4
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object5
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object6
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct Object7
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct BSPortalGraph
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct QueuedFile
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount;
};

struct Object10
{
    uint8_t pad0[0x980];
    uint8_t queues[0x78 * 0x18];
    uint8_t pad14c0[0xc0];
    uint32_t m1580;
};

extern "C" Object10* BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
void* BSSimpleList_dtor(void*);
extern "C" void BSResource_EntryQueue_Push_Data(EntryQueue*, Entry*);
void* BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(void*);
void* BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(void*);
void* BSTScatterTableBase_dtor_BSPointerHandle_NiNode(void*);
void BSTScatterTableBase_dtor_BSPointerHandle_TESForm(void*);
void* BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
unsigned char BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);

void LOADED_CELL_DATA_dtor(LOADED_CELL_DATA* apThis)
{
    if (apThis->spCombinedStaticCollision_m_pObject != 0)
    {
        NiNode* value = apThis->spCombinedStaticCollision_m_pObject;
        long c1 = _InterlockedDecrement((long*)&apThis->spCombinedStaticCollision_m_pObject->m_uiRefCount);
        if (c1 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apThis->spCombinedObjects_m_pObject != 0)
    {
        NiRefObject* value3 = apThis->spCombinedObjects_m_pObject;
        long c2 = _InterlockedDecrement((long*)&apThis->spCombinedObjects_m_pObject->m_uiRefCount);
        if (c2 == 0)
        {
            value3->DeleteThis();
        }
    }
    if (apThis->spMultiBoundNode_m_pObject != 0)
    {
        Object4* value5 = apThis->spMultiBoundNode_m_pObject;
        long c3 = _InterlockedDecrement((long*)&apThis->spMultiBoundNode_m_pObject->m_uiRefCount);
        if (c3 == 0)
        {
            value5->DeleteThis();
        }
    }
    if (apThis->spSoundMarkerNode_m_pObject != 0)
    {
        Object5* value7 = apThis->spSoundMarkerNode_m_pObject;
        long c4 = _InterlockedDecrement((long*)&apThis->spSoundMarkerNode_m_pObject->m_uiRefCount);
        if (c4 == 0)
        {
            value7->DeleteThis();
        }
    }
    if (apThis->spLightMarkerNode_m_pObject != 0)
    {
        Object6* value9 = apThis->spLightMarkerNode_m_pObject;
        long c5 = _InterlockedDecrement((long*)&apThis->spLightMarkerNode_m_pObject->m_uiRefCount);
        if (c5 == 0)
        {
            value9->DeleteThis();
        }
    }
    if (apThis->spCell3D_m_pObject != 0)
    {
        Object7* value11 = apThis->spCell3D_m_pObject;
        long c6 = _InterlockedDecrement((long*)&apThis->spCell3D_m_pObject->m_uiRefCount);
        if (c6 == 0)
        {
            value11->DeleteThis();
        }
    }
    if (apThis->spPortalGraph_m_pObject != 0)
    {
        BSPortalGraph* value13 = apThis->spPortalGraph_m_pObject;
        long c7 = _InterlockedDecrement((long*)&apThis->spPortalGraph_m_pObject->m_uiRefCount);
        if (c7 == 0)
        {
            value13->DeleteThis();
        }
    }
    BSSimpleList_dtor(&apThis->m1a8);
    BSSimpleList_dtor(&apThis->m198);
    if (apThis->spCombinedGeometryTask_m_pObject != 0)
    {
        QueuedFile* value17 = apThis->spCombinedGeometryTask_m_pObject;
        long c8 = _InterlockedDecrement((long*)&apThis->spCombinedGeometryTask_m_pObject->iRefCount);
        if (c8 == 0)
        {
            value17->vf0(1);
        }
    }
    void* value23 = apThis->hCombinedGeometry_pEntry;
    if (apThis->hCombinedGeometry_pEntry != 0)
    {
        void* value19 = apThis->hCombinedGeometry_pEntry;
        Object10* value20 = BSTSingletonSDMBase_pinstanceS_EntryDB_BGSCombinedCellGeometryDB;
        unsigned char result11 = BSResource_EntryDBBaseUtil_ReleaseEntryAction(apThis->hCombinedGeometry_pEntry);
        if (result11 != 0)
        {
            const uint32_t& q = value20->m1580 + 0x7f;
            uint32_t index = q & 0x7f;
            EntryQueue* queue = (EntryQueue*)((uint8_t*)value20 + (uint64_t)index * 3 * 8 + 0x980);
            BSResource_EntryQueue_Push_Data(queue, (Entry*)value19);
        }
        value23 = value19;
    }
    if (apThis->FlightAvoidAreasA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->FlightAvoidAreasA_pBuffer);
        apThis->FlightAvoidAreasA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->FlightAvoidAreasA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->FlightAvoidAreasA_pBuffer);
    if (apThis->SkyActorsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->SkyActorsA_pBuffer);
        apThis->SkyActorsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->SkyActorsA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->SkyActorsA_pBuffer);
    if (apThis->DecalRefsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->DecalRefsA_pBuffer);
        apThis->DecalRefsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->DecalRefsA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->DecalRefsA_pBuffer);
    if (apThis->MovingRefs_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->MovingRefs_pBuffer);
        apThis->MovingRefs_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->MovingRefs_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->MovingRefs_pBuffer);
    if (apThis->FlickeringLightA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->FlickeringLightA_pBuffer);
        apThis->FlickeringLightA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->FlickeringLightA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->FlickeringLightA_pBuffer);
    if (apThis->AnimatedRefA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->AnimatedRefA_pBuffer);
        apThis->AnimatedRefA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->AnimatedRefA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->AnimatedRefA_pBuffer);
    BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(&apThis->md8);
    BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_dtor(&apThis->mc0);
    BSTScatterTableBase_dtor_BSMultiBoundNode_BSPointerHandle(&apThis->m98);
    BSTScatterTableBase_dtor_BSPointerHandle_BSMultiBoundNode(&apThis->m68);
    BSTScatterTableBase_dtor_BSPointerHandle_NiNode(&apThis->m38);
    BSTScatterTableBase_dtor_BSPointerHandle_TESForm(&apThis->m8);
}
}   // namespace ns_LOADED_CELL_DATA_dtor

// @f4 0x1403d5c40  shared/pathfinding/navmesh/NavMeshArray.h:179
namespace ns_NavMeshArray_dtor {
void BSTArray_dtor_BSTSmartPointer_NavMesh(void*);
void NavMeshArray_ClearAllMeshes(void*);

void NavMeshArray_dtor(void* apArg1)
{
    NavMeshArray_ClearAllMeshes(apArg1);
    BSTArray_dtor_BSTSmartPointer_NavMesh(apArg1);
}
}   // namespace ns_NavMeshArray_dtor

// @f4 0x1403d5c80  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_FOCollisionListener {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_FOCollisionListener()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x28);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_FOCollisionListener

// @f4 0x1403d5cb0  bshavok/bhkWorld.h:334
namespace ns_bhkWorld_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* bhkWorld_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_bhkWorld_operator_new

// @f4 0x1403d5d10  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_FOCollisionListener {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void blockAlloc();
    virtual void blockFree(void* object, unsigned int size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* unknown058;
};

void hkSignal2_MemberSlot_operator_delete_FOCollisionListener(void* p)
{
    if (p == NULL)
        return;
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    unsigned int size = 0x28;
    void* target = p;
    threadData->unknown058->blockFree(target, size);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_FOCollisionListener

// @f4 0x1403d5d50  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpEventHandlerInput {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_Slot_operator_delete_hknpEventHandlerInput(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpEventHandlerInput

// @f4 0x1403d5d90  Havok/common/base/types/hkSignalSlots.h:39
namespace ns_hkSlot_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);


extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)


// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSlot_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSlot_operator_delete

// @f4 0x1403d5e20  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_AutoWater {
// A counted pointer.  src: modding community (BSTSmartPointer)
struct BSTSmartPointer_BGSWaterCollisionManager_AutoWater {
    RefObject* pPtr;

    BSTSmartPointer_BGSWaterCollisionManager_AutoWater* BSTSmartPointer_operator_assign_AutoWater(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
BSTSmartPointer_BGSWaterCollisionManager_AutoWater* BSTSmartPointer_BGSWaterCollisionManager_AutoWater::BSTSmartPointer_operator_assign_AutoWater(RefObject* apRhs)
{
    RefObject* ptmp = pPtr;
    if (apRhs != ptmp) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        pPtr = apRhs;
        if (ptmp && _InterlockedDecrement(&ptmp->refCount) == 0)
            delete ptmp;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_AutoWater

// @f4 0x1403d5e60  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_TESObjectCELL {
struct BSPrecomputedVisibility_CellVisibilityData {
    uint32_t uiRefCount;
};

struct BSTSmartPointer_BSPrecomputedVisibility_CellVisibilityData {
    BSPrecomputedVisibility_CellVisibilityData* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSPrecomputedVisibility_CellVisibilityData_dtor(BSPrecomputedVisibility_CellVisibilityData* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
BSTSmartPointer_BSPrecomputedVisibility_CellVisibilityData* BSTSmartPointer_operator_assign_TESObjectCELL(BSTSmartPointer_BSPrecomputedVisibility_CellVisibilityData* handle, BSTSmartPointer_BSPrecomputedVisibility_CellVisibilityData* aRhs)
{
    BSPrecomputedVisibility_CellVisibilityData* incoming = aRhs->pPtr;
    BSPrecomputedVisibility_CellVisibilityData* previous = handle->pPtr;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->uiRefCount));
        handle->pPtr = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->uiRefCount)) == 0) {
            BSPrecomputedVisibility_CellVisibilityData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TESObjectCELL

// @f4 0x1403d5ee0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSMultiBoundNode_operator_assign_TESObjectCELL {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSMultiBoundNode_operator_assign_TESObjectCELL(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSMultiBoundNode_operator_assign_TESObjectCELL

// @f4 0x1403d5f20  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSPortalGraph_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct NiPointer_BSPortalGraph {
    NiRefObject* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
NiPointer_BSPortalGraph* NiPointer_BSPortalGraph_operator_assign(NiPointer_BSPortalGraph* self, NiRefObject* apObject)
{
    NiRefObject* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSPortalGraph_operator_assign

// @f4 0x1403d5f70  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_BSPrecomputedVisibility {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R> class BSTSmartPointer {
public:
    T* pObject;
};

namespace BSPrecomputedVisibility {
    class CellVisibilityData;
    namespace BSVisDB {
        struct DBTraits {};
    }
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint32_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        RHandleType& operator=(T* apRhs);
    };
}

typedef BSResource::EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> VisDB;
typedef BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData, BSTSmartPointerIntrusiveRefCount>, BSResource::EntryDBTraits<BSPrecomputedVisibility::BSVisDB::DBTraits, VisDB>::CArgs> VisEntry;

namespace BSResource {
    template <> class EntryDB<BSPrecomputedVisibility::BSVisDB::DBTraits> {
    public:
        uint8_t unk000[0x2700];
        EntryBucketQueue<VisEntry, 32> ReleaseQueue;
    };
}

extern "C" VisDB* BSTSingletonSDMBase_pinstanceS_BSVisDB;

// src: PC_PDB_2019 0x1403d5f70
template <>
BSResource::RHandleType<VisEntry, VisDB>& BSResource::RHandleType<VisEntry, VisDB>::operator=(VisEntry* apRhs) {
    VisEntry* pOld = pEntry;
    if (apRhs != pOld) {
        pEntry = apRhs;
        if (pOld) {
            VisDB* pDB = BSTSingletonSDMBase_pinstanceS_BSVisDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pOld))
                pDB->ReleaseQueue.Push(pOld);
        }
    }
    return *this;
}
}   // namespace ns_BSResource_RHandleType_operator_assign_BSPrecomputedVisibility

// @f4 0x1403d5ff0  bsmain/Setting.h:1058
struct FloatHolder {
    void* unk00;
    float value;
};

void SettingHandlerMap_SettingUpdated(FloatHolder* self);

FloatHolder* SettingT_GameSettingCollection_operator_assign_float(FloatHolder* self, float afValue)
{
    self->value = afValue;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}

// @f4 0x1403d6090  bshavok/bhkAutoWorldMark.h:85
namespace ns_bhkAutoWorldMark_operator_assign {
struct bhkAutoWorldMark;
struct Arg1;

struct bhkAutoWorldMark
{
	unsigned __int64 pWorld;
	unsigned int eMark;
};

struct Arg1
{
	unsigned __int64 pWorld;
	unsigned int eMark;
};

void hknpBSWorld_unmarkForRead(unsigned __int64);
void hknpBSWorld_unmarkForWrite(unsigned __int64);

bhkAutoWorldMark* bhkAutoWorldMark_operator_assign(bhkAutoWorldMark* apThis, Arg1* aRhs)
{
	unsigned __int64 v0 = apThis->pWorld;
	if (v0 != aRhs->pWorld)
	{
	if (v0)
	{
	if (!apThis->eMark)
	{
	hknpBSWorld_unmarkForRead(v0);
	}
	else
	{
	hknpBSWorld_unmarkForWrite(v0);
	}
	apThis->pWorld = 0;
	apThis->eMark = 2;
	}
	apThis->pWorld = aRhs->pWorld;
	apThis->eMark = aRhs->eMark;
	aRhs->pWorld = 0;
	aRhs->eMark = 2;
	}
	return apThis;
}
}   // namespace ns_bhkAutoWorldMark_operator_assign

// @f4 0x1403d67f0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSLightingTemplate_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSLightingTemplate.
BGSLightingTemplate* TESForm_DefaultFormIDResolver_BGSLightingTemplate_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSLightingTemplate*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSLightingTemplate_operator_call

// @f4 0x1403d6820  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call {
struct BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target;
void BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target* target, uint8_t value);

// Reasoned: applies the referenced byte value to the target; continues.
struct BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Functor
{
    int32_t BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call(BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target** target);

    const uint8_t* value; // 0x00
};

int32_t BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Functor::BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call(BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call_Target** akKey)
{
    BGSWaterCollisionManager_BGSWaterUpdateI_SetDisabled(*akKey, *value);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_2057632d_operator_call

// @f4 0x1403d6840  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_27a055d1_operator_call {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_RemoveReference(unsigned __int64, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_27a055d1_operator_call(void*, Arg1* akKey)
{
	unsigned __int64 v0 = akKey->u0;
	unsigned __int64 instance = BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
	BGSObjectVisibilityManager_RemoveReference(instance, v0);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_27a055d1_operator_call

// @f4 0x1403d6870  bscore/bstset.h:155
uint64_t TESObjectCELL_AddReference_TESObjectCELL_Reference(uint64_t, uint64_t, uint32_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_2f03e60b_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(akKey);
    if (value1 == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xb8);
    if (value2 == 0) {
        return BSContainer::Continue;
    }
    TESObjectCELL_AddReference_TESObjectCELL_Reference(value2, value1, 0);
    return BSContainer::Continue;
}

// @f4 0x1403d68a0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b592087f_operator_call {
uint64_t BSTObjectArena_Reserve_TESObjectREFR_64(uint64_t);
struct InterlockedWord4At28 {
    uint8_t precedingFields[40];
    volatile long value;
};

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_b592087f_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(akKey);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    const uint64_t callResult151 = BSTObjectArena_Reserve_TESObjectREFR_64(value121);
    if (!(callResult151 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult151) = value91;
        if (!(value91 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At28*>(value91)->value);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b592087f_operator_call

// @f4 0x1403d68e0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_bb39035f_operator_call {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
void BGSObjectVisibilityManager_AddReference(unsigned __int64, unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_bb39035f_operator_call(void*, Arg1* akKey)
{
	unsigned __int64 v0 = akKey->u0;
	unsigned __int64 instance = BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
	BGSObjectVisibilityManager_AddReference(instance, v0);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_bb39035f_operator_call

// @f4 0x1403d6910  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_e6907606_operator_call {
uint64_t TESForm_InitItem(uint64_t);

uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_e6907606_operator_call(uint64_t self, uint64_t akKey)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(akKey);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    if ((static_cast<uint8_t>((value2 >> 3)) & 1) != 0) {
        return BSContainer::Continue;
    }
    TESForm_InitItem(value1);
    *reinterpret_cast<uint32_t*>(value1 + 0x10) = (*reinterpret_cast<const uint32_t*>(value1 + 0x10) & 0xffdfffffu);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_e6907606_operator_call

// @f4 0x1403d6c50  shared/tesforms/world/TESObjectCELL.cpp:6028
namespace ns_PickRandomTeleportDoorInSpaceFunctor_operator_call {
struct TESObjectDOOR {
    void* vtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct TESObjectREFR {
    void* vtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    volatile long m_uiRefCount;
    uint32_t unk2c;
    void* unk30[22];
    TESObjectDOOR* data_pObjectReference;

    bool GetFlag5() const { return ((iFormFlags >> 5) & 1) != 0; }
    bool GetFlag11() const { return ((iFormFlags >> 11) & 1) != 0; }
    bool GetFlag23() const { return ((iFormFlags >> 23) & 1) != 0; }
};

struct Context {
    void* pTargetSpace;
    void* DoorA;
};

bool TESObjectDOOR_IsRandomDoor(TESObjectDOOR* form);
bool TESObjectDOOR_RandomlyTeleportsTo(TESObjectDOOR* form, void* arg);
void* TESObjectREFR_GetTeleport(TESObjectREFR* obj);
void BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR(void* list, TESObjectREFR** obj);

int PickRandomTeleportDoorInSpaceFunctor_operator_call(Context* ctx, TESObjectREFR** item)
{
    TESObjectREFR* obj = *item;
    if (obj) {
        if (obj->data_pObjectReference->cFormType == DOOR_ID &&
            !obj->GetFlag5() &&
            !obj->GetFlag11() &&
            !obj->GetFlag23())
        {
            TESObjectDOOR* pdoor = obj->data_pObjectReference;
            if (pdoor &&
                TESObjectDOOR_IsRandomDoor(pdoor) &&
                TESObjectDOOR_RandomlyTeleportsTo(pdoor, ctx->pTargetSpace) &&
                !TESObjectREFR_GetTeleport(*item))
            {
                TESObjectREFR* raw = *item;
                if (raw) {
                    _InterlockedIncrement(&raw->m_uiRefCount);
                }
                TESObjectREFR* p = raw;
                BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add_NiPointer_TESObjectREFR(ctx->DoorA, &p);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_PickRandomTeleportDoorInSpaceFunctor_operator_call

// @f4 0x1403d6d10  shared/tesforms/world/TESObjectCELL.cpp:12774
namespace ns_TestRefs_operator_call {
struct Ref;
struct Cell;

struct VTable {
    uint64_t pad[0x460 / 8];
    Cell* (*getCell)(Ref*);
};

struct Ref {
    VTable* vt;
    uint8_t pad8[0xc8];
    float x;
    float y;
    float z;
};

struct Cell {
    VTable* vt;
    uint8_t pad8[0xa8];
    float x;
    float y;
    float z;
};

struct TestData {
    int64_t a;
    uint64_t b;
    uint8_t result;
};

extern "C" bool TESObjectCELL_RenderTestPos(int64_t a, uint64_t b, uint64_t c);

struct TestRef {
    int64_t pCell;
    uint64_t pTestData;
    uint8_t bSuccess;

    uint64_t operator()(Ref*& aspRef) const;
};

uint64_t TestRef::operator()(Ref*& aspRef) const
{
    float testpos[3];
    Ref* __restrict ref = aspRef;
    if (nullptr != ref)
    {
        testpos[0] = (&ref->x)[0];
        *(1 + testpos) = (&ref->y)[0];
        *(2 + testpos) = (&ref->z)[0];
        Cell* __restrict cell = (&ref->vt)[0]->getCell(ref);
        if (cell != 0)
        {
            cell = (&aspRef->vt)[0]->getCell(aspRef);
            testpos[0] = (&cell->x)[0];
            testpos[1] = (&cell->y)[0];
            *(2 + testpos) = (&cell->z)[0];
        }
        if (!TESObjectCELL_RenderTestPos(pCell, (uint64_t)testpos, pTestData))
        {
            const_cast<uint8_t&>(bSuccess) = 0;
        }
    }
    return 1u;
}
}   // namespace ns_TestRefs_operator_call

// @f4 0x1403d6f80
namespace ns_BSTEventSink_TESCellReadyToApplyDecalsEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESCellReadyToApplyDecalsEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;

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
}   // namespace ns_BSTEventSink_TESCellReadyToApplyDecalsEvent_scalar_deleting_dtor

// @f4 0x1403d6fd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSMultiBoundNode*, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Key;
    uint32_t Value;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403d7020
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr::BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiNode_TESObjectREFR

// @f4 0x1403d7070
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr::BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkPhysicsSystem_BSTScatterTableDefaultKVStorage

// @f4 0x1403d70c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, NiNode*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_NiNode

// @f4 0x1403d7110
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, TESForm*>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_TESForm

// @f4 0x1403d7160
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSMultiBoundNode {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSMultiBoundNode(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_NiPointer_BSMultiBoundNode

// @f4 0x1403d71d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Holder of one counted reference and a second pointer that is cleared on destruction.
struct BSTScatterTableEntry {
    RefCountedObject* Item;
    void* pNext;

    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager(uint32_t flags);
};

// Scalar deleting destructor: clears the second pointer, drops the reference and frees the block when asked.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager(uint32_t flags)
{
    pNext = 0;
    RefCountedObject* current = Item;
    if (current && _InterlockedDecrement(&current->refCount) == 0)
        delete current;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSWaterCollisionManager

// @f4 0x1403d7250
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_BSTTuple_scalar_deleting_dtor_bhkNPCollisionObjectBase {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
#endif

NiRefObject** BSTTuple_scalar_deleting_dtor_bhkNPCollisionObjectBase(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_bhkNPCollisionObjectBase
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d72c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectCELL_63_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectCELL;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectCELL, 63>* ConcreteFormFactory_TESObjectCELL_63_scalar_deleting_dtor(ConcreteFormFactory<TESObjectCELL, 63>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectCELL, 63>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403d7330
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_FOCollisionListener {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfFOCollisionListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfFOCollisionListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_FOCollisionListener

// @f4 0x1403d7370
namespace ns_NiPointer_Actor_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct Actor {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_Actor {
    Actor* m_pObject;
};

extern "C" NiPointer_Actor* NiPointer_Actor_scalar_deleting_dtor(NiPointer_Actor* self, int flags)
{
    Actor* obj = self->m_pObject;
    if (obj != nullptr) {
        Actor* base = reinterpret_cast<Actor*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_NiPointer_Actor_scalar_deleting_dtor

// @f4 0x1403d73f0
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSLeafAnimNode_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
#endif

NiRefObject** NiPointer_BSLeafAnimNode_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSLeafAnimNode_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d7460
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_CELLJobs_AnimatedRefJobData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
#endif

NiRefObject** CELLJobs_AnimatedRefJobData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CELLJobs_AnimatedRefJobData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x1403d74d0
namespace ns_BGSTerrainVisibilityData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSTerrainVisibilityData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTerrainVisibilityData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSTerrainVisibilityData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTerrainVisibilityData_scalar_deleting_dtor

// @f4 0x1403d7530
namespace ns_CollectedObjectData_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Object made of three parts: a base block, a member at 0x40 and a member at 0x80.
struct CollectedObjectData
{
    uint8_t TriArray[0x40];
    uint8_t HavokArray[0x40];  // 0x40
    uint8_t LeafAnimArray[0x40];    // 0x80
};

void BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(void* tail);
void BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(void* middle);
void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(CollectedObjectData* object);

// Deleting destructor: destroys the members in reverse order, then the base, and frees the object when asked to.
CollectedObjectData* CollectedObjectData_scalar_deleting_dtor(CollectedObjectData* object, uint32_t flags)
{
    BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(object->LeafAnimArray);
    BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(object->HavokArray);
    BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(object);
    if (flags & 1)
        GameHeapFree(object);
    return object;
}
}   // namespace ns_CollectedObjectData_scalar_deleting_dtor

// @f4 0x1403d75a0
namespace ns_CollectedObjectEntry_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CollectedObjectEntry_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CollectedObjectEntry_scalar_deleting_dtor

// @f4 0x1403d75f0
namespace ns_DecalApplier_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DecalApplier_vftable[];
    extern char BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct DecalApplier_scalar_deleting_dtor {
    void* vptr;

    DecalApplier_scalar_deleting_dtor(int flag);
};

DecalApplier_scalar_deleting_dtor::DecalApplier_scalar_deleting_dtor(int flag)
{
    vptr = DecalApplier_vftable;
    TESObjectREFR_Events_UnregisterForCellReadyToApplyDecals(this);
    vptr = BSTEventSink_TESCellReadyToApplyDecalsEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_DecalApplier_scalar_deleting_dtor

// @f4 0x1403d7660
namespace ns_EXTERIOR_DATA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void EXTERIOR_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* EXTERIOR_DATA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    EXTERIOR_DATA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_EXTERIOR_DATA_scalar_deleting_dtor

// @f4 0x1403d76c0
namespace ns_ExteriorCellSingleton_scalar_deleting_dtor {
struct ExteriorCellSingleton;
struct bhkWorldM;

struct ExteriorCellSingleton
{
    bhkWorldM* spExteriorWorld; // +0x0
};

struct bhkWorldM
{
    virtual void vf0();
    virtual void DeleteThis(int);
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExteriorCellSingleton_scalar_deleting_dtor(ExteriorCellSingleton* apArg1, int apArg2)
{
    if (apArg1->spExteriorWorld != 0)
    {
        bhkWorldM* value = apArg1->spExteriorWorld;
        if (_InterlockedDecrement((long*)&apArg1->spExteriorWorld->m_uiRefCount) == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    BSTSingletonExplicit_ExteriorCellSingleton_QinstancePtr_pInstanceS = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExteriorCellSingleton_scalar_deleting_dtor

// @f4 0x1403d7730
namespace ns_TESObjectCELL_IDecalRefFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESObjectCELL_IDecalRefFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESObjectCELL_IDecalRefFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESObjectCELL_IDecalRefFunctor_vftable;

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
}   // namespace ns_TESObjectCELL_IDecalRefFunctor_scalar_deleting_dtor

// @f4 0x1403d7780
namespace ns_LOADED_CELL_DATA_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void LOADED_CELL_DATA_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* LOADED_CELL_DATA_scalar_deleting_dtor(void* object, uint32_t flags)
{
    LOADED_CELL_DATA_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_LOADED_CELL_DATA_scalar_deleting_dtor

// @f4 0x1403d77e0
namespace ns_NavMeshArray_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_dtor_BSTSmartPointer_NavMesh(void*);
void NavMeshArray_ClearAllMeshes(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshArray_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshArray_ClearAllMeshes(apArg1, apArg2);
    BSTArray_dtor_BSTSmartPointer_NavMesh(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_NavMeshArray_scalar_deleting_dtor

// @f4 0x1403d7840
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpEventHandlerInput {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkMemoryAllocator
{
    virtual void Destroy();
    virtual void* Allocate(int32_t size);
    virtual void blockFree(void* address, int32_t size);
};

struct HavokThreadMemory
{
    hkMemoryAllocator* GetHeap() const
    {
        const size_t heapOffset = 0x58;
        return *reinterpret_cast<hkMemoryAllocator* const*>(
            this + heapOffset);
    }
};

struct HavokSlot
{
    const void* const* vtable;
    void* m_next;
    void* m_object;
};

extern const void* const hkSlot_vftable[];
extern unsigned long hkMemoryRouter_s_memoryRouter;

HavokSlot* hkSignal2_Slot_scalar_deleting_dtor_hknpEventHandlerInput(HavokSlot* slot, uint32_t deletionFlags)
{
    slot->vtable = hkSlot_vftable;
    if (deletionFlags & 1)
    {
        HavokThreadMemory* memory = static_cast<HavokThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        memory->GetHeap()->blockFree(slot, sizeof(HavokSlot));
    }
    return slot;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpEventHandlerInput

// @f4 0x1403d7880
namespace ns_TESObjectCELL_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectCELL_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectCELL_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectCELL_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectCELL_scalar_deleting_dtor

// @f4 0x1403d78e0
namespace ns_hkSlot_scalar_deleting_dtor {
extern uint8_t hkSlot_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSlot_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkSlot_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    (*(hkMemoryAllocator **)(value1 + 0x58))->blockFree((void *)argument1, 0x18);
  }
  return argument1;
}
}   // namespace ns_hkSlot_scalar_deleting_dtor

// @f4 0x1403d7990  shared/tesforms/world/TESObjectCELL.h:1282
namespace ns_TESObjectCELL_ActorNode {
struct TESObjectCELL;

struct NiNode
{
    uint8_t unknown000[0x128];
    TESObjectCELL** m_kChildren_m_pBase;
    uint8_t unknown130[2];
    uint16_t m_kChildren_m_usSize;
};

struct LOADED_CELL_DATA
{
    uint8_t unknown000[0x1c0];
    NiNode* spCell3D;
};

struct TESObjectCELL
{
    uint8_t unknown000[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    TESObjectCELL* ActorNode();
};

TESObjectCELL* TESObjectCELL::ActorNode()
{
    LOADED_CELL_DATA* inner = pLoadedData;
    TESObjectCELL* result = nullptr;
    if (inner != nullptr && inner->spCell3D != nullptr)
    {
        NiNode* entry = inner->spCell3D;
        if (0 < entry->m_kChildren_m_usSize)
            result = entry->m_kChildren_m_pBase[0];
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ActorNode

// @f4 0x1403d79d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add {
struct ArrayItem;
struct ScrapAllocatorVTable;

struct ScrapArray
{
    void* scratchHeap;
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

extern const ScrapAllocatorVTable BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct ArrayGrowth
{
    const ScrapAllocatorVTable* vtable;
    ScrapArray* array;

    explicit ArrayGrowth(ScrapArray* owner) : vtable(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), array(owner) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayGrowth* allocator, uint32_t capacity, uint32_t elementSize);

uint32_t BSTArray_Actor_BSScrapArrayAllocator_Add(ScrapArray* array, ArrayItem* const& aValue)
{
    ArrayGrowth allocator(array);
    const uint32_t iindex = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity, sizeof(ArrayItem*));
    if (iindex != uint32_t(-1))
    {
        new (array->entries + iindex) ArrayItem*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Add

// @f4 0x1403d7a30  bscore/BSTArray.inl:602
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Add {
struct Object;
struct AnimatedRefJobData;
struct CELLJobs_AnimatedRefJobData;
struct NiAVObject;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct AnimatedRefJobData
{
	NiAVObject* sp3D;
	unsigned int hRef;
	float fTime;
	unsigned int uiFlags;
	unsigned char bAllowTransformUpdates;
};

struct CELLJobs_AnimatedRefJobData
{
	NiAVObject* sp3D;
	unsigned int hRef;
	float fTime;
	unsigned int uiFlags;
	unsigned char bAllowTransformUpdates;
	char pad15[0x3];
};

struct NiAVObject
{
	char pad00[0x8];
	volatile long m_uiRefCount;
};

unsigned int BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Add(Object* apThis, AnimatedRefJobData* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)iindex;
	CELLJobs_AnimatedRefJobData* ploc = (CELLJobs_AnimatedRefJobData*)&((CELLJobs_AnimatedRefJobData*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (ploc)
	{
	ploc->sp3D = amValue->sp3D;
	NiAVObject* v3 = amValue->sp3D;
	if (v3)
	{
	_InterlockedIncrement(&v3->m_uiRefCount);
	}
	ploc->sp3D = v3;
	ploc->hRef = amValue->hRef;
	ploc->fTime = amValue->fTime;
	ploc->uiFlags = amValue->uiFlags;
	ploc->bAllowTransformUpdates = (unsigned char)amValue->bAllowTransformUpdates;
	}
	return v1;
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Add

// @f4 0x1403d7ac0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_TESObjectCELL {
// `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData {
    TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(const TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::Add(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData));
    new (&static_cast<TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData*>(data)[index]) TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData(amValue);
    return index;
}
}   // namespace ns_BSTArray_Add_TESObjectCELL

// @f4 0x1403d7b20  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSPointerHandle_TESObjectCELL {
// Scrap heap allocator block.  src: RTTI (vtable name of the scrap allocator functor)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* allocator;
    void* dataBlock;
    uint32_t blockCapacity;
    uint32_t pad;

    uint32_t* data() { return static_cast<uint32_t*>(dataBlock); }
    uint32_t getCapacity() { return blockCapacity; }
};

// 32-bit value array using the scrap allocator.  src: reasoned name (field offsets from the target)
class ScrapU32Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t* value);
};

// Append a value, growing the backing block through the scrap allocator.
uint32_t ScrapU32Array::BSTArray_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator(uint32_t* amValue) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(functor, getCapacity(), 4);
    uint32_t* dst = data() + iindex;
    if (dst != nullptr)
        *dst = *amValue;
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_TESObjectCELL

// @f4 0x1403d7b80  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add {


// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiNodeNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const NiPointer<NiNode>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiNodeNiPtrArray::Add(const NiPointer<NiNode>& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiNode>));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiNode>*>(data)[iindex]) NiPointer<NiNode>(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Add

// @f4 0x1403d7bf0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add {
// A reference-counted engine object stored by pointer.  Only the reference
// count is touched here; it sits at 0x28 in the engine's layout.
struct RefObject {
    void* vtable;              // 0x00
    uint8_t unk08[0x20];       // 0x08
    long refCount;             // 0x28
};

// An engine array of RefObject pointers: the heap allocator first, then the
// element count.  src: reasoned from the shared BSTArray base types.
class RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Appends a reference and takes its own reference on it, returning the new
// element's index (or -1).  src: reasoned name
uint32_t BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add(RefArray* array, RefObject* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefObject*));
    if (index != static_cast<uint32_t>(-1)) {
        RefObject** slot = reinterpret_cast<RefObject**>(array->data) + index;
        if (slot) {
            *slot = aValue;
            RefObject* object = aValue;
            if (object) {
                _InterlockedIncrement(&object->refCount);
            }
            *slot = object;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Add

// @f4 0x1403d7c60  bscore/BSTArray.inl:584
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_TESObjectCELL {
// NiPoint3
struct NiPoint3 {
    NiPoint3(const NiPoint3& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const NiPoint3& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t NiPoint3ArrayScrap::Add(const NiPoint3& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPoint3));
    if (iindex != (uint32_t)-1) {
        new (&static_cast<NiPoint3*>(data)[iindex]) NiPoint3(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_TESObjectCELL

// @f4 0x1403d7ce0  bscore/BSTObjectArena.h:176
void** BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}

// @f4 0x1403d7d10  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Add {
void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Add(PointerBlockPool* pool, void* const* arElem)
{
    void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(pool);
    if (slot)
        *slot = *arElem;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Add

// @f4 0x1403d7d40  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long m_uiRefCount;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x38];
    uint32_t Size;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve_NiPointer_TESObjectREFR();

uint32_t BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add(BSTObjectArena* object, RefCounted** arElem)
{
    Wrapper* wrapper = BSTObjectArena_Reserve_NiPointer_TESObjectREFR();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *arElem;
        RefCounted* value = *arElem;
        if (value != NULL)
            _InterlockedIncrement(&value->m_uiRefCount);
        wrapper->unknown000 = value;
    }
    return object->Size - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x1403d7d80  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Add {
struct RefCounted
{
    uint8_t unknown000[0x28];
    long m_uiRefCount;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x38];
    uint32_t Size;
};

struct Wrapper
{
    RefCounted* unknown000;
};

Wrapper* BSTObjectArena_Reserve_TESObjectREFR_64();

uint32_t BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Add(BSTObjectArena* object, RefCounted** arElem)
{
    Wrapper* wrapper = BSTObjectArena_Reserve_TESObjectREFR_64();
    if (wrapper != NULL)
    {
        wrapper->unknown000 = *arElem;
        RefCounted* value = *arElem;
        if (value != NULL)
            _InterlockedIncrement(&value->m_uiRefCount);
        wrapper->unknown000 = value;
    }
    return object->Size - 1;
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Add

// @f4 0x1403d7df0  bscore/bstlist.inl:311
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_AddBack {
// Node of a BSTList; the list head is a sentinel of the same type. // src: PDB 1.10.155
struct BSTListNode
{
    BSTListNode* pNext;
    BSTListNode* pPrev;
};

// Intrusive list storing NiPointer<TESObjectREFR> values. // src: PDB 1.10.155
struct BSTList
{
    BSTListNode* pList;
};

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateList // src: PDB 1.10.155
extern bool BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList(BSTList* self);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::CreateNode // src: PDB 1.10.155
extern BSTListNode* BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode(BSTList* self, const void* aValue);

// BSTList<NiPointer<TESObjectREFR>,BSTListScrapAllocator>::AddBack // src: PDB 1.10.155
bool BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_AddBack(BSTList* self, const void* aValue)
{
    if (self->pList != nullptr || BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList(self))
    {
        BSTListNode* pnewNode = BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode(self, aValue);
        if (pnewNode != nullptr)
        {
            pnewNode->pNext = self->pList;
            pnewNode->pPrev = self->pList->pPrev;
            self->pList->pPrev->pNext = pnewNode;
            self->pList->pPrev = pnewNode;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_AddBack

// @f4 0x1403d7eb0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr {
    explicit BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr(void* const& value)
    {
        void* copy = value;
        m_pkNext = NULL;
        m_item = copy;
    }

    void* m_item;               // 00
    BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr* m_pkNext;  // 08

    void BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail(void* const& value, BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `item` in the empty head, or append a node (from `createNode` when given).
void BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr::BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail(void* const& item, BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr* (*apAllocateFn)(void* item, void* apArg), void* apArg)
{
    if (item == NULL)
    {
        return;
    }
    BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr* pkCur = this;
    while (pkCur->m_pkNext != NULL)
    {
        pkCur = pkCur->m_pkNext;
    }
    if (pkCur->m_item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            pkCur->m_pkNext = apAllocateFn(item, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr), 0, false);
        pkCur->m_pkNext = memory ? new (memory) BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_ptr(item) : NULL;
        return;
    }
    pkCur->m_item = item;
}
}   // namespace ns_BSSimpleList_TESObjectCELL_RENDER_FAILURE_DATA_AddTail

// @f4 0x1403d7f80  gamebryo/corelibs/nimain/nitpointerlistbase.inl:220
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_AddTail {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct NiTListItem_TESObjectCELL_ptr
{
    NiTListItem_TESObjectCELL_ptr* m_pkNext;
    NiTListItem_TESObjectCELL_ptr* m_pkPrev;
    void* m_element;
};

struct NiTPointerListBase
{
    NiTListItem_TESObjectCELL_ptr* m_pkHead;
    NiTListItem_TESObjectCELL_ptr* m_pkTail;
    uint32_t m_kAllocator;
    uint32_t unk14;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

void NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_AddTail(NiTPointerListBase* list, void** element)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    NiTListItem_TESObjectCELL_ptr* pkNode = (NiTListItem_TESObjectCELL_ptr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0);

    pkNode->m_element = *element;
    pkNode->m_pkNext = 0;
    pkNode->m_pkPrev = list->m_pkTail;

    if (list->m_pkTail)
    {
        list->m_pkTail->m_pkNext = pkNode;
        ++list->m_kAllocator;
        list->m_pkTail = pkNode;
    }
    else
    {
        ++list->m_kAllocator;
        list->m_pkHead = pkNode;
        list->m_pkTail = pkNode;
    }
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_AddTail

// @f4 0x1403d8010  bscore/BSTArray.inl:731
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_AddUninitialized {
struct Actor;  // Actor
class ScrapHeap;

// BSTArray<Actor*, BSScrapArrayAllocator>
struct ActorPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ActorPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Actor*));
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403d8050  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CELLJobs {
struct CELLJobs_AnimatedRefJobData;  // CELLJobs::AnimatedRefJobData

// BSTArray<CELLJobs::AnimatedRefJobData, BSTArrayHeapAllocator>
struct CELLJobs_AnimatedRefJobDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CELLJobs_AnimatedRefJobDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CELLJobs::AnimatedRefJobData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CELLJobs

// @f4 0x1403d8090  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESObjectCELL {
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefData;  // `TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData
class ScrapHeap;

// BSTArray<`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData, BSScrapArrayAllocator>
struct TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectCELL_RunAnimationsRunAnimationsParams_8_AttachedRefDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`TESObjectCELL::RunAnimations(RunAnimationsParams&)'::`8'::AttachedRefData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectCELL

// @f4 0x1403d80d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerNiNode;  // NiPointer<NiNode>

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiPointerNiNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerNiNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<NiNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1403d8110  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1403d8150  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_AddUninitialized {
struct NiPoint3;  // NiPoint3
class ScrapHeap;

// BSTArray<NiPoint3, BSScrapArrayAllocator>
struct NiPoint3ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(NiPoint3) */);
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1403d8190  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destSize, const void* src, size_t count);

struct BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData_Struct {
    uint64_t unk00;
    uint64_t Entry_pValue;
    uint64_t pNode;
};

extern "C" void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData(BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData_Struct* self, uint8_t* apNode, uint32_t auiIndex)
{
    memcpy_s(self, 0x10, apNode + (static_cast<uint64_t>(auiIndex) << 4), 0x10);
    uint32_t i = auiIndex + 1;
    self->pNode = *reinterpret_cast<uint64_t*>(apNode + static_cast<uint64_t>(i) * 8 + 0xa0);
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_CollectedObjectData

// @f4 0x1403d81e0  bscore/bsscraplist.h:51
namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Allocate {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
class ScrapHeap;
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// src: thread scrap heap allocation with a fixed size and alignment.
void* Allocate24ByteScrapBlock()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, 24, 8);
}
}   // namespace ns_BSTListScrapAllocator_NiPointer_TESObjectREFR_Allocate

// @f4 0x1403d8230  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Allocate {
void* BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve(void);
void CollectedObjectData_ctor(void*);

void BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Allocate(void)
{
    void* result = BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve();
    if (result != 0)
    {
        CollectedObjectData_ctor(result);
    }
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Allocate

// @f4 0x1403d8250  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_hknpBodyCinfo {
void* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(void);
void hknpBodyCinfo_ctor(void*);

void BSTObjectArena_Allocate_hknpBodyCinfo(void)
{
    void* result = BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve();
    if (result != 0)
    {
        hknpBodyCinfo_ctor(result);
    }
}
}   // namespace ns_BSTObjectArena_Allocate_hknpBodyCinfo

// @f4 0x1403d8270  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSWaterCollisionManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSWaterCollisionManager(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSWaterCollisionManager

// @f4 0x1403d8300  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_NiTListItem_TESObjectCELL_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTListItem_TESObjectCELL_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTListItem_TESObjectCELL_Allocate

// @f4 0x1403d8410  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct BSTObjectArena {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;

    CursorPair BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin();
};

inline CursorPair CursorBeginPair(BSTObjectArena* range) {
    void* cursor = range->pCurrAddPos;
    if (range->pCurr != nullptr) {
        void* limit = static_cast<char*>(range->pCurr) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(BSTObjectArena* range) {
    void* first = range->pHead != nullptr ? range->pCurrHeadPos : nullptr;
    return CursorPair(first, range->pHead);
}

CursorPair BSTObjectArena::BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin() {
    return pCurrHeadPos == pCurrAddPos ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Begin

// @f4 0x1403d8480  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryC00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xc00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Begin

// @f4 0x1403d84f0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin {
struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page
{
    uint8_t cBuffer[512];
    uint8_t* pNext;
};

struct StreamIterator
{
    uint8_t* position;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* chunk;

    StreamIterator(uint8_t* position, BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64
{
    size_t pScrapHeap;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* pHead;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* ppTail;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* pCurr;
    size_t pAvail;
    uint8_t* pCurrAddPos;
    uint8_t* pCurrHeadPos;

    StreamIterator BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* chunk)
{
    if (chunk && position >= chunk->cBuffer + sizeof(chunk->cBuffer))
    {
        uint8_t* next = chunk->pNext;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64::BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin() const
{
    uint8_t* end = pCurrHeadPos;
    uint8_t* position = pCurrAddPos;
    return end == position
        ? StreamIterator(NextReadablePosition(position, pCurr), 0)
        : StreamIterator(pHead ? end : 0, pHead);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Begin

// @f4 0x1403d8560  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_Begin_BSLeafAnimNode {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BSLeafAnimNode(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSLeafAnimNode

// @f4 0x1403d85d0  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1403d8640  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x1403d86b0  bscore/BSTObjectArena.h:554
struct QueueRecord
{
    void* payload;
};

struct QueuePage
{
    QueueRecord cBuffer[32];
    QueuePage* pNext;
};

struct QueueIterator
{
    QueueRecord* record;
    QueuePage* page;

    QueueIterator(QueueRecord* position, QueuePage* owner)
        : record(owner ? position : 0), page(owner) {}

    explicit QueueIterator(QueueRecord* finish) : record(finish), page(0) {}
};

struct PagedQueue
{
    QueuePage** pScrapHeap;
    QueuePage* firstPage;
    QueuePage* ppTail;
    QueuePage* pCurr;
    QueuePage* pAvail;
    QueueRecord* pCurrAddPos;
    QueueRecord* readCursor;

    QueueRecord* EndPosition(QueueRecord* finish) const
    {
        if (pCurr && finish >= pCurr->cBuffer + 32 && pCurr->pNext)
        {
            finish = pCurr->pNext->cBuffer;
        }
        return finish;
    }

    QueueIterator BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin() const;
};

QueueIterator PagedQueue::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin() const
{
    QueueRecord* position = readCursor;
    QueueRecord* finish = pCurrAddPos;
    const QueueIterator& iterator = position == finish
        ? QueueIterator(EndPosition(finish))
        : QueueIterator(position, firstPage);
    return iterator;
}

// @f4 0x1403d8720  bscore/BSTObjectArena.h:554
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct BSTObjectArena {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;

    CursorPair BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin();
};

inline CursorPair CursorBeginPair(BSTObjectArena* range) {
    void* cursor = range->pCurrAddPos;
    if (range->pCurr != nullptr) {
        void* limit = static_cast<char*>(range->pCurr) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(BSTObjectArena* range) {
    void* first = range->pHead != nullptr ? range->pCurrHeadPos : nullptr;
    return CursorPair(first, range->pHead);
}

CursorPair BSTObjectArena::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin() {
    return pCurrHeadPos == pCurrAddPos ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Begin

// @f4 0x1403d8970  bshavok/bhkWorldM.h:47
namespace ns_bhkWorldM_CheckForMove_NiPoint3 {
struct PhysicsObject;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

extern float fBS2HkScaleSC_TESObjectCELL;
void bhkWorldM_CheckForMove_hkVector4f(PhysicsObject* object, const hkVector4f& value);

void bhkWorldM_CheckForMove_NiPoint3(PhysicsObject* object, const Point3& arPos)
{
    const float scale = fBS2HkScaleSC_TESObjectCELL;
    const hkVector4f pos = { scale * arPos.x, scale * arPos.y, scale * arPos.z, 0.0f };
    bhkWorldM_CheckForMove_hkVector4f(object, pos);
}
}   // namespace ns_bhkWorldM_CheckForMove_NiPoint3

// @f4 0x1403d89c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Actor_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_Actor_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Clear

// @f4 0x1403d89f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkNPCollisionObjectBase {
// Reference-counted collision object: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct bhkNPCollisionObjectBase
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long m_uiRefCount;
};

// NiPointer<bhkNPCollisionObjectBase> is a raw pointer // src: PDB 1.10.155
// BSTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int> is 16 bytes
struct BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int
{
    bhkNPCollisionObjectBase* First;
    unsigned int Second;
};

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator> // src: PDB 1.10.155
struct BSTArray
{
    void* pScrapHeap;
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int* pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSScrapArrayAllocator::Deallocate // src: PDB 1.10.155
void BSScrapArrayAllocator_Deallocate(BSTArray* apArray);

// BSTArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,unsigned int>,BSScrapArrayAllocator>::Clear // src: PDB 1.10.155
void BSTArray_Clear_bhkNPCollisionObjectBase(BSTArray* this_, bool abFreeMemory)
{
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int* pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                bhkNPCollisionObjectBase* pObject = pBuffer->First;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->m_uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkNPCollisionObjectBase

// @f4 0x1403d8a70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear {
struct CELLJobs_AnimatedRefJobData {
    RefBase* sp3D;
    uint64_t unk08;
    uint64_t unk10;
};

struct BSTArray_CELLJobs_AnimatedRefJobData {
    CELLJobs_AnimatedRefJobData* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_CELLJobs_AnimatedRefJobData::BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    CELLJobs_AnimatedRefJobData* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->sp3D) {
                    p->sp3D->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8af0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Clear {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void LOADED_CELL_DATA_AnimatedRefObjectArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8b20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESObjectCELL {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_TESObjectCELL(bool enable);
};

void NiCamera::BSTArray_Clear_TESObjectCELL(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectCELL

// @f4 0x1403d8b50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear {
struct NiPointer_NiNode {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_NiNode {
    NiPointer_NiNode* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_NiNode::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    NiPointer_NiNode* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8bd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear {
// A handle-counted object: the low ten bits of the count at +8 are the references.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	volatile long refCount;

	void DecRef()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}
};

// The object the array points at; its handle-counted base sits at +0x20.
struct FormBase
{
	virtual ~FormBase();

	void* unk08;
	void* unk10;
	void* unk18;
};

struct Reference : FormBase, NiRefObject
{
};

// A counted pointer to a reference.
struct ReferencePtr
{
	~ReferencePtr()
	{
		if (object)
			object->DecRef();
	}

	Reference* object;
};

// An array of counted pointers (the allocator's block at +0, the count at +0x10).
struct ReferencePtrArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear(bool a_freeMemory);
};

// Drops every element and empties the array; frees the block too when asked.
void ReferencePtrArray::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear(bool abFreeMemory)
{
	ReferencePtr* items = static_cast<ReferencePtr*>(allocator.data);
	if (items)
	{
		uint32_t count = base.size;
		for (uint32_t i = 0; i < count; ++i)
			items[i].~ReferencePtr();
		if (abFreeMemory)
			allocator.Deallocate();
		base.size = 0;
	}
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Clear

// @f4 0x1403d8c60  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[8];
    };

    struct Page {
        Elem cBuffer[64];
        Page* pNext;
    };

    void* pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Elem* pCurrAddPos;
    Elem* pCurrHeadPos;
    uint32_t Size;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) {
        ++pCurrHeadPos;
        Page* h = pHead;
        if (pCurrHeadPos >= h->cBuffer + 64) {
            Page* nextPage = h->pNext;
            if (h == pCurr) {
                pCurrAddPos = nullptr;
                pCurrHeadPos = nullptr;
                ppTail = &pHead;
                pCurr = nullptr;
            } else {
                pCurrHeadPos = nextPage->cBuffer;
            }
            if (abFreeMemory) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->pNext = pAvail;
                pAvail = pHead;
            }
            pHead = nextPage;
        }
        --Size;
    }

    while (pHead != nullptr) {
        Page* nextPage = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = nextPage->cBuffer;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = nextPage;
    }

    pCurr = nullptr;
    pCurrAddPos = nullptr;
    pCurrHeadPos = nullptr;
    ppTail = &pHead;

    if (abFreeMemory) {
        while (pAvail != nullptr) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Clear

// @f4 0x1403d8f20  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Clear {

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A Havok body's construction info (0x60 bytes, read from the page size).  src: PC_PDB_2019 (class name); layout src: reasoned
struct hknpBodyCinfo {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T cBuffer[N];
        Page* pNext;
    };

    // BSTObjectArena::ClearFront  // src: PC_PDB_2019 0x1403d9870
    void ClearFront(bool freePage);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x1403d8f20
template <>
void BSTObjectArena<hknpBodyCinfo, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool abFreeMemory)
{
    while (Size) {
        ClearFront(abFreeMemory);
    }
    while (pHead) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = this->pAvail;
            this->pAvail = pHead;
        }
        pHead = next;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (this->pAvail) {
            Page* pnext = this->pAvail->pNext;
            this->Deallocate(this->pAvail);
            this->pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Clear

// @f4 0x1403d9020  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item cBuffer[64];
    Page* pNext;
};

struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64 {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64::Clear(bool abFreeMemory) {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[64]) {
            PopFrontPage(cur, cur->pNext, abFreeMemory);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext, abFreeMemory);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Clear

// @f4 0x1403d9190  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSLeafAnimNode {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    NiRefObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr cBuffer[32]; Page* pNext; };
struct BSTObjectArena {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; SmartPtr* pCurrAddPos; SmartPtr* pCurrHeadPos; uint32_t Size;
    void PopFront(bool freePages) {
        Page* next = pHead->pNext;
        if (pHead == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        if (freePages) { BSTObjectArenaScrapAlloc_Deallocate(this, pHead); }
        else { pHead->pNext = pAvail; pAvail = pHead; }
        pHead = next;
    }
    void Clear(bool freePages);
};

// Releases remaining smart pointers and recycles or frees active pages.
// src: reasoned name
void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) { pCurrHeadPos->~SmartPtr(); ++pCurrHeadPos; if (pCurrHeadPos >= &pHead->cBuffer[32]) PopFront(abFreeMemory); --Size; }
    while (pHead != NULL) { PopFront(abFreeMemory); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) { Page* pnext = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = pnext; }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSLeafAnimNode

// @f4 0x1403d92f0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;

    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    NiRefObject* ptr;

    ~Item() {
        NiRefObject* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item cBuffer[32];
    Page* pNext;
};

struct BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32 {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    void Clear(bool freePages);
};

// Releases queued reference-counted entries and optionally frees active and free-list pages.
// src: reasoned name
void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32::Clear(bool abFreeMemory) {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[32]) {
            PopFrontPage(cur, cur->pNext, abFreeMemory);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext, abFreeMemory);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1403d9450  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    NiRefObject ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item cBuffer[32];
    Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    void Clear(bool freePages);
};

// Releases remaining handle-ref items and clears or frees backing queue pages.
// src: reasoned name
void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[32]) {
            PopFrontPage(cur, cur->pNext, abFreeMemory);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext, abFreeMemory);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x1403d95c0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct PadBase {
    virtual void Dummy() = 0;
    uint64_t pad[3];
};

struct NiRefObject {
    virtual void Unused() = 0;
    virtual void ReleaseThis() = 0;
    volatile long refCount;
};

struct RefObj : PadBase, NiRefObject {
    uint32_t DecRef() {
        NiRefObject* b = this;
        uint32_t r = (uint32_t)_InterlockedDecrement(&b->refCount);
        if ((r & 0x3ff) == 0) {
            b->ReleaseThis();
        }
        return r;
    }
};

struct Item {
    RefObj* ptr;

    ~Item() {
        RefObj* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item cBuffer[64];
    Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    void Clear(bool freePages);
};

// Releases queued 10-bit refcounted smart pointers and optionally frees active and free-list pages.
// src: reasoned name
void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[64]) {
            PopFrontPage(cur, cur->pNext, abFreeMemory);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext, abFreeMemory);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_Clear

// @f4 0x1403d9770  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_bhkNPCollisionObject_64 {
struct Page {
    uint64_t cBuffer[64];
    Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    uint64_t* pCurrAddPos;
    uint64_t* pCurrHeadPos;
    uint32_t Size;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(BSTObjectArena* q, bool abFreeMemory)
{
    q->pCurrHeadPos += 1;
    Page* cur = q->pHead;
    if (q->pCurrHeadPos >= reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(cur) + 0x200)) {
        Page* next = cur->pNext;
        if (cur == q->pCurr) {
            q->ppTail = &q->pHead;
            q->pCurrAddPos = 0;
            q->pCurrHeadPos = 0;
            q->pCurr = 0;
        } else {
            q->pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->pNext = q->pAvail;
            q->pAvail = q->pHead;
        }
        q->pHead = next;
    }
    --q->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_bhkNPCollisionObject_64

// @f4 0x1403d9800  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CollectedObjectData {
struct Page;
struct BSTObjectArena   // the members used here
{
    char pad00[0x8];
    Page* pHead;   // 0x08
    char pad10[0x20];
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;   // 0x38
};

uint64_t BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(uint64_t);
uint64_t BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(uint64_t);
uint64_t BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(uint64_t);
uint64_t BSTObjectArena_RemoveHeadPage_CollectedObjectData(BSTObjectArena*, uint32_t);

void BSTObjectArena_ClearFront_CollectedObjectData(BSTObjectArena* self, uint8_t abFreeMemory)
{
    const uint64_t value1 = reinterpret_cast<uint64_t>(self->pCurrHeadPos);
    BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_dtor(value1 + 0x80);
    BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_dtor(value1 + 0x40);
    BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_dtor(value1);
    Page* value5 = self->pHead;
    self->pCurrHeadPos = reinterpret_cast<char*>(reinterpret_cast<uint64_t>(self->pCurrHeadPos) + 0xc0);
    const uint64_t value7 = reinterpret_cast<uint64_t>(self->pCurrHeadPos);
    if (!(value7 < (reinterpret_cast<uint64_t>(value5) + 0x3000))) {
        BSTObjectArena_RemoveHeadPage_CollectedObjectData(self, static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint32_t>(abFreeMemory))));
        self->Size = (self->Size - 1);
        return;
    }
    self->Size = (self->Size - 1);
    return;
}
}   // namespace ns_BSTObjectArena_ClearFront_CollectedObjectData

// @f4 0x1403d9870  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_hknpBodyCinfo {
struct BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32;
struct Object2;
struct Object3;

struct BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32
{
    uint8_t pad0[0x8];
    Object3* pHead; // +0x8
    uint8_t pad10[0x20];
    Object2* pCurrHeadPos; // +0x30
    int Size; // +0x38
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x37];
    void* m58; // +0x58
};

struct Object3
{
    uint8_t pad0[0xc00];
    unsigned char mc00; // +0xc00
};

void* BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32*, int);
void* hkStringPtr_dtor(void*);

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BSTObjectArena_ClearFront_hknpBodyCinfo(BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32* apArg1, unsigned char abFreeMemory)
{
    Object2* value2 = apArg1->pCurrHeadPos;
    if (apArg1->pCurrHeadPos->m58 != 0)
    {
        void* value = apArg1->pCurrHeadPos;
        HkRemoveReference(apArg1->pCurrHeadPos->m58);
        value2 = (Object2*)value;
    }
    value2->m58 = 0;
    hkStringPtr_dtor(&value2->m20);
    Object3* value4 = apArg1->pHead;
    (*(__int64*)&apArg1->pCurrHeadPos) += 0x60;
    if (apArg1->pCurrHeadPos >= (void*)&value4->mc00)
    {
        BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(apArg1, abFreeMemory);
    }
    --apArg1->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_hknpBodyCinfo

// @f4 0x1403d9910  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ClearFront {
extern "C" void BSTObjectArena_RemoveHeadPage_Actor_64(void* self, uint8_t flag);

// The reference counted part of an entry.
// src: reasoned name
struct NiRefObject {
    virtual void DeleteThis(uint32_t flags);  // slot 0
    virtual void Release();                   // slot 1
    volatile long refCount;                   // +0x08
};

// An entry with its counted payload at +0x20.
// src: reasoned name
struct Entry {
    char pad0[0x20];
    NiRefObject counted;  // +0x20
};

// A cursor walking an array of entry pointers.
// src: reasoned name
struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64 {
    char pad0[8];
    void* pHead;        // +0x08
    char pad10[0x20];
    Entry** pCurrHeadPos;   // +0x30
    uint32_t Size;  // +0x38
};

// Releases the current entry, advances the cursor and refills when the block is done.
// src: reasoned name
void AdvanceCursor(BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64* self, bool abFreeMemory)
{
    Entry* entry = *self->pCurrHeadPos;
    if (entry) {
        NiRefObject* counted = &entry->counted;
        long count = _InterlockedDecrement(&counted->refCount);
        if ((count & 0x3ff) == 0)
            counted->Release();
    }
    self->pCurrHeadPos = reinterpret_cast<Entry**>(reinterpret_cast<char*>(self->pCurrHeadPos) + 8);
    if (reinterpret_cast<char*>(self->pCurrHeadPos) >= reinterpret_cast<char*>(self->pHead) + 0x200)
        BSTObjectArena_RemoveHeadPage_Actor_64(self, abFreeMemory);
    --self->Size;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_ClearFront

// @f4 0x1403d9980  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSLeafAnimNode {
// A reference-counted object; the second virtual slot is its release.  src: reasoned name
struct NiRefObject {
    virtual void Destroy();
    virtual void Release();
    int32_t m_uiRefCount;  // +0x08
};

// One 0x100-byte block of entry pointers; the next block follows the entries.
// src: reasoned name
struct EntryBlock {
    NiRefObject* cBuffer[0x20];  // +0x000
    EntryBlock* pNext;                 // +0x100
};

// A list of entry blocks walked by a cursor.  src: reasoned name
struct BSTObjectArena {
    char pad00[8];           // +0x00
    EntryBlock* pHead;       // +0x08
    char pad10[0x20];        // +0x10
    NiRefObject** pCurrHeadPos;  // +0x30
    uint32_t Size;          // +0x38
};

extern "C" void BSTObjectArena_RemoveHeadPage_BSLeafAnimNode(BSTObjectArena* self, bool trim);

// Releases the entry under the cursor, then advances and trims the block when
// it is exhausted.  src: reasoned name
void PopEntry(BSTObjectArena* self, bool abFreeMemory)
{
    NiRefObject* object = *self->pCurrHeadPos;
    if (object != NULL) {
        long count = _InterlockedDecrement((long*)&object->m_uiRefCount);
        if (count == 0)
            object->Release();
    }

    ++self->pCurrHeadPos;
    if (self->pCurrHeadPos >= (NiRefObject**)((char*)self->pHead + 0x100))
        BSTObjectArena_RemoveHeadPage_BSLeafAnimNode(self, abFreeMemory);

    --self->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSLeafAnimNode

// @f4 0x1403d99e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTriShape {

struct BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32;
void BSTObjectArena_RemoveHeadPage_BSTriShape(BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 32 entries; the read cursor at +0x30, the count at +0x38.
struct BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32
{
	void* pScrapHeap;
	NiRefObject** pHead;
	void* ppTail;
	void* pCurr;
	void* pAvail;
	void* pCurrAddPos;
	NiRefObject** pCurrHeadPos;
	int Size;

	void BSTObjectArena_ClearFront_BSTriShape(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32::BSTObjectArena_ClearFront_BSTriShape(bool abFreeMemory)
{
	NiRefObject* object = *pCurrHeadPos;
	if (object)
		object->DecRefCount();

	++pCurrHeadPos;
	if (pCurrHeadPos >= pHead + 32)
		BSTObjectArena_RemoveHeadPage_BSTriShape(this, abFreeMemory);
	--Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTriShape

// @f4 0x1403d9a40  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiPointer_TESObjectREFR {
// BSTObjectArena_ClearFront_NiPointer_TESObjectREFR: drops the front entry of a block-based queue of handle-counted objects. The
// entry's reference is released, the cursor steps to the next slot, and a_flag is passed on when
// the cursor runs off the end of its 32-slot block.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class QueueObjectBase
{
public:
    virtual ~QueueObjectBase();

    unsigned char pad08[0x18];
};

class QueueObject : public QueueObjectBase, public NiRefObject
{
};

struct BSTObjectArena
{
    void* pScrapHeap;
    QueueObject** pHead;
    unsigned char pad10[0x20];
    QueueObject** pCurrHeadPos;
    int Size;
};

void BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR(BSTObjectArena* a_queue, bool a_flag);

void BSTObjectArena_ClearFront_NiPointer_TESObjectREFR(BSTObjectArena* a_queue, bool abFreeMemory)
{
    QueueObject* object = *a_queue->pCurrHeadPos;
    if (object) {
        NiRefObject* counted = object;
        if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
            counted->DeleteThis();
        }
    }
    ++a_queue->pCurrHeadPos;
    if (a_queue->pCurrHeadPos >= a_queue->pHead + 32) {
        BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR(a_queue, abFreeMemory);
    }
    --a_queue->Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_NiPointer_TESObjectREFR

// @f4 0x1403d9ab0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_TESObjectREFR_64 {
struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long packedCount;
};

struct QueuedReference
{
    uint8_t referenceState[0x20];
    NiRefObject counted;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    QueuedReference** pHead;
    uint8_t blockState[0x20];
    QueuedReference** pCurrHeadPos;
    uint32_t Size;

    void BSTObjectArena_ClearFront_TESObjectREFR_64(bool releaseBlock);
};

void BSTObjectArena_RemoveHeadPage_TESObjectREFR_64(BSTObjectArena* queue, bool releaseBlock);

void BSTObjectArena::BSTObjectArena_ClearFront_TESObjectREFR_64(bool abFreeMemory)
{
    QueuedReference* reference = *pCurrHeadPos;
    if (reference)
    {
        NiRefObject* counted = &reference->counted;
        const long remaining = _InterlockedExchangeAdd(&counted->packedCount, -1) - 1;
        if ((remaining & 0x3ff) == 0)
            counted->DeleteThis();
    }

    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead + 64)
        BSTObjectArena_RemoveHeadPage_TESObjectREFR_64(this, abFreeMemory);
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_TESObjectREFR_64

// @f4 0x1403d9b20  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_CollectedObjectData {
extern void BSTBTreePolicy_ClearNode_CollectedObjectData(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_CollectedObjectData(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_CollectedObjectData(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0xa0);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_CollectedObjectData

// @f4 0x1403d9c50  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESObjectCELL_63_Create {
class MemoryManager;
class TESObjectCELL;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectCELL* TESObjectCELL_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectCELL* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectCELL* ConcreteFormFactory<TESObjectCELL, static_cast<ENUM_FORM_ID>(63)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xf0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectCELL_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_Create

// @f4 0x1403d9ca0  bscore/bstlist.inl:1057
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList {
extern "C" void MemoryManager_UpdateInitState(void* self, void* name);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate(void* heap, uint32_t size, uint32_t align);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator {
    void* pList;
};

extern "C" bool BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList(BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* node = ScrapHeap_Allocate(heap, 0x18, 8);
    self->pList = node;
    if (node != nullptr) {
        *(void**)node = node;
        void* head = self->pList;
        *(void**)((uint8_t*)head + 8) = head;
    }
    return self->pList != nullptr;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateList

// @f4 0x1403d9d10  bscore/bstlist.inl:1095
namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode {
struct ScrapListAllocator;

class TESFileArray;
struct TESObjectREFR
{
    const void* vtable;
    TESFileArray* SourceFiles;
    void* metadata;
    void* context;
    uint64_t identifier;
    long m_uiRefCount;
};

struct NiPointer_TESObjectREFR
{
    TESObjectREFR* m_pObject;

    NiPointer_TESObjectREFR(const NiPointer_TESObjectREFR& source)
    {
        m_pObject = source.m_pObject;
        TESObjectREFR* retained = source.m_pObject;
        if (retained)
        {
            _InterlockedIncrement(&retained->m_uiRefCount);
        }
        m_pObject = retained;
    }
};

struct BSTListNode_NiPointer_TESObjectREFR
{
    BSTListNode_NiPointer_TESObjectREFR* pNext;
    BSTListNode_NiPointer_TESObjectREFR* pPrev;
    NiPointer_TESObjectREFR Data;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

inline ScrapHeap* GetThreadScrapHeap()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
}

BSTListNode_NiPointer_TESObjectREFR* BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode(ScrapListAllocator*, const NiPointer_TESObjectREFR& aP0)
{
    BSTListNode_NiPointer_TESObjectREFR* node = static_cast<BSTListNode_NiPointer_TESObjectREFR*>(
        ScrapHeap_Allocate(GetThreadScrapHeap(), sizeof(BSTListNode_NiPointer_TESObjectREFR), __alignof(BSTListNode_NiPointer_TESObjectREFR)));
    if (node)
    {
        new (&node->Data) NiPointer_TESObjectREFR(aP0);
    }
    return node;
}
}   // namespace ns_BSTList_NiPointer_TESObjectREFR_BSTListScrapAllocator_CreateNode

// @f4 0x1403d9d80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMultiBoundNode_BSPointerHandle {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSMultiBoundNode_BSPointerHandle(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403d9dc0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_NiNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_NiNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_NiNode

// @f4 0x1403d9e00  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_TESForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}

// @f4 0x1403d9e40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSMultiBoundNode {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSMultiBoundNode(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_NiPointer_BSMultiBoundNode

// @f4 0x1403d9e80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSWaterCollisionManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSWaterCollisionManager(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSWaterCollisionManager

// @f4 0x1403d9ee0  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_NiTListItem_TESObjectCELL_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTListItem_TESObjectCELL_Deallocate(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_NiTListItem_TESObjectCELL_Deallocate

// @f4 0x1403d9f20  gamebryo/corelibs/nimain/nitpointerlistbase.inl:50
namespace ns_NiTPointerListBase_DeleteItem_TESObjectCELL {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

struct NiTListItem_TESObjectCELL_ptr {
    void* m_pkNext;
    void* m_pkPrev;
    void* m_element;
};

struct NodeAllocator {
    void Free(NiTListItem_TESObjectCELL_ptr* node);
};

// src: reasoned name (clears the node's link and returns it to the memory pool)
void NodeAllocator::Free(NiTListItem_TESObjectCELL_ptr* pkItem)
{
    pkItem->m_element = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pkItem, 0);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_TESObjectCELL

// @f4 0x1403d9f70  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_CollectedObjectData {
struct Node { char pad00[0xa0]; Node* pNodes[11]; unsigned int uiUsedEntries; };   // the members used here

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct BSTBTreePolicy_DeleteNode_CollectedObjectData_Struct {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    uint64_t pRoot;
    void* pAvailNodes;
};

extern "C" void BSTBTreePolicy_DeleteNode_CollectedObjectData(BSTBTreePolicy_DeleteNode_CollectedObjectData_Struct* self, Node* apNode, uint8_t abFreeMemory)
{
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->uiAllocatedSize += 0xFFFFFFF6;
        return;
    }
    void* prev = self->pAvailNodes;
    apNode->uiUsedEntries = 0;
    apNode->pNodes[0] = reinterpret_cast<Node*>(prev);
    self->pAvailNodes = reinterpret_cast<uint8_t*>(apNode);
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_CollectedObjectData

// @f4 0x1403da060  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_bhkNPCollisionObjectBase {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
    uint32_t unk0c;
};

struct BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int
{
    NiRefObject* First;
    uint64_t unk08;
};

struct BSTArray
{
    uint64_t pScrapHeap;
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int* pBuffer;
};

void BSTArray_DestructItems_bhkNPCollisionObjectBase(BSTArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSTTuple_NiPointer_bhkNPCollisionObjectBase_unsigned_int* ploc = &array->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        NiRefObject* object = ploc->First;
        if (object && _InterlockedDecrement((long*)&object->m_uiRefCount) == 0)
            object->DeleteThis();
        ++ploc;
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkNPCollisionObjectBase

// @f4 0x1403da0b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_DestructItems {
// MSVC recognizes this name as an intrinsic; declare it explicitly so the
// translation unit builds without pulling in a platform header.
extern "C" long _InterlockedDecrement(volatile long* addend);

// Refcounted target: vtable pointer at +0, refcount at +8.
struct NiRefObject {
    virtual void vfn0() = 0;
    virtual void vfn1() = 0;
    volatile long m_uiRefCount;   // +8
};

struct CELLJobs_AnimatedRefJobData {
    NiRefObject* sp3D;   // +0
    uint64_t unk08;
    uint64_t unk10;
};

struct BSTArray_CELLJobs_AnimatedRefJobData {
    CELLJobs_AnimatedRefJobData* pBuffer;   // +0
};

// Releases the refcounted target held by each element in a range.
void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_DestructItems(BSTArray_CELLJobs_AnimatedRefJobData* self, uint32_t aiStartIndex, uint32_t aiCount)
{
    CELLJobs_AnimatedRefJobData* ploc = self->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        NiRefObject* p = ploc->sp3D;
        if (p) {
            if (_InterlockedDecrement(&p->m_uiRefCount) == 0)
                p->vfn1();
        }
        ++ploc;
    }
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403da120  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_DestructItems {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_DestructItems(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403da170  bscore/BSTArray.inl:1452
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_DestructItems {
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

struct TESObjectREFR
{
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct BSTArray_NiPointer_TESObjectREFR
{
    TESObjectREFR** pBuffer;
};

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_DestructItems(BSTArray_NiPointer_TESObjectREFR* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    TESObjectREFR** entry = array->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        TESObjectREFR* ref = entry[i];
        if (ref)
        {
            BSHandleRefObject* obj = &ref->handleRefObject;
            if ((_InterlockedDecrement((long*)&obj->refCount) & 0x3FF) == 0)
                obj->DeleteThis();
        }
    }
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_DestructItems

// @f4 0x1403da640  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_NiPointer_NiNode {
// BSTHashMapBase_GetAt_NiPointer_NiNode: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_NiPointer_NiNode(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_NiPointer_NiNode(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_NiPointer_NiNode(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_NiPointer_NiNode(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_NiPointer_NiNode

// @f4 0x1403da6a0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSGeometry {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BSGeometry(TableOwner* owner, void* const& aKey, void*& aValue)
{
    return owner->table.Lookup(aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSGeometry

// @f4 0x1403da7a0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_BSMultiBoundNode {
// BSTHashMapBase_GetAt_BSMultiBoundNode: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_TESObjectCELL_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_BSMultiBoundNode(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_BSMultiBoundNode(const uint32_t& aKey, void* aValue)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_TESObjectCELL_2(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSMultiBoundNode

// @f4 0x1403da800  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL_2 {
// One slot of a hash table keyed by a 32-bit id.
struct BSTScatterTableEntry_unsigned_int_NiPointer_NiNode {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* pNext;
};

// The header of that hash table.
struct BSTScatterTableKernel {
    uint32_t pad;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* pTerminator;
};

// src: reasoned name: finds the entry for key in the chain its hash selects
BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* IDHashTableFind(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* apTable, uint32_t aHashValue, const uint32_t* aKey)
{
    BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* presult = 0;
    if (apTable) {
        BSTScatterTableEntry_unsigned_int_NiPointer_NiNode* pentry = &apTable[aHashValue & (table->uiSize - 1)];
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiPointer_NiNode_TESObjectCELL_2

// @f4 0x1403da860  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL_2

// @f4 0x1403da8c0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2

// @f4 0x1403da920  bscore/BSTScatterTable.h:301
struct BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry {
    uint64_t Key;
    uint64_t Value;
    BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* pNext;
};

struct BSTScatterTableKernel_GetAt_TESObjectCELL_3_Table {
    uint32_t reserved;
    uint32_t uiSize;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* pTerminator;
};

// Finds the entry holding the key in the hash chain selected by the hash, or null.
BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* BSTScatterTableKernel_GetAt_TESObjectCELL_3(BSTScatterTableKernel_GetAt_TESObjectCELL_3_Table* table, BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* entries, uint32_t hash, const uint64_t* key)
{
    BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* presult = 0;
    if (entries) {
        BSTScatterTableKernel_GetAt_TESObjectCELL_3_Entry* pentry = &entries[(table->uiSize - 1) & hash];
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *key) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}

// @f4 0x1403da980  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_4 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_TESObjectCELL_4(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_TESObjectCELL_4(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectCELL_4

// @f4 0x1403da9e0  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_uint {
class CollectedObjectData;

struct CollectedObjectEntry
{
	unsigned int Key;
	CollectedObjectData* pValue;
};

struct Node
{
	CollectedObjectEntry Entries[10];
	Node* pNodes[11];
	unsigned int uiUsedEntries;
};

struct ExtractValueFunctor
{
	CollectedObjectData** pValue;

	void operator()(const CollectedObjectEntry& e) { *pValue = e.pValue; }
};

// src: PC_PDB_2019 0x1403da9e0
class CollectedTree
{
public:
	static bool Search(const Node* apNode, const unsigned int& arKey, ExtractValueFunctor& arFunctor)
	{
		bool bFound = false;
		do
		{
			unsigned int count = apNode->uiUsedEntries;
			unsigned int lo = 0;
			unsigned int hi = count;
			if (count != 0)
			{
				unsigned int key = arKey;
				do
				{
					unsigned int mid = (lo + hi) >> 1;
					if (key <= apNode->Entries[mid].Key)
						hi = mid;
					else
						lo = mid + 1;
				} while (lo < hi);
				if (hi < count && apNode->Entries[hi].Key == key)
				{
					bFound = true;
					arFunctor(apNode->Entries[hi]);
					break;
				}
			}
			apNode = apNode->pNodes[hi];
		} while (apNode);
		return bFound;
	}

	bool BSTBTreePolicy_GetAtImpl_uint(const unsigned int& arKey, CollectedObjectData*& arValue) const;

	void* pScrapHeap;
	void* unk08;
	Node* pRoot;
};

bool CollectedTree::BSTBTreePolicy_GetAtImpl_uint(const unsigned int& arKey, CollectedObjectData*& arValue) const
{
		ExtractValueFunctor functor = { &arValue };
		bool bFound = false;
		if (pRoot)
			bFound = Search(pRoot, arKey, functor);
		return bFound;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_uint

// @f4 0x1403daab0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiNode {
// BSTScatterTableBase_GetAtImpl_NiPointer_NiNode: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_NiPointer_NiNode(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_NiPointer_NiNode(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_NiPointer_NiNode(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_NiPointer_NiNode(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_NiNode

// @f4 0x1403dab00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSFadeNode {
// BSTScatterTableBase_GetAtImpl_BSFadeNode: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSFadeNode(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSFadeNode(void* const& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFadeNode

// @f4 0x1403dab60  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_NiNode_TESObjectREFR {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr {
    const void *Key;    // +0x00
    uint64_t Value;     // +0x08
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr *pNext;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct BSTScatterTableBase {
    uint32_t unk000;      // +0x00
    uint32_t uiSize;        // +0x04
    uint32_t uiFree;      // +0x08
    uint32_t uiLastFree;      // +0x0c
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr *pTerminator;       // +0x10
    uint64_t pThreadScrapHeap;      // +0x18
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr *pTable;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_NiNode_TESObjectREFR(BSTScatterTableBase *table, const void **aKey, uint64_t *aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);

    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr *found = 0;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr *buckets = table->pTable;
    if (buckets) {
        uint64_t index = (table->uiSize - 1) & (uint64_t)hash;
        BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr *entry = &buckets[index];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (!entry)
                    break;
            } while (entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        *aValue = found->Value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiNode_TESObjectREFR

// @f4 0x1403dac00  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t pThreadScrapHeap;
    HashEntry* pTable;
};

bool BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BSTScatterTableBase* map, const uint64_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    HashEntry* found = nullptr;
    if (map->pTable) {
        HashEntry* entry = &map->pTable[hash & (map->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->pTerminator);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403dad20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode {
// BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_TESObjectCELL_2(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode(const uint32_t& aKey, void* aValue)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, aKey, 0);
	t->BSTScatterTableKernel_GetAt_TESObjectCELL_2(t->entries, hash, aKey, aValue);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSPointerHandle_BSMultiBoundNode

// @f4 0x1403dad90  shared/tesforms/world/BGSCombinedCellGeometryDB.h:170
namespace ns_BGSCombinedCellGeometryDB_Data_GetClone {
class BSGeometry;
// BGSCombinedCellGeometryDB_Data_GetClone: looks a_key up in the map at +0x08 and writes the found value to a_value.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_uint64(HashCode* a_out, void* a_key, int a_unk);

struct PointerMap
{
    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(void* a_entries, unsigned int a_hash, void** a_key, void** a_value);

    unsigned char pad00[0x20];
    void* entries;
};

struct Data
{
    bool BGSCombinedCellGeometryDB_Data_GetClone(void* a_key, void** a_value);

    void* unk00;
    PointerMap map;
};

bool Data::BGSCombinedCellGeometryDB_Data_GetClone(void* apGeom, void** arspOutClone)
{
    PointerMap* table = &map;
    HashCode hash;
    BSCRC32_GenerateCRC_uint64(&hash, apGeom, 0);
    return table->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSGeometry_NiPointer_TESObjectCELL(table->entries, hash.value, &apGeom, arspOutClone);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetClone

// @f4 0x1403daee0  bsmain/BSXFlags.h:140
namespace ns_BSXFlags_GetFlags {

struct NiObjectNET;
BSXFlags* BSXFlags_Find(NiObjectNET* object);

// Reasoned: the object's data flags under the mask, 0 without data.
struct NiObjectNET
{
    uint32_t BSXFlags_GetFlags(uint32_t mask);
};

uint32_t NiObjectNET::BSXFlags_GetFlags(uint32_t aiFlags)
{
    BSXFlags* pf = BSXFlags_Find(this);
    if (pf)
        return pf->m_iValue & aiFlags;
    return 0;
}
}   // namespace ns_BSXFlags_GetFlags

// @f4 0x1403daf20  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectCELL factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectCELLFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(CELL_ID);
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormID

// @f4 0x1403daf30  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormName {
class ConcreteFormFactory_TESObjectCELL_63
{
public:
    virtual ~ConcreteFormFactory_TESObjectCELL_63();
    virtual const char* ConcreteFormFactory_TESObjectCELL_63_GetFormName() const;

private:
    const char* pName;
};

const char* ConcreteFormFactory_TESObjectCELL_63::ConcreteFormFactory_TESObjectCELL_63_GetFormName() const
{
    return pName;
}
}   // namespace ns_ConcreteFormFactory_TESObjectCELL_63_GetFormName

// @f4 0x1403daf40  shared/tesforms/world/TESObjectCELL.h:723
namespace ns_TESObjectCELL_GetFullySeen {
// Flags of the object: the low bit marks the state this accessor reports.
struct FlagBits
{
    uint8_t unkbit0 : 1;            // bit 0
    uint8_t unkRest : 7;            // bits 1-7
};

// Stand-in for the object whose flag byte at 0x40 is tested.
struct TESObjectCELL
{
    uint8_t unk00[0x40];
    FlagBits unk40;       // 0x40
    uint8_t GetFullySeen() const;
};

// Reports whether the low flag bit is set.
uint8_t TESObjectCELL::GetFullySeen() const
{
    return unk40.unkbit0;
}
}   // namespace ns_TESObjectCELL_GetFullySeen

// @f4 0x1403daf50  gamebryo/corelibs/nimain/nitlistbase.inl:48
namespace ns_NiTListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetHeadPos {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t m_pkHead;
};

// Reads the value through argument 1.
uint64_t NiTListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetHeadPos(Owner* p) { return p->m_pkHead; }
}   // namespace ns_NiTListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetHeadPos

// @f4 0x1403daf60  shared/formcomponents/TESForm.h:531
namespace ns_TESForm_GetInPlaceableWater {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetInPlaceableWater() const;
};
unsigned char TESForm::GetInPlaceableWater() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 6);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetInPlaceableWater

// @f4 0x1403daf70  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_LOADED_CELL_DATA {
int64_t BSTArray_GetIndex_LOADED_CELL_DATA(uintptr_t rcx, uintptr_t aWhere)
{
    int64_t a = *reinterpret_cast<int64_t*>(aWhere);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_GetIndex_LOADED_CELL_DATA

// @f4 0x1403daf80  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_TESObjectCELL {
typedef uint8_t Entry[16];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count10ByteEntriesFrom8To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[1];
}
}   // namespace ns_BSTArray_GetIndex_TESObjectCELL

// @f4 0x1403daf90  bscore/BSTArray.inl:865
namespace ns_BSTArray_GetIndex_BSPointerHandle {
typedef uint8_t Entry[4];

// src: REASONED counts the entries between the two referenced pointers.
ptrdiff_t Count4ByteEntriesFrom0To0(const Entry* const* start, const Entry* const* aWhere) {
    return aWhere[0] - start[0];
}
}   // namespace ns_BSTArray_GetIndex_BSPointerHandle

// @f4 0x1403dafa0  bscore/BSTArray.inl:865
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_GetIndex {
struct BSTArray { void* pBuffer; };   // the members used here
struct BSTArrayIterator { const layout::NiPointer_TESObjectREFR* pCurrent; };   // the members used here

int64_t BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_GetIndex(BSTArray* rcx, BSTArrayIterator* aWhere)
{
    const layout::NiPointer_TESObjectREFR* a = aWhere->pCurrent;
    int64_t b = reinterpret_cast<int64_t>(rcx->pBuffer);
    return (reinterpret_cast<int64_t>(a) - b) >> 3;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_GetIndex

// @f4 0x1403dafb0  bscore/bstscrapset.h:56
namespace ns_BSTScrapSet_GetIsElement {
void BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle();

void BSTScrapSet_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle();
    return;
}
}   // namespace ns_BSTScrapSet_GetIsElement

// @f4 0x1403dafc0  gamebryo/corelibs/nimain/NiCamera.inl:106
namespace ns_NiCamera_GetLODAdjust {
float NiCamera_GetLODAdjust(const NiCamera* self)
{
    return self->m_fLODAdjust;
}
}   // namespace ns_NiCamera_GetLODAdjust

// @f4 0x1403dafd0  shared/water/TESWater.h:545
struct TESWaterSystem {
    char m_pad_0x0[0x110];
    TESObjectCELL* pLastWaterCell;
    TESObjectCELL* GetLastWaterCell();
};

TESObjectCELL* TESWaterSystem::GetLastWaterCell() { return pLastWaterCell; }

// @f4 0x1403dafe0  shared/tesforms/world/TESObjectCELL.h:1527
namespace ns_TESObjectCELL_GetLoadedData {
struct TESObjectCELL {
    char m_pad_0x0[0xd0];
    LOADED_CELL_DATA* pLoadedData;
    LOADED_CELL_DATA* GetLoadedData();
};

LOADED_CELL_DATA* TESObjectCELL::GetLoadedData() { return pLoadedData; }
}   // namespace ns_TESObjectCELL_GetLoadedData

// @f4 0x1403daff0  shared/pathfinding/navmesh/NavMeshArray.h:255
namespace ns_NavMeshArray_GetNavMeshByID {
struct BSTArray { void* pBuffer; char pad08[0x8]; unsigned int iSize; char pad14[0x4]; };   // the members used here
struct NavMeshArray { BSTArray NavMeshes; };   // the members used here

typedef uint64_t code_t(...);

extern uint64_t NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(uint64_t);
void BSReadWriteLock_UnlockRead(uint64_t);

int64_t * NavMeshArray_GetNavMeshByID(NavMeshArray* a1,int64_t *a2,unsigned int auiNavMeshID)
{
  int64_t *pl2;
  uint32_t i;

  BSReadWriteLock_LockForRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
  i = 0;
  if (a1->NavMeshes.iSize != 0) {
    int64_t l1;
    pl2 = (int64_t *)a1->NavMeshes.pBuffer;
    do {
      if (*(int *)(*pl2 + 0x14) == auiNavMeshID) {
        l1 = ((int64_t *)a1->NavMeshes.pBuffer)[i];
        *a2 = l1;
        if (l1 != 0) {
          _InterlockedIncrement((long *)(l1 + 0x30));
        }
        {
          BSReadWriteLock_UnlockRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
    return a2;
        }
      }
      ++i;
      pl2 = pl2 + 1;
    } while (i < a1->NavMeshes.iSize);
  }
  *a2 = 0;
BSReadWriteLock_UnlockRead((uint64_t)(&NavMeshArray_ArrayAccessLock));
  return a2;
}
}   // namespace ns_NavMeshArray_GetNavMeshByID

// @f4 0x1403db070  shared/pathfinding/navmesh/NavMeshArray.h:236
namespace ns_NavMeshArray_GetNavMeshByIndex {

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw() { lock->UnlockRead(); }

    BSReadWriteLock* lock;
};

class NavMesh
{
public:
    char pad00[0x30];
    volatile long uiRefCount;     // 0x30
};

struct NavMeshPtr
{
    NavMeshPtr() throw() : pPtr(0) {}
    explicit NavMeshPtr(NavMesh* p) throw() : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    NavMesh* pPtr;
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray
{
public:
    NavMesh** NavMeshes_pBuffer;         // 0x00
    uint32_t NavMeshes_iAllocSize;      // 0x08
    uint32_t pad0c;
    uint32_t NavMeshes_iSize;          // 0x10

    // src: PC_PDB_2019 0x1403db070
    NavMeshPtr GetNavMeshByIndex(uint32_t aiNavMeshIndex);
};

NavMeshPtr NavMeshArray::GetNavMeshByIndex(uint32_t aiNavMeshIndex)
{
    BSAutoReadLock guard(&NavMeshArray_ArrayAccessLock);
    if (aiNavMeshIndex >= NavMeshes_iSize)
        return NavMeshPtr();
    return NavMeshPtr(NavMeshes_pBuffer[aiNavMeshIndex]);
}
}   // namespace ns_NavMeshArray_GetNavMeshByIndex

// @f4 0x1403db0f0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR {
// BSTScatterTableEntry<NiNode*, TESObjectREFR*>: one slot of the hash table.
struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pNext;
};

// BSTScatterTableKernel for keys NiNode* and values TESObjectREFR*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* apTable)
{
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR

// @f4 0x1403db150  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<bhkPhysicsSystem*, bhkPhysicsSystem*>: one slot of the hash table.
struct BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr {
    void* Key;
    void* Value;
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* pNext;
};

// BSTScatterTableKernel for keys bhkPhysicsSystem* and values bhkPhysicsSystem*: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* apTable)
{
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403db1b0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager {
struct BSTScatterTableEntry
{
    uint64_t Item;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSWaterCollisionManager

// @f4 0x1403db200  gamebryo/corelibs/nimain/nitpointerlistbase.inl:70
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext {
// A chain of fixed nodes whose head pointer lives inside another object, so this function is
// handed the address of that pointer rather than the pointer itself. Only the first link slot is
// followed and only the address of the payload is handed back, so nothing here claims what the
// other slot holds or what the payload is; the first argument is never consulted either.
struct Node
{
    Node* links[2];
    unsigned long long payload;
};

void* NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext(void* context, Node** kPos)
{
    void* element = &(*kPos)->payload;
    Node* next = (*kPos)->links[0];
    *kPos = next;
    return element;
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_GetNext

// @f4 0x1403db210  shared/tesforms/world/BGSEncounterZone.h:141
extern void* BGSEncounterZone_pNoZone;

void* BGSEncounterZone_GetNoZone()
{
    return BGSEncounterZone_pNoZone;
}

// @f4 0x1403db220  shared/tesforms/world/TESWorldSpace.h:643
namespace ns_TESWorldSpace_GetNorthRotation {
float TESWorldSpace_GetNorthRotation(const layout::TESWorldSpace* self)
{
    return self->fNorthRotation;
}
}   // namespace ns_TESWorldSpace_GetNorthRotation

// @f4 0x1403db230  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_NiNode_BSTScatterTableScrapAllocator {
// addr: 0x140cd2190
// src: reasoned name

struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr {
    char pad[0x10];
    void* pNext;
};

BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* BSTScatterTableKernel_GetOccupied_NiNode_BSTScatterTableScrapAllocator(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* apStart, BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* apEnd)
{
    auto keepGoing = [](BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* c, BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* e) {
        return c < e && c->pNext == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_NiNode_BSTScatterTableScrapAllocator

// @f4 0x1403db250  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy {
// BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Item;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_TESObjectREFR_BSTSetKeyValuePolicy

// @f4 0x1403db270  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_NiNode {
// addr: 0x140cd2190
// src: reasoned name

struct BSTScatterTableEntry {
    char pad[0x10];
    void* pNext;
};

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_BSPointerHandle_NiNode(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    auto keepGoing = [](BSTScatterTableEntry* c, BSTScatterTableEntry* e) {
        return c < e && c->pNext == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (BSTScatterTableEntry*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_NiNode

// @f4 0x1403db290  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_TESForm {
// addr: 0x140cd2190
// src: reasoned name

struct BSTScatterTableEntry {
    char pad[0x10];
    void* pNext;
};

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_BSPointerHandle_TESForm(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    auto keepGoing = [](BSTScatterTableEntry* c, BSTScatterTableEntry* e) {
        return c < e && c->pNext == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (BSTScatterTableEntry*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_TESForm

// @f4 0x1403db2b0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BSMultiBoundNode {
// addr: 0x140cd2190
// src: reasoned name

struct BSTScatterTableEntry {
    char pad[0x10];
    void* pNext;
};

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_BSMultiBoundNode(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    auto keepGoing = [](BSTScatterTableEntry* c, BSTScatterTableEntry* e) {
        return c < e && c->pNext == nullptr;
    };
    while (keepGoing(apStart, apEnd))
        apStart = (BSTScatterTableEntry*)((char*)apStart + 0x18);
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSMultiBoundNode

// @f4 0x1403db2d0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager {
// BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t Item;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSWaterCollisionManager

// @f4 0x1403db2f0  shared/tesforms/world/BGSCombinedCellGeometryDB.h:174
namespace ns_BGSCombinedCellGeometryDB_Data_GetPhysicsNode {
struct NiNode
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct Data
{
    char unk00[0x60];
    NiNode* PhysicsNode;
    void GetPhysicsNode(NiNode** slot);
};

void Data::GetPhysicsNode(NiNode** arOutNode)
{
    NiNode* previous = *arOutNode;
    NiNode* incoming = PhysicsNode;

    if (previous != incoming)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->m_uiRefCount);

        *arOutNode = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
            previous->DeleteThis();
    }
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetPhysicsNode

// @f4 0x1403db320  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_AutoWater {
// Returns the first pointer-sized field of the object. Name unknown.
struct BSTSmartPointer_BGSWaterCollisionManager_AutoWater
{
    void* pPtr;  // 00
};

void* BSTSmartPointer_GetPtr_AutoWater(const BSTSmartPointer_BGSWaterCollisionManager_AutoWater* apHolder)
{
    return apHolder->pPtr;
}
}   // namespace ns_BSTSmartPointer_GetPtr_AutoWater

// @f4 0x1403db330  bssystem/BSTSmartPointer.h:76
namespace ns_BSTSmartPointer_GetPtr_BSPrecomputedVisibility {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint64_t pPtr;
};

// Reads the value through argument 1.
uint64_t BSTSmartPointer_GetPtr_BSPrecomputedVisibility(Owner* p) { return p->pPtr; }
}   // namespace ns_BSTSmartPointer_GetPtr_BSPrecomputedVisibility

// @f4 0x1403db340  shared/tesforms/world/BGSCombinedCellGeometryDB.h:179
namespace ns_BGSCombinedCellGeometryDB_Data_GetRootNode {
struct Data;
struct Local8;

struct Member38_Object
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Data
{
	char pad00[0x38];
	Member38_Object k38;
    void GetRootNode(unsigned int auiArg1, unsigned __int64 auiArg2);
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC_2(void*, unsigned int, unsigned int);
void BSTScatterTableKernel_GetAt_NiPointer_NiNode(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void Data::GetRootNode(unsigned int aKey, unsigned __int64 arOutNode)
{
	Member38_Object* t = &k38;
	Local8 kLocal8;
	BSCRC32_GenerateCRC_2(&kLocal8, aKey, 0);
	BSTScatterTableKernel_GetAt_NiPointer_NiNode(t, t->u20, kLocal8.u0, &aKey, arOutNode);
}
}   // namespace ns_BGSCombinedCellGeometryDB_Data_GetRootNode

// @f4 0x1403db430  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_NiNode_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_NiNode_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiNode_Hash

// @f4 0x1403db450  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_bhkPhysicsSystem_Hash

// @f4 0x1403db470  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BGSWaterCollisionManager {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_BGSWaterCollisionManager(Context* context, Key** aKey)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *aKey, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BGSWaterCollisionManager

// @f4 0x1403db5d0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1403db720  gamebryo/corelibs/nimain/NiMatrix3.inl:491
namespace ns_NiMatrix3_MakeXRotation {
namespace DirectX {
void XMScalarSinCos(float* pSin, float* pCos, float Value);
}

extern "C" const __m128 DirectX_g_XMIdentityR0;
extern "C" const __m128 DirectX_g_XMNegateY;

struct XMMATRIX3_ { __m128 m_pEntry[3]; };
struct XMMATRIX_ { __m128 r[4]; };
extern "C" const __m128 DirectX_g_XMMaskX;

inline XMMATRIX_ XMMatrixRotationX_(float Angle)
{
    float fSinAngle;
    float fCosAngle;
    DirectX::XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 vSin = _mm_set_ss(fSinAngle);
    __m128 vCos = _mm_set_ss(fCosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX_ M;
    M.r[0] = DirectX_g_XMIdentityR0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DirectX_g_XMNegateY);
    M.r[2] = vCos;
    M.r[3] = DirectX_g_XMMaskX;
    return M;
}


class NiMatrix3 {
public:
    void MakeXRotation(float fAngle);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x1403db720
void NiMatrix3::MakeXRotation(float fAngle)
{
    XMMATRIX_ kRot = XMMatrixRotationX_(-fAngle);
    *(XMMATRIX3_*)this = *(XMMATRIX3_*)&kRot;
}
}   // namespace ns_NiMatrix3_MakeXRotation

// @f4 0x1403db790  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_LOADED_CELL_DATA {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void LOADED_CELL_DATA_AnimatedRefObjectArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
}
}   // namespace ns_BSTArray_MoveItems_LOADED_CELL_DATA

// @f4 0x1403db7c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_TESObjectCELL {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_TESObjectCELL(char* apThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_TESObjectCELL

// @f4 0x1403db7f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_MoveItems {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>

// BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>
struct NiPointerTESObjectREFRArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerTESObjectREFRArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_MoveItems

// @f4 0x1403db820  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_CollectedObjectData {
void BSTBTreePolicy_MoveToNode_CollectedObjectData(int64_t apDestNode,uint32_t auiDestIndex,int64_t apSourceNode,uint64_t auiSourceIndex,uint32_t auiCount)

{

  if (auiCount != 0) {

    memcpy_s((void*)((uint64_t)auiDestIndex * 0x10 + apDestNode), (size_t)((uint64_t)auiCount << 4), (const void*)((auiSourceIndex & 0xffffffff) * 0x10 + apSourceNode), (size_t)((uint64_t)auiCount << 4));

    memcpy_s((void*)(apDestNode + ((uint64_t)auiDestIndex + 0x15) * 8), (size_t)((uint64_t)auiCount * 8), (const void*)((auiSourceIndex & 0xffffffff) * 8 + 0xa8 + apSourceNode), (size_t)((uint64_t)auiCount * 8));

  }

  return;

}
}   // namespace ns_BSTBTreePolicy_MoveToNode_CollectedObjectData

// @f4 0x1403db8c0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:43
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESObjectCELL_TESObjectCELL_NewItem

// @f4 0x1403db900  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_CollectedObjectData {
struct FreeNode;

void* BSTObjectArenaScrapAlloc_Allocate(void* allocator, uint32_t size);

struct FreeNode
{
    uint8_t unk00[0xA0];
    FreeNode* next;
    uint8_t unk00A8[0x50];
    uint32_t uiUsedEntries;
};

struct NodePool
{
    uint8_t unk00[0x0C];
    uint32_t uiAllocatedSize;
    uint8_t unk10[0x08];
    FreeNode* pAvailNodes;
};

FreeNode* BSTBTreePolicy_NewNode_CollectedObjectData(NodePool* pool)
{
    FreeNode* presult = pool->pAvailNodes;

    if (presult != 0)
    {
        pool->pAvailNodes = presult->next;
    }
    else
    {
        presult = (FreeNode*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x100);
        pool->uiAllocatedSize += 10;
    }

    presult->next = 0;
    presult->uiUsedEntries = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_CollectedObjectData

// @f4 0x1403db950  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSMultiBoundNode_BSPointerHandle

// @f4 0x1403db960  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiNode_TESObjectREFR

// @f4 0x1403db970  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkPhysicsSystem_BSTScatterTableScrapAllocator()
{
}

// @f4 0x1403db980  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_NiNode

// @f4 0x1403db990  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_TESForm

// @f4 0x1403db9a0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_BSMultiBoundNode

// @f4 0x1403db9b0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager {
void BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSWaterCollisionManager

// @f4 0x1403db9c0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd {
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403db9d0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0x3000); }
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403db9e0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd(Obj* apPage) { return (Obj*)(apPage + 0xc00); }
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd

// @f4 0x1403db9f0  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd {
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEnd

// @f4 0x1403dba00  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSLeafAnimNode {
void* BSTObjectArena_PageEnd_BSLeafAnimNode(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEnd_BSLeafAnimNode

// @f4 0x1403dba10  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1403dba20  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_NiPointer_TESObjectREFR(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}

// @f4 0x1403dba30  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_TESObjectREFR_64(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}

// @f4 0x1403dba40  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT {
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_PageEndT

// @f4 0x1403dba50  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_hknpBodyCinfo {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEndT_hknpBodyCinfo(Obj* apPage) { return (Obj*)(apPage + 0xc00); }
}   // namespace ns_BSTObjectArena_PageEndT_hknpBodyCinfo

// @f4 0x1403dba60  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT {
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_PageEndT

// @f4 0x1403dba70  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_BSLeafAnimNode {
void* BSTObjectArena_PageEndT_BSLeafAnimNode(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_BSLeafAnimNode

// @f4 0x1403dba80  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1403dba90  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1403dbaa0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_NiPointer_TESObjectREFR {
void* BSTObjectArena_PageEndT_NiPointer_TESObjectREFR(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x100);
}
}   // namespace ns_BSTObjectArena_PageEndT_NiPointer_TESObjectREFR

// @f4 0x1403dbab0  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_TESObjectREFR_64(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}

// @f4 0x1403dbac0  shared/tesforms/world/TESObjectCELL.cpp:9955
extern "C" {
    void TESObjectCELL_UpdateAllDecals(void* param);
}

int32_t DecalApplier_ProcessEvent(void* self, void** arEvt)
{
    void* ptr = *arEvt;

    if (ptr != nullptr)
    {
        TESObjectCELL_UpdateAllDecals(ptr);
        return Continue;
    }

    return Continue;
}

// @f4 0x1403dbb40  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle {
struct BSTBTreePolicy_Node
{
    uint32_t Entries[8];
    BSTBTreePolicy_Node* pNodes[9];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint64_t pScrapHeap;
    uint64_t unk08;
    BSTBTreePolicy_Node* pRoot;
};

bool BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle(BSTBTreePolicy* tree, const layout::BSPointerHandle_TESObjectREFR* arKey)
{
    if (tree->pRoot)
    {
        BSTBTreePolicy_Node* node = tree->pRoot;
        bool found = false;
        do
        {
            uint32_t count = node->uiUsedEntries;
            uint32_t lo = 0;
            uint32_t hi = count;
            if (count)
            {
                do
                {
                    uint32_t mid = (hi + lo) >> 1;
                    if (arKey->iBits <= node->Entries[mid])
                        hi = mid;
                    else
                        lo = mid + 1;
                } while (lo < hi);
                if (hi < count && node->Entries[hi] == arKey->iBits)
                {
                    found = true;
                    break;
                }
            }
            node = node->pNodes[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_BSPointerHandle

// @f4 0x1403dc250  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_NiNode_TESObjectREFR {
// BSTScatterTableBase_Rehash_NiNode_TESObjectREFR: grows a hash map. Doubles its capacity (8 when empty), allocates and clears a
// new entry block, re-inserts every occupied entry of the old block by its key's hash, and
// frees the old block.

struct HashCode
{
    unsigned int value;
};

void BSCRC32_GenerateCRC_uint64(HashCode* a_out, void* a_key, int a_unk);

struct ScrapAllocator;

void* ScrapHeap_Allocate(ScrapAllocator* a_allocator, unsigned __int64 a_size, unsigned int a_alignment);
void ScrapHeap_Deallocate(ScrapAllocator* a_allocator, void* a_block);

struct BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr
{
    void* Key;
    void* Value;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pNext;
};

struct BSTScatterTableBase
{
    void BSTScatterTableBase_Rehash_NiNode_TESObjectREFR();
    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* a_entries, unsigned int a_hash, BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* a_entry);

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;
    ScrapAllocator* pThreadScrapHeap;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* pTable;
};

void BSTScatterTableBase::BSTScatterTableBase_Rehash_NiNode_TESObjectREFR()
{
    unsigned int oldCapacity = uiSize;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* poldTable = pTable;
    unsigned int uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* newEntries = static_cast<BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr*>(ScrapHeap_Allocate(pThreadScrapHeap, uinewsize * sizeof(BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr), 0x10));
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = newEntries;
    uiLastFree = uinewsize;
    if (newEntries) {
        BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* entry = newEntries;
        for (unsigned int i = uinewsize; i != 0; --i) {
            entry->pNext = 0;
            ++entry;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_NiNode_ptr_TESObjectREFR_ptr* entry = poldTable;
        unsigned int uioldsize = oldCapacity;
        while (uioldsize) {
            --uioldsize;
            if (entry->pNext) {
                HashCode hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(pTable, hash.value, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_NiNode_TESObjectREFR

// @f4 0x1403dc320  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator {
// Element of the hashed array (0x18 bytes).
struct BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr {
    void* Key;
    void* Value;
    void* pNext;
};

// Stand-in (Q5 flagged until include/ has the class).
class BSTScatterTableBase {
public:
    uint32_t unk00;         // +0x00
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08
    uint32_t uiLastFree;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* pThreadScrapHeap;              // +0x18 allocator context
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* pTable;     // +0x20 data

    void BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem(BSTScatterTableBase*, BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr*, int, BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr*);
extern void ScrapHeap_Deallocate(void*, void*);

void BSTScatterTableBase::BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator()
{
    uint32_t count = uiSize;
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* poldTable = pTable;
    uint32_t uinewsize = count ? count * 2 : 8;
    BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* data = (BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr*)ScrapHeap_Allocate(pThreadScrapHeap, (uint64_t)uinewsize * sizeof(BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr), 16);
    uiSize = uinewsize;
    uiFree = uinewsize;
    pTable = data;
    uiLastFree = uinewsize;
    if (data) {
        BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* q = data;
        for (uint32_t i = uinewsize; i != 0; --i) {
            q->pNext = 0;
            ++q;
        }
    }
    if (poldTable) {
        BSTScatterTableEntry_bhkPhysicsSystem_ptr_bhkPhysicsSystem_ptr* pentry = poldTable;
        uint32_t uioldsize = count;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem(this, pTable, h, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator

// @f4 0x1403dc3f0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BGSWaterCollisionManager {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectCELL_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BGSWaterCollisionManager(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectCELL_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSWaterCollisionManager
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403dc5c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Remove {
void BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_Remove

// @f4 0x1403dc620  bscore/BSTArray.inl:1040
void BSTArray_Remove_TESObjectCELL(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}

// @f4 0x1403dc690  bscore/BSTArray.inl:1040
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove {
struct NiRefObject {
    virtual void Vfunc0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Counted {
    char pad[0x20];
    NiRefObject ref;
};

static void Release(NiRefObject* r)
{
    if ((_InterlockedDecrement(&r->refCount) & 0x3ff) == 0) {
        r->DeleteThis();
    }
}

struct BSTArray_NiPointer_TESObjectREFR {
    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);

    Counted** pBuffer;
    uint32_t iAllocSize;
    char pad0c[4];
    uint32_t iSize;
};

void BSTArray_NiPointer_TESObjectREFR::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == iSize) {
        Counted** p = pBuffer;
        if (p) {
        if (iSize) {
            uint64_t n = iSize;
            do {
                if (*p) { Release(&(*p)->ref); }
                ++p;
            } while (--n);
        }
            iSize = 0;
        }
    } else {
        Counted** q = pBuffer + aiIndex;
        if (aiHowMany) {
            uint64_t n = aiHowMany;
            do {
                if (*q) { Release(&(*q)->ref); }
                ++q;
            } while (--n);
        }
        ((BSTArrayBase*)&iSize)->MoveItems(pBuffer, aiIndex, aiIndex + aiHowMany, iSize - aiIndex - aiHowMany, 8);
        iSize -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_Remove

// @f4 0x1403dc790  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSWaterCollisionManager {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSWaterCollisionManager(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSWaterCollisionManager

// @f4 0x1403dc7b0  gamebryo/corelibs/nimain/nitpointerlistbase.inl:16
namespace ns_NiTPointerListBase_RemoveAll_TESObjectCELL {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct NiTPointerListBase {
    void* m_pkHead;
    void* m_pkTail;
    uint32_t m_kAllocator;
};

struct NiTListItem_TESObjectCELL_ptr {
    NiTListItem_TESObjectCELL_ptr* m_pkNext;
    uint64_t m_pkPrev;
    uint64_t m_element;
};

extern "C" void NiTPointerListBase_RemoveAll_TESObjectCELL(NiTPointerListBase* self)
{
    NiTListItem_TESObjectCELL_ptr* pkCurr = static_cast<NiTListItem_TESObjectCELL_ptr*>(self->m_pkHead);
    if (pkCurr != nullptr) {
        do {
            NiTListItem_TESObjectCELL_ptr* pkDel = pkCurr;
            pkCurr = pkCurr->m_pkNext;
            pkDel->m_element = 0;
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkDel, false);
        } while (pkCurr != nullptr);
    }
    self->m_kAllocator = 0;
    self->m_pkHead = nullptr;
    self->m_pkTail = nullptr;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_TESObjectCELL

// @f4 0x1403dc830  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_LOADED_CELL_DATA {
struct BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject {
    BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(void** p) : pCurrent(p) {}
    BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(const BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject() {}

    void** pCurrent;
};

struct PointerArray {
    BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject BSTArray_RemoveAt_LOADED_CELL_DATA(BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject pos);

    uint32_t IndexOf(BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject it) { return (uint32_t)(it.pCurrent - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject PointerArray::BSTArray_RemoveAt_LOADED_CELL_DATA(BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(0);
    }
    return BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(Data() + index);
}
}   // namespace ns_BSTArray_RemoveAt_LOADED_CELL_DATA

// @f4 0x1403dc8d0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESObjectCELL {
struct AttachedRefData;
struct BSTArray { char pad00[0x8]; void* pBuffer; char pad10[0x8]; unsigned int iSize; };   // the members used here
struct BSTArrayIterator { const AttachedRefData* pCurrent; };   // the members used here

void BSTArrayBase_MoveItems(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t, uint32_t);

uint8_t * BSTArray_RemoveAt_TESObjectCELL(BSTArray* self,uint8_t *a1,BSTArrayIterator* aWhere)
{
    uint8_t *v1;
    uint32_t v2;
    struct { uint64_t v; } w_v3;

    v1 = reinterpret_cast<uint8_t*>(self->pBuffer);
    w_v3.v = (reinterpret_cast<int64_t>(aWhere->pCurrent) - (int64_t)v1) >> 4;
    v2 = (uint32_t)w_v3.v;
    if (self->iSize == 1) {
        if (v1 != (uint8_t *)0x0) {
            self->iSize = 0;
        }
    }
    else {
        BSTArrayBase_MoveItems((uint8_t *)(reinterpret_cast<uint8_t*>(self) + 0x18),v1,v2,v2 + 1, (self->iSize - v2) - 1,0x10);
        self->iSize = self->iSize + -1;
    }
    if (self->iSize == 0) {
        *(int64_t *)a1 = 0;
    }
    else {
        *(uint64_t *)a1 = (w_v3.v & 0xffffffff) * 0x10 + reinterpret_cast<int64_t>(self->pBuffer);
    }
    return a1;
}
}   // namespace ns_BSTArray_RemoveAt_TESObjectCELL

// @f4 0x1403dc970  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_TESObjectREFR {

// The packed index and age of a handle.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};


// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : pCurrent(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    T* pCurrent;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.pCurrent - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1403dc970
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > >);
}   // namespace ns_BSTArray_RemoveAt_TESObjectREFR

// @f4 0x1403dca10  bscore/BSTArray.inl:1076
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt {


// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : pCurrent(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    T* pCurrent;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.pCurrent - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1403dca10
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<TESObjectREFR> > BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<TESObjectREFR> >);
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveAt

// @f4 0x1403dca90  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_BGSWaterCollisionManager {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTSetBase_RemoveElement_BGSWaterCollisionManager(UnkOwner* owner, uint64_t* arElem)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *arElem, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(table, table->unk20, hash, arElem, &result);
}
}   // namespace ns_BSTSetBase_RemoveElement_BGSWaterCollisionManager

// @f4 0x1403dcae0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator {
struct BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject {
    BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(void** p) : pCurrent(p) {}
    BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(const BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject() {}

    void** pCurrent;
};

struct PointerArray {
    BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator(BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject pos);

    uint32_t IndexOf(BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject it) { return (uint32_t)(it.pCurrent - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject PointerArray::BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator(BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(0);
    }
    return BSTArrayIterator_LOADED_CELL_DATA_AnimatedRefObject(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayIterator

// @f4 0x1403dcb70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint {
struct LOADED_CELL_DATA_AnimatedRefObject;  // LOADED_CELL_DATA::AnimatedRefObject

// BSTArray<LOADED_CELL_DATA::AnimatedRefObject, BSTArrayHeapAllocator>
struct LOADED_CELL_DATA_AnimatedRefObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void LOADED_CELL_DATA_AnimatedRefObjectArray::BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, 8  /* sizeof(LOADED_CELL_DATA::AnimatedRefObject) */);
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LOADED_CELL_DATA_AnimatedRefObject_uint

// @f4 0x1403dcbd0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_RunAnimationsParams {
class ScrapHeap;
namespace {
struct AttachedRefData {
    unsigned char storage[16];
};
}

template<class T> class BSTArrayIterator {
public:
    T* pCurrent;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            pCurrent = 0;
        else
            pCurrent = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.pCurrent - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<AttachedRefData, BSScrapArrayAllocator> AttachedRefDataArray;
typedef BSTArrayIterator<AttachedRefData> AttachedRefDataIterator;

template<>
// src: PC_PDB_2019 0x1403dcbd0
AttachedRefDataIterator AttachedRefDataArray::RemoveFast(AttachedRefDataIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(AttachedRefData));
    --size;
    return AttachedRefDataIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_RunAnimationsParams

// @f4 0x1403dcc60  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TESObjectCELL_RunAnimations {
struct BSTArray { char pad00[0x8]; void* pBuffer; };   // the members used here

void BSTArray_RemoveFast_TESObjectCELL(BSTArray* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    BSTArray* raw = self;
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<uint8_t*>(raw) + 0x18);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    base->MoveItems(raw->pBuffer, aiIndex, base->size - moveCount, moveCount, 0x10);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectCELL_RunAnimations

// @f4 0x1403dccc0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTArrayIterator {
template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

template<class T> class BSTArrayIterator {
public:
    T* pCurrent;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            pCurrent = 0;
        else
            pCurrent = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.pCurrent - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<ReferenceHandle, BSTArrayHeapAllocator> ReferenceHandleArray;
typedef BSTArrayIterator<ReferenceHandle> ReferenceHandleIterator;

template<>
// src: PC_PDB_2019 0x1403dccc0
ReferenceHandleIterator ReferenceHandleArray::RemoveFast(ReferenceHandleIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    MoveItems(GetData(), index, size - moved, moved, sizeof(ReferenceHandle));
    --size;
    return ReferenceHandleIterator(*this, index);
}
}   // namespace ns_BSTArray_RemoveFast_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTArrayIterator

// @f4 0x1403dcd50  bscore/BSTArray.inl:1121
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t m_pObject;
};

class BSTArrayIterator_NiPointer_TESObjectREFR
{
public:
    BSTArrayIterator_NiPointer_TESObjectREFR() : pCurrent(0) {}
    BSTArrayIterator_NiPointer_TESObjectREFR(Item* apItem) : pCurrent(apItem) {}
    BSTArrayIterator_NiPointer_TESObjectREFR(const BSTArrayIterator_NiPointer_TESObjectREFR& arOther) : pCurrent(arOther.pCurrent) {}

    Item* pCurrent;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(BSTArrayIterator_NiPointer_TESObjectREFR aWhere)
    {
        return static_cast<unsigned int>(aWhere.pCurrent - pData);
    }

    BSTArrayIterator_NiPointer_TESObjectREFR At(unsigned int auiIndex)
    {
        if (empty())
            return BSTArrayIterator_NiPointer_TESObjectREFR();
        return BSTArrayIterator_NiPointer_TESObjectREFR(pData + auiIndex);
    }

    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(unsigned int auiIndex, unsigned int auiHowMany);
    BSTArrayIterator_NiPointer_TESObjectREFR BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_NiPointer_TESObjectREFR aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

BSTArrayIterator_NiPointer_TESObjectREFR Array::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_NiPointer_TESObjectREFR aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator

// @f4 0x1403dcdc0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        const long countMask = 0x3ff;
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & countMask) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    const void* formVtable;
    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t formRuntimeData;
    NiRefObject handle;
};

struct NiPointer_TESObjectREFR
{
    ObjectReference* m_pObject;

    void Release()
    {
        if (m_pObject)
            m_pObject->handle.Release();
    }
};

struct ReferenceArrayStorage
{
    NiPointer_TESObjectREFR* pBuffer;
    uint32_t iAllocSize;
};

struct BSTArray_NiPointer_TESObjectREFR
{
    ReferenceArrayStorage storage;
    uint32_t iSize;

    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t first, uint32_t count);
};

void BSTArrayBase_MoveItems(uint32_t* size, NiPointer_TESObjectREFR* entries, uint32_t first,
                   uint32_t last, uint32_t shift, uint32_t stride);

void BSTArray_NiPointer_TESObjectREFR::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint(uint32_t aiIndex, uint32_t aiHowMany)
{
    const uint32_t trailing = iSize - aiIndex - aiHowMany;
    const uint32_t iitemsToMove = trailing < aiHowMany ? trailing : aiHowMany;
    NiPointer_TESObjectREFR* entry = storage.pBuffer + aiIndex;
    if (aiHowMany)
    {
        size_t remaining = aiHowMany;
        do
        {
            entry->Release();
            ++entry;
        } while (--remaining);
    }
    BSTArrayBase_MoveItems(&iSize, storage.pBuffer, aiIndex, iSize - iitemsToMove,
                  iitemsToMove, sizeof(NiPointer_TESObjectREFR));
    iSize -= aiHowMany;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_RemoveFast_uint

// @f4 0x1403dce90  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_64 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x08];
    Node* pHead;
    Node** ppTail;
    Node* pCurr;
    Node* pAvail;
    void* pCurrAddPos;
    Node* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* object, Node* node);

void BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_64(BSTObjectArena* object, bool abFreeMemory)
{
    Node* node = object->pHead;
    Node* next = node->unknown200;
    if (node == object->pCurr)
    {
        object->ppTail = &object->pHead;
        object->pCurrAddPos = NULL;
        object->pCurrHeadPos = NULL;
        object->pCurr = NULL;
    }
    else
    {
        object->pCurrHeadPos = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->pHead = next;
    }
    else
    {
        node->unknown200 = object->pAvail;
        Node* previousHead = object->pHead;
        object->pHead = next;
        object->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_bhkNPCollisionObject_64

// @f4 0x1403dcf10  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CollectedObjectData {
// src: PDB 1.10.155
// BSTObjectArena<`anonymous namespace'::CollectedObjectData,BSTObjectArenaScrapAlloc,64>::RemoveHeadPage

void BSTObjectArenaScrapAlloc_Deallocate(void* a_arena, void* a_page); // src: PDB 1.10.155 (BSTObjectArenaScrapAlloc::Deallocate)

struct BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page
{
	char cBuffer[0x3000]; // 00
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pNext; // 3000
};

struct BSTObjectArena_RemoveHeadPage_CollectedObjectData_Arena
{
	void* pScrapHeap; // 00
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pHead; // 08
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page** ppTail; // 10
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pCurr; // 18
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pAvail; // 20
	char* pCurrAddPos; // 28
	char* pCurrHeadPos; // 30
};

void BSTObjectArena_RemoveHeadPage_CollectedObjectData(BSTObjectArena_RemoveHeadPage_CollectedObjectData_Arena* a_this, bool abFreeMemory)
{
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page** p_pHead = &a_this->pHead;
	BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* pHead = a_this->pHead;
	char* cBuffer = pHead->pNext->cBuffer;

	if (pHead == a_this->pCurr)
	{
		a_this->ppTail = p_pHead;
		a_this->pCurrAddPos = 0;
		a_this->pCurrHeadPos = 0;
		a_this->pCurr = 0;
	}
	else
	{
		a_this->pCurrHeadPos = cBuffer;
	}

	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(a_this, pHead);
		*p_pHead = (BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page*)cBuffer;
	}
	else
	{
		pHead->pNext = a_this->pAvail;
		BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page* v6 = *p_pHead;
		*p_pHead = (BSTObjectArena_RemoveHeadPage_CollectedObjectData_Page*)cBuffer;
		a_this->pAvail = v6;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CollectedObjectData

// @f4 0x1403dcf90  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_hknpBodyCinfo {
struct Page {
    char data[0xc00];
    Page* next;
};

struct BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32 {
    void* pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    void* pCurrAddPos;
    Page* pCurrHeadPos;

    void BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(bool release);
};

void ScrapHeap_Deallocate(void* alloc, void* page) throw();

void BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32::BSTObjectArena_RemoveHeadPage_hknpBodyCinfo(bool abFreeMemory)
{
    Page* page = pHead;
    Page* next = page->next;
    if (page == pCurr) {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    } else {
        pCurrHeadPos = next;
    }
    if (abFreeMemory) {
        ScrapHeap_Deallocate(pScrapHeap, page);
        pHead = next;
    } else {
        page->next = pAvail;
        Page* old = pHead;
        pHead = next;
        pAvail = old;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_hknpBodyCinfo

// @f4 0x1403dd010  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_Actor_64 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64
{
    uint8_t unknown000[0x08];
    Node* pHead;
    Node** ppTail;
    Node* pCurr;
    Node* pAvail;
    void* pCurrAddPos;
    Node* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64* object, Node* node);

void BSTObjectArena_RemoveHeadPage_Actor_64(BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64* object, bool abFreeMemory)
{
    Node* node = object->pHead;
    Node* next = node->unknown200;
    if (node == object->pCurr)
    {
        object->ppTail = &object->pHead;
        object->pCurrAddPos = NULL;
        object->pCurrHeadPos = NULL;
        object->pCurr = NULL;
    }
    else
    {
        object->pCurrHeadPos = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->pHead = next;
    }
    else
    {
        node->unknown200 = object->pAvail;
        Node* previousHead = object->pHead;
        object->pHead = next;
        object->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Actor_64

// @f4 0x1403dd090  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSLeafAnimNode {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSLeafAnimNode(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSLeafAnimNode

// @f4 0x1403dd110  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSTriShape {
void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_BSTriShape(NodeQueue* queue, bool abFreeMemory)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (abFreeMemory)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTriShape

// @f4 0x1403dd190  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR {
struct QueueBlock
{
    uint8_t payload[0x100];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BSTObjectArena
{
    QueueBlockPool* pScrapHeap;
    QueueBlock* pHead;
    QueueBlock** ppTail;
    QueueBlock* pCurr;
    QueueBlock* pAvail;
    QueueBlock* pCurrAddPos;
    QueueBlock* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR(BSTObjectArena* queue, bool abFreeMemory)
{
    QueueBlock*& head = queue->pHead;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->pCurr)
    {
        queue->ppTail = &head;
        queue->pCurrAddPos = 0;
        queue->pCurrHeadPos = 0;
        queue->pCurr = 0;
    }
    else
    {
        queue->pCurrHeadPos = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->pAvail;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->pAvail = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_NiPointer_TESObjectREFR

// @f4 0x1403dd210  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectREFR_64 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x08];
    Node* pHead;
    Node** ppTail;
    Node* pCurr;
    Node* pAvail;
    void* pCurrAddPos;
    Node* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* object, Node* node);

void BSTObjectArena_RemoveHeadPage_TESObjectREFR_64(BSTObjectArena* object, bool abFreeMemory)
{
    Node* node = object->pHead;
    Node* next = node->unknown200;
    if (node == object->pCurr)
    {
        object->ppTail = &object->pHead;
        object->pCurrAddPos = NULL;
        object->pCurrHeadPos = NULL;
        object->pCurr = NULL;
    }
    else
    {
        object->pCurrHeadPos = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->pHead = next;
    }
    else
    {
        node->unknown200 = object->pAvail;
        Node* previousHead = object->pHead;
        object->pHead = next;
        object->pAvail = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_TESObjectREFR_64

// @f4 0x1403dd290  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BGSWaterCollisionManager {
struct BSTScatterTableBase
{
    void* header[4];
    void* pTable;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(BSTScatterTableBase* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(BSTScatterTableBase* table, const char** aKey)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSWaterCollisionManager(table, table->pTable, hash, aKey, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSWaterCollisionManager

// @f4 0x1403dd2e0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve {
void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_TESObjectCELL_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1403dd370  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x200];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    uint64_t pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x200) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_Reserve

// @f4 0x1403dd400  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x3000];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** ppTail;
    Block* pCurr;
    Block* pAvail;
    unsigned char* pCurrAddPos;
    Block* pCurrHeadPos;
    unsigned int Size;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->pCurr;
    if (block == 0 || pool->pCurrAddPos == block->data + 0x3000)
    {
        Block* fresh = pool->pAvail;
        if (fresh != 0)
        {
            pool->pAvail = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x3008);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->ppTail;
            *oldTail = fresh;
            pool->ppTail = link;
        }
        pool->pCurr = fresh;
        pool->pCurrAddPos = fresh->data;
        if (pool->pCurrHeadPos == 0)
        {
            pool->pCurrHeadPos = fresh;
        }
    }
    unsigned char* presult = pool->pCurrAddPos;
    ++pool->Size;
    pool->pCurrAddPos = presult + 0xc0;
    return presult;
}
}   // namespace ns_BSTObjectArena_CollectedObjectData_BSTObjectArenaScrapAlloc_64_Reserve

// @f4 0x1403dd490  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve {
void* ScrapHeap_Allocate(void* heap, size_t size, size_t align);

struct BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32 {
    void* pScrapHeap;
    uint64_t pHead;
    uint8_t** ppTail;
    uint8_t* pCurr;
    uint8_t* pAvail;
    uint8_t* pCurrAddPos;
    uint8_t* pCurrHeadPos;
    int32_t Size;

    uint8_t* Next();
};

uint8_t* BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32::Next()
{
    if (!pCurr || pCurrAddPos == pCurr + 0xc00) {
        uint8_t* block = pAvail;
        if (block) {
            pAvail = *(uint8_t**)(block + 0xc00);
        } else {
            block = (uint8_t*)ScrapHeap_Allocate(pScrapHeap, 0xc08, 0x10);
        }
        if (block) {
            uint8_t** link = (uint8_t**)(block + 0xc00);
            *link = 0;
            *ppTail = block;
            ppTail = link;
        }
        pCurr = block;
        pCurrAddPos = block;
        if (!pCurrHeadPos) {
            pCurrHeadPos = block;
        }
    }
    uint8_t* presult = pCurrAddPos;
    ++Size;
    pCurrAddPos = presult + 0x60;
    return presult;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_Reserve

// @f4 0x1403dd520  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page {
    char cBuffer[0x200];
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* pNext;
};
struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64 {
    uint64_t pScrapHeap;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* pHead;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page** ppTail;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* pCurr;
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve(BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64* q) {
    BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x200) {
        BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Page*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_Reserve

// @f4 0x1403dd5b0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSLeafAnimNode {
struct Entry
{
    uintptr_t value;
};

struct EntryBlock
{
    Entry entries[32];
    EntryBlock* next;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    EntryBlock* pHead;
    EntryBlock** ppTail;
    EntryBlock* pCurr;
    EntryBlock* pAvail;
    Entry* pCurrAddPos;
    EntryBlock* pCurrHeadPos;
    uint32_t Size;
};

EntryBlock* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena* pool, size_t size);

Entry* BSTObjectArena_Reserve_BSLeafAnimNode(BSTObjectArena* pool)
{
    if (!pool->pCurr || pool->pCurrAddPos == pool->pCurr->entries + 32)
    {
        EntryBlock* block = pool->pAvail;
        if (block)
            pool->pAvail = block->next;
        else
            block = BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(EntryBlock));

        if (block)
        {
            block->next = 0;
            *pool->ppTail = block;
            pool->ppTail = &block->next;
        }

        pool->pCurr = block;
        pool->pCurrAddPos = block ? block->entries : 0;
        if (!pool->pCurrHeadPos)
            pool->pCurrHeadPos = block;
    }

    ++pool->Size;
    return pool->pCurrAddPos++;
}
}   // namespace ns_BSTObjectArena_Reserve_BSLeafAnimNode

// @f4 0x1403dd640  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve {
struct Chunk
{
    void* items[32];            // 0x00
    Chunk* next;      // 0x100
};

void* BSTObjectArenaScrapAlloc_Allocate(void* self, size_t size);

class BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32
{
public:
    void** BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve();

    char pad00[0x10];
    Chunk** ppTail;     // 0x10
    Chunk* pCurr;   // 0x18
    Chunk* pAvail;  // 0x20
    void** pCurrAddPos;              // 0x28
    Chunk* pCurrHeadPos;     // 0x30
    uint32_t Size;             // 0x38
};

void** BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32::BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve()
{
    if (!pCurr || pCurrAddPos == (void**)&pCurr->next)
    {
        Chunk* chunk = pAvail;
        if (chunk)
            pAvail = chunk->next;
        else
            chunk = (Chunk*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Chunk));
        if (chunk)
        {
            chunk->next = 0;
            *ppTail = chunk;
            ppTail = &chunk->next;
        }
        pCurr = chunk;
        pCurrAddPos = (void**)chunk;
        if (!pCurrHeadPos)
            pCurrHeadPos = chunk;
    }
    void** slot = pCurrAddPos;
    ++Size;
    pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1403dd6d0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_NiPointer_TESObjectREFR {
// A block of a block queue: 32 slots, then the link to the next block.
struct BSTObjectArena_Page {
    void* cBuffer[32];
    BSTObjectArena_Page* pNext;
};

// A queue stored in a chain of fixed-size blocks, with used blocks kept for reuse.
struct BSTObjectArena {
    void* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);
    void** BSTObjectArena_Reserve_NiPointer_TESObjectREFR();

    void* pScrapHeap;
    void* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    void** pCurrAddPos;
    void** pCurrHeadPos;
    uint32_t Size;
};

// Reserves the next slot at the back of the queue and returns it. When the current block is full (or there is
// none yet) a spare block is reused or a new one allocated and linked to the end of the chain.
void** BSTObjectArena::BSTObjectArena_Reserve_NiPointer_TESObjectREFR()
{
    if (!pCurr || pCurrAddPos == pCurr->cBuffer + 32) {
        BSTObjectArena_Page* block = pAvail;
        if (block) {
            pAvail = block->pNext;
        } else {
            block = static_cast<BSTObjectArena_Page*>(BSTObjectArenaScrapAlloc_Allocate(sizeof(BSTObjectArena_Page)));
        }
        if (block) {
            block->pNext = 0;
            *ppTail = block;
            ppTail = &block->pNext;
        }
        pCurr = block;
        pCurrAddPos = block->cBuffer;
        if (!pCurrHeadPos) {
            pCurrHeadPos = block->cBuffer;
        }
    }
    void** slot = pCurrAddPos;
    ++Size;
    pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_NiPointer_TESObjectREFR

// @f4 0x1403dd760  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_TESObjectREFR_64 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0x200];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    uint64_t pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_TESObjectREFR_64(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0x200) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x8;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_TESObjectREFR_64

// @f4 0x1403dd840  bscore/BSTArray.inl:451
namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_CELLJobs_AnimatedRefJobData_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1403dd880  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_TESObjectCELL {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_TESObjectCELL(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_TESObjectCELL(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 16);
}
}   // namespace ns_BSTArray_SetAllocSize_TESObjectCELL

// @f4 0x1403dd8c0  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1403dd940  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_NiNode_TESObjectREFR(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2

// @f4 0x1403dda90  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_bhkPhysicsSystem_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_bhkPhysicsSystem

// @f4 0x1403ddbe0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_2 {
struct BSTScatterTableEntry
{
    uint64_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESObjectCELL_2(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectCELL_2

// @f4 0x1403ddd80  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint_TESObjectCELL {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8;
    int mc;
    void* m10;
    Object2* m18;
};

struct Object2
{
    uint8_t pad0[0xa0];
    void* ma0;
};

struct Object3
{
    uint8_t pad0[0xa0];
    void* ma0;
    uint8_t pada8[0x50];
    int mf8;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    uint8_t pad10[0x90];
    void* ma0;
    void* ma8;
    uint8_t padb0[0x48];
    int mf8;
};

struct StackObj50
{
    int Entry_Key;
    uint8_t pad4[0x4];
    void* Entry_pValue;
    void* pNode;
};

struct StackObj40
{
    void* rHandler;
    int uiUniqueKey;
};

unsigned char BSTBTreePolicy_InsertEntry_TESObjectCELL(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_uint_TESObjectCELL(Object* arKey, void* arValue, void* apArg1)
{
    int tmp4;
    StackObj40 tmp2;
    StackObj50 tmp3;
    char tmp;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x100);
            arKey->mc += 0xa;
            value4 = (Object3*)result;
        }
        value4->mf8 = 0;
        arKey->m10 = value4;
        value4->ma0 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.rHandler = &tmp;
    tmp3.Entry_Key = 0;
    tmp3.Entry_pValue = 0;
    tmp3.pNode = 0;
    tmp4 = 0;
    tmp2.uiUniqueKey = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_TESObjectCELL(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->ma0;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x100);
            arKey->mc += 0xa;
            value9 = (Object4*)result3;
        }
        value9->mf8 = 1;
        value9->ma0 = value5;
        value9->m0 = tmp3.Entry_Key;
        value9->m8 = tmp3.Entry_pValue;
        value9->ma8 = tmp3.pNode;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.uiUniqueKey;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint_TESObjectCELL

// @f4 0x1403dded0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL_2 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    void* m10; // +0x10
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x40];
    int m68; // +0x68
};

struct Object4
{
    int m0; // +0x0
    uint8_t pad4[0x1c];
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x38];
    int m68; // +0x68
};

struct BSTBTreePolicy_EntryAccum
{
    int Entry; // +0x0
    uint8_t pad4[0x4];
    void* pNode; // +0x8
};

struct BSTBTreePolicy_PreviousValueInvokedDetect
{
    void* rHandler; // +0x0
    int uiUniqueKey; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry_ExtraDataList(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_SetAtImpl_TESObjectCELL_2(Object* arKey, void* arValue, void* apArg1)
{
    char tmp;
    BSTBTreePolicy_PreviousValueInvokedDetect tmp2;
    BSTBTreePolicy_EntryAccum tmp3;
    int tmp4;
    if (arKey->m10 == 0)
    {
        Object3* value4;
        if (arKey->m18 != 0)
        {
            void* value = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value4 = (Object3*)result;
        }
        value4->m68 = 0;
        arKey->m10 = value4;
        value4->m20 = 0;
    }
    void* value5 = arKey->m10;
    tmp2.rHandler = &tmp;
    tmp3.Entry = 0;
    tmp3.pNode = 0;
    tmp4 = 0;
    tmp2.uiUniqueKey = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_ExtraDataList(arKey, value5, &tmp4, &tmp3, arValue, apArg1, &tmp2, 0);
    if (tmp4 != 0)
    {
        Object4* value9;
        if (arKey->m18 != 0)
        {
            void* value7 = arKey->m18;
            arKey->m18 = (Object2*)arKey->m18->m20;
            value9 = (Object4*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(arKey, 0x80);
            arKey->mc += 8;
            value9 = (Object4*)result3;
        }
        value9->m68 = 1;
        value9->m20 = value5;
        value9->m0 = tmp3.Entry;
        value9->m28 = tmp3.pNode;
        arKey->m10 = value9;
    }
    arKey->m8 += tmp2.uiUniqueKey;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_TESObjectCELL_2

// @f4 0x1403de000  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_NiNode_TESObjectREFR(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_NiNode_TESObjectREFR_TESObjectCELL_2

// @f4 0x1403de090  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bhkPhysicsSystem {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bhkPhysicsSystem(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkPhysicsSystem_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_bhkPhysicsSystem_BSTScatterTableScrapAllocator(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_bhkPhysicsSystem

// @f4 0x1403de120  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectCELL(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSWaterCollisionManager(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESObjectCELL_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESObjectCELL(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSWaterCollisionManager(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESObjectCELL_2

// @f4 0x1403de370  bscore/BSTArray.inl:380
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};


// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x1403de370
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bres) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}

template bool BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_SetSize

// @f4 0x1403de6c0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_CollectedObjectData {
// src: reasoned (16-byte entry)
struct CollectedObjectEntry
{
    uint64_t q[2];
};

// src: reasoned (two parallel fixed arrays)
struct Lists
{
    void BSTBTreePolicy_ShiftRight_CollectedObjectData(uint32_t index, uint32_t end);

    CollectedObjectEntry Entries[10];   // 0x00
    uint64_t        unkA0;
    void*           values[10];    // 0xA8
};

// Opens a gap at the index: moves the entries and values in [index, end) up by one.
void Lists::BSTBTreePolicy_ShiftRight_CollectedObjectData(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count)
    {
        memmove_s(Entries + auiStart + 1, count * sizeof(CollectedObjectEntry), Entries + auiStart, count * sizeof(CollectedObjectEntry));
        memmove_s(values + auiStart + 1, count * sizeof(void*), values + auiStart, count * sizeof(void*));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_CollectedObjectData

// @f4 0x1403de9e0  bsshader/BSShaderManager.h:277

// A callback that fills one slot from the packed index and a flag.
// src: reasoned name
typedef float (*SlotCallback)(int32_t index, bool flag);

// The callback the slots are filled from.  src: reasoned name
extern "C" SlotCallback BSShaderManager_pTimerFunction;

// The five computed slot values.  src: reasoned name
extern "C" float BSShaderManager_St_fTimerValues_0[5];

// The timing state updated after the slots.  src: reasoned names
extern "C" float BSShaderManager_St_fTimerValues_4;
extern "C" float BSShaderManager_St_fTimerValues_1;
extern "C" float BSShaderManager_St_fTimerValues_5;
extern "C" int32_t BSShaderManager_St_uiFrameCount;
extern "C" float BSShaderManager_St_fBoneTintingTiming;

// Fills the five slots and advances the timing counters.
// src: reasoned name
void BSShaderManager::UpdateTimers(bool abMenuMode)
{
    for (int32_t i = 0; i < 5; ++i) {
        float value;
        if (BSShaderManager_pTimerFunction != NULL)
            value = BSShaderManager_pTimerFunction(i, abMenuMode);
        else
            value = 0.0f;
        BSShaderManager_St_fTimerValues_0[i] = value;
    }

    BSShaderManager_St_fTimerValues_5 += BSShaderManager_St_fTimerValues_1;
    BSShaderManager_St_uiFrameCount = (int32_t)(int64_t)BSShaderManager_St_fTimerValues_4;
    BSShaderManager_St_fBoneTintingTiming += BSShaderManager_St_fTimerValues_1;
}


// @f4 0x1403dea80  bscore/BSSpinLock.h:112
namespace ns_BSSpinLock_Wait {
// The thread yield used while spinning.  src: reasoned name (Win32 import)
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Spins until the lock is free, then issues a full barrier.  src: reasoned name
void BSSpinLock_Wait(volatile BSSpinLock* self)
{
    uint32_t sleeper = 0;

    while (self->lockCount != 0)
    {
        if (sleeper < 10000)
        {
            ++sleeper;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }

    _mm_mfence();
}
}   // namespace ns_BSSpinLock_Wait

// @f4 0x1403debe0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct BSTObjectArena {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;

    CursorPair BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin();
};

inline CursorPair CursorBeginPair(BSTObjectArena* range) {
    void* cursor = range->pCurrAddPos;
    if (range->pCurr != nullptr) {
        void* limit = static_cast<char*>(range->pCurr) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(BSTObjectArena* range) {
    void* first = range->pHead != nullptr ? range->pCurrHeadPos : nullptr;
    return CursorPair(first, range->pHead);
}

CursorPair BSTObjectArena::BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin() {
    return pCurrHeadPos == pCurrAddPos ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_begin

// @f4 0x1403dec50  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin {
struct BSTObjectArena_Page
{
    uint8_t cBuffer[3072];
    BSTObjectArena_Page* pNext;
};

struct StreamIterator
{
    const uint8_t* position;
    const BSTObjectArena_Page* block;
};

struct BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32
{
    BSTObjectArena_Page* pScrapHeap;
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page* ppTail;
    BSTObjectArena_Page* pCurr;
    const uint8_t* pAvail;
    const uint8_t* pCurrAddPos;
    const uint8_t* pCurrHeadPos;

    StreamIterator BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin() const;
};

StreamIterator BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32::BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin() const
{
    StreamIterator endIterator;
    StreamIterator currentIterator;
    const StreamIterator* selected;
    if (pCurrHeadPos == pCurrAddPos)
    {
        const uint8_t* position = pCurrAddPos;
        if (pCurr && position >= pCurr->cBuffer + sizeof(pCurr->cBuffer) && pCurr->pNext)
            position = pCurr->pNext->cBuffer;

        endIterator.position = position;
        endIterator.block = 0;
        selected = &endIterator;
    }
    else
    {
        currentIterator.block = pHead;
        currentIterator.position = pHead ? pCurrHeadPos : 0;
        selected = &currentIterator;
    }
    return *selected;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_begin

// @f4 0x1403decc0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64 {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;

    CursorPair BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin();
};

inline CursorPair CursorBeginPair(BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64* range) {
    void* cursor = range->pCurrAddPos;
    if (range->pCurr != nullptr) {
        void* limit = static_cast<char*>(range->pCurr) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64* range) {
    void* first = range->pHead != nullptr ? range->pCurrHeadPos : nullptr;
    return CursorPair(first, range->pHead);
}

CursorPair BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64::BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin() {
    return pCurrHeadPos == pCurrAddPos ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_begin

// @f4 0x1403ded30  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_begin_BSLeafAnimNode {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin_BSLeafAnimNode(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSLeafAnimNode

// @f4 0x1403deda0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTriShape_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1403dee10  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_begin {
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaScrapAlloc_32_begin

// @f4 0x1403dee80  bscore/BSTObjectArena.h:555
inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_32_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}

// @f4 0x1403deef0  bscore/BSTObjectArena.h:555
namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct BSTObjectArena {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;

    CursorPair BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin();
};

inline CursorPair CursorBeginPair(BSTObjectArena* range) {
    void* cursor = range->pCurrAddPos;
    if (range->pCurr != nullptr) {
        void* limit = static_cast<char*>(range->pCurr) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(BSTObjectArena* range) {
    void* first = range->pHead != nullptr ? range->pCurrHeadPos : nullptr;
    return CursorPair(first, range->pHead);
}

CursorPair BSTObjectArena::BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin() {
    return pCurrHeadPos == pCurrAddPos ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_TESObjectREFR_BSTObjectArenaScrapAlloc_64_begin

// @f4 0x1403def60  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_FOCollisionListener {
// A bound callback: a function taking a pointer, and the target it is called on (base plus a byte offset).
struct BoundCallback {
    void* unk00;
    void* unk08;
    char* base;
    void (*function)(void* target);
    int32_t offset;
};

// Calls the bound function on its target.
void hkSignal2_MemberSlot_call_FOCollisionListener(BoundCallback* callback)
{
    callback->function(callback->base + callback->offset);
}
}   // namespace ns_hkSignal2_MemberSlot_call_FOCollisionListener

// @f4 0x1403def70  bscore/BSTArray.inl:308
namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_LOADED_CELL_DATA_AnimatedRefObject_BSTArrayHeapAllocator_end

// @f4 0x1403defa0  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_TESObjectCELL {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x8];
    Element* pBuffer;
    uint8_t unknown010[0x8];
    uint32_t iSize;
};

Element** BSTArray_end_TESObjectCELL(Object* object, Element** result)
{
    if (object->iSize == 0)
    {
        *result = nullptr;
        return result;
    }
    *result = &object->pBuffer[object->iSize];
    return result;
}
}   // namespace ns_BSTArray_end_TESObjectCELL

// @f4 0x1403defd0  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_NavMesh {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct BSTArray {
    unsigned long long pBuffer;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int iSize;            // 0x10
};

unsigned long long* BSTArray_end_NavMesh(BSTArray* src, unsigned long long* dst)
{
    if (src->iSize == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->pBuffer);
    *dst = reinterpret_cast<unsigned long long>(cells + src->iSize);
    return dst;
}
}   // namespace ns_BSTArray_end_NavMesh

// @f4 0x1403df000  bscore/BSTArray.inl:308
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct BSTArray_NiPointer_TESObjectREFR {
    unsigned long long pBuffer;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int iSize;            // 0x10
};

unsigned long long* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL(BSTArray_NiPointer_TESObjectREFR* src, unsigned long long* dst)
{
    if (src->iSize == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->pBuffer);
    *dst = reinterpret_cast<unsigned long long>(cells + src->iSize);
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL

// @f4 0x1403df030  bscore/BSTArray.inl:297
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2 {
// Private stand-ins (Q5 debt): the table root pointer lives at +0x00 and its
// element index at +0x10; the addressed cell (not its value) is written out.
struct BSTArray_NiPointer_TESObjectREFR {
    unsigned long long pBuffer;       // 0x00 — qword array pointer
    unsigned long long f08;        // 0x08
    unsigned int iSize;            // 0x10
};

unsigned long long* BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2(BSTArray_NiPointer_TESObjectREFR* src, unsigned long long* dst)
{
    if (src->iSize == 0) {
        *dst = 0;
        return dst;
    }
    unsigned long long* cells = reinterpret_cast<unsigned long long*>(src->pBuffer);
    *dst = reinterpret_cast<unsigned long long>(cells + src->iSize);
    return dst;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSTArrayHeapAllocator_end_TESObjectCELL_2

// @f4 0x1403df060  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0x200) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x200);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_64_end

// @f4 0x1403df0a0  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_end {
// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundaryC00(const uintptr_t* fields, uintptr_t* result) {
    const uintptr_t chunk = fields[3];
    uintptr_t current = fields[5];
    if (chunk && current >= chunk + 0xc00) {
        const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
        current = next ? next : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBodyCinfo_BSTObjectArenaScrapAlignAlloc_16_32_end

// @f4 0x1403df0e0  bscore/BSTObjectArena.h:551
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_end {
struct Page { char pad00[0x200]; Page* pNext; };   // the members used here
struct BSTObjectArena { char pad00[0x18]; Page* pCurr; char pad20[0x8]; char* pCurrAddPos; };   // the members used here

// src: REASONED builds the current iterator state, following the next chunk when needed.
uintptr_t* GetCurrentChunkIteratorAtBoundary200(const BSTObjectArena* fields, uintptr_t* result) {
    Page* chunk = fields->pCurr;
    uintptr_t current = reinterpret_cast<uintptr_t>(fields->pCurrAddPos);
    if (chunk && current >= reinterpret_cast<uintptr_t>(chunk) + 0x200) {
        Page* next = chunk->pNext;
        current = next ? reinterpret_cast<uintptr_t>(next) : current;
    }
    result[0] = current;
    result[1] = 0;
    return result;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_64_end

// @f4 0x1403df120  bscore/BSTObjectArena.h:551
struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* pCurr;
    uint8_t unknown020[0x8];
    unsigned char* pCurrAddPos;

    Position BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end() const;
};

Position PagedBuffer::BSTObjectArena_NiPointer_BSLeafAnimNode_BSTObjectArenaScrapAlloc_32_end() const
{
    unsigned char* where = pCurrAddPos;
    if (pCurr && where >= pCurr->data + 0x100 && pCurr->next)
        where = pCurr->next->data;
    return Position(where, 0);
}
