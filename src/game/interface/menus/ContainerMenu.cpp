// Functions of game/interface/menus/ContainerMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1412635a0
namespace ns_ContainerMenu_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ContainerMenu_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ContainerMenu_lambda_3917b636_operator_call

// @f4 0x1412635f0
namespace ns_ContainerMenu_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenu_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ContainerMenu_lambda_4b841932_operator_call

// @f4 0x141263640
namespace ns_OpenContainerMenuEventData_ctor {
struct PluginFileList;
struct ExtraDataList;
struct Keyword;

struct ObjectReference
{
    void** dispatch;
    PluginFileList* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    const ObjectReference* AsActor() const
    {
        return formType == 0x41 ? this : 0;
    }

    ExtraDataList* GetExtraData() const
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + extraDataOffset);
    }
};

struct ReferenceHandle
{
    uint32_t id;
};

extern Keyword* pPlayer_2;
ReferenceHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ReferenceHandle* handle);
bool TESObjectREFR_IsAnOwner(ObjectReference* reference, const Keyword* keyword, bool checkBase, bool checkInstance);
bool ExtraDataList_GetOwnedNoCrime(ExtraDataList* extras);

struct ReferenceRequest
{
    ReferenceHandle handle;
    uint32_t mode;
    bool useFallback;

    ReferenceRequest* OpenContainerMenuEventData_ctor(ObjectReference* reference, uint32_t requestedMode, bool fallback);
};

ReferenceRequest* ReferenceRequest::OpenContainerMenuEventData_ctor(ObjectReference* reference, uint32_t requestedMode, bool fallback)
{
    TESObjectREFR_GetHandle(reference, &handle);
    mode = requestedMode;
    useFallback = fallback;
    if (requestedMode == 0 && !reference->AsActor()
        && !TESObjectREFR_IsAnOwner(reference, pPlayer_2, true, false)
        && !ExtraDataList_GetOwnedNoCrime(reference->GetExtraData()))
    {
        mode = 1;
    }
    return this;
}
}   // namespace ns_OpenContainerMenuEventData_ctor

// @f4 0x1412636e0
namespace ns_OpenContainerMenuMessage_ctor {
void UIMessage_ctor(char*);
extern char OpenContainerMenuMessage_vftable[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* OpenContainerMenuMessage_ctor(char* p0, char* p1)
{
    UIMessage_ctor(p0);
    *reinterpret_cast<char**>(p0) = OpenContainerMenuMessage_vftable;
    uint32_t v2 = *reinterpret_cast<uint32_t*>(p1);
    *reinterpret_cast<uint32_t*>((p0 + 0x18)) = v2;
    uint32_t v3 = *reinterpret_cast<uint32_t*>((p1 + 0x4));
    *reinterpret_cast<uint32_t*>((p0 + 0x1C)) = v3;
    uint8_t v4 = *reinterpret_cast<uint8_t*>((p1 + 0x8));
    *reinterpret_cast<uint8_t*>((p0 + 0x20)) = v4;
    return p0;
}
}   // namespace ns_OpenContainerMenuMessage_ctor

// @f4 0x141263730
namespace ns_OpenContainerMenuMessage_GetContainerMenuEventData {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* OpenContainerMenuMessage_GetContainerMenuEventData(char* p0)
{
    char* v1 = *reinterpret_cast<char**>(p0);
    char* r2 = (*reinterpret_cast<char* (***)(char*)>(p0))[2](p0);
    return (r2 + 0x18);
}
}   // namespace ns_OpenContainerMenuMessage_GetContainerMenuEventData

// @f4 0x141263850
namespace ns_ContainerMenu_dtor {
struct Counter
{
    uint8_t  unk000[0x1B0];
    int32_t  openMenus; // 0x1B0
};

extern Counter* ImageSpaceManager_pInstance;

struct Owned
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor
};

extern void* ContainerMenu_vftable_SWFToCodeFunctionHandler[]; // ContainerMenu's vtable
extern void* ContainerMenu_vftable_BSInputEventUser[]; // its vtable for the base at 0x10
extern void* ContainerMenu_vftable_InvInterfaceStateChangeEvent[]; // its vtable for the base at 0xE0
extern void* ContainerMenu_vftable_MenuOpenCloseEvent[]; // its vtable for the base at 0xE8

struct LocalContainerMenu;

void ContainerMenuBase_dtor(LocalContainerMenu* menu); // base class destructor

// src: RTTI (ContainerMenu)
struct LocalContainerMenu
{
    void ContainerMenu_dtor();

    void**           vtable;      // 0x000
    uint64_t         unk008;
    void**           vtable10;    // 0x010
    uint8_t          unk018[0xC8];
    void**           vtableE0;    // 0x0E0
    void**           vtableE8;    // 0x0E8
    uint8_t          unk0F0[0x340];
    Owned* owned;       // 0x430
};

// Destructor: reinstalls the vtables, updates the open-menu count, deletes the owned object and runs the base destructor.
void LocalContainerMenu::ContainerMenu_dtor()
{
    vtable = ContainerMenu_vftable_SWFToCodeFunctionHandler;
    vtable10 = ContainerMenu_vftable_BSInputEventUser;
    vtableE0 = ContainerMenu_vftable_InvInterfaceStateChangeEvent;
    vtableE8 = ContainerMenu_vftable_MenuOpenCloseEvent;
    --ImageSpaceManager_pInstance->openMenus;
    if (owned)
    {
        owned->DeleteThis(1);
    }
    ContainerMenuBase_dtor(this);
}
}   // namespace ns_ContainerMenu_dtor

// @f4 0x141265a80
namespace ns_ContainerMenu_AddTempDroppedItems {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Owner;
struct Closure;
struct Target
{
    void ExtraDataList_ForEachDroppedItem_lambda_6085cf3e(const Closure& closure) throw();
};

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
    char pad30[0x100 - 0x30];
    struct Target* target;        // 0x100
};

struct RefPtr
{
    Reference* ptr;
    RefPtr() : ptr(0) {}
    Reference* operator->() const { return ptr; }
    operator Reference*() const { return ptr; }
    ~RefPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRef();
    }
};

struct Owner;

struct Closure
{
    RefPtr* ref;
    Owner* self;
    Closure(RefPtr* r, Owner* s) : ref(r), self(s) {}
};

struct Owner
{
    char pad[0x428];
    uint32_t handle;            // 0x428

    void ContainerMenu_AddTempDroppedItems();
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, RefPtr* reference) throw();

void Owner::ContainerMenu_AddTempDroppedItems()
{
    RefPtr reference;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&handle, &reference);
    if (reference)
    {
        Target* target = reference->target;
        target->ExtraDataList_ForEachDroppedItem_lambda_6085cf3e(Closure(&reference, this));
    }
}
}   // namespace ns_ContainerMenu_AddTempDroppedItems

// @f4 0x141265b00
namespace ns_ContainerMenu_AddTempFusionCore {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x428];
    unsigned char m428; // +0x428
    uint8_t pad429[0x14];
    unsigned char m43d; // +0x43d
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* ExtraDataList_ctor(void*);
void* BGSInventoryItem_ctor_ExtraDataList(void*, void*, void*, int);
void* BGSInventoryItem_dtor(void*);
void* PowerArmor_GetDefaultBatteryObject();
void* TESObjectREFR_AddTemporaryInventoryItem(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

void ContainerMenu_AddTempFusionCore(Object* apArg1)
{
    void* tmp;
    unsigned char tmp2[16];
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&apArg1->m428, &tmp);
    void* value15 = 0;
    void* value16 = tmp;
    if (tmp != 0)
    {
        Object2* value2 = (Object2*)tmp;
        void* result2 = PowerArmor_GetDefaultBatteryObject();
        void* value11 = 0;
        if (result2 != 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result4 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0);
            void* value7 = 0;
            if (result4 != 0)
            {
                void* result5 = ExtraDataList_ctor(result4);
                value7 = result5;
            }
            BGSInventoryItem_ctor_ExtraDataList(tmp2, result2, value7, 1);
            TESObjectREFR_AddTemporaryInventoryItem(value2, tmp2);
            apArg1->m43d = 1;
            BGSInventoryItem_dtor(tmp2);
            value11 = value7;
        }
        Object3* sub = (Object3*)&value2->m20;
        long result9 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result9 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value15 = value11;
        value16 = value2;
    }
}
}   // namespace ns_ContainerMenu_AddTempFusionCore

// @f4 0x141265c00
namespace ns_ContainerMenu_RemoveTempItems {
class BSHandleRefObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();  // 08

	void DecRefCount()
	{
		if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;  // 08 (low 10 bits)
};

class TESObjectREFR
{
public:
	void RemoveTemporaryInventoryItems();

	uint64_t          unk00;      // 00
	uint64_t          unk08;      // 08
	uint64_t          unk10;      // 10
	uint64_t          unk18;      // 18
	BSHandleRefObject handleRef;  // 20
};

struct ObjectRefHandle
{
	void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(TESObjectREFR** a_out);  // resolve (adds a reference)

	uint32_t handle;
};

// src: reasoned - runs the pending action on the stored reference once and clears the pending flag.
struct PendingRefAction
{
	void ContainerMenu_RemoveTempItems();

	uint8_t         unk000[0x428];
	ObjectRefHandle target;   // 428
	uint8_t         unk42C[0x11];
	bool            pending;  // 43D
};

void PendingRefAction::ContainerMenu_RemoveTempItems()
{
	if (pending) {
		TESObjectREFR* looked = 0;
		target.BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&looked);
		TESObjectREFR* ref = looked;
		if (ref)
			ref->RemoveTemporaryInventoryItems();
		pending = false;
		if (ref)
			ref->handleRef.DecRefCount();
	}
}
}   // namespace ns_ContainerMenu_RemoveTempItems

