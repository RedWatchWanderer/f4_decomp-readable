// Functions of shared/ai/PackageDataUseWeapon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "shared/DispatchObject.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/TESPackageData.h"
#include "shared/TESObjectWEAP.h"
#include "types/PackageTarget.h"
#include "types/PackageLocation.h"
#include "types/TESUseWeaponPackageData.h"
#include "enums/BSContainer.h"
#include "enums/PTYPE.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140723fd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageDataUseWeapon_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageDataUseWeapon_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_PackageDataUseWeapon_lambda_3917b636_operator_call

// @f4 0x140724020  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataUseWeapon_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* pRootLocation;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool PackageDataUseWeapon_lambda_4b841932_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_PackageDataUseWeapon_lambda_4b841932_operator_call

// @f4 0x140724070  shared/ai/PackageDataUseWeapon.cpp:57
namespace ns_TESUseWeaponPackageData_ctor_PackageDataUseWeapon {
struct TESUseWeaponPackageData
{
	void** pVtable;
	unsigned __int64 pAttackTarget;
	unsigned __int64 pTargetLocation;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int fVolleyWaitMin;
	unsigned int fVolleyWaitMax;
	char pad2c[0x4];
	unsigned __int64 pWeapon;
};
extern void* TESUseWeaponPackageData_vftable[];

TESUseWeaponPackageData* TESUseWeaponPackageData_ctor_PackageDataUseWeapon(TESUseWeaponPackageData* apThis)
{
	apThis->u18 = 0x1010000;
	apThis->u1c = 0x10000;
	apThis->pVtable = TESUseWeaponPackageData_vftable;
	apThis->u20 = 0x60001;
	apThis->pAttackTarget = 0;
	apThis->pTargetLocation = 0;
	apThis->pWeapon = 0;
	apThis->fVolleyWaitMin = 0x3f800000;
	apThis->fVolleyWaitMax = 0x40000000;
	return apThis;
}
}   // namespace ns_TESUseWeaponPackageData_ctor_PackageDataUseWeapon

// @f4 0x1407240c0  shared/ai/PackageDataUseWeapon.cpp:76
namespace ns_TESUseWeaponPackageData_ctor_PACK_USE_WEAPON_DATA_PKW3 {
struct TESUseWeaponPackageData;
struct PACK_USE_WEAPON_DATA_PKW3;

struct TESUseWeaponPackageData
{
	void** pVtable;
	unsigned __int64 pAttackTarget;
	unsigned __int64 pTargetLocation;
	unsigned char bAlwaysHit;
	unsigned char bDoNoDamage;
	unsigned char bCrouch;
	unsigned char bHoldFire;
	unsigned char bVolleyFire;
	unsigned char bRepeatFire;
	unsigned short sBurstCount;
	unsigned short sVolleyShotsMin;
	unsigned short sVolleyShotsMax;
	unsigned int fVolleyWaitMin;
	unsigned int fVolleyWaitMax;
	char pad2c[0x4];
	unsigned __int64 pWeapon;
};

struct PACK_USE_WEAPON_DATA_PKW3
{
	unsigned char bAlwaysHit;
	unsigned char bDoNoDamage;
	unsigned char bCrouch;
	unsigned char bHoldFire;
	unsigned char bVolleyFire;
	unsigned char bRepeatFire;
	unsigned short sBurstCount;
	unsigned short sVolleyShotsMin;
	unsigned short sVolleyShotsMax;
	unsigned int fVolleyWaitMin;
	unsigned int fVolleyWaitMax;
	unsigned int iWeapon;
};

extern void* TESUseWeaponPackageData_vftable[];

TESUseWeaponPackageData* TESUseWeaponPackageData_ctor_PACK_USE_WEAPON_DATA_PKW3(TESUseWeaponPackageData* apThis, PACK_USE_WEAPON_DATA_PKW3* eDialData)
{
	apThis->pVtable = TESUseWeaponPackageData_vftable;
	apThis->pAttackTarget = 0;
	apThis->pTargetLocation = 0;
	apThis->pWeapon = (unsigned __int64)eDialData->iWeapon;
	apThis->bAlwaysHit = eDialData->bAlwaysHit;
	apThis->bDoNoDamage = eDialData->bDoNoDamage;
	apThis->bCrouch = eDialData->bCrouch;
	apThis->bHoldFire = eDialData->bHoldFire;
	apThis->bVolleyFire = eDialData->bVolleyFire;
	apThis->bRepeatFire = eDialData->bRepeatFire;
	apThis->sBurstCount = eDialData->sBurstCount;
	apThis->sVolleyShotsMin = eDialData->sVolleyShotsMin;
	apThis->sVolleyShotsMax = eDialData->sVolleyShotsMax;
	apThis->fVolleyWaitMin = eDialData->fVolleyWaitMin;
	apThis->fVolleyWaitMax = eDialData->fVolleyWaitMax;
	return apThis;
}
}   // namespace ns_TESUseWeaponPackageData_ctor_PACK_USE_WEAPON_DATA_PKW3

