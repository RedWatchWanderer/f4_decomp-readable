// Functions of shared/formcomponents/BGSEquipType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>

// @f4 0x14013f3b0
namespace ns_BGSEquipType_ctor {
extern void* BGSEquipType_vftable[];

void** BGSEquipType_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = BGSEquipType_vftable;
	return apThis;
}
}   // namespace ns_BGSEquipType_ctor

// @f4 0x14013f3d0
namespace ns_BGSEquipType_InitializeDataComponent {
struct Self14013f3d0 {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void BGSEquipType_InitializeDataComponent(Self14013f3d0* self)
{
    self->field08 = 0;
}
}   // namespace ns_BGSEquipType_InitializeDataComponent

// @f4 0x14013f3e0
namespace ns_BGSEquipType_ClearDataComponent {
// Does nothing (an empty override or callback).
void BGSEquipType_ClearDataComponent()
{
}
}   // namespace ns_BGSEquipType_ClearDataComponent

// @f4 0x14013f3f0
namespace ns_BGSEquipType_InitComponent {
extern "C" void* TESForm_GetFile(void* self, int index);
extern "C" void TESForm_AddCompileIndex(uint32_t* index, void* file);
extern "C" void* TESForm_GetFormByNumericID(uint32_t index);

struct Cls_14013f3f0 {
    uint8_t unk00[8];
    void* unk08;
};

extern "C" void BGSEquipType_InitComponent(Cls_14013f3f0* self, void* arg)
{
    if (self->unk08 == nullptr || arg == nullptr) {
        return;
    }
    uint32_t index = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 8);
    void* file = TESForm_GetFile(arg, -1);
    TESForm_AddCompileIndex(&index, file);
    void* result = TESForm_GetFormByNumericID(index);
    if (result != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(result) + 0x1a) == 0x7c) {
        self->unk08 = result;
        return;
    }
    self->unk08 = nullptr;
}
}   // namespace ns_BGSEquipType_InitComponent

// @f4 0x14013f460
namespace ns_BGSEquipType_CopyComponent {
// Copies the equip slot of another equip-type component, when the other component is one.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm;

// Slots 00-06 after CommonLibF4 FormComponents.h (the CopyComponent overloads declared in reverse, the order
// Visual C++ gives their slots).
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* copy);
};

class BGSEquipSlot;
class TBO_InstanceData;

// src: RTTI (BGSEquipType); its slots and field after CommonLibF4 FormComponents.h.
class BGSEquipType : public BaseFormComponent
{
public:
    virtual BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* data) const;   // slot 07
    virtual void SetEquipSlot(BGSEquipSlot* slot);                             // slot 08

    void BGSEquipType_CopyComponent(BaseFormComponent* copy);

    BGSEquipSlot* equipSlot;
};

void BGSEquipType::BGSEquipType_CopyComponent(BaseFormComponent* copy)
{
    BGSEquipType* type = dynamic_cast<BGSEquipType*>(copy);
    if (type)
        SetEquipSlot(type->GetEquipSlot(0));
}
}   // namespace ns_BGSEquipType_CopyComponent

// @f4 0x14013f4c0
namespace ns_BGSEquipType_GetFormAsEquipType {
struct Form_14013f4c0 {
    char unk00[0x1a];
    unsigned char formType;
};

extern "C" {
    bool TESFormUtils_IsSpellForm(Form_14013f4c0* f);
}

// src: PC_PDB_2019 0x14013f4c0
void* fn_14013f4c0(Form_14013f4c0* f) {
    void* res = 0;
    if (f) {
        switch (f->formType) {
        case 0x30:
            res = (char*)f + 0x148;
            break;
        case 0x21:
            res = (char*)f + 0x130;
            break;
        case 0x2b:
            res = (char*)f + 0xf0;
            break;
        case 0x1d:
            res = (char*)f + 0x1d0;
            break;
        case 0x22:
            res = (char*)f + 0x100;
            break;
        case 0x7b:
            res = (char*)f + 0x40;
            break;
        default:
            if (TESFormUtils_IsSpellForm(f)) {
                res = (char*)f + 0xd0;
            }
            break;
        }
    }
    return res;
}
}   // namespace ns_BGSEquipType_GetFormAsEquipType

// @f4 0x14013f630
namespace ns_BGSEquipType_GetEquipSlotForForm {
// BGSEquipType_GetEquipSlotForForm  // src: PDB 1.10.155 (BGSEquipType::GetEquipSlotForForm)
class TESForm;

class BGSEquipType {
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* form);

