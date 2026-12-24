// Functions of game/script/BGSGameScriptInventoryObj in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x1412c64a0
namespace ns_GameScript_FormOrInventoryObj_ctor_BGSGameScriptInventoryObj {
struct Object
{
	unsigned __int64 u0;
	unsigned short u8;
};


Object* GameScript_FormOrInventoryObj_ctor_BGSGameScriptInventoryObj(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_GameScript_FormOrInventoryObj_ctor_BGSGameScriptInventoryObj

// @f4 0x1412c64c0
namespace ns_GameScript_FormOrInventoryObj_ctor_uint64 {
uint64_t GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_GameVM;

uint64_t GameScript_FormOrInventoryObj_ctor_uint64(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint16_t*>(arg1 + 0x8) = static_cast<uint16_t>(0);
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_GameVM;
    outputValue1 = static_cast<uint64_t>(0);
    GameScript_HandlePolicy_GetInventoryObjOrFormFromHandle((value3 + 0x1e0), arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg1 + 0x8, arg1);
    const uint64_t value6 = outputValue1;
    if (value6 == 0) {
        return arg1;
    }
    *reinterpret_cast<uint64_t*>(arg1) = value6;
    return arg1;
}
}   // namespace ns_GameScript_FormOrInventoryObj_ctor_uint64

// @f4 0x1412c6520
namespace ns_GameScript_FormOrInventoryObj_GetForm {
struct Obj {
    void* m_value;
    unsigned short m_type;
};

void* GameScript_FormOrInventoryObj_GetForm(Obj* self) { return self->m_type == 0 ? self->m_value : 0; }
}   // namespace ns_GameScript_FormOrInventoryObj_GetForm

// @f4 0x1412c6540
namespace ns_GameScript_FormOrInventoryObj_GetContainer {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_FormOrInventoryObj_GetContainer(char* arg0)
{
    uint16_t value1 = *reinterpret_cast<uint16_t*>((arg0 + 0x8));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* value3 = *reinterpret_cast<char**>(value2);
        return (*reinterpret_cast<uint32_t (***)(char*)>(value2))[51](value2);
    }
    return 0;
}
}   // namespace ns_GameScript_FormOrInventoryObj_GetContainer

// @f4 0x1412c6560
namespace ns_GameScript_FormOrInventoryObj_GetUniqueID {
struct UnkObject {
    uint64_t unk00;
    uint16_t unk08;
};

unsigned int GameScript_FormOrInventoryObj_GetUniqueID(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_GameScript_FormOrInventoryObj_GetUniqueID

// @f4 0x1412c6570
namespace ns_GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj {
struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned short u10;
};


Object* GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_GameScript_RefrOrInventoryObj_ctor_BGSGameScriptInventoryObj

// @f4 0x1412c6590
namespace ns_GameScript_RefrOrInventoryObj_ctor_uint64 {
class TESObjectREFR;
// The script machine's handle policy (a polymorphic object).  src: modding community (F4SE IObjectHandlePolicy)
class HandlePolicy {
public:
    void* vtable;
};

// What a script object handle refers to: the reference (may be null), its owner and a unique id.  src: modding community (F4SE VMRefHandle)
struct VMRefHandle {
    TESObjectREFR* refr;
    TESObjectREFR* owner;
    uint16_t uniqueId;
};

// The game's script machine: its handle policy object at 0x1e0.  src: modding community (F4SE GameVM)
class GameVM {
public:
    char unk000[0x1e0];
    HandlePolicy handlePolicy;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

void GameScript_HandlePolicy_GetInventoryObjFromHandle(HandlePolicy* policy, uint64_t handle, TESObjectREFR** owner, uint16_t* uniqueId, TESObjectREFR** refr);

// Resolves a script object handle into the reference it stands for (all empty when it resolves to nothing).  src: modding community (F4SE 0.6.23)
VMRefHandle* GetRefFromHandle(VMRefHandle* ref, uint64_t handle)
{
    ref->refr = 0;
    ref->owner = 0;
    ref->uniqueId = 0;
    GameScript_HandlePolicy_GetInventoryObjFromHandle(&BSTSingletonSDMBase_pinstanceS_GameVM->handlePolicy, handle, &ref->owner, &ref->uniqueId, &ref->refr);
    return ref;
}
}   // namespace ns_GameScript_RefrOrInventoryObj_ctor_uint64

// @f4 0x1412c6d20
namespace ns_GameScript_IsInContainer_FormOrInventoryObj {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
	unsigned short u8;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual unsigned __int64 V51();
};

unsigned char GameScript_IsInContainer_FormOrInventoryObj(Object* apThis)
{
	if (apThis->u8)
	{
	unsigned __int64 r0 = apThis->p0->V51();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	if (apThis->u8)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_GameScript_IsInContainer_FormOrInventoryObj

// @f4 0x1412c6d60
namespace ns_GameScript_IsInContainer_RefrOrInventoryObj {
// Reasoned: whether there is an object (0x08) and a nonzero count (0x10).
struct GameScript_IsInContainer_RefrOrInventoryObj_Object
{
    bool GameScript_IsInContainer_RefrOrInventoryObj() const;

    uint64_t unk00;
    void*    object; // 0x08
    uint16_t count;  // 0x10
};

bool GameScript_IsInContainer_RefrOrInventoryObj_Object::GameScript_IsInContainer_RefrOrInventoryObj() const
{
    if (object && count)
        return true;
    return false;
}
}   // namespace ns_GameScript_IsInContainer_RefrOrInventoryObj

// @f4 0x1412c6d80
namespace ns_BGSGameScriptInventoryObj_lambda_bd0e4167_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSGameScriptInventoryObj_lambda_bd0e4167_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_bd0e4167_ctor

// @f4 0x1412c6d90
namespace ns_BGSGameScriptInventoryObj_lambda_bd0e4167_operator_call {
// The registry the visitor hands items to: a table at 0x200.

struct ItemRegistry
{
    uint8_t unk000[0x200];
    uint8_t table[0x10];  // 0x200
};

extern ItemRegistry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* item, uint32_t key);

// Visitor: registers a present item under its key; always returns false.
bool BGSGameScriptInventoryObj_lambda_bd0e4167_operator_call(const uint32_t* key, void* const* item)
{
    if (*item)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, *item, *key);
    return false;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_bd0e4167_operator_call

// @f4 0x1412c6e10
namespace ns_BGSGameScriptInventoryObj_lambda_5e4f498e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptInventoryObj_lambda_5e4f498e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_5e4f498e_operator_call

// @f4 0x1412c70b0
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj(Owner* owner, void* key, Container* container, RegistryEx* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryObj

// @f4 0x1412c73b0
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryObj

// @f4 0x1412c74a0
namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptInventoryObj_lambda_a1d9fca8_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_operator_call

// @f4 0x1412c74f0
namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptInventoryObj_lambda_a1d9fca8_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSGameScriptInventoryObj_lambda_a1d9fca8_helper_func_cdecl

// @f4 0x1412c7570
namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptInventoryObj_lambda_e1a4e420_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_operator_call

// @f4 0x1412c7590
namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BGSGameScriptInventoryObj_lambda_e1a4e420_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_BGSGameScriptInventoryObj_lambda_e1a4e420_helper_func_cdecl

// @f4 0x1412c75f0
namespace ns_BSScript_TypeTraits_TESForm_CreateVarFromValue_BGSGameScriptInventoryObj {
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj(void* apThis);

void* BSScript_TypeTraits_TESForm_CreateVarFromValue_BGSGameScriptInventoryObj(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryObj(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_CreateVarFromValue_BGSGameScriptInventoryObj

// @f4 0x1412c7610
namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptInventoryObj {
void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj(void* apThis);

void* BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptInventoryObj(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryObj(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESObjectREFR_CreateVarFromValue_BGSGameScriptInventoryObj

// @f4 0x1412c7650
namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj {
struct RefObj {
    virtual void* Delete(uint32_t flags);
    long refCount;
};
struct Src {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual bool Get(uint32_t i, RefObj** out);
};
extern uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, RefObj** in, uint32_t flag);

uint64_t* BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj(uint64_t* result, Src* src) {
    RefObj* ref = 0;
    uint64_t out;
    uint64_t tmp;
    uint64_t* pk;
    if (src->Get(0, &ref)) {
        pk = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&out, &ref, 0);
    } else {
        tmp = 0;
        *(uint32_t*)&tmp = 1;
        pk = &tmp;
    }
    *result = *pk;
    RefObj* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        r->Delete(1);
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj

// @f4 0x1412c7750
namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj_2 {
// Script type information: a raw type code, or a complex type pointer with bit 0 marking an array.
class TypeInfo {
public:
    TypeInfo(uint32_t kind) : raw(0) { rawType = kind; }

    union {
        uint64_t raw;
        uint32_t rawType;
    };
};

class IComplexType {
public:
    virtual ~IComplexType();

    long refCount;  // 08
};

struct ComplexTypePointer {
    IComplexType* object;
};

TypeInfo BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(const ComplexTypePointer& type, bool isArray);

class TypeSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool GetComplexType(uint32_t index, ComplexTypePointer& type);
};

// Builds the type information for the source's complex type, or the plain object type when it has none.
TypeInfo BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj_2(TypeSource* source)
{
    ComplexTypePointer type = {0};
    TypeInfo result = source->GetComplexType(0, type) ? BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(type, false) : TypeInfo(1);
    IComplexType* object = type.object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
    return result;
}
}   // namespace ns_BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj_2

// @f4 0x1412c77d0
namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_QTypeInfo {
void BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj(void* apThis);

void* BSScript_TypeTraits_GameScript_FormOrInventoryObj_QTypeInfo(void* apThis)
{
	BSScript_TypeTraits_TESForm_QTypeInfo_BGSGameScriptInventoryObj(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_FormOrInventoryObj_QTypeInfo

// @f4 0x1412c77f0
namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_QTypeInfo {
struct Object;
void BSScript_TypeTraits_TESObjectREFR_QTypeInfo(Object* object);

// Runs the object's set-up function and returns the object.
Object* BSScript_TypeTraits_GameScript_RefrOrInventoryObj_QTypeInfo(Object* object)
{
    BSScript_TypeTraits_TESObjectREFR_QTypeInfo(object);
    return object;
}
}   // namespace ns_BSScript_TypeTraits_GameScript_RefrOrInventoryObj_QTypeInfo

// @f4 0x142ad1ce0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj

// @f4 0x142ad1cf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj

// @f4 0x142ad1d00
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryObj {
extern unsigned char EmptyIdentifierSC_BGSGameScriptInventoryObj[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryObj()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptInventoryObj, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryObj

// @f4 0x142ad1d10
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryObj {
extern float fHk2BSScaleSC_BGSGameScriptInventoryObj;
extern float fBS2HkScaleSC_BGSGameScriptInventoryObj;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryObj()
{
    fBS2HkScaleSC_BGSGameScriptInventoryObj = 1.0f / fHk2BSScaleSC_BGSGameScriptInventoryObj;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryObj

// @f4 0x142ad1d30
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptInventoryObj;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj();
int atexit_atonexit(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptInventoryObj, "ScriptObject");
    return atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1d60
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSGameScriptInventoryObj[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptInventoryObj, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1d90
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj();
int atexit_atonexit(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptInventoryObj, "self");
    return atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1dc0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj {
struct BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj();
int atexit_atonexit(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptInventoryObj, "::State");
    return atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1df0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj {
struct FixedString
{
    const char* text;
};

extern FixedString sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj;
extern void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj();

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());

int init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj()
{
    BSFixedString_ctor_char(&sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj, "");
    return atexit_atonexit(&atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj

// @f4 0x142ad1e20
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryObj {
extern float fBS2HkScaleSC_BGSGameScriptInventoryObj;
extern float vBS2HkScaleSC_BGSGameScriptInventoryObj;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryObj;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryObj;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryObj()
{
	vBS2HkScaleSC_BGSGameScriptInventoryObj = fBS2HkScaleSC_BGSGameScriptInventoryObj;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryObj = fBS2HkScaleSC_BGSGameScriptInventoryObj;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryObj = fBS2HkScaleSC_BGSGameScriptInventoryObj;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryObj

// @f4 0x142ad1e50
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryObj {
extern float fHk2BSScaleSC_BGSGameScriptInventoryObj;
extern float vHk2BSScaleSC_BGSGameScriptInventoryObj;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryObj;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryObj;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryObj()
{
	vHk2BSScaleSC_BGSGameScriptInventoryObj = fHk2BSScaleSC_BGSGameScriptInventoryObj;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryObj = fHk2BSScaleSC_BGSGameScriptInventoryObj;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryObj = fHk2BSScaleSC_BGSGameScriptInventoryObj;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryObj

// @f4 0x142bf6bf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptInventoryObj

// @f4 0x142bf6c00
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptInventoryObj

// @f4 0x142bf6c10
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c20
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c40
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryObj

// @f4 0x142bf6c50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryObj
