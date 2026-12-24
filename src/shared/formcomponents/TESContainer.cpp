// Functions of shared/formcomponents/TESContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"
#include <atomic>
#include <ctype.h>
#include <string.h>

// @f4 0x14014e1a0
namespace ns_TESContainer_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESContainer_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESContainer_lambda_3763db3e_ctor

// @f4 0x14014e1c0
namespace ns_TESContainer_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESContainer_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESContainer_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESContainer_lambda_3763db3e_operator_call

// @f4 0x14014e200
namespace ns_TESContainer_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESContainer_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESContainer_lambda_3917b636_ctor

// @f4 0x14014e210
namespace ns_TESContainer_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESContainer_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESContainer_lambda_3917b636_operator_call

// @f4 0x14014e260
namespace ns_TESContainer_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESContainer_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESContainer_lambda_4b841932_operator_call

// @f4 0x14014e2b0
namespace ns_ContainerObject_dtor {
struct MemoryManager;
struct OwnedRecord;

struct RecordHolder
{
    void* owner;
    void* context;
    OwnedRecord* record;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void ContainerItemExtra_dtor(OwnedRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void ContainerObject_dtor(RecordHolder* holder)
{
    OwnedRecord* record = holder->record;
    if (record)
    {
        ContainerItemExtra_dtor(record);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
    }
}
}   // namespace ns_ContainerObject_dtor

// @f4 0x14014e310
namespace ns_ContainerObject_InitItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t ContainerItemExtra_InitItem(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_6c)(uint64_t);

extern unsigned char TESBoundObject_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void ContainerObject_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value101;
    const uint64_t callResult291 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult291);
    const uint32_t value471 = outputValue1;
    const uint64_t callResult511 = TESForm_GetFormByNumericID(value471);
    const uint64_t callResult831 = RTDynamicCast(callResult511, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESBoundObject_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult831;
    if (!(callResult831 != 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2);
            (*reinterpret_cast<const MemberCallback_6c*>(value1021 + 0x1c8))(arg2);
        }
    }
    const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1141 == 0)) {
        ContainerItemExtra_InitItem(value1141, arg2);
    }
}
}   // namespace ns_ContainerObject_InitItem

