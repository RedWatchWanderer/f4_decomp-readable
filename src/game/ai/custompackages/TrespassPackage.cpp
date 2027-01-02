// Functions of game/ai/custompackages/TrespassPackage in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NewOverloads.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Collector.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "fields/TrespassPackage.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

template <class L, class R> struct ArrayEqualFunctor;
template <class T0> class BSTEventSink;
namespace Trespass { struct Event; }

// @f4 0x140f5bb50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TrespassPackage_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TrespassPackage_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_TrespassPackage_lambda_3917b636_operator_call

// @f4 0x140f5bba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TrespassPackage_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TrespassPackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TrespassPackage_lambda_4b841932_operator_call

// @f4 0x140f5bbf0  game/ai/custompackages/TrespassPackage.cpp:36
namespace ns_Trespass_RegisterSink {
struct Object;
struct Owner;
Owner* Trespass_QEventSource(Object* object);
void BSTEventSource_Trespass_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Trespass_RegisterSink(Object* apSink)
{
    BSTEventSource_Trespass_Event_RegisterSink(Trespass_QEventSource(apSink), apSink);
}
}   // namespace ns_Trespass_RegisterSink

// @f4 0x140f5bc20  game/ai/custompackages/TrespassPackage.cpp:41
namespace ns_Trespass_UnregisterSink {
struct Object;
struct Owner;
Owner* Trespass_QEventSource(Object* object);
void BSTEventSource_Trespass_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Trespass_UnregisterSink(Object* apSink)
{
    BSTEventSource_Trespass_Event_UnregisterSink(Trespass_QEventSource(apSink), apSink);
}
}   // namespace ns_Trespass_UnregisterSink

// @f4 0x140f5bc50  game/ai/custompackages/TrespassPackage.cpp:46
namespace ns_Trespass_NotifyOfTrespass {
class Actor;
void* Trespass_QEventSource();
void BSTEventSource_Trespass_Event_Notify(void* apThis, void** apValue);

void Trespass_NotifyOfTrespass(void* apTrespasser)
{
	void* pValue = apTrespasser;
	BSTEventSource_Trespass_Event_Notify(Trespass_QEventSource(), &pValue);
}
}   // namespace ns_Trespass_NotifyOfTrespass

// @f4 0x140f5bc80  game/ai/custompackages/TrespassPackage.cpp:52
namespace ns_TrespassPackage_ctor {
extern "C" void TESPackage_ctor(void* self);
extern "C" void* TrespassPackage_vftable;

struct TrespassPackage {
    void* vtable;
    uint64_t unk08[0x18];
    uint64_t unkC8;
    uint64_t pOwner;
    uint32_t iCrimeNumber;
    uint32_t iwarninglevel;
};

extern "C" TrespassPackage* TrespassPackage_ctor(TrespassPackage* self)
{
    TESPackage_ctor(self);
    self->vtable = &TrespassPackage_vftable;
    self->iCrimeNumber = 0xFFFFFFFF;
    self->unkC8 = 0;
    self->pOwner = 0;
    self->iwarninglevel = 3;
    return self;
}
}   // namespace ns_TrespassPackage_ctor

