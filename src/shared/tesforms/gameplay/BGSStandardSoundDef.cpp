// Functions of shared/tesforms/gameplay/BGSStandardSoundDef in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdlib.h>
#include "BSSpinLock.h"

// @f4 0x1404c19a0
namespace ns_BGSStandardSoundDef_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStandardSoundDef_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSStandardSoundDef_lambda_3917b636_operator_call

// @f4 0x1404c19f0
namespace ns_BGSStandardSoundDef_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSStandardSoundDef_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSStandardSoundDef_lambda_4b841932_operator_call

// @f4 0x1404c1ac0
namespace ns_BGSStandardSoundDef_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    void* m30; // +0x30
    uint8_t pad38[0x8];
    void* m40; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSISoundDescriptor_BSIPlaybackCharacteristics_vftable[];
extern unsigned char BGSStandardSoundDef_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSoundDescriptor_dtor(Object*);
void* TESCondition_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void BGSStandardSoundDef_dtor(Object* apArg1)
{
    void* value = apArg1->m40;
    apArg1->m0 = BGSStandardSoundDef_vftable;
    if (0 != value)
    {
        TESCondition_dtor(value);
        if (2 != MemoryManager_Instance_uiinitFence)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    apArg1->m40 = 0;
    apArg1->m30 = BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;
    if ((&apArg1->m18)[0])
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m18);
        apArg1->m28 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m28);
    BSTArrayHeapAllocator_dtor(&apArg1->m18);
    BGSSoundDescriptor_dtor(apArg1);
}
}   // namespace ns_BGSStandardSoundDef_dtor

// @f4 0x1404c1b70
namespace ns_BGSStandardSoundDef_InitItem {
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t BGSSoundOutput_RTTI_Type_Descriptor[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void BGSSoundDescriptor_InitItem(void);
extern void TESCondition_InitItem(uint64_t, uint64_t);

void BGSStandardSoundDef_InitItem(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int buffer8 [2];

  BGSSoundDescriptor_InitItem();
  buffer8[0] = 0;
  if (((*(int64_t *)(argument1 + 0x48) != 0) &&
      (buffer8[0] = *(int *)(argument1 + 0x48), buffer8[0] != 0)) && (argument2 != 0)) {
    value1 = TESForm_GetFile((uint64_t)(argument2), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(BGSSoundOutput_RTTI_Type_Descriptor), (int)(0));
    *(uint64_t *)(argument1 + 0x48) = value1;
  }
  if (*(int64_t *)(argument1 + 0x40) != 0) {
    TESCondition_InitItem((uint64_t)(*(int64_t *)(argument1 + 0x40)), (uint64_t)(argument2));
  }
  return;
}
}   // namespace ns_BGSStandardSoundDef_InitItem

// @f4 0x1404c1f00
namespace ns_BGSStandardSoundDef_GetTypeS {
extern int uiStandardSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSStandardSoundDef_GetTypeS()
{
    if (uiStandardSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiStandardSoundDefKey, "BGSStandardSoundDef", 0, 0);
    }
    return uiStandardSoundDefKey;
}
}   // namespace ns_BGSStandardSoundDef_GetTypeS

