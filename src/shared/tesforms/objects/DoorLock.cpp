// Functions of shared/tesforms/objects/DoorLock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "shared/ArrayCount.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"
#include "types/REFR_LOCK.h"
#include "types/ActorLockData.h"
#include "types/DoorLock.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/LOCK_LEVEL.h"
#include "types/TESActorBase.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"

// @f4 0x14030a220  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* DoorLock_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x14030a240  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool DoorLock_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::DoorLock_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x14030a280  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* DoorLock_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14030a290  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DoorLock_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool DoorLock_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_DoorLock_lambda_3917b636_operator_call

// @f4 0x14030a2e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DoorLock_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DoorLock_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_DoorLock_lambda_4b841932_operator_call

// @f4 0x14030a330  shared/tesforms/objects/DoorLock.cpp:40
struct Object
{
	volatile unsigned char LockData_cBaseLevel;
	char pad01[0x7];
	volatile unsigned __int64 LockData_pKey;
	volatile unsigned char LockData_cFlags;
	char pad11[0x3];
	volatile unsigned int LockData_uiNumTries;
	volatile unsigned __int64 pDoorCell;
	volatile unsigned __int64 pTeleportDoorCell;
	volatile unsigned __int64 pOwnershipForm;
	volatile unsigned int iOwnershipRank;
	char pad34[0x4];
	volatile unsigned __int64 pOwnershipGlobal;
};


Object* DoorLock_ctor(Object* apThis)
{
	apThis->LockData_cBaseLevel = 0;
	apThis->LockData_pKey = 0;
	apThis->LockData_cFlags = 0;
	apThis->LockData_uiNumTries = 0;
	apThis->pDoorCell = 0;
	apThis->pTeleportDoorCell = 0;
	apThis->pOwnershipForm = 0;
	apThis->pOwnershipGlobal = 0;
	apThis->iOwnershipRank = 0xffffffff;
	return apThis;
}

// @f4 0x14030a360  shared/tesforms/objects/DoorLock.cpp:51
namespace ns_DoorLock_ctor_TESObjectREFR {
class TESKey;
class TESObjectCELL;
class TESGlobal;

struct REFR_LOCK
{
    REFR_LOCK() : cBaseLevel(0), pKey(0), cFlags(0), uiNumTries(0) {}

    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};

class DoorTeleportData
{
public:
    TESObjectCELL* GetTeleportCell();
};

class TESObjectREFR
{
public:
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    TESForm* GetOwnerRawForm() const;
    int GetOwnershipRank();
    TESGlobal* GetOwnershipGlobal();

    char refState[0xB8];
    TESObjectCELL* pParentCell;
};

class DoorLock
{
public:
    DoorLock(TESObjectREFR* apDoorRef);

    REFR_LOCK LockData;
    TESObjectCELL* pDoorCell;
    TESObjectCELL* pTeleportDoorCell;
    TESForm* pOwnershipForm;
    int iOwnershipRank;
    TESGlobal* pOwnershipGlobal;
};

// src: PC_PDB_2019 0x14030a360
DoorLock::DoorLock(TESObjectREFR* apDoorRef)
{
    pDoorCell = apDoorRef->pParentCell;

    DoorTeleportData* ptel = apDoorRef->GetTeleport();
    if (ptel)
        pTeleportDoorCell = ptel->GetTeleportCell();
    else
        pTeleportDoorCell = 0;

    REFR_LOCK* pDoorLock = apDoorRef->GetLock();
    if (pDoorLock)
    {
        LockData.pKey = pDoorLock->pKey;
        LockData.cBaseLevel = pDoorLock->cBaseLevel;
        LockData.cFlags = pDoorLock->cFlags;
    }
    else
    {
        memset(&LockData, 0, sizeof(LockData));
    }

    pOwnershipForm = apDoorRef->GetOwnerRawForm();
    iOwnershipRank = apDoorRef->GetOwnershipRank();
    pOwnershipGlobal = apDoorRef->GetOwnershipGlobal();
}
}   // namespace ns_DoorLock_ctor_TESObjectREFR

