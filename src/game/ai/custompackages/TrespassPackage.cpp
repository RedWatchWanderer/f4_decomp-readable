// Functions of game/ai/custompackages/TrespassPackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f5bb50
namespace ns_TrespassPackage_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TrespassPackage_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_TrespassPackage_lambda_3917b636_operator_call

// @f4 0x140f5bba0
namespace ns_TrespassPackage_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TrespassPackage_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TrespassPackage_lambda_4b841932_operator_call

// @f4 0x140f5bbf0
namespace ns_Trespass_RegisterSink {
struct Object;
struct Owner;
Owner* Trespass_QEventSource(Object* object);
void BSTEventSource_Trespass_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Trespass_RegisterSink(Object* object)
{
    BSTEventSource_Trespass_Event_RegisterSink(Trespass_QEventSource(object), object);
}
}   // namespace ns_Trespass_RegisterSink

// @f4 0x140f5bc20
namespace ns_Trespass_UnregisterSink {
struct Object;
struct Owner;
Owner* Trespass_QEventSource(Object* object);
void BSTEventSource_Trespass_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Trespass_UnregisterSink(Object* object)
{
    BSTEventSource_Trespass_Event_UnregisterSink(Trespass_QEventSource(object), object);
}
}   // namespace ns_Trespass_UnregisterSink

// @f4 0x140f5bc50
namespace ns_Trespass_NotifyOfTrespass {
void* Trespass_QEventSource();
void BSTEventSource_Trespass_Event_Notify(void* apThis, void** apValue);

void Trespass_NotifyOfTrespass(void* apValue)
{
	void* pValue = apValue;
	BSTEventSource_Trespass_Event_Notify(Trespass_QEventSource(), &pValue);
}
}   // namespace ns_Trespass_NotifyOfTrespass

// @f4 0x140f5bc80
namespace ns_TrespassPackage_ctor {
extern "C" void TESPackage_ctor(void* self);
extern "C" void* TrespassPackage_vftable;

struct TrespassPackage {
    void* vtable;
    uint64_t unk08[0x18];
    uint64_t unkC8;
    uint64_t unkD0;
    uint32_t unkD8;
    uint32_t unkDC;
};

extern "C" TrespassPackage* TrespassPackage_ctor(TrespassPackage* self)
{
    TESPackage_ctor(self);
    self->vtable = &TrespassPackage_vftable;
    self->unkD8 = 0xFFFFFFFF;
    self->unkC8 = 0;
    self->unkD0 = 0;
    self->unkDC = 3;
    return self;
}
}   // namespace ns_TrespassPackage_ctor

// @f4 0x140f5bcd0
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
TrespassPackage_ctor_Actor(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint32_t argument4)

{
  uint8_t value1 [24];
  uint8_t value2 [40];

  TESPackage_ctor();
  argument1[0x19] = 0;
  *argument1 = (uint64_t)TrespassPackage_vftable;
  argument1[0x1a] = argument3;
  TESPackage_SetPackType((uint64_t)(argument1),(uint64_t)(0x17));
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument1 + 4) | 6;
  PackageLocation_ctor((uint64_t)(value2));
  PackageLocation_SetLocReference((uint64_t)(value2),(uint64_t)(argument2));
  TESPackage_SetPackageLocation((uint64_t)(argument1),(uint64_t)(value2));
  PackageTarget_ctor((uint64_t)(value1));
  TESPackage_SetPackageTarget((uint64_t)(argument1),(uint64_t)(value1));
  *(uint32_t *)(argument1 + 0x18) = 0x12;
  PackageTarget_SetTargType((uint64_t)(argument1[8]),(uint64_t)(0));
  PackageTarget_SetTargReference((uint64_t)(argument1[8]),(uint64_t)(argument2));
  PackageTarget_SetTargValue((uint64_t)(argument1[8]),(uint32_t)(400));
  *(uint32_t *)(argument1 + 0x1b) = 0xffffffff;
  *(uint32_t *)((int64_t)argument1 + 0xdc) = argument4;
  *(uint32_t *)(argument1 + 0x1c) = 0;
  PackageTarget_dtor((uint64_t)(value1));
  PackageLocation_dtor((uint64_t)(value2));
  return argument1;
}
}   // namespace ns_TrespassPackage_ctor_Actor