// @f4 0x1404c1f40
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyShift {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyShift(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyShift

// @f4 0x1404c1f50
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyVariance {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyVariance(UnkObject* self) {
    return self->unk09;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetFrequencyVariance

// @f4 0x1404c1f60
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetPriority {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetPriority(UnkObject* self) {
    return self->unk0A;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetPriority

// @f4 0x1404c1f70
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuationVariancedB {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t unk0A;
    uint8_t unk0B;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuationVariancedB(UnkObject* self) {
    return self->unk0B;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuationVariancedB

// @f4 0x1404c1f80
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuation {
struct UnkObject {
    uint64_t unk00;
    uint32_t unk08;
    uint16_t unk0C;
};

unsigned int BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuation(UnkObject* self) {
    return self->unk0C;
}
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_GetStaticAttenuation

// @f4 0x1404c1f90
namespace ns_BGSStandardSoundDef_DoGetMaxAudibleDistance {
extern float real_7f7fffff;

struct VirtualObject
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Inner
{
    uint8_t unknown000[0x28];
    VirtualObject* unknown028;
    uint8_t unknown030[0x10];
    uint8_t unknown040;
};

struct Outer
{
    uint8_t unknown000[0x48];
    Inner* unknown048;
};

float BGSStandardSoundDef_DoGetMaxAudibleDistance(Outer* outer)
{
    Inner* inner = outer->unknown048;
    float result = real_7f7fffff;
    if (inner != NULL && (inner->unknown040 & 1) != 0)
    {
        VirtualObject* object = inner->unknown028;
        if (object != NULL)
            result = object->unknown008();
    }
    return result;
}
}   // namespace ns_BGSStandardSoundDef_DoGetMaxAudibleDistance

// @f4 0x1404c1fc0
namespace ns_BGSStandardSoundDef_DoGetIsLoop {
struct ObjectState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t flags;
};

bool BGSStandardSoundDef_DoGetIsLoop(const ObjectState* state) {
    return (state->flags & 0x3800) != 0;
}
}   // namespace ns_BGSStandardSoundDef_DoGetIsLoop

// @f4 0x1404c1fe0
namespace ns_BGSStandardSoundDef_DoGetType {
extern int uiStandardSoundDefKey;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int BGSStandardSoundDef_DoGetType()
{
    if (uiStandardSoundDefKey == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiStandardSoundDefKey, "BGSStandardSoundDef", 0, 0);
    }
    return uiStandardSoundDefKey;
}
}   // namespace ns_BGSStandardSoundDef_DoGetType

// @f4 0x1404c2020
namespace ns_BGSStandardSoundDef_DoAudibilityTest {
struct SoundSub {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool v7();
};

struct SoundRef {
    char pad[0x20];
    SoundSub sub;
};

extern void* pPlayer_2;
bool TESCondition_IsTrue_TESObjectREFR(void* self, void* a, void* b);

class BGSStandardSoundDef {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual bool DoAudibilityTest();
    char pad[0x40 - 8];
    void* ref40;
    SoundRef* ref48;
};

bool BGSStandardSoundDef::DoAudibilityTest()
{
    if (ref48 && ref48->sub.v7()) {
        if (ref40 && !TESCondition_IsTrue_TESObjectREFR(ref40, pPlayer_2, pPlayer_2))
            return false;
        return true;
    }
    return false;
}
}   // namespace ns_BGSStandardSoundDef_DoAudibilityTest

// @f4 0x1404c23f0
namespace ns_BGSStandardSoundDef_DoMultiResolve {
// The argument reset.  src: traced callee
extern "C" void BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize(void* a1, int a2);

// The sound argument.  src: reasoned name
struct SoundArg {
    uint8_t m_pad000[8];
    void* m_pField8;   // +0x08
};

// The sound definition's virtual table; slot 1 starts the sound.  src: reasoned name
struct SoundDefVTable {
    void* m_pad000;
    bool (*m_pMethod1)(void* self, void* a2, float a3, void* a4);   // +0x08
};

// The sound definition.  src: RTTI (BGSStandardSoundDef)
struct SoundDef {
    SoundDefVTable* m_pVTable;   // +0x00
};

// Resets the argument and starts the sound.  src: reasoned name
bool BGSStandardSoundDef_DoMultiResolve(SoundDef* self, SoundArg* arg, void* a3)
{
    BSTArray_BSISoundDescriptor_Resolution_BSScrapArrayAllocator_SetSize(arg, 1);

    void* field8 = arg->m_pField8;
    return self->m_pVTable->m_pMethod1(self, field8, 0.0f, a3);
}
}   // namespace ns_BGSStandardSoundDef_DoMultiResolve

// @f4 0x1404c2440
namespace ns_BGSStandardSoundDef_DoGetMultiResolves {
class BGSStandardSoundDef;

bool BGSStandardSoundDef_DoGetMultiResolves(const BGSStandardSoundDef*)
{
    return false;
}
}   // namespace ns_BGSStandardSoundDef_DoGetMultiResolves

// @f4 0x1404c2450
namespace ns_TestConditions {
extern unsigned __int64 pPlayer_2;
unsigned char TESCondition_IsTrue_TESObjectREFR(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned char TestConditions(unsigned __int64 auiArg0)
{
	if (auiArg0)
	{
	unsigned char r0 = TESCondition_IsTrue_TESObjectREFR(auiArg0, pPlayer_2, pPlayer_2);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace ns_TestConditions

// @f4 0x1404c2500
namespace ns_BGSStandardSoundDef_lambda_3489ad1b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStandardSoundDef_lambda_3489ad1b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSStandardSoundDef_lambda_3489ad1b_operator_call

// @f4 0x1404c2580
namespace ns_BGSStandardSoundDef_lambda_a2b94432_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSStandardSoundDef_lambda_a2b94432_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSStandardSoundDef_lambda_a2b94432_operator_call

// @f4 0x1404c2610
namespace ns_BGSStandardSoundDef_lambda_1d9efc76_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSStandardSoundDef_lambda_1d9efc76_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSStandardSoundDef_lambda_1d9efc76_operator_call

// @f4 0x1404c2630
namespace ns_BGSStandardSoundDef_lambda_1d9efc76_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSStandardSoundDef_lambda_1d9efc76_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSStandardSoundDef_lambda_1d9efc76_helper_func_cdecl

// @f4 0x1404c2680
namespace ns_BGSStandardSoundDef_lambda_38ec23ed_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSStandardSoundDef_lambda_38ec23ed_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSStandardSoundDef_lambda_38ec23ed_operator_call

// @f4 0x1404c26d0
namespace ns_BGSStandardSoundDef_lambda_38ec23ed_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSStandardSoundDef_lambda_38ec23ed_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSStandardSoundDef_lambda_38ec23ed_helper_func_cdecl

// @f4 0x1404c2760
namespace ns_AutoRegisterCreator_ctor_BGSStandardSoundDef {
struct SoundCreatorMethods;
struct SoundCreator
{
    const SoundCreatorMethods* methods;
};

struct FactoryTable
{
    void* storage;
};

struct FactoryRegistry
{
    uint64_t registrationState;
    FactoryTable soundFactories;
};

extern const SoundCreatorMethods AutoRegisterFactory_vftable_BGSStandardSoundDef; // Base factory methods.
extern const SoundCreatorMethods AutoRegisterCreator_vftable_BGSStandardSoundDef; // Standard sound creator methods.

FactoryRegistry* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(FactoryTable* factories, const uint32_t* key, SoundCreator* const* creator);

SoundCreator* AutoRegisterCreator_ctor_BGSStandardSoundDef(SoundCreator* creator, const uint32_t& key)
{
    creator->methods = &AutoRegisterFactory_vftable_BGSStandardSoundDef;
    SoundCreator* factory = creator;
    FactoryRegistry* registry = BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(&registry->soundFactories, &key, &factory);
    creator->methods = &AutoRegisterCreator_vftable_BGSStandardSoundDef;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSStandardSoundDef

// @f4 0x1404c27b0
namespace ns_AutoRegisterFactory_ctor_BGSStandardSoundDef {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
extern const void* const AutoRegisterFactory_vftable_BGSStandardSoundDef;

void* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>, BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>>
// (constructor): registers the creator under its key with the BGSSoundDescriptor factory manager.
const void** AutoRegisterFactory_BGSStandardSoundDef(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_BGSStandardSoundDef;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_BGSAutoWeaponSoundDef_2(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()) + 8, key, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSStandardSoundDef

// @f4 0x1404c28e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSStandardSoundDef {
struct MemoryManager;
class BGSSoundDescriptor;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Creator interface for a record type.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
IBSTCreator<BGSSoundDescriptor>* AutoRegisterCreator_scalar_deleting_dtor_BGSStandardSoundDef(IBSTCreator<BGSSoundDescriptor>* creator, uint8_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1)
    {
        FreeMemory(creator);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSStandardSoundDef

// @f4 0x1404c2930
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSStandardSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator {
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BGSSoundDescriptor>* StandardSoundDefCreator_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSStandardSoundDef

// @f4 0x1404c2980
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSStandardSoundDef {
class BGSSoundDescriptor;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<BGSSoundDescriptor>* BSTDerivedCreator_BGSStandardSoundDef_ScalarDeletingDestructor(IBSTCreator<BGSSoundDescriptor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BGSSoundDescriptor>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSStandardSoundDef

// @f4 0x1404c29d0
namespace ns_BGSStandardSoundDef_scalar_deleting_dtor {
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

class BGSStandardSoundDef
{
public:
    BGSStandardSoundDef* BGSStandardSoundDef_scalar_deleting_dtor(uint32_t flags);
};

void BGSStandardSoundDef_dtor(BGSStandardSoundDef* object);

// Deleting destructor: runs the destructor and frees the object when asked to.
BGSStandardSoundDef* BGSStandardSoundDef::BGSStandardSoundDef_scalar_deleting_dtor(uint32_t flags)
{
    BGSStandardSoundDef_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BGSStandardSoundDef_scalar_deleting_dtor

// @f4 0x1404c2a30
namespace ns_BSISoundDescriptor_BSIPlaybackCharacteristics_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSISoundDescriptor_BSIPlaybackCharacteristics_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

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
}   // namespace ns_BSISoundDescriptor_BSIPlaybackCharacteristics_scalar_deleting_dtor

// @f4 0x1404c2a80
namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSStandardSoundDef_SoundPlaybackCharacteristics_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSISoundDescriptor_BSIPlaybackCharacteristics_vftable;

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
}   // namespace ns_BGSStandardSoundDef_SoundPlaybackCharacteristics_scalar_deleting_dtor

// @f4 0x1404c2ad0
namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_Add_BGSStandardSoundDef {
// vtable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

// An entry of a resource identifier list: file, extension and directory indices.
// BSResource::ID  src: PDB 1.10.155
namespace BSResource {
    struct ID {
        unsigned int uiFile;   // +0x00
        unsigned int uiExt;    // +0x04
        unsigned int uiDir;    // +0x08
    };
}

// BSTArray<BSResource::ID, BSTArrayHeapAllocator>  src: PDB 1.10.155
struct IDArray : BSTArrayHeapAllocator {
    BSTArrayBase base;  // size and the shared add logic
};

// The allocator callback value BSTArrayBase::AddUninitialized works through; it points
// back at the array whose element block it grows.  src: PDB 1.10.155
struct IDArrayFunctor {
    const void* vftable;
    IDArray* allocator;
};

// Appends one entry at the end of the array and returns its index.
// BSTArray<BSResource::ID, BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_BSResource_ID_BSTArrayHeapAllocator_Add(IDArray* array, BSResource::ID* amValue)
{
    unsigned int iAllocSize = array->capacity;

    IDArrayFunctor arFunctor;
    arFunctor.allocator = array;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

    uint32_t result = array->base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), iAllocSize,
        sizeof(BSResource::ID));

    BSResource::ID* entry = static_cast<BSResource::ID*>(array->data) + result;
    if (entry != nullptr) {
        entry->uiFile = amValue->uiFile;
        entry->uiExt = amValue->uiExt;
        entry->uiDir = amValue->uiDir;
    }
    return result;
}
}   // namespace ns_BSTArray_BSResource_ID_BSTArrayHeapAllocator_Add_BGSStandardSoundDef

// @f4 0x1404c2b40
namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    __forceinline void* Data() {
        return (capacityFlags & 0x80000000) ? static_cast<void*>(&storage) : storage.heap;
    }

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        void* heap;
        uint8_t local[Size];
    } storage;
};

class TESForm;

struct FormSmallArray : BSTSmallArrayHeapAllocator<0x18>, BSTArrayBase {
    uint32_t BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef(TESForm* const& form);
};

// Appends form; returns its index.
uint32_t FormSmallArray::BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef(TESForm* const& form) {
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    uint32_t index = AddUninitialized(functor, capacityFlags & 0x7fffffff, sizeof(TESForm*));
    new (&static_cast<TESForm**>(Data())[index]) TESForm*(form);
    return index;
}
}   // namespace ns_BSTArray_BSAudioMonitor_Request_BSTSmallArrayHeapAllocator_24_Add_BGSStandardSoundDef

// @f4 0x1404c2bb0
namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Create {
class MemoryManager;
class BGSStandardSoundDef;
class BGSSoundDescriptor;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSStandardSoundDef* BGSStandardSoundDef_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor> {
public:
    virtual ~BSTDerivedCreator();
    virtual BGSStandardSoundDef* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
BGSStandardSoundDef* BSTDerivedCreator<BGSStandardSoundDef, BGSSoundDescriptor>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x58;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSStandardSoundDef_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Create

// @f4 0x1404c2c00
namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy {
class BGSStandardSoundDef
{
public:
    virtual ~BGSStandardSoundDef();
};

class BGSStandardSoundDefCreator
{
public:
    void BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy(BGSStandardSoundDef* item);
};

void BGSStandardSoundDefCreator::BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy(BGSStandardSoundDef* item)
{
    delete item;
}
}   // namespace ns_BSTDerivedCreator_BGSStandardSoundDef_BGSSoundDescriptor_Destroy

// @f4 0x1404c2c20
namespace ns_BSISoundOutputModel_GetAudibility {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BSISoundOutputModel_GetAudibility(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s7();
    return;
}
}   // namespace ns_BSISoundOutputModel_GetAudibility

// @f4 0x1404c2c30
namespace ns_BGSSoundOutput_GetMaxAudibleDistance {
struct Child
{
    virtual void unknown000();
    virtual float unknown008();
};

struct Holder
{
    uint8_t unknown000[0x28];
    Child* unknown028;
};

extern float real_7f7fffff;

float BGSSoundOutput_GetMaxAudibleDistance(Holder* object)
{
    Child* child = object->unknown028;
    if (child != 0)
        return child->unknown008();
    return real_7f7fffff;
}
}   // namespace ns_BGSSoundOutput_GetMaxAudibleDistance

// @f4 0x1404c2c50
namespace ns_BGSStandardSoundDef_IsLoop {
struct ObjectState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t flags;
};

bool BGSStandardSoundDef_IsLoop(const ObjectState* state) {
    return (state->flags & 0x3800) != 0;
}
}   // namespace ns_BGSStandardSoundDef_IsLoop

// @f4 0x1404c2c60
namespace ns_BGSStandardSoundDef_QBigRumbleSend {
struct Object {
    uint8_t pad0[0x50];
    uint32_t field;
};

uint32_t BGSStandardSoundDef_QBigRumbleSend(Object* obj)
{
    uint8_t high = (uint8_t)(obj->field >> 28);
    return high & 0xf;
}
}   // namespace ns_BGSStandardSoundDef_QBigRumbleSend

// @f4 0x1404c2c70
namespace ns_BGSSoundDescriptor_QCategory {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSSoundDescriptor_QCategory(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSSoundDescriptor_QCategory

// @f4 0x1404c2c80
namespace ns_BGSStandardSoundDef_QFlags {
struct Object
{
    uint8_t unk00[0x50];
    uint32_t value; // 0x50
};

// Returns the 32-bit field at offset 0x50.
uint32_t BGSStandardSoundDef_QFlags(const Object* object)
{
    return object->value;
}
}   // namespace ns_BGSStandardSoundDef_QFlags

// @f4 0x1404c2c90
namespace ns_BGSStandardSoundDef_QOutputModel {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* BGSStandardSoundDef_QOutputModel(UnkObject* self) {
    return self->unk48;
}
}   // namespace ns_BGSStandardSoundDef_QOutputModel

// @f4 0x1404c2ca0
namespace ns_BGSStandardSoundDef_QSidechainSend {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint16_t unk50;
    uint8_t unk52;
};

unsigned int BGSStandardSoundDef_QSidechainSend(UnkObject* self) {
    return self->unk52;
}
}   // namespace ns_BGSStandardSoundDef_QSidechainSend

// @f4 0x1404c2cb0
namespace ns_BGSStandardSoundDef_QSmallRumbleSend {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned short unk50;
    unsigned char unk52;
    unsigned char flags;
};

unsigned int BGSStandardSoundDef_QSmallRumbleSend(const Record* record)
{
    return record->flags & 0x0fu;
}
}   // namespace ns_BGSStandardSoundDef_QSmallRumbleSend

// @f4 0x1429d0940
namespace ns_init_DEG_15_BGSStandardSoundDef {
extern float DEG_1_BGSStandardSoundDef;
extern float real_41700000;
extern float DEG_15_BGSStandardSoundDef;

void init_DEG_15_BGSStandardSoundDef()
{
	DEG_15_BGSStandardSoundDef = real_41700000 * DEG_1_BGSStandardSoundDef;
}
}   // namespace ns_init_DEG_15_BGSStandardSoundDef

// @f4 0x1429d0960
namespace ns_init_DEG_1_BGSStandardSoundDef {
extern float DEG_TO_RAD_BGSStandardSoundDef;
extern float DEG_1_BGSStandardSoundDef;

void init_DEG_1_BGSStandardSoundDef()
{
    DEG_1_BGSStandardSoundDef = DEG_TO_RAD_BGSStandardSoundDef;
}
}   // namespace ns_init_DEG_1_BGSStandardSoundDef

// @f4 0x1429d0980
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSStandardSoundDef {
extern unsigned char EmptyIdentifierSC_BGSStandardSoundDef[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSStandardSoundDef()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSStandardSoundDef, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSStandardSoundDef

// @f4 0x1429d0990
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStandardSoundDef {
extern float fHk2BSScaleSC_BGSStandardSoundDef;
extern float fBS2HkScaleSC_BGSStandardSoundDef;

float init_bhkConvert_fBS2HkScaleSC_BGSStandardSoundDef()
{
    fBS2HkScaleSC_BGSStandardSoundDef = 1.0f / fHk2BSScaleSC_BGSStandardSoundDef;
    return 1.0f / fHk2BSScaleSC_BGSStandardSoundDef;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSStandardSoundDef

// @f4 0x1429d09b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStandardSoundDef {
extern float DEG_15_BGSStandardSoundDef;
extern float fMaxAngleToConsiderForwardC_BGSStandardSoundDef;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStandardSoundDef()
{
    fMaxAngleToConsiderForwardC_BGSStandardSoundDef = DEG_15_BGSStandardSoundDef;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSStandardSoundDef

// @f4 0x1429d09d0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSStandardSoundDef {
extern float DEG_1_BGSStandardSoundDef;
extern float fSmallAngleS_BGSStandardSoundDef;

void init_Movement_Constants_fSmallAngleS_BGSStandardSoundDef()
{
    fSmallAngleS_BGSStandardSoundDef = DEG_1_BGSStandardSoundDef;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSStandardSoundDef

// @f4 0x1429d09f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSStandardSoundDef {
extern float DEG_1_BGSStandardSoundDef;
extern float fSmallAngleSpeedS_BGSStandardSoundDef;

void init_Movement_Constants_fSmallAngleSpeedS_BGSStandardSoundDef()
{
    fSmallAngleSpeedS_BGSStandardSoundDef = DEG_1_BGSStandardSoundDef;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSStandardSoundDef

// @f4 0x1429d0a10
namespace ns_init_registerBGSSoundDescriptorStandard {
extern uint32_t uiStandardSoundDefKey;
extern void* registerBGSSoundDescriptorStandard;
extern char AutoRegisterFactory_vftable_BGSStandardSoundDef;
extern char AutoRegisterCreator_vftable_BGSStandardSoundDef;
extern char atexit_registerBGSSoundDescriptorStandard;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance_BGSSoundDescriptor();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash_BGSSoundDescriptor(Registry* registry);
int atexit_atonexit(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSSoundDescriptorStandard() {
    if (uiStandardSoundDefKey == 0) {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&uiStandardSoundDefKey, "BGSStandardSoundDef", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = uiStandardSoundDefKey;
        registerBGSSoundDescriptorStandard = &AutoRegisterFactory_vftable_BGSStandardSoundDef;
        void* factory = &registerBGSSoundDescriptorStandard;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance_BGSSoundDescriptor()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt_BGSAutoWeaponSoundDef(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash_BGSSoundDescriptor(registry);
        }
    }
    registerBGSSoundDescriptorStandard = &AutoRegisterCreator_vftable_BGSStandardSoundDef;
    return atexit_atonexit(&atexit_registerBGSSoundDescriptorStandard);
}
}   // namespace ns_init_registerBGSSoundDescriptorStandard

// @f4 0x1429d0b10
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStandardSoundDef {
extern "C" float fBS2HkScaleSC_BGSStandardSoundDef;
extern "C" float vBS2HkScaleSC_BGSStandardSoundDef;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSStandardSoundDef;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSStandardSoundDef;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSStandardSoundDef()
{
    float v = fBS2HkScaleSC_BGSStandardSoundDef;
    vBS2HkScaleSC_BGSStandardSoundDef = v;
    vBS2HkScaleSC_m128_f32_1_BGSStandardSoundDef = v;
    vBS2HkScaleSC_m128_f32_2_BGSStandardSoundDef = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSStandardSoundDef

// @f4 0x1429d0b40
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStandardSoundDef {
extern "C" float fHk2BSScaleSC_BGSStandardSoundDef;
extern "C" float vHk2BSScaleSC_BGSStandardSoundDef;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSStandardSoundDef;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSStandardSoundDef;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSStandardSoundDef()
{
    float v = fHk2BSScaleSC_BGSStandardSoundDef;
    vHk2BSScaleSC_BGSStandardSoundDef = v;
    vHk2BSScaleSC_m128_f32_1_BGSStandardSoundDef = v;
    vHk2BSScaleSC_m128_f32_2_BGSStandardSoundDef = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSStandardSoundDef

// @f4 0x142b6bff0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStandardSoundDef {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSStandardSoundDef

// @f4 0x142b6c080
namespace ns_atexit_registerBGSSoundDescriptorStandard {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BGSSoundDescriptor_vftable;
extern void* registerBGSSoundDescriptorStandard;

void atexit_registerBGSSoundDescriptorStandard()
{
    registerBGSSoundDescriptorStandard = &IBSTCreator_BGSSoundDescriptor_vftable;
}
}   // namespace ns_atexit_registerBGSSoundDescriptorStandard