// @f4 0x140724140  shared/ai/PackageDataUseWeapon.cpp:96
namespace ns_TESUseWeaponPackageData_ctor_PACK_USE_WEAPON_DATA_PKW2 {
struct PACK_USE_WEAPON_DATA_PKW2
{
    uint8_t bAlwaysHit; // +0x0
    uint8_t bDoNoDamage; // +0x1
    uint8_t bCrouch; // +0x2
    uint8_t bHoldFire; // +0x3
    uint8_t bVolleyFire; // +0x4
    char pad5[0x1];
    unsigned short sBurstCount; // +0x6
    unsigned short sVolleyShotsMin; // +0x8
    unsigned short sVolleyShotsMax; // +0xA
    uint32_t fVolleyWaitMin; // +0xC
    uint32_t fVolleyWaitMax; // +0x10
};

extern unsigned char TESUseWeaponPackageData_vftable[];

uint64_t TESUseWeaponPackageData_ctor_PACK_USE_WEAPON_DATA_PKW2(uint64_t self, uint64_t eDialData)
{
    TESUseWeaponPackageData* pThis = reinterpret_cast<TESUseWeaponPackageData*>(self);
    PACK_USE_WEAPON_DATA_PKW2* pPACK_USE_WEAPON_DATA_PKW2 = reinterpret_cast<PACK_USE_WEAPON_DATA_PKW2*>(eDialData);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESUseWeaponPackageData_vftable);
    reinterpret_cast<uint64_t&>(pThis->pAttackTarget) = static_cast<uint64_t>(0);
    reinterpret_cast<uint64_t&>(pThis->pTargetLocation) = static_cast<uint64_t>(0);
    reinterpret_cast<uint64_t&>(pThis->pWeapon) = static_cast<uint64_t>(0);
    const uint8_t value241 = pPACK_USE_WEAPON_DATA_PKW2->bAlwaysHit;
    reinterpret_cast<uint8_t&>(pThis->bAlwaysHit) = static_cast<uint8_t>(static_cast<uint32_t>(value241));
    const uint8_t value301 = pPACK_USE_WEAPON_DATA_PKW2->bDoNoDamage;
    reinterpret_cast<uint8_t&>(pThis->bDoNoDamage) = static_cast<uint8_t>(static_cast<uint32_t>(value301));
    const uint8_t value371 = pPACK_USE_WEAPON_DATA_PKW2->bCrouch;
    reinterpret_cast<uint8_t&>(pThis->bCrouch) = static_cast<uint8_t>(static_cast<uint32_t>(value371));
    const uint8_t value441 = pPACK_USE_WEAPON_DATA_PKW2->bHoldFire;
    reinterpret_cast<uint8_t&>(pThis->bHoldFire) = static_cast<uint8_t>(static_cast<uint32_t>(value441));
    const uint8_t value511 = pPACK_USE_WEAPON_DATA_PKW2->bVolleyFire;
    reinterpret_cast<uint8_t&>(pThis->bVolleyFire) = static_cast<uint8_t>(static_cast<uint32_t>(value511));
    const uint16_t value581 = pPACK_USE_WEAPON_DATA_PKW2->sBurstCount;
    reinterpret_cast<uint8_t&>(pThis->bRepeatFire) = static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value511)) & 0xffffffffffffff00ULL) | static_cast<uint8_t>(value581 <= 0)));
    const uint16_t value691 = pPACK_USE_WEAPON_DATA_PKW2->sBurstCount;
    reinterpret_cast<uint16_t&>(pThis->sBurstCount) = static_cast<uint16_t>(static_cast<uint32_t>(value691));
    const uint16_t value771 = pPACK_USE_WEAPON_DATA_PKW2->sVolleyShotsMin;
    reinterpret_cast<uint16_t&>(pThis->sVolleyShotsMin) = static_cast<uint16_t>(static_cast<uint32_t>(value771));
    const uint16_t value851 = pPACK_USE_WEAPON_DATA_PKW2->sVolleyShotsMax;
    reinterpret_cast<uint16_t&>(pThis->sVolleyShotsMax) = static_cast<uint16_t>(static_cast<uint32_t>(value851));
    const uint32_t value931 = pPACK_USE_WEAPON_DATA_PKW2->fVolleyWaitMin;
    reinterpret_cast<uint32_t&>(pThis->fVolleyWaitMin) = value931;
    const uint32_t value991 = pPACK_USE_WEAPON_DATA_PKW2->fVolleyWaitMax;
    reinterpret_cast<uint32_t&>(pThis->fVolleyWaitMax) = value991;
    return self;
}
}   // namespace ns_TESUseWeaponPackageData_ctor_PACK_USE_WEAPON_DATA_PKW2

