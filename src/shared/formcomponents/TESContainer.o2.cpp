// Functions of shared/formcomponents/TESContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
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

// @f4 0x14014f040
namespace ns_TESContainer_HasObject_u_int {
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

bool TESContainer_HasObject_u_int(KeyedList* list, uint32_t key)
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
}   // namespace ns_TESContainer_HasObject_u_int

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
namespace ns_lambda_3be4ff46_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3be4ff46_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3be4ff46_operator_call

// @f4 0x14014f5a0
namespace ns_lambda_de910118_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_de910118_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_de910118_operator_call

// @f4 0x14014f630
namespace ns_lambda_84d1e04d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_84d1e04d_operator_call(void* context, void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_84d1e04d_operator_call

// @f4 0x14014f650
namespace ns_lambda_84d1e04d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_84d1e04d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_84d1e04d_helper_func_cdecl

// @f4 0x14014f6a0
namespace ns_lambda_dd1f5248_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd1f5248_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_dd1f5248_operator_call

// @f4 0x14014f6f0
namespace ns_lambda_dd1f5248_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dd1f5248_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_dd1f5248_helper_func_cdecl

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