// @f4 0x140f5bcd0  game/ai/custompackages/TrespassPackage.cpp:60
namespace ns_TrespassPackage_ctor_Actor {
extern uint8_t TrespassPackage_vftable[];
void TESPackage_ctor();
void TESPackage_SetPackType(uint64_t, uint64_t);
void PackageLocation_ctor(uint64_t);
void PackageLocation_SetLocReference(uint64_t, uint64_t);
void TESPackage_SetPackageLocation(uint64_t, uint64_t);
void PackageTarget_ctor(uint64_t);
void TESPackage_SetPackageTarget(uint64_t, uint64_t);
void PackageTarget_SetTargType(uint64_t, uint64_t);
void PackageTarget_SetTargReference(uint64_t, uint64_t);
void PackageTarget_SetTargValue(uint64_t, uint32_t);
void PackageTarget_dtor(uint64_t);
void PackageLocation_dtor(uint64_t);

uint64_t *
TrespassPackage_ctor_Actor(uint64_t *self,uint64_t apCriminal,uint64_t apOwner,uint32_t aiwarninglevel)

{
  fields::TrespassPackage* pThis = reinterpret_cast<fields::TrespassPackage*>(self);
  uint8_t newtarget [24];
  uint8_t loc [40];

  TESPackage_ctor();
  self[0x19] = 0;
  *self = (uint64_t)TrespassPackage_vftable;
  reinterpret_cast<uint64_t&>(pThis->pOwner) = apOwner;
  TESPackage_SetPackType((uint64_t)(self),(uint64_t)(0x17));
  pThis->PackData_iPackFlags |= 6;
  PackageLocation_ctor((uint64_t)(loc));
  PackageLocation_SetLocReference((uint64_t)(loc),apCriminal);
  TESPackage_SetPackageLocation((uint64_t)(self),(uint64_t)(loc));
  PackageTarget_ctor((uint64_t)(newtarget));
  TESPackage_SetPackageTarget((uint64_t)(self),(uint64_t)(newtarget));
  *(uint32_t *)(self + 0x18) = 0x12;
  PackageTarget_SetTargType(reinterpret_cast<uint64_t&>(pThis->pPackTarg),(uint64_t)(0));
  PackageTarget_SetTargReference(reinterpret_cast<uint64_t&>(pThis->pPackTarg),apCriminal);
  PackageTarget_SetTargValue(reinterpret_cast<uint64_t&>(pThis->pPackTarg),(uint32_t)(400));
  pThis->iCrimeNumber = 0xffffffff;
  *(uint32_t *)&((fields::TrespassPackage *)self)->iwarninglevel = aiwarninglevel;
  pThis->iNumberActors = 0;
  PackageTarget_dtor((uint64_t)(newtarget));
  PackageLocation_dtor((uint64_t)(loc));
  return self;
}
}   // namespace ns_TrespassPackage_ctor_Actor

// @f4 0x140f5bdf0  game/ai/custompackages/TrespassPackage.cpp:82
namespace ns_TrespassPackage_dtor {
struct PlayerCharacter
{
    char pad0[0x100];
    void* spExtraList; // +0x100
};

extern "C" void* TrespassPackage_vftable;
extern "C" void* pPlayer;
extern "C" void ExtraDataList_ClearTrespassPackage(void* self, void* obj);
extern "C" void TESPackage_dtor(void* self);

extern "C" void TrespassPackage_dtor(void* self)
{
    *reinterpret_cast<void**>(self) = &TrespassPackage_vftable;
    void* global = pPlayer;
    if (global != nullptr) {
        ExtraDataList_ClearTrespassPackage(reinterpret_cast<PlayerCharacter*>(global)->spExtraList, self);
    }
    TESPackage_dtor(self);
}
}   // namespace ns_TrespassPackage_dtor

// @f4 0x140f5be40  game/ai/custompackages/TrespassPackage.cpp:87
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int iFormFlags;
    int iFormID;
    int unk18;
    int unk1c;
    int PackData_iPackFlags;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int packSched_PSData_iDuration;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int OnBegin_eType;
    int OnBegin_TopicSubtypeUnion_eMode;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int OnEnd_eType;
    int OnEnd_TopicSubtypeUnion_eMode;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int OnChange_eType;
    int OnChange_TopicSubtypeUnion_eMode;
    int unkb8;
    int unkbc;
    int ePROCEDURE_TYPE;
    int uiRefCount;
    float fwarningtimer;
    int iwarning;
};
void TrespassPackage_ModWarning(Record* record, int ainumb)
{
    record->iwarning += ainumb;
}

// @f4 0x140f5be50  game/ai/custompackages/TrespassPackage.cpp:96
extern "C" void TESPackage_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* data, uint32_t a);