// @f4 0x14030a420  shared/tesforms/objects/DoorLock.cpp:105
struct Info_14030a420
{
    union { uint8_t b; uint64_t w; } kind;      // 0x00
    uint64_t pKey;                             // 0x08
    union { uint8_t b; uint64_t w; } flag;      // 0x10
};

struct Source_14030a420
{
    char pad00[0xb8];
    uint64_t pParentCell;
};

void* TESObjectREFR_GetTeleport(Source_14030a420* src);
uint64_t DoorTeleportData_GetTeleportCell(void* p);
Info_14030a420* TESObjectREFR_GetLock(Source_14030a420* src);
uint64_t TESObjectREFR_GetOwnerRawForm(Source_14030a420* src);
uint32_t TESObjectREFR_GetOwnershipRank(Source_14030a420* src);
uint64_t TESObjectREFR_GetOwnershipGlobal(Source_14030a420* src);

struct Target_14030a420
{
    Info_14030a420 info;        // 0x00
    uint64_t pDoorCell;               // 0x18
    uint64_t pTeleportDoorCell;               // 0x20
    uint64_t pOwnershipForm;               // 0x28
    uint32_t iOwnershipRank;               // 0x30
    uint32_t pad34;
    uint64_t pOwnershipGlobal;               // 0x38

    void DoorLock_SetFromDoorRef(Source_14030a420* src);
};

void Target_14030a420::DoorLock_SetFromDoorRef(Source_14030a420* src)
{
    pDoorCell = src->pParentCell;
    void* ptel = TESObjectREFR_GetTeleport(src);
    if (ptel)
        pTeleportDoorCell = DoorTeleportData_GetTeleportCell(ptel);
    else
        pTeleportDoorCell = 0;
    Info_14030a420* pDoorLock = TESObjectREFR_GetLock(src);
    if (pDoorLock) {
        info.pKey = pDoorLock->pKey;
        info.kind.b = pDoorLock->kind.b;
        info.flag.b = pDoorLock->flag.b;
    } else {
        memset(&info, 0, sizeof(info));
    }
    pOwnershipForm = TESObjectREFR_GetOwnerRawForm(src);
    iOwnershipRank = TESObjectREFR_GetOwnershipRank(src);
    pOwnershipGlobal = TESObjectREFR_GetOwnershipGlobal(src);
}

// @f4 0x14030a4c0  shared/tesforms/objects/DoorLock.cpp:144
struct Actor;

struct ActorGroup {
    uint8_t unk00[0x40];
    uint16_t sCellFlags;

    bool IsFlag5Set() const { return (sCellFlags >> 5) & 1; }
    bool IsFlag0Set() const { return sCellFlags & 1; }
    void* TESObjectCELL_GetOwner();
    bool TESObjectCELL_IsActorCellOwner(Actor* actor);
};

struct Actor {
    uint8_t unk000[0xb8];
    ActorGroup* pParentCell;
    uint8_t unk0c0[0x210];
    uint32_t m_uFlags;

    bool IsFlag30Set() const { return (m_uFlags >> 30) & 1; }
};

struct PlayerCharacter : Actor {
    uint8_t unk2d8[0x164];
    uint32_t flags43c;

    bool IsFlag12Set() const { return (flags43c >> 12) & 1; }
};

struct Requirement {
    uint8_t LockData_cBaseLevel;
    uint8_t unk01[0xf];
    uint8_t LockData_cFlags;
    uint8_t unk11[0xf];
    ActorGroup* pTeleportDoorCell;
    void* pOwnershipForm;

    bool DoorLock_IsAnOwner(Actor* actor, bool checkAll);
    bool DoorLock_CanActorIgnoreDoorLock_Actor(Actor* actor, void* unused, bool allowUnflagged);
};

extern PlayerCharacter* pPlayer_2;
extern int iLockLevelMaxImpossible_uValue_str;

bool Actor_IsAlarmed(Actor* actor);