// @f4 0x14014e3b0
namespace ns_ContainerObject_Compare {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned char ContainerItemExtra_IsDefault(unsigned __int64);
unsigned char ContainerItemExtra_Compare(unsigned __int64, unsigned __int64);

unsigned char ContainerObject_Compare(Object* apThis, Arg1* apArg1)
{
	if (!apArg1)
	{
	return 1;
	}
	if (apThis->u0 != apArg1->u0)
	{
	return 1;
	}
	if (apThis->u8 != apArg1->u8)
	{
	return 1;
	}
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned char r0 = ContainerItemExtra_IsDefault(v0);
	if (!(unsigned char)r0)
	{
	if (!apArg1->u10)
	{
	return 1;
	}
	}
	}
	if (!apThis->u10)
	{
	unsigned __int64 v1 = apArg1->u10;
	if (v1)
	{
	unsigned char r1 = ContainerItemExtra_IsDefault(v1);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	}
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	unsigned __int64 v3 = apArg1->u10;
	if (v3)
	{
	unsigned char r2 = ContainerItemExtra_Compare(v2, v3);
	if ((unsigned char)r2)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_ContainerObject_Compare

// @f4 0x14014e520
namespace ns_TESContainer_ctor {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* TESContainer_vftable[];

Object* TESContainer_ctor(Object* apThis)
{
	apThis->pVtable = TESContainer_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_TESContainer_ctor

// @f4 0x14014e540
namespace ns_TESContainer_dtor {
// TESContainer destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct TESContainer;

void TESContainer_FreeObjectList(TESContainer* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct TESContainer : BaseFormComponent
{
    ~TESContainer();
};

TESContainer::~TESContainer()
{
    TESContainer_FreeObjectList(this);
}
}   // namespace ns_TESContainer_dtor

// @f4 0x14014e570
namespace ns_TESContainer_InitializeDataComponent {
// Does nothing (an empty override or callback).
void TESContainer_InitializeDataComponent()
{
}
}   // namespace ns_TESContainer_InitializeDataComponent

// @f4 0x14014e580
namespace ns_TESContainer_ClearDataComponent {
// src: PC_PDB_2019 0x14014e580
class TESContainer : public BaseFormComponent
{
public:
    virtual void ClearDataComponent() override;
    void FreeObjectList();
};

// src: PC_PDB_2019 0x14014e580
void TESContainer::ClearDataComponent()
{
    FreeObjectList();
}
}   // namespace ns_TESContainer_ClearDataComponent

// @f4 0x14014e700
namespace ns_TESContainer_InitComponent {
// TESContainer::InitComponent  // src: PDB 1.10.155

extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS;   // dynamic-initialization guard
extern "C" unsigned char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern "C" unsigned MemoryManager_Instance_uiinitFence;                 // MemoryManager initFence

extern "C" void ContainerObject_InitItem(void* object, void* owner);                  // ContainerObject::InitItem  // src: PDB 1.10.155
extern "C" void ContainerItemExtra_dtor(void* extra);                                // ContainerItemExtra destructor  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* fence);                  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* object, int zero);       // MemoryManager::Deallocate  // src: PDB 1.10.155

struct ContainerObject {       // src: PDB 1.10.155
    void* vtable;
    void* pObj;                 // 0x8
    void* pItemExtra;           // 0x10
};

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

struct __declspec(align(8)) TESContainer { // src: PDB 1.10.155
    void* vtable;
    ContainerObject** pContainerObjectsA;  // 0x8
    unsigned int uiNumContainerObjects;    // 0x10
    void InitComponent(void* apOwner);     // TESContainer::InitComponent  // src: PDB 1.10.155
};

void TESContainer::InitComponent(void* apOwner)
{
    AllocationTagScope scope(98);

    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* item = pContainerObjectsA[i];
        if (item != nullptr)
        {
            ContainerObject_InitItem(item, apOwner);
            if (item->pObj != nullptr)
                continue;
        }

        unsigned int slot = i;
        if (i < uiNumContainerObjects - 1)
        {
            do
            {
                unsigned int next = slot + 1;
                pContainerObjectsA[slot] = pContainerObjectsA[next];
                slot = next;
            } while (slot < uiNumContainerObjects - 1);
        }
        --uiNumContainerObjects;
        --i;

        if (item != nullptr)
        {
            void* extra = item->pItemExtra;
            if (extra != nullptr)
            {
                ContainerItemExtra_dtor(extra);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, extra, 0);
            }
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, item, 0);
        }
    }

    if (uiNumContainerObjects == 0)
    {
        ContainerObject** objects = pContainerObjectsA;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, objects, 0);
    }

    etMemContextS = scope.saved;
}
}   // namespace ns_TESContainer_InitComponent

// @f4 0x14014ee70
namespace ns_TESContainer_RemoveContainerObject {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = saved; }

    int32_t saved;
};

class ContainerItemExtra;
void ContainerItemExtra_dtor(ContainerItemExtra* extra);

struct ContainerObject {
    int i_count;
    void* pObj;
    ContainerItemExtra* pItemExtra;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    void RemoveContainerObject(ContainerObject* apCObj);
};

// src: PC_PDB_2019 0x14014ee70
void TESContainer::RemoveContainerObject(ContainerObject* apCObj)
{
    MemoryContextScope scope(0x62);
    if (apCObj) {
        for (unsigned int i = 0; i < uiNumContainerObjects; i++) {
            if (pContainerObjectsA[i] == apCObj) {
                for (; i < uiNumContainerObjects - 1; i++) {
                    pContainerObjectsA[i] = pContainerObjectsA[i + 1];
                }
                unsigned int c = uiNumContainerObjects;
                uiNumContainerObjects = c - 1;
                i = c;
            }
        }
        ContainerItemExtra* extra = apCObj->pItemExtra;
        if (extra) {
            ContainerItemExtra_dtor(extra);
            GetMemoryManager().Deallocate(extra, false);
        }
        GetMemoryManager().Deallocate(apCObj, false);
    }
    scope.Restore();
}
}   // namespace ns_TESContainer_RemoveContainerObject