struct Src {
    uint8_t unk00[0xc8];
    float fwarningtimer;
    uint32_t iwarning;
    void* pOwner;
    uint32_t iCrimeNumber;
    uint32_t iwarninglevel;
    uint32_t iNumberActors;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void TrespassPackage_SaveGame(Src* src, Dst* apSaveGameBuffer)
{
    TESPackage_SaveGame(src);

    uint32_t idx = apSaveGameBuffer->iBufferPosition + 4;
    float f = src->fwarningtimer;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    uint32_t u_cc2 = src->iwarning;
    idx += 4;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u_cc2;
    apSaveGameBuffer->iBufferPosition = idx;

    uint32_t u_d82 = src->iCrimeNumber;
    idx += 4;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u_d82;
    apSaveGameBuffer->iBufferPosition = idx;

    uint32_t u_dc2 = src->iwarninglevel;
    idx += 4;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u_dc2;
    apSaveGameBuffer->iBufferPosition = idx;

    uint32_t u_e02 = src->iNumberActors;
    idx += 4;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = u_e02;
    apSaveGameBuffer->iBufferPosition = idx;

    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, src->pOwner, 0);
}

// @f4 0x140f5bf70  game/ai/custompackages/TrespassPackage.cpp:111
class BGSLoadFormBuffer;
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes
void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t* formID);                                  // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                                     // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVTrespassPackage@@, a TESPackage); fields from this function
struct TrespassPackage {
    uint8_t unk00[0xc8];
    float fwarningtimer;   // C8
    uint32_t iwarning;   // CC
    void* pOwner;      // D0 (a form, saved as its ID)
    uint32_t iCrimeNumber;   // D8
    uint32_t iwarninglevel;   // DC
    uint32_t iNumberActors;   // E0
};

void TESPackage_LoadGame(TrespassPackage* package, BGSLoadFormBuffer* buffer);  // TESPackage's load

// src: RTTI (slot 18 of TrespassPackage's vtable). Loads the base package, the
// 4-byte fields at +0xC8, +0xCC, +0xD8, +0xDC and +0xE0, then the form at +0xD0 (read as a form ID).
void TrespassPackage_LoadGame(TrespassPackage* package, BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESPackage_LoadGame(package, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &package->fwarningtimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &package->iwarning, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &package->iCrimeNumber, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &package->iwarninglevel, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &package->iNumberActors, 4, 4);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &formID);
    package->pOwner = TESForm_GetFormByNumericID(formID);
}

// @f4 0x140f5c050  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TrespassPackage_lambda_54218c50_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140f5c080  game/ai/AIProcess.h:1395
namespace ns_TrespassPackage_lambda_a233c70f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TrespassPackage_lambda_a233c70f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TrespassPackage_lambda_a233c70f_operator_call

// @f4 0x140f5c0a0  game/ai/custompackages/TrespassPackage.cpp:29
namespace ns_Trespass_QEventSource {
union U4860 {
    uint64_t q;
    struct { uint32_t lo; uint32_t hi; } d;
};

extern int S2_TrespassPackage;
extern volatile U4860 evtSource_TrespassPackage;
extern char evtSource_pSinksA_pBuffer_TrespassPackage;
extern char evtSource_pSinksA_iSize_TrespassPackage;
extern char evtSource_pPendingRegistersA_pBuffer_TrespassPackage;
extern char evtSource_pPendingRegistersA_iSize_TrespassPackage;
extern char evtSource_pPendingUnregistersA_pBuffer_TrespassPackage;
extern char evtSource_pPendingUnregistersA_iSize_TrespassPackage;
extern char evtSource_cNotifying_TrespassPackage;

extern void BSTArrayHeapAllocator_ctor(void*);
extern void BSTArrayBase_ctor(void*);
extern void atexit_atonexit(void*);
extern void atexit_Trespass_anonymous_namespace_QEventSource_evtSource();

void* Trespass_QEventSource()
{
    int guard = S2_TrespassPackage;
    if (!(guard & 1)) {
        S2_TrespassPackage = guard | 1;
        evtSource_TrespassPackage.d.lo = 0;
        evtSource_TrespassPackage.d.hi = 0;
        (void)evtSource_TrespassPackage.q;
        BSTArrayHeapAllocator_ctor(&evtSource_pSinksA_pBuffer_TrespassPackage);
        BSTArrayBase_ctor(&evtSource_pSinksA_iSize_TrespassPackage);
        BSTArrayHeapAllocator_ctor(&evtSource_pPendingRegistersA_pBuffer_TrespassPackage);
        BSTArrayBase_ctor(&evtSource_pPendingRegistersA_iSize_TrespassPackage);
        BSTArrayHeapAllocator_ctor(&evtSource_pPendingUnregistersA_pBuffer_TrespassPackage);
        BSTArrayBase_ctor(&evtSource_pPendingUnregistersA_iSize_TrespassPackage);
        evtSource_cNotifying_TrespassPackage = 0;
        atexit_atonexit((void*)&atexit_Trespass_anonymous_namespace_QEventSource_evtSource);
    }
    return (void*)&evtSource_TrespassPackage;
}
}   // namespace ns_Trespass_QEventSource