// @f4 0x140f5bdf0
namespace ns_TrespassPackage_dtor {
extern "C" void* TrespassPackage_vftable;
extern "C" void* pPlayer_2;
extern "C" void ExtraDataList_ClearTrespassPackage(void* self, void* obj);
extern "C" void TESPackage_dtor(void* self);

extern "C" void TrespassPackage_dtor(void* self)
{
    *reinterpret_cast<void**>(self) = &TrespassPackage_vftable;
    void* global = pPlayer_2;
    if (global != nullptr) {
        ExtraDataList_ClearTrespassPackage(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0x100), self);
    }
    TESPackage_dtor(self);
}
}   // namespace ns_TrespassPackage_dtor

// @f4 0x140f5be40
namespace ns_TrespassPackage_ModWarning {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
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
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
};
void TrespassPackage_ModWarning(Record* record, int value)
{
    record->unkcc += value;
}
}   // namespace ns_TrespassPackage_ModWarning

// @f4 0x140f5be50
namespace ns_TrespassPackage_SaveGame {
extern "C" void TESPackage_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* data, uint32_t a);

struct Src {
    uint8_t unk00[0xc8];
    float f_c8;
    uint32_t u_cc;
    void* p_d0;
    uint32_t u_d8;
    uint32_t u_dc;
    uint32_t u_e0;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void TrespassPackage_SaveGame(Src* src, Dst* dst)
{
    TESPackage_SaveGame(src);

    uint32_t idx = dst->size + 4;
    float f = src->f_c8;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<float*>(dst->data + dst->size) = f;
    dst->size = idx;

    uint32_t v1 = src->u_cc;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v1;
    dst->size = idx;

    uint32_t v2 = src->u_d8;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v2;
    dst->size = idx;

    uint32_t v3 = src->u_dc;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v3;
    dst->size = idx;

    uint32_t v4 = src->u_e0;
    idx += 4;
    if (idx > dst->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(dst, idx);
    }
    *reinterpret_cast<uint32_t*>(dst->data + dst->size) = v4;
    dst->size = idx;

    BGSSaveGameBuffer_SaveFormID_TESForm(dst, src->p_d0, 0);
}
}   // namespace ns_TrespassPackage_SaveGame