bool Requirement::DoorLock_CanActorIgnoreDoorLock_Actor(Actor* actor, void* unused, bool allowUnflagged)
{
    bool bretval = false;
    if (actor) {
        if ((LockData_cFlags & 1) == 0 && allowUnflagged)
            bretval = true;
        else if (actor != pPlayer_2 && DoorLock_IsAnOwner(actor, true))
            bretval = true;
        else if (actor->IsFlag30Set() && Actor_IsAlarmed(actor) && LockData_cBaseLevel < iLockLevelMaxImpossible_uValue_str)
            bretval = true;
        else {
            if (actor != pPlayer_2) {
                if ((pTeleportDoorCell == 0 && DoorLock_IsAnOwner(actor, true)) ||
                    ((pOwnershipForm == 0 || pTeleportDoorCell != 0) && actor->pParentCell && actor->pParentCell->TESObjectCELL_GetOwner() &&
                     actor->pParentCell->TESObjectCELL_IsActorCellOwner(actor))) {
                    if (!pTeleportDoorCell || !pTeleportDoorCell->TESObjectCELL_GetOwner() || pTeleportDoorCell->TESObjectCELL_IsActorCellOwner(actor))
                        bretval = true;
                    return bretval;
                }
            }
            if (actor == pPlayer_2 && pPlayer_2->IsFlag12Set()) {
                if (pTeleportDoorCell && LockData_cBaseLevel != 100 && (!pTeleportDoorCell->IsFlag0Set() || pTeleportDoorCell->IsFlag5Set()))
                    bretval = true;
            }
        }
    }
    return bretval;
}

// @f4 0x14030aaf0  shared/tesforms/objects/DoorLock.cpp:348
// DoorLock_CanActorUnlockDoorLock_ActorLockData - DoorLock::CanActorUnlockDoorLock
// src: PC_PDB_2019 0x14030aaf0

// src: PDB 1.10.155
struct TESKey;
struct TESGlobal;
struct TESActorBase;




// DoorLock::CanActorIgnoreDoorLock  // src: PC_PDB_2019
bool DoorLock_CanActorIgnoreDoorLock_ActorLockData(const DoorLock *this_, const ActorLockData *arActorLockData, bool aFlag);

// REFR_LOCK::GetLockLevel  // src: PDB 1.10.155
int REFR_LOCK_GetLockLevel(const REFR_LOCK *arLock, TESObjectREFR *apDoorRef);

bool DoorLock::CanActorUnlockDoorLock(const ActorLockData &arActorLockData, TESObjectREFR *apDoorRef, bool &abOutMustPick) const
{
    abOutMustPick = false;

    if (DoorLock_CanActorIgnoreDoorLock_ActorLockData(this, &arActorLockData, false) || (LockData.cFlags & 1) == 0)
        return true;

    TESKey *pKey = LockData.pKey;
    if (pKey != nullptr)
    {
        if (pKey == arActorLockData.pKey1 || pKey == arActorLockData.pKey2)
            return true;

        TESKey **pOtherKeysA = arActorLockData.pOtherKeysA;
        char bFound = 0;
        if (pOtherKeysA != nullptr)
        {
            unsigned int count = arActorLockData.cOtherKeyCount;
            unsigned int i = 0;
            if (count != 0)
            {
                do
                {
                    if (pOtherKeysA[i] == pKey)
                    {
                        bFound = 1;
                        i = count;
                    }
                    i = i + 1;
                } while (i < count);

                if (bFound != 0)
                    return true;
            }
        }
    }

    if (REFR_LOCK_GetLockLevel(&LockData, apDoorRef) != LL_REQUIRES_KEY && arActorLockData.bHasLockPick)
    {
        abOutMustPick = true;
        return true;
    }

    return false;
}