    virtual void   vn0() = 0;
    virtual void   vn1() = 0;
    virtual void   vn2() = 0;
    virtual void   vn3() = 0;
    virtual void   vn4() = 0;
    virtual void   vn5() = 0;
    virtual void   vn6() = 0;
    virtual void*  GetEquipSlot(TESForm* form) = 0;   // vtable slot 7, +0x38
};

void* BGSEquipType_GetEquipSlotForForm(TESForm* form, TESForm* target)
{
    void* result = 0;
    BGSEquipType* equipType = BGSEquipType::GetFormAsEquipType(form);
    if (equipType)
        result = equipType->GetEquipSlot(target);
    return result;
}
}   // namespace ns_BGSEquipType_GetEquipSlotForForm

// @f4 0x14013f670
namespace ns_BGSEquipType_GetEquipSlot_BGSObjectInstance {
class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

struct BGSObjectInstance
{
    TESForm* pObject;               // 0x00
    TBO_InstanceData* spInstanceData;   // 0x08
};

class BGSEquipType
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual const BGSEquipSlot* GetEquipSlotFromInstance(TBO_InstanceData* instance);   // 0x38

    static BGSEquipType* GetFormAsEquipType(TESForm* form);
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arObject);
};

// src: PC_PDB_2019 0x14013f670
const BGSEquipSlot* BGSEquipType::GetEquipSlot(const BGSObjectInstance& arObject)
{
    TBO_InstanceData* instance = arObject.spInstanceData;
    const BGSEquipSlot* result = 0;
    if (BGSEquipType* type = GetFormAsEquipType(arObject.pObject))
        result = type->GetEquipSlotFromInstance(instance);
    return result;
}
}   // namespace ns_BGSEquipType_GetEquipSlot_BGSObjectInstance

// @f4 0x14013f6b0
namespace ns_BGSEquipType_GetEquipSlot_uint {
struct Node_14013f6b0;

struct Owner_14013f6b0
{
    void* unk00;
    Node_14013f6b0* unk08;
};

struct Node_14013f6b0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38(void* arg);
};

void* BGSEquipType_GetFormAsEquipType(void* owner);
void* BGSEquipSlot_GetBaseSlot(void* target, uint32_t value);

void* BGSEquipType_GetEquipSlot_uint(Owner_14013f6b0* owner, uint32_t value)
{
    void* arg = owner->unk08;
    Node_14013f6b0* node = (Node_14013f6b0*)BGSEquipType_GetFormAsEquipType(owner->unk00);
    if (node)
    {
        void* target = node->unk38(arg);
        if (target)
            return BGSEquipSlot_GetBaseSlot(target, value);
    }
    return 0;
}
}   // namespace ns_BGSEquipType_GetEquipSlot_uint

// @f4 0x14013f710
namespace ns_BGSEquipType_GetEquipSlotIndex {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t BGSEquipType_GetFormAsEquipType(uint64_t);
extern uint64_t BGSEquipSlot_GetBaseSlotIndex(uint64_t, uint64_t);

uint64_t BGSEquipType_GetEquipSlotIndex(uint64_t *argument1,int64_t argument2)
{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  value3 = argument1[1];
  value1 = (int64_t *)BGSEquipType_GetFormAsEquipType((uint64_t)(*argument1));
  if (value1 != (int64_t *)0x0) {
    value2 = ((Callback2R)(*(uint64_t *)(*value1 + 0x38)))((uint64_t)(value1), (uint64_t)(value3));
    if ((value2 != 0) && (value2 != argument2)) {
      value3 = BGSEquipSlot_GetBaseSlotIndex((uint64_t)(value2), (uint64_t)(argument2));
      return value3;
    }
  }
  return 0;
}
}   // namespace ns_BGSEquipType_GetEquipSlotIndex

// @f4 0x14013f770
namespace ns_BGSEquipType_GetEquipTypeID {
class BaseFormComponent_13f770
{
public:
    virtual ~BaseFormComponent_13f770();
};

enum ENUM_FORM_ID
{
    FORM_ID_ARMO = 0x1D,
    FORM_ID_LIGH = 0x22,
    FORM_ID_WEAP = 0x2B
};

class TESForm : public BaseFormComponent_13f770
{
public:
    ENUM_FORM_ID GetFormType() const { return (ENUM_FORM_ID)cFormType; }