// @f4 0x141265e70
namespace ns_ContainerMenu_GetIsItemEquipped {
struct ItemSlot;
extern ItemSlot InventoryUserUIInterface_INVALID_ENTRY;
extern void* pPlayer_2;
void* TESObjectREFR_GetHandle(void* source, void* scratch);
int InventoryUserUIInterfaceEntry_GetEquipState(ItemSlot* item, void* owner, uint8_t flag);

struct ItemSlot
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// src: RTTI
struct ContainerMenu
{
    uint8_t pad008[0x1f8];
    ItemSlot* playerItems;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t playerItemCount;
    uint32_t unk214;
    uint8_t playerLocked;
    uint8_t pad219[0x67];
    ItemSlot* containerItems;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t containerItemCount;
    uint32_t unk294;
    uint8_t containerLocked;
    uint8_t pad299[0x187];
    uint32_t unk420;
    uint32_t unk424;
    uint32_t unk428;

    virtual bool GetIsItemEquipped(int index, bool fromContainer);
};

bool ContainerMenu::GetIsItemEquipped(int index, bool fromContainer)
{
    if (index > -1)
    {
        ItemSlot* item;
        void* owner;
        uint32_t handle;
        uint64_t scratch;

        if (fromContainer)
        {
            if (!containerLocked && index >= 0 && (uint32_t)index < containerItemCount)
            {
                item = &containerItems[(uint32_t)index];
            }
            else
            {
                item = &InventoryUserUIInterface_INVALID_ENTRY;
            }
            handle = unk428;
            owner = &handle;
        }
        else
        {
            if (!playerLocked && index >= 0 && (uint32_t)index < playerItemCount)
            {
                item = &playerItems[(uint32_t)index];
            }
            else
            {
                item = &InventoryUserUIInterface_INVALID_ENTRY;
            }
            owner = TESObjectREFR_GetHandle(pPlayer_2, &scratch);
        }

        int result = InventoryUserUIInterfaceEntry_GetEquipState(item, owner, 1);
        if (result != 0 && result != 5)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_ContainerMenu_GetIsItemEquipped

// @f4 0x141266820
namespace ns_ContainerMenu_IsPlantedExplosiveWeapon {
struct Form
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x24 - 0x1b];
    uint16_t flags;          // 0x24
    bool IsBit5() const { return (flags >> 5) & 1; }

};

struct Ref
{
    char pad00[0x1a];
    uint8_t type;           // 0x1a
    char pad1b[0x200 - 0x1b];
    void* f200;
    char pad208[0x2cf - 0x208];
    uint8_t f2cf;
};

struct Handle
{
    Ref* object;
};

struct Result
{
    char pad00[0xe8];
    void* fe8;
};

Form* BGSInventoryItem_GetStackAt(Handle* handle, uint32_t arg);
Result* TESObjectWEAP_GetProjectile(Ref* ref, void* arg, uint32_t flag);

struct Owner
{
    char pad00[0x410];
    int state;      // 0x410

    bool ContainerMenu_IsPlantedExplosiveWeapon(Handle* handle, uint32_t arg);
};

bool Owner::ContainerMenu_IsPlantedExplosiveWeapon(Handle* handle, uint32_t arg)
{
    bool result = false;
    Form* form = BGSInventoryItem_GetStackAt(handle, arg);
    if (state == 2 && form && form->IsBit5())
    {
        Ref* obj = handle->object;
        Ref* ref = obj->type == 0x2b ? obj : 0;
        if (ref && (uint8_t)(ref->f2cf - 10) <= 1)
        {
            Result* r = TESObjectWEAP_GetProjectile(ref, ref->f200, 0);
            if (r && r->fe8)
                result = true;
        }
    }
    return result;
}
}   // namespace ns_ContainerMenu_IsPlantedExplosiveWeapon

// @f4 0x141266d50
namespace ns_ContainerMenu_lambda_198a3b3f_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t ContainerMenu_lambda_198a3b3f_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_198a3b3f_operator_call

// @f4 0x141266d80
namespace ns_ContainerMenu_lambda_70d75085_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* target);

int32_t ContainerMenu_lambda_70d75085_operator_call(void** owner)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*owner);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_70d75085_operator_call

// @f4 0x141266da0
namespace ns_ContainerMenu_lambda_5d929b74_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int ContainerMenu_lambda_5d929b74_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_ContainerMenu_lambda_5d929b74_operator_call

// @f4 0x141266dd0
namespace ns_ContainerMenu_lambda_5d929b74_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int ContainerMenu_lambda_5d929b74_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_ContainerMenu_lambda_5d929b74_helper_func_cdecl

// @f4 0x141266e20
namespace ns_ContainerMenu_lambda_6085cf3e_operator_call {
struct Arg1;
struct Localm18;
struct Object;
struct Type3_0;
struct Type4_8;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0xcc];
	unsigned __int64 ue0;
	char pade8[0x18];
	unsigned __int64 u100;
};

struct Localm18
{
	char pad00[0x10];
};

struct Object
{
	Type3_0* p0;
	Type4_8* p8;
};

struct Type3_0
{
	unsigned __int64 u0;
};

struct Type4_8
{
	char pad00[0x43d];
	unsigned char u43d;
};

unsigned char ExtraDataList_GetIsPlayableDroppedWeapon(Arg1*);
void BGSInventoryItem_ctor_ExtraDataList(void*, unsigned __int64, unsigned __int64, unsigned int);
void TESObjectREFR_AddTemporaryInventoryItem(unsigned __int64, void*);
void BGSInventoryItem_dtor(void*);

unsigned int ContainerMenu_lambda_6085cf3e_operator_call(Object* apThis, Arg1* apArg1)
{
	Localm18 kLocalm18;
	unsigned char r0 = ExtraDataList_GetIsPlayableDroppedWeapon(apArg1);
	if ((unsigned char)r0)
	{
	unsigned int v0 = apArg1->u10;
	if (!((unsigned char)(v0 >> 0xb) & 1))
	{
	if (!((unsigned char)(v0 >> 5) & 1))
	{
	BGSInventoryItem_ctor_ExtraDataList(&kLocalm18, apArg1->ue0, apArg1->u100, 1);
	TESObjectREFR_AddTemporaryInventoryItem(apThis->p0->u0, &kLocalm18);
	apThis->p8->u43d = 1;
	BGSInventoryItem_dtor(&kLocalm18);
	}
	}
	}
	return 1;
}
}   // namespace ns_ContainerMenu_lambda_6085cf3e_operator_call

// @f4 0x141266ec0
namespace ns_ContainerMenu_lambda_7c9e9ead_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

// An array of 16-bit stack ids that keeps up to four ids inside the object.
struct StackIDArray
{
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        uint16_t aLocal[4];
        uint16_t* pData;
    };
    uint32_t uiSize;

    class const_iterator
    {
    public:
        const_iterator(const uint16_t* apEntry) : pEntry(apEntry) {}
        const uint16_t& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const uint16_t* pEntry;
    };

    const uint16_t* GetData() const { return bLocal ? aLocal : pData; }
    const_iterator begin() const { return uiSize == 0 ? 0 : GetData(); }
    const_iterator end() const { return uiSize == 0 ? 0 : GetData() + uiSize; }
};

class InventoryUserUIInterfaceEntry
{
public:
    void AddStackID(uint32_t auiStackID);

    uint32_t uiObjectID;
    uint32_t uiPad04;
    StackIDArray StackIDs;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return reinterpret_cast<T*>(this->pBuffer)[auiIndex]; }
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator> EntryArray;

// Merges the stack ids of one entry into the matching entry of the array, or appends the entry.
struct MergeEntryFunctor
{
    EntryArray* pEntries;

    BSContainer::ForEachResult ContainerMenu_lambda_7c9e9ead_operator_call(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// src: reasoned name 0x141266ec0
BSContainer::ForEachResult MergeEntryFunctor::ContainerMenu_lambda_7c9e9ead_operator_call(const InventoryUserUIInterfaceEntry& arEntry) const
{
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < pEntries->size; ++i)
    {
        InventoryUserUIInterfaceEntry& kExisting = (*pEntries)[i];
        if (arEntry.uiObjectID == kExisting.uiObjectID)
        {
            for (uint16_t usStackID : arEntry.StackIDs)
                kExisting.AddStackID(usStackID);
            bFound = true;
        }
    }
    if (!bFound)
        pEntries->Add(arEntry);
    return BSContainer::kContinue;
}
}   // namespace ns_ContainerMenu_lambda_7c9e9ead_operator_call