// @f4 0x14014eff0
namespace ns_TESContainer_HasObject_TESObject {
struct Entry
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

struct Wrapper
{
    uint8_t unknown000[0x8];
    Entry* entry;
};

struct Object
{
    uint8_t unknown000[0x8];
    Wrapper** wrappers;
    uint32_t count;
};

bool TESContainer_HasObject_TESObject(Object* object, Entry* target)
{
    if (target != 0)
    {
        uint32_t count = object->count;
        uint32_t wanted = target->unknown014;
        bool found = false;
        for (uint32_t index = 0; index < count; ++index)
        {
            Wrapper* wrapper = object->wrappers[index];
            if (wrapper->entry->unknown014 == wanted)
            {
                found = true;
                index = count;
            }
        }
        return found;
    }
    return false;
}
}   // namespace ns_TESContainer_HasObject_TESObject

// @f4 0x14014f040
namespace ns_TESContainer_HasObject_uint {
struct KeyedEntry {
    uint8_t unk00[0x08];
    void* data;
};

struct KeyedList {
    uint8_t unk00[0x08];
    void** items;
    uint32_t count;
};

struct DataWithKey {
    uint8_t unk00[0x14];
    uint32_t key;
};

bool TESContainer_HasObject_uint(KeyedList* list, uint32_t key)
{
    bool found = false;
    uint32_t i = 0;
    if (list->count != 0) {
        do {
            KeyedEntry* entry = (KeyedEntry*)list->items[i];
            DataWithKey* data = (DataWithKey*)entry->data;
            if (data->key == key) {
                found = true;
                i = list->count;
            }
            ++i;
        } while (i < list->count);
    }
    return found;
}
}   // namespace ns_TESContainer_HasObject_uint

// @f4 0x14014f090
namespace ns_TESContainer_GetContainerWeight {
struct TESForm {
    bool IsDeleted() const { return ((flags >> 5) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
};

float TESWeightForm_GetFormWeight(TESForm* form, void* unused);

struct CountedForm {
    int32_t count;
    uint32_t unk04;
    TESForm* form;
};

struct CountedFormList {
    uint64_t unk00;
    CountedForm** data;
    uint32_t size;
};

// The total weight of the list: each live form's value times its absolute count.
float TESContainer_GetContainerWeight(CountedFormList* list) {
    float total = 0.0f;
    for (uint32_t i = 0; i < list->size; ++i) {
        CountedForm* entry = list->data[i];
        if (!entry->form->IsDeleted()) {
            total += TESWeightForm_GetFormWeight(entry->form, 0) * static_cast<float>(abs(entry->count));
        }
    }
    return total;
}
}   // namespace ns_TESContainer_GetContainerWeight

// @f4 0x14014f110
namespace ns_TESContainer_GetObjectCount {
struct ItemForm;

struct ItemCount
{
    int32_t count;
    const ItemForm* form;
};

struct ItemCounts
{
    void* allocator;
    ItemCount** entries;
    uint32_t count;