// @f4 0x140724250  shared/ai/PackageDataUseWeapon.cpp:126
namespace ns_TESUseWeaponPackageData_Copy {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;void* Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}struct Target{void* field0;void* field8;void* field10;void PackageTarget_dtor();Target* PackageTarget_ctor();void PackageTarget_Copy(const Target*);};struct PackageLocation{virtual ~PackageLocation();void* field8;void* field10;void* field18;PackageLocation* PackageLocation_ctor();void PackageLocation_Copy(const PackageLocation*,bool);};class TESUseWeaponPackageData:public TESPackageData{public:Target* target;PackageLocation* location;unsigned char b18,b19,b1a,b1b,b1c,b1d;unsigned short s1e,s20,s22;float f24,f28;void* p30;void Copy(TESPackageData*);};void TESUseWeaponPackageData::Copy(TESPackageData* apCopy){TESUseWeaponPackageData* other=dynamic_cast<TESUseWeaponPackageData*>(apCopy);if(!other)return;{Target* old=target;if(old){old->PackageTarget_dtor();Free(old);}}target=0;if(other->target){Target* p=(Target*)Allocate(sizeof(Target));target=p?p->PackageTarget_ctor():0;target->PackageTarget_Copy(other->target);}p30=other->p30;delete location;location=0;if(other->location){PackageLocation* p=(PackageLocation*)Allocate(sizeof(PackageLocation));location=p?p->PackageLocation_ctor():0;location->PackageLocation_Copy(other->location,false);}b18=other->b18;b19=other->b19;b1a=other->b1a;b1b=other->b1b;b1c=other->b1c;b1d=other->b1d;s1e=other->s1e;s20=other->s20;s22=other->s22;f24=other->f24;f28=other->f28;}
}   // namespace ns_TESUseWeaponPackageData_Copy

// @f4 0x140724570  shared/ai/PackageDataUseWeapon.cpp:233
namespace ns_TESUseWeaponPackageData_InitItem {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t PackageTarget_InitItem(uint64_t);

extern unsigned char TESObjectWEAP_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void TESUseWeaponPackageData_InitItem(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(self + 0x30);
        const uint64_t callResult1 = TESForm_GetFormByNumericID(value2);
        const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESObjectWEAP_RTTI_Type_Descriptor), 0);
        *reinterpret_cast<uint64_t*>(self + 0x30) = callResult2;
        return;
    }
    const uint64_t callResult1 = PackageTarget_InitItem(value1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0x30);
    const uint64_t callResult2 = TESForm_GetFormByNumericID(value3);
    const uint64_t callResult3 = RTDynamicCast(callResult2, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESObjectWEAP_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(self + 0x30) = callResult3;
}
}   // namespace ns_TESUseWeaponPackageData_InitItem