// @f4 0x140f5c150  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TrespassPackage_lambda_e82d032a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TrespassPackage_lambda_e82d032a_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_TrespassPackage_lambda_e82d032a_operator_call

// @f4 0x140f5c1d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TrespassPackage_lambda_dce50053_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TrespassPackage_lambda_dce50053_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_TrespassPackage_lambda_dce50053_operator_call

// @f4 0x140f5c280  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TrespassPackage_lambda_bb4fedf1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TrespassPackage_lambda_bb4fedf1_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TrespassPackage_lambda_bb4fedf1_operator_call

// @f4 0x140f5c2a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TrespassPackage_lambda_bb4fedf1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool TrespassPackage_lambda_bb4fedf1_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TrespassPackage_lambda_bb4fedf1_helper_func_cdecl

// @f4 0x140f5c2f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TrespassPackage_lambda_7e657b3c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TrespassPackage_lambda_7e657b3c_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TrespassPackage_lambda_7e657b3c_operator_call

// @f4 0x140f5c340  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TrespassPackage_lambda_7e657b3c_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TrespassPackage_lambda_7e657b3c_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TrespassPackage_lambda_7e657b3c_helper_func_cdecl

// @f4 0x140f5c3c0  game/ai/AIProcess.h:1441
namespace ns_TrespassPackage_lambda_d5a5ca68_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TrespassPackage_lambda_d5a5ca68_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TrespassPackage_lambda_d5a5ca68_operator_call

// @f4 0x140f5c400  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TrespassPackage_lambda_610e710a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x140f5c440  game/ai/AIProcess.h:1441
namespace ns_TrespassPackage_lambda_81c0d4cd_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t TrespassPackage_lambda_81c0d4cd_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_TrespassPackage_lambda_81c0d4cd_operator_call

// @f4 0x140f5c4a0  bscore/bstarrayalg.h:197
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_Trespass_Event_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<Trespass::Event>*,BSTEventSink<Trespass::Event>*>& arFunctor)
{
    int result = -1;
    uint32_t isize = arArray->count;
    for (uint32_t i = aiStartIndex; i < isize && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}

// @f4 0x140f5c4f0  bscore/bstarrayalg.h:220
struct PointerArray {
    void** pBuffer;
    uint32_t iAllocSize;
    uint32_t field_c;
    uint32_t iSize;
};
int32_t Find_BSTEventSink_Trespass_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->iSize && index == -1; ++i) {
        if (arArray->pBuffer[i] == arValue) {
            index = i;
        }
    }
    return index;
}