// @f4 0x141267110
namespace ns_ContainerMenu_lambda_3954a104_operator_call {
void InventoryUserUIInterfaceEntry_AddStackID(void* target);

int32_t ContainerMenu_lambda_3954a104_operator_call(void** owner)
{
    InventoryUserUIInterfaceEntry_AddStackID(*owner);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_3954a104_operator_call

// @f4 0x141267140
namespace ns_ContainerMenu_lambda_418c70d6_operator_call {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BSScrapArrayAllocator
{
public:
    void* pHeap;
    uint8_t* pBuffer;
    uint32_t uiCapacity;
};

// An array of 16-bit stack ids that keeps up to four ids inside the object.
struct StackIDArray
{
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union
    {
        uint16_t aLocal[4];
        uint16_t* pData;
    };
    uint32_t uiSize;

    class const_iterator
    {
    public:
        const_iterator(const uint16_t* apEntry) : pEntry(apEntry) {}
        const uint16_t& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const uint16_t* pEntry;
    };

    const uint16_t* GetData() const { return bLocal ? aLocal : pData; }
    const_iterator begin() const { return uiSize == 0 ? 0 : GetData(); }
    const_iterator end() const { return uiSize == 0 ? 0 : GetData() + uiSize; }
};

class InventoryUserUIInterfaceEntry
{
public:
    void AddStackID(uint32_t auiStackID);

    uint32_t uiObjectID;
    uint32_t uiPad04;
    StackIDArray StackIDs;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem);

    T& operator[](uint32_t auiIndex) { return reinterpret_cast<T*>(this->pBuffer)[auiIndex]; }
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator> EntryArray;

// Merges the stack ids of one entry into the matching entry of the array, or appends the entry.
struct MergeEntryFunctor
{
    EntryArray* pEntries;

    BSContainer::ForEachResult ContainerMenu_lambda_418c70d6_operator_call(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// src: reasoned name 0x141266ec0
BSContainer::ForEachResult MergeEntryFunctor::ContainerMenu_lambda_418c70d6_operator_call(const InventoryUserUIInterfaceEntry& arEntry) const
{
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < pEntries->size; ++i)
    {
        InventoryUserUIInterfaceEntry& kExisting = (*pEntries)[i];
        if (arEntry.uiObjectID == kExisting.uiObjectID)
        {
            for (uint16_t usStackID : arEntry.StackIDs)
                kExisting.AddStackID(usStackID);
            bFound = true;
        }
    }
    if (!bFound)
        pEntries->Add(arEntry);
    return BSContainer::kContinue;
}
}   // namespace ns_ContainerMenu_lambda_418c70d6_operator_call

// @f4 0x141267230
namespace ns_ContainerMenu_lambda_93da2d36_operator_call {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }
};

template <class T, class Allocator> class BSTArray;
class BSTArrayHeapAllocator;
template <class T1, class T2> struct BSTTuple;
namespace BGSTypedFormValuePair
{
union SharedVal;
}

class TESObjectMISC : public TESBoundObject
{
public:
    enum
    {
        kFormType = 0x23
    };

    unsigned char pad_0020[0x158 - sizeof(TESBoundObject)];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;
    unsigned char* pDisplayIndexA;
};

struct ComponentArrayHeader
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int uiPad;
    unsigned int uiSize;
};

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void* pVTable;
        unsigned int uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& ahHandle) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    const T& operator[](unsigned int auiIndex) const
    {
        return ((uiCapacityAndFlags & 0x80000000) ? reinterpret_cast<const T*>(LocalBuffer) : pHeapBuffer)[auiIndex];
    }

    unsigned int uiCapacityAndFlags;
    union
    {
        T* pHeapBuffer;
        unsigned char LocalBuffer[sizeof(T) * N];
    };
    unsigned int uiSize;
};

class InventoryUserUIInterfaceEntry
{
public:
    unsigned int hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

class ContainerMenu
{
public:
    enum TRANSFER_RESULT
    {
        TR_FAILED
    };

    TRANSFER_RESULT TransferItem(const InventoryUserUIInterfaceEntry& arEntry, unsigned int auiCount, bool abTakeAll);

protected:
    bool IsPlantedExplosiveWeapon(const BGSInventoryItem& arItem, unsigned int auiStackIndex) const;

    friend struct ContainerMenu_lambda_93da2d36_operator_call;
};

struct ContainerMenu_lambda_93da2d36_operator_call
{
    BSContainer::ForEachResult operator()(const InventoryUserUIInterfaceEntry& arEntry) const;

    ContainerMenu* pThis;
};

// <lambda_93da2d36e23b39daac013e5d6cc4ebb1>::operator() in ContainerMenu.cpp
BSContainer::ForEachResult ContainerMenu_lambda_93da2d36_operator_call::operator()(const InventoryUserUIInterfaceEntry& arEntry) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const BGSInventoryItem* pItem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arEntry.hInvHandle);
    if (pItem)
    {
        const BGSInventoryItem::Stack* pStack = pItem->GetStackAt(arEntry.usStackIndexA[0]);
        if (pStack && !pStack->spExtra->HasQuestObjectAlias())
        {
            TESBoundObject* pObject = pItem->pObject;
            TESObjectMISC* pMisc = (pObject && pObject->cFormType == TESObjectMISC::kFormType) ? pObject->As<TESObjectMISC>() : 0;
            if (pMisc && !pThis->IsPlantedExplosiveWeapon(*pItem, arEntry.usStackIndexA[0]) && pMisc->pComponentDataA &&
                reinterpret_cast<const ComponentArrayHeader*>(pMisc->pComponentDataA)->uiSize != 0)
            {
                if (pThis->TransferItem(arEntry, 0xFFFFFFFF, false) == ContainerMenu::TR_FAILED)
                    eResult = BSContainer::kStop;
            }
        }
    }
    return eResult;
}
}   // namespace ns_ContainerMenu_lambda_93da2d36_operator_call

// @f4 0x141267360
namespace ns_ContainerMenu_lambda_688e2d4c_operator_call {
void InventoryUserUIInterfaceEntry_AddStackID(void* target);

int32_t ContainerMenu_lambda_688e2d4c_operator_call(void** owner)
{
    InventoryUserUIInterfaceEntry_AddStackID(*owner);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_688e2d4c_operator_call

// @f4 0x1412673a0
namespace ns_ContainerMenu_lambda_d94bfea7_operator_call {
struct Visitor
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t field08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t type;
};

struct Handler
{
    virtual bool unk00();
    virtual bool unk08(Visitor* visitor, void* arg);
};

struct Context
{
    void** objectSlot;
    uint8_t* resultFlag;
    void** argSlot;
};

void* BGSKeywordForm_GetFormAsKeywordForm(void* object);

bool ContainerMenu_lambda_d94bfea7_operator_call(Context* context, Visitor* visitor)
{
    if (visitor->type != 4)
    {
        *context->resultFlag = (*context->objectSlot == visitor);
    }
    else
    {
        void* object = BGSKeywordForm_GetFormAsKeywordForm(*context->objectSlot);
        if (object != 0)
        {
            void* resolved = BGSKeywordForm_GetFormAsKeywordForm(*context->objectSlot);
            Handler* handler = (Handler*)((uint8_t*)resolved + 8);
            *context->resultFlag = handler->unk08(visitor, *context->argSlot);
        }
    }

    return *context->resultFlag == 0;
}
}   // namespace ns_ContainerMenu_lambda_d94bfea7_operator_call

// @f4 0x141267460
namespace ns_ContainerMenu_lambda_ddaa98aa_operator_call {
// src: PC_PDB_2019 0x141267460

class TESObjectREFR
{
public:
    uint8_t pad00[0x43d];
    bool bFlag43d;
};

class ExtraDataList
{
public:
    uint8_t pad00[0x18];
    void* pData;
};

class BSExtraData;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

namespace InventoryUserUIUtils
{
    bool FindDroppedItemReference(TESObjectREFR& arOwner, const ExtraDataList& arExtraData, NiPointer<TESObjectREFR>& arDroppedRef);
}

BSExtraData* ExtraDataList_GetExtraAliasInstanceArray(const ExtraDataList* apExtraData);

struct StackIDArray
{
    uint8_t pad00[0x18];
    uint32_t uiSize;
};

bool BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert(StackIDArray* apArray, uint32_t auiIndex, const uint32_t& auiStackID);

struct InventoryStack
{
    uint8_t pad00[0x18];
    ExtraDataList* pExtraData;
    uint32_t uiCount;
    uint8_t cFlags;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct lambda_ddaa98aa32d5d4bf21938e7fed09bc7a
{
    int32_t* piTotalCount;
    TESObjectREFR* pOwner;
    NiPointer<TESObjectREFR>* pDroppedRef;
    NiPointer<TESObjectREFR>* pContainerRef;
    BSExtraData** ppAliasExtraData;
    uint8_t* pbFlag;
    StackIDArray* pStackIDs;

    BSContainer::ForEachResult operator()(const InventoryStack& arStack, uint32_t auiStackID) const;
};

// src: PC_PDB_2019 0x141267460
BSContainer::ForEachResult lambda_ddaa98aa32d5d4bf21938e7fed09bc7a::operator()(const InventoryStack& arStack, uint32_t auiStackID) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    *piTotalCount += static_cast<int32_t>(arStack.uiCount);

    if (pOwner->bFlag43d && !pDroppedRef->m_pObject)
    {
        InventoryUserUIUtils::FindDroppedItemReference(*pContainerRef->m_pObject, *arStack.pExtraData, *pDroppedRef);
    }

    if (!*ppAliasExtraData)
    {
        *ppAliasExtraData = ExtraDataList_GetExtraAliasInstanceArray(arStack.pExtraData);
    }

    *pbFlag |= (arStack.cFlags >> 5) & 1;

    uint32_t uiIndex = 0xffffffffu;
    StackIDArray* pArray = pStackIDs;
    if (pArray->uiSize == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int32_t iLow = 0;
        int32_t iHigh = static_cast<int32_t>(pArray->uiSize) - 1;
        while (iLow <= iHigh && uiIndex == 0xffffffffu)
        {
            int32_t iMid = iLow + ((iHigh - iLow) >> 1);
            int32_t iCmp = (arStack.cFlags & 7) ? 1 : -1;
            if (iCmp > 0)
                iLow = iMid + 1;
            else if (iCmp < 0)
                iHigh = iMid - 1;
            else
                uiIndex = static_cast<uint32_t>(iMid);
        }
        if (uiIndex == 0xffffffffu)
            uiIndex = static_cast<uint32_t>(iLow);
    }

    if (uiIndex != 0xffffffffu)
    {
        BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert(pArray, uiIndex, auiStackID);
    }