// @f4 0x1407245c0  shared/ai/PackageDataUseWeapon.cpp:403

extern "C" {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
void* MemoryManager_Allocate(unsigned char* buffer, unsigned size, unsigned arg3, bool arg4);
void MemoryManager_Deallocate(unsigned char* buffer, void* ptr, bool arg3);
PackageTarget* PackageTarget_ctor(PackageTarget* p);
void PackageTarget_dtor(PackageTarget* p);
void PackageTarget_Copy(PackageTarget* dst, PackageTarget* src);
}


// src: PDB 1.10.155 - TESUseWeaponPackageData::SetAttackTarget
void TESUseWeaponPackageData::SetAttackTarget(PackageTarget* apTarg)
{
    if (apTarg != nullptr)
    {
        if (pAttackTarget == nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            PackageTarget* target = (PackageTarget*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
            if (target != nullptr)
                target = PackageTarget_ctor(target);
            pAttackTarget = target;
        }

        PackageTarget_Copy(pAttackTarget, apTarg);
    }
    else
    {
        PackageTarget* target = pAttackTarget;
        if (target != nullptr)
        {
            PackageTarget_dtor(target);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, target, false);
        }
        memset(&pAttackTarget, 0, sizeof(pAttackTarget));
    }
}

// @f4 0x140724690  shared/ai/PackageDataUseWeapon.cpp:425
namespace ns_TESUseWeaponPackageData_SaveGame {
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer*, unsigned);
class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();
    char* Buffer;
    unsigned iBufferSize, iBufferPosition;
    void BGSSaveGameBuffer_SaveDataEndian(const void* source, unsigned bytes, unsigned elementSize, unsigned flags);
    template<class T> void SaveData(const T* source, unsigned bytes, unsigned flags = 0) {
        if (bytes == sizeof(T)) {
            T value = *source;
            unsigned end = iBufferPosition + sizeof(T);
            if (end > iBufferSize)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(Buffer + iBufferPosition) = value;
            iBufferPosition = end;
        } else {
            BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
        }
    }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

extern void PackageTarget_SaveGame(PackageTarget*, BGSSaveFormBuffer*);
extern void PackageLocation_SaveGame(PackageLocation*, BGSSaveFormBuffer*);
extern void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveGameBuffer*, TESForm*, bool);

struct TESUseWeaponPackageData {
    virtual ~TESUseWeaponPackageData();
    PackageTarget* pAttackTarget;
    PackageLocation* pTargetLocation;
    bool flags[6];
    unsigned short sBurstCount, sVolleyShotsMin, sVolleyShotsMax;
    float fVolleyWaitMin, fVolleyWaitMax;
    TESForm* pWeapon;
    void SaveGame(BGSSaveFormBuffer* output);
};

// src: RTTI, save virtual and New Vegas use-weapon package counterpart
void TESUseWeaponPackageData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&flags[0], sizeof(flags[0]));
    apSaveGameBuffer->SaveData(&flags[1], sizeof(flags[1]));
    apSaveGameBuffer->SaveData(&flags[2], sizeof(flags[2]));
    apSaveGameBuffer->SaveData(&flags[3], sizeof(flags[3]));
    apSaveGameBuffer->SaveData(&flags[4], sizeof(flags[4]));
    apSaveGameBuffer->SaveData(&flags[5], sizeof(flags[5]));
    apSaveGameBuffer->SaveData(&sBurstCount, sizeof(sBurstCount));
    apSaveGameBuffer->SaveData(&sVolleyShotsMin, sizeof(sVolleyShotsMin));
    apSaveGameBuffer->SaveData(&sVolleyShotsMax, sizeof(sVolleyShotsMax));
    apSaveGameBuffer->SaveData(&fVolleyWaitMin, sizeof(fVolleyWaitMin));
    apSaveGameBuffer->SaveData(&fVolleyWaitMax, sizeof(fVolleyWaitMax));
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pWeapon, false);
    bool bhasTarget = pAttackTarget != 0;
    apSaveGameBuffer->SaveData(&bhasTarget, sizeof(bhasTarget));
    if (bhasTarget)
        PackageTarget_SaveGame(pAttackTarget, apSaveGameBuffer);
    bool bhasLocation = pTargetLocation != 0;
    apSaveGameBuffer->SaveData(&bhasLocation, sizeof(bhasLocation));
    if (bhasLocation)
        PackageLocation_SaveGame(pTargetLocation, apSaveGameBuffer);
}
}   // namespace ns_TESUseWeaponPackageData_SaveGame