// @f4 0x140f5c540  bscore/bstarrayalg.h:305
namespace ns_IsInArray_Trespass_Event_ArrayEqualFunctor {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Trespass::Event>*, BSTEventSink<Trespass::Event>*>: tells whether two items are the same.
struct BSTEventSinkTrespass_EventEqualFunctor {
    bool operator()(const BSTEventSinkTrespass_Event* a, const BSTEventSinkTrespass_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkTrespass_EventPtrArray& arArray, BSTEventSinkTrespass_Event*& arValue, BSTEventSinkTrespass_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTrespass_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Trespass_Event_ArrayEqualFunctor

// @f4 0x140f5c5a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_Trespass_Event {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTrespass_EventPtrArray& arArray, BSTEventSinkTrespass_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTrespass_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Trespass_Event

// @f4 0x140f5c600  bscore/BSTArray.inl:43
namespace Trespass { struct Event; }
template BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x140f5c640  bscore/bstevent.h:126
namespace Trespass { struct Event; }
template BSTEventSource<Trespass::Event>::BSTEventSource();

// @f4 0x140f5c6c0  bscore/BSTArray.inl:155
namespace Trespass { struct Event; }
template BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140f5c720
namespace Trespass { struct Event; }
template BSTEventSource<Trespass::Event>::~BSTEventSource();

// @f4 0x140f5c810
namespace ns_TrespassPackage_scalar_deleting_dtor {
struct TrespassPackage;
struct Object2;

struct TrespassPackage
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x100];
    void* spExtraList; // +0x100
};

extern Object2* pPlayer;
extern unsigned char TrespassPackage_vftable[];
void* ExtraDataList_ClearTrespassPackage(void*, void*);
void* TESPackage_dtor(void*);

void* TrespassPackage_scalar_deleting_dtor(TrespassPackage* apArg1, int apArg2)
{
    apArg1->m0 = TrespassPackage_vftable;
    if (pPlayer != 0)
    {
        ExtraDataList_ClearTrespassPackage(pPlayer->spExtraList, apArg1);
    }
    TESPackage_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        operator delete(apArg1);
    }
    return apArg1;
}
}   // namespace ns_TrespassPackage_scalar_deleting_dtor

// @f4 0x140f5c890  bscore/BSTArray.inl:584
template<class T0> class BSTEventSink;
namespace Trespass { struct Event; }
template unsigned int BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::Add(BSTEventSink<Trespass::Event>* const&);

// @f4 0x140f5c8f0  bscore/BSTArray.inl:731
template<class T0> class BSTEventSink;
namespace Trespass { struct Event; }
template unsigned int BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140f5c930  bscore/BSTArray.inl:1188
template<class T0> class BSTEventSink;
namespace Trespass { struct Event; }
template void BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140f5c960  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template<class T0> class BSTEventSink;
namespace Trespass { struct Event; }
template void BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x140f5c970  game/ai/custompackages/TrespassPackage.h:70
namespace ns_TrespassPackage_IsPackageOwner {
class TrespassPackage;

bool TrespassPackage_IsPackageOwner(const TrespassPackage*)
{
    return false;
}
}   // namespace ns_TrespassPackage_IsPackageOwner

// @f4 0x140f5c980  bscore/BSTArray.inl:1478
template<class T0> class BSTEventSink;
namespace Trespass { struct Event; }
template void BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140f5c9b0  bscore/bstevent.h:207
namespace Trespass { struct Event; }
template void BSTEventSource<Trespass::Event>::Notify(const Trespass::Event&);

// @f4 0x140f5ccb0  bscore/bstevent.h:131
namespace Trespass { struct Event; }
template void BSTEventSource<Trespass::Event>::RegisterSink(BSTEventSink<Trespass::Event>*);

// @f4 0x140f5ce60  bscore/BSTArray.inl:1146
template<class T0> class BSTEventSink;
namespace Trespass { struct Event; }
template void BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140f5cec0  bscore/bstevent.h:166
namespace Trespass { struct Event; }
template void BSTEventSource<Trespass::Event>::UnregisterSink(BSTEventSink<Trespass::Event>*);

// @f4 0x142ab24b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage

// @f4 0x142ab24e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TrespassPackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab24f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage

// @f4 0x142ab2500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage

// @f4 0x142ab2510  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage);
}

// @f4 0x142ab2520  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage

// @f4 0x142ab2530  bscore/bscoremath.h:47
namespace ns_init_DEG_15_TrespassPackage {
extern float DEG_1_TrespassPackage;
extern float DEG_15_TrespassPackage;

// Derives one global setting from another at startup.
void init_DEG_15_TrespassPackage()
{
    DEG_15_TrespassPackage = DEG_1_TrespassPackage * 15.0f;
}
}   // namespace ns_init_DEG_15_TrespassPackage

// @f4 0x142ab2550  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TrespassPackage {
extern float DEG_TO_RAD_TrespassPackage;
extern float DEG_1_TrespassPackage;

