// Functions of game/ai/combat/CombatInventoryItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <float.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <atomic>
#include <type_traits>
#include "Setting.h"

// @f4 0x14104d810
namespace ns_lambda_3917b636_operator_call_CombatInventoryItem {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatInventoryItem(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatInventoryItem

// @f4 0x14104d860
namespace ns_lambda_4b841932_operator_call_CombatInventoryItem {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_CombatInventoryItem(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatInventoryItem

// @f4 0x14104d8b0
namespace ns_CombatInventoryItemSlot_GetSlotCount {
struct CombatInventoryItemSlot_GetSlotCount_Object;
uint32_t BGSEquipSlot_GetBaseSlotCount(CombatInventoryItemSlot_GetSlotCount_Object* object);

// Reasoned: BGSEquipSlot_GetBaseSlotCount of the held object, or 0.
struct CombatInventoryItemSlot_GetSlotCount_Ref
{
    CombatInventoryItemSlot_GetSlotCount_Object* object;
    uint32_t CombatInventoryItemSlot_GetSlotCount() const;
};

uint32_t CombatInventoryItemSlot_GetSlotCount_Ref::CombatInventoryItemSlot_GetSlotCount() const
{
    return object ? BGSEquipSlot_GetBaseSlotCount(object) : 0;
}
}   // namespace ns_CombatInventoryItemSlot_GetSlotCount

// @f4 0x14104d8d0
namespace ns_CombatInventoryItemSlot_GetSlotIndex {
struct CombatInventoryItemSlot_GetSlotIndex_Object;
uint32_t BGSEquipSlot_GetBaseSlotIndex(CombatInventoryItemSlot_GetSlotIndex_Object* object, CombatInventoryItemSlot_GetSlotIndex_Object* other);

// Reasoned: BGSEquipSlot_GetBaseSlotIndex of the held object and another, unless they are the same (or there is none).
struct CombatInventoryItemSlot_GetSlotIndex_Ref
{
    CombatInventoryItemSlot_GetSlotIndex_Object* object;
    uint32_t CombatInventoryItemSlot_GetSlotIndex(CombatInventoryItemSlot_GetSlotIndex_Object* other) const;
};

uint32_t CombatInventoryItemSlot_GetSlotIndex_Ref::CombatInventoryItemSlot_GetSlotIndex(CombatInventoryItemSlot_GetSlotIndex_Object* other) const
{
    CombatInventoryItemSlot_GetSlotIndex_Object* o = object;
    if (o && o != other)
        return BGSEquipSlot_GetBaseSlotIndex(o, other);
    return 0;
}
}   // namespace ns_CombatInventoryItemSlot_GetSlotIndex

// @f4 0x14104d8f0
namespace ns_CombatInventoryItemSlot_SaveGame {
// Writes an item's used and required slot counts into the save buffer.
// 0x14104d8f0  CombatInventoryItemSlot::SaveGame  // src: PDB 1.10.155

struct BGSEquipSlot;  // src: PDB 1.10.155

struct BGSSaveLoadBuffer
{
  char* pBuffer;
};

struct BGSSaveGameBuffer
{
  void* __vftable;
  BGSSaveLoadBuffer Buffer;
  unsigned int iBufferSize;
  unsigned int iBufferPosition;
};

struct BGSSaveFormBuffer : BGSSaveGameBuffer
{
};

struct CombatInventoryItemSlot
{
  struct Slots
  {
    unsigned short usUsedSlots;
    unsigned short usRequiredSlots;
  };

  const BGSEquipSlot* pEquipSlot;
  Slots Slot;

  void __fastcall SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

void __fastcall BGSSaveGameBuffer_SaveFormID_TESForm_u_int(BGSSaveGameBuffer* apBuffer, const BGSEquipSlot* apEquipSlot, unsigned int uiFormID);
void __fastcall BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* apBuffer, unsigned int uiSize);

void __fastcall CombatInventoryItemSlot::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
  BGSSaveGameBuffer_SaveFormID_TESForm_u_int(apSaveGameBuffer, pEquipSlot, 0);

  unsigned short usUsedSlots = Slot.usUsedSlots;
  unsigned int uiUsedSlotsEnd = apSaveGameBuffer->iBufferPosition + 2;
  if (uiUsedSlotsEnd > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, uiUsedSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usUsedSlots;
  apSaveGameBuffer->iBufferPosition = uiUsedSlotsEnd;

  unsigned short usRequiredSlots = Slot.usRequiredSlots;
  unsigned int uiRequiredSlotsEnd = uiUsedSlotsEnd + 2;
  if (uiRequiredSlotsEnd > apSaveGameBuffer->iBufferSize)
    BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, uiRequiredSlotsEnd);
  *(unsigned short*)&apSaveGameBuffer->Buffer.pBuffer[apSaveGameBuffer->iBufferPosition] = usRequiredSlots;
  apSaveGameBuffer->iBufferPosition = uiRequiredSlotsEnd;
}
}   // namespace ns_CombatInventoryItemSlot_SaveGame

// @f4 0x14104d980
namespace ns_CombatInventoryItemSlot_LoadGame {
class BGSEquipSlot : public TESForm
{
};

class BGSLoadFormBuffer;

void BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* buffer, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);


struct EquipSlotData
{
    BGSEquipSlot* slot;  // 00
    uint16_t unk08;      // 08
    uint16_t unk0A;      // 0A

    void CombatInventoryItemSlot_LoadGame(BGSLoadFormBuffer* buffer);
};

// Reads the equip slot form id and the two 16-bit values from the save buffer.
void EquipSlotData::CombatInventoryItemSlot_LoadGame(BGSLoadFormBuffer* buffer)
{
    {
        uint32_t formID = 0;
        BGSLoadGameBuffer_LoadFormID(buffer, &formID);
        slot = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(formID));
    }
    BGSLoadGameBuffer_LoadDataEndian(buffer, &unk08, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &unk0A, 2, 2);
}
}   // namespace ns_CombatInventoryItemSlot_LoadGame

// @f4 0x14104da80
namespace ns_CombatInventoryItem_ctor_CombatInventoryItem {
extern uint8_t NiRefObject_vftable[];
extern uint8_t CombatInventoryItem_vftable[];
extern uint32_t NiRefObject_ms_uiObjects;
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(uint64_t, uint64_t, uint64_t);
void BGSObjectInstance_operator_assign(uint64_t, uint64_t);

uint64_t * CombatInventoryItem_ctor_CombatInventoryItem(uint64_t *argument1,int64_t argument2)

{
  *argument1 = (uint64_t)NiRefObject_vftable;
  *(uint32_t *)(argument1 + 1) = 0;
  _InterlockedIncrement((long *)(&NiRefObject_ms_uiObjects));
  *argument1 = (uint64_t)CombatInventoryItem_vftable;
  BGSObjectInstance_ctor_TESForm_TBO_InstanceData((uint64_t)(argument1 + 2),(uint64_t)(0),(uint64_t)(0));
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0;
  argument1[5] = 0;
  *(uint32_t *)(argument1 + 6) = 0;
  BGSObjectInstance_operator_assign((uint64_t)(argument1 + 2),(uint64_t)(argument2 + 0x10));
  *(uint32_t *)(argument1 + 4) = *(uint32_t *)(argument2 + 0x20);
  argument1[5] = *(uint64_t *)(argument2 + 0x28);
  argument1[6] = *(uint64_t *)(argument2 + 0x30);
  return argument1;
}
}   // namespace ns_CombatInventoryItem_ctor_CombatInventoryItem

// @f4 0x14104db20
namespace ns_CombatInventoryItem_Initialize {
class DispatchInterface_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_49 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};

uint32_t CombatInventoryItem_Initialize(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = value3;
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_1b*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xfffffff0u);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | static_cast<uint32_t>(callResult1));
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_2e*>(arg1)->Invoke();
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xffffff0fu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult2) << 4));
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_49*>(arg1)->Invoke(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xfffff0ffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult3) << 8));
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_67*>(arg1)->Invoke(1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) & 0xffff0fffu);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x24) | (static_cast<uint32_t>(callResult4) << 12));
    return (static_cast<uint32_t>(callResult4) << 12);
}
}   // namespace ns_CombatInventoryItem_Initialize

// @f4 0x14104dbb0
namespace ns_CombatInventoryItem_GetMinRange {
float CombatInventoryItem_GetMinRange()
{
    return 0.0f;
}
}   // namespace ns_CombatInventoryItem_GetMinRange

// @f4 0x14104dbc0
namespace ns_CombatInventoryItem_GetMaxRange {
float CombatInventoryItem_GetMaxRange()
{
    return 0.0f;
}
}   // namespace ns_CombatInventoryItem_GetMaxRange

// @f4 0x14104dbd0
namespace ns_CombatInventoryItem_GetOptimalRange {
float CombatInventoryItem_GetOptimalRange()
{
    return 0.0f;
}
}   // namespace ns_CombatInventoryItem_GetOptimalRange

// @f4 0x14104dbe0
namespace ns_CombatInventoryItem_GetEquipRange {
extern "C" float real_7f7fffff;

// src: reasoned — getter for a global float
float CombatInventoryItem_GetEquipRange()
{
    return real_7f7fffff;
}
}   // namespace ns_CombatInventoryItem_GetEquipRange

// @f4 0x14104dbf0
namespace ns_CombatInventoryItem_GetMinEquipTime {
extern "C" {
    extern void* pCombatInventoryItemMinEquipTimeArray[];
}

float CombatInventoryItem_GetMinEquipTime(void* rcx) {
    struct Input {
        uint8_t unk00[0x24];
        uint32_t val24;
    };
    struct Target {
        uint64_t unk00;
        float val;
    };

    Input* input = (Input*)rcx;
    int32_t val = (int32_t)input->val24;
    void* ptr = pCombatInventoryItemMinEquipTimeArray[(val >> 4) & 0xF];
    Target* target = (Target*)ptr;
    return target->val;
}
}   // namespace ns_CombatInventoryItem_GetMinEquipTime

// @f4 0x14104dc20
namespace ns_CombatInventoryItem_CheckBusy {
class CombatInventoryItem;

bool CombatInventoryItem_CheckBusy(const CombatInventoryItem*)
{
    return false;
}
}   // namespace ns_CombatInventoryItem_CheckBusy

// @f4 0x14104dc30
namespace ns_CombatInventoryItem_CheckShouldEquip {
uint8_t CombatController_IsFleeing(void*);

bool CombatInventoryItem_CheckShouldEquip(void*, void* object)
{
    return CombatController_IsFleeing(object) == 0;
}
}   // namespace ns_CombatInventoryItem_CheckShouldEquip

// @f4 0x14104dc50
namespace ns_CombatInventoryItem_GetResource {
class CombatInventoryItem;

bool CombatInventoryItem_GetResource(const CombatInventoryItem*)
{
    return false;
}
}   // namespace ns_CombatInventoryItem_GetResource

// @f4 0x14104dc60
namespace ns_CombatInventoryItem_Equip {
class CombatInventoryItem;

// src: RTTI (slot 14 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItem_Equip(CombatInventoryItem* object)
{
}
}   // namespace ns_CombatInventoryItem_Equip

// @f4 0x14104dc70
namespace ns_CombatInventoryItem_Unequip {
class CombatInventoryItem;

// src: RTTI (slot 15 of CombatInventoryItem's vtable, shared with 12 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatInventoryItem_Unequip(CombatInventoryItem* object)
{
}
}   // namespace ns_CombatInventoryItem_Unequip

// @f4 0x14104dc80
namespace ns_CombatInventoryItem_IsValid {
// CombatInventoryItem_IsValid: whether the pointer at +0x10 is set.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10

    bool CombatInventoryItem_IsValid();
};

bool Object::CombatInventoryItem_IsValid()
{
    return value != 0;
}
}   // namespace ns_CombatInventoryItem_IsValid

// @f4 0x14104dc90
namespace ns_CombatInventoryItem_SaveGame {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct InventoryItemSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(InventoryItemSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void InventoryItemWrite(InventoryItemSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void BGSObjectInstance_SaveGame_BGSSaveFormBuffer(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x10
void CombatInventoryItemSlot_SaveGame(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x28
void CombatFlagsT_int_SaveGame(void* value, InventoryItemSaveBuffer* buffer);  // saves the item's member at +0x24

// src: RTTI (.?AVCombatInventoryItem@@, a CombatObject); fields from this function
struct CombatInventoryItemSaveView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[8];     // 28
};

void CombatObjectT_SaveGame_BGSSaveFormBuffer(CombatInventoryItemSaveView* item, InventoryItemSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatInventoryItem's vtable); the function's name is not known. Saves the base object, the
// member at +0x10, the float at +0x20, then the members at +0x28 and +0x24.
void CombatInventoryItem_SaveGame(CombatInventoryItemSaveView* item, InventoryItemSaveBuffer* buffer)
{
    CombatObjectT_SaveGame_BGSSaveFormBuffer(item, buffer);
    BGSObjectInstance_SaveGame_BGSSaveFormBuffer(item->unk10, buffer);
    InventoryItemWrite(buffer, item->unk20);
    CombatInventoryItemSlot_SaveGame(item->unk28, buffer);
    CombatFlagsT_int_SaveGame(&item->unk24, buffer);
}
}   // namespace ns_CombatInventoryItem_SaveGame

// @f4 0x14104dd20
namespace ns_CombatInventoryItem_LoadGame {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
};

void CombatObjectT_LoadGame_BGSLoadFormBuffer();
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatInventoryItemSlot_LoadGame(void*, unsigned __int64);
void CombatFlagsT_int_LoadGame(void*, unsigned __int64);

void CombatInventoryItem_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_LoadGame_BGSLoadFormBuffer();
	BGSObjectInstance_LoadGame_BGSLoadFormBuffer(&apThis->k10, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k20, 4, 4);
	CombatInventoryItemSlot_LoadGame(&apThis->k28, auiArg1);
	CombatFlagsT_int_LoadGame(&apThis->k24, auiArg1);
}
}   // namespace ns_CombatInventoryItem_LoadGame

// @f4 0x14104dd80
namespace ns_CombatInventoryItem_GetDescription {
// Describes the item into a buffer: the item form's editor ID.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile;
class TESForm;
class TESObjectREFR;
class TESBoundObject;
class TESWaterForm;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;
class BGSPreviewTransform;
class BGSSoundTagComponent;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class BSFixedString;
class TBO_InstanceData;
class NiAVObject;
class Actor;
struct FORM;
struct FORM_GROUP;
template <class Key, class Value> class BSTHashMap;
template <class T> class NiPointer;
template <class CharT> class BSStringT;

namespace BGSMod
{
    namespace Template
    {
        class Items;
    }
}

// src: CommonLibF4 FormComponents.h
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();                                                  // 00
    virtual uint32_t GetFormComponentType() const;                                 // 01
    virtual void InitializeDataComponent();                                        // 02
    virtual void ClearDataComponent();                                             // 03
    virtual void InitComponent();                                                  // 04
    virtual void CopyComponent(BaseFormComponent* copy);                           // 06
    virtual void CopyComponent(BaseFormComponent* copy, TESForm* owner);           // 05
};

// src: RTTI (TESForm); slots and members after CommonLibF4 TESForms.h.
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();                                                         // 07
    virtual void ClearData();                                                              // 08
    virtual bool Load(TESFile* file);                                                      // 09
    virtual bool LoadPartial(TESFile* file);                                               // 0A
    virtual bool LoadEdit(TESFile* file);                                                  // 0B
    virtual TESForm* CreateDuplicateForm(bool createEditorID, BSTHashMap<TESForm*, TESForm*>* copyMap);   // 0C
    virtual bool AddChange(uint32_t changeFlags);                                          // 0D
    virtual void RemoveChange(uint32_t changeFlags);                                       // 0E
    virtual bool FindInFileFast(TESFile* file);                                            // 0F
    virtual bool CheckSaveGame(BGSSaveFormBuffer* buffer) const;                           // 10
    virtual void SaveGame(BGSSaveFormBuffer* buffer);                                      // 11
    virtual void LoadGame(BGSLoadFormBuffer* buffer);                                      // 12
    virtual void InitLoadGame(BGSLoadFormBuffer* buffer);                                  // 13
    virtual void FinishLoadGame(BGSLoadFormBuffer* buffer);                                // 14
    virtual void Revert(BGSLoadFormBuffer* buffer);                                        // 15
    virtual void InitItemImpl();                                                           // 16
    virtual TESFile* GetRevertFile() const;                                                // 17
    virtual TESFile* GetDescriptionOwnerFile() const;                                      // 18
    virtual uint8_t GetSavedFormType() const;                                              // 19 (ENUM_FORM_ID)
    virtual void GetFormDetailedString(char* buffer, uint32_t size) const;                 // 1A
    virtual bool GetKnown() const;                                                         // 1B
    virtual bool GetRandomAnim() const;                                                    // 1C
    virtual bool GetPlayable(const TBO_InstanceData* data) const;                          // 1D
    virtual bool IsHeadingMarker() const;                                                  // 1E
    virtual bool IsHeadtrackMarker() const;                                                // 1F
    virtual bool GetDangerous() const;                                                     // 20
    virtual bool QHasCurrents() const;                                                     // 21
    virtual bool GetObstacle() const;                                                      // 22
    virtual bool QIsLODLandObject() const;                                                 // 23
    virtual bool GetOnLocalMap() const;                                                    // 24
    virtual bool GetMustUpdate() const;                                                    // 25
    virtual void SetOnLocalMap(bool value);                                                // 26
    virtual bool GetIgnoredBySandbox() const;                                              // 27
    virtual void SetDelete(bool deleted);                                                  // 28
    virtual void SetAltered(bool altered);                                                 // 29
    virtual void SaveObjectBound();                                                        // 2A
    virtual void LoadObjectBound(TESFile* file);                                           // 2B
    virtual void SavePreviewTransform(uint32_t chunkID);                                   // 2C (CHUNK_ID)
    virtual void LoadPreviewTransform(TESFile* file);                                      // 2D
    virtual bool IsBoundObject() const;                                                    // 2E
    virtual bool IsObject() const;                                                         // 2F
    virtual bool IsMagicItem() const;                                                      // 30
    virtual bool IsWater() const;                                                          // 31
    virtual TESObjectREFR* IsReference();                                                  // 33
    virtual const TESObjectREFR* IsReference() const;                                      // 32
    virtual uint32_t GetRefCount() const;                                                  // 34
    virtual const char* GetTextForParsedSubTag(const BSFixedString& subTag) const;         // 35
    virtual void Copy(TESForm* copy);                                                      // 36
    virtual bool BelongsInGroup(FORM* groupFORM, bool allowParentGroups, bool currentOnly);   // 37
    virtual void CreateGroupData(FORM* outGroupFORM, FORM_GROUP* parentGroup);             // 38
    virtual uint32_t GetFormEditorIDLength() const;                                        // 39
    virtual const char* GetFormEditorID() const;                                           // 3A
    virtual bool SetFormEditorID(const char* editorID);                                    // 3B
    virtual bool IsParentForm();                                                           // 3C
    virtual bool IsParentFormTree();                                                       // 3D
    virtual bool IsFormTypeChild(uint8_t type);                                            // 3E
    virtual bool LoopingActivate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef);  // 3F
    virtual bool Activate(TESObjectREFR* itemActivated, TESObjectREFR* actionRef, TESBoundObject* objectToGet,
                          int32_t count);                                                  // 40
    virtual void SetFormID(uint32_t id, bool updateFile);                                  // 41
    virtual const char* GetObjectTypeName() const;                                         // 42
    virtual bool QAvailableInGame() const;                                                 // 43
    virtual BGSMod::Template::Items* GetObjectTemplate();                                  // 44
    virtual BGSPreviewTransform* GetPreviewTransform();                                    // 45
    virtual BGSSoundTagComponent* GetSoundTagComponent();                                  // 46
    virtual uint32_t GetFilledSlots() const;                                               // 47
    virtual uint32_t GetFilledSlotsImpl() const;                                           // 48
    virtual float GetDesirability(TBO_InstanceData* instanceData, const TESForm* user) const;   // 49

    void* sourceFiles;          // 08 (TESFileContainer)
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A (ENUM_FORM_ID)
    unsigned char unknown01B[0x5];
};

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase); the item form is named by its offset
class CombatInventoryItem : public NiRefObject
{
public:
    void GetDescription(char* buffer, uint32_t length) const;