// @f4 0x1407248f0  shared/ai/PackageDataUseWeapon.cpp:453
namespace ns_TESUseWeaponPackageData_LoadGame {
// Loads a saved record from a save-game reader: a run of 1-, 2- and 4-byte fields, a weapon form, then two
// optional parts that are created and loaded only when their presence flag is set.

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

// Allocates a block from the game heap.
inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
}


struct Reader;

void BGSLoadGameBuffer_LoadDataEndian(Reader* reader, void* destination, uint32_t size, uint32_t align);
void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form ID from the reader and resolves it.
inline TESForm* ReadForm(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return TESForm_GetFormByNumericID(formID);
}

struct PartA;
struct PartB;

PartA* PackageTarget_ctor(void* memory);
void PackageTarget_LoadGame(PartA* part, Reader* reader);
PartB* PackageLocation_ctor(void* memory);
void PackageLocation_LoadGame(PartB* part, Reader* reader);

struct TESUseWeaponPackageData
{
    void* unk00;            // 00
    PartA* pAttackTarget; // 08
    PartB* pTargetLocation; // 10
    uint8_t bAlwaysHit;          // 18
    uint8_t bDoNoDamage;          // 19
    uint8_t bCrouch;          // 1A
    uint8_t bHoldFire;          // 1B
    uint8_t bVolleyFire;          // 1C
    uint8_t bRepeatFire;          // 1D
    uint16_t sBurstCount;         // 1E
    uint16_t sVolleyShotsMin;         // 20
    uint16_t sVolleyShotsMax;         // 22
    uint32_t fVolleyWaitMin;         // 24
    uint32_t fVolleyWaitMax;         // 28
    TESObjectWEAP* pWeapon;  // 30
};

void TESUseWeaponPackageData_LoadGame(TESUseWeaponPackageData* record, Reader* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->bAlwaysHit, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->bDoNoDamage, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->bCrouch, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->bHoldFire, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->bVolleyFire, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->bRepeatFire, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->sBurstCount, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->sVolleyShotsMin, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->sVolleyShotsMax, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->fVolleyWaitMin, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &record->fVolleyWaitMax, 4, 4);
    record->pWeapon = dynamic_cast<TESObjectWEAP*>(ReadForm(apLoadGameBuffer));

    bool bhasTarget = false;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasTarget, 1, 1);
    if (bhasTarget) {
        void* memory = HeapAllocate(0x18);
        PartA* part = memory ? PackageTarget_ctor(memory) : 0;
        record->pAttackTarget = part;
        PackageTarget_LoadGame(part, apLoadGameBuffer);
    }

    bool bhasLocation = false;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasLocation, 1, 1);
    if (bhasLocation) {
        void* memory = HeapAllocate(0x20);
        PartB* part = memory ? PackageLocation_ctor(memory) : 0;
        record->pTargetLocation = part;
        PackageLocation_LoadGame(part, apLoadGameBuffer);
    }
}
}   // namespace ns_TESUseWeaponPackageData_LoadGame