// @f4 0x140f5bf70
namespace ns_TrespassPackage_LoadGame {
class TrespassPackageLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(TrespassPackageLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes
void BGSLoadGameBuffer_LoadFormID(TrespassPackageLoadBuffer* buffer, uint32_t* formID);                                  // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                                     // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVTrespassPackage@@, a TESPackage); fields from this function
struct TrespassPackageLoadView {
    uint8_t unk00[0xc8];
    uint32_t unkC8;   // C8
    uint32_t unkCC;   // CC
    void* unkD0;      // D0 (a form, saved as its ID)
    uint32_t unkD8;   // D8
    uint32_t unkDC;   // DC
    uint32_t unkE0;   // E0
};

void TESPackage_LoadGame(TrespassPackageLoadView* package, TrespassPackageLoadBuffer* buffer);  // TESPackage's load

// src: RTTI (slot 18 of TrespassPackage's vtable); the function's name is not known. Loads the base package, the
// 4-byte fields at +0xC8, +0xCC, +0xD8, +0xDC and +0xE0, then the form at +0xD0 (read as a form ID).
void TrespassPackage_LoadGame(TrespassPackageLoadView* package, TrespassPackageLoadBuffer* buffer)
{
    TESPackage_LoadGame(package, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkC8, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkCC, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkD8, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkDC, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &package->unkE0, 4, 4);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    package->unkD0 = TESForm_GetFormByNumericID(formID);
}
}   // namespace ns_TrespassPackage_LoadGame

// @f4 0x140f5c050
namespace ns_TrespassPackage_lambda_54218c50_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TrespassPackage_lambda_54218c50_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TrespassPackage_lambda_54218c50_operator_call

// @f4 0x140f5c080
namespace ns_TrespassPackage_lambda_a233c70f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TrespassPackage_lambda_a233c70f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TrespassPackage_lambda_a233c70f_operator_call

// @f4 0x140f5c0a0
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

// @f4 0x140f5c150
namespace ns_TrespassPackage_lambda_e82d032a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TrespassPackage_lambda_e82d032a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_TrespassPackage_lambda_e82d032a_operator_call

// @f4 0x140f5c1d0
namespace ns_TrespassPackage_lambda_dce50053_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TrespassPackage_lambda_dce50053_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_TrespassPackage_lambda_dce50053_operator_call

// @f4 0x140f5c280
namespace ns_TrespassPackage_lambda_bb4fedf1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TrespassPackage_lambda_bb4fedf1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TrespassPackage_lambda_bb4fedf1_operator_call

// @f4 0x140f5c2a0
namespace ns_TrespassPackage_lambda_bb4fedf1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool TrespassPackage_lambda_bb4fedf1_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TrespassPackage_lambda_bb4fedf1_helper_func_cdecl

// @f4 0x140f5c2f0
namespace ns_TrespassPackage_lambda_7e657b3c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TrespassPackage_lambda_7e657b3c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TrespassPackage_lambda_7e657b3c_operator_call

// @f4 0x140f5c340
namespace ns_TrespassPackage_lambda_7e657b3c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TrespassPackage_lambda_7e657b3c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TrespassPackage_lambda_7e657b3c_helper_func_cdecl

// @f4 0x140f5c3c0
namespace ns_TrespassPackage_lambda_d5a5ca68_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TrespassPackage_lambda_d5a5ca68_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_TrespassPackage_lambda_d5a5ca68_operator_call

// @f4 0x140f5c400
namespace ns_TrespassPackage_lambda_610e710a_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TrespassPackage_lambda_610e710a_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TrespassPackage_lambda_610e710a_operator_call

// @f4 0x140f5c440
namespace ns_TrespassPackage_lambda_81c0d4cd_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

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

uint32_t TrespassPackage_lambda_81c0d4cd_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_TrespassPackage_lambda_81c0d4cd_operator_call

// @f4 0x140f5c4a0
namespace ns_Find_Trespass_Event_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_Trespass_Event_ArrayEqualFunctor(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_Trespass_Event_ArrayEqualFunctor

// @f4 0x140f5c4f0
namespace ns_Find_BSTEventSink_Trespass_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_Trespass_Event(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_Trespass_Event

// @f4 0x140f5c540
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
bool IsInArray(BSTEventSinkTrespass_EventPtrArray& array, BSTEventSinkTrespass_Event*& key, BSTEventSinkTrespass_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkTrespass_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Trespass_Event_ArrayEqualFunctor

// @f4 0x140f5c5a0
namespace ns_IsInArray_BSTEventSink_Trespass_Event {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkTrespass_EventPtrArray& array, BSTEventSinkTrespass_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTrespass_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_Trespass_Event

// @f4 0x140f5c600
namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140f5c640
namespace ns_BSTEventSource_Trespass_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140F5C640 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140F5C640();
};

// Starts unlocked with empty lists.
LockedLists140F5C640::LockedLists140F5C640() : flag(false)
{
}
}   // namespace ns_BSTEventSource_Trespass_Event_ctor

// @f4 0x140f5c6c0
namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkTrespass_EventPtrArray::BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_dtor

// @f4 0x140f5c720
namespace ns_BSTEventSource_Trespass_Event_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_Trespass_Event_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_Trespass_Event_dtor

// @f4 0x140f5c810
namespace ns_TrespassPackage_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

extern Object2* pPlayer_2;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TrespassPackage_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ExtraDataList_ClearTrespassPackage(void*, void*);
void* TESPackage_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TrespassPackage_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = TrespassPackage_vftable;
    if (pPlayer_2 != 0)
    {
        ExtraDataList_ClearTrespassPackage(pPlayer_2->m100, apArg1);
    }
    TESPackage_dtor(apArg1);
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
}   // namespace ns_TrespassPackage_scalar_deleting_dtor

// @f4 0x140f5c890
namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_Add

// @f4 0x140f5c8f0
namespace ns_BSTArray_AddUninitialized_Trespass {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTrespass_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTrespass_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Trespass

// @f4 0x140f5c930
namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTrespass_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140f5c960
namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_DestructItems

// @f4 0x140f5c970
namespace ns_TrespassPackage_IsPackageOwner {
class TrespassPackage;

bool TrespassPackage_IsPackageOwner(const TrespassPackage*)
{
    return false;
}
}   // namespace ns_TrespassPackage_IsPackageOwner

// @f4 0x140f5c980
namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkTrespass_Event;  // BSTEventSink<Trespass::Event>

// BSTArray<BSTEventSink<Trespass::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkTrespass_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkTrespass_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkTrespass_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140f5c9b0
namespace ns_BSTEventSource_Trespass_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Trespass_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_Trespass_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_Trespass_Event_Notify

// @f4 0x140f5ccb0
namespace ns_BSTEventSource_Trespass_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_Trespass_Event_RegisterSink

// @f4 0x140f5ce60
namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140f5cec0
namespace ns_BSTEventSource_Trespass_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_Trespass_Event_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_Trespass_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Trespass_Event_UnregisterSink

// @f4 0x142ab24b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage

// @f4 0x142ab24e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TrespassPackage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TrespassPackage()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TrespassPackage

// @f4 0x142ab24f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage

// @f4 0x142ab2500
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage

// @f4 0x142ab2510
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage

// @f4 0x142ab2520
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage

// @f4 0x142ab2530
namespace ns_init_DEG_15_TrespassPackage {
extern float DEG_1_TrespassPackage;
extern float DEG_15_TrespassPackage;

// Derives one global setting from another at startup.
void init_DEG_15_TrespassPackage()
{
    DEG_15_TrespassPackage = DEG_1_TrespassPackage * 15.0f;
}
}   // namespace ns_init_DEG_15_TrespassPackage

// @f4 0x142ab2550
namespace ns_init_DEG_1_TrespassPackage {
extern float DEG_TO_RAD_TrespassPackage;
extern float DEG_1_TrespassPackage;

void init_DEG_1_TrespassPackage()
{
    DEG_1_TrespassPackage = DEG_TO_RAD_TrespassPackage;
}
}   // namespace ns_init_DEG_1_TrespassPackage

// @f4 0x142ab2570
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TrespassPackage {
extern unsigned char EmptyIdentifierSC_TrespassPackage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TrespassPackage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TrespassPackage, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TrespassPackage

// @f4 0x142ab2580
namespace ns_init_bhkConvert_fBS2HkScaleSC_TrespassPackage {
extern float fHk2BSScaleSC_TrespassPackage;
extern float fBS2HkScaleSC_TrespassPackage;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TrespassPackage()
{
    fBS2HkScaleSC_TrespassPackage = 1.0f / fHk2BSScaleSC_TrespassPackage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TrespassPackage

// @f4 0x142ab25a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TrespassPackage {
extern float DEG_15_TrespassPackage;
extern float fMaxAngleToConsiderForwardC_TrespassPackage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TrespassPackage()
{
    fMaxAngleToConsiderForwardC_TrespassPackage = DEG_15_TrespassPackage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TrespassPackage

// @f4 0x142ab25c0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage {
extern float DEG_15_TrespassPackage;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage = DEG_15_TrespassPackage;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TrespassPackage

// @f4 0x142ab25e0
namespace ns_init_Movement_Constants_fSmallAngleS_TrespassPackage {
extern float DEG_1_TrespassPackage;
extern float fSmallAngleS_TrespassPackage;

void init_Movement_Constants_fSmallAngleS_TrespassPackage()
{
    fSmallAngleS_TrespassPackage = DEG_1_TrespassPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TrespassPackage

// @f4 0x142ab2600
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TrespassPackage {
extern float DEG_1_TrespassPackage;
extern float fSmallAngleSpeedS_TrespassPackage;

void init_Movement_Constants_fSmallAngleSpeedS_TrespassPackage()
{
    fSmallAngleSpeedS_TrespassPackage = DEG_1_TrespassPackage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TrespassPackage

// @f4 0x142ab2620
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

// @f4 0x142ab2650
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
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TrespassPackage

// @f4 0x142be6af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TrespassPackage

// @f4 0x142be6b00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TrespassPackage

// @f4 0x142be6b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TrespassPackage

// @f4 0x142be6b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TrespassPackage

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