    return eResult;
}
}   // namespace ns_ContainerMenu_lambda_ddaa98aa_operator_call

// @f4 0x1412677d0
namespace ns_ContainerMenu_lambda_3f6df571_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ContainerMenu_lambda_3f6df571_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ContainerMenu_lambda_3f6df571_operator_call

// @f4 0x141267850
namespace ns_ContainerMenu_lambda_5ae1f4fb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ContainerMenu_lambda_5ae1f4fb_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ContainerMenu_lambda_5ae1f4fb_operator_call

// @f4 0x1412678d0
namespace ns_ContainerMenu_lambda_11950f8e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ContainerMenu_lambda_11950f8e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ContainerMenu_lambda_11950f8e_operator_call

// @f4 0x141267950
namespace ns_ContainerMenu_lambda_36d161e3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool ContainerMenu_lambda_36d161e3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ContainerMenu_lambda_36d161e3_operator_call

// @f4 0x1412679d0
namespace ns_ContainerMenu_lambda_fd9c4bb2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool ContainerMenu_lambda_fd9c4bb2_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ContainerMenu_lambda_fd9c4bb2_operator_call

// @f4 0x141267a60
namespace ns_ContainerMenu_lambda_23212c89_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ContainerMenu_lambda_23212c89_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_23212c89_operator_call

// @f4 0x141267a80
namespace ns_ContainerMenu_lambda_23212c89_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool ContainerMenu_lambda_23212c89_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_23212c89_helper_func_cdecl

// @f4 0x141267ad0
namespace ns_ContainerMenu_lambda_c662124b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenu_lambda_c662124b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ContainerMenu_lambda_c662124b_operator_call

// @f4 0x141267b20
namespace ns_ContainerMenu_lambda_c662124b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenu_lambda_c662124b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ContainerMenu_lambda_c662124b_helper_func_cdecl

// @f4 0x141267b80
namespace ns_ContainerMenu_lambda_d4573e15_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ContainerMenu_lambda_d4573e15_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ContainerMenu_lambda_d4573e15_operator_call

// @f4 0x141267bd0
namespace ns_ContainerMenu_lambda_d4573e15_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ContainerMenu_lambda_d4573e15_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ContainerMenu_lambda_d4573e15_helper_func_cdecl

// @f4 0x141267c30
namespace ns_ContainerMenu_lambda_b8cbc0de_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ContainerMenu_lambda_b8cbc0de_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_b8cbc0de_operator_call

// @f4 0x141267c50
namespace ns_ContainerMenu_lambda_b8cbc0de_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool ContainerMenu_lambda_b8cbc0de_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, item);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_b8cbc0de_helper_func_cdecl

// @f4 0x141267c80
namespace ns_ContainerMenu_lambda_6fd10f71_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool ContainerMenu_lambda_6fd10f71_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_6fd10f71_operator_call

// @f4 0x141267ca0
namespace ns_ContainerMenu_lambda_6fd10f71_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;

void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool ContainerMenu_lambda_6fd10f71_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, item);
    return true;
}
}   // namespace ns_ContainerMenu_lambda_6fd10f71_helper_func_cdecl

// @f4 0x141267d10
namespace ns_ContainerMenu_lambda_bb6dd900_operator_call {
// src: modding community (LocalTESForm, formType at 0x1A)
struct LocalTESForm
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* array, LocalTESForm* const& form);

struct FormTypeFilter
{
    const uint8_t* formType;
    void** array;
};