// @f4 0x140724b20  shared/ai/PackageDataUseWeapon.cpp:491
namespace ns_UseWeaponActorPackageData_ctor {
struct UseWeaponActorPackageData;

struct UseWeaponActorPackageData
{
	void** pVtable;
	unsigned int hAttackTarget;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern void* UseWeaponActorPackageData_vftable[];

UseWeaponActorPackageData* UseWeaponActorPackageData_ctor(UseWeaponActorPackageData* apThis)
{
	apThis->pVtable = UseWeaponActorPackageData_vftable;
	apThis->hAttackTarget = BSUntypedPointerHandle_21_5_hNull;
	return apThis;
}
}   // namespace ns_UseWeaponActorPackageData_ctor

// @f4 0x140724b40  shared/ai/PackageDataUseWeapon.cpp:495
extern const char UseWeaponActorPackageData_vftable[];
void ActorPackageData_dtor(DispatchObject* self);

void UseWeaponActorPackageData_dtor(DispatchObject* self)
{
    self->dispatch = UseWeaponActorPackageData_vftable;
    ActorPackageData_dtor(self);
}

// @f4 0x140724b60  shared/ai/PackageDataUseWeapon.cpp:499
namespace ns_UseWeaponActorPackageData_HandleDeletedReference {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t UseWeaponActorPackageData_GetPackageType();  // vtable slot 1
    virtual void SaveGame();  // vtable slot 5
    virtual void HandleDeletedReference();  // vtable slot 9
};

// Does nothing in this class.
void UseWeaponActorPackageData::HandleDeletedReference()
{
}
}   // namespace ns_UseWeaponActorPackageData_HandleDeletedReference

// @f4 0x140724b70  shared/ai/PackageDataUseWeapon.cpp:504
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t UseWeaponActorPackageData_GetPackageType();  // vtable slot 1
    virtual void SaveGame();  // vtable slot 5
    virtual void HandleDeletedReference();  // vtable slot 9
};

// Does nothing in this class.
void UseWeaponActorPackageData::SaveGame()
{
}

// @f4 0x140724b80  shared/ai/PackageDataUseWeapon.cpp:510
namespace ns_UseWeaponActorPackageData_LoadGame {
extern int BSUntypedPointerHandle_21_5_hNull;

// An object whose 32-bit value at +0x8 is reset from a global default.
struct UseWeaponActorPackageData
{
	void* unk00;   // 00
	int hAttackTarget;   // 08

	void UseWeaponActorPackageData_LoadGame();
};

// Copies the global default into the value at +0x8.
void UseWeaponActorPackageData::UseWeaponActorPackageData_LoadGame()
{
	hAttackTarget = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_UseWeaponActorPackageData_LoadGame

// @f4 0x140724b90  shared/ai/PackageDataUseWeapon.cpp:515
namespace ns_UseWeaponActorPackageData_InitLoadGame {
extern int BSUntypedPointerHandle_21_5_hNull;

// An object whose 32-bit value at +0x8 is reset from a global default.
struct UseWeaponActorPackageData
{
	void* unk00;   // 00
	int hAttackTarget;   // 08

	void UseWeaponActorPackageData_InitLoadGame();
};

// Copies the global default into the value at +0x8.
void UseWeaponActorPackageData::UseWeaponActorPackageData_InitLoadGame()
{
	hAttackTarget = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_UseWeaponActorPackageData_InitLoadGame

// @f4 0x140724ba0  game/ai/AIProcess.h:1380
struct PointerAtStart {
  void *pointer;
};

void *PackageDataUseWeapon_lambda_32413bb1_ctor(PointerAtStart *object, void *value) {
  object->pointer = value;
  return object;
}

// @f4 0x140724bb0  game/ai/AIProcess.h:1380
namespace ns_PackageDataUseWeapon_lambda_32413bb1_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PackageDataUseWeapon_lambda_32413bb1_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PackageDataUseWeapon_lambda_32413bb1_operator_call

// @f4 0x140724be0  game/ai/AIProcess.h:1395
namespace ns_PackageDataUseWeapon_lambda_374ded76_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PackageDataUseWeapon_lambda_374ded76_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PackageDataUseWeapon_lambda_374ded76_operator_call

// @f4 0x140724c10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PackageDataUseWeapon_lambda_dccd8acd_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageDataUseWeapon_lambda_dccd8acd_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_PackageDataUseWeapon_lambda_dccd8acd_operator_call

// @f4 0x140724c90  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PackageDataUseWeapon_lambda_9aa8a799_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* value) {
    if (value->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, value->pEntry, *key);
    }
    return false;
}

// @f4 0x140724d40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataUseWeapon_lambda_8dac12c0_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool PackageDataUseWeapon_lambda_8dac12c0_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_PackageDataUseWeapon_lambda_8dac12c0_operator_call

// @f4 0x140724d90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataUseWeapon_lambda_8dac12c0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PackageDataUseWeapon_lambda_8dac12c0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_PackageDataUseWeapon_lambda_8dac12c0_helper_func_cdecl

// @f4 0x140724e10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataUseWeapon_lambda_ffe042d3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PackageDataUseWeapon_lambda_ffe042d3_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageDataUseWeapon_lambda_ffe042d3_operator_call

// @f4 0x140724e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PackageDataUseWeapon_lambda_ffe042d3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PackageDataUseWeapon_lambda_ffe042d3_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PackageDataUseWeapon_lambda_ffe042d3_helper_func_cdecl

// @f4 0x140724e80  game/ai/AIProcess.h:1441
namespace ns_PackageDataUseWeapon_lambda_f5cd2171_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PackageDataUseWeapon_lambda_f5cd2171_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PackageDataUseWeapon_lambda_f5cd2171_operator_call

// @f4 0x140724ec0  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PackageDataUseWeapon_lambda_54e3f174_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x140724f00  game/ai/AIProcess.h:1441
namespace ns_PackageDataUseWeapon_lambda_4a7745f2_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int PackageDataUseWeapon_lambda_4a7745f2_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_PackageDataUseWeapon_lambda_4a7745f2_operator_call

// @f4 0x140724f30  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectWEAP {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESObjectWEAP; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESObjectWEAP(Reader* reader, TESObjectWEAP** arpForm)
{
    uint32_t iformID = 0;
    bool bresult = BGSLoadGameBuffer_LoadFormID(reader, &iformID);
    *arpForm = dynamic_cast<TESObjectWEAP*>(TESForm_GetFormByNumericID(iformID));
    return bresult;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectWEAP

// @f4 0x140724fa0
namespace ns_ActorPackageData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ActorPackageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ActorPackageData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ActorPackageData_dtor(apArg1, apArg2);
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
}   // namespace ns_ActorPackageData_scalar_deleting_dtor

// @f4 0x140725000
namespace ns_TESUseWeaponPackageData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESUseWeaponPackageData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* TESUseWeaponPackageData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    TESUseWeaponPackageData_dtor(apArg1, apArg2);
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
}   // namespace ns_TESUseWeaponPackageData_scalar_deleting_dtor

// @f4 0x140725060
namespace ns_UseWeaponActorPackageData_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void ActorPackageData_dtor(void* object);

// src: RTTI (UseWeaponActorPackageData, vtable slot 0 is its scalar deleting destructor)
class UseWeaponActorPackageData
{
public:
	virtual ~UseWeaponActorPackageData() { ActorPackageData_dtor(this); }