    TESForm* unknown010;   // 010
};

void CombatInventoryItem::GetDescription(char* buffer, uint32_t length) const
{
    strcpy_s(buffer, length, unknown010->GetFormEditorID());
}
}   // namespace ns_CombatInventoryItem_GetDescription

// @f4 0x14104ddc0
namespace ns_CombatInventoryItem_GetType {
class CombatInventoryItem;

int CombatInventoryItem_GetType(const CombatInventoryItem*)
{
    return 0;
}
}   // namespace ns_CombatInventoryItem_GetType

// @f4 0x14104ddd0
namespace ns_CombatInventoryItem_GetEquipType {
struct Object;

struct Object
{
	char pad00[0x24];
	unsigned int u24;
};

unsigned int CombatInventoryItem_GetEquipType(Object* apThis)
{

	return ((int)apThis->u24 >> 4) & 0xf;
}
}   // namespace ns_CombatInventoryItem_GetEquipType

// @f4 0x14104dde0
namespace ns_CombatInventoryItemComposite_IsValid {
// Whether a composite item is valid: both of its items are set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
public:
    void* unknown010;   // 010
};

// src: RTTI (CombatInventoryItemComposite)
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    bool IsValid() const;

    unsigned char unknown018[0x20];
    void* unknown038;   // 038
};

bool CombatInventoryItemComposite::IsValid() const
{
    return unknown010 && unknown038;
}
}   // namespace ns_CombatInventoryItemComposite_IsValid

// @f4 0x14104de00
namespace ns_CombatInventoryItemComposite_SaveGame {
// src: RTTI
class CombatInventoryItemComposite
{
public:
    void SaveGame(void* target);
    void CombatInventoryItem_SaveGame(void* target);

    uint8_t unk00[0x38];
    void*   item; // 0x38
};

void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(void* target, void* item, int flags);

// Virtual slot 3: updates the composite, then hands its item to the target.
void CombatInventoryItemComposite::SaveGame(void* target)
{
    CombatInventoryItem_SaveGame(target);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(target, item, 0);
}
}   // namespace ns_CombatInventoryItemComposite_SaveGame

// @f4 0x14104de40
namespace ns_CombatInventoryItemComposite_LoadGame {
class CompositeLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(CompositeLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x10
void CombatInventoryItemSlot_LoadGame(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x28
void CombatFlagsT_int_LoadGame(void* value, CompositeLoadBuffer* buffer);                                   // loads the member at +0x24
void BGSLoadGameBuffer_LoadFormID(CompositeLoadBuffer* buffer, uint32_t* formID);                              // reads a form ID
void* TESForm_GetFormByNumericID(uint32_t formID);                                                            // TESForm::GetFormByID

// src: RTTI (.?AVCombatInventoryItemComposite@@, a CombatInventoryItem); fields from this function
struct CombatInventoryItemCompositeLoadView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[0x10];  // 28
    void* unk38;          // 38 (a form)
};

void CombatObjectT_LoadGame_BGSLoadFormBuffer(CombatInventoryItemCompositeLoadView* item, CompositeLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemComposite's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the form at +0x38 (read as an ID).
void CombatInventoryItemComposite_LoadGame(CombatInventoryItemCompositeLoadView* item, CompositeLoadBuffer* buffer)
{
    CombatObjectT_LoadGame_BGSLoadFormBuffer(item, buffer);
    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(item->unk10, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &item->unk20, 4, 4);
    CombatInventoryItemSlot_LoadGame(item->unk28, buffer);
    CombatFlagsT_int_LoadGame(&item->unk24, buffer);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    item->unk38 = TESForm_GetFormByNumericID(formID);
}
}   // namespace ns_CombatInventoryItemComposite_LoadGame

// @f4 0x14104ded0
namespace ns_CombatInventoryItemComposite_GetDescription {
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern "C" const char string_700[];
extern "C" void* imp_strcpy_s;

struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x20];
    void* unk38;
};

extern "C" int CombatInventoryItemComposite_GetDescription(Cls* self, char* buffer, uint32_t size, int a4)
{
    void* r9 = self->unk38;
    if (r9 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(r9);
        void* rbx = self->unk10;
        const char* s1 = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(r9);
        void** vtbl2 = *reinterpret_cast<void***>(rbx);
        const char* s2 = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(rbx);
        return BSsprintf_char_u_int64_char(buffer, size, string_700, s2, s1);
    }
    void* rcx = self->unk10;
    void** vtbl = *reinterpret_cast<void***>(rcx);
    const char* s = reinterpret_cast<const char*(*)(void*)>(vtbl[0x3a])(rcx);
    return reinterpret_cast<int(*)(char*, size_t, const char*)>(imp_strcpy_s)(buffer, size, s);
}
}   // namespace ns_CombatInventoryItemComposite_GetDescription

// @f4 0x14104df70
namespace ns_CombatInventoryItemMelee_ctor_BGSObjectInstance_float_float {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

struct Member_BGSObjectInstance_ctor_BGSObjectInstance
{
    Member_BGSObjectInstance_ctor_BGSObjectInstance(void* a) throw();
    char pad[0x10];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem(void* a) throw() : member(a) {}
    virtual ~CombatInventoryItem() throw();

    Member_BGSObjectInstance_ctor_BGSObjectInstance member;    // 0x10
};

struct Count
{
    Count() : value(0) {}
    uint32_t value;
};

struct MeleeData
{
    MeleeData(float f1, float f2) throw() : v20(f1), v28(0), v30(0), v38(f2) {}

    float v20;
    Count v24;
    void* v28;
    uint32_t v30;
    uint32_t pad34;
    float v38;
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem, public MeleeData
{
public:
    CombatInventoryItemMelee(void* a, float f1, float f2) throw();
    virtual ~CombatInventoryItemMelee() throw();
};

CombatInventoryItemMelee::CombatInventoryItemMelee(void* a, float f1, float f2) throw()
    : CombatInventoryItem(a), MeleeData(f1, f2)
{
}
}   // namespace ns_CombatInventoryItemMelee_ctor_BGSObjectInstance_float_float

// @f4 0x14104e000
namespace ns_CombatInventoryItemMelee_GetMaxRange {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float CombatInventoryItemMelee_GetMaxRange(Self* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemMelee_GetMaxRange

// @f4 0x14104e010
namespace ns_CombatInventoryItemMelee_GetOptimalRange {
// The optimal range of the item: the value at +0x38 scaled by a global factor.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // a scale factor

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
public:
    void* unknown010;   // 010
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    float GetOptimalRange();

    unsigned char unknown018[0x20];
    float unknown038;   // 038
};

float CombatInventoryItemMelee::GetOptimalRange()
{
    return fCombatInventoryOptimalRangePercent_uValue_str * unknown038;
}
}   // namespace ns_CombatInventoryItemMelee_GetOptimalRange

// @f4 0x14104e030
namespace ns_CombatInventoryItemMelee_GetEquipRange {
extern "C" float fCombatInventoryMeleeEquipRange_uValue_str;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float CombatInventoryItemMelee_GetEquipRange(Obj* self) { return fCombatInventoryMeleeEquipRange_uValue_str + self->m_f; }
}   // namespace ns_CombatInventoryItemMelee_GetEquipRange

// @f4 0x14104e050
namespace ns_CombatInventoryItemMelee_CalculateScore_CombatController {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};
class BGSEquipSlot : public TESForm {
public:
  BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;
  unsigned int uiFlags;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float fCombatInventoryDualWieldScorePenalty_uValue_str;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refrData[0x2c0];
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const throw();
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(const BGSObjectInstance &arCopy) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pdata = spInstanceData;
    if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
      delete pdata;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arCopy) throw() : BGSObjectInstance(arCopy) {}
};

class CombatController {
public:
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
};

class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemHeader[8];
  BGSObjectInstance Item;
  char itemState[0x28 - 0x20];
  const BGSEquipSlot *pEquipSlot;
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  virtual float CalculateScore(CombatController *apCombatController) const throw();
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) throw();
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e050
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController) const throw() {
  float fScore = CalculateScore(apCombatController, BGSObjectInstanceT<TESObjectWEAP>(Item));
  const BGSEquipSlot *pSlot = pEquipSlot;
  fScore -= (pSlot->ParentSlotA.size == 0 &&
             pSlot != ActorRef(apCombatController->Attacker()).actor->GetEquipSlot(BGSEquipIndex_DEFAULT))
                ? fCombatInventoryDualWieldScorePenalty_uValue_str
                : 0.0f;
  return fScore;
}
}   // namespace ns_CombatInventoryItemMelee_CalculateScore_CombatController

// @f4 0x14104e1a0
namespace ns_CombatInventoryItemMelee_CalculateScore_CombatController_BGSObjectInstanceT_TESObjectWEAP {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
struct OBJ_REFR {
  char Angle[0x10];
  NiPoint3 Location;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xc0 - 0x30];
  OBJ_REFR data;
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class TESAmmo;
class TESCombatStyle;
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT;
class CombatFormulas {
public:
  static float CalcCombatWeaponDPS(TESForm *apActorForm, TESForm *apTargetForm,
                                   const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                   const TESAmmo *apAmmo, TESCombatStyle *apCombatStyle) throw();
};
class CombatController {
public:
  char controllerState[0x68];
  unsigned hAttacker, hTarget;
  char pad70[0x80 - 0x70];
  TESCombatStyle *pCurrentCombatStyle;
  char behaviorState[0x178 - 0x88];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() { return ActorSource(spCachedAttacker, ActorHandle(hAttacker)); }
  ActorSource Target() const throw() { return ActorSource(spCachedTarget, ActorHandle(hTarget)); }
};
class CombatInventoryItem {
public:
  virtual ~CombatInventoryItem();
  char itemState[0x40 - 8];
};
class CombatInventoryItemMelee : public CombatInventoryItem {
public:
  static float CalculateScore(CombatController *apCombatController,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon);
  float fMaxRange;
};

// src: PC_PDB_2019 0x14104e1a0
float CombatInventoryItemMelee::CalculateScore(CombatController *apCombatController,
                                               const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) {
  ActorRef spattacker(apCombatController->Attacker());
  ActorRef sptarget(apCombatController->Target());
  return CombatFormulas::CalcCombatWeaponDPS(spattacker.actor, sptarget.actor, arWeapon, 0,
                                             apCombatController->pCurrentCombatStyle);
}
}   // namespace ns_CombatInventoryItemMelee_CalculateScore_CombatController_BGSObjectInstanceT_TESObjectWEAP