    int32_t TESContainer_GetObjectCount(const ItemForm* form) const;
};

int32_t ItemCounts::TESContainer_GetObjectCount(const ItemForm* form) const
{
    const uint32_t size = count;
    int32_t total = 0;
    if (size)
    {
        ItemCount* const* entry = entries;
        size_t remaining = size;
        do
        {
            const ItemCount* item = *entry;
            if (item && item->form == form)
            {
                total += item->count;
            }
            ++entry;
        } while (--remaining);
    }
    return total;
}
}   // namespace ns_TESContainer_GetObjectCount

// @f4 0x14014f150
namespace ns_TESContainer_Compare {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
    uint8_t unk1B[0x2cf - 0x1b];
    int8_t sortPriority;  // 2CF
};

struct InventoryEntry
{
    void* unk00;
    TESForm* object;  // 08
};

struct InventorySorter
{
    int8_t TESContainer_Compare(const InventoryEntry* a, const InventoryEntry* b) const;
};

// Orders two inventory entries: armour, then weapons and ammunition, then the rest by form type.
int8_t InventorySorter::TESContainer_Compare(const InventoryEntry* a, const InventoryEntry* b) const
{
    if (!a || !b)
        return 0;
    int8_t result = 1;
    uint8_t firstType = a->object->formType;
    uint8_t secondType = b->object->formType;
    switch (firstType)
    {
    default:
        if (secondType == 0x1d || secondType == 0x2b || secondType == 0x2c || secondType > firstType)
            result = -1;
        else if (secondType == firstType)
            result = 0;
        break;
    case 0x1d:
        if (secondType == 0x2b || secondType == 0x2c)
            result = -1;
        break;
    case 0x2b:
        switch (secondType)
        {
        case 0x2b:
            {
                int firstPriority = a->object->sortPriority;
                int secondPriority = b->object->sortPriority;
                if (secondPriority > firstPriority)
                    result = -1;
                else if (secondPriority == firstPriority)
                    result = 0;
            }
            break;
        case 0x2c:
            result = -1;
            break;
        }
        break;
    }
    return result;
}
}   // namespace ns_TESContainer_Compare

// @f4 0x14014f1f0
namespace ns_TESContainer_ContainerCanHoldType {
// True for the value kinds 26, 29, 30, 33, 34, 35, 43, 44, 47, 48, 50, 54, 56 and 143. Real name and enum unknown.

bool TESContainer_ContainerCanHoldType(int32_t kind)
{
    switch (kind) {
    case 26:
    case 29:
    case 30:
    case 33:
    case 34:
    case 35:
    case 43:
    case 44:
    case 47:
    case 48:
    case 50:
    case 54:
    case 56:
    case 143:
        return true;
    default:
        return false;
    }
}
}   // namespace ns_TESContainer_ContainerCanHoldType

// @f4 0x14014f2a0
namespace ns_TESContainer_ContainerCanHoldForm {
class BaseFormComponent { public: virtual ~BaseFormComponent(); };
class TESFileArray;
struct TESFileContainer { const TESFileArray* files; };
enum ENUM_FORM_ID { kLIGH = 34, kPROJ = 51 };
class TESObjectREFR;
class TESForm : public BaseFormComponent {
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
    const TESObjectREFR* AsReference() const {
        // The const reference query in TESForm's primary virtual table.
        typedef const TESObjectREFR* (*AsReferenceFn)(const TESForm*);
        enum { kAsReferenceSlot = 0x32 };
        return (*reinterpret_cast<const AsReferenceFn* const*>(this))[kAsReferenceSlot](this);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
class TESObject : public TESForm {};
namespace BGSMod { namespace Template {
class Item;
class Items : public BaseFormComponent { BSTArray<Item*> items; };
} }
class BGSTransform;
class BGSPreviewTransform : public BaseFormComponent { BGSTransform* transform; };
class BGSSoundTagComponent : public BaseFormComponent {};
struct BOUND_DATA {
    int16_t boundMin[3];
    int16_t boundMax[3];
};
class TESBoundObject : public TESObject {
    BOUND_DATA boundData;
    BGSMod::Template::Items templateItems;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTag;
};
class TESBoundAnimObject : public TESBoundObject {};

class BSFixedString { const char* data; };
class BGSLocalizedString { BSFixedString string; };
class TESFullName : public BaseFormComponent { BGSLocalizedString fullName; };
namespace BSResource { struct ID; }
class TESModel : public BaseFormComponent {
    BSFixedString model;
    BSResource::ID* textures;
    BSResource::ID* materials;
    uint32_t* addons;
    uint8_t textureCount, alternateTextureCount, addonCount, materialCount;
    uint8_t flags;
};
class BGSMaterialSwap;
class BGSModelMaterialSwap : public TESModel {
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;
};
class TESTexture : public BaseFormComponent { BSFixedString textureName; };
class TESIcon : public TESTexture {};
class BGSMessageIcon : public BaseFormComponent { TESIcon icon; };
class TESWeightForm : public BaseFormComponent { float weight; };
class TESValueForm : public BaseFormComponent { int value; };
class BGSPreloadable : public BaseFormComponent {};
struct DestructibleObjectData;
class BGSDestructibleObjectForm : public BaseFormComponent { DestructibleObjectData* data; };
class BGSEquipSlot;
class BGSEquipType : public BaseFormComponent { BGSEquipSlot* equipSlot; };
template <class K, class V> struct BSTTuple { K first; V second; };
namespace BGSTypedFormValuePair { union SharedVal { uint32_t integer; float real; }; }
class BGSPropertySheet : public BaseFormComponent {
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* properties;
};
class BGSOpenCloseForm : public BaseFormComponent {};
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

struct OBJ_LIGH {
    enum { kCanCarry = 1 << 1 };
    int32_t time;
    uint32_t radius, color, flags;
};
class TESObjectLIGH : public TESBoundAnimObject, public BGSModelMaterialSwap, public TESIcon,
    public BGSMessageIcon, public TESWeightForm, public TESValueForm, public BGSDestructibleObjectForm,
    public BGSEquipType, public BGSPropertySheet, public BGSOpenCloseForm, public BGSKeywordForm {
public:
    OBJ_LIGH data;
};
struct BGSProjectileData {
    enum { kCanBePickedUp = 1 << 6 };
    uint32_t flags;
};
class BGSProjectile : public TESBoundObject, public TESFullName, public TESModel,
    public BGSPreloadable, public BGSDestructibleObjectForm {
public:
    BGSProjectileData Data;
};

class BSHandleRefObject : public NiRefObject {};
template <class Event> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { protected: virtual ~IAnimationGraphManagerHolder(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class TESObjectCELL;
struct NiPoint3A { __m128 value; };
struct OBJ_REFR { NiPoint3A angle, location; TESBoundObject* objectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
    TESObjectCELL* pParentCell;
public:
    OBJ_REFR data;
};

class TESContainer {
public:
    static bool ContainerCanHoldForm(const TESForm* form);
    static bool ContainerCanHoldType(ENUM_FORM_ID type);
};

// src: PC_PDB_2019 0x14014f2a0
bool TESContainer::ContainerCanHoldForm(const TESForm* form)
{
    bool canHold = false;
    if (form) {
        if (const TESObjectREFR* reference = form->AsReference())
            canHold = ContainerCanHoldForm(reference->data.objectReference);
        else if (form->GetFormType() == kLIGH)
            canHold = (static_cast<const TESObjectLIGH*>(form)->data.flags & OBJ_LIGH::kCanCarry) != 0;
        else if (form->GetFormType() == kPROJ)
            canHold = (static_cast<const BGSProjectile*>(form)->Data.flags & BGSProjectileData::kCanBePickedUp) != 0;
        else
            canHold = ContainerCanHoldType(form->GetFormType());
    }
    return canHold;
}
}   // namespace ns_TESContainer_ContainerCanHoldForm

// @f4 0x14014f320
namespace ns_TESContainer_IsGold {
// An object with its kind at +0x14.  src: reasoned name
struct Object {
    char unknown000[0x14];
    uint32_t kind;
};

// True for an object of kind 15.
bool TESContainer_IsGold(const Object* object)
{
    return object && object->kind == 15;
}
}   // namespace ns_TESContainer_IsGold

// @f4 0x14014f340
namespace ns_TESContainer_GetFilteredObjects {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESBoundObject;
class ContainerItemExtra;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x14014f340 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// One entry of a container.  src: PC_PDB_2019 ContainerObject
class ContainerObject {
public:
    int32_t i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 TESContainer
class TESContainer : public BaseFormComponent {
public:
    void GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const;

    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// src: PC_PDB_2019 0x14014f340
void TESContainer::GetFilteredObjects(BSScrapArray<ContainerObject*>& arDestArray) const
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        for (uint32_t j = 0; i < arDestArray.size; ++j) {
            if (pContainerObjectsA[i]->pObj == arDestArray[j]->pObj) {
                j = arDestArray.size;
            }
        }
        arDestArray.Add(pContainerObjectsA[i]);
    }
}
}   // namespace ns_TESContainer_GetFilteredObjects

// @f4 0x14014f520
namespace ns_TESContainer_lambda_3be4ff46_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESContainer_lambda_3be4ff46_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESContainer_lambda_3be4ff46_operator_call

// @f4 0x14014f5a0
namespace ns_TESContainer_lambda_de910118_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESContainer_lambda_de910118_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESContainer_lambda_de910118_operator_call

// @f4 0x14014f630
namespace ns_TESContainer_lambda_84d1e04d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool TESContainer_lambda_84d1e04d_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESContainer_lambda_84d1e04d_operator_call

// @f4 0x14014f650
namespace ns_TESContainer_lambda_84d1e04d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESContainer_lambda_84d1e04d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESContainer_lambda_84d1e04d_helper_func_cdecl

// @f4 0x14014f6a0
namespace ns_TESContainer_lambda_dd1f5248_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESContainer_lambda_dd1f5248_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESContainer_lambda_dd1f5248_operator_call

// @f4 0x14014f6f0
namespace ns_TESContainer_lambda_dd1f5248_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESContainer_lambda_dd1f5248_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESContainer_lambda_dd1f5248_helper_func_cdecl

// @f4 0x14014f7b0
namespace ns_ContainerItemExtra_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void ContainerItemExtra_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ContainerItemExtra_scalar_deleting_dtor(void* object, uint32_t flags)
{
    ContainerItemExtra_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ContainerItemExtra_scalar_deleting_dtor

// @f4 0x14014f810
namespace ns_ContainerObject_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* ContainerItemExtra_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* ContainerObject_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    void* value5 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        ContainerItemExtra_dtor(apArg1->m10, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        value5 = value;
    }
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
}   // namespace ns_ContainerObject_scalar_deleting_dtor

// @f4 0x14014f8b0
namespace ns_TESContainer_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char TESContainer_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void TESContainer_FreeObjectList(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct TESContainer_scalar_deleting_dtor {
    void* vptr;

    TESContainer_scalar_deleting_dtor(int flag);
};

TESContainer_scalar_deleting_dtor::TESContainer_scalar_deleting_dtor(int flag)
{
    vptr = TESContainer_vftable;
    TESContainer_FreeObjectList(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_TESContainer_scalar_deleting_dtor

// @f4 0x14014f920
namespace ns_BSTArray_ContainerObject_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_ContainerObject_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_ContainerObject_BSScrapArrayAllocator_Add

// @f4 0x14014f980
namespace ns_BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_ContainerObject_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14014f9e0
namespace ns_TESContainer_GetFormComponentType {
class TESContainer;

unsigned int TESContainer_GetFormComponentType(const TESContainer*)
{
    return 0x544e4343u;
}
}   // namespace ns_TESContainer_GetFormComponentType

// @f4 0x14014f9f0
namespace ns_BGSProjectile_IsFlagSet {
// src: REASONED tests whether any selected bits of the field are set.
bool DwordAtC0HasMaskBits(const uint32_t* fields, uint32_t mask) {
    return (fields[48] & mask) != 0;
}
}   // namespace ns_BGSProjectile_IsFlagSet

// @f4 0x1429abbf0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer

// @f4 0x1429abc20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESContainer {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESContainer(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESContainer

// @f4 0x1429abc30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer

// @f4 0x1429abc40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer

// @f4 0x1429abc50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer

// @f4 0x1429abc60
namespace ns_init_ClipboardContainer {
void atexit_ClipboardContainer();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ClipboardContainer is statically initialised with the TESContainer vtable)
// Registers the exit-time destructor of that TESContainer object.
int RegisterExitDestructor_TESContainer()
{
    return atexit_atonexit(atexit_ClipboardContainer);
}
}   // namespace ns_init_ClipboardContainer

// @f4 0x1429abc70
namespace ns_init_DEG_15_TESContainer {
extern float DEG_1_TESContainer;
extern float DEG_15_TESContainer;

// Derives one global setting from another at startup.
void init_DEG_15_TESContainer()
{
    DEG_15_TESContainer = DEG_1_TESContainer * 15.0f;
}
}   // namespace ns_init_DEG_15_TESContainer

// @f4 0x1429abc90
namespace ns_init_DEG_1_TESContainer {
extern float DEG_TO_RAD_TESContainer;
extern float DEG_1_TESContainer;

void init_DEG_1_TESContainer()
{
    DEG_1_TESContainer = DEG_TO_RAD_TESContainer;
}
}   // namespace ns_init_DEG_1_TESContainer

// @f4 0x1429abcb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer {
extern unsigned char EmptyIdentifierSC_TESContainer[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESContainer, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer

// @f4 0x1429abcc0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESContainer {
extern float fHk2BSScaleSC_TESContainer;
extern float fBS2HkScaleSC_TESContainer;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESContainer()
{
    fBS2HkScaleSC_TESContainer = 1.0f / fHk2BSScaleSC_TESContainer;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESContainer

// @f4 0x1429abce0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer {
extern float DEG_15_TESContainer;
extern float fMaxAngleToConsiderForwardC_TESContainer;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer()
{
    fMaxAngleToConsiderForwardC_TESContainer = DEG_15_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer

// @f4 0x1429abd00
namespace ns_init_Movement_Constants_fSmallAngleS_TESContainer {
extern float DEG_1_TESContainer;
extern float fSmallAngleS_TESContainer;

void init_Movement_Constants_fSmallAngleS_TESContainer()
{
    fSmallAngleS_TESContainer = DEG_1_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESContainer

// @f4 0x1429abd20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESContainer {
extern float DEG_1_TESContainer;
extern float fSmallAngleSpeedS_TESContainer;

void init_Movement_Constants_fSmallAngleSpeedS_TESContainer()
{
    fSmallAngleSpeedS_TESContainer = DEG_1_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESContainer

// @f4 0x1429abd40
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESContainer {
extern "C" float fBS2HkScaleSC_TESContainer;
extern "C" float vBS2HkScaleSC_TESContainer;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESContainer;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESContainer;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESContainer()
{
    float v = fBS2HkScaleSC_TESContainer;
    vBS2HkScaleSC_TESContainer = v;
    vBS2HkScaleSC_m128_f32_1_TESContainer = v;
    vBS2HkScaleSC_m128_f32_2_TESContainer = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESContainer

// @f4 0x1429abd70
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESContainer {
struct Vector3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC_TESContainer;
extern Vector3 vHk2BSScaleSC_TESContainer;

void init_bhkConvert_vHk2BSScaleSC_TESContainer()
{
    const float component = fHk2BSScaleSC_TESContainer;
    vHk2BSScaleSC_TESContainer.x = component;
    vHk2BSScaleSC_TESContainer.y = component;
    vHk2BSScaleSC_TESContainer.z = component;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESContainer

// @f4 0x142b57ab0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer

// @f4 0x142b57b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESContainer

// @f4 0x142b57b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESContainer

// @f4 0x142b57b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESContainer

// @f4 0x142b57b40
namespace ns_atexit_ClipboardContainer {
extern void* ClipboardContainer;
extern void* TESContainer_vftable[];
extern void* BaseFormComponent_vftable[];
void TESContainer_FreeObjectList(void* apThis);

void atexit_ClipboardContainer()
{
	ClipboardContainer = TESContainer_vftable;
	TESContainer_FreeObjectList(&ClipboardContainer);
	ClipboardContainer = BaseFormComponent_vftable;
}
}   // namespace ns_atexit_ClipboardContainer