	void* UseWeaponActorPackageData_scalar_deleting_dtor(unsigned int flags);
};

void* UseWeaponActorPackageData::UseWeaponActorPackageData_scalar_deleting_dtor(unsigned int flags)
{
	this->UseWeaponActorPackageData::~UseWeaponActorPackageData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_UseWeaponActorPackageData_scalar_deleting_dtor

// @f4 0x1407250c0  game/ai/ActorPackageData.h:58
namespace ns_ActorPackageData_ClearProcedureExecState {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void SetProcedureExecState();  // vtable slot 3
    virtual void ClearProcedureExecState();  // vtable slot 4
    virtual void InitLoadGame();  // vtable slot 7
    virtual void ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::ClearProcedureExecState()
{
}
}   // namespace ns_ActorPackageData_ClearProcedureExecState

// @f4 0x1407250d0  shared/ai/PackageDataUseWeapon.h:171
namespace ns_UseWeaponActorPackageData_GetPackageType {
// src: RTTI .?AVUseWeaponActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class UseWeaponActorPackageData {
public:
    virtual uint32_t GetPackageType();  // vtable slot 1
    virtual void UseWeaponActorPackageData_SaveGame();  // vtable slot 5
    virtual void UseWeaponActorPackageData_HandleDeletedReference();  // vtable slot 9
};

// Returns the constant 16 for this class.
uint32_t UseWeaponActorPackageData::GetPackageType()
{
    return PTYPE_USEWEAPON;
}
}   // namespace ns_UseWeaponActorPackageData_GetPackageType

// @f4 0x1407250e0  game/ai/ActorPackageData.h:56
class ActorPackageData;

int ActorPackageData_GetProcedureExecState(const ActorPackageData*)
{
    return 0;
}

// @f4 0x1407250f0  game/ai/ActorPackageData.h:62
namespace ns_ActorPackageData_InitLoadGame {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void SetProcedureExecState();  // vtable slot 3
    virtual void ClearProcedureExecState();  // vtable slot 4
    virtual void InitLoadGame();  // vtable slot 7
    virtual void ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::InitLoadGame()
{
}
}   // namespace ns_ActorPackageData_InitLoadGame

// @f4 0x140725100  game/ai/ActorPackageData.h:63
namespace ns_ActorPackageData_ResetPackData {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void SetProcedureExecState();  // vtable slot 3
    virtual void ClearProcedureExecState();  // vtable slot 4
    virtual void InitLoadGame();  // vtable slot 7
    virtual void ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::ResetPackData()
{
}
}   // namespace ns_ActorPackageData_ResetPackData

// @f4 0x140725110  game/ai/ActorPackageData.h:57
namespace ns_ActorPackageData_SetProcedureExecState {
// src: RTTI .?AVActorPackageData@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ActorPackageData {
public:
    virtual void SetProcedureExecState();  // vtable slot 3
    virtual void ClearProcedureExecState();  // vtable slot 4
    virtual void InitLoadGame();  // vtable slot 7
    virtual void ResetPackData();  // vtable slot 8
};

// Does nothing in this class.
void ActorPackageData::SetProcedureExecState()
{
}
}   // namespace ns_ActorPackageData_SetProcedureExecState

// @f4 0x142a630f0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataUseWeapon {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataUseWeapon();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataUseWeapon() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataUseWeapon);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PackageDataUseWeapon

// @f4 0x142a63120  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PackageDataUseWeapon()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a63130  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataUseWeapon {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataUseWeapon);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataUseWeapon

// @f4 0x142a63140  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataUseWeapon);
}

// @f4 0x142a63150  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon

// @f4 0x142a63160  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon

// @f4 0x142a63170  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PackageDataUseWeapon {
extern float DEG_15_PackageDataUseWeapon;
extern float DEG_1_PackageDataUseWeapon;

// Static initializer: scales the source value by 15.
void init_DEG_15_PackageDataUseWeapon()
{
    DEG_15_PackageDataUseWeapon = DEG_1_PackageDataUseWeapon * 15.0f;
}
}   // namespace ns_init_DEG_15_PackageDataUseWeapon

// @f4 0x142a63190  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PackageDataUseWeapon;
extern float DEG_1_PackageDataUseWeapon;

void init_DEG_1_PackageDataUseWeapon()
{
    DEG_1_PackageDataUseWeapon = DEG_TO_RAD_PackageDataUseWeapon;
}

// @f4 0x142a631b0  bsanimation/BSSubGraphDataTypes.h:71
extern char EmptyIdentifierSC_PackageDataUseWeapon;
void SubgraphIdentifier_ctor_uint64(void *object, int value);

void init_SubgraphDataUtils_EmptyIdentifierSC_PackageDataUseWeapon() { SubgraphIdentifier_ctor_uint64(&EmptyIdentifierSC_PackageDataUseWeapon, 0); }

// @f4 0x142a631c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataUseWeapon {
extern float DEG_15_PackageDataUseWeapon;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataUseWeapon;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataUseWeapon()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataUseWeapon = DEG_15_PackageDataUseWeapon;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PackageDataUseWeapon

// @f4 0x142bbccd0
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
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

// @f4 0x142bbcd30
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PackageDataUseWeapon()
{
}

// @f4 0x142bbcd40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataUseWeapon {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataUseWeapon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PackageDataUseWeapon

// @f4 0x142bbcd50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PackageDataUseWeapon

// @f4 0x142bbcd60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PackageDataUseWeapon