    uint64_t sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectWEAP : public TESForm
{
public:
    uint8_t pad20[0x2cf - 0x20];
    int8_t eWeaponType;
};

class BGSEquipSlot;

class BGSEquipType : public BaseFormComponent_13f770
{
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
    static short GetEquipTypeID(TESForm* apForm);

    BGSEquipSlot* pEquipSlot;
};

namespace TESFormUtils
{
    bool IsSpellForm(TESForm* apForm);
}

// src: PC_PDB_2019 0x14013f770
short BGSEquipType::GetEquipTypeID(TESForm* apForm)
{
    short result = 0;
    BGSEquipType* equipType = GetFormAsEquipType(apForm);
    if (apForm && equipType)
    {
        switch (apForm->GetFormType())
        {
        case FORM_ID_WEAP:
            result = ((TESObjectWEAP*)apForm)->eWeaponType;
            break;
        case FORM_ID_ARMO:
            result = 25;
            break;
        case FORM_ID_LIGH:
            result = 26;
            break;
        default:
            if (TESFormUtils::IsSpellForm(apForm))
            {
                result = 24;
            }
            break;
        }
    }
    return result;
}
}   // namespace ns_BGSEquipType_GetEquipTypeID

// @f4 0x14013f8d0
namespace ns_BGSEquipType_lambda_3745ca94_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEquipType_lambda_3745ca94_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSEquipType_lambda_3745ca94_operator_call

// @f4 0x14013f950
namespace ns_BGSEquipType_lambda_f06e84c7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEquipType_lambda_f06e84c7_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSEquipType_lambda_f06e84c7_operator_call

// @f4 0x14013f9e0
namespace ns_BGSEquipType_lambda_90d91ccb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSEquipType_lambda_90d91ccb_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSEquipType_lambda_90d91ccb_operator_call

// @f4 0x14013fa00
namespace ns_BGSEquipType_lambda_90d91ccb_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSEquipType_lambda_90d91ccb_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSEquipType_lambda_90d91ccb_helper_func_cdecl

// @f4 0x14013fa30
namespace ns_BGSEquipType_lambda_4c29e649_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEquipType_lambda_4c29e649_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSEquipType_lambda_4c29e649_operator_call

// @f4 0x14013fa80
namespace ns_BGSEquipType_lambda_4c29e649_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEquipType_lambda_4c29e649_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSEquipType_lambda_4c29e649_helper_func_cdecl

// @f4 0x14013fb80
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9d589d80 {
struct Entry;

// Pair of values handed to every visit.
struct VisitArguments
{
    void* first;
    void* second;
};

int BGSEquipSlot_ForEachBaseSlot_lambda_f024e4b1_lambda_0c1b314e(Entry* entry, void* first, void* second);

// BSTArray<Entry*>.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Entry** begin() const { return size == 0 ? 0 : static_cast<Entry**>(data); }
    Entry** end() const { return size == 0 ? 0 : static_cast<Entry**>(data) + size; }

    int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9d589d80(const VisitArguments& arguments);
};

// Visits every entry; stops and returns the first result other than 1.
int EntryArray::BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9d589d80(const VisitArguments& arguments)
{
    Entry** it = begin();
    Entry** last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_f024e4b1_lambda_0c1b314e(*it, arguments.first, arguments.second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_9d589d80

// @f4 0x14013fc00
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f024e4b1_lambda_0c1b314e {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_f024e4b1_lambda_0c1b314e(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_f024e4b1_lambda_0c1b314e(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f024e4b1_lambda_0c1b314e

// @f4 0x14013fcd0
#pragma push_macro("BaseFormComponent_DESTRUCTOR_DECLARED")
namespace ns_BGSEquipType_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BaseFormComponent_DESTRUCTOR_DECLARED
#define BaseFormComponent_DESTRUCTOR_DECLARED
class BaseFormComponent {
public:
    virtual ~BaseFormComponent() {}
};
#endif

BaseFormComponent* BGSEquipType_scalar_deleting_dtor(BaseFormComponent* object, unsigned int flags)
{
    object->BaseFormComponent::~BaseFormComponent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSEquipType_scalar_deleting_dtor
#pragma pop_macro("BaseFormComponent_DESTRUCTOR_DECLARED")

// @f4 0x1429aab50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType

// @f4 0x1429aab60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType

// @f4 0x142b572b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSEquipType

// @f4 0x142b572c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSEquipType
