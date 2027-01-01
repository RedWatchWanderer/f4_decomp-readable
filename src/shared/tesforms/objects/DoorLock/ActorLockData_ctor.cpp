#include "f4_common.h"
#include "MemoryManager.h"

// Array allocations of the game go through its memory manager.
void* operator new[](size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// Description with a small table of values copied by value.
struct ActorLockData
{
    uint64_t pActorBase;
    uint64_t pKey1;
    uint64_t pKey2;
    uint64_t* pOtherKeysA;
    uint8_t cOtherKeyCount;
    uint8_t bHasLockPick;
    uint8_t bIsAlarmed;
    uint8_t bIsGuard;

    ActorLockData* ActorLockData_ctor_DoorLock_2(const ActorLockData& other);
};

// Copies other into this object, giving it its own copy of the value table.
ActorLockData* ActorLockData::ActorLockData_ctor_DoorLock_2(const ActorLockData& aData)
{
    pActorBase = aData.pActorBase;
    pKey1 = aData.pKey1;
    pKey2 = aData.pKey2;
    cOtherKeyCount = aData.cOtherKeyCount;
    if (cOtherKeyCount)
    {
        pOtherKeysA = new uint64_t[cOtherKeyCount];
        // Only four bytes per entry are copied.
        memcpy_s(pOtherKeysA, cOtherKeyCount * 4, aData.pOtherKeysA, cOtherKeyCount * 4);
    }
    else
    {
        pOtherKeysA = 0;
    }
    bHasLockPick = aData.bHasLockPick;
    bIsAlarmed = aData.bIsAlarmed;
    bIsGuard = aData.bIsGuard;
    return this;
}