// @f4 0x14030acc0  shared/tesforms/objects/DoorLock.cpp:437
// src: REASONED initializes the selected object fields to their observed default values.
ActorLockData* InitializeFields0And8And10And18And20(ActorLockData* fields) {
    fields->pActorBase = nullptr;
    fields->pKey1 = nullptr;
    fields->pKey2 = nullptr;
    fields->pOtherKeysA = nullptr;
    fields->cOtherKeyCount = 0;
    fields->bHasLockPick = false;
    fields->bIsAlarmed = false;
    fields->bIsGuard = false;
    return fields;
}

// @f4 0x14030afc0  shared/tesforms/objects/DoorLock.cpp:467
namespace ns_ActorLockData_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ActorLockData {
    uint8_t unk00[0x18];
    void* pOtherKeysA;
};

extern "C" void ActorLockData_dtor(ActorLockData* self)
{
    void* p = self->pOtherKeysA;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    self->pOtherKeysA = nullptr;
}
}   // namespace ns_ActorLockData_dtor

// @f4 0x14030b020  shared/tesforms/objects/DoorLock.cpp:473
namespace ns_ActorLockData_operator_assign {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// One 8-byte entry of the lock data array.
struct ActorLockEntry {
    static void* operator new[](size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete[](void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t unk00;
    uint32_t unk04;
};

// src: PC_PDB_2019 (ActorLockData)
class ActorLockData {
public:
    ActorLockData& operator=(const ActorLockData& other);

    uint64_t pActorBase;
    uint64_t pKey1;
    uint64_t pKey2;
    ActorLockEntry* pOtherKeysA;
    uint8_t cOtherKeyCount;
    uint8_t bHasLockPick;
    uint8_t bIsAlarmed;
    uint8_t bIsGuard;
};

// Copies the header fields, reallocates the entry block when the counts differ, then copies the entries.
// src: PC_PDB_2019 0x14030b020
ActorLockData& ActorLockData::operator=(const ActorLockData& aData)
{
    pActorBase = aData.pActorBase;
    pKey1 = aData.pKey1;
    pKey2 = aData.pKey2;
    if (cOtherKeyCount != aData.cOtherKeyCount) {
        delete[] pOtherKeysA;
        if (cOtherKeyCount) {
            pOtherKeysA = new ActorLockEntry[cOtherKeyCount];
        } else {
            pOtherKeysA = 0;
        }
    }
    if (cOtherKeyCount) {
        memcpy_s(pOtherKeysA, cOtherKeyCount * 4, aData.pOtherKeysA, cOtherKeyCount * 4);
    }
    bHasLockPick = aData.bHasLockPick;
    bIsAlarmed = aData.bIsAlarmed;
    bIsGuard = aData.bIsGuard;
    return *this;
}
}   // namespace ns_ActorLockData_operator_assign

// @f4 0x14030b1a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DoorLock_lambda_14e3f424_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool DoorLock_lambda_14e3f424_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_DoorLock_lambda_14e3f424_operator_call

// @f4 0x14030b220  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DoorLock_lambda_54bd2da8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool DoorLock_lambda_54bd2da8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_DoorLock_lambda_54bd2da8_operator_call

// @f4 0x14030b2d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DoorLock_lambda_05e82cbb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DoorLock_lambda_05e82cbb_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DoorLock_lambda_05e82cbb_operator_call

// @f4 0x14030b320  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DoorLock_lambda_05e82cbb_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x14030b3a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DoorLock_lambda_12bbc860_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool DoorLock_lambda_12bbc860_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DoorLock_lambda_12bbc860_operator_call

// @f4 0x14030b3c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DoorLock_lambda_12bbc860_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DoorLock_lambda_12bbc860_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DoorLock_lambda_12bbc860_helper_func_cdecl

// @f4 0x14030b490  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_GatherKeysFunctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

// The result of one visit.  src: PC_PDB_2019 BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1,
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* AllKeysA_pScrapHeap;
    void* AllKeysA_pBuffer;
    uint32_t AllKeysA_uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// Gathers the keys of an inventory, and whether the lock's own key is among them.  src: PC_PDB_2019 GatherKeysFunctor
struct GatherKeysFunctor {
    Unknown_Result operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.pObject;
        if (object) {
            if (object == pLockpick) {
                bHasLockpick = true;
            } else if (object->cFormType == 0x2f) {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &allocator;
                uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.AllKeysA_uiAllocSize, sizeof(TESBoundObject*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                TESBoundObject** slot = static_cast<TESBoundObject**>(allocator.AllKeysA_pBuffer) + index;
                if (slot) {
                    *slot = object;
                }
            }
        }
        return kContinue;
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
    TESForm* pLockpick;
    bool bHasLockpick;
};
// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(BGSInventoryItem* item) : item(item) {}
    BGSInventoryItem*& Get() { return item; }
    BGSInventoryItem& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    BGSInventoryItem* item;
};

// A BSTArray<BGSInventoryItem> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        BGSInventoryItem* first = nullptr;
        if (size) {
            first = static_cast<BGSInventoryItem*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        BGSInventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSInventoryItem*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    // Visits every item until the functor stops.  src: PC_PDB_2019 0x14030b490 (BSTArray::ForEach)
    Unknown_Result BSTArray_ForEach_GatherKeysFunctor(GatherKeysFunctor& functor);
};

Unknown_Result Unknown_Array::BSTArray_ForEach_GatherKeysFunctor(GatherKeysFunctor& functor)
{
    Unknown_Result result = kContinue;
    for (auto& item : *this) {
        result = functor(item);
        if (result != kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GatherKeysFunctor

// @f4 0x14030b550  shared/misc/BGSInventoryList.h:147
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker
{
    ReadLocker(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct Table
{
    void BSTArray_ForEach_GatherKeysFunctor(void* argument) throw(); // the unlocked operation
};

struct Owner
{
    void BGSInventoryList_ForEach_GatherKeysFunctor(void* argument);

    uint8_t                   unk00[0x58];
    Table           table; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock RWLock;  // 0x78
};

// Runs the table operation under the read lock.
void Owner::BGSInventoryList_ForEach_GatherKeysFunctor(void* argument)
{
    ReadLocker locker(&RWLock);
    table.BSTArray_ForEach_GatherKeysFunctor(argument);
}

// @f4 0x14030b5a0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_2172e985 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ContainerItemExtra;

// src: RTTI (TESBoundObject)
class TESBoundObject : public TESForm {
};

// One entry of a container.  src: PC_PDB_2019 ContainerObject
struct ContainerObject {
    int32_t i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        void* vtable;
        uint32_t refCount;
        Stack* spNextStack;
        void* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    void SetObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData) {
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
        }
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* AllKeysA_pScrapHeap;
    void* AllKeysA_pBuffer;
    uint32_t AllKeysA_uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// The keys found in a container, and whether the lock's own key is among them.
struct GatherKeysFunctor {
    void Add(TESBoundObject* const& key)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.AllKeysA_uiAllocSize, sizeof(TESBoundObject*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<TESBoundObject**>(allocator.AllKeysA_pBuffer) + index) TESBoundObject*(key);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
    TESForm* pLockpick;
    bool bHasLockpick;
};

// What the visit captures: an item to fill from each entry, and the keys found.
struct Unknown {
    BGSInventoryItem& item;
    GatherKeysFunctor& keys;

    BSContainer::ForEachResult operator()(const ContainerObject& arObject) const
    {
        item.SetObject(arObject.pObj, arObject.i_count);
        TESBoundObject* object = item.pObject;
        GatherKeysFunctor& found = keys;
        if (object) {
            if (object == found.pLockpick) {
                found.bHasLockpick = true;
            } else if (object->cFormType == 0x2f) {
                found.Add(object);
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

// The objects a container starts with.  src: PC_PDB_2019 (TESContainer)
class TESContainer {
public:
    virtual ~TESContainer();

    // Calls arFunc on each entry until it stops.  src: PC_PDB_2019 0x14030b5a0
    BSContainer::ForEachResult ForEachContainerObject(Unknown& arFunc) const;

    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

BSContainer::ForEachResult TESContainer::ForEachContainerObject(Unknown& arFunc) const
{
    BSContainer::ForEachResult result = BSContainer::FER_CONTINUE;
    for (uint32_t i = 0; i < uiNumContainerObjects && result == BSContainer::FER_CONTINUE; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            result = arFunc(*object);
        }
    }
    return result;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_2172e985

// @f4 0x14030b750  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_TESKey_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_TESKey_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_TESKey_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030b7c0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_TESKey_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030b830  shared/tesforms/objects/DoorLock.cpp:523
namespace ns_GatherKeysFunctor_ctor {
uint64_t BSTArrayBase_ctor(uint64_t);
uint64_t BSTArrayBase_InitialReserve(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t GatherKeysFunctor_ctor(uint64_t self)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 0x18) - 0x8) = 0;
    BSTArrayBase_ctor((self + 0x18));
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    localState1.value2 = self;
    BSTArrayBase_InitialReserve(self + 0x18, reinterpret_cast<uintptr_t>(&localState1), static_cast<uint32_t>(static_cast<uint64_t>(8) - 0x6), 8);
    *reinterpret_cast<uint8_t*>(self + 0x28) = 0;
    const uint64_t callResult3 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(callResult3 + 0x40);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value10;
    return self;
}
}   // namespace ns_GatherKeysFunctor_ctor

// @f4 0x14030b8a0
namespace ns_BSScrapArray_TESKey_dtor {
struct TESKey;  // TESKey
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESKey*, BSScrapArrayAllocator>
struct TESKeyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESKey_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESKeyPtrArrayScrap::BSScrapArray_TESKey_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESKey_dtor

// @f4 0x14030b8d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_dtor {
struct BSTArray_TESKey_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESKey_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_TESKey_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_TESKey_ptr_BSScrapArrayAllocator::BSTArray_TESKey_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_dtor

// @f4 0x14030b900
namespace ns_GatherKeysFunctor_dtor {
class ScrapHeap;
struct GatherKeysFunctor {
    ScrapHeap* AllKeysA_pScrapHeap;
    void* AllKeysA_pBuffer;
    uint32_t AllKeysA_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void GatherKeysFunctor_dtor();
};

void BSScrapArrayAllocator_Deallocate(GatherKeysFunctor* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void GatherKeysFunctor::GatherKeysFunctor_dtor()
{
    if (AllKeysA_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_GatherKeysFunctor_dtor

// @f4 0x14030b940  shared/tesforms/objects/DoorLock.cpp:528
namespace ns_GatherKeysFunctor_operator_call {
extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct Form {
    uint8_t pad0[0x1a];
    uint8_t cFormType;
};

struct Functor {
    void* vt;
    void* alloc;
};

struct GatherKeysFunctor {
    uint8_t pad0[0x8];
    void* AllKeysA_pBuffer;
    uint32_t AllKeysA_uiAllocSize;
    uint8_t pad14[0x4];
    uint8_t arr[8];
    Form* pLockpick;
    uint8_t bHasLockpick;
};

uint32_t BSTArrayBase_AddUninitialized(void* arr, Functor* f, uint32_t cap, uint32_t itemSize);

uint32_t GatherKeysFunctor_operator_call(GatherKeysFunctor* self, Form** arItem)
{
    Form* pobj = *arItem;
    if (pobj != nullptr)
    {
        if (pobj == self->pLockpick)
        {
            self->bHasLockpick = 1;
        }
        else if (pobj->cFormType == 0x2f)
        {
            Functor functor;
            ((void**)&functor)[0] = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.alloc = self;
            uint32_t idx = BSTArrayBase_AddUninitialized((uint8_t*)self + 0x18, &functor, self->AllKeysA_uiAllocSize, 8);
            Form** slot = (Form**)((uint8_t*)self->AllKeysA_pBuffer + (uint64_t)idx * 8);
            if (slot != nullptr)
                *slot = pobj;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GatherKeysFunctor_operator_call

// @f4 0x14030b9c0  bscore/BSTArray.inl:602
namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_TESKey_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + iindex) void*(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_Add

// @f4 0x14030ba20  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_AddUninitialized {
struct TESKey;  // TESKey
class ScrapHeap;

// BSTArray<TESKey*, BSScrapArrayAllocator>
struct TESKeyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESKeyPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESKey*));
}
}   // namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14030ba60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESKey_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESKey_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_Clear

// @f4 0x14030bab0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESKey_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESKey_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_TESKey_BSScrapArrayAllocator_InitialReserve

// @f4 0x1429c2fb0  bscore/bscoremath.h:47
extern float DEG_1_DoorLock;
extern float DEG_15_DoorLock;

void init_DEG_15_DoorLock()
{
	DEG_15_DoorLock = 15.0f * DEG_1_DoorLock;
}

// @f4 0x1429c2fd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_DoorLock {
extern float DEG_TO_RAD_DoorLock;
extern float DEG_1_DoorLock;

void init_DEG_1_DoorLock()
{
    DEG_1_DoorLock = DEG_TO_RAD_DoorLock;
}
}   // namespace ns_init_DEG_1_DoorLock

// @f4 0x1429c2ff0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_DoorLock[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DoorLock()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DoorLock, 0);
}

// @f4 0x1429c3000  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_DoorLock {
extern float fHk2BSScaleSC_DoorLock;
extern float fBS2HkScaleSC_DoorLock;

float init_bhkConvert_fBS2HkScaleSC_DoorLock()
{
    fBS2HkScaleSC_DoorLock = 1.0f / fHk2BSScaleSC_DoorLock;
    return 1.0f / fHk2BSScaleSC_DoorLock;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DoorLock

// @f4 0x1429c3020  bspathfinding/MovementDefines.h:247
extern float DEG_15_DoorLock;
extern float fMaxAngleToConsiderForwardC_DoorLock;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DoorLock()
{
    fMaxAngleToConsiderForwardC_DoorLock = DEG_15_DoorLock;
}

// @f4 0x1429c3040  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_DoorLock {
extern float DEG_1_DoorLock;
extern float fSmallAngleS_DoorLock;

void init_Movement_Constants_fSmallAngleS_DoorLock()
{
    fSmallAngleS_DoorLock = DEG_1_DoorLock;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DoorLock

// @f4 0x1429c3060  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DoorLock {
extern float DEG_1_DoorLock;
extern float fSmallAngleSpeedS_DoorLock;

void init_Movement_Constants_fSmallAngleSpeedS_DoorLock()
{
    fSmallAngleSpeedS_DoorLock = DEG_1_DoorLock;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DoorLock

// @f4 0x1429c3080  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_DoorLock {
extern "C" float fBS2HkScaleSC_DoorLock;
extern "C" float vBS2HkScaleSC_DoorLock;
extern "C" float vBS2HkScaleSC_m128_f32_1_DoorLock;
extern "C" float vBS2HkScaleSC_m128_f32_2_DoorLock;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_DoorLock()
{
    float v = fBS2HkScaleSC_DoorLock;
    vBS2HkScaleSC_DoorLock = v;
    vBS2HkScaleSC_m128_f32_1_DoorLock = v;
    vBS2HkScaleSC_m128_f32_2_DoorLock = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DoorLock

// @f4 0x1429c30b0  bshavok/bhkconvert.h:55
extern "C" float fHk2BSScaleSC_DoorLock;
extern "C" float vHk2BSScaleSC_DoorLock;
extern "C" float vHk2BSScaleSC_m128_f32_1_DoorLock;
extern "C" float vHk2BSScaleSC_m128_f32_2_DoorLock;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_DoorLock()
{
    float v = fHk2BSScaleSC_DoorLock;
    vHk2BSScaleSC_DoorLock = v;
    vHk2BSScaleSC_m128_f32_1_DoorLock = v;
    vHk2BSScaleSC_m128_f32_2_DoorLock = v;
}

// @f4 0x142b63a00
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