void init_DEG_1_TrespassPackage()
{
    DEG_1_TrespassPackage = DEG_TO_RAD_TrespassPackage;
}
}   // namespace ns_init_DEG_1_TrespassPackage

// @f4 0x142ab2570  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TrespassPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TrespassPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TrespassPackage, 0);
}

// @f4 0x142ab2580  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TrespassPackage {
extern float fHk2BSScaleSC_TrespassPackage;
extern float fBS2HkScaleSC_TrespassPackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TrespassPackage()
{
    fBS2HkScaleSC_TrespassPackage = 1.0f / fHk2BSScaleSC_TrespassPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TrespassPackage

// @f4 0x142ab25a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TrespassPackage {
extern float DEG_15_TrespassPackage;
extern float fMaxAngleToConsiderForwardC_TrespassPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TrespassPackage()
{
    fMaxAngleToConsiderForwardC_TrespassPackage = DEG_15_TrespassPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TrespassPackage

// @f4 0x142ab25c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage {
extern float DEG_15_TrespassPackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage = DEG_15_TrespassPackage;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage

// @f4 0x142ab25e0  bspathfinding/MovementDefines.h:205
extern float DEG_1_TrespassPackage;
extern float fSmallAngleS_TrespassPackage;

void init_Movement_Constants_fSmallAngleS_TrespassPackage()
{
    fSmallAngleS_TrespassPackage = DEG_1_TrespassPackage;
}

// @f4 0x142ab2600  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TrespassPackage {
extern float DEG_1_TrespassPackage;
extern float fSmallAngleSpeedS_TrespassPackage;

void init_Movement_Constants_fSmallAngleSpeedS_TrespassPackage()
{
    fSmallAngleSpeedS_TrespassPackage = DEG_1_TrespassPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TrespassPackage

// @f4 0x142ab2620  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TrespassPackage {
extern float fBS2HkScaleSC_TrespassPackage;
extern float vBS2HkScaleSC_TrespassPackage;
extern float vBS2HkScaleSC_m128_f32_1_TrespassPackage;
extern float vBS2HkScaleSC_m128_f32_2_TrespassPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_TrespassPackage()
{
    vBS2HkScaleSC_TrespassPackage = fBS2HkScaleSC_TrespassPackage;
    vBS2HkScaleSC_m128_f32_1_TrespassPackage = fBS2HkScaleSC_TrespassPackage;
    vBS2HkScaleSC_m128_f32_2_TrespassPackage = fBS2HkScaleSC_TrespassPackage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TrespassPackage

// @f4 0x142ab2650  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_TrespassPackage {
extern float fHk2BSScaleSC_TrespassPackage;
extern float vHk2BSScaleSC_TrespassPackage;
extern float vHk2BSScaleSC_m128_f32_1_TrespassPackage;
extern float vHk2BSScaleSC_m128_f32_2_TrespassPackage;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_TrespassPackage()
{
    vHk2BSScaleSC_TrespassPackage = fHk2BSScaleSC_TrespassPackage;
    vHk2BSScaleSC_m128_f32_1_TrespassPackage = fHk2BSScaleSC_TrespassPackage;
    vHk2BSScaleSC_m128_f32_2_TrespassPackage = fHk2BSScaleSC_TrespassPackage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TrespassPackage

// @f4 0x142be6a90
extern "C" extern NiPtrElem BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[1 << 21];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = (1 << 21) - 1;
    NiPtrElem* p = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + (1 << 21);
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be6af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage

// @f4 0x142be6b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage

// @f4 0x142be6b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage

// @f4 0x142be6b20
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage()
{
}

// @f4 0x142be6b30
namespace ns_atexit_Trespass_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TrespassPackage;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TrespassPackage;
extern ElementArray evtSource_pSinksA_pBuffer_TrespassPackage;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Trespass_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TrespassPackage);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TrespassPackage);
    DestroyArray(&evtSource_pSinksA_pBuffer_TrespassPackage);
}
}   // namespace ns_atexit_Trespass_anonymous_namespace_QEventSource_evtSource
