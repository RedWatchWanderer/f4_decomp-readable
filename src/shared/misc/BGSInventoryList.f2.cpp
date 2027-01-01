// Functions of shared/misc/BGSInventoryList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"

// @f4 0x1401abfb0  shared/misc/BGSInventoryList.cpp:505
namespace ns_BGSInventoryList_RemoveFromItem {
// src: PC_PDB_2019 0x1401abfb0
// Removes up to a count from one stack of every entry for the given object, keeps the
// player's cached inventory weight in step, and drops entries left with no stacks.

class TESBoundObject;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : uiHandle(other.uiHandle) {}

    unsigned int uiHandle;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int hPlayer;
extern float BGSInventoryList_fPreviousPlayerInventoryWeight;
extern float real_bf800000;

class BGSInventoryItem
{
public:
    struct Stack
    {
        uint8_t header[0x10];
        Stack* spNextStack;
        void* spExtra;
        int uiCount;
    };

    unsigned int RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge,
                                 ObjectRefHandle ahOwner);

    bool IsEmpty() const { return !spStackData->spNextStack && !spStackData->uiCount; }

    TESBoundObject* pObject;
    Stack* spStackData;
};

struct BSTArray_BGSInventoryItem
{
    BGSInventoryItem& operator[](unsigned int auiIndex)
    {
        BGSInventoryItem* items = pBuffer;
        return items[auiIndex];
    }

    BGSInventoryItem* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0c;
    uint32_t iSize;
};

class BGSInventoryList
{
public:
    unsigned int RemoveFromItem(TESBoundObject* apTargetObj, unsigned int auiStackID, unsigned int auiNumberToRemove,
                                bool abManualMerge);

protected:
    void RemoveItem(unsigned int auiIndex);

    void ResetWeight()
    {
        if (hOwner.uiHandle == hPlayer && fCachedWeight != real_bf800000)
            BGSInventoryList_fPreviousPlayerInventoryWeight = fCachedWeight;
        fCachedWeight = -1.0f;
    }

    uint8_t eventSource[0x58];
    BSTArray_BGSInventoryItem DataA;
    float fCachedWeight;
    ObjectRefHandle hOwner;
};

unsigned int BGSInventoryList::RemoveFromItem(TESBoundObject* apTargetObj, unsigned int auiStackID,
                                              unsigned int auiNumberToRemove, bool abManualMerge)
{
    unsigned int uinumRemoved = 0;
    for (unsigned int i = 0; i < DataA.iSize; ++i)
    {
        if (DataA[i].pObject == apTargetObj)
        {
            uinumRemoved += DataA[i].RemoveFromStack(auiStackID, auiNumberToRemove, abManualMerge, hOwner);
            ResetWeight();
            if (DataA[i].IsEmpty())
                RemoveItem(i);
        }
    }
    return uinumRemoved;
}
}   // namespace ns_BGSInventoryList_RemoveFromItem

// @f4 0x1401ac960  shared/misc/BGSInventoryList.cpp:876
namespace ns_BGSInventoryList_GetWeight {

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) {
        BSReadWriteLock_LockForRead(lock);
    }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};


struct InventoryWeightFunctor {
    uint64_t vtable;
    float fWeight;
};

struct BGSInventoryList {
    uint8_t headerBytes[0x58];
    uint8_t DataA[0x18];
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

extern "C" void BSTArray_ForEach_InventoryWeightFunctor(const void* dataA, InventoryWeightFunctor* func);

// src: PC_PDB_2019 0x1401ac960
float LocalFn(const BGSInventoryList* self, InventoryWeightFunctor& arFunc) {
    if (self->fCachedWeight == -1.0f) {
        {
            BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&self->RWLock));
            BSTArray_ForEach_InventoryWeightFunctor(&self->DataA, &arFunc);
        }
        const_cast<BGSInventoryList*>(self)->fCachedWeight = arFunc.fWeight;
    }
    return self->fCachedWeight;
}
}   // namespace ns_BGSInventoryList_GetWeight

// @f4 0x1401ac9e0  shared/misc/BGSInventoryList.cpp:865
struct BGSInventoryList
{
    char pad0[0x70];
    float fCachedWeight; // +0x70
    uint32_t hOwner; // +0x74
};

extern uint32_t hPlayer;
extern float real_bf800000;
extern float BGSInventoryList_fPreviousPlayerInventoryWeight;

void BGSInventoryList_SetCachedWeightDirty(uint64_t self)
{
    BGSInventoryList* pThis = reinterpret_cast<BGSInventoryList*>(self);
    const uint32_t value1 = hPlayer;
    const uint32_t value61 = pThis->hOwner;
    if (value61 == value1) {
        const float value111 = pThis->fCachedWeight;
        const float value161 = -1.0f;
        if (value111 != value161) {
            BGSInventoryList_fPreviousPlayerInventoryWeight = value111;
        }
    }
    reinterpret_cast<uint32_t&>(pThis->fCachedWeight) = 0xbf800000u;
}