uint32_t ContainerMenu_lambda_bb6dd900_operator_call(const FormTypeFilter* filter, LocalTESForm* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace ns_ContainerMenu_lambda_bb6dd900_operator_call

// @f4 0x141267d50
namespace ns_ContainerMenu_lambda_47e3945e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ContainerMenu_lambda_47e3945e_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_ContainerMenu_lambda_47e3945e_operator_call

// @f4 0x141267d90
namespace ns_ContainerMenu_lambda_e684aac8_operator_call {
// A small array of 16-bit indices that keeps up to four of them inline.  src: reasoned name
struct SmallIndexArray {
    const uint16_t* Data() const {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }

    uint32_t capacity;
    union {
        uint16_t* heapData;
        uint16_t inlineData[4];
    };
    uint32_t size;
};

// The owner of the index list.  src: reasoned name
struct IndexListOwner {
    void* vtable;
    SmallIndexArray indices;
};

int ContainerMenu_lambda_ddaa98aa_operator_call(void* context, void* item, uint32_t position);

// Visits every item, forwarding only those whose position is in the owner's index list.  src: reasoned name
struct IndexedItemVisitor {
    int operator()(void* item);

    IndexListOwner* owner;
    uint32_t* nextIndex;
    uint32_t* position;
    void* context;
};

int IndexedItemVisitor::operator()(void* item)
{
    int result = 1;
    if (owner->indices.Data()[*nextIndex] == *position) {
        result = ContainerMenu_lambda_ddaa98aa_operator_call(context, item, *position);
        ++*nextIndex;
        if (result == 1 && *nextIndex == owner->indices.size) {
            result = 0;
        }
    }
    ++*position;
    return result;
}
}   // namespace ns_ContainerMenu_lambda_e684aac8_operator_call

// @f4 0x141267ea0
namespace ns_ContainerMenu_lambda_eefc8ee0_operator_call {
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

uint32_t ContainerMenu_lambda_eefc8ee0_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_ContainerMenu_lambda_eefc8ee0_operator_call

// @f4 0x141267ed0
namespace ns_BSTArray_Add_nsContainerMenu {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
};

unsigned int BSTArray_Add_nsContainerMenu(Object* apThis, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)auiArg1;
	v1->u8 = auiArg2;
	v1->u10 = (unsigned int)auiArg3;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_nsContainerMenu

// @f4 0x141268090
namespace ns_FindFirstGreaterEqualSorted_lambda_77cf2765 {
struct SortItem { char pad[0x24]; uint8_t flags; };

struct SmallArrayU32 {
    uint32_t capacity;
    uint32_t pad;
    union { uint32_t* data; uint32_t local[4]; };
    uint32_t size;
    uint32_t GetSize() const { return size; }
    const uint32_t& operator[](uint32_t i) const { return (capacity & 0x80000000) ? local[i] : data[i]; }
};

struct SortFunctor {
    SortItem* pItem;
    int operator()(const uint32_t& a, const uint32_t& b) const { return (pItem->flags & 7) ? 1 : -1; }
};

__forceinline uint32_t SearchImpl(const SmallArrayU32& arArray, const uint32_t& arValue, const SortFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    uint32_t uiFound = 0xFFFFFFFF;
    int iLow = 0;
    uint32_t uiSize = arArray.GetSize();
    if (uiSize == 0) return iLow;
    int iHigh = uiSize - 1;
    while (iLow <= iHigh && uiFound == 0xFFFFFFFF) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iCmp = arFunctor(arArray[iMid], arValue);
        if (iCmp > 0) {
            iLow = iMid + 1;
        } else if (iCmp < 0) {
            iHigh = iMid - 1;
        } else {
            uiFound = iMid;
            arbFoundExact = true;
        }
    }
    if (uiFound != 0xFFFFFFFF) return uiFound;
    return iLow;
}

// src: PC_PDB_2019 0x141268090
uint32_t FindFirstGreaterEqualSorted_lambda_77cf2765(const SmallArrayU32& arArray, const uint32_t& arValue, const SortFunctor& arFunctor, bool& arbFoundExact)
{
    return SearchImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace ns_FindFirstGreaterEqualSorted_lambda_77cf2765

// @f4 0x141268120
namespace ns_BSTArray_ForEach_lambda_22f1914c {
// Visits every 32-byte entry of the array at +0x08 in order; stops and returns the visitor's result as soon as it is
// not 1 (continue), otherwise returns 1.

struct Entry20
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
};

struct EntryVisitor
{
	uint32_t ContainerMenu_lambda_22f1914c_operator_call(Entry20* a_entry);
};

struct EntryOwner
{
	uint32_t BSTArray_ForEach_lambda_22f1914c(EntryVisitor* a_visitor);

	uint64_t unk00;                   // 00
	BSTArrayHeapAllocator allocator;  // 08
	BSTArrayBase base;                // 18
};

uint32_t EntryOwner::BSTArray_ForEach_lambda_22f1914c(EntryVisitor* a_visitor)
{
	Entry20* end = 0;
	Entry20* it = end;
	if (base.size) {
		it = static_cast<Entry20*>(allocator.data);
		end = it + base.size;
	}
	uint32_t result = 1;
	for (; it != end; ++it) {
		result = a_visitor->ContainerMenu_lambda_22f1914c_operator_call(it);
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_22f1914c

// @f4 0x141268190
namespace ns_BSTArray_ForEach_lambda_3954a104 {
class Handler;

void InventoryUserUIInterfaceEntry_AddStackID(Handler* handler, uint16_t character);

struct Utf16String
{
    uint32_t flags;
    uint8_t unknown004[4];
    union
    {
        const uint16_t* data;
        uint16_t inlineData[4];
    };
    uint32_t length;

    const uint16_t* begin() const
    {
        if (length == 0)
            return nullptr;
        return (flags & 0x80000000u) ? inlineData : data;
    }

    const uint16_t* end() const
    {
        if (length == 0)
            return nullptr;
        return begin() + length;
    }
};

int BSTArray_ForEach_lambda_3954a104(const Utf16String* source, Handler* const& handler)
{
    for (uint16_t character : *source)
        InventoryUserUIInterfaceEntry_AddStackID(handler, character);
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_3954a104

// @f4 0x141268210
namespace ns_BSTArray_ForEach_lambda_688e2d4c {
class Handler;

void InventoryUserUIInterfaceEntry_AddStackID(Handler* handler, uint16_t character);

struct Utf16String
{
    uint32_t flags;
    uint8_t unknown004[4];
    union
    {
        const uint16_t* data;
        uint16_t inlineData[4];
    };
    uint32_t length;

    const uint16_t* begin() const
    {
        if (length == 0)
            return nullptr;
        return (flags & 0x80000000u) ? inlineData : data;
    }

    const uint16_t* end() const
    {
        if (length == 0)
            return nullptr;
        return begin() + length;
    }
};

int BSTArray_ForEach_lambda_688e2d4c(const Utf16String* source, Handler* const& handler)
{
    for (uint16_t character : *source)
        InventoryUserUIInterfaceEntry_AddStackID(handler, character);
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_688e2d4c

// @f4 0x141268290
namespace ns_BSTArray_ForEach_lambda_93da2d36 {
// src: reasoned name. One 0x20-byte entry of the walked array.
struct WalkedEntry20 {
    char bytes[0x20];
};

// src: reasoned name. The visitor each entry is handed to; it returns 1 to go on.
class EntryWalker20 {
public:
    uint32_t ContainerMenu_lambda_93da2d36_operator_call(WalkedEntry20* entry);
};

// src: reasoned name. A scrap-allocator array of 0x20-byte entries (block at +8, count at +0x18).
struct WalkedEntryArray20 {
    void* heap;              // 00
    WalkedEntry20* entries;  // 08
    uint32_t capacity;       // 10
    uint32_t pad14;          // 14
    uint32_t count;          // 18
};

// src: reasoned name (one instance of a BSTArray walk template). Hands each entry to the walker until it asks to
// stop, and returns its last answer (1 when the walk reached the end).
uint32_t BSTArray_ForEach_lambda_93da2d36(WalkedEntryArray20* array, EntryWalker20* walker)
{
    WalkedEntry20* end = 0;
    WalkedEntry20* it = 0;
    if (array->count) {
        it = array->entries;
        end = it + array->count;
    }
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = walker->ContainerMenu_lambda_93da2d36_operator_call(it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_93da2d36

// @f4 0x141268430
namespace ns_BGSInventoryList_ForEach_nsContainerMenu_BatteryCollector {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_nsContainerMenu_BatteryCollector(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_nsContainerMenu(void* items, void* argument) throw();

// Run BSTArray_ForEach_nsContainerMenu on the items under the read lock.
void Collection::BGSInventoryList_ForEach_nsContainerMenu_BatteryCollector(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_nsContainerMenu(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_nsContainerMenu_BatteryCollector

// @f4 0x1412685f0
namespace ns_ExtraDataList_ForEachDroppedItem_lambda_6085cf3e {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

typedef struct Node {
    uint32_t handle;
    uint32_t unk04;
    Node* next;
} Node;

typedef struct HandleRef {
    virtual void unk00();
    virtual void releaseRef();
    long refCount;
} HandleRef;

typedef struct Reference {
    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[0x0c];
    HandleRef handleRef;
    uint8_t unk30[0xb0];
    void* boundObject;
    uint8_t unke8[0x18];
    void* extraDataList;
} Reference;

typedef struct InventoryItem {
    uint8_t unk00[0x10];
} InventoryItem;

typedef struct OwnerSlot {
    void* owner;
} OwnerSlot;

typedef struct Target {
    OwnerSlot* slot;
    uint8_t* updateFlag;
} Target;

void* ExtraDataList_GetDroppedItemList(void* extraDataList);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, void** output);
bool ExtraDataList_GetIsPlayableDroppedWeapon(Reference* reference);
void BGSInventoryItem_ctor_ExtraDataList(InventoryItem* item, void* boundObject, void* extraDataList, uint32_t count);
void TESObjectREFR_AddTemporaryInventoryItem(void* owner, InventoryItem* item);
void BGSInventoryItem_dtor(InventoryItem* item);
void BSSimpleList_RemoveAll(void* list, void* callback, void* arg);

// src: PC_PDB_2019 0x1412685f0 (ExtraDataList::ForEachDroppedItem<lambda> from ContainerMenu.cpp; the lambda type cannot be named, so a free function with the list as first argument)
void ExtraDataList_ForEachDroppedItem_ContainerMenu(void* extraDataList, Target* target)
{
    struct RefHolder { Reference* p; } reference = { 0 };
    Node* node = (Node*)ExtraDataList_GetDroppedItemList(extraDataList);
    InventoryItem item;

    while (node)
    {
        uint32_t handleValue = node->handle;
        if (!handleValue)
            break;

        uint32_t handleArg = handleValue;
        void* smartPtr = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handleArg, &smartPtr);
        reference.p = (Reference*)smartPtr;

        if (reference.p)
        {
            if (ExtraDataList_GetIsPlayableDroppedWeapon(reference.p))
            {
                uint32_t flags = reference.p->flags;
                if (((uint8_t)(flags >> 11) & 1) == 0 && ((uint8_t)(flags >> 5) & 1) == 0)
                {
                    BGSInventoryItem_ctor_ExtraDataList(&item, reference.p->boundObject, reference.p->extraDataList, 1);
                    TESObjectREFR_AddTemporaryInventoryItem(target->slot->owner, &item);
                    target->updateFlag[0x43d] = 1;
                    BGSInventoryItem_dtor(&item);
                }
            }

            node = node->next;
            HandleRef* handleRef = &reference.p->handleRef;
            long remaining = _InterlockedDecrement(&handleRef->refCount);
            if ((remaining & 0x3ff) == 0)
                handleRef->releaseRef();
        }
        else
        {
            Node* next = node->next;
            if (next)
            {
                (&node->next)[0] = (&next->next)[0];
                (&node->handle)[0] = (&next->handle)[0];
                (&next->next)[0] = 0;
                BSSimpleList_RemoveAll(next, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, next, 0);
            }
            else
            {
                (&node->handle)[0] = 0;
            }
        }
    }
}
}   // namespace ns_ExtraDataList_ForEachDroppedItem_lambda_6085cf3e

// @f4 0x141268750
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_418c70d6 {
struct VisitContext;

struct Entry
{
    uint64_t payload[4];
};

struct EntryArray
{
    Entry* entries;
    uint64_t allocationState;
    uint32_t count;

    Entry* GetIterator(uint32_t index, uint32_t available) const
    {
        Entry* iterator = 0;
        if (available)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

struct EntryOwner
{
    uint8_t ownerState[0x60];
    EntryArray array;
    bool stop;
};

uint32_t ContainerMenu_lambda_418c70d6_operator_call(VisitContext* visitor, Entry* entry);

void InventoryUserUIInterface_ForEachEntry_lambda_418c70d6(EntryOwner* owner, VisitContext* visitor)
{
    const uint32_t count = owner->array.count;
    Entry* entry = owner->array.GetIterator(0, count);
    Entry* end = owner->array.GetIterator(count, count);
    for (; entry != end; ++entry)
    {
        if (owner->stop || !ContainerMenu_lambda_418c70d6_operator_call(visitor, entry))
        {
            break;
        }
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_418c70d6

// @f4 0x1412687c0
namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_7c9e9ead {
struct Entry32 {
    uint8_t data[0x20];
};

struct Container {
    uint8_t field_0[0x60];
    Entry32* entries;
    uint8_t field_68[0x8];
    uint32_t count;
    uint8_t pad_74[0x4];
    bool flag;
};

int ContainerMenu_lambda_7c9e9ead_operator_call(void* context, Entry32* entry);

void InventoryUserUIInterface_ForEachEntry_lambda_7c9e9ead(Container* container, void* context)
{
    Entry32* end = 0;
    Entry32* begin = 0;
    if (container->count != 0) {
        begin = container->entries;
        end = begin + container->count;
    }
    for (Entry32* it = begin; it != end; ++it) {
        if (container->flag)
            break;
        if (ContainerMenu_lambda_7c9e9ead_operator_call(context, it) == 0)
            break;
    }
}
}   // namespace ns_InventoryUserUIInterface_ForEachEntry_lambda_7c9e9ead

// @f4 0x141268830
namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_ddaa98aa {
struct Owner;
struct Source;

struct CountVisitor
{
    Owner* owner;
    uint32_t* first;
    uint32_t* second;
    Source* source;
};

struct Collection
{
    void BGSInventoryItem_ForEachStack_lambda_e684aac8(CountVisitor& visitor);
};

struct Registry
{
    Collection* BGSInventoryInterface_RequestInventoryItem(Owner* owner);
};

extern Registry* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;

void InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_ddaa98aa(Owner* owner, Source* source)
{
    Owner* self = owner;
    Collection* collection = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->BGSInventoryInterface_RequestInventoryItem(owner);
    if (collection)
    {
        uint32_t first = 0;
        uint32_t second = 0;
        CountVisitor visitor = { self, &first, &second, source };
        collection->BGSInventoryItem_ForEachStack_lambda_e684aac8(visitor);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_ForEachEntryStack_lambda_ddaa98aa

// @f4 0x1412688a0
namespace ns_BGSListForm_ForEachInList_lambda_d94bfea7 {
struct BGSKeyword; // src: PDB 1.10.155
struct TBO_InstanceData; // src: PDB 1.10.155

struct BaseFormComponent // src: PDB 1.10.155
{
  virtual ~BaseFormComponent();
};

struct IKeywordFormBase // src: PDB 1.10.155
{
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *keyword, const TBO_InstanceData *instance);
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase // src: PDB 1.10.155
{
  BGSKeyword **pKeywordsA; // 0x10
  unsigned int uiNumKeywords; // 0x18
};

struct TESForm : BaseFormComponent // src: PDB 1.10.155
{
  void *sourceFiles; // 0x08
  unsigned int iFormFlags; // 0x10
  unsigned int iFormID; // 0x14
  unsigned short sInGameFormFlags; // 0x18
  unsigned char cFormType; // 0x1a
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() const
  {
    T *p = nullptr;
    if (size != 0) {
      p = (T *)data;
    }
    return p;
  }

  T *end() const
  {
    T *p = nullptr;
    if (size != 0) {
      p = (T *)data + size;
    }
    return p;
  }
};

struct BGSListForm : TESForm // src: PDB 1.10.155
{
  BSTArray<TESForm *, BSTArrayHeapAllocator> ArrayOfForms; // 0x20
  BSTArray<unsigned int, BSTArrayHeapAllocator> *pScriptAddedTempFormA; // 0x38
  unsigned int iScriptAddedFormCount; // 0x40
};

// The ContainerMenu::TransferItem filter lambda's captures.  src: PDB 1.10.155
struct TransferItemCheck {
  TESForm **pobj; // 0x00
  bool *canContain; // 0x08
  const TBO_InstanceData **pinst; // 0x10
};

BGSKeywordForm *BGSKeywordForm_GetFormAsKeywordForm(TESForm *form); // BGSKeywordForm::GetFormAsKeywordForm // src: PDB 1.10.155

// src: PDB 1.10.155 (BGSListForm::ForEachInList<<lambda_d94bfea70e93c126f990a9aa31017893>>)
void BGSListForm_ForEachInList_lambda_d94bfea7(BGSListForm *pListForm, TransferItemCheck *arFunc)
{
  for (auto it = pListForm->ArrayOfForms.begin(),
           itEnd = pListForm->ArrayOfForms.end();
       it != itEnd; ++it) {
    TESForm *pForm = *it;
    if (pForm->cFormType != 4) {
      *arFunc->canContain = (*arFunc->pobj == pForm);
    } else {
      if (BGSKeywordForm_GetFormAsKeywordForm(*arFunc->pobj) != nullptr) {
        BGSKeywordForm *pKeywordForm = BGSKeywordForm_GetFormAsKeywordForm(*arFunc->pobj);
        *arFunc->canContain = pKeywordForm->HasKeyword((const BGSKeyword *)pForm, *arFunc->pinst);
      }
    }
    if (*arFunc->canContain) {
      break;
    }
  }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_d94bfea7

// @f4 0x1412689e0
namespace ns_BGSInventoryItem_ForEachStack_lambda_e684aac8 {
// addr: 0x140b01300
// src: public symbol name, PC_PDB_2019 0x140b01300

enum ForEachResult { kStop = 0, kContinue = 1 };

struct Stack {
	char pad00[0x10];
	Stack* spNextStack; // +0x10
};

struct SmallArrayUInt16 {
	uint32_t uiAllocSize : 31;
	uint32_t uiUsingInternalBuffer : 1;
	union {
		uint16_t InternalA[4];
		uint16_t* pExternal;
	} Buffer;
	uint32_t size;
};

struct Entry {
	char pad00[8];
	SmallArrayUInt16 usStackIndexA;
};

struct ItemFunctor;
extern "C" ForEachResult ContainerMenu_lambda_ddaa98aa_operator_call(const ItemFunctor* apThis, Stack& arStack, uint32_t auiStackID);

struct ItemFunctor {
	char pad00[1];
};

// captures of the barter menu stack lambda, all by reference
struct Lambda {
	const Entry& entry;
	uint32_t& uiourStackID;
	uint32_t& uiitemStackID;
	const ItemFunctor& functor;
};

struct LocalBGSInventoryItem {
	void* pObject;
	Stack* spStackData;
};

// BGSInventoryItem::ForEachStack with the barter menu stack lambda
ForEachResult BGSInventoryItem_ForEachStack_lambda_e684aac8(const LocalBGSInventoryItem* apItem, const Lambda& arFunctor)
{
	ForEachResult result = kContinue;
	Stack* s = apItem->spStackData;
	do {
		if (!s) break;
		ForEachResult res = kContinue;
		const SmallArrayUInt16& indices = arFunctor.entry.usStackIndexA;
		const uint16_t* pIndex = indices.uiUsingInternalBuffer ? indices.Buffer.InternalA : indices.Buffer.pExternal;
		if (pIndex[arFunctor.uiourStackID] == arFunctor.uiitemStackID) {
			res = ContainerMenu_lambda_ddaa98aa_operator_call(&arFunctor.functor, *s, arFunctor.uiitemStackID);
			++arFunctor.uiourStackID;
			if (res == kContinue && arFunctor.uiourStackID == arFunctor.entry.usStackIndexA.size)
				res = kStop;
		}
		++arFunctor.uiitemStackID;
		result = res;
		s = s->spNextStack;
	} while (result == kContinue);
	return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_e684aac8

// @f4 0x141268a90
namespace ns_BGSInventoryItem_ForEachStack_nsContainerMenu_BatteryCollector {
struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
    char pad18[0x20 - 0x18];
    uint32_t value;             // 0x20
};

struct Source { void* first; };

struct Target
{
    char pad00[0x18];
    Source** source;  // 0x18
    uint32_t index;             // 0x20

    Source* GetSource() const { return *source; }
};

bool PowerArmor_IsPowerArmorBattery(void* p);
void BSTArray_Add_nsContainerMenu(Target* t, uint32_t a, void* b, uint32_t c);

class List
{
public:
    char pad00[8];
    Node* head;       // 0x08

    int BGSInventoryItem_ForEachStack_nsContainerMenu_BatteryCollector(Target* t);
};

int List::BGSInventoryItem_ForEachStack_nsContainerMenu_BatteryCollector(Target* t)
{
    bool done = false;
    Node* n = head;
    while (!done)
    {
        if (!n)
        {
            done = true;
        }
        else
        {
            if (PowerArmor_IsPowerArmorBattery(t->GetSource()))
                BSTArray_Add_nsContainerMenu(t, n->value, t->GetSource(), t->index);
            ++t->index;
            n = n->next;
        }
    }
    return 1;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_nsContainerMenu_BatteryCollector

// @f4 0x141268af0
namespace ns_IsInArray_TESQuest_BSScrapArrayAllocator {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESQuest_BSScrapArrayAllocator(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESQuest_BSScrapArrayAllocator(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuest_BSScrapArrayAllocator

// @f4 0x141268b50
namespace ns_IsInArray_TESQuest_BSScrapArrayAllocator_TESQuest {
struct Listener;

struct ListenerArray
{
    void* policy;
    BSTArrayHeapAllocator storage;
    BSTArrayBase elements;

    bool IsInArray_TESQuest_BSScrapArrayAllocator_TESQuest(Listener* const& listener) const;
};

bool ListenerArray::IsInArray_TESQuest_BSScrapArrayAllocator_TESQuest(Listener* const& listener) const
{
    const uint32_t count = elements.size;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    if (count)
    {
        do
        {
            if (found != UINT32_MAX)
                break;
            if (static_cast<Listener* const*>(storage.data)[index] == listener)
                found = index;
            ++index;
        } while (index < count);
    }
    return found != UINT32_MAX;
}
}   // namespace ns_IsInArray_TESQuest_BSScrapArrayAllocator_TESQuest

// @f4 0x141268bb0
namespace ns_BSTGlobalEvent_Notify_OpenContainerMenuEventData {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
extern Source* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData[];
Manager* BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor(void* storage, void* source);
void BSTEventSource_OpenContainerMenuEventData_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_OpenContainerMenuEventData(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_OpenContainerMenuEventData_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_OpenContainerMenuEventData, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->data);
        BSTSingletonSDMBase_pinstanceS_OpenContainerMenuEventData = manager;
    }
    BSTEventSource_OpenContainerMenuEventData_Notify(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_OpenContainerMenuEventData

// @f4 0x141268c00
namespace ns_SortedInsert_unsigned_int_lambda_77cf2765_BSTSmallArrayHeapAllocator_16 {
struct SortKey
{
    uint8_t pad[0x24];
    uint8_t flags;
};

struct SortedArray
{
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
    int32_t size;
};

void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert(SortedArray* self, int index, void* value);

int SortedInsert_unsigned_int_lambda_77cf2765_BSTSmallArrayHeapAllocator_16(SortedArray* self, void* value, SortKey** key)
{
    uint32_t found = 0xffffffff;
    if (self->size == 0)
        found = 0;
    else
    {
        int lo = 0;
        int hi = self->size - 1;
        while (lo <= hi)
        {
            if (found != 0xffffffff)
                break;
            int mid = ((hi - lo) >> 1) + lo;
            int cmp = ((*key)->flags & 7) ? 1 : -1;
            if (cmp > 0)
                lo = mid + 1;
            else if (cmp < 0)
                hi = mid - 1;
            else
                found = mid;
        }
        if (found == 0xffffffff)
            found = lo;
    }
    if (found != 0xffffffff)
        BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert(self, found, value);
    return (int)found;
}
}   // namespace ns_SortedInsert_unsigned_int_lambda_77cf2765_BSTSmallArrayHeapAllocator_16

// @f4 0x141268c90
namespace ns_BSGFxObject_make_unique_ptr_Movie_48 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* BSGFxShaderFXTarget_ctor_Movie(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void BSGFxObject_make_unique_ptr_Movie_48(Holder* target, void* first, void* second)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    target->Replace(Holder(memory ? BSGFxShaderFXTarget_ctor_Movie(memory, first, second) : 0));
}
}   // namespace ns_BSGFxObject_make_unique_ptr_Movie_48

// @f4 0x141268d50
namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_ctor_ContainerMenu {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_InventoryUserUIInterfaceEntry_ctor_ContainerMenu(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_ctor_ContainerMenu

// @f4 0x141268d80
namespace ns_BSTArray_ctor_nsContainerMenu {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_nsContainerMenu: construct the array allocator and base, then return it.
void* BSTArray_ctor_nsContainerMenu(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_nsContainerMenu

// @f4 0x141268da0
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_ctor_ContainerMenu {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_ctor_ContainerMenu(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_ctor_ContainerMenu

// @f4 0x141268e20
namespace ns_TMenuFactory_ContainerMenu_g_pContainerMenuNameA_ctor {
extern unsigned char g_pContainerMenuNameA[];
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern unsigned char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer[];

void TMenuFactory_ContainerMenu_g_pContainerMenuNameA_CreateMenu();
void* UI_ctor(void*);
void UI_RegisterMenu(void*, void*, void (*)(), void*);

void* TMenuFactory_ContainerMenu_g_pContainerMenuNameA_ctor(void* object, void* object2)
{
    if (BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer == 0) {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }
    UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, g_pContainerMenuNameA, TMenuFactory_ContainerMenu_g_pContainerMenuNameA_CreateMenu, object2);
    return object;
}
}   // namespace ns_TMenuFactory_ContainerMenu_g_pContainerMenuNameA_ctor

// @f4 0x141268e80
namespace ns_nsContainerMenu_BatteryCollector_ctor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned __int64 u18;
	unsigned int u20;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* nsContainerMenu_BatteryCollector_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace ns_nsContainerMenu_BatteryCollector_ctor

// @f4 0x141268fd0
namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_dtor_ContainerMenu {
void BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_ContainerMenu(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_InventoryUserUIInterfaceEntry_dtor_ContainerMenu(void* apArg1)
{
    BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_ContainerMenu(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_InventoryUserUIInterfaceEntry_dtor_ContainerMenu

// @f4 0x141268ff0
namespace ns_BSTArray_dtor_nsContainerMenu {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_nsContainerMenu();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NsContainerMenu_BatteryCollector_DataArray::BSTArray_dtor_nsContainerMenu()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_nsContainerMenu

// @f4 0x141269030
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_dtor_ContainerMenu {
void BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_ContainerMenu(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_dtor_ContainerMenu(void* apArg1)
{
    BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_Clear_ContainerMenu(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSScrapArrayAllocator_dtor_ContainerMenu

// @f4 0x141269090
namespace ns_nsContainerMenu_BatteryCollector_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void nsContainerMenu_BatteryCollector_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::nsContainerMenu_BatteryCollector_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_nsContainerMenu_BatteryCollector_dtor

// @f4 0x141269190
namespace ns_nsContainerMenu_BatteryCollector_operator_call {
unsigned char PowerArmor_IsPowerArmorBattery(__int64);
void BSTArray_Add_nsContainerMenu(__int64, int, __int64, int);

static bool IsValid(const void* cur, const void* end)
{
    return cur != end && cur != nullptr;
}

int nsContainerMenu_BatteryCollector_operator_call(__int64 a0, __int64 a1)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned char v1012;
    __int64 v1021;
    unsigned int v1022;
    unsigned int v1023;
    __int64 v1024;
    __int64 v1025;

    *(__int64*)((char*)a0 + 24) = a1;
    *(int*)((char*)a0 + 32) = 0;
    v1004 = *(__int64*)((char*)a1 + 8);
    v1005 = a0;
    while (IsValid((const void*)v1004, 0))
    {
        v1006 = *(__int64*)((char*)v1005 + 24);
        v1007 = *(__int64*)((char*)v1006);
        v1012 = PowerArmor_IsPowerArmorBattery(v1007);
        if (v1012 != 0)
        {
            v1021 = *(__int64*)((char*)v1005 + 24);
            v1022 = *(unsigned int*)((char*)v1005 + 32);
            v1023 = *(unsigned int*)((char*)v1004 + 32);
            v1024 = *(__int64*)((char*)v1021);
            v1025 = v1005;
            BSTArray_Add_nsContainerMenu(v1025, (int)v1023, v1024, (int)v1022);
        }
        *(int*)((char*)v1005 + 32) += 1;
        v1004 = *(__int64*)((char*)v1004 + 16);
    }
    return 1;
}
}   // namespace ns_nsContainerMenu_BatteryCollector_operator_call

// @f4 0x141269200
namespace ns_nsContainerMenu_BatteryCollector_operator_call_Stack {
uint8_t PowerArmor_IsPowerArmorBattery(char*);
void BSTArray_Add_nsContainerMenu(char*, uint32_t, char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t nsContainerMenu_BatteryCollector_operator_call_Stack(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = *reinterpret_cast<char**>(value1);
    uint8_t result3 = PowerArmor_IsPowerArmorBattery(value2);
    if (result3 != 0) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x18));
        uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x20));
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x20));
        char* value7 = *reinterpret_cast<char**>(value4);
        BSTArray_Add_nsContainerMenu(arg0, value6, value7, value5);
    }
    *reinterpret_cast<uint32_t*>((arg0 + 0x20)) += 1;
    return 1;
}
}   // namespace ns_nsContainerMenu_BatteryCollector_operator_call_Stack

// @f4 0x141269250
namespace ns_nsContainerMenu_CanPickPocketAliasChecker_operator_call {
struct nsContainerMenu_CanPickPocketAliasChecker_operator_call_Data
{
    uint8_t  unk00[0x1c];
    uint32_t unkLow : 21; // 0x1c
    uint32_t bit21 : 1;
    uint32_t unkHigh : 10;
    bool IsBit21() const { return bit21 ? true : false; }
};

// Reasoned: records whether bit 21 of the data's flags is clear; returns it as 0 or 1.
struct nsContainerMenu_CanPickPocketAliasChecker_operator_call_Object
{
    uint32_t nsContainerMenu_CanPickPocketAliasChecker_operator_call(const nsContainerMenu_CanPickPocketAliasChecker_operator_call_Data* data);

    uint64_t unk00;
    bool     clear; // 0x08
};

uint32_t nsContainerMenu_CanPickPocketAliasChecker_operator_call_Object::nsContainerMenu_CanPickPocketAliasChecker_operator_call(const nsContainerMenu_CanPickPocketAliasChecker_operator_call_Data* data)
{
    clear = data->IsBit21() ? false : true;
    return clear ? 1 : 0;
}
}   // namespace ns_nsContainerMenu_CanPickPocketAliasChecker_operator_call

// @f4 0x141269270
namespace ns_nsContainerMenu_ConfirmTakeAllTheThingsCallback_operator_call {
char* InterfaceStrings_QContainerMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
void ContainerMenuBase_SetMessageBoxMode(char*, uint32_t);
extern char strTakeAllTheThings[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void nsContainerMenu_ConfirmTakeAllTheThingsCallback_operator_call(char* arg0, uint8_t arg1)
{
    if (arg1 == 0) {
        char* result1 = InterfaceStrings_QContainerMenu();
        BSUIMessageData_SendUIStringMessage(result1, 6, strTakeAllTheThings);
    }
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x10));
    ContainerMenuBase_SetMessageBoxMode(value3, 0);
}
}   // namespace ns_nsContainerMenu_ConfirmTakeAllTheThingsCallback_operator_call

// @f4 0x141269790
namespace ns_nsContainerMenu_CanPickPocketAliasChecker_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVCanPickPocketAliasChecker@nsContainerMenu@@)
namespace nsContainerMenu {
    class CanPickPocketAliasChecker : public TESObjectREFRDef::IAliasFunctor {
    public:
        virtual ~CanPickPocketAliasChecker() {}
    };
}

// src: RTTI (slot 0 of nsContainerMenu::CanPickPocketAliasChecker's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(nsContainerMenu::CanPickPocketAliasChecker* object, unsigned int flags)
{
    object->nsContainerMenu::CanPickPocketAliasChecker::~CanPickPocketAliasChecker();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_nsContainerMenu_CanPickPocketAliasChecker_scalar_deleting_dtor

// @f4 0x1412697e0
namespace ns_nsContainerMenu_ConfirmTakeAllTheThingsCallback_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IMessageBoxCallback, vtable slot 0 is its scalar deleting destructor)
class IMessageBoxCallback
{
public:
	virtual ~IMessageBoxCallback() {}

	void* nsContainerMenu_ConfirmTakeAllTheThingsCallback_scalar_deleting_dtor(unsigned int flags);
};

void* IMessageBoxCallback::nsContainerMenu_ConfirmTakeAllTheThingsCallback_scalar_deleting_dtor(unsigned int flags)
{
	this->IMessageBoxCallback::~IMessageBoxCallback();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_nsContainerMenu_ConfirmTakeAllTheThingsCallback_scalar_deleting_dtor

// @f4 0x141269830
namespace ns_ContainerMenu_scalar_deleting_dtor {
extern "C" void ContainerMenu_dtor(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *ContainerMenu_scalar_deleting_dtor(unsigned int flag);
};

void *ObjectStub::ContainerMenu_scalar_deleting_dtor(unsigned int flag)
{
    ContainerMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace ns_ContainerMenu_scalar_deleting_dtor

// @f4 0x141269870
namespace ns_OpenContainerMenuMessage_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void UIMessage_dtor(void* object);

// src: RTTI (IUIMessageData, vtable slot 0 is its scalar deleting destructor)
class IUIMessageData
{
public:
	virtual ~IUIMessageData() { UIMessage_dtor(this); }

	void* OpenContainerMenuMessage_scalar_deleting_dtor(unsigned int flags);
};

void* IUIMessageData::OpenContainerMenuMessage_scalar_deleting_dtor(unsigned int flags)
{
	this->IUIMessageData::~IUIMessageData();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_OpenContainerMenuMessage_scalar_deleting_dtor

// @f4 0x141269990
namespace ns_BSTArray_AddUninitialized_nsContainerMenu {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NsContainerMenu_BatteryCollector_DataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(nsContainerMenu::BatteryCollector::Data) */);
}
}   // namespace ns_BSTArray_AddUninitialized_nsContainerMenu

// @f4 0x1412699d0
namespace ns_BSTArray_AddUninitialized_ContainerMenu {
struct InventoryUserUIInterfaceEntry;  // InventoryUserUIInterfaceEntry
class ScrapHeap;

// BSTArray<InventoryUserUIInterfaceEntry, BSScrapArrayAllocator>
struct InventoryUserUIInterfaceEntryArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InventoryUserUIInterfaceEntryArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(InventoryUserUIInterfaceEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ContainerMenu

// @f4 0x141269a10
namespace ns_ContainerMenu_CanTransferItem {
unsigned char ContainerMenu_IsPlantedExplosiveWeapon();

bool ContainerMenu_CanTransferItem()
{
    unsigned char result = ContainerMenu_IsPlantedExplosiveWeapon();
    return result == 0;
}
}   // namespace ns_ContainerMenu_CanTransferItem

// @f4 0x141269a30
namespace ns_BSTArray_Clear_nsContainerMenu {
struct NsContainerMenu_BatteryCollector_Data;  // nsContainerMenu::BatteryCollector::Data

// BSTArray<nsContainerMenu::BatteryCollector::Data, BSTArrayHeapAllocator>
struct NsContainerMenu_BatteryCollector_DataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NsContainerMenu_BatteryCollector_DataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_nsContainerMenu

// @f4 0x141269c30
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert {
// The allocator of a small array.  src: RTTI (class key of the allocator functor)
// The sign bit of the capacity selects the block stored in the object itself.
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData()
    {
        return (static_cast<uint32_t>(capacity) & 0x80000000u) != 0 ? static_cast<void*>(local) : data;
    }

    uint32_t GetCapacity() const
    {
        return static_cast<uint32_t>(capacity) & 0x7FFFFFFFu;
    }

    int32_t capacity;
    union
    {
        void* data;
        char local[N];
    };
};

typedef uint32_t Element;

// Shared insert helper: makes room for one element at index and moves the tail.
bool BSTArrayBase_InsertUninitialized(void* base,
                   const BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >& functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct SmallArray
{
    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase base;
};

// BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert: inserts one element at the given index and reports success.
bool BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert(SmallArray* self, uint32_t index, const Element& value)
{
    bool result = BSTArrayBase_InsertUninitialized(&self->base,
                                BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> >(&self->allocator),
                                self->allocator.GetData(), self->allocator.GetCapacity(), index,
                                static_cast<uint32_t>(sizeof(Element)));
    if (result)
    {
        Element* slot = static_cast<Element*>(self->allocator.GetData()) + index;
        if (slot)
            *slot = value;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Insert

// @f4 0x141269cd0
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_InsertUninitialized {
// Inline-capacity allocator: the count's high bit says the block is the inline buffer.
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    int32_t count;      // 0x00
    int32_t unused;     // 0x04
    union
    {
        void* block;    // 0x08
        char  inlineData[N];
    };
};

struct Element
{
    uint8_t data[4];
};

// The allocator followed by the element count it backs.
struct InlineArray
{
    BSTSmallArrayHeapAllocator<16> allocator;
    BSTArrayBase                   base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   const void* items, uint32_t count, uint32_t index, uint32_t itemSize);

void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_InsertUninitialized(InlineArray* array, uint32_t index)
{
    uint32_t count = (uint32_t)array->allocator.count & 0x7fffffffu;

    const void* items;
    if (array->allocator.count < 0)
    {
        items = array->allocator.inlineData;
    }
    else
    {
        items = array->allocator.block;
    }

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > allocator(&array->allocator);

    BSTArrayBase_InsertUninitialized(&array->base, allocator, items, count, index, sizeof(Element));
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_InsertUninitialized

// @f4 0x141269d20
namespace ns_BSTEventSource_OpenContainerMenuEventData_Notify {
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

    void BSTEventSource_OpenContainerMenuEventData_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_OpenContainerMenuEventData_Notify(const UnknownEvent* event)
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
}   // namespace ns_BSTEventSource_OpenContainerMenuEventData_Notify

// @f4 0x142ac78e0
namespace ns_init_DEG_15_ContainerMenu {
extern float DEG_1_ContainerMenu;
extern float real_41700000;
extern float DEG_15_ContainerMenu;

void init_DEG_15_ContainerMenu()
{
	DEG_15_ContainerMenu = real_41700000 * DEG_1_ContainerMenu;
}
}   // namespace ns_init_DEG_15_ContainerMenu

// @f4 0x142ac7900
namespace ns_init_DEG_1_ContainerMenu {
extern float DEG_TO_RAD_ContainerMenu;
extern float DEG_1_ContainerMenu;

void init_DEG_1_ContainerMenu()
{
    DEG_1_ContainerMenu = DEG_TO_RAD_ContainerMenu;
}
}   // namespace ns_init_DEG_1_ContainerMenu

// @f4 0x142ac7920
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ContainerMenu {
extern unsigned char EmptyIdentifierSC_ContainerMenu[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ContainerMenu()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ContainerMenu, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ContainerMenu

// @f4 0x142ac7930
namespace ns_init_bhkConvert_fBS2HkScaleSC_ContainerMenu {
extern float fHk2BSScaleSC_ContainerMenu;
extern float fBS2HkScaleSC_ContainerMenu;

float init_bhkConvert_fBS2HkScaleSC_ContainerMenu()
{
    fBS2HkScaleSC_ContainerMenu = 1.0f / fHk2BSScaleSC_ContainerMenu;
    return 1.0f / fHk2BSScaleSC_ContainerMenu;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ContainerMenu

// @f4 0x142ac7950
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ContainerMenu {
extern float DEG_15_ContainerMenu;
extern float fMaxAngleToConsiderForwardC_ContainerMenu;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ContainerMenu()
{
    fMaxAngleToConsiderForwardC_ContainerMenu = DEG_15_ContainerMenu;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ContainerMenu

// @f4 0x142ac7970
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenu {
extern float DEG_15_ContainerMenu;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenu;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenu()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenu = DEG_15_ContainerMenu;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ContainerMenu

// @f4 0x142ac7a00
namespace ns_init_Movement_Constants_fSmallAngleS_ContainerMenu {
extern float DEG_1_ContainerMenu;
extern float fSmallAngleS_ContainerMenu;

void init_Movement_Constants_fSmallAngleS_ContainerMenu()
{
    fSmallAngleS_ContainerMenu = DEG_1_ContainerMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ContainerMenu

// @f4 0x142ac7a20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ContainerMenu {
extern float DEG_1_ContainerMenu;
extern float fSmallAngleSpeedS_ContainerMenu;

void init_Movement_Constants_fSmallAngleSpeedS_ContainerMenu()
{
    fSmallAngleSpeedS_ContainerMenu = DEG_1_ContainerMenu;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ContainerMenu

// @f4 0x142ac7a40
namespace ns_init_g_ContainerMenuFactory {
extern void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern char BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_ContainerMenu_g_pContainerMenuNameA_CreateMenu();

uint64_t init_g_ContainerMenuFactory()
{
    if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer)
    {
        BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer = UI_ctor(&BSTSingletonSDMOpStaticBuffer_UI_QBuffer_cBuffer);
    }

    return UI_RegisterMenu(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer, "ContainerMenu", (void*)&TMenuFactory_ContainerMenu_g_pContainerMenuNameA_CreateMenu, 0);
}
}   // namespace ns_init_g_ContainerMenuFactory

// @f4 0x142ac7a80
namespace ns_init_nsContainerMenu_strSwitchLeft {
class BSFixedString;

extern BSFixedString nsContainerMenu_strSwitchLeft;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsContainerMenu_strSwitchLeft();
extern int atexit_atonexit(void (*cleanup)());

void init_nsContainerMenu_strSwitchLeft()
{
    BSFixedString_ctor_char(&nsContainerMenu_strSwitchLeft, "Switch Left");
    atexit_atonexit(atexit_nsContainerMenu_strSwitchLeft);
}
}   // namespace ns_init_nsContainerMenu_strSwitchLeft

// @f4 0x142ac7ab0
namespace ns_init_nsContainerMenu_strSwitchRight {
class BSFixedString;

extern BSFixedString nsContainerMenu_strSwitchRight;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsContainerMenu_strSwitchRight();
extern int atexit_atonexit(void (*cleanup)());

void init_nsContainerMenu_strSwitchRight()
{
    BSFixedString_ctor_char(&nsContainerMenu_strSwitchRight, "Switch Right");
    atexit_atonexit(atexit_nsContainerMenu_strSwitchRight);
}
}   // namespace ns_init_nsContainerMenu_strSwitchRight

// @f4 0x142ac7ae0
namespace ns_init_nsContainerMenu_strTakeAllTheThings {
class BSFixedString;

extern BSFixedString strTakeAllTheThings;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_nsContainerMenu_strTakeAllTheThings();
extern int atexit_atonexit(void (*cleanup)());

void init_nsContainerMenu_strTakeAllTheThings()
{
    BSFixedString_ctor_char(&strTakeAllTheThings, "Take All");
    atexit_atonexit(atexit_nsContainerMenu_strTakeAllTheThings);
}
}   // namespace ns_init_nsContainerMenu_strTakeAllTheThings

// @f4 0x142ac7b70
namespace ns_init_bhkConvert_vBS2HkScaleSC_ContainerMenu {
extern float fBS2HkScaleSC_ContainerMenu;
extern float vBS2HkScaleSC_ContainerMenu;
extern float vBS2HkScaleSC_m128_f32_1_ContainerMenu;
extern float vBS2HkScaleSC_m128_f32_2_ContainerMenu;

void init_bhkConvert_vBS2HkScaleSC_ContainerMenu()
{
	vBS2HkScaleSC_ContainerMenu = fBS2HkScaleSC_ContainerMenu;
	vBS2HkScaleSC_m128_f32_1_ContainerMenu = fBS2HkScaleSC_ContainerMenu;
	vBS2HkScaleSC_m128_f32_2_ContainerMenu = fBS2HkScaleSC_ContainerMenu;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ContainerMenu

// @f4 0x142ac7ba0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ContainerMenu {
extern float fHk2BSScaleSC_ContainerMenu;
extern float vHk2BSScaleSC_ContainerMenu;
extern float vHk2BSScaleSC_m128_f32_1_ContainerMenu;
extern float vHk2BSScaleSC_m128_f32_2_ContainerMenu;

void init_bhkConvert_vHk2BSScaleSC_ContainerMenu()
{
	vHk2BSScaleSC_ContainerMenu = fHk2BSScaleSC_ContainerMenu;
	vHk2BSScaleSC_m128_f32_1_ContainerMenu = fHk2BSScaleSC_ContainerMenu;
	vHk2BSScaleSC_m128_f32_2_ContainerMenu = fHk2BSScaleSC_ContainerMenu;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ContainerMenu

// @f4 0x142bf0f10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ContainerMenu {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ContainerMenu

// @f4 0x142bf0fd0
namespace ns_atexit_fPackratRatio {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fPackratRatio;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPackratRatio:Interface" (the key of the setting at fPackratRatio)
void DestroyINISetting_fPackratRatio_Interface()
{
	fPackratRatio = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPackratRatio));
	Setting_dtor(&fPackratRatio);
}
}   // namespace ns_atexit_fPackratRatio

// @f4 0x142bf1010
namespace ns_atexit_nsContainerMenu_strSwitchLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsContainerMenu_strSwitchLeft;
void BSFixedString_dtor(void *object);

void atexit_nsContainerMenu_strSwitchLeft() { BSFixedString_dtor(&nsContainerMenu_strSwitchLeft); }
}   // namespace ns_atexit_nsContainerMenu_strSwitchLeft

// @f4 0x142bf1020
namespace ns_atexit_nsContainerMenu_strSwitchRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nsContainerMenu_strSwitchRight;
void BSFixedString_dtor(void *object);

void atexit_nsContainerMenu_strSwitchRight() { BSFixedString_dtor(&nsContainerMenu_strSwitchRight); }
}   // namespace ns_atexit_nsContainerMenu_strSwitchRight

// @f4 0x142bf1030
namespace ns_atexit_nsContainerMenu_strTakeAllTheThings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strTakeAllTheThings;
void BSFixedString_dtor(void *object);

void atexit_nsContainerMenu_strTakeAllTheThings() { BSFixedString_dtor(&strTakeAllTheThings); }
}   // namespace ns_atexit_nsContainerMenu_strTakeAllTheThings