// @f4 0x14104e380
namespace ns_CombatInventoryItemMelee_CheckBusy {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsMidAttack(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104e380
bool CombatInventoryItemRanged::CheckBusy(CombatController* apController) const
{
    CombatHandlePtr<Actor> spactor(apController->GetAttackerProxy());
    bool bBusy = spactor->IsMidAttack(spactor->GetEquipIndex(pEquipSlot)) || spactor->GetBlocking();
    if (spactor.spPtr.m_pObject)
        spactor.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace ns_CombatInventoryItemMelee_CheckBusy

// @f4 0x14104e450
namespace ns_CombatInventoryItemMelee_SaveGame {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void CombatInventoryItem_SaveGame(Object* object, Array* array);
void BGSSaveGameBuffer_ExpandBuffer(Array* array, uint32_t size);

void CombatInventoryItemMelee_SaveGame(Object* object, Array* array)
{
    CombatInventoryItem_SaveGame(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        BGSSaveGameBuffer_ExpandBuffer(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace ns_CombatInventoryItemMelee_SaveGame

// @f4 0x14104e4b0
namespace ns_CombatInventoryItemMelee_LoadGame {
struct Stream
{
    void BGSLoadGameBuffer_LoadDataEndian(void* data, uint32_t size, uint32_t alignment);
};

struct Part10
{
    void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(Stream* stream);
    char data[0x10];
};

struct Part28
{
    void CombatInventoryItemSlot_LoadGame(Stream* stream);
    char data[8];
};

struct Part24
{
    void CombatFlagsT_int_LoadGame(Stream* stream);
    char data[4];
};

// src: RTTI (vtable ??_7CombatInventoryItem@@6B@)
class CombatInventoryItem
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();

    void CombatObjectT_LoadGame_BGSLoadFormBuffer(Stream* stream);

    char pad08[8];
    Part10 part10;    // 0x10
};

// src: RTTI (vtable ??_7CombatInventoryItemMelee@@6B@)
class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    virtual void Slot4(Stream* stream);
    void LoadGame(Stream* stream);

    uint32_t v20;               // 0x20
    Part24 part24;    // 0x24
    Part28 part28;    // 0x28
    char pad30[8];
    uint32_t v38;               // 0x38
};

void CombatInventoryItemMelee::LoadGame(Stream* stream)
{
    CombatObjectT_LoadGame_BGSLoadFormBuffer(stream);
    part10.BGSObjectInstance_LoadGame_BGSLoadFormBuffer(stream);
    stream->BGSLoadGameBuffer_LoadDataEndian(&v20, 4, 4);
    part28.CombatInventoryItemSlot_LoadGame(stream);
    part24.CombatFlagsT_int_LoadGame(stream);
    stream->BGSLoadGameBuffer_LoadDataEndian(&v38, 4, 4);
}
}   // namespace ns_CombatInventoryItemMelee_LoadGame

// @f4 0x14104e530
namespace ns_CombatInventoryItemMelee_GetObjectType {
extern uint32_t CombatInventoryItemMelee_GetClassType_local_static_guard, CombatInventoryItemMelee_GetClassType_uiclassType;
extern const char string_901[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t CombatInventoryItemMelee_GetObjectType() {
    if (!(CombatInventoryItemMelee_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemMelee_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_901);
    }
    return CombatInventoryItemMelee_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemMelee_GetObjectType

// @f4 0x14104e570
namespace ns_CombatInventoryItemMelee_GetType {
class CombatInventoryItemMelee;

unsigned int CombatInventoryItemMelee_GetType(const CombatInventoryItemMelee*)
{
    return 0x1u;
}
}   // namespace ns_CombatInventoryItemMelee_GetType

// @f4 0x14104e580
namespace ns_CombatInventoryItemMelee_GetEquipType {
extern void* KeywordCanUnarmedBlock_DO_pForm;
void BGSObjectInstance_ctor_BGSObjectInstance(void*, void*);

struct Object
{
    uint8_t pad0[0x10];
    uint8_t m10;
};

struct Object2
{
    virtual void vf0(int);
    long m8;
};

struct Object3
{
    uint8_t pad0[0x158];
    uint8_t m158;
    uint8_t pad159[0x176];
    uint8_t m2cf;
};

struct Object4
{
    virtual void vf0();
    virtual unsigned char vf1(void*, void*);
};

struct StackObj20
{
    Object3* m0;
    Object2* m8;
};

int CombatInventoryItemMelee_GetEquipType(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    BGSObjectInstance_ctor_BGSObjectInstance(&tmp, &apArg1->m10);
    Object2* p = tmp.m8;
    if (p != 0)
    {
        if (_InterlockedDecrement(&p->m8) == 0)
        {
            p->vf0(1);
        }
    }
    if (apArg2 == 0)
    {
        return apArg2 + 1;
    }
    if (apArg2 == 1)
    {
        if (tmp.m0->m2cf == 0)
        {
            Object4* sub = (Object4*)&tmp.m0->m158;
            if (sub->vf1(KeywordCanUnarmedBlock_DO_pForm, tmp.m8) == 0)
            {
                return 0;
            }
        }
        return 3;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemMelee_GetEquipType

// @f4 0x14104e610
namespace ns_CombatInventoryItemMelee_GetCategory {
// src: RTTI (CombatInventoryItemMelee, virtual slot 20; BGSObjectInstance copy). Returns 5 when the item's object
// instance passes CombatUtilities_IsSecondaryItem, otherwise 0. Real name unknown.

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;   // 08
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer() throw()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct BGSObjectInstance;
BGSObjectInstance* BGSObjectInstance_ctor_BGSObjectInstance(BGSObjectInstance* instance, const BGSObjectInstance& source) throw();   // copy
bool CombatUtilities_IsSecondaryItem(const BGSObjectInstance& instance) throw();

// src: RTTI/modding community (BGSObjectInstance: object + instance data)
struct BGSObjectInstance
{
    BGSObjectInstance(const BGSObjectInstance& rhs) { BGSObjectInstance_ctor_BGSObjectInstance(this, rhs); }

    void* object;                                  // 00
    BSTSmartPointer<TBO_InstanceData> instanceData; // 08
};

// src: RTTI (CombatInventoryItemMelee)
class CombatInventoryItemMelee
{
public:
    virtual ~CombatInventoryItemMelee();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual uint32_t GetCategory();

    void* unk08;                 // 08
    BGSObjectInstance item;      // 10
};

uint32_t CombatInventoryItemMelee::GetCategory()
{
    BGSObjectInstance instance(item);
    return CombatUtilities_IsSecondaryItem(instance) ? 5 : 0;
}
}   // namespace ns_CombatInventoryItemMelee_GetCategory

// @f4 0x14104e7a0
namespace ns_CombatInventoryItemRanged_QAmmo {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* CombatInventoryItemRanged_QAmmo(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_CombatInventoryItemRanged_QAmmo

// @f4 0x14104e7b0
namespace ns_CombatInventoryItemRanged_GetMinRange {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038;
    float value;
};

// src: reasoned - float accessor at offset 0x40
float CombatInventoryItemRanged_GetMinRange(Self* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemRanged_GetMinRange

// @f4 0x14104e7c0
namespace ns_CombatInventoryItemRanged_GetMaxRange {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; int f040;
    float value;
};

// src: reasoned - float accessor at offset 0x44
float CombatInventoryItemRanged_GetMaxRange(Self* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemRanged_GetMaxRange

// @f4 0x14104e7d0
namespace ns_CombatInventoryItemRanged_GetOptimalRange {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    float unk48;
};

float CombatInventoryItemRanged_GetOptimalRange(C* self)
{
    return self->unk48;
}
}   // namespace ns_CombatInventoryItemRanged_GetOptimalRange

// @f4 0x14104e7e0
namespace ns_CombatInventoryItemRanged_GetEquipRange {
// The object whose float at 0x44 is read.
struct FloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    float value;
};

float CombatInventoryItemRanged_GetEquipRange(FloatHolder* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemRanged_GetEquipRange

// @f4 0x14104e7f0
namespace ns_CombatInventoryItemRanged_CalculateScore_CombatController {
struct ItemForm;
struct Ammunition;
struct CombatContext;

struct ItemInstanceData
{
    virtual void Destroy(uint32_t deletionFlags);
    volatile long references;
};

struct ObjectInstance
{
    ItemForm* form;
    ItemInstanceData* data;

    void Release()
    {
        ItemInstanceData* instance = data;
        if (instance && !_InterlockedDecrement(&instance->references))
            instance->Destroy(1);
    }
};

struct RangedInventoryItem
{
    const void* dispatch;
    uint32_t references;
    ObjectInstance instance;
    uint8_t selectionState[0x18];
    Ammunition* ammo;
    uint32_t ammoCount;
    float range;
};

void BGSObjectInstance_ctor_BGSObjectInstance(ObjectInstance* destination, const ObjectInstance* source);
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(ObjectInstance* destination, ItemForm* form, ItemInstanceData* data);
float CombatInventoryItemRanged_CalculateScore_CombatInventoryItem(CombatContext* context, ObjectInstance* instance, Ammunition* ammo, float range);

float CombatInventoryItemRanged_CalculateScore_CombatController(const RangedInventoryItem* item, CombatContext* context)
{
    Ammunition* ammo = item->ammo;
    const float range = item->range;
    ObjectInstance current;
    BGSObjectInstance_ctor_BGSObjectInstance(&current, &item->instance);
    ObjectInstance argument;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&argument, current.form, current.data);
    const float result = CombatInventoryItemRanged_CalculateScore_CombatInventoryItem(context, &argument, ammo, range);
    argument.Release();
    current.Release();
    return result;
}
}   // namespace ns_CombatInventoryItemRanged_CalculateScore_CombatController

// @f4 0x14104eaf0
namespace ns_CombatInventoryItemRanged_Clone {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor_CombatInventoryItem(Result1*, Object*);

Result1* CombatInventoryItemRanged_Clone(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor_CombatInventoryItem(r1, apThis);
	r1->pVtable = CombatInventoryItemComposite_vftable;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = CombatInventoryItemRanged_vftable;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	return r1;
	}
	return r1;
}
}   // namespace ns_CombatInventoryItemRanged_Clone

// @f4 0x14104eb90
namespace ns_CombatInventoryItemRanged_CheckBusy {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    unsigned char pad08[0x18];
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

class Actor : public TESObjectREFR
{
public:
    bool IsMidAttack(BGSEquipIndex aIndex) const;
    bool GetBlocking() const;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRHS) : iBits(arRHS.iBits) {}

    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle(const H& arRHS) : H(arRHS) {}
    BSPointerHandle(const BSPointerHandle& arRHS) : H(arRHS) {}
};

// The null handle.
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr.m_pObject;
        } else {
            pPtr = arProxy.pPtr;
        }
    }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController
{
public:
    CombatHandlePtrProxy<Actor> GetAttackerProxy() { return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker); }

    unsigned char pad00[0x68];
    BSPointerHandle<Actor> hAttacker;
    unsigned char pad6c[0x10c];
    Actor* pCachedAttacker;
};

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();

    unsigned char pad08[0x20];
    BGSEquipSlot* pEquipSlot;
};

class CombatInventoryItemRanged : public CombatInventoryItem
{
public:
    virtual bool CheckBusy(CombatController* apController) const;
};

// src: PC_PDB_2019 0x14104eb90
bool CombatInventoryItemRanged::CheckBusy(CombatController* apController) const
{
    CombatHandlePtr<Actor> spactor(apController->GetAttackerProxy());
    bool bBusy = spactor->IsMidAttack(spactor->GetEquipIndex(pEquipSlot)) || spactor->GetBlocking();
    if (spactor.spPtr.m_pObject)
        spactor.spPtr.m_pObject->DecRefCount();
    return bBusy;
}
}   // namespace ns_CombatInventoryItemRanged_CheckBusy

// @f4 0x14104ec60
namespace ns_CombatInventoryItemRanged_SaveGame {
// Prepares the owner before the transfer.  src: reasoned name
extern "C" void CombatInventoryItem_SaveGame(void* self);

// Sets the first element of the buffer.  src: reasoned name
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm_u_int(void* buffer, void* value, int mode);

// Copies the buffer into the target.  src: reasoned name
extern "C" void CombatRange_SaveGame(void* target, void* buffer);

// Grows the buffer to the given byte size.  src: reasoned name
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t size);

// Byte-addressed growable buffer.  src: reasoned name
struct GrowBuffer {
    char pad000[8];
    char* data;         // +8
    uint32_t capacity;  // +0x10
    uint32_t size;      // +0x14
};

// Object whose value is appended to the buffer.  src: reasoned name
struct Obj {
    char pad000[0x38];
    void* value38;      // +0x38
    char field40[8];    // +0x40
    float value48;      // +0x48
};

// Appends the object's float value to the buffer.  src: reasoned name
void CombatInventoryItemRanged_SaveGame(Obj* self, GrowBuffer* buffer)
{
    CombatInventoryItem_SaveGame(self);
    BGSSaveGameBuffer_SaveFormID_TESForm_u_int(buffer, self->value38, 0);
    CombatRange_SaveGame(&self->field40, buffer);

    float value = self->value48;
    uint32_t newSize = buffer->size + 4;
    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    *(float*)(buffer->data + buffer->size) = value;
    buffer->size = newSize;
}
}   // namespace ns_CombatInventoryItemRanged_SaveGame

// @f4 0x14104ece0
namespace ns_CombatInventoryItemRanged_LoadGame {
struct Object;

struct Member40_Object
{
	char data[0x8];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member48_Object k48;
};

void CombatInventoryItemComposite_LoadGame();
void CombatRange_LoadGame(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatInventoryItemRanged_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatInventoryItemComposite_LoadGame();
	CombatRange_LoadGame(&apThis->k40, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k48, 4, 4);
}
}   // namespace ns_CombatInventoryItemRanged_LoadGame

// @f4 0x14104ed30
namespace ns_CombatInventoryItemRanged_GetObjectType {
extern uint32_t CombatInventoryItemRanged_GetClassType_local_static_guard, CombatInventoryItemRanged_GetClassType_uiclassType;
extern const char string_902[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t CombatInventoryItemRanged_GetObjectType() {
    if (!(CombatInventoryItemRanged_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemRanged_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemRanged_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_902);
    }
    return CombatInventoryItemRanged_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemRanged_GetObjectType

// @f4 0x14104ed70
namespace ns_CombatInventoryItemRanged_GetType {
class CombatInventoryItemRanged;

unsigned int CombatInventoryItemRanged_GetType(const CombatInventoryItemRanged*)
{
    return 0x2u;
}
}   // namespace ns_CombatInventoryItemRanged_GetType

// @f4 0x14104ed80
namespace ns_CombatInventoryItemRanged_GetEquipType {
extern "C" int32_t CombatInventoryItemRanged_GetEquipType(void* arg1, int32_t arg2)
{
    if (arg2 == 0)
    {
        return 2;
    }
    if (arg2 == 1)
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatInventoryItemRanged_GetEquipType

// @f4 0x14104eda0
namespace ns_CombatInventoryItemRanged_GetCategory {
struct TESForm;

struct TBO_InstanceData
{
    void* __vftable;
    volatile long uiRefCount;
};

struct BGSObjectInstance
{
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

struct CombatInventoryItemRanged
{
    void* __vftable;
    unsigned int m_uiRefCount;
    BGSObjectInstance Item;
};

bool CombatUtilities_IsSecondaryItem(const BGSObjectInstance* a_obj);
void BGSObjectInstance_ctor_BGSObjectInstance(BGSObjectInstance* a_dst, const BGSObjectInstance* a_src);

unsigned int CombatInventoryItemRanged_GetCategory(CombatInventoryItemRanged* a_this) // src: PDB 1.10.155
{
    BGSObjectInstance arItem;
    BGSObjectInstance_ctor_BGSObjectInstance(&arItem, &a_this->Item);
    bool isSecondary = CombatUtilities_IsSecondaryItem(&arItem);
    TBO_InstanceData* pPtr = arItem.spInstanceData;
    unsigned int category = isSecondary ? 5 : 0;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->uiRefCount) == 0)
    {
        ((void(__fastcall *)(TBO_InstanceData*, __int64))(void*)((void**)pPtr->__vftable)[0])(pPtr, 1);
    }
    return category;
}
}   // namespace ns_CombatInventoryItemRanged_GetCategory

// @f4 0x14104edf0
namespace ns_CombatInventoryItemThrown_ctor_BGSObjectInstance_TESForm_float_CombatRange {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* CombatInventoryItemThrown_vftable[];
void CombatInventoryItemRanged_ctor_BGSObjectInstance_TESForm_float_CombatRange(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

Object* CombatInventoryItemThrown_ctor_BGSObjectInstance_TESForm_float_CombatRange(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	CombatInventoryItemRanged_ctor_BGSObjectInstance_TESForm_float_CombatRange(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	apThis->pVtable = CombatInventoryItemThrown_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemThrown_ctor_BGSObjectInstance_TESForm_float_CombatRange

// @f4 0x14104ee30
namespace ns_CombatInventoryItemThrown_GetEquipRange {
extern "C" float fCombatInventoryThrownEquipRange_uValue_str;
struct Obj {
    char m_pad_0[0x44];
    float m_f;
};

float CombatInventoryItemThrown_GetEquipRange(Obj* self) { return fCombatInventoryThrownEquipRange_uValue_str + self->m_f; }
}   // namespace ns_CombatInventoryItemThrown_GetEquipRange

// @f4 0x14104ee50
namespace ns_CombatInventoryItemThrown_Clone {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
extern void* CombatInventoryItemThrown_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor_CombatInventoryItem(Result1*, Object*);

Result1* CombatInventoryItemThrown_Clone(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor_CombatInventoryItem(r1, apThis);
	r1->pVtable = CombatInventoryItemComposite_vftable;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = CombatInventoryItemRanged_vftable;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = CombatInventoryItemThrown_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_CombatInventoryItemThrown_Clone

// @f4 0x14104efc0
namespace ns_CombatInventoryItemThrown_GetObjectType {
extern uint32_t CombatInventoryItemThrown_GetClassType_local_static_guard, CombatInventoryItemThrown_GetClassType_uiclassType;
extern const char string_903[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t CombatInventoryItemThrown_GetObjectType() {
    if (!(CombatInventoryItemThrown_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemThrown_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemThrown_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_903);
    }
    return CombatInventoryItemThrown_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemThrown_GetObjectType

// @f4 0x14104f000
namespace ns_CombatInventoryItemGrenade_ctor_BGSObjectInstance_TESForm_float_CombatRange {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* CombatInventoryItemGrenade_vftable[];
void CombatInventoryItemRanged_ctor_BGSObjectInstance_TESForm_float_CombatRange(Object*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

Object* CombatInventoryItemGrenade_ctor_BGSObjectInstance_TESForm_float_CombatRange(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	CombatInventoryItemRanged_ctor_BGSObjectInstance_TESForm_float_CombatRange(apThis, auiArg1, auiArg2, auiArg3, auiArg4);
	apThis->pVtable = CombatInventoryItemGrenade_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemGrenade_ctor_BGSObjectInstance_TESForm_float_CombatRange

// @f4 0x14104f040
namespace ns_CombatInventoryItemGrenade_GetEquipRange {
// Returns the global base value plus the object's +0x44 offset.
// src: reasoned name unknown; kept as the placeholder.

extern float fCombatInventoryGrenadeEquipRange_uValue_str;

struct Object14104f040 {
    uint8_t unk00[0x44];
    float offset;

    float CombatInventoryItemGrenade_GetEquipRange();
};

float Object14104f040::CombatInventoryItemGrenade_GetEquipRange()
{
    return fCombatInventoryGrenadeEquipRange_uValue_str + offset;
}
}   // namespace ns_CombatInventoryItemGrenade_GetEquipRange

// @f4 0x14104f060
namespace ns_CombatInventoryItemGrenade_Clone {
struct Result1;
struct Object;

struct Result1
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
extern void* CombatInventoryItemGrenade_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void CombatInventoryItem_ctor_CombatInventoryItem(Result1*, Object*);

Result1* CombatInventoryItemGrenade_Clone(Object* apThis)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false));
	if (r1)
	{
	CombatInventoryItem_ctor_CombatInventoryItem(r1, apThis);
	r1->pVtable = CombatInventoryItemComposite_vftable;
	unsigned __int64 v0 = apThis->u38;
	r1->pVtable = CombatInventoryItemRanged_vftable;
	r1->u38 = v0;
	r1->u40 = apThis->u40;
	r1->u48 = apThis->u48;
	r1->pVtable = CombatInventoryItemGrenade_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_CombatInventoryItemGrenade_Clone

// @f4 0x14104f110
namespace ns_CombatInventoryItemGrenade_GetObjectType {
extern uint32_t CombatInventoryItemGrenade_GetClassType_local_static_guard, CombatInventoryItemGrenade_GetClassType_uiclassType;
extern const char string_904[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t CombatInventoryItemGrenade_GetObjectType() {
    if (!(CombatInventoryItemGrenade_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemGrenade_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemGrenade_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_904);
    }
    return CombatInventoryItemGrenade_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemGrenade_GetObjectType

// @f4 0x14104f150
namespace ns_CombatInventoryItemGrenade_GetCategory {
class CombatInventoryItemGrenade;

unsigned int CombatInventoryItemGrenade_GetCategory(const CombatInventoryItemGrenade*)
{
    return 0x5u;
}
}   // namespace ns_CombatInventoryItemGrenade_GetCategory

// @f4 0x14104f160
namespace ns_CombatInventoryItemShield_ctor_BGSObjectInstance_float_float {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    float m38; // +0x38
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemShield_vftable[];
void BGSObjectInstance_ctor_BGSObjectInstance(void*);

void* CombatInventoryItemShield_ctor_BGSObjectInstance_float_float(Object* apArg1, void* apArg2, float apArg3, float apArg4)
{
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_BGSObjectInstance(&apArg1->m10);
    apArg1->m20 = apArg3;
    apArg1->m24 = 0;
    apArg1->m28 = 0;
    (&apArg1->m30)[0] = 0;
    apArg1->m38 = apArg4;
    apArg1->m0 = CombatInventoryItemShield_vftable;
    return apArg1;
}
}   // namespace ns_CombatInventoryItemShield_ctor_BGSObjectInstance_float_float

// @f4 0x14104f1f0
namespace ns_CombatInventoryItemShield_GetMaxRange {
struct Self14104f1f0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float CombatInventoryItemShield_GetMaxRange(Self14104f1f0* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemShield_GetMaxRange

// @f4 0x14104f200
namespace ns_CombatInventoryItemShield_GetOptimalRange {
struct ScaledFloatOwner {
    uint8_t unk00[0x38];
    float value;   // 38
};

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // the scale

// src: the function's name is not known. Returns the +0x38 value times fCombatInventoryOptimalRangePercent_uValue_str.
float CombatInventoryItemShield_GetOptimalRange(ScaledFloatOwner* owner)
{
    return fCombatInventoryOptimalRangePercent_uValue_str * owner->value;
}
}   // namespace ns_CombatInventoryItemShield_GetOptimalRange

// @f4 0x14104f220
namespace ns_CombatInventoryItemShield_GetEquipRange {
extern "C" float fCombatInventoryShieldEquipRange_uValue_str;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float CombatInventoryItemShield_GetEquipRange(Obj* self) { return fCombatInventoryShieldEquipRange_uValue_str + self->m_f; }
}   // namespace ns_CombatInventoryItemShield_GetEquipRange

// @f4 0x14104f240
namespace ns_CombatInventoryItemShield_CalculateScore_CombatController {
// addr: 0x14104f240
// src: public symbol name, PC_PDB_2019 0x14104f240
// CombatInventoryItemShield_14104f240::CombatInventoryItemShield_CalculateScore: the score this shield adds in a
// combat. The attacker handle is resolved to a smart pointer so the reference it
// holds is released again; the shield's own form is copied through its instance
// data, whose value is the score.

// Gamebryo's reference-counted base (private stand-in until include/ has it).
class NiRefObject_14104f240
{
public:
    virtual ~NiRefObject_14104f240() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        long uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if ((uiNewRefCount & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

// Gamebryo's reference-counting pointer (private stand-in until include/ has it).
template <class T>
class NiPointer_14104f240
{
public:
    NiPointer_14104f240() : m_pObject(0) {}
    ~NiPointer_14104f240() throw() { if (m_pObject) m_pObject->kRef.DecRefCount(); }

    T* m_pObject;
};

class Actor_14104f240
{
public:
    uint8_t unk000[0x20];
    NiRefObject_14104f240 kRef;                      // 0x20
};

// BSPointerHandleManagerInterface<Actor_14104f240, HandleManager>::GetSmartPointer
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const void* apHandle, NiPointer_14104f240<Actor_14104f240>* apSmartPointer) throw();

// A 32-bit object handle (private stand-in for BSUntypedPointerHandle<21,5>).
class BSPointerHandle_14104f240
{
public:
    uint32_t uiHandle;
};

// The attacker handle is read from a shared zero slot once it has been resolved.
extern "C" BSPointerHandle_14104f240 BSUntypedPointerHandle_21_5_hNull;

class HandleHolder_14104f240
{
public:
    HandleHolder_14104f240(Actor_14104f240* apActor, BSPointerHandle_14104f240 ahHandle) throw() : pActor(apActor), hHandle(apActor ? BSUntypedPointerHandle_21_5_hNull : ahHandle) {}
    Actor_14104f240* pActor;
    BSPointerHandle_14104f240 hHandle;
    NiPointer_14104f240<Actor_14104f240> spActor;

    BSPointerHandle_14104f240 Resolve(BSPointerHandle_14104f240 ahHandle) const { return pActor ? BSUntypedPointerHandle_21_5_hNull : ahHandle; }
};

class CombatController_14104f240
{
public:
    uint8_t unk000[0x68];
    BSPointerHandle_14104f240 hAttacker;             // 0x68
    uint8_t unk06C[0x10C];
    Actor_14104f240* spCachedAttacker;               // 0x178
};

// The data of a shield's object instance: its own value overrides the form's.
// Its release is a virtual call through its own vtable at slot zero.
class TBO_InstanceData_14104f240
{
public:
    virtual void DeleteThis(unsigned int abDelete) throw();  // 0x00
    long refCount;                           // 0x08
    void DecRefCount() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    uint8_t unk00C[0x54 - 0x0C];
    uint16_t uiValue;                        // 0x54
};

// An instance of a game object: the form and the instance data that overrides it.
// src: PC_PDB_2019 (BGSObjectInstance_14104f240)
class BGSObjectInstance_14104f240
{
public:
    BGSObjectInstance_14104f240(const BGSObjectInstance_14104f240& arOther) throw() { BGSObjectInstance_ctor_BGSObjectInstance(arOther); }
    BGSObjectInstance_14104f240(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(apForm, apData); }
    void BGSObjectInstance_ctor_BGSObjectInstance(const BGSObjectInstance_14104f240& arOther) throw();
    void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(class TESForm_14104f240* apForm, class TBO_InstanceData_14104f240* apData) throw();
    ~BGSObjectInstance_14104f240() throw() { if (pData) pData->DecRefCount(); }

    class TESForm_14104f240* pForm;                  // 0x00
    class TBO_InstanceData_14104f240* pData;         // 0x08
};

// The shield form itself, carrying the same value when there is no instance data.
class TESForm_14104f240
{
public:
    uint8_t unk000[0x2a4];
    uint16_t uiValue;                      // 0x2a4
};

// The common part of every combat inventory entry (its base class, 8 bytes).
class CombatInventoryItem_14104f240
{
public:
    uint32_t unk000;
    uint32_t unk004;
};

// The combat inventory entry the shield is used from.
class CombatInventoryItemShield_14104f240 : public CombatInventoryItem_14104f240
{
public:
    virtual float CombatInventoryItemShield_CalculateScore(CombatController_14104f240* apCombatController) const throw();

    BGSObjectInstance_14104f240 ObjectInstance;      // 0x10

};

float CombatInventoryItemShield_14104f240::CombatInventoryItemShield_CalculateScore(CombatController_14104f240* apCombatController) const throw()
{
    BGSObjectInstance_14104f240 instance(ObjectInstance);
    BGSObjectInstance_14104f240 data(instance.pForm, instance.pData);

    HandleHolder_14104f240 holder(apCombatController->spCachedAttacker, apCombatController->hAttacker);
    if (holder.hHandle.uiHandle)
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&holder.hHandle, &holder.spActor);

    uint16_t uiValue = data.pData ? data.pData->uiValue : data.pForm->uiValue;
    float score = (float)uiValue;

    return score;
}
}   // namespace ns_CombatInventoryItemShield_CalculateScore_CombatController

// @f4 0x14104f420
namespace ns_CombatInventoryItemShield_Clone {
// src: PC_PDB_2019 0x14104f420 (declaration types; members are read and written at byte offsets)

extern uint8_t CombatInventoryItemShield_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void CombatInventoryItem_ctor_CombatInventoryItem(uint8_t*, uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* CombatInventoryItemShield_Clone(uint8_t* self)
{
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    uint8_t* r0 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)(0 + 0x40), 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        CombatInventoryItem_ctor_CombatInventoryItem(r0, self);
        *(uint64_t*)(r0) = (uint64_t)CombatInventoryItemShield_vftable;
        *(uint32_t*)(r0 + 0x38) = *(uint32_t*)(self + 0x38);
        return r0;
    } else {
        return r0;
    }
}
}   // namespace ns_CombatInventoryItemShield_Clone

// @f4 0x14104f4b0
namespace ns_CombatInventoryItemShield_CheckBusy {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject_14104f4b0
{
public:
	virtual ~NiRefObject_14104f4b0();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject_14104f4b0
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool Actor_IsBashing(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool Actor_GetBlocking(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> BSUntypedPointerHandle_21_5_hNull_global;

class CombatController_14104f4b0
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController_14104f4b0* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemShield_14104f4b0 : public CombatInventoryItem_14104f4b0
{
public:
	bool CombatInventoryItemShield_CheckBusy(CombatController_14104f4b0* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? BSUntypedPointerHandle_21_5_hNull_global : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemShield_14104f4b0::CombatInventoryItemShield_CheckBusy(CombatController_14104f4b0* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return Actor_IsBashing(spattacker.pActor) || Actor_GetBlocking(spattacker.pActor);
}
}   // namespace ns_CombatInventoryItemShield_CheckBusy

// @f4 0x14104f560
namespace ns_CombatInventoryItemShield_SaveGame {
// CombatInventoryItemShield::SaveGame  // src: PDB 1.10.155
struct CombatInventoryItem {
    unsigned char reserved[0x38];
};

struct CombatInventoryItemShield : CombatInventoryItem {
    float fMaxRange;
};

struct BGSSaveFormBuffer {
    unsigned char reserved[8];
    unsigned char* pBuffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void CombatInventoryItem_SaveGame(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* aBuffer);
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* aBuffer, uint32_t aNewSize);

void CombatInventoryItemShield_SaveGame(CombatInventoryItemShield* aThis, BGSSaveFormBuffer* aBuffer)
{
    CombatInventoryItem_SaveGame(aThis, aBuffer);
    float fMaxRange = aThis->fMaxRange;
    uint32_t newPos = aBuffer->iBufferPosition + 4;
    if (newPos > aBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(aBuffer, newPos);
    *(float*)(aBuffer->pBuffer + aBuffer->iBufferPosition) = fMaxRange;
    aBuffer->iBufferPosition = newPos;
}
}   // namespace ns_CombatInventoryItemShield_SaveGame

// @f4 0x14104f5c0
namespace ns_CombatInventoryItemShield_LoadGame {
struct Object;

struct Member10_Object
{
	char data[0x10];
};

struct Member20_Object
{
	char data[0x4];
};

struct Member24_Object
{
	char data[0x4];
};

struct Member28_Object
{
	char data[0x10];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	Member20_Object k20;
	Member24_Object k24;
	Member28_Object k28;
	Member38_Object k38;
};

void CombatObjectT_LoadGame_BGSLoadFormBuffer();
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatInventoryItemSlot_LoadGame(void*, unsigned __int64);
void CombatFlagsT_int_LoadGame(void*, unsigned __int64);

void CombatInventoryItemShield_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_LoadGame_BGSLoadFormBuffer();
	BGSObjectInstance_LoadGame_BGSLoadFormBuffer(&apThis->k10, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k20, 4, 4);
	CombatInventoryItemSlot_LoadGame(&apThis->k28, auiArg1);
	CombatFlagsT_int_LoadGame(&apThis->k24, auiArg1);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k38, 4, 4);
}
}   // namespace ns_CombatInventoryItemShield_LoadGame

// @f4 0x14104f640
namespace ns_CombatInventoryItemShield_GetObjectType {
extern uint32_t CombatInventoryItemShield_GetClassType_local_static_guard, CombatInventoryItemShield_GetClassType_uiclassType;
extern const char string_905[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t CombatInventoryItemShield_GetObjectType() {
    if (!(CombatInventoryItemShield_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemShield_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemShield_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_905);
    }
    return CombatInventoryItemShield_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemShield_GetObjectType

// @f4 0x14104f680
namespace ns_CombatInventoryItemShield_GetType {
class CombatInventoryItemShield;

unsigned int CombatInventoryItemShield_GetType(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemShield_GetType

// @f4 0x14104f690
namespace ns_CombatInventoryItemShield_GetCategory {
class CombatInventoryItemShield;

unsigned int CombatInventoryItemShield_GetCategory(const CombatInventoryItemShield*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemShield_GetCategory

// @f4 0x14104f6a0
namespace ns_CombatInventoryItemOneHandedBlock_ctor_TESForm_float_float {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
    uint8_t pad11[0xf];
    float m20;
    int m24;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    float m38;
};

struct Object2
{
    virtual void vf0(int);
    int m8;
};

struct StackObj20
{
    uint8_t pad0[0x8];
    Object2* m8;
};

extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemShield_vftable[];
extern unsigned char CombatInventoryItemOneHandedBlock_vftable[];
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*, void*, int);
void BGSObjectInstance_ctor_BGSObjectInstance(void*, void*);

void* CombatInventoryItemOneHandedBlock_ctor_TESForm_float_float(Object* apArg1, void* apArg2, float apArg3, float apArg4)
{
    StackObj20 tmp;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&tmp, apArg2, 0);
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_BGSObjectInstance(&apArg1->m10, &tmp);
    Object2* refCount = tmp.m8;
    apArg1->m20 = apArg3;
    apArg1->m24 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m38)[0] = apArg4;
    (&apArg1->m0)[0] = CombatInventoryItemShield_vftable;
    if (refCount != 0)
    {
        if (_InterlockedDecrement((long*)&refCount->m8) == 0)
        {
            void** vtable = *(void***)refCount;
            int arg = 0 + 1;
            ((void (__stdcall*)(Object2*, int))vtable[0])(refCount, arg);
        }
    }
    apArg1->m0 = CombatInventoryItemOneHandedBlock_vftable;
    return apArg1;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_ctor_TESForm_float_float

// @f4 0x14104f760
namespace ns_CombatInventoryItemOneHandedBlock_CalculateScore {
struct Self14104f760 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float CombatInventoryItemOneHandedBlock_CalculateScore(Self14104f760* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_CalculateScore

// @f4 0x14104f770
namespace ns_CombatInventoryItemOneHandedBlock_Clone {
extern const void* const CombatInventoryItemShield_vftable[];
extern const void* const CombatInventoryItemOneHandedBlock_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

// src: RTTI
struct CombatInventoryItemOneHandedBlock
{
    const void* const* vtable;
    uint8_t unk08[0x30];
    int unk38;
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
void CombatInventoryItem_ctor_CombatInventoryItem(CombatInventoryItemOneHandedBlock* item, const void* source);

CombatInventoryItemOneHandedBlock* CombatInventoryItemOneHandedBlock_Clone(const void* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatInventoryItemOneHandedBlock* item = (CombatInventoryItemOneHandedBlock*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, 0);
    if (item)
    {
        CombatInventoryItem_ctor_CombatInventoryItem(item, source);
        item->vtable = CombatInventoryItemShield_vftable;
        int value = *(const int*)((const uint8_t*)source + 0x38);
        item->vtable = CombatInventoryItemOneHandedBlock_vftable;
        item->unk38 = value;

        return item;
    }

    return 0;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_Clone

// @f4 0x14104f970
namespace ns_CombatInventoryItemOneHandedBlock_GetObjectType {
extern uint32_t CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard, CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
extern const char string_906[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t CombatInventoryItemOneHandedBlock_GetObjectType() {
    if (!(CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_906);
    }
    return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_GetObjectType

// @f4 0x14104f9b0
namespace ns_CombatInventoryItemOneHandedBlock_GetCategory {
class CombatInventoryItemOneHandedBlock;

unsigned int CombatInventoryItemOneHandedBlock_GetCategory(const CombatInventoryItemOneHandedBlock*)
{
    return 0x6u;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_GetCategory

// @f4 0x14104f9c0
namespace ns_CombatInventoryItemTorch_ctor_TESForm_float_float {
uint64_t BGSObjectInstance_ctor_TESForm_TBO_InstanceData(uint64_t, uint64_t, uint32_t);
uint64_t BGSObjectInstance_ctor_BGSObjectInstance(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface14104f9c0_7d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemTorch_vftable[];

uint64_t CombatInventoryItemTorch_ctor_TESForm_float_float(uint64_t arg1, uint64_t arg2, float arg3, float arg4)
{
    struct LocalRecord1 {
        uint8_t unusedData0[8];
        uint64_t value8;
    };
    LocalRecord1 localRecord1;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(reinterpret_cast<uintptr_t>(&localRecord1), arg2, 0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(CombatInventoryItem_vftable);
    BGSObjectInstance_ctor_BGSObjectInstance(arg1 + 0x10, reinterpret_cast<uintptr_t>(&localRecord1));
    const uint64_t value881 = localRecord1.value8;
    *reinterpret_cast<float*>(arg1 + 0x20) = arg3;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    if (!(value881 == 0)) {
        const uint32_t atomicValue1131 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value881)->value));
        if (!(atomicValue1131 != 0)) {
            const uint64_t value1191 = *reinterpret_cast<const uint64_t*>(value881);
            reinterpret_cast<DispatchInterface14104f9c0_7d*>(value881)->Invoke(static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x1));
        }
    }
    *reinterpret_cast<float*>(arg1 + 0x38) = arg4;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(CombatInventoryItemTorch_vftable);
    return arg1;
}
}   // namespace ns_CombatInventoryItemTorch_ctor_TESForm_float_float

// @f4 0x14104fa70
namespace ns_CombatInventoryItemTorch_GetMaxRange {
// CombatInventoryItemTorch; src: RTTI. include/ does not define it yet.
struct CombatInventoryItemTorch {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    float unk38;
};

float CombatInventoryItemTorch_GetMaxRange(CombatInventoryItemTorch* self)
{
    return self->unk38;
}
}   // namespace ns_CombatInventoryItemTorch_GetMaxRange

// @f4 0x14104fa80
namespace ns_CombatInventoryItemTorch_GetOptimalRange {
struct ScaledFloatOwner {
    uint8_t unk00[0x38];
    float value;   // 38
};

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // the scale

// src: the function's name is not known. Returns the +0x38 value times fCombatInventoryOptimalRangePercent_uValue_str.
float CombatInventoryItemTorch_GetOptimalRange(ScaledFloatOwner* owner)
{
    return fCombatInventoryOptimalRangePercent_uValue_str * owner->value;
}
}   // namespace ns_CombatInventoryItemTorch_GetOptimalRange

// @f4 0x14104faa0
namespace ns_CombatInventoryItemTorch_GetEquipRange {
extern "C" float fCombatInventoryTorchEquipRange_uValue_str;
struct Obj {
    char m_pad_0[0x38];
    float m_f;
};

float CombatInventoryItemTorch_GetEquipRange(Obj* self) { return fCombatInventoryTorchEquipRange_uValue_str + self->m_f; }
}   // namespace ns_CombatInventoryItemTorch_GetEquipRange

// @f4 0x14104fac0
namespace ns_CombatInventoryItemTorch_CalculateScore_CombatController {
extern "C" void BGSObjectInstance_ctor_BGSObjectInstance(void* self, void* src);
extern "C" float CombatInventoryItemTorch_CalculateScore_CombatController_TESObjectLIGH(void* self, void* ptr);

struct RefCounted_14104fac0 {
    void* vtable;
    volatile long refCount;
};

struct Holder_14104fac0 {
    void* ptr;
    RefCounted_14104fac0* ref;
};

extern "C" float CombatInventoryItemTorch_CalculateScore_CombatController(void* self, void* out)
{
    Holder_14104fac0 holder;
    BGSObjectInstance_ctor_BGSObjectInstance(&holder, reinterpret_cast<uint8_t*>(self) + 0x10);
    float result = CombatInventoryItemTorch_CalculateScore_CombatController_TESObjectLIGH(out, holder.ptr);
    RefCounted_14104fac0* ref = holder.ref;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = reinterpret_cast<void**>(ref->vtable);
            typedef void (__fastcall *ReleaseFn)(RefCounted_14104fac0*, int);
            ReleaseFn fn = reinterpret_cast<ReleaseFn>(vt[0]);
            fn(ref, 1);
        }
    }
    return result;
}
}   // namespace ns_CombatInventoryItemTorch_CalculateScore_CombatController

// @f4 0x14104fbe0
namespace ns_CombatInventoryItemTorch_Clone {
// MemoryManager singleton state and the init fence guarding it.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// Class vtable referenced by the clone.
extern const unsigned char CombatInventoryItemTorch_vftable[];

// MemoryManager::UpdateInitState
void MemoryManager_UpdateInitState(unsigned char *state, unsigned int *initFence);
// MemoryManager::Allocate
void *MemoryManager_Allocate(unsigned char *state, unsigned int size, unsigned int align, bool zeroed);
// CombatInventoryItem copy constructor
void CombatInventoryItem_ctor_CombatInventoryItem(void *dest, void *source);

// CombatInventoryItemTorch // src: RTTI
struct CombatInventoryItemTorch // src: PDB 1.10.155
{
    void *__vftable;      // 0x00
    unsigned char pad[0x30]; // 0x08
    float fMaxRange;      // 0x38

    CombatInventoryItemTorch *Clone(); // src: PDB 1.10.155
};

// CombatInventoryItemTorch::Clone // src: PDB 1.10.155
CombatInventoryItemTorch *CombatInventoryItemTorch::Clone()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatInventoryItemTorch *result =
        (CombatInventoryItemTorch *)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (result != nullptr)
    {
        CombatInventoryItem_ctor_CombatInventoryItem(result, this);
        result->__vftable = (void *)CombatInventoryItemTorch_vftable;
        result->fMaxRange = this->fMaxRange;
        return result;
    }
    return result;
}
}   // namespace ns_CombatInventoryItemTorch_Clone

// @f4 0x14104fc70
namespace ns_CombatInventoryItemTorch_CheckBusy {
// addr: 0x14104f4b0
// src: Fallout 4 PC_PDB_2019 0x14104f4b0 (CombatInventoryItemShield::CheckBusy)

class NiRefObject_14104f4b0
{
public:
	virtual ~NiRefObject_14104f4b0();
	virtual void DeleteThis() throw();

	void DecRefCount()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
		{
			DeleteThis();
		}
	}

	volatile long m_uiRefCount;
};

class TESForm_14104f4b0
{
public:
	virtual ~TESForm_14104f4b0();

	unsigned char pad08[0x18];
};

class Actor_14104f4b0 : public TESForm_14104f4b0, public NiRefObject_14104f4b0
{
public:
};

template <class T>
class NiPointer_14104f4b0
{
public:
	NiPointer_14104f4b0(T* apObject = 0) : m_pObject(apObject) {}
	NiPointer_14104f4b0(NiPointer_14104f4b0&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
	NiPointer_14104f4b0& operator=(NiPointer_14104f4b0&& arPointer)
	{
		T* old = m_pObject;
		m_pObject = arPointer.m_pObject;
		arPointer.m_pObject = 0;
		if (old)
		{
			old->DecRefCount();
		}
		return *this;
	}
	~NiPointer_14104f4b0() throw()
	{
		if (m_pObject)
		{
			m_pObject->DecRefCount();
		}
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle_14104f4b0
{
public:
	BSUntypedPointerHandle_14104f4b0() : iHandle(0) {}
	BSUntypedPointerHandle_14104f4b0(const BSUntypedPointerHandle_14104f4b0& arHandle) : iHandle(arHandle.iHandle) {}

	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_14104f4b0<21, 5> >
class BSPointerHandle_14104f4b0
{
public:
	bool IsValid() const { return Handle.iHandle != 0; }

	HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle_14104f4b0<Actor_14104f4b0>& arHandle, NiPointer_14104f4b0<Actor_14104f4b0>& arSmartPointer) throw();
// Actor::IsBashing
bool Actor_IsBashing(const Actor_14104f4b0* apActor) throw();
// Actor::GetBlocking
bool Actor_GetBlocking(const Actor_14104f4b0* apActor) throw();

// The invalid (null) Actor_14104f4b0 handle (no symbol yet).
extern const BSPointerHandle_14104f4b0<Actor_14104f4b0> BSUntypedPointerHandle_21_5_hNull_global;

class CombatController_14104f4b0
{
public:
	unsigned char pad00[0x68];
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hAttacker;
	unsigned char pad6c[0x178 - 0x6c];
	NiPointer_14104f4b0<Actor_14104f4b0> spCachedAttacker;
};

class CombatInventoryItem_14104f4b0
{
public:
	virtual ~CombatInventoryItem_14104f4b0();
	virtual bool CheckBusy(CombatController_14104f4b0* apCombatController) const;

	unsigned char pad08[0x38 - 8];
};

class CombatInventoryItemShield_14104f4b0 : public CombatInventoryItem_14104f4b0
{
public:
	bool CombatInventoryItemTorch_CheckBusy(CombatController_14104f4b0* apCombatController) const;

	float fMaxRange;
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_14104f4b0
{
	CombatActorRef_14104f4b0(BSPointerHandle_14104f4b0<Actor_14104f4b0> aHandle, Actor_14104f4b0* apCachedActor) throw() :
		pCachedActor(apCachedActor),
		hActor(apCachedActor ? BSUntypedPointerHandle_21_5_hNull_global : aHandle)
	{
	}

	Actor_14104f4b0* pCachedActor;
	BSPointerHandle_14104f4b0<Actor_14104f4b0> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_14104f4b0
{
	CombatActorLookup_14104f4b0(const CombatActorRef_14104f4b0& arRef) throw()
	{
		if (arRef.hActor.IsValid())
		{
			BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arRef.hActor, spActor);
			pActor = spActor;
		}
		else
		{
			pActor = arRef.pCachedActor;
		}
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

struct CombatActorPointer_14104f4b0
{
	CombatActorPointer_14104f4b0(CombatActorLookup_14104f4b0&& arLookup) throw() :
		spActor(static_cast<NiPointer_14104f4b0<Actor_14104f4b0>&&>(arLookup.spActor)),
		pActor(arLookup.pActor)
	{
	}

	NiPointer_14104f4b0<Actor_14104f4b0> spActor;
	Actor_14104f4b0* pActor;
};

// CombatInventoryItemShield::CheckBusy
bool CombatInventoryItemShield_14104f4b0::CombatInventoryItemTorch_CheckBusy(CombatController_14104f4b0* apCombatController) const
{
	CombatActorPointer_14104f4b0 spattacker(CombatActorLookup_14104f4b0(CombatActorRef_14104f4b0(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
	return Actor_IsBashing(spattacker.pActor) || Actor_GetBlocking(spattacker.pActor);
}
}   // namespace ns_CombatInventoryItemTorch_CheckBusy

// @f4 0x14104fe90
namespace ns_CombatInventoryItemTorch_SaveGame {
struct Object
{
    uint8_t unknown000[0x38];
    float unknown038;
};

struct Array
{
    uint8_t unknown000[0x8];
    uint8_t* unknown008;
    uint32_t unknown010;
    uint32_t unknown014;
};

void CombatInventoryItem_SaveGame(Object* object, Array* array);
void BGSSaveGameBuffer_ExpandBuffer(Array* array, uint32_t size);

void CombatInventoryItemTorch_SaveGame(Object* object, Array* array)
{
    CombatInventoryItem_SaveGame(object, array);
    float value = object->unknown038;
    uint32_t newSize = array->unknown014 + 4;
    if (newSize > array->unknown010)
    {
        BGSSaveGameBuffer_ExpandBuffer(array, newSize);
    }
    uint32_t offset = array->unknown014;
    float* destination = (float*)(array->unknown008 + offset);
    *destination = value;
    array->unknown014 = newSize;
}
}   // namespace ns_CombatInventoryItemTorch_SaveGame

// @f4 0x14104fef0
namespace ns_CombatInventoryItemTorch_LoadGame {
class TorchLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(TorchLoadBuffer* buffer, void* data, uint32_t size, uint32_t readSize);  // reads raw bytes
void BGSObjectInstance_LoadGame_BGSLoadFormBuffer(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x10
void CombatInventoryItemSlot_LoadGame(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x28
void CombatFlagsT_int_LoadGame(void* value, TorchLoadBuffer* buffer);                                   // loads the member at +0x24

// src: RTTI (.?AVCombatInventoryItemTorch@@, a CombatInventoryItem); fields from this function
struct CombatInventoryItemTorchLoadView {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];  // 10
    float unk20;          // 20
    uint32_t unk24;       // 24
    uint8_t unk28[0x10];  // 28
    float unk38;          // 38
};

void CombatObjectT_LoadGame_BGSLoadFormBuffer(CombatInventoryItemTorchLoadView* item, TorchLoadBuffer* buffer);  // the base object's load

// src: RTTI (slot 4 of CombatInventoryItemTorch's vtable); the function's name is not known. Loads the base object,
// the member at +0x10, the float at +0x20, the members at +0x28 and +0x24, then the float at +0x38.
void CombatInventoryItemTorch_LoadGame(CombatInventoryItemTorchLoadView* item, TorchLoadBuffer* buffer)
{
    CombatObjectT_LoadGame_BGSLoadFormBuffer(item, buffer);
    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(item->unk10, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &item->unk20, 4, 4);
    CombatInventoryItemSlot_LoadGame(item->unk28, buffer);
    CombatFlagsT_int_LoadGame(&item->unk24, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &item->unk38, 4, 4);
}
}   // namespace ns_CombatInventoryItemTorch_LoadGame

// @f4 0x14104ff70
namespace ns_CombatInventoryItemTorch_GetObjectType {
extern uint32_t CombatInventoryItemTorch_GetClassType_local_static_guard, CombatInventoryItemTorch_GetClassType_uiclassType;
extern const char string_907[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t CombatInventoryItemTorch_GetObjectType() {
    if (!(CombatInventoryItemTorch_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemTorch_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemTorch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_907);
    }
    return CombatInventoryItemTorch_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemTorch_GetObjectType

// @f4 0x14104ffb0
namespace ns_CombatInventoryItemTorch_GetType {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetType(const CombatInventoryItemTorch*)
{
    return 0x9u;
}
}   // namespace ns_CombatInventoryItemTorch_GetType

// @f4 0x14104ffc0
namespace ns_CombatInventoryItemTorch_GetEquipType {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetEquipType(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemTorch_GetEquipType

// @f4 0x14104ffd0
namespace ns_CombatInventoryItemTorch_GetCategory {
class CombatInventoryItemTorch;

unsigned int CombatInventoryItemTorch_GetCategory(const CombatInventoryItemTorch*)
{
    return 0x3u;
}
}   // namespace ns_CombatInventoryItemTorch_GetCategory

// @f4 0x141050090
namespace ns_CombatInventoryItemMagic_CheckShouldEquip {
class CombatInventoryItemMagic;

bool CombatInventoryItemMagic_CheckShouldEquip(const CombatInventoryItemMagic*)
{
    return true;
}
}   // namespace ns_CombatInventoryItemMagic_CheckShouldEquip

// @f4 0x1410501c0
namespace ns_CombatInventoryItemMagic_GetMinRange {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; int f048;
    float value;
};

// src: reasoned - float accessor at offset 0x4c
float CombatInventoryItemMagic_GetMinRange(Self* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemMagic_GetMinRange

// @f4 0x1410501d0
namespace ns_CombatInventoryItemMagic_GetMaxRange {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048;
    float value;
};

// src: reasoned - float accessor at offset 0x50
float CombatInventoryItemMagic_GetMaxRange(Self* self)
{
    return self->value;
}
}   // namespace ns_CombatInventoryItemMagic_GetMaxRange

// @f4 0x1410501e0
namespace ns_CombatInventoryItemMagic_GetOptimalRange {
// The optimal range of the item: the value at +0x4C plus a global share of the span up to the value at +0x50.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float fCombatInventoryOptimalRangePercent_uValue_str;   // a share of the span

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float GetOptimalRange();

    unsigned char unknown010[0x3C];
    float unknown04C;   // 04C
    float unknown050;   // 050
};

float CombatInventoryItemMagic::GetOptimalRange()
{
    return (unknown050 - unknown04C) * fCombatInventoryOptimalRangePercent_uValue_str + unknown04C;
}
}   // namespace ns_CombatInventoryItemMagic_GetOptimalRange

// @f4 0x141050200
namespace ns_CombatInventoryItemMagic_GetEquipRange {
// The equip range of the item: the value at +0x50 when it is positive, otherwise the largest float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float GetEquipRange();

    unsigned char unknown010[0x3C];
    float unknown04C;   // 04C
    float unknown050;   // 050
};

float CombatInventoryItemMagic::GetEquipRange()
{
    return unknown050 > 0.0f ? unknown050 : FLT_MAX;
}
}   // namespace ns_CombatInventoryItemMagic_GetEquipRange

// @f4 0x141050220
namespace ns_CombatInventoryItemMagic_CalculateScore_CombatController {
extern "C" void CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE_float(void* self, void* a, uint32_t b, float c);

struct Cls {
    void* vtable;
    uint8_t unk08[0x1c];
    int32_t unk24;
};

extern "C" void CombatInventoryItemMagic_CalculateScore_CombatController(Cls* self, void* a)
{
    uint32_t edi = static_cast<uint32_t>((self->unk24 >> 4) & 0xf);
    float xmm6 = reinterpret_cast<float(__fastcall*)(Cls*)>(
        reinterpret_cast<void**>(self->vtable)[6])(self);
    void* rax = reinterpret_cast<void*(__fastcall*)(Cls*)>(
        reinterpret_cast<void**>(self->vtable)[0x16])(self);
    CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE_float(a, rax, edi, xmm6);
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScore_CombatController

// @f4 0x141050290
namespace ns_CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE {
// addr: 0x141050290
// src: Fallout 4 PC_PDB_2019 0x141050290 (CombatInventoryItemMagic::CalculateScore)

class TESForm_141050290;
class MagicItem;

class NiRefObject_141050290
{
public:
    virtual ~NiRefObject_141050290();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class TESFormBase
{
public:
    virtual ~TESFormBase();

    unsigned char pad08[0x18];
};

class Actor_141050290 : public TESFormBase, public NiRefObject_141050290
{
public:
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer(NiPointer&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    bool IsValid() const { return Handle.iHandle != 0; }

    HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle<Actor_141050290>& arHandle, NiPointer<Actor_141050290>& arSmartPointer) throw();

// The invalid (null) actor handle.
extern const BSPointerHandle<Actor_141050290> BSUntypedPointerHandle_21_5_hNull_global;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags) throw();

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }

    volatile long iRefCount;
};

class BGSObjectInstance_141050290
{
public:
    ~BGSObjectInstance_141050290() throw()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm_141050290* pObject;
    TBO_InstanceData* pInstanceData;
};

// BGSObjectInstance::BGSObjectInstance
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance_141050290* apInstance, TESForm_141050290* apObject, TBO_InstanceData* apInstanceData) throw();

class CombatController
{
public:
    unsigned char pad00[0x68];
    BSPointerHandle<Actor_141050290> hAttacker;
    unsigned char pad6c[0x178 - 0x6c];
    NiPointer<Actor_141050290> spCachedAttacker;
};

struct CombatInventoryItem
{
    enum TYPE
    {
        kType0 = 0
    };
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef
{
    CombatActorRef(BSPointerHandle<Actor_141050290> aHandle, Actor_141050290* apCachedActor) throw() :
        pCachedActor(apCachedActor),
        hActor(apCachedActor ? BSUntypedPointerHandle_21_5_hNull_global : aHandle)
    {
    }

    Actor_141050290* pCachedActor;
    BSPointerHandle<Actor_141050290> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup
{
    CombatActorLookup(const CombatActorRef& arRef) throw()
    {
        if (arRef.hActor.IsValid())
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arRef.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arRef.pCachedActor;
        }
    }

    NiPointer<Actor_141050290> spActor;
    Actor_141050290* pActor;
};

struct CombatActorPointer
{
    CombatActorPointer(CombatActorLookup&& arLookup) throw() :
        spActor(static_cast<NiPointer<Actor_141050290>&&>(arLookup.spActor)),
        pActor(arLookup.pActor)
    {
    }

    NiPointer<Actor_141050290> spActor;
    Actor_141050290* pActor;
};

// CombatUtilities::CalculateItemMaxRange
float CombatUtilities_CalculateItemMaxRange(Actor_141050290* apActor, const BGSObjectInstance_141050290& arInstance, TESForm_141050290* apAmmo) throw();

// CombatInventoryItemMagic::CalculateScore (with a known maximum range)
float CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE_float(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange) throw();

class CombatInventoryItemMagic_141050290
{
public:
    static float CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType);
};

// CombatInventoryItemMagic::CalculateScore
float CombatInventoryItemMagic_141050290::CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType)
{
    CombatActorPointer spattacker(CombatActorLookup(CombatActorRef(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
    BGSObjectInstance_141050290 kInstance;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&kInstance, (TESForm_141050290*)apMagic, 0);
    return CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE_float(apCombatController, apMagic, aeType, CombatUtilities_CalculateItemMaxRange(spattacker.pActor, kInstance, 0));
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE

// @f4 0x1410503a0
namespace ns_CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE_float {
// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESCombatStyle, reduced to the general-data score multipliers it reads)
class TESCombatStyle : public TESForm
{
public:
    float fOffensiveMult;         // 20
    float fDefensiveMult;         // 24
    float fGroupOffensiveMult;    // 28
    float fMeleeScoreMult;        // 2c
    float fMagicScoreMult;        // 30
    float fRangedScoreMult;       // 34
    float fShoutScoreMult;        // 38
    float fUnarmedScoreMult;      // 3c
    float fStaffScoreMult;        // 40
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController
{
public:
    char cEventSource[0x80];                  // 00 CombatEventSource base and the fields up to the combat style
    TESCombatStyle* pCurrentCombatStyle;      // 80
};

class MagicItem;

// src: PC_PDB_2019 (CombatInventoryItem::TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
        kMagic = 4,
        kStaff = 6
    };
};

// src: RTTI (CombatMagicItemData)
class CombatMagicItemData
{
public:
    CombatMagicItemData(const MagicItem* apMagic, CombatController* apCombatController) throw();
    bool GatherData() throw();

    void* pVTable;                         // 00
    void* pEffect;                         // 08
    const MagicItem* pMagic;               // 10
    CombatController* pCombatController;   // 18
    NiPointer<TESObjectREFR> spCaster;     // 20
    NiPointer<TESObjectREFR> spTarget;     // 28
    void* pData30;                         // 30
    float fRange;                          // 38
    void* pData40;                         // 40
    float fScore;                          // 48
};

// src: reasoned name (the minimum range past which the score is doubled)
extern float fCombatRangedDistance_uValue_str;
// src: reasoned name (the long-range multiplier)
extern float fCombatInventoryRangedScoreMult_uValue_str;

// src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic
{
public:
    static float CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange) throw();
};

// src: PC_PDB_2019 0x1410503a0
float CombatInventoryItemMagic::CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange)
{
    float fScore = -1.0f;
    if (apMagic)
    {
        CombatMagicItemData data(apMagic, apCombatController);
        if (data.GatherData())
        {
            fScore = 1.0f;
            switch (aeType)
            {
            case CombatInventoryItem::kMagic:
                fScore = apCombatController->pCurrentCombatStyle->fMagicScoreMult;
                break;
            case CombatInventoryItem::kStaff:
                fScore = apCombatController->pCurrentCombatStyle->fStaffScoreMult;
                break;
            }
            if (afMaxRange > fCombatRangedDistance_uValue_str)
                fScore *= fCombatInventoryRangedScoreMult_uValue_str;
            fScore *= data.fScore;
        }
    }
    return fScore;
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScore_CombatController_MagicItem_CombatInventoryItem_TYPE_float

// @f4 0x1410504a0
namespace ns_CombatInventoryItemMagic_CalculateScoreMult {
extern float real_3f800000;
extern float fCombatRangedDistance_uValue_str[4];
extern float fCombatInventoryRangedScoreMult_uValue_str;

struct Inner
{
    uint8_t unknown000[0x30];
    float unknown030;
    uint8_t unknown034[0xc];
    float unknown040;
};

struct Object
{
    uint8_t unknown000[0x80];
    Inner* inner;
};

float CombatInventoryItemMagic_CalculateScoreMult(Object* object, float value, uint32_t mode, float scale)
{
    float result = real_3f800000;
    switch (mode)
    {
    case 4:
        result = object->inner->unknown030;
        break;
    case 6:
        result = object->inner->unknown040;
        break;
    }
    if (fCombatRangedDistance_uValue_str[0] < scale)
        result *= fCombatInventoryRangedScoreMult_uValue_str;
    return result;
}
}   // namespace ns_CombatInventoryItemMagic_CalculateScoreMult

// @f4 0x1410504f0
namespace ns_CombatInventoryItemMagic_GetMagic {
struct Owner { char pad00[0x10]; };
struct RefCountedRef;
struct LookupResult { void* value; RefCountedRef* keeper; };
struct RefCountedRef { virtual void DeleteThis(uint32_t flags); int32_t refCount; };
extern "C" void BGSObjectInstance_ctor_BGSObjectInstance(LookupResult* result, void* source);
void* CombatInventoryItemMagic_GetMagic(Owner* self)
{
    LookupResult result;
    BGSObjectInstance_ctor_BGSObjectInstance(&result, (char*)self + 0x10);

    RefCountedRef* keeper = result.keeper;
    void* value = result.value;
    if (keeper != NULL && _InterlockedDecrement((long*)&keeper->refCount) == 0)
        keeper->DeleteThis(1);

    return value;
}
}   // namespace ns_CombatInventoryItemMagic_GetMagic

// @f4 0x141050540
namespace ns_CombatInventoryItemMagic_CheckBusy {
struct ActorHandle { unsigned iBits; };
struct CombatHandlePtr { struct Actor* spObject; struct Actor* pObject; };
struct ActorLookup { struct Actor* pCached; ActorHandle h; };

struct MagicCaster
{
    virtual void m0() {}
    virtual void m1() {}
    virtual void m2() {}
    virtual void m3() {}
    virtual void m4() {}
    virtual void m5() {}
    virtual void m6() {}
    virtual void m7() {}
    virtual void m8() {}
    virtual void m9() {}
    virtual void m10() {}
    virtual void m11() {}
    virtual void m12() {}
    virtual void m13() {}
    virtual void m14() {}
    virtual void m15() {}
    virtual void m16() {}
    virtual void m17() {}
    virtual void m18() {}
    virtual void m19() {}
    virtual void m20() {}
    virtual void m21() {}
    virtual int GetState() { return 0; }
    char pad8[0x28 - 8];
    void* pCurrentSpell;
};

struct RefCountedObject
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor
{
    virtual void a0() {}
    virtual void a1() {}
    virtual void a2() {}
    virtual void a3() {}
    virtual void a4() {}
    virtual void a5() {}
    virtual void a6() {}
    virtual void a7() {}
    virtual void a8() {}
    virtual void a9() {}
    virtual void a10() {}
    virtual void a11() {}
    virtual void a12() {}
    virtual void a13() {}
    virtual void a14() {}
    virtual void a15() {}
    virtual void a16() {}
    virtual void a17() {}
    virtual void a18() {}
    virtual void a19() {}
    virtual void a20() {}
    virtual void a21() {}
    virtual void a22() {}
    virtual void a23() {}
    virtual void a24() {}
    virtual void a25() {}
    virtual void a26() {}
    virtual void a27() {}
    virtual void a28() {}
    virtual void a29() {}
    virtual void a30() {}
    virtual void a31() {}
    virtual void a32() {}
    virtual void a33() {}
    virtual void a34() {}
    virtual void a35() {}
    virtual void a36() {}
    virtual void a37() {}
    virtual void a38() {}
    virtual void a39() {}
    virtual void a40() {}
    virtual void a41() {}
    virtual void a42() {}
    virtual void a43() {}
    virtual void a44() {}
    virtual void a45() {}
    virtual void a46() {}
    virtual void a47() {}
    virtual void a48() {}
    virtual void a49() {}
    virtual void a50() {}
    virtual void a51() {}
    virtual void a52() {}
    virtual void a53() {}
    virtual void a54() {}
    virtual void a55() {}
    virtual void a56() {}
    virtual void a57() {}
    virtual void a58() {}
    virtual void a59() {}
    virtual void a60() {}
    virtual void a61() {}
    virtual void a62() {}
    virtual void a63() {}
    virtual void a64() {}
    virtual void a65() {}
    virtual void a66() {}
    virtual void a67() {}
    virtual void a68() {}
    virtual void a69() {}
    virtual void a70() {}
    virtual void a71() {}
    virtual void a72() {}
    virtual void a73() {}
    virtual void a74() {}
    virtual void a75() {}
    virtual void a76() {}
    virtual void a77() {}
    virtual void a78() {}
    virtual void a79() {}
    virtual void a80() {}
    virtual void a81() {}
    virtual void a82() {}
    virtual void a83() {}
    virtual void a84() {}
    virtual void a85() {}
    virtual void a86() {}
    virtual void a87() {}
    virtual void a88() {}
    virtual void a89() {}
    virtual void a90() {}
    virtual void a91() {}
    virtual void a92() {}
    virtual void a93() {}
    virtual void a94() {}
    virtual void a95() {}
    virtual void a96() {}
    virtual void a97() {}
    virtual void a98() {}
    virtual void a99() {}
    virtual void a100() {}
    virtual void a101() {}
    virtual void a102() {}
    virtual void a103() {}
    virtual void a104() {}
    virtual void a105() {}
    virtual void a106() {}
    virtual void a107() {}
    virtual void a108() {}
    virtual void a109() {}
    virtual void a110() {}
    virtual void a111() {}
    virtual void a112() {}
    virtual void a113() {}
    virtual void a114() {}
    virtual void a115() {}
    virtual void a116() {}
    virtual void a117() {}
    virtual void a118() {}
    virtual void a119() {}
    virtual void a120() {}
    virtual void a121() {}
    virtual void a122() {}
    virtual void a123() {}
    virtual MagicCaster* GetMagicCaster(unsigned source) { return 0; }
    char pad8[0x20 - 8];
    RefCountedObject handleRefObject;
};

struct CombatController
{
    char pad0[0x68];
    ActorHandle hAttacker;
    char pad6c[0x178 - 0x6c];
    Actor* spCachedAttacker;
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result) throw();
bool Actor_GetIsDualCasting(const Actor* actor) throw();
unsigned Actor_GetMagicCastingSource_BGSEquipSlot(Actor* actor, void* source) throw();

struct CombatInventoryItemMagic_141050540
{
    virtual void b0() {}
    virtual void b1() {}
    virtual void b2() {}
    virtual void b3() {}
    virtual void b4() {}
    virtual void b5() {}
    virtual void b6() {}
    virtual void b7() {}
    virtual void b8() {}
    virtual void b9() {}
    virtual void b10() {}
    virtual bool CombatInventoryItemMagic_CheckBusy(CombatController* apCombatController) const throw();
    char pad8[0x28 - 8];
    void* pSource;
};

// addr: 0x141050540
// src: Fallout 4 PC_PDB_2019 0x141050540 (CombatInventoryItemMagic::CheckBusy)
bool CombatInventoryItemMagic_141050540::CombatInventoryItemMagic_CheckBusy(CombatController* apCombatController) const throw()
{
    CombatHandlePtr spattacker;
    ActorLookup attackerLookup;
    ActorHandle hAttackerBits = apCombatController->hAttacker;
    Actor* pAttacker = apCombatController->spCachedAttacker;
    ActorHandle* pSelected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (pAttacker == nullptr)
        pSelected = &hAttackerBits;
    unsigned iBits = pSelected->iBits;
    attackerLookup.pCached = pAttacker;
    attackerLookup.h.iBits = iBits;
    spattacker.spObject = nullptr;
    Actor* held = nullptr;
    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&attackerLookup.h, &spattacker);
        held = spattacker.spObject;
        spattacker.pObject = held;
    }
    else
    {
        spattacker.pObject = pAttacker;
    }
    pAttacker = spattacker.pObject;

    MagicCaster* caster = pAttacker->GetMagicCaster(Actor_GetMagicCastingSource_BGSEquipSlot(pAttacker, pSource));
    bool busy = caster->pCurrentSpell != nullptr || (caster->GetState() == 1 && Actor_GetIsDualCasting(pAttacker));

    if (held != nullptr)
    {
        RefCountedObject* ref = &held->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return busy;
}
}   // namespace ns_CombatInventoryItemMagic_CheckBusy

// @f4 0x141050640
namespace ns_CombatInventoryItemMagic_IsValid {
// Reasoned: whether both objects (0x10, 0x38) are set.
struct CombatInventoryItemMagic_IsValid_Object
{
    bool CombatInventoryItemMagic_IsValid() const;

    uint8_t unk00[0x10];
    void*   first;  // 0x10
    uint8_t unk18[0x20];
    void*   second; // 0x38
};

bool CombatInventoryItemMagic_IsValid_Object::CombatInventoryItemMagic_IsValid() const
{
    if (first && second)
        return true;
    return false;
}
}   // namespace ns_CombatInventoryItemMagic_IsValid

// @f4 0x141050660
namespace ns_CombatInventoryItemMagic_SaveGame {
// src: PC_PDB_2019 0x141050660 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size
// to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// unsigned int 0x140043fe0, float 0x1400088c0; SaveSimpleData<unsigned int> 0x140041a70, SaveSimpleData<float>
// 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;

class EffectItem;

// src: PDB 1.10.155 (base, GetEffectItemIndex)
class MagicItem : public TESForm
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;
};

// src: PDB 1.10.155 (SaveGame; the size, 0xC)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0xC];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4, slots 5
// to 20; the size, 0x38)
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();

private:
    uint8_t unknown008[0x30];
};

// src: PDB 1.10.155 (base, members, SaveGame, CreateCaster and GetMagic in slots 21 and 22; the size, 0x58)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void unknown0a8() = 0;
    virtual MagicItem* GetMagic() const;

private:
    EffectItem* pEffect;
    float fDuration;
    float fMagnitude;
    float fCost;
    CombatRange Range;
};

// Saves the inventory item, then the spell's range, duration, magnitude and cost, and the index of its effect in its
// magic item. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatInventoryItemMagic::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    Range.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDuration, sizeof(fDuration), 0);
    apSaveGameBuffer->SaveData(&fMagnitude, sizeof(fMagnitude), 0);
    apSaveGameBuffer->SaveData(&fCost, sizeof(fCost), 0);
    unsigned int uieffectIndex = GetMagic()->GetEffectItemIndex(pEffect);
    apSaveGameBuffer->SaveData(&uieffectIndex, sizeof(uieffectIndex), 0);
}
}   // namespace ns_CombatInventoryItemMagic_SaveGame

// @f4 0x141050760
namespace ns_CombatInventoryItemMagic_LoadGame {
uint64_t CombatObjectT_LoadGame_BGSLoadFormBuffer();
uint64_t BGSObjectInstance_LoadGame_BGSLoadFormBuffer(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatInventoryItemSlot_LoadGame(uint64_t, uint64_t);
uint64_t CombatFlagsT_int_LoadGame(uint64_t, uint64_t);
uint64_t CombatRange_LoadGame(uint64_t, uint64_t);
class DispatchInterface_bd {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke() = 0;
};

void CombatInventoryItemMagic_LoadGame(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    CombatObjectT_LoadGame_BGSLoadFormBuffer();
    BGSObjectInstance_LoadGame_BGSLoadFormBuffer(arg1 + 0x10, arg2);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x20, 4, 4);
    CombatInventoryItemSlot_LoadGame(arg1 + 0x28, arg2);
    CombatFlagsT_int_LoadGame(arg1 + 0x24, arg2);
    CombatRange_LoadGame(arg1 + 0x4c, arg2);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x40, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x44, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x48, 4, 4);
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadDataEndian(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4);
    const uint64_t callResult11 = reinterpret_cast<DispatchInterface_bd*>(arg1)->Invoke();
    if (!(callResult11 == 0)) {
        const uint32_t value14 = outputValue1;
        const uint32_t value15 = *reinterpret_cast<const uint32_t*>(callResult11 + 0xa8);
        if (!(value15 <= value14)) {
            const uint64_t value16 = *reinterpret_cast<const uint64_t*>(callResult11 + 0x98);
            const uint64_t value17 = *reinterpret_cast<const uint64_t*>(value16 + (static_cast<uint64_t>(value14) * 8));
            *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value17;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = 0;
    return;
}
}   // namespace ns_CombatInventoryItemMagic_LoadGame

// @f4 0x141050870
namespace ns_CombatInventoryItemMagic_GetType {
class CombatInventoryItemMagic;

unsigned int CombatInventoryItemMagic_GetType(const CombatInventoryItemMagic*)
{
    return 0x4u;
}
}   // namespace ns_CombatInventoryItemMagic_GetType

// @f4 0x141050880
namespace ns_CombatInventoryItemMagic_GetEquipType {
uint32_t CombatInventoryItemMagic_GetEquipType(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x38);
    if (!((value2 & 1) == 0)) {
        if (!(static_cast<uint32_t>(arg2) == 0)) {
            return 0;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
        return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
    return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
}
}   // namespace ns_CombatInventoryItemMagic_GetEquipType

// @f4 0x1410508b0
namespace ns_CombatInventoryItemStaff_GetMagic {
uint64_t BGSObjectInstance_ctor_BGSObjectInstance(uint64_t, uint64_t);
class DispatchInterface_31 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t CombatInventoryItemStaff_GetMagic(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t result;
    BGSObjectInstance_ctor_BGSObjectInstance(reinterpret_cast<uintptr_t>(&localState1), arg1 + 0x10);
    const uint64_t value201 = localState1.value2;
    const uint64_t value251 = localState1.value1;
    if (!(value201 == 0)) {
        const uint32_t atomicValue351 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value201 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue351 != 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface_31*>(value201)->Invoke(1);
        }
    }
    if (!(value251 == 0)) {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value251 + 0xd0);
        result = value561;
    } else {
        result = static_cast<uint64_t>(0);
    }
    return result;
}
}   // namespace ns_CombatInventoryItemStaff_GetMagic

// @f4 0x141050910
namespace ns_CombatInventoryItemStaff_GetType {
class CombatInventoryItemStaff;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemStaff*)
{
    return CombatInventoryItemType::kStaff;
}
}   // namespace ns_CombatInventoryItemStaff_GetType

// @f4 0x141050920
namespace ns_CombatInventoryItemPotion_CheckBusy {
class CombatInventoryItemPotion;

// src: RTTI (slot 11 of CombatInventoryItemPotion's vtable, shared with 16 other vtables); the function's name is not known. It returns false.
bool CombatInventoryItemPotion_CheckBusy(CombatInventoryItemPotion* object)
{
    return false;
}
}   // namespace ns_CombatInventoryItemPotion_CheckBusy

// @f4 0x141050930
namespace ns_CombatInventoryItemPotion_GetType {
class CombatInventoryItemPotion;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemPotion*)
{
    return CombatInventoryItemType::kPotion;
}
}   // namespace ns_CombatInventoryItemPotion_GetType

// @f4 0x141050940
namespace ns_CombatInventoryItemScroll_GetType {
class CombatInventoryItemScroll;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemScroll*)
{
    return CombatInventoryItemType::kScroll;
}
}   // namespace ns_CombatInventoryItemScroll_GetType

// @f4 0x141050950
namespace ns_lambda_8c7ba30d_ctor {
unsigned __int64* lambda_8c7ba30d_ctor(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace ns_lambda_8c7ba30d_ctor

// @f4 0x141050960
namespace ns_lambda_8c7ba30d_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t lambda_8c7ba30d_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_lambda_8c7ba30d_operator_call

// @f4 0x141050990
namespace ns_lambda_dd021312_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t lambda_dd021312_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_lambda_dd021312_operator_call

// @f4 0x1410509f0
namespace ns_lambda_22098a7e_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_22098a7e_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_22098a7e_operator_call

// @f4 0x141050a70
namespace ns_lambda_84462304_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_84462304_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_84462304_operator_call

// @f4 0x141050af0
namespace ns_lambda_3a27307f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3a27307f_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3a27307f_operator_call

// @f4 0x141050b80
namespace ns_lambda_0b068864_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_0b068864_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_0b068864_operator_call

// @f4 0x141050ba0
namespace ns_lambda_0b068864_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_0b068864_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_0b068864_helper_func_cdecl

// @f4 0x141050bf0
namespace ns_lambda_38fb29f9_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_38fb29f9_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_38fb29f9_operator_call

// @f4 0x141050c40
namespace ns_lambda_38fb29f9_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_38fb29f9_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_38fb29f9_helper_func_cdecl

// @f4 0x141050cc0
namespace ns_lambda_1954d151_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1954d151_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_1954d151_operator_call

// @f4 0x141050d10
namespace ns_lambda_1954d151_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1954d151_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_1954d151_helper_func_cdecl

// @f4 0x141050d90
namespace ns_lambda_3b7719f9_operator_call {
// src: modding community (TESForm_141050d90, formType at 0x1A)
struct TESForm_141050d90
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, TESForm_141050d90* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_3b7719f9_operator_call(const FormTypeFilter* filter, TESForm_141050d90* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace ns_lambda_3b7719f9_operator_call

// @f4 0x141050dd0
namespace ns_lambda_574c384f_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_574c384f_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_574c384f_operator_call

// @f4 0x141050e60
namespace ns_lambda_e60a71fa_operator_call {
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

uint32_t lambda_e60a71fa_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_e60a71fa_operator_call

// @f4 0x141050ee0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_60978a96 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_35195831_lambda_6ea6e817(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_60978a96(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_35195831_lambda_6ea6e817(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_60978a96

// @f4 0x141050f60
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_35195831_lambda_6ea6e817 {
struct SearchTreeNode;

// A pointer walk over a node array.
struct SearchTreeNodeIter {
    SearchTreeNode** ptr;
    SearchTreeNodeIter(SearchTreeNode** p) : ptr(p) {}
    bool operator!=(const SearchTreeNodeIter& other) const { return ptr != other.ptr; }
    void operator++() { ++ptr; }
    SearchTreeNode* operator*() const { return *ptr; }
};

struct SearchTreeNodeArray {
    SearchTreeNode** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    SearchTreeNodeIter begin() const { return SearchTreeNodeIter(size == 0 ? 0 : data); }
    SearchTreeNodeIter end() const { return SearchTreeNodeIter(size == 0 ? 0 : data + size); }
};

struct SearchTreeKey {
    void* value;
};

struct SearchTreeNode {
    char header[0x20];
    SearchTreeNodeArray children;
    uint32_t flags;
    void* value;

    bool IsSearchable() const { return !((flags >> 1) & 1); }
};

// src: reasoned name (walks the tree; returns 0 once a leaf holding the key's value is found, 1 to keep searching)
int SearchTreeNode_FindValue(SearchTreeNode* node, void* context, SearchTreeKey** key)
{
    if (node->children.size != 0) {
        if (node->IsSearchable()) {
            int result = 1;
            for (SearchTreeNode* child : node->children) {
                result = SearchTreeNode_FindValue(child, context, key);
                if (result != 1) {
                    break;
                }
            }
            return result;
        }
        return 1;
    }
    return node->value != (*key)->value;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_35195831_lambda_6ea6e817

// @f4 0x141051030
namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_298;
extern char AutoRegisterCombatObject_CombatInventoryItemGrenade_vftable;
extern unsigned int CombatInventoryItemGrenade_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemGrenade_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor(Registrant* object)
{
    if ((CombatInventoryItemGrenade_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemGrenade_GetClassType_local_static_guard |= 1;
        CombatInventoryItemGrenade_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemGrenade");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemGrenade_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_298;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemGrenade_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor

// @f4 0x141051120
namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_296;
extern char AutoRegisterCombatObject_CombatInventoryItemMelee_vftable;
extern unsigned int CombatInventoryItemMelee_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemMelee_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemMelee_ctor(Registrant* object)
{
    if ((CombatInventoryItemMelee_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemMelee_GetClassType_local_static_guard |= 1;
        CombatInventoryItemMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMelee");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemMelee_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_296;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemMelee_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_ctor

// @f4 0x141051210
namespace ns_AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_301;
extern char AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_vftable;
extern unsigned int CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor(Registrant* object)
{
    if ((CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard |= 1;
        CombatInventoryItemOneHandedBlock_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemOneHandedBlock");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_301;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor

// @f4 0x141051300
namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_297;
extern char AutoRegisterCombatObject_CombatInventoryItemRanged_vftable;
extern unsigned int CombatInventoryItemRanged_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemRanged_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemRanged_ctor(Registrant* object)
{
    if ((CombatInventoryItemRanged_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemRanged_GetClassType_local_static_guard |= 1;
        CombatInventoryItemRanged_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemRanged");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemRanged_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_297;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemRanged_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_ctor

// @f4 0x1410513f0
namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_300;
extern char AutoRegisterCombatObject_CombatInventoryItemShield_vftable;
extern unsigned int CombatInventoryItemShield_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemShield_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemShield_ctor(Registrant* object)
{
    if ((CombatInventoryItemShield_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemShield_GetClassType_local_static_guard |= 1;
        CombatInventoryItemShield_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemShield");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemShield_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_300;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemShield_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_ctor

// @f4 0x1410514e0
namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_299;
extern char AutoRegisterCombatObject_CombatInventoryItemThrown_vftable;
extern unsigned int CombatInventoryItemThrown_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemThrown_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemThrown_ctor(Registrant* object)
{
    if ((CombatInventoryItemThrown_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemThrown_GetClassType_local_static_guard |= 1;
        CombatInventoryItemThrown_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemThrown");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemThrown_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_299;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemThrown_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_ctor

// @f4 0x1410515d0
namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_ctor {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char AutoRegisterFactory_vftable_302;
extern char AutoRegisterCombatObject_CombatInventoryItemTorch_vftable;
extern unsigned int CombatInventoryItemTorch_GetClassType_uiclassType;
extern unsigned int CombatInventoryItemTorch_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatInventoryItemTorch_ctor(Registrant* object)
{
    if ((CombatInventoryItemTorch_GetClassType_local_static_guard & 1) == 0) {
        CombatInventoryItemTorch_GetClassType_local_static_guard |= 1;
        CombatInventoryItemTorch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatInventoryItemTorch");
    }
    unsigned int handle;
    unsigned int id = CombatInventoryItemTorch_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_302;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(manager, manager->table, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatInventoryItemTorch_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_ctor

// @f4 0x1410516c0
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem

// @f4 0x141051710
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_2 {
class CombatObjectBase;
class CombatInventoryItemMelee;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The id-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap creators; // 0x08
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> CombatFactory;

CombatFactory* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given id.
    AutoRegisterFactory(const uint32_t& id)
    {
        AutoRegisterFactory* self = this;
        BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(&BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators, id, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, CombatFactory> MeleeRegisterFactory;

void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(CreatorMap* creators, const uint32_t& id, MeleeRegisterFactory** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public MeleeRegisterFactory
{
public:
    AutoRegisterCreator(const uint32_t& id);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the melee item creator.
template <>
AutoRegisterCreator<CombatInventoryItemMelee, CombatFactory>::AutoRegisterCreator(const uint32_t& id) :
    MeleeRegisterFactory(id)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_2

// @f4 0x141051760
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_3 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_3

// @f4 0x1410517b0
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_4 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_297[];
extern const void* const AutoRegisterCreator_vftable_204[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1410517b0 {
    const void* const* vftable;

    AutoRegisterCreator1410517b0* AutoRegisterCreator_ctor_CombatInventoryItem(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1410517b0* AutoRegisterCreator1410517b0::AutoRegisterCreator_ctor_CombatInventoryItem(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_297;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_204;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_4

// @f4 0x141051800
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_5 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_5

// @f4 0x141051850
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_6 {
// vtables of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, ...> and
// AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>
extern const void* const AutoRegisterFactory_vftable_299;
extern const void* const AutoRegisterCreator_vftable_205;

void* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<...>> (constructor): registers
// the creator under its key with the combat object factory manager.
const void** AutoRegisterCreator_CombatInventoryItemThrown(const void** creator, const unsigned int& key)
{
    *creator = &AutoRegisterFactory_vftable_299;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(static_cast<char*>(BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()) + 8, key, &self);
    *creator = &AutoRegisterCreator_vftable_205;
    return creator;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_6

// @f4 0x1410518a0
namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_7 {
class CombatObjectBase;
class CombatInventoryItemTorch;

template <class Product, class Base>
struct BSTDerivedCreator;

template <class Key, class Product, int Capacity>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

    void* dispatchTable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const uint32_t& key)
    {
        Manager::BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->factories.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, this);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator
    : public AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>
{
public:
    virtual ~AutoRegisterCreator() {}

    AutoRegisterCreator(const uint32_t& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, CombatObjectBase>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor_CombatInventoryItem_2(const uint32_t& key);
};

typedef AutoRegisterCreator<CombatInventoryItemTorch,
    BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> > TorchCreator;

template <>
TorchCreator* TorchCreator::AutoRegisterCreator_ctor_CombatInventoryItem_2(const uint32_t& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatInventoryItem_7

// @f4 0x1410518f0
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemGrenade;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem

// @f4 0x141051940
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_2 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemMelee;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_2

// @f4 0x141051990
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_3 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemOneHandedBlock;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_3

// @f4 0x1410519e0
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_4 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemRanged;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_4

// @f4 0x141051a30
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_5 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemShield;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_5

// @f4 0x141051a80
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_6 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemThrown;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_6

// @f4 0x141051ad0
namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_7 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatInventoryItemTorch;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatInventoryItem_7

// @f4 0x141051bf0
namespace ns_CombatInventoryItem_ctor_void {
uint64_t BGSObjectInstance_ctor_TESForm_TBO_InstanceData(uint64_t, uint32_t, uint32_t);

extern unsigned char NiRefObject_vftable[];
extern volatile long NiRefObject_ms_uiObjects;
extern unsigned char CombatInventoryItem_vftable[];

uint64_t CombatInventoryItem_ctor_void(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(NiRefObject_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    *reinterpret_cast<uint64_t*>((arg1 + 16) - 0x10) = reinterpret_cast<uintptr_t>(CombatInventoryItem_vftable);
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData((arg1 + 16), 0, 0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = 0;
    return arg1;
}
}   // namespace ns_CombatInventoryItem_ctor_void

// @f4 0x141051c50
namespace ns_CombatInventoryItemComposite_ctor_CombatInventoryItemComposite {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
};

struct Source
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void CombatInventoryItem_ctor_CombatInventoryItem(Object* apThis, Source* apOther);
extern void* CombatInventoryItemComposite_vftable[];

Object* CombatInventoryItemComposite_ctor_CombatInventoryItemComposite(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor_CombatInventoryItem(apThis, apOther);
	apThis->pVtable = CombatInventoryItemComposite_vftable;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemComposite_ctor_CombatInventoryItemComposite

// @f4 0x141051c90
namespace ns_CombatInventoryItemComposite_ctor_BGSObjectInstance_TESForm_float {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    float m20; // +0x20
    int m24; // +0x24
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char CombatInventoryItem_vftable[];
extern unsigned char CombatInventoryItemComposite_vftable[];
void BGSObjectInstance_ctor_BGSObjectInstance(void*, void*, void*);

void* CombatInventoryItemComposite_ctor_BGSObjectInstance_TESForm_float(Object* apArg1, void* apArg2, void* apArg3, float apArg4)
{
    apArg1->m0 = NiRefObject_vftable;
    apArg1->m8 = 0;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_BGSObjectInstance(&apArg1->m10, apArg2, apArg3);
    apArg1->m20 = apArg4;
    (&apArg1->m24)[0] = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    (&apArg1->m0)[0] = CombatInventoryItemComposite_vftable;
    apArg1->m38 = apArg3;
    return apArg1;
}
}   // namespace ns_CombatInventoryItemComposite_ctor_BGSObjectInstance_TESForm_float

// @f4 0x141051d10
namespace ns_CombatInventoryItemComposite_ctor_void {
// Object instance counter shared by the engine's reference-counted objects.
extern "C" volatile long NiRefObject_ms_uiObjects;

// Constructs the reference-holding subobject embedded at +0x10.
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* self, void* first, void* second);

// Reference-counted root of the hierarchy.  // src: RTTI (??_7NiRefObject@@6B@)
struct NiRefObject {
    virtual void Release();
    uint32_t refCount;      // +0x08
    NiRefObject();
};
inline NiRefObject::NiRefObject() : refCount(0)
{
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
}

// Two-pointer reference holder whose construction is delegated to a helper.
struct RefHolder {
    void* obj;              // +0x00
    void* other;            // +0x08
    RefHolder();
};
inline RefHolder::RefHolder()
{
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, 0, 0);
}

// Base inventory item.  // src: RTTI (??_7CombatInventoryItem@@6B@)
struct CombatInventoryItem : NiRefObject {
    virtual void Reset();
    RefHolder holder;       // +0x10
    CombatInventoryItem();
};
inline CombatInventoryItem::CombatInventoryItem() {}

// Plain-data tail of the composite item, laid out at +0x20.
struct ExtraFields {
    uint32_t reserved20;    // +0x20 (unused)
    uint32_t count;         // +0x24
    void* target;           // +0x28
    ExtraFields();
};
inline ExtraFields::ExtraFields() : count(0), target(nullptr) {}

// Composite inventory item.  // src: RTTI (??_7CombatInventoryItemComposite@@6B@)
struct CombatInventoryItemComposite : CombatInventoryItem, ExtraFields {
    virtual void Rebuild();
    uint32_t flags;         // +0x30
    CombatInventoryItemComposite();
};

CombatInventoryItemComposite::CombatInventoryItemComposite() : flags(0) {}
}   // namespace ns_CombatInventoryItemComposite_ctor_void

// @f4 0x141051d70
namespace ns_CombatInventoryItemGrenade_ctor_CombatInventoryItemGrenade {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
extern void* CombatInventoryItemGrenade_vftable[];
void CombatInventoryItem_ctor_CombatInventoryItem();

Object* CombatInventoryItemGrenade_ctor_CombatInventoryItemGrenade(Object* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor_CombatInventoryItem();
	apThis->pVtable = CombatInventoryItemComposite_vftable;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = CombatInventoryItemRanged_vftable;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	apThis->pVtable = CombatInventoryItemGrenade_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemGrenade_ctor_CombatInventoryItemGrenade

// @f4 0x141051dd0
namespace ns_CombatInventoryItemGrenade_ctor_void {
// Live NiRefObject count.
extern long NiRefObject_ms_uiObjects;

class TESForm;
class TBO_InstanceData;

// A form plus its instance data; the instance data is reference counted.
struct ObjectInstance
{
    ObjectInstance(TESForm* form, TBO_InstanceData* data) { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(form, data); }
    void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(TESForm* form, TBO_InstanceData* data);

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: RTTI
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual void* DeleteThis(uint32_t flags);

    uint32_t refCount;
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() {}
};

class CombatFormObject;
class CombatObjectSaveLoadManager;
class BGSSaveFormBuffer;
class BGSLoadFormBuffer;

// src: RTTI
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase
{
public:
    CombatObjectT() {}
};

// src: RTTI
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
public:
    CombatFormObject() {}
};

// src: RTTI
class CombatInventoryItem : public CombatFormObject
{
public:
    CombatInventoryItem() : instance(0, 0), unk24(0), unk28(0)
    {
        uint32_t* slot = &unk30;
        *slot = 0;
    }

    ObjectInstance instance;    // 10
    uint32_t unk20;             // 20
    uint32_t unk24;             // 24
    void* unk28;                // 28
    uint32_t unk30;             // 30
    uint32_t unk34;             // 34
    uint64_t unk38;             // 38
};

struct ZeroPointer
{
    ZeroPointer() : value(0) {}
    void* value;
};

// src: RTTI
class CombatInventoryItemComposite : public CombatInventoryItem
{
public:
    CombatInventoryItemComposite() {}

    ZeroPointer unk40;          // 40
    uint64_t unk48;             // 48
};

// src: RTTI
class CombatInventoryItemRanged : public CombatInventoryItemComposite
{
public:
    CombatInventoryItemRanged() {}
};

// src: RTTI
class CombatInventoryItemThrown : public CombatInventoryItemRanged
{
public:
    CombatInventoryItemThrown() {}
};

// src: RTTI
class CombatInventoryItemGrenade : public CombatInventoryItemThrown
{
public:
    CombatInventoryItemGrenade();
};

// src: RTTI (constructor of CombatInventoryItemGrenade)
CombatInventoryItemGrenade::CombatInventoryItemGrenade()
{
}
}   // namespace ns_CombatInventoryItemGrenade_ctor_void

// @f4 0x141051e40
namespace ns_CombatInventoryItemMelee_ctor_CombatInventoryItemMelee {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor_CombatInventoryItem(Object* apThis, Source* apOther);
extern void* CombatInventoryItemMelee_vftable[];

Object* CombatInventoryItemMelee_ctor_CombatInventoryItemMelee(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor_CombatInventoryItem(apThis, apOther);
	apThis->pVtable = CombatInventoryItemMelee_vftable;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemMelee_ctor_CombatInventoryItemMelee

// @f4 0x141051e80
namespace ns_CombatInventoryItemMelee_ctor_void {
// CombatInventoryItemMelee default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner
{
    CombatItemOwner() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemMelee : public CombatInventoryItem
{
public:
    CombatInventoryItemMelee();
    virtual ~CombatInventoryItemMelee();
};

CombatInventoryItemMelee::CombatInventoryItemMelee()
{
}
}   // namespace ns_CombatInventoryItemMelee_ctor_void

// @f4 0x141051ee0
namespace ns_CombatInventoryItemOneHandedBlock_ctor_CombatInventoryItemOneHandedBlock {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Arg1
{
	char pad00[0x38];
	unsigned int u38;
};

extern void* CombatInventoryItemShield_vftable[];
extern void* CombatInventoryItemOneHandedBlock_vftable[];
void CombatInventoryItem_ctor_CombatInventoryItem();

Object* CombatInventoryItemOneHandedBlock_ctor_CombatInventoryItemOneHandedBlock(Object* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor_CombatInventoryItem();
	apThis->pVtable = CombatInventoryItemShield_vftable;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = CombatInventoryItemOneHandedBlock_vftable;
	return apThis;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_ctor_CombatInventoryItemOneHandedBlock

// @f4 0x141051f20
namespace ns_CombatInventoryItemOneHandedBlock_ctor_void {
// CombatInventoryItemOneHandedBlock default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner
{
    CombatItemOwner() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItem
{
public:
    CombatInventoryItemOneHandedBlock();
    virtual ~CombatInventoryItemOneHandedBlock();
};

CombatInventoryItemOneHandedBlock::CombatInventoryItemOneHandedBlock()
{
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_ctor_void

// @f4 0x141051f80
namespace ns_CombatInventoryItemRanged_ctor_CombatInventoryItemRanged {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

struct Arg1
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned int u48;
};

extern void* CombatInventoryItemComposite_vftable[];
extern void* CombatInventoryItemRanged_vftable[];
void CombatInventoryItem_ctor_CombatInventoryItem();

Object* CombatInventoryItemRanged_ctor_CombatInventoryItemRanged(Object* apThis, Arg1* apArg1)
{
	CombatInventoryItem_ctor_CombatInventoryItem();
	apThis->pVtable = CombatInventoryItemComposite_vftable;
	apThis->u38 = apArg1->u38;
	apThis->pVtable = CombatInventoryItemRanged_vftable;
	apThis->u40 = apArg1->u40;
	apThis->u48 = apArg1->u48;
	return apThis;
}
}   // namespace ns_CombatInventoryItemRanged_ctor_CombatInventoryItemRanged

// @f4 0x141051fd0
namespace ns_CombatInventoryItemRanged_ctor_void {
extern "C" uint8_t NiRefObject_vftable[];
extern "C" uint8_t CombatInventoryItem_vftable[];
extern "C" uint8_t CombatInventoryItemRanged_vftable[];
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* self, uint32_t a, uint32_t b);

struct Cls {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x14];
    uint32_t unk24;
    void* unk28;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38[8];
    void* unk40;
};

extern "C" Cls* CombatInventoryItemRanged_ctor_void(Cls* self)
{
    self->vtable = NiRefObject_vftable;
    self->unk08 = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    self->vtable = CombatInventoryItem_vftable;
    BGSObjectInstance_ctor_TESForm_TBO_InstanceData(&self->unk10, 0, 0);
    self->unk24 = 0;
    self->unk28 = nullptr;
    self->unk30 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    (&self->vtable)[0] = CombatInventoryItemRanged_vftable;
    self->unk40 = nullptr;
    return self;
}
}   // namespace ns_CombatInventoryItemRanged_ctor_void

// @f4 0x141052050
namespace ns_CombatInventoryItemShield_ctor_CombatInventoryItemShield {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor_CombatInventoryItem(Object* apThis, Source* apOther);
extern void* CombatInventoryItemShield_vftable[];

Object* CombatInventoryItemShield_ctor_CombatInventoryItemShield(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor_CombatInventoryItem(apThis, apOther);
	apThis->pVtable = CombatInventoryItemShield_vftable;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemShield_ctor_CombatInventoryItemShield

// @f4 0x141052090
namespace ns_CombatInventoryItemShield_ctor_void {
// CombatInventoryItemShield default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner
{
    CombatItemOwner() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemShield : public CombatInventoryItem
{
public:
    CombatInventoryItemShield();
    virtual ~CombatInventoryItemShield();
};

CombatInventoryItemShield::CombatInventoryItemShield()
{
}
}   // namespace ns_CombatInventoryItemShield_ctor_void

// @f4 0x1410520f0
namespace ns_CombatInventoryItemThrown_ctor_CombatInventoryItemThrown {
// The three base-class vtables this constructor re-tags.  src: RTTI
extern "C" char CombatInventoryItemComposite_vftable[];   // ??_7CombatInventoryItemComposite@@6B@
extern "C" char CombatInventoryItemRanged_vftable[];   // ??_7CombatInventoryItemRanged@@6B@
extern "C" char CombatInventoryItemThrown_vftable[];   // ??_7CombatInventoryItemThrown@@6B@

// The base constructor this chains to.  src: reasoned name
extern "C" void CombatInventoryItem_ctor_CombatInventoryItem(void* self, const void* pSrc);

// Builds a thrown item from another combat inventory item.  src: reasoned name
void* CombatInventoryItemThrown_ctor_CombatInventoryItemThrown(void* self, const void* pSrc)
{
    CombatInventoryItem_ctor_CombatInventoryItem(self, pSrc);

    *(void**)self = CombatInventoryItemComposite_vftable;
    *(void**)((char*)self + 0x38) = *(void**)((char*)pSrc + 0x38);
    *(void**)self = CombatInventoryItemRanged_vftable;
    *(void**)((char*)self + 0x40) = *(void**)((char*)pSrc + 0x40);
    *(uint32_t*)((char*)self + 0x48) = *(uint32_t*)((char*)pSrc + 0x48);
    *(void**)self = CombatInventoryItemThrown_vftable;

    return self;
}
}   // namespace ns_CombatInventoryItemThrown_ctor_CombatInventoryItemThrown

// @f4 0x141052150
namespace ns_CombatInventoryItemThrown_ctor_void {
// addr: 0x141052150
// src: RTTI CombatInventoryItemThrown, PC_PDB_2019 0x141052150
// CombatInventoryItemThrown::CombatInventoryItemThrown()

extern volatile long NiRefObject_ms_uiObjects; // NiRefObject::ms_uiObjects
extern void* NiRefObject_vftable[];       // NiRefObject vftable
extern void* CombatInventoryItem_vftable[];       // CombatInventoryItem vftable
extern void* CombatInventoryItemThrown_vftable[];       // CombatInventoryItemThrown vftable

class TESForm_141052150;
class TBO_InstanceData_141052150;

struct BGSObjectInstance_141052150;

// BGSObjectInstance::BGSObjectInstance(TESForm*, TBO_InstanceData*)
extern void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(BGSObjectInstance_141052150* self, TESForm_141052150* apObject, TBO_InstanceData_141052150* apInstanceData);

struct BGSObjectInstance_141052150
{
    __forceinline BGSObjectInstance_141052150(TESForm_141052150* apObject, TBO_InstanceData_141052150* apInstanceData) { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, apObject, apInstanceData); }
    TESForm_141052150* pObject;
    TBO_InstanceData_141052150* pInstanceData;
};

struct ZeroInt
{
    __forceinline ZeroInt() : v(0) {}
    int v;
};

struct ZeroPtr
{
    __forceinline ZeroPtr() : p(0) {}
    void* p;
};

struct NiRefObject_141052150
{
    __forceinline NiRefObject_141052150(void** apVtbl) : vftable(NiRefObject_vftable), m_uiRefCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
        vftable = apVtbl;
    }
    void** vftable;                      // 0x00
    unsigned int m_uiRefCount;           // 0x08
};

struct CombatInventoryItem_141052150 : NiRefObject_141052150
{
    __forceinline CombatInventoryItem_141052150() : NiRefObject_141052150(CombatInventoryItem_vftable), kItem(0, 0) {}
    BGSObjectInstance_141052150 kItem;   // 0x10
    float fValue;                        // 0x20
    ZeroInt iSlot;             // 0x24
    ZeroPtr pSource;           // 0x28
    ZeroInt iCount;            // 0x30
    int pad34;
    void* pad38;
    ZeroPtr pTarget;           // 0x40
    void* pad48;
};

struct CombatInventoryItemThrown_141052150 : CombatInventoryItem_141052150
{
    CombatInventoryItemThrown_141052150();
};

CombatInventoryItemThrown_141052150::CombatInventoryItemThrown_141052150()
{
    vftable = CombatInventoryItemThrown_vftable;
}
}   // namespace ns_CombatInventoryItemThrown_ctor_void

// @f4 0x1410521c0
namespace ns_CombatInventoryItemTorch_ctor_CombatInventoryItemTorch {
struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned int u38;
};

struct Source
{
	char pad00[0x38];
	unsigned int u38;
};

void CombatInventoryItem_ctor_CombatInventoryItem(Object* apThis, Source* apOther);
extern void* CombatInventoryItemTorch_vftable[];

Object* CombatInventoryItemTorch_ctor_CombatInventoryItemTorch(Object* apThis, Source* apOther)
{
	CombatInventoryItem_ctor_CombatInventoryItem(apThis, apOther);
	apThis->pVtable = CombatInventoryItemTorch_vftable;
	apThis->u38 = apOther->u38;
	return apThis;
}
}   // namespace ns_CombatInventoryItemTorch_ctor_CombatInventoryItemTorch

// @f4 0x141052200
namespace ns_CombatInventoryItemTorch_ctor_void {
// CombatInventoryItemTorch default constructor (src: RTTI)

extern long NiRefObject_ms_uiObjects;  // live NiRefObject count

class NiRefObject;
class TESObjectREFR;

// Sets up the owner/caster reference pair at the start of a combat inventory item.
void* BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void* a_pair, TESObjectREFR* a_owner, NiRefObject* a_caster) throw();

class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct CombatItemOwner
{
    CombatItemOwner() { BGSObjectInstance_ctor_TESForm_TBO_InstanceData(this, 0, 0); }

    TESObjectREFR* owner;  // 00
    NiRefObject* caster;   // 08
};

struct CombatItemTarget
{
    CombatItemTarget() : count(0), target(0) {}

    unsigned int slot;   // 00
    unsigned int count;  // 04
    void* target;        // 08
};

class CombatInventoryItem : public NiRefObject
{
public:
    CombatInventoryItem() { unk30 = 0; }
    virtual ~CombatInventoryItem();

    CombatItemOwner itemOwner;  // 10
    CombatItemTarget target;    // 20
    unsigned int unk30;         // 30
    unsigned int unk34;         // 34
};

class CombatInventoryItemTorch : public CombatInventoryItem
{
public:
    CombatInventoryItemTorch();
    virtual ~CombatInventoryItemTorch();
};

CombatInventoryItemTorch::CombatInventoryItemTorch()
{
}
}   // namespace ns_CombatInventoryItemTorch_ctor_void

// @f4 0x141052440
namespace ns_CombatInventoryItem_dtor {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x18];
    RefCounted* refCounted;
};

void CombatObjectBase_dtor(Owner* object);

void CombatInventoryItem_dtor(Owner* object)
{
    RefCounted* target = object->refCounted;
    if (target != NULL && _InterlockedDecrement(&target->refCount) == 0)
        delete target;
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatInventoryItem_dtor

// @f4 0x141052470
namespace ns_CombatInventoryItemComposite_dtor {
// CombatInventoryItemComposite_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemComposite_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemComposite_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemComposite_dtor

// @f4 0x1410524a0
namespace ns_CombatInventoryItemGrenade_dtor {
// CombatInventoryItemGrenade_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemGrenade_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemGrenade_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemGrenade_dtor

// @f4 0x1410524d0
namespace ns_CombatInventoryItemMagic_dtor {
// CombatInventoryItemMagic_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMagic_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMagic_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMagic_dtor

// @f4 0x141052500
namespace ns_CombatInventoryItemMelee_dtor {
// CombatInventoryItemMelee_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemMelee_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemMelee_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemMelee_dtor

// @f4 0x141052530
namespace ns_CombatInventoryItemOneHandedBlock_dtor {
// CombatInventoryItemOneHandedBlock_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemOneHandedBlock_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemOneHandedBlock_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_dtor

// @f4 0x141052560
namespace ns_CombatInventoryItemRanged_dtor {
// CombatInventoryItemRanged_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemRanged_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemRanged_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemRanged_dtor

// @f4 0x141052590
namespace ns_CombatInventoryItemShield_dtor {
// CombatInventoryItemShield_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemShield_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemShield_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemShield_dtor

// @f4 0x1410525c0
namespace ns_CombatInventoryItemThrown_dtor {
// CombatInventoryItemThrown_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemThrown_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemThrown_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemThrown_dtor

// @f4 0x1410525f0
namespace ns_CombatInventoryItemTorch_dtor {
// CombatInventoryItemTorch_dtor: a destructor body: drops its reference to the object held at +0x18 (deleting that object when it was
// the last one), then runs the base destructor (CombatObjectBase_dtor).
// src: reasoned (the shape of a smart pointer member's release)

class Shared {
public:
    virtual ~Shared();

    volatile long refCount;  // 08
};

struct Object {
    void CombatObjectBase_dtor();  // the base destructor
    void CombatInventoryItemTorch_dtor();

    uint64_t          unk00;   // 00
    uint64_t          unk08;   // 08
    uint64_t          unk10;   // 10
    Shared* shared;  // 18
};

void Object::CombatInventoryItemTorch_dtor()
{
    Shared* object = shared;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    CombatObjectBase_dtor();
}
}   // namespace ns_CombatInventoryItemTorch_dtor

// @f4 0x141052620
namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemGrenade@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemGrenade> : public AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemGrenade>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemGrenade>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemGrenade>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemGrenade_scalar_deleting_dtor

// @f4 0x141052670
namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemMelee@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemMelee> : public AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemMelee>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemMelee>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemMelee>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemMelee_scalar_deleting_dtor

// @f4 0x1410526c0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemOneHandedBlock@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock> : public AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemOneHandedBlock>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatInventoryItem

// @f4 0x141052710
namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemRanged@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemRanged> : public AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemRanged>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemRanged>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemRanged>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemRanged_scalar_deleting_dtor

// @f4 0x141052760
namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemShield@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemShield> : public AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemShield>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemShield>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemShield>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemShield_scalar_deleting_dtor

// @f4 0x1410527b0
namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemThrown@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemThrown> : public AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemThrown>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemThrown>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemThrown>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemThrown_scalar_deleting_dtor

// @f4 0x141052800
namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatInventoryItemTorch@@@@)
template <>
class AutoRegisterCombatObject<CombatInventoryItemTorch> : public AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatInventoryItemTorch>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatInventoryItemTorch>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatInventoryItemTorch>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatInventoryItemTorch_scalar_deleting_dtor

// @f4 0x141052850
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemGrenade@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemGrenade, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem

// @f4 0x1410528a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemMelee@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemMelee, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_2

// @f4 0x1410528f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemOneHandedBlock@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemOneHandedBlock, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_3

// @f4 0x141052940
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemRanged@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemRanged, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_4

// @f4 0x141052990
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_5 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemShield@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemShield, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_5

// @f4 0x1410529e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_6 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemThrown@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemThrown, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_6

// @f4 0x141052a30
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_7 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatInventoryItemTorch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatInventoryItemTorch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatInventoryItem_7

// @f4 0x141052a80
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem

// @f4 0x141052ad0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_2

// @f4 0x141052b20
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_3

// @f4 0x141052b70
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_4

// @f4 0x141052bc0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_5 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_5

// @f4 0x141052c10
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_6 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_6

// @f4 0x141052c60
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_7 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatInventoryItem_7

// @f4 0x141052cb0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemGrenade@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem

// @f4 0x141052d00
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemMelee@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_2

// @f4 0x141052d50
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemOneHandedBlock@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_3

// @f4 0x141052da0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_4 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemRanged@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_4

// @f4 0x141052df0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_5 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemShield@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_5

// @f4 0x141052e40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_6 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemThrown@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_6

// @f4 0x141052e90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_7 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatInventoryItemTorch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatInventoryItem_7

// @f4 0x141052ee0
namespace ns_CombatObjectT_scalar_deleting_dtor_CombatInventoryItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BGSLoadFormBuffer;

class BGSSaveFormBuffer;

class CombatFormObject;

class CombatObjectSaveLoadManager;

template <class T0, class T1, class T2, class T3> class CombatObjectT;

void CombatObjectBase_dtor(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object);  // CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s destructor

// src: RTTI (slot 0 of CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>'s vtable, .?AV?$CombatObjectT@VCombatFormObject@@VCombatObjectSaveLoadManager@@VBGSSaveFormBuffer@@VBGSLoadFormBuffer@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatObjectT_scalar_deleting_dtor_CombatInventoryItem

// @f4 0x141052f40
namespace ns_CombatFormObject_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: RTTI (slot 0 of CombatFormObject's vtable, .?AVCombatFormObject@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatFormObject* object, unsigned int flags)
{
    CombatObjectBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatFormObject_scalar_deleting_dtor

// @f4 0x141052fa0
namespace ns_CombatInventoryItem_scalar_deleting_dtor {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void*, int*);
void MemoryManager_Deallocate(void*, void*, bool);
void CombatObjectBase_dtor(ManagedObject*);

ManagedObject* CombatInventoryItem_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_CombatInventoryItem_scalar_deleting_dtor

// @f4 0x141053020
namespace ns_CombatInventoryItemComposite_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemComposite_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemComposite_scalar_deleting_dtor

// @f4 0x1410530a0
namespace ns_CombatInventoryItemGrenade_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemGrenade_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemGrenade_scalar_deleting_dtor

// @f4 0x141053120
namespace ns_CombatInventoryItemMagic_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct MagicResource
{
    virtual void Delete(unsigned flags);
    volatile long references;
};

struct CombatInventoryItemMagic
{
    std::aligned_storage<0x18, 8>::type inventoryItem;
    MagicResource* resource;
};

void CombatObjectBase_dtor(CombatInventoryItemMagic* item);

CombatInventoryItemMagic* CombatInventoryItemMagic_scalar_deleting_dtor(CombatInventoryItemMagic* item, unsigned flags)
{
    MagicResource* resource = item->resource;
    if (resource && !_InterlockedDecrement(&resource->references))
        resource->Delete(1);
    CombatObjectBase_dtor(item);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, false);
    }
    return item;
}
}   // namespace ns_CombatInventoryItemMagic_scalar_deleting_dtor

// @f4 0x1410531a0
namespace ns_CombatInventoryItemMelee_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemMelee_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemMelee_scalar_deleting_dtor

// @f4 0x141053220
namespace ns_CombatInventoryItemOneHandedBlock_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemOneHandedBlock_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_scalar_deleting_dtor

// @f4 0x1410532a0
namespace ns_CombatInventoryItemRanged_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemRanged_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemRanged_scalar_deleting_dtor

// @f4 0x141053320
namespace ns_CombatInventoryItemShield_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemShield_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemShield_scalar_deleting_dtor

// @f4 0x1410533a0
namespace ns_CombatInventoryItemThrown_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemThrown_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemThrown_scalar_deleting_dtor

// @f4 0x141053420
namespace ns_CombatInventoryItemTorch_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;

// Reference-counted objects keep their reference count in the
// word after the vtable pointer and are freed through their virtual destructor.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    long refCount;
};

// An object that holds one reference-counted resource.
struct FunctorObject
{
    void* vtable;                // 0x00
    void* owner;                 // 0x08
    void* context;               // 0x10
    RefCountedObject* resource;  // 0x18
};

void CombatObjectBase_dtor(FunctorObject* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Deleting destructor: releases the held resource, runs the destructor body, then frees the object when bit 0 of flags is set.
void* CombatInventoryItemTorch_scalar_deleting_dtor(FunctorObject* object, unsigned int flags)
{
    RefCountedObject* resource = object->resource;
    if (resource)
    {
        if (_InterlockedDecrement(&resource->refCount) == 0)
            delete resource;
    }

    CombatObjectBase_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_CombatInventoryItemTorch_scalar_deleting_dtor

// @f4 0x1410534c0
namespace ns_BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemGrenade;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemGrenade_ctor_void(void* memory);  // CombatInventoryItemGrenade's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemGrenade on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemGrenade, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemGrenade_ctor_void(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Create

// @f4 0x141053510
namespace ns_BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemMelee;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemMelee_ctor_void(void* memory);  // CombatInventoryItemMelee's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemMelee on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemMelee, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemMelee_ctor_void(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Create

// @f4 0x141053560
namespace ns_BSTDerivedCreator_Create_CombatInventoryItem {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemOneHandedBlock;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemOneHandedBlock_ctor_void(void* memory);  // CombatInventoryItemOneHandedBlock's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemOneHandedBlock on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemOneHandedBlock, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemOneHandedBlock_ctor_void(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatInventoryItem

// @f4 0x1410535b0
namespace ns_BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemRanged;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemRanged_ctor_void(void* memory);  // CombatInventoryItemRanged's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemRanged on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemRanged, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemRanged_ctor_void(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Create

// @f4 0x141053600
namespace ns_BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemShield;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemShield_ctor_void(void* memory);  // CombatInventoryItemShield's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemShield on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemShield, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemShield_ctor_void(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Create

// @f4 0x141053650
namespace ns_BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemThrown;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemThrown_ctor_void(void* memory);  // CombatInventoryItemThrown's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemThrown on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemThrown, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatInventoryItemThrown_ctor_void(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Create

// @f4 0x1410536a0
namespace ns_BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatInventoryItemTorch;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatInventoryItemTorch_ctor_void(void* memory);  // CombatInventoryItemTorch's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatInventoryItemTorch on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatInventoryItemTorch, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
    if (memory) {
        return CombatInventoryItemTorch_ctor_void(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Create

// @f4 0x1410536f0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemGrenade_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053710
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemMelee_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053730
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItem {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_Destroy_CombatInventoryItem(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatInventoryItem
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053750
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemRanged_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053770
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemShield_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141053790
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemThrown_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537b0
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Destroy(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_CombatInventoryItemTorch_CombatObjectBase_Destroy
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1410537d0
namespace ns_CombatInventoryItemGrenade_GetClassType {
extern uint32_t CombatInventoryItemGrenade_GetClassType_local_static_guard, CombatInventoryItemGrenade_GetClassType_uiclassType;
extern const char string_904[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemGrenade; caches the registered type ID.
uint32_t CombatInventoryItemGrenade_GetClassType() {
    if (!(CombatInventoryItemGrenade_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemGrenade_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemGrenade_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_904);
    }
    return CombatInventoryItemGrenade_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemGrenade_GetClassType

// @f4 0x141053810
namespace ns_CombatInventoryItemMelee_GetClassType {
extern uint32_t CombatInventoryItemMelee_GetClassType_local_static_guard, CombatInventoryItemMelee_GetClassType_uiclassType;
extern const char string_901[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemMelee; caches the registered type ID.
uint32_t CombatInventoryItemMelee_GetClassType() {
    if (!(CombatInventoryItemMelee_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemMelee_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemMelee_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_901);
    }
    return CombatInventoryItemMelee_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemMelee_GetClassType

// @f4 0x141053850
namespace ns_CombatInventoryItemOneHandedBlock_GetClassType {
extern uint32_t CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard, CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
extern const char string_906[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemOneHandedBlock; caches the registered type ID.
uint32_t CombatInventoryItemOneHandedBlock_GetClassType() {
    if (!(CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemOneHandedBlock_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_906);
    }
    return CombatInventoryItemOneHandedBlock_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemOneHandedBlock_GetClassType

// @f4 0x141053890
namespace ns_CombatInventoryItemRanged_GetClassType {
extern uint32_t CombatInventoryItemRanged_GetClassType_local_static_guard, CombatInventoryItemRanged_GetClassType_uiclassType;
extern const char string_902[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemRanged; caches the registered type ID.
uint32_t CombatInventoryItemRanged_GetClassType() {
    if (!(CombatInventoryItemRanged_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemRanged_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemRanged_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_902);
    }
    return CombatInventoryItemRanged_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemRanged_GetClassType

// @f4 0x1410538d0
namespace ns_CombatInventoryItemShield_GetClassType {
extern uint32_t CombatInventoryItemShield_GetClassType_local_static_guard, CombatInventoryItemShield_GetClassType_uiclassType;
extern const char string_905[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemShield; caches the registered type ID.
uint32_t CombatInventoryItemShield_GetClassType() {
    if (!(CombatInventoryItemShield_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemShield_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemShield_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_905);
    }
    return CombatInventoryItemShield_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemShield_GetClassType

// @f4 0x141053910
namespace ns_CombatInventoryItemThrown_GetClassType {
extern uint32_t CombatInventoryItemThrown_GetClassType_local_static_guard, CombatInventoryItemThrown_GetClassType_uiclassType;
extern const char string_903[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemThrown; caches the registered type ID.
uint32_t CombatInventoryItemThrown_GetClassType() {
    if (!(CombatInventoryItemThrown_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemThrown_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemThrown_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_903);
    }
    return CombatInventoryItemThrown_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemThrown_GetClassType

// @f4 0x141053950
namespace ns_CombatInventoryItemTorch_GetClassType {
extern uint32_t CombatInventoryItemTorch_GetClassType_local_static_guard, CombatInventoryItemTorch_GetClassType_uiclassType;
extern const char string_907[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatInventoryItemTorch; caches the registered type ID.
uint32_t CombatInventoryItemTorch_GetClassType() {
    if (!(CombatInventoryItemTorch_GetClassType_local_static_guard & 1)) {
        CombatInventoryItemTorch_GetClassType_local_static_guard |= 1;
        return CombatInventoryItemTorch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_907);
    }
    return CombatInventoryItemTorch_GetClassType_uiclassType;
}
}   // namespace ns_CombatInventoryItemTorch_GetClassType

// @f4 0x142ab91e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem

// @f4 0x142ab9210
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatInventoryItem {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatInventoryItem()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatInventoryItem

// @f4 0x142ab9220
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem

// @f4 0x142ab9230
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2

// @f4 0x142ab9240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3

// @f4 0x142ab9250
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4

// @f4 0x142ab9260
namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem();

void init_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem

// @f4 0x142ab9270
namespace ns_init_DEG_15_CombatInventoryItem {
extern float DEG_1_CombatInventoryItem;
extern float DEG_15_CombatInventoryItem;

// Derives one global setting from another at startup.
void init_DEG_15_CombatInventoryItem()
{
    DEG_15_CombatInventoryItem = DEG_1_CombatInventoryItem * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatInventoryItem

// @f4 0x142ab9290
namespace ns_init_DEG_1_CombatInventoryItem {
extern float DEG_TO_RAD_CombatInventoryItem;
extern float DEG_1_CombatInventoryItem;

void init_DEG_1_CombatInventoryItem()
{
    DEG_1_CombatInventoryItem = DEG_TO_RAD_CombatInventoryItem;
}
}   // namespace ns_init_DEG_1_CombatInventoryItem

// @f4 0x142ab92b0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatInventoryItem {
extern unsigned char EmptyIdentifierSC_CombatInventoryItem[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatInventoryItem()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatInventoryItem, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatInventoryItem

// @f4 0x142ab92c0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatInventoryItem {
extern float fHk2BSScaleSC_CombatInventoryItem;
extern float fBS2HkScaleSC_CombatInventoryItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatInventoryItem()
{
    fBS2HkScaleSC_CombatInventoryItem = 1.0f / fHk2BSScaleSC_CombatInventoryItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatInventoryItem

// @f4 0x142ab92e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatInventoryItem {
extern float DEG_15_CombatInventoryItem;
extern float fMaxAngleToConsiderForwardC_CombatInventoryItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatInventoryItem()
{
    fMaxAngleToConsiderForwardC_CombatInventoryItem = DEG_15_CombatInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatInventoryItem

// @f4 0x142ab9300
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem {
extern float DEG_15_CombatInventoryItem;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem = DEG_15_CombatInventoryItem;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatInventoryItem

// @f4 0x142ab9320
namespace ns_init_Movement_Constants_fSmallAngleS_CombatInventoryItem {
extern float DEG_1_CombatInventoryItem;
extern float fSmallAngleS_CombatInventoryItem;

void init_Movement_Constants_fSmallAngleS_CombatInventoryItem()
{
    fSmallAngleS_CombatInventoryItem = DEG_1_CombatInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatInventoryItem

// @f4 0x142ab9340
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatInventoryItem {
extern float DEG_1_CombatInventoryItem;
extern float fSmallAngleSpeedS_CombatInventoryItem;

void init_Movement_Constants_fSmallAngleSpeedS_CombatInventoryItem()
{
    fSmallAngleSpeedS_CombatInventoryItem = DEG_1_CombatInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatInventoryItem

// @f4 0x142ab9360
namespace ns_init_registerCombatInventoryItemGrenade {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemGrenade;
void AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemGrenade();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemGrenade()
{
    AutoRegisterCombatObject_CombatInventoryItemGrenade_ctor(&registerCombatInventoryItemGrenade);
    return atexit_atonexit(atexit_registerCombatInventoryItemGrenade);
}
}   // namespace ns_init_registerCombatInventoryItemGrenade

// @f4 0x142ab9380
namespace ns_init_registerCombatInventoryItemMelee {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemMelee;
void AutoRegisterCombatObject_CombatInventoryItemMelee_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemMelee();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemMelee()
{
    AutoRegisterCombatObject_CombatInventoryItemMelee_ctor(&registerCombatInventoryItemMelee);
    return atexit_atonexit(atexit_registerCombatInventoryItemMelee);
}
}   // namespace ns_init_registerCombatInventoryItemMelee

// @f4 0x142ab93a0
namespace ns_init_registerCombatInventoryItemOneHandedBlock {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemOneHandedBlock;
void AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemOneHandedBlock();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemOneHandedBlock()
{
    AutoRegisterCombatObject_CombatInventoryItemOneHandedBlock_ctor(&registerCombatInventoryItemOneHandedBlock);
    return atexit_atonexit(atexit_registerCombatInventoryItemOneHandedBlock);
}
}   // namespace ns_init_registerCombatInventoryItemOneHandedBlock

// @f4 0x142ab93c0
namespace ns_init_registerCombatInventoryItemRanged {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemRanged;
void AutoRegisterCombatObject_CombatInventoryItemRanged_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemRanged();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemRanged()
{
    AutoRegisterCombatObject_CombatInventoryItemRanged_ctor(&registerCombatInventoryItemRanged);
    return atexit_atonexit(atexit_registerCombatInventoryItemRanged);
}
}   // namespace ns_init_registerCombatInventoryItemRanged

// @f4 0x142ab93e0
namespace ns_init_registerCombatInventoryItemShield {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemShield;
void AutoRegisterCombatObject_CombatInventoryItemShield_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemShield();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemShield()
{
    AutoRegisterCombatObject_CombatInventoryItemShield_ctor(&registerCombatInventoryItemShield);
    return atexit_atonexit(atexit_registerCombatInventoryItemShield);
}
}   // namespace ns_init_registerCombatInventoryItemShield

// @f4 0x142ab9400
namespace ns_init_registerCombatInventoryItemThrown {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemThrown;
void AutoRegisterCombatObject_CombatInventoryItemThrown_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemThrown();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemThrown()
{
    AutoRegisterCombatObject_CombatInventoryItemThrown_ctor(&registerCombatInventoryItemThrown);
    return atexit_atonexit(atexit_registerCombatInventoryItemThrown);
}
}   // namespace ns_init_registerCombatInventoryItemThrown

// @f4 0x142ab9420
namespace ns_init_registerCombatInventoryItemTorch {
struct GlobalObject;
extern GlobalObject registerCombatInventoryItemTorch;
void AutoRegisterCombatObject_CombatInventoryItemTorch_ctor(GlobalObject* object);
void atexit_registerCombatInventoryItemTorch();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatInventoryItemTorch()
{
    AutoRegisterCombatObject_CombatInventoryItemTorch_ctor(&registerCombatInventoryItemTorch);
    return atexit_atonexit(atexit_registerCombatInventoryItemTorch);
}
}   // namespace ns_init_registerCombatInventoryItemTorch

// @f4 0x142ab9440
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatInventoryItem {
extern float fBS2HkScaleSC_CombatInventoryItem;
extern float vBS2HkScaleSC_CombatInventoryItem;
extern float vBS2HkScaleSC_m128_f32_1_CombatInventoryItem;
extern float vBS2HkScaleSC_m128_f32_2_CombatInventoryItem;

void init_bhkConvert_vBS2HkScaleSC_CombatInventoryItem()
{
	vBS2HkScaleSC_CombatInventoryItem = fBS2HkScaleSC_CombatInventoryItem;
	vBS2HkScaleSC_m128_f32_1_CombatInventoryItem = fBS2HkScaleSC_CombatInventoryItem;
	vBS2HkScaleSC_m128_f32_2_CombatInventoryItem = fBS2HkScaleSC_CombatInventoryItem;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatInventoryItem

// @f4 0x142ab9470
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatInventoryItem {
extern float fHk2BSScaleSC_CombatInventoryItem;
extern float vHk2BSScaleSC_CombatInventoryItem;
extern float vHk2BSScaleSC_m128_f32_1_CombatInventoryItem;
extern float vHk2BSScaleSC_m128_f32_2_CombatInventoryItem;

void init_bhkConvert_vHk2BSScaleSC_CombatInventoryItem()
{
	vHk2BSScaleSC_CombatInventoryItem = fHk2BSScaleSC_CombatInventoryItem;
	vHk2BSScaleSC_m128_f32_1_CombatInventoryItem = fHk2BSScaleSC_CombatInventoryItem;
	vHk2BSScaleSC_m128_f32_2_CombatInventoryItem = fHk2BSScaleSC_CombatInventoryItem;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatInventoryItem

// @f4 0x142bea5b0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatInventoryItem

// @f4 0x142bea610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem

// @f4 0x142bea620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_2

// @f4 0x142bea630
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_3

// @f4 0x142bea640
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatInventoryItem_4

// @f4 0x142bea650
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_CombatInventoryItem;
void BSTScatterTableBase_dtor_BGSAttachTechniques_2(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem() { BSTScatterTableBase_dtor_BGSAttachTechniques_2(&AttachTechniqueM_at_8_CombatInventoryItem); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_CombatInventoryItem

// @f4 0x142bea660
namespace ns_atexit_registerCombatInventoryItemGrenade {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemGrenade;

void atexit_registerCombatInventoryItemGrenade()
{
    registerCombatInventoryItemGrenade = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemGrenade

// @f4 0x142bea670
namespace ns_atexit_registerCombatInventoryItemMelee {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemMelee;

void atexit_registerCombatInventoryItemMelee()
{
    registerCombatInventoryItemMelee = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemMelee

// @f4 0x142bea680
namespace ns_atexit_registerCombatInventoryItemOneHandedBlock {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemOneHandedBlock;

void atexit_registerCombatInventoryItemOneHandedBlock()
{
    registerCombatInventoryItemOneHandedBlock = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemOneHandedBlock

// @f4 0x142bea690
namespace ns_atexit_registerCombatInventoryItemRanged {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemRanged;

void atexit_registerCombatInventoryItemRanged()
{
    registerCombatInventoryItemRanged = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemRanged

// @f4 0x142bea6a0
namespace ns_atexit_registerCombatInventoryItemShield {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemShield;

void atexit_registerCombatInventoryItemShield()
{
    registerCombatInventoryItemShield = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemShield

// @f4 0x142bea6b0
namespace ns_atexit_registerCombatInventoryItemThrown {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemThrown;

void atexit_registerCombatInventoryItemThrown()
{
    registerCombatInventoryItemThrown = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemThrown

// @f4 0x142bea6c0
namespace ns_atexit_registerCombatInventoryItemTorch {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatInventoryItemTorch;

void atexit_registerCombatInventoryItemTorch()
{
    registerCombatInventoryItemTorch = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatInventoryItemTorch
