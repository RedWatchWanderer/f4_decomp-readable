// Functions of shared/tesforms/world/BGSLoadedReferenceCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <intrin.h>
#include "shared/ArrayCount.h"
#include "shared/BGSObjectInstance.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/Bucket.h"
#include "NiPoint3A.h"
#include "BaseFormComponent.h"
#include "BSTSingletonImplicit.h"
#include "types/DoorTeleportData.h"
#include "types/TESContainer.h"
#include "types/LoadedReferenceMap.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "types/LOADED_REF_DATA.h"
#include "types/ContainerObject.h"
#include "enums/BSContainer.h"
#include "types/TBO_InstanceData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTScatterTableBase_unsigned_int_BSPointerHandle_TESObjectREFR.h"
#include "layout/HandleListHead_HandleList.h"

// @f4 0x140379940  bsmain/BSModelDB.h:365
namespace ns_BGSLoadedReferenceCollection_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSLoadedReferenceCollection_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_3763db3e_ctor

// @f4 0x140379960  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSLoadedReferenceCollection_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::BGSLoadedReferenceCollection_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x1403799a0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:36
namespace ns_LoadedReferenceMap_ctor {
extern const char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR[];

// BSReadWriteLock::BSReadWriteLock  // src: PC_PDB_2019 0x141b10910
struct BSReadWriteLock : BSSpinLock
{
    BSReadWriteLock() throw();
};

struct LoadedReferenceMap
{
    LoadedReferenceMap() throw();

    BSReadWriteLock Lock;
    uint32_t pad08;
    uint32_t pad0c;
    uint32_t pad10;
    uint32_t ReferenceMap_uiSize;
    uint32_t ReferenceMap_uiFree;
    uint32_t ReferenceMap_uiLastFree;
    const char* ReferenceMap_pTerminator;
    uint64_t pad28;
    void* ReferenceMap_pTable;
};

// src: PC_PDB_2019 0x1403799a0
LoadedReferenceMap::LoadedReferenceMap() throw()
{
    ReferenceMap_uiSize = 0;
    ReferenceMap_uiFree = 0;
    ReferenceMap_uiLastFree = 0;
    ReferenceMap_pTerminator = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR;
    ReferenceMap_pTable = 0;
}
}   // namespace ns_LoadedReferenceMap_ctor

// @f4 0x1403799e0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:40
namespace ns_LoadedReferenceMap_dtor {
extern "C" void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(void* self, void* a);
extern "C" void BSTScatterTableBase_dtor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(void* self);

struct LoadedReferenceMap {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t ReferenceMap_uiSize;
    uint32_t ReferenceMap_uiFree;
    uint32_t ReferenceMap_uiLastFree;
    uint8_t unk20[0x10];
    void* ReferenceMap_pTable;
};

extern "C" void LoadedReferenceMap_dtor(LoadedReferenceMap* self)
{
    void* rbx = self->ReferenceMap_pTable;
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 0x10;
    if (rbx != nullptr) {
        uint32_t edi = *reinterpret_cast<uint32_t*>(rsi + 4);
        if (edi != 0) {
            uint64_t rbp = 0;
            do {
                --edi;
                if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) != nullptr) {
                    BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(rbx, reinterpret_cast<uint8_t*>(rbx) + 4);
                    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rbx) + 8) = nullptr;
                }
                rbx = reinterpret_cast<uint8_t*>(rbx) + 0x10;
            } while (edi != 0);
        }
    } else {
        *reinterpret_cast<uint32_t*>(rsi + 4) = 0;
    }
    uint32_t eax = *reinterpret_cast<uint32_t*>(rsi + 4);
    *reinterpret_cast<uint32_t*>(rsi + 8) = eax;
    *reinterpret_cast<uint32_t*>(rsi + 0xc) = eax;
    BSTScatterTableBase_dtor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(rsi);
}
}   // namespace ns_LoadedReferenceMap_dtor

// @f4 0x140379c30  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:246
namespace ns_FindObjectIterator_ctor_ENUM_FORM_ID {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* obj);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct FindObjectIterator {
    uint32_t eFormType;
    uint32_t unk04;
    uint64_t pObject;
    uint32_t hActivatingRef;
    uint32_t hCurrentRef;
    uint32_t fCurrentDistanceSquared;
    uint32_t unk1c;
    uint64_t ObjectArray_pScrapHeap;
    uint64_t ObjectArray_pBuffer;
    uint32_t ObjectArray_uiAllocSize;
    uint8_t unk34[4];
    uint8_t unk38[8];
    uint32_t SearchCenter_x;
    uint32_t SearchCenter_y;
    uint32_t SearchCenter_z;
    float fSearchRadius;
};

extern "C" FindObjectIterator* FindObjectIterator_ctor_ENUM_FORM_ID(FindObjectIterator* self, uint32_t aeFormType, TESObjectREFR* apActivatingRef, void* arSearchCenter, float f)
{
    self->eFormType = aeFormType;
    uint64_t zero = 0;
    self->pObject = zero;
    (&self->hActivatingRef)[0] = 0;
    self->hCurrentRef = 0;
    self->fCurrentDistanceSquared = 0xff7fffff;
    self->ObjectArray_pScrapHeap = zero;
    self->ObjectArray_pBuffer = zero;
    self->ObjectArray_uiAllocSize = 0;
    BSTArrayBase_ctor(&self->unk38[0]);
    self->SearchCenter_x = *reinterpret_cast<uint32_t*>(arSearchCenter);
    self->SearchCenter_y = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(arSearchCenter) + 4);
    (&self->SearchCenter_z)[0] = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(arSearchCenter) + 8);
    self->fSearchRadius = f;
    uint32_t eax;
    if (apActivatingRef != nullptr && (apActivatingRef->m_uiRefCount & 0x3ffU) == 0) {
        eax = BSUntypedPointerHandle_21_5_hNull;
    } else {
        uint32_t out;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&out, apActivatingRef);
        eax = out;
    }
    (&self->hActivatingRef)[0] = eax;
    return self;
}
}   // namespace ns_FindObjectIterator_ctor_ENUM_FORM_ID

// @f4 0x140379cd0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:256
namespace ns_FindObjectIterator_ctor_TESBoundObject {
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

class TESForm {
public:
    void* vtable;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// A 32-bit handle to a reference.  src: modding community (ObjectRefHandle)
class BSPointerHandle_TESObjectREFR {
public:
    BSPointerHandle_TESObjectREFR() : iBits(0) {}
    uint32_t iBits;
};

extern BSPointerHandle_TESObjectREFR BSUntypedPointerHandle_21_5_hNull;

BSPointerHandle_TESObjectREFR BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* ref);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Returns the handle of ref, or the invalid handle when ref has no handle yet.
inline BSPointerHandle_TESObjectREFR GetHandle(TESObjectREFR* ref) {
    if (ref && (ref->m_uiRefCount & 0x3FF) == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
}

// A BSScrapArray: the allocator first, then the element count.
struct BSScrapArray {
    BSScrapArray() { allocator.heap = 0; allocator.data = 0; allocator.capacity = 0; BSTArrayBase_ctor(&base); }
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// A form with a target reference, a position and a radius.  src: reasoned name (the fields it holds)
struct FindObjectIterator {
    FindObjectIterator(TESForm* form, TESObjectREFR* ref, const NiPoint3& position, float radius);
    uint32_t eFormType;
    TESForm* pObject;
    BSPointerHandle_TESObjectREFR hActivatingRef;
    uint32_t hCurrentRef;
    float fCurrentDistanceSquared;
    BSScrapArray ObjectArray;
    NiPoint3 SearchCenter;
    float fSearchRadius;
};

FindObjectIterator::FindObjectIterator(TESForm* form, TESObjectREFR* apActivatingRef, const NiPoint3& position, float radius)
    : eFormType(form->cFormType), pObject(form), hCurrentRef(0), fCurrentDistanceSquared(-3.402823466e+38F), SearchCenter(position), fSearchRadius(radius) {
    hActivatingRef = GetHandle(apActivatingRef);
}
}   // namespace ns_FindObjectIterator_ctor_TESBoundObject

// @f4 0x140379db0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:270
namespace ns_FindObjectIterator_operator_call {
struct FindObjectIterator;
struct BGSInventoryItem;
struct TESBoundObject;

struct FindObjectIterator
{
    int eFormType;
    void* pObject;
    uint8_t pad4[0x4];
};

struct BGSInventoryItem
{
    TESBoundObject* pObject;
};

struct TESBoundObject
{
    uint8_t pad0[0x1a];
    unsigned char cFormType;
};

struct StackObj20
{
    void* bnullInstanceData;
    void* __this;
    void* arItem;
};

extern "C" uint8_t BGSInventoryItem_CanBePickedUp(void*);
extern "C" int BGSInventoryItem_ForEachStack_lambda_abbeec9d(void*, void*);

static inline void Help_1(StackObj20& tmp2, FindObjectIterator*& apArg1, unsigned char& bnullInstanceData, BGSInventoryItem*& apArg2)
{
    (&tmp2.__this)[0] = apArg1;
    tmp2.bnullInstanceData = &bnullInstanceData;
    tmp2.arItem = apArg2;
}

int FindObjectIterator_operator_call(FindObjectIterator* apArg1, BGSInventoryItem* arItem)
{
    unsigned char bnullInstanceData;
    StackObj20 tmp2;
    unsigned char result = BGSInventoryItem_CanBePickedUp(arItem);
    if (result != 0)
    {
        void* pObject = apArg1->pObject;
        TESBoundObject* pItem = arItem->pObject;
        uint32_t matches = false;
        if (pObject != 0)
        {
            matches = pItem == pObject;
        }
        else
        {
            auto t1 = pItem->cFormType;
            matches = t1 == ((&apArg1->eFormType)[0]);
        }
        if ((uint8_t)matches)
        {
            bnullInstanceData = 0;
            Help_1(tmp2, apArg1, bnullInstanceData, arItem);
            BGSInventoryItem_ForEachStack_lambda_abbeec9d(arItem, &tmp2);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_FindObjectIterator_operator_call

// @f4 0x140379e30  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:69
namespace ns_BGSLoadedReferenceCollection_ctor {
// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end mark of the collection's maps (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR;
// A hash map of loaded references with its own lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct LoadedReferenceMap {
    BSReadWriteLock lock;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR> map;
};

// The references loaded around the player, by kind.  src: PC_PDB_2019 (class name and layout)
class BGSLoadedReferenceCollection {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLoadedReferenceCollection();

    LoadedReferenceMap ItemsMap;                // +000
    LoadedReferenceMap WeaponsMap;              // +038
    LoadedReferenceMap AmmoMap;                 // +070
    LoadedReferenceMap ContainersMap;           // +0A8
    LoadedReferenceMap ActorsMap;               // +0E0
    LoadedReferenceMap AttractionMap;           // +118
    LoadedReferenceMap TeleportDoorMap;         // +150
    LoadedReferenceMap FurnitureMap;            // +188
    LoadedReferenceMap IdleMarkerMap;           // +1C0
    LoadedReferenceMap MovableStaticsMap;       // +1F8
    LoadedReferenceMap HeadtrackTargetsMap;     // +230
    LoadedReferenceMap PoweredItemsMap;         // +268
    LoadedReferenceMap DestructibleObjectsMap;  // +2A0
};

// Builds the collection with thirteen empty maps.
// src: PC_PDB_2019 0x140379e30
BGSLoadedReferenceCollection::BGSLoadedReferenceCollection()
{
}
}   // namespace ns_BGSLoadedReferenceCollection_ctor

// @f4 0x14037a020  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:75
namespace ns_BGSLoadedReferenceCollection_dtor {
struct Member38
{
	char data[0x38];
};

struct Member70
{
	char data[0x38];
};

struct Membera8
{
	char data[0x38];
};

struct Membere0
{
	char data[0x38];
};


struct LoadedReferenceMap
{
	char data[0x38];
};

struct Member188
{
	char data[0x38];
};

struct Member1c0
{
	char data[0x38];
};

struct Member1f8
{
	char data[0x38];
};

struct Member230
{
	char data[0x38];
};

struct Member268
{
	char data[0x38];
};

struct Member2a0
{
	char data[0x8];
};

struct BGSLoadedReferenceCollection
{
	char pad00[0x38];
	Member38 WeaponsMap;
	Member70 AmmoMap;
	Membera8 ContainersMap;
	Membere0 ActorsMap;
	LoadedReferenceMap AttractionMap;
	LoadedReferenceMap TeleportDoorMap;
	Member188 FurnitureMap;
	Member1c0 IdleMarkerMap;
	Member1f8 MovableStaticsMap;
	Member230 HeadtrackTargetsMap;
	Member268 PoweredItemsMap;
	Member2a0 DestructibleObjectsMap;
};
void LoadedReferenceMap_dtor(void* apThis);

void BGSLoadedReferenceCollection_dtor(BGSLoadedReferenceCollection* apThis)
{
	LoadedReferenceMap_dtor(&apThis->DestructibleObjectsMap);
	LoadedReferenceMap_dtor(&apThis->PoweredItemsMap);
	LoadedReferenceMap_dtor(&apThis->HeadtrackTargetsMap);
	LoadedReferenceMap_dtor(&apThis->MovableStaticsMap);
	LoadedReferenceMap_dtor(&apThis->IdleMarkerMap);
	LoadedReferenceMap_dtor(&apThis->FurnitureMap);
	LoadedReferenceMap_dtor(&apThis->TeleportDoorMap);
	LoadedReferenceMap_dtor(&apThis->AttractionMap);
	LoadedReferenceMap_dtor(&apThis->ActorsMap);
	LoadedReferenceMap_dtor(&apThis->ContainersMap);
	LoadedReferenceMap_dtor(&apThis->AmmoMap);
	LoadedReferenceMap_dtor(&apThis->WeaponsMap);
	LoadedReferenceMap_dtor(apThis);
}
}   // namespace ns_BGSLoadedReferenceCollection_dtor

// @f4 0x14037a170  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:87
namespace ns_BGSLoadedReferenceCollection_Destroy {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
class BGSLoadedReferenceCollection;
extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BGSLoadedReferenceCollection_dtor(void*);

void BGSLoadedReferenceCollection_Destroy()
{
    void* value = pLoadedReferenceCollection;
    if (value != 0) {
        BGSLoadedReferenceCollection_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    }
    pLoadedReferenceCollection = 0;
}
}   // namespace ns_BGSLoadedReferenceCollection_Destroy

// @f4 0x14037a1d0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:124
namespace ns_BGSLoadedReferenceCollection_AddReference {
// Per-thread marker naming the kind of object currently being authored.
extern __declspec(thread) int etMemContextS;

class TESObjectREFR;


// src: PDB 1.10.155
struct OBJ_REFR
{
    NiPoint3A angle;                 // 0x00
    NiPoint3A location;              // 0x10
    TESObjectREFR* pObjectReference; // 0x20
};


// The in-game flags of a form; bit 0x20 marks a reference the collection tracks as an
// attraction.  src: PDB 1.10.155 (16-bit flags member at 0x18)
union InGameFormFlags
{
    uint16_t flags;
    struct
    {
        unsigned char unk00 : 5;
        unsigned char bAttraction : 1; // 0x20
        unsigned char unk01 : 2;
    };
};

// src: PDB 1.10.155, slot order src: CommonLibF4
class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual bool FindInFileFast();
    virtual bool CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual bool GetKnown();
    virtual bool GetRandomAnim();
    virtual bool GetPlayable();
    virtual bool IsHeadingMarker();
    virtual bool IsHeadtrackMarker();

    // members
    TESFileArray* SourceFiles;        // 0x08
    uint32_t iFormFlags;       // 0x10
    uint32_t iFormID;          // 0x14
    InGameFormFlags sInGameFormFlags; // 0x18
    uint8_t cFormType;                          // 0x1A
};

// src: PDB 1.10.155
class TESObjectREFR : public TESForm
{
public:
    uint8_t pad0[0xa0]; // 0x20
    OBJ_REFR data;      // 0xc0
};

// One collection of loaded references.  src: PDB 1.10.155
struct LoadedReferenceMap
{
    uint8_t pad0[0x38];
};

// src: PDB 1.10.155
struct BGSLoadedReferenceCollection
{
    LoadedReferenceMap ItemsMap;             // 0x000
    LoadedReferenceMap WeaponsMap;           // 0x038
    LoadedReferenceMap AmmoMap;              // 0x070
    LoadedReferenceMap ContainersMap;        // 0x0a8
    LoadedReferenceMap ActorsMap;            // 0x0e0
    LoadedReferenceMap AttractionMap;        // 0x118
    LoadedReferenceMap TeleportDoorMap;      // 0x150
    LoadedReferenceMap FurnitureMap;         // 0x188
    LoadedReferenceMap IdleMarkerMap;        // 0x1c0
    LoadedReferenceMap MovableStaticsMap;    // 0x1f8
    LoadedReferenceMap HeadtrackTargetsMap;  // 0x230
    LoadedReferenceMap PoweredItemsMap;      // 0x268
    LoadedReferenceMap DestructibleObjectsMap; // 0x2a0

    void AddReference(TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x14014f1f0 TESContainer::ContainerCanHoldType
bool TESContainer_ContainerCanHoldType(uint32_t aFormType);
// src: PC_PDB_2019 0x140379a70 LoadedReferenceMap::AddReference
void LoadedReferenceMap_AddReference(LoadedReferenceMap* apMap, TESObjectREFR* apRef);
// src: PC_PDB_2019 0x14037a440 BGSLoadedReferenceCollection::GetFormTypeMap
LoadedReferenceMap* BGSLoadedReferenceCollection_GetFormTypeMap(BGSLoadedReferenceCollection* self, uint32_t aFormType);
// src: PC_PDB_2019 0x14037a9a0 IsPoweredItem
bool IsPoweredItem(TESObjectREFR* apRef);
// src: PC_PDB_2019 0x14047fc20 TESObjectREFR::GetTeleport
void* TESObjectREFR_GetTeleport(TESObjectREFR* apRef);

// Saves the thread's object marker and sets the reference marker for the scope.
struct MarkerScope
{
    int saved;
    MarkerScope() : saved(etMemContextS) { etMemContextS = 0x56; }
};

// src: PC_PDB_2019 0x14037a1d0
void BGSLoadedReferenceCollection::AddReference(TESObjectREFR* apRef)
{
    MarkerScope marker;

    uint32_t eformType = apRef->data.pObjectReference->cFormType;

    if (TESContainer_ContainerCanHoldType(eformType))
        LoadedReferenceMap_AddReference(&ItemsMap, apRef);

    LoadedReferenceMap* prefMap = BGSLoadedReferenceCollection_GetFormTypeMap(this, eformType);
    if (prefMap != nullptr)
        LoadedReferenceMap_AddReference(prefMap, apRef);

    if (eformType == 0x20) // kDOOR
    {
        if (TESObjectREFR_GetTeleport(apRef) != nullptr)
            LoadedReferenceMap_AddReference(&TeleportDoorMap, apRef);
    }
    else if (eformType == 0x26) // kMSTT
    {
        LoadedReferenceMap_AddReference(&MovableStaticsMap, apRef);
    }

    TESObjectREFR* pActor = apRef->cFormType == ACHR_ID ? apRef : nullptr; // kACHR
    unsigned char inGameFlags = (unsigned char)(apRef->sInGameFormFlags.flags >> 5);
    if (pActor == nullptr && (inGameFlags & 1) != 0)
        LoadedReferenceMap_AddReference(&AttractionMap, apRef);

    if (apRef->data.pObjectReference->IsHeadtrackMarker())
        LoadedReferenceMap_AddReference(&HeadtrackTargetsMap, apRef);

    if (IsPoweredItem(apRef))
        LoadedReferenceMap_AddReference(&PoweredItemsMap, apRef);

    if (((apRef->iFormFlags >> 24) & 1) != 0)
        LoadedReferenceMap_AddReference(&DestructibleObjectsMap, apRef);

    etMemContextS = marker.saved;
}
}   // namespace ns_BGSLoadedReferenceCollection_AddReference

// @f4 0x14037a320  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:180
namespace ns_BGSLoadedReferenceCollection_RemoveReference {
// addr: 0x14037a320
// src: reasoned from PC_PDB_2019 0x14037a320

// The form-type discriminator carried by a form at offset 0x1a.
enum ENUM_FORM_ID : int
{
    kFormType_Door = 0x20,
    kFormType_MovableStatic = 0x26,
    kFormType_Activator = 0x41,
};

class TESObjectREFR;
struct TESForm;

// The slots the collection reaches through the base object's vtable.
struct TESFormVTable
{
    void* reserved[31];
    bool (*isHeadtrackTarget)(TESForm* self);
};

struct TESForm
{
    TESFormVTable* vtable;      // 0x00
    char pad08[0x13 - 0x08];
    uint8_t flags13;            // 0x13
    char pad14[0x18 - 0x14];
    uint16_t flags18raw;        // 0x18
    uint8_t formType;           // 0x1a
    bool HasAttraction() const { return ((flags18raw >> 5) & 1) != 0; }
    char pad1b[0xc0 - 0x1b];
};

struct OBJ_REFR
{
    char pad0[0x20];
    TESForm* pObjectReference;            // 0x20 (absolute 0xe0 in the reference)
};

class TESObjectREFR
{
public:
    TESForm base;
    OBJ_REFR data;
    char padF0[0x100 - 0xf0];

};


class BGSLoadedReferenceCollection
{
public:
    LoadedReferenceMap ItemsMap;
    LoadedReferenceMap WeaponsMap;
    LoadedReferenceMap AmmoMap;
    LoadedReferenceMap ContainersMap;
    LoadedReferenceMap ActorsMap;
    LoadedReferenceMap AttractionMap;
    LoadedReferenceMap TeleportDoorMap;
    LoadedReferenceMap FurnitureMap;
    LoadedReferenceMap IdleMarkerMap;
    LoadedReferenceMap MovableStaticsMap;
    LoadedReferenceMap HeadtrackTargetsMap;
    LoadedReferenceMap PoweredItemsMap;
    LoadedReferenceMap DestructibleObjectsMap;

    void BGSLoadedReferenceCollection_RemoveReference(TESObjectREFR* apRef);
};

bool TESContainer_ContainerCanHoldType(ENUM_FORM_ID type);
bool LoadedReferenceMap_RemoveReference(LoadedReferenceMap* map, TESObjectREFR* ref);
LoadedReferenceMap* BGSLoadedReferenceCollection_GetFormTypeMap(BGSLoadedReferenceCollection* self, ENUM_FORM_ID type);
DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR* ref);
bool IsPoweredItem(TESObjectREFR* apRef);

// src: PC_PDB_2019 0x14037a320
void BGSLoadedReferenceCollection::BGSLoadedReferenceCollection_RemoveReference(TESObjectREFR* apRef)
{
    ENUM_FORM_ID eformType = static_cast<ENUM_FORM_ID>(apRef->data.pObjectReference->formType);

    if (TESContainer_ContainerCanHoldType(eformType))
        LoadedReferenceMap_RemoveReference(&ItemsMap, apRef);

    if (LoadedReferenceMap* prefMap = BGSLoadedReferenceCollection_GetFormTypeMap(this, eformType))
        LoadedReferenceMap_RemoveReference(prefMap, apRef);

    if (eformType == kFormType_Door)
    {
        if (TESObjectREFR_GetTeleport(apRef))
            LoadedReferenceMap_RemoveReference(&TeleportDoorMap, apRef);
    }
    else if (eformType == MSTT_ID)
    {
        LoadedReferenceMap_RemoveReference(&MovableStaticsMap, apRef);
    }

    if (apRef->base.HasAttraction() &&
        !(apRef->base.formType == kFormType_Activator ? apRef : nullptr))
        LoadedReferenceMap_RemoveReference(&AttractionMap, apRef);

    if (apRef->data.pObjectReference->vtable->isHeadtrackTarget(apRef->data.pObjectReference))
        LoadedReferenceMap_RemoveReference(&HeadtrackTargetsMap, apRef);

    if (IsPoweredItem(apRef))
        LoadedReferenceMap_RemoveReference(&PoweredItemsMap, apRef);

    if (apRef->base.flags13 & 1)
        LoadedReferenceMap_RemoveReference(&DestructibleObjectsMap, apRef);
}
}   // namespace ns_BGSLoadedReferenceCollection_RemoveReference

// @f4 0x14037a440  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:222
namespace ns_BGSLoadedReferenceCollection_GetFormTypeMap {
void* BGSLoadedReferenceCollection_GetFormTypeMap(char* self, int32_t aeFormType) {
    void* pmap = 0;
    switch (aeFormType) {
    case AMMO_ID:
        pmap = self + 0x70;
        break;
    case WEAP_ID:
        pmap = self + 0x38;
        break;
    case NPC__ID:
        pmap = self + 0xe0;
        break;
    case CONT_ID:
        pmap = self + 0xa8;
        break;
    case FURN_ID:
    case TERM_ID:
        pmap = self + 0x188;
        break;
    case IDLM_ID:
        pmap = self + 0x1c0;
        break;
    case MSTT_ID:
        pmap = self + 0x1f8;
        break;
    }
    return pmap;
}
}   // namespace ns_BGSLoadedReferenceCollection_GetFormTypeMap

// @f4 0x14037a860  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:476
namespace ns_BGSLoadedReferenceCollection_EnumTeleportDoorsCloseToPoint {
// src: PC_PDB_2019 0x14037a860


typedef bool (*BGSEnumRefFunc)(TESObjectREFR* apRef, __int64 aiData);

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

private:
    uint64_t m_uiState[2];
};

// One of the collection's per-kind tables: the lock that guards it and the
// scatter table that holds the references of that kind. Enumerating is const,
// so the lock and the table stay writable from a const collection.
class LoadedReferenceMap
{
public:
    mutable BSReadWriteLock Lock;   // 0x00
    mutable uint8_t Table[40];      // 0x10
};

class BGSLoadedReferenceCollection
{
public:
    void EnumTeleportDoorsCloseToPoint(NiPoint3 const& aPoint1, float afRadius1, NiPoint3 const& aPoint2, float afRadius2, BGSEnumRefFunc apfnEnumFunc, __int64 aiEnumData) const;

    LoadedReferenceMap ItemsMap;          // 0x000
    LoadedReferenceMap WeaponsMap;        // 0x038
    LoadedReferenceMap AmmoMap;           // 0x070
    LoadedReferenceMap ContainersMap;     // 0x0a8
    LoadedReferenceMap ActorsMap;         // 0x0e0
    LoadedReferenceMap AttractionMap;     // 0x118
    LoadedReferenceMap TeleportDoorMap;   // 0x150
};

namespace
{
    // Passed to the scatter table's enumeration: the two points and radii to test
    // against, plus the caller's callback and its data.
    struct RunEnumRefsFunc
    {
        NiPoint3 const* Point1;      // 0x00
        float fRadius1;               // 0x08
        NiPoint3 const* Point2;      // 0x10
        float fRadius2;               // 0x18
        BGSEnumRefFunc pfnFunc;   // 0x20
        __int64 iData;            // 0x28
    };
}

void BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc(void* apTable, void const* apFunc);

void BGSLoadedReferenceCollection::EnumTeleportDoorsCloseToPoint(NiPoint3 const& aPoint1, float afRadius1, NiPoint3 const& aPoint2, float afRadius2, BGSEnumRefFunc apfnEnumFunc, __int64 aiEnumData) const
{
    LoadedReferenceMap const* pMap = &TeleportDoorMap;
    BSReadWriteLock* pLock = &pMap->Lock;

    {
        RunEnumRefsFunc func;
        func.Point1 = &aPoint1;
        func.fRadius1 = afRadius1;
        func.Point2 = &aPoint2;
        func.fRadius2 = afRadius2;
        func.pfnFunc = apfnEnumFunc;
        func.iData = aiEnumData;

        pLock->LockForRead();

        BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc(&pMap->Table, &func);
    }

    if (!pLock)
        return;

    pLock->UnlockRead();
}
}   // namespace ns_BGSLoadedReferenceCollection_EnumTeleportDoorsCloseToPoint

// @f4 0x14037a8e0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:486
namespace ns_BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint {
// addr: 0x14037a8e0
// src: modding community (BGSLoadedReferenceCollection, BSReadWriteLock)

struct LocalBSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct LocalNiPoint3
{
    float x;
    float y;
    float z;
};

struct CloseToPointVisitor
{
    const LocalNiPoint3* Point;
    float fRadius;
    bool (*pfnFunc)(void*, int64_t);
    int64_t iData;
};

struct LoadedReferenceMap
{
    LocalBSReadWriteLock Lock;
    char pad08[0x08];
    char map[1];
};

struct LocalBGSLoadedReferenceCollection
{
    char pad000[0x1c0];
    LoadedReferenceMap idleMarkers;
};

void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock);
void BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc(void* map, const CloseToPointVisitor& visitor);

// Enumerates idle markers near a point while holding the idle marker map's read lock.
void BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint(
    const LocalBGSLoadedReferenceCollection* self,
    const LocalNiPoint3& aPoint,
    float afRadius,
    bool (*apfnEnumFunc)(void*, int64_t),
    int64_t aiEnumData)
{
    LoadedReferenceMap* locked = const_cast<LoadedReferenceMap*>(&self->idleMarkers);
    LocalBSReadWriteLock* lock = &locked->Lock;
    {
        CloseToPointVisitor func = { &aPoint, afRadius, apfnEnumFunc, aiEnumData };
        BSReadWriteLock_LockForRead(lock);
        BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc(locked->map, func);
    }
    if (lock)
        BSReadWriteLock_UnlockRead(lock);
}
}   // namespace ns_BGSLoadedReferenceCollection_EnumIdleMarkersCloseToPoint

// @f4 0x14037a940  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:496
namespace ns_BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint {
// addr: 0x14037a940
// src: modding community (BGSLoadedReferenceCollection, BSReadWriteLock)

struct LocalBSReadWriteLock
{
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

struct LocalNiPoint3
{
    float x;
    float y;
    float z;
};

struct CloseToPointVisitor
{
    const LocalNiPoint3* Point;
    float fRadius;
    bool (*pfnFunc)(void*, int64_t);
    int64_t iData;
};

struct LoadedReferenceMap
{
    LocalBSReadWriteLock Lock;
    char pad08[0x08];
    char map[1];
};

struct LocalBGSLoadedReferenceCollection
{
    char pad000[0x188];
    LoadedReferenceMap furniture;
};

void BSReadWriteLock_LockForRead(LocalBSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(LocalBSReadWriteLock* lock);
void BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc(void* map, const CloseToPointVisitor& visitor);

// Enumerates furniture near a point while holding the furniture map's read lock.
void BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint(
    const LocalBGSLoadedReferenceCollection* self,
    const LocalNiPoint3& aPoint,
    float afRadius,
    bool (*apfnEnumFunc)(void*, int64_t),
    int64_t aiEnumData)
{
    LoadedReferenceMap* locked = const_cast<LoadedReferenceMap*>(&self->furniture);
    LocalBSReadWriteLock* lock = &locked->Lock;
    {
        CloseToPointVisitor func = { &aPoint, afRadius, apfnEnumFunc, aiEnumData };
        BSReadWriteLock_LockForRead(lock);
        BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc(locked->map, func);
    }
    if (lock)
        BSReadWriteLock_UnlockRead(lock);
}
}   // namespace ns_BGSLoadedReferenceCollection_EnumFurnitureCloseToPoint

// @f4 0x14037a9a0  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:104
namespace ns_IsPoweredItem {
// addr: 0x14037a9a0
// src: reasoned

class Base
{
};

class ActorValueInfo;
class ActorValue : public Base
{
public:
    char pad[0x340];
    ActorValueInfo* a340;
    ActorValueInfo* a348;
    ActorValueInfo* a350;
};


class Sub : public Base
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual float GetBaseActorValue(void* key);
};

class TESObjectREFR : public Base
{
public:
    char pad[0x58];
    Sub sub58;
    bool IsSpline() const;
};

namespace PowerUtils { bool ItemCanBePowered(const TESObjectREFR& r); }

bool IsPoweredItem(TESObjectREFR* arReference)
{
    auto has = [](Sub* s, void* key) { return s->GetBaseActorValue(key) > 0.0f; };
    if (PowerUtils::ItemCanBePowered(*arReference) || arReference->IsSpline())
        return true;
    if (has(&arReference->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a340)
        || has(&arReference->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a348)
        || has(&arReference->sub58, BSTSingletonImplicit<ActorValue>::QInstance().a350))
        return true;
    return false;
}
}   // namespace ns_IsPoweredItem

// @f4 0x14037aa70  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:277
namespace ns_BGSLoadedReferenceCollection_lambda_abbeec9d_operator_call {
struct FindObjectIterator
{
    uint8_t unk00[0x14];
    uint32_t hCurrentRef;
    float fCurrentDistanceSquared;
    uint8_t unk1c[4];
    uint8_t ObjectArray[0x20];
};

struct Context
{
    uint8_t* bnullInstanceData;
    FindObjectIterator* __this;
    void** arItem;
};

struct BGSInventoryItem_Stack
{
    uint8_t unk00[0x18];
    void* spExtra;
};

struct Workspace
{
    uint8_t unk00[0x10];
};

void* ExtraDataList_GetInstanceData(void* handle);
void* BGSObjectInstance_ctor_TESForm(Workspace* workspace, void* ptr, void* value);
void BSTArray_Add_FindObjectIterator(void* target, uint32_t* count, void* computed, float factor);

int BGSLoadedReferenceCollection_lambda_abbeec9d_operator_call(Context* context, BGSInventoryItem_Stack* arStack)
{
    void* pinstanceData = ExtraDataList_GetInstanceData(arStack->spExtra);

    if (pinstanceData != 0 || *context->bnullInstanceData == 0)
    {
        void* ptr = *context->arItem;
        FindObjectIterator* sub = context->__this;
        uint32_t count = sub->hCurrentRef;
        Workspace workspace;
        void* computed = BGSObjectInstance_ctor_TESForm(&workspace, ptr, pinstanceData);
        BSTArray_Add_FindObjectIterator(&context->__this->ObjectArray, &count, computed, sub->fCurrentDistanceSquared);
    }

    if (*context->bnullInstanceData == 0 && pinstanceData != 0)
        *context->bnullInstanceData = 0;
    else
        *context->bnullInstanceData = 1;

    return BSContainer::Continue;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_abbeec9d_operator_call

// @f4 0x14037ab10  shared/tesforms/world/BGSLoadedReferenceCollection.cpp:294
namespace ns_CheckCanAccess {
struct Record { void* f00; void* SourceFiles; void* f10; uint16_t sInGameFormFlags; uint8_t cFormType; };
class TESFileArray;
class TESBoundObject;
class BGSInventoryList;
class ExtraDataList;
struct TESObjectREFR {
    void* field00;
    TESFileArray* SourceFiles;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* mLock;
    void* pSinksA_pBuffer;
    void* field70;
    void* field78;
    void* pPendingRegistersA_pBuffer;
    void* field88;
    void* field90;
    void* pPendingUnregistersA_pBuffer;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    TESObjectCELL* pParentCell;
    void* fieldC0;
    void* fieldC8;
    void* fieldD0;
    void* fieldD8;
    TESBoundObject* data_pObjectReference;
    void* fieldE8;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    ExtraDataList* spExtraList;
};
bool ExtraDataList_GetOwnedNoCrime(void*);
bool TESObjectREFR_IsAnOwner(TESObjectREFR*, Record*, bool, bool);
bool CheckCanAccess(TESObjectREFR& arRef, Record* apActivatingRef)
{
    if (apActivatingRef) {
        Record* pactivatingActor = apActivatingRef->cFormType == 0x41 ? apActivatingRef : 0;
        if (pactivatingActor && !ExtraDataList_GetOwnedNoCrime(arRef.spExtraList)) {
            if (!TESObjectREFR_IsAnOwner(&arRef, pactivatingActor, true, false))
                return false;
        }
    }
    return true;
}
}   // namespace ns_CheckCanAccess

// @f4 0x14037ae70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLoadedReferenceCollection_lambda_6abe02bd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLoadedReferenceCollection_lambda_6abe02bd_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_6abe02bd_operator_call

// @f4 0x14037aef0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLoadedReferenceCollection_lambda_5a711aed_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLoadedReferenceCollection_lambda_5a711aed_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_5a711aed_operator_call

// @f4 0x14037af80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadedReferenceCollection_lambda_849af0e0_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSLoadedReferenceCollection_lambda_849af0e0_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_849af0e0_operator_call

// @f4 0x14037afd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadedReferenceCollection_lambda_849af0e0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSLoadedReferenceCollection_lambda_849af0e0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSLoadedReferenceCollection_lambda_849af0e0_helper_func_cdecl

// @f4 0x14037b050  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadedReferenceCollection_lambda_43f7f6b8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSLoadedReferenceCollection_lambda_43f7f6b8_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_43f7f6b8_operator_call

// @f4 0x14037b070  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLoadedReferenceCollection_lambda_43f7f6b8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSLoadedReferenceCollection_lambda_43f7f6b8_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLoadedReferenceCollection_lambda_43f7f6b8_helper_func_cdecl

// @f4 0x14037b250  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_FindObjectIterator {
// src: PC_PDB_2019 0x14037b250

namespace FindObjectIterator {
	struct ObjectData {
		unsigned int hRef;
		unsigned int unk04;
		BGSObjectInstance Object;
		float fDistanceSquared;
		unsigned int unk1c;
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { return static_cast<T*>(Allocator::data)[aiIndex]; }
};

namespace BSTArrayInternal {
	void SwapElements(void* apFirst, void* apSecond, void* apTemp, uint32_t aiSize);
}

struct ObjectDistanceFunctor {
	int operator()(const FindObjectIterator::ObjectData& arLeft, const FindObjectIterator::ObjectData& arRight) const
	{
		if (arLeft.fDistanceSquared > arRight.fDistanceSquared)
			return 1;
		return arLeft.fDistanceSquared < arRight.fDistanceSquared ? -1 : 0;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T kTemp;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh)
			BSTArrayInternal::SwapElements(&arArray[uiLow], &arArray[uiHigh], &kTemp, sizeof(T));
	}
	BSTArrayInternal::SwapElements(&arArray[aiLowIndex], &arArray[uiHigh], &kTemp, sizeof(T));
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<FindObjectIterator::ObjectData, ObjectDistanceFunctor, BSScrapArrayAllocator>(BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>&, const ObjectDistanceFunctor&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_FindObjectIterator

// @f4 0x14037b430  bscore/bstarrayalg.inl:75
uint32_t ArrayPartitionRecursive_FindObjectIterator(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_FindObjectIterator(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivotPosition = ArrayPartitionRecursive_FindObjectIterator(sorter, data, low, high);
            if (pivotPosition != 0)
                ArrayQuickSortRecursive_FindObjectIterator(sorter, data, low, pivotPosition - 1);
            if (pivotPosition >= sorter->count - 1)
                break;
            low = pivotPosition + 1;
        } while (low < high);
    }
}

// @f4 0x14037b4c0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection {
struct BSTScatterTableEntry
{
    uint32_t Key;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection

// @f4 0x14037b630  shared/tesforms/world/BGSLoadedReferenceCollection.h:57
namespace ns_LoadedReferenceMap_ForEach_RunEnumRefsFunc {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_RunEnumRefsFunc(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_RunEnumRefsFunc

// @f4 0x14037b680  shared/tesforms/world/BGSLoadedReferenceCollection.h:57
namespace ns_LoadedReferenceMap_ForEach_RunEnumRefsSimplifiedFunc {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_RunEnumRefsSimplifiedFunc(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_RunEnumRefsSimplifiedFunc

// @f4 0x14037b6d0  shared/tesforms/world/BGSLoadedReferenceCollection.h:58
namespace ns_LoadedReferenceMap_ForEach_lambda_b7509ea5 {
void BSReadWriteLock_LockForRead(void*);
void BSTScatterTableBase_ForEachImpl_lambda_b7509ea5(void*, void*);
void BSReadWriteLock_UnlockRead(void*);

void LoadedReferenceMap_ForEach_lambda_b7509ea5(void* apArg1, void* arFunctor)
{
    BSReadWriteLock_LockForRead(apArg1);
    BSTScatterTableBase_ForEachImpl_lambda_b7509ea5((uint8_t*)apArg1 + 0x10, arFunctor);
    if (apArg1 != 0)
    {
        BSReadWriteLock_UnlockRead(apArg1);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEach_lambda_b7509ea5

// @f4 0x14037b710  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_FindObjectIterator {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

struct FindObjectIterator;
struct FindObjectStackVisitor;

// A form.  src: RTTI
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;  // src: modding community (TESForm, +0x1a)
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::CanBePickedUp  // src: modding community (Buffout 4 PDB)
    bool BGSInventoryItem_CanBePickedUp();
    // BGSInventoryItem::ForEachStack<lambda>  // src: modding community (Buffout 4 PDB)
    void BGSInventoryItem_ForEachStack_lambda_abbeec9d(FindObjectStackVisitor& visitor);

    TESBoundObject* pObject;
    void* spStackData;
};

// The lambda that FindObjectIterator gives to ForEachStack.  src: reasoned (its captures)
struct FindObjectStackVisitor {
    bool& bnullInstanceData;
    FindObjectIterator& __this;
    BGSInventoryItem& arItem;
};

// Finds items that are one object, or one form type.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct FindObjectIterator {
    bool Matches(TESBoundObject* itemObject) const
    {
        return object ? itemObject == object : itemObject->formType == formType;
    }

    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        if (item.BGSInventoryItem_CanBePickedUp() && Matches(item.pObject)) {
            {
                bool found = false;
                FindObjectStackVisitor visitor = { found, *this, item };
                item.BGSInventoryItem_ForEachStack_lambda_abbeec9d(visitor);
            }
        }
        return BSContainer::Continue;
    }

    uint32_t formType;
    TESBoundObject* object;  // src: reasoned (+0x8)
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindObjectIterator>(FindObjectIterator& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_FindObjectIterator

// @f4 0x14037b7c0  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_FindObjectIterator {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_FindObjectIterator(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_FindObjectIterator(void* items, void* argument) throw();

// Run BSTArray_ForEach_FindObjectIterator on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_FindObjectIterator(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_ForEach_FindObjectIterator(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_FindObjectIterator

// @f4 0x14037b810  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_c66ea436 {
extern "C" bool BGSInventoryItem_CanBePickedUp(void*);
extern "C" void BGSInventoryItem_ForEachStack_lambda_abbeec9d(void*, void*);

class TESBoundObject;


struct Out
{
    void** ritem;
    void* arFunctor;
};

struct CallArg
{
    void* bnullInstanceData;
    void* __this;
    void* arItem;
};

extern "C" unsigned int TESContainer_ForEachContainerObject_lambda_c66ea436(TESContainer* list, Out* arFunc)
{
    unsigned int i = 0;
    TESContainer* p = list;
    unsigned int next = i + 1;
    if (p->uiNumContainerObjects > i)
    {
    do
    {
        ContainerObject* item = p->pContainerObjectsA[i];
        if (!item)
            continue;
        int value = item->i_count;
        void** slot = arFunc->ritem;
        *slot = item->pObj;
        void* second = slot[1];
        if (second)
        {
            unsigned int v = (unsigned int)value;
            if (v < next)
                v = next;
            *(unsigned int*)((char*)second + 0x20) = v;
        }
        void* inv = arFunc->ritem;
        void* other = arFunc->arFunctor;
        if (!BGSInventoryItem_CanBePickedUp(inv))
            continue;
        void* cmp = *(void**)((char*)other + 8);
        void* key = *(void**)inv;
        if (!((signed char)(cmp ? key == cmp : *(unsigned char*)((char*)key + 0x1a) == *(unsigned int*)other)))
            continue;
        char flag = 0;
        CallArg arg = { &flag, other, inv };
        BGSInventoryItem_ForEachStack_lambda_abbeec9d(inv, &arg);
    } while (++i < p->uiNumContainerObjects);
    return next;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_c66ea436

// @f4 0x14037b900  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc {
struct HandleVisitor;
int RunEnumRefsFunc_operator_call(HandleVisitor* visitor, uint32_t key, const uint32_t& value);

// One slot of a hash table: key, value and the chain link (null when the slot is empty).
struct BSTScatterTableEntry
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry* pNext;
};

// A hash table whose slots live in one heap block.
struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry* pTable;

    void BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc(HandleVisitor* visitor);
};

// Passes every used slot to the visitor until it returns something other than 1 (continue).
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc(HandleVisitor* aFunctor)
{
    BSTScatterTableEntry* entry = 0;
    BSTScatterTableEntry* last = 0;
    if (pTable)
    {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last)
        {
            if (entry->pNext)
                found = true;
            else
                ++entry;
        }
    }
    BSTScatterTableEntry* end = 0;
    if (pTable)
        end = pTable + uiSize;

    int result = 1;
    while (entry != end && result == 1)
    {
        uint32_t value = entry->Value;
        result = RunEnumRefsFunc_operator_call(aFunctor, entry->Key, value);
        do
            ++entry;
        while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_RunEnumRefsFunc

// @f4 0x14037b9b0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc {
struct BSTScatterTableEntry { uint32_t Key; uint32_t Value; void* pNext; };
struct BSTScatterTableBase { uint32_t unk00; uint32_t uiSize; uint32_t uiFree; uint32_t uiLastFree; uint32_t unk10; uint32_t unk14; uint32_t unk18; uint32_t unk1C; BSTScatterTableEntry* pTable; };
int RunEnumRefsSimplifiedFunc_operator_call(void* context, uint32_t key, uint32_t* value);

static inline bool notValid(BSTScatterTableEntry* p, BSTScatterTableEntry* end) {
    return p < end && p->pNext == nullptr;
}

void BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc(BSTScatterTableBase* holder, void* aFunctor) {
    BSTScatterTableEntry* table = holder->pTable;
    BSTScatterTableEntry* it = nullptr;
    BSTScatterTableEntry* limit = nullptr;
    if (table != nullptr) {
        limit = table + holder->uiSize;
        it = table;
        while (notValid(it, limit))
            ++it;
    }
    BSTScatterTableEntry* finish = nullptr;
    if (table != nullptr)
        finish = table + holder->uiSize;

    int result = 1;
    while (it != finish) {
        if (result != 1) break;
        uint32_t value = it->Value;
        uint32_t key = it->Key;
        result = RunEnumRefsSimplifiedFunc_operator_call(aFunctor, key, &value);
        do { ++it; } while (it < limit && it->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_RunEnumRefsSimplifiedFunc

// @f4 0x14037ba60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b7509ea5 {
// BSTScatterTableBase_ForEachImpl_lambda_b7509ea5: hands every entry of a scatter table (a 32-bit key and a reference handle) to the visitor
// (BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call), stopping early when it answers anything but 1 (go on). The handle goes by value, so the call gets
// a copy. The table, its iterator and the handle are private stand-ins in own words (BSTScatterTable in CommonLibF4
// BSTHashMap.h, the handle after CommonLibF4 BSPointerHandle.h) until include/ has them.

// A reference handle, copied through its copy constructor.
class BSPointerHandle_TESObjectREFR
{
public:
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& other) : iBits(other.iBits) {}

    uint32_t iBits;
};

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

class EntryVisitor
{
public:
    uint32_t BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call(uint32_t key, BSPointerHandle_TESObjectREFR value) const;
};

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        BSPointerHandle_TESObjectREFR value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }

        Entry* entry;
        Entry* last;
    };

    Iterator begin() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            while (IsEmptySlot(it.entry, it.last))
                ++it.entry;
        }
        return it;
    }

    Iterator end() const
    {
        Iterator it = { 0, 0 };
        if (entries)
        {
            it.entry = entries + capacity;
            it.last = entries + capacity;
        }
        return it;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_b7509ea5(const EntryVisitor& visitor) const;

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint8_t unknown008[0x18];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_b7509ea5(const EntryVisitor& aFunctor) const
{
    Iterator it = begin();
    Iterator last = end();
    uint32_t result = 1;
    for (; it.entry != last.entry && result == 1; ++it)
        result = aFunctor.BGSLoadedReferenceCollection_lambda_b7509ea5_operator_call(it.entry->key, it.entry->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b7509ea5

// @f4 0x14037bba0  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_abbeec9d {
struct Holder {
    void* pObject;
    void* spInstanceData;
};

struct BSPointerHandle_TESObjectREFR {
    uint32_t iBits;
};

struct Item {
    char pad[0x18];
    void* field18;
};

struct Node {
    Item* item;   // 0x00 (unused here)
    Node* next;
};

void* ExtraDataList_GetInstanceData(void* field) throw();
Holder* BGSObjectInstance_ctor_TESForm(Holder* out, void* target, void* arg) throw();
void BSTArray_Add_FindObjectIterator(void* self, const BSPointerHandle_TESObjectREFR& p, Holder* h, float f) throw();

struct FindObjectIterator {
    char pad[0x14];
    uint32_t hCurrentRef;
    float fCurrentDistanceSquared;
    char pad2[0x20 - 0x1c];
    char sub20[1];
};

struct Context {
    char* bnullInstanceData;
    FindObjectIterator* __this;
    void** arItem;
};

struct BGSInventoryItem {
    char pad[8];
    struct Entry {
        char pad[0x10];
        Entry* spNextStack;
        void* spExtra;
    }* spStackData;
};


int BGSInventoryItem_ForEachStack_lambda_abbeec9d(BGSInventoryItem* list, Context* arFunctor) {
    BGSInventoryItem::Entry* pstack = list->spStackData;
    bool done = false;
    while (!done) {
        if (!pstack) {
            done = true;
        } else {
            void* found = ExtraDataList_GetInstanceData(pstack->spExtra);
            if (found || !*arFunctor->bnullInstanceData) {
                FindObjectIterator* src = arFunctor->__this;
                void* tv = *arFunctor->arItem;
                Holder holder;
                BSPointerHandle_TESObjectREFR p;
                p.iBits = src->hCurrentRef;
                Holder* h = BGSObjectInstance_ctor_TESForm(&holder, tv, found);
                BSTArray_Add_FindObjectIterator(arFunctor->__this->sub20, p, h, src->fCurrentDistanceSquared);
            }
            char* flag = arFunctor->bnullInstanceData;
            *flag = (!*flag && found) ? 0 : 1;
            pstack = pstack->spNextStack;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_abbeec9d

// @f4 0x14037bc60  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_uint_BSPointerHandle {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSTScatterTableTraits_uint_BSPointerHandle(layout::BSTScatterTableBase_unsigned_int_BSPointerHandle_TESObjectREFR* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(reinterpret_cast<unsigned char*>(table) + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(&table->pTable);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t uisize = counts.capacity; uisize--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSTScatterTableTraits_uint_BSPointerHandle
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14037bd20  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_FindObjectIterator {
uint32_t ArrayPartitionRecursive_FindObjectIterator(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_FindObjectIterator(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_FindObjectIterator(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_FindObjectIterator(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_FindObjectIterator(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_FindObjectIterator(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_FindObjectIterator

// @f4 0x14037bf10  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSPointerHandle_BGSLoadedReferenceCollection {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSPointerHandle_BGSLoadedReferenceCollection(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSPointerHandle_BGSLoadedReferenceCollection

// @f4 0x14037bfb0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_LoadedReferenceMap_ctor {
class LoadedReferenceMap;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<LoadedReferenceMap*>: a BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>.
class LoadedReferenceMapPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    LoadedReferenceMapPtrScrapArray* BSScrapArray_LoadedReferenceMap_ctor(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
LoadedReferenceMapPtrScrapArray* LoadedReferenceMapPtrScrapArray::BSScrapArray_LoadedReferenceMap_ctor(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(LoadedReferenceMap*));
    return this;
}
}   // namespace ns_BSScrapArray_LoadedReferenceMap_ctor

// @f4 0x14037c020  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_FindObjectIterator_ObjectData_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class BSScrapArray_FindObjectIterator_ObjectData {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSScrapArray_FindObjectIterator_ObjectData* BSScrapArray_FindObjectIterator_ObjectData_ctor();
};

extern void BSTArrayBase_ctor(void*);

BSScrapArray_FindObjectIterator_ObjectData* BSScrapArray_FindObjectIterator_ObjectData::BSScrapArray_FindObjectIterator_ObjectData_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_FindObjectIterator_ObjectData_ctor

// @f4 0x14037c050  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14037c0c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator {
public:
    void* pScrapHeap;          // +0x00
    void* pBuffer;          // +0x08
    uint32_t uiAllocSize;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator* BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator* BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator::BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_ctor

// @f4 0x14037c220  shared/tesforms/world/BGSLoadedReferenceCollection.h:81
namespace ns_FindObjectIterator_ObjectData_ctor {
struct BSPointerHandle_TESObjectREFR;
struct ObjectData;

struct BSPointerHandle_TESObjectREFR
{
	unsigned int iBits;
};


struct ObjectData
{
	unsigned int hRef;
	char pad04[0x4];
	BGSObjectInstance Object;
	float fDistanceSquared;
};

void BGSObjectInstance_ctor(void*, unsigned __int64);

ObjectData* FindObjectIterator_ObjectData_ctor(ObjectData* apThis, BSPointerHandle_TESObjectREFR* ahRef, unsigned __int64 arObject, float afDistanceSquared)
{
	apThis->hRef = ahRef->iBits;
	BGSObjectInstance_ctor(&apThis->Object, arObject);
	apThis->fDistanceSquared = afDistanceSquared;
	return apThis;
}
}   // namespace ns_FindObjectIterator_ObjectData_ctor

// @f4 0x14037c2b0
namespace ns_BSScrapArray_LoadedReferenceMap_dtor {
struct LoadedReferenceMap;  // LoadedReferenceMap
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>
struct LoadedReferenceMapPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_LoadedReferenceMap_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void LoadedReferenceMapPtrArrayScrap::BSScrapArray_LoadedReferenceMap_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_LoadedReferenceMap_dtor

// @f4 0x14037c2f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_dtor {
struct BSTArray_LoadedReferenceMap_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_LoadedReferenceMap_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_LoadedReferenceMap_ptr_BSScrapArrayAllocator::BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_dtor

// @f4 0x14037c320  bscore/BSTArray.inl:155
namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_dtor {
class TBO_InstanceData
{
public:
    virtual void Destroy(uint32_t flags);
    uint32_t uiRefCount;              // 0x08
};

struct FindObjectIterator_ObjectData
{
    char pad00[0x10];
    TBO_InstanceData* Object_spInstanceData;   // 0x10
    char pad18[8];
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator
{
    void* pScrapHeap;                // 0x00
    FindObjectIterator_ObjectData* pBuffer;          // 0x08
    uint32_t uiAllocSize;              // 0x10
    uint32_t pad14;
    BSTArrayBase_dtor_ base;    // 0x18
};

void BSScrapArrayAllocator_Deallocate(BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator* owner) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

void BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_dtor(BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator* owner)
{
    FindObjectIterator_ObjectData* entry = owner->pBuffer;
    if (entry)
    {
        uint32_t count = owner->base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            TBO_InstanceData* object = entry[i].Object_spInstanceData;
            if (object && _InterlockedDecrement((long*)&object->uiRefCount) == 0)
                object->Destroy(1);
        }
        BSScrapArrayAllocator_Deallocate(owner);
        owner->base.size = 0;
    }
    BSTArrayBase_dtor(&owner->base);
}
}   // namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_dtor

// @f4 0x14037c3f0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(layout::BSTScatterTableBase_unsigned_int_BSPointerHandle_TESObjectREFR* self) {
    uint8_t* table = reinterpret_cast<uint8_t*>(self->pTable);
    if (table != nullptr) {
        uint32_t i = self->uiSize;
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(self->pTable);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
        return;
    }
    self->uiSize = 0;
    self->uiFree = 0;
    self->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR

// @f4 0x14037c800
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadedReferenceCollection {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry* pNext;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadedReferenceCollection(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadedReferenceCollection(uint32_t flags)
{
    pNext = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLoadedReferenceCollection

// @f4 0x14037c850
namespace ns_BGSLoadedReferenceCollection_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSLoadedReferenceCollection_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSLoadedReferenceCollection_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSLoadedReferenceCollection_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSLoadedReferenceCollection_scalar_deleting_dtor

// @f4 0x14037c8b0
namespace ns_FindObjectIterator_ObjectData_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct TBO_InstanceData {
    void** vtable;
    volatile long uiRefCount;
};

struct ObjectData {
    uint8_t unk00[0x10];
    TBO_InstanceData* Object_spInstanceData;
};

extern "C" ObjectData* FindObjectIterator_ObjectData_scalar_deleting_dtor(ObjectData* self, uint32_t flags)
{
    TBO_InstanceData* ref = self->Object_spInstanceData;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0) {
            ref->vtable[0];
            delete reinterpret_cast< ::TBO_InstanceData*>(ref);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_FindObjectIterator_ObjectData_scalar_deleting_dtor

// @f4 0x14037c920  bscore/BSTArray.inl:602
namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t iindex = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + iindex) void*(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_Add

// @f4 0x14037c980  bscore/BSTArray.inl:731
namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_AddUninitialized {
struct LoadedReferenceMap;  // LoadedReferenceMap
class ScrapHeap;

// BSTArray<LoadedReferenceMap*, BSScrapArrayAllocator>
struct LoadedReferenceMapPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t LoadedReferenceMapPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(LoadedReferenceMap*));
}
}   // namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14037c9c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_FindObjectIterator {
struct FindObjectIterator_ObjectData;  // FindObjectIterator::ObjectData
class ScrapHeap;

// BSTArray<FindObjectIterator::ObjectData, BSScrapArrayAllocator>
struct FindObjectIterator_ObjectDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FindObjectIterator_ObjectDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(FindObjectIterator::ObjectData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_FindObjectIterator

// @f4 0x14037ca00  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLoadedReferenceCollection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSLoadedReferenceCollection(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLoadedReferenceCollection

// @f4 0x14037ca90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_Clear

// @f4 0x14037cac0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_Clear {
struct TBO_InstanceData
{
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

struct FindObjectIterator_ObjectData
{
    uint64_t key;
    uint64_t Object_pObject;
    TBO_InstanceData* Object_spInstanceData;
    uint64_t metadata;

    void Release() const
    {
        TBO_InstanceData* reference = Object_spInstanceData;
        if (reference && !_InterlockedDecrement(&reference->uiRefCount))
            delete reference;
    }
};

struct ScratchAllocator;
struct EntryStorage
{
    ScratchAllocator* allocator;
    FindObjectIterator_ObjectData* entries;
    uint32_t capacity;
};

struct BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator : EntryStorage
{
    uint32_t iSize;
};

void BSScrapArrayAllocator_Deallocate(EntryStorage* storage);

void BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_Clear(BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator* array, bool abFreeMemory)
{
    FindObjectIterator_ObjectData* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->iSize;
        if (count)
        {
            size_t remaining = count;
            do
            {
                entry->Release();
                ++entry;
            } while (--remaining);
        }
        if (abFreeMemory)
            BSScrapArrayAllocator_Deallocate(array);
        array->iSize = 0;
    }
}
}   // namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_Clear

// @f4 0x14037cb90  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BSPointerHandle_TESObjectREFR(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}

// @f4 0x14037cbf0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_FindObjectIterator {
// src: reasoned name. Destroys a run of 32-byte entries of a scrap-allocator array (data at +8): each entry's
// intrusive smart pointer (+0x10) drops its reference, and the last reference deletes the object through its
// virtual destructor.

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;   // 08
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* ptr;
};

struct SmartEntry20
{
    void* unk00;                            // 00
    void* Object_pObject;                            // 08
    BSTSmartPointer<TBO_InstanceData> Object_spInstanceData;   // 10
    void* unk18;                            // 18
};

struct BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator
{
    void DestroyItems(uint32_t index, uint32_t count);

    void* pScrapHeap;     // 00
    SmartEntry20* pBuffer;    // 08
};

void BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator::DestroyItems(uint32_t aiStartIndex, uint32_t aiCount)
{
    SmartEntry20* ploc = pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i) {
        ploc->~SmartEntry20();
        ++ploc;
    }
}
}   // namespace ns_BSTArray_DestructItems_FindObjectIterator

// @f4 0x14037ccb0  bscore/BSTScatterTable.h:236
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* pNext;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(HashTable* table, HashEntry* apTable)
{
    HashEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            HashEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}

// @f4 0x14037cd00  shared/formcomponents/TESForm.h:525
namespace ns_TESForm_GetNoAIAcquire {
struct TESForm
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
    unsigned char GetNoAIAcquire() const;
};
unsigned char TESForm::GetNoAIAcquire() const
{
    unsigned char bits = static_cast<unsigned char>(iFormFlags >> 25);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESForm_GetNoAIAcquire

// @f4 0x14037cd10  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_uint {
// BSTScatterTableKernel_GetOccupied_uint: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t unk00;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_uint(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_uint

// @f4 0x14037cd30  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BGSLoadedReferenceCollection {
struct BSTScatterTableKernel { char pad00[0x4]; unsigned int uiSize; };   // the members used here

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSLoadedReferenceCollection(BSTScatterTableKernel* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSLoadedReferenceCollection

// @f4 0x14037cd50  bscore/BSTScatterTable.h:213
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_BGSLoadedReferenceCollection(uint32_t auiHashValue) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_BGSLoadedReferenceCollection(uint32_t auiHashValue) const
{
    return (count - 1) & auiHashValue;
}

// @f4 0x14037cd60  bscore/BSTArray.inl:1486
namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_LoadedReferenceMap_BSScrapArrayAllocator_InitialReserve

// @f4 0x14037ce50  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR {
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR

// @f4 0x14037ce60  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_QKey_BSPointerHandle_BSUntypedPointerHandle(void* self) { return self; }

// @f4 0x14037ce70  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_BSPointerHandle_BSUntypedPointerHandle(void* self) { return self; }

// @f4 0x14037ce80  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSPointerHandle_BSUntypedPointerHandle {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR[];

void* BSTScatterTableKernel_QTerminatorAddr_BSPointerHandle_BSUntypedPointerHandle()
{
    return BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSPointerHandle_BSUntypedPointerHandle

// @f4 0x14037ce90  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSPointerHandle_BSUntypedPointerHandle {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSPointerHandle_BSUntypedPointerHandle(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSPointerHandle_BSUntypedPointerHandle

// @f4 0x14037cea0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSPointerHandle_BSUntypedPointerHandle {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_BSPointerHandle_BSUntypedPointerHandle(UnkObject* self) {
    return &self->unk04;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSPointerHandle_BSUntypedPointerHandle

// @f4 0x14037ceb0  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 8> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14037cfc0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_uint {

struct FormIdSet
{
    uint32_t mutationState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    Bucket* chainEnd;
    void* allocator;
    Bucket* buckets;
};

struct FormIdCollection
{
    void* vtable;
    FormIdSet ids;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection(FormIdSet* set, Bucket* buckets, uint32_t hash, const uint32_t* key, bool* removed);

bool BSTHashMapBase_Remove_uint(FormIdCollection* collection, const uint32_t* aKey)
{
    FormIdSet* ids = &collection->ids;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    bool removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection(ids, ids->buckets, hash, aKey, &removed);
}
}   // namespace ns_BSTHashMapBase_Remove_uint

// @f4 0x14037d010  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BGSLoadedReferenceCollection {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSLoadedReferenceCollection(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSLoadedReferenceCollection

// @f4 0x14037d030  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_uint {
// Bethesda scatter table forward declarations // src: reasoned
extern "C" void __cdecl BSCRC32_GenerateCRC_2( uint32_t* outHash, uint32_t key, uint32_t seed );
extern "C" bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection( void* table, void* entries, uint32_t hash, const uint32_t* key, bool* outValue );

struct BSTScatterTableBase  // src: reasoned
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	void* pTerminator;
	void* unk18;
	void* pTable;

	bool BSTScatterTableBase_RemoveImpl_uint( const uint32_t* key );  // src: reasoned
};

bool BSTScatterTableBase::BSTScatterTableBase_RemoveImpl_uint( const uint32_t* aKey )
{
	bool removed;
	uint32_t hash;
	BSCRC32_GenerateCRC_2( &hash, *aKey, 0 );
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSLoadedReferenceCollection( this, pTable, hash, aKey, &removed );
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint

// @f4 0x14037d090  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection_2 {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection_2

// @f4 0x14037d220  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSPointerHandle_BGSLoadedReferenceCollection_2 {
struct FormValueEntry
{
    uint32_t Key;
    uint32_t Value;
    FormValueEntry* pNext;
};

struct FormValueTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FormValueEntry* chainEnd;
    void* allocator;
    FormValueEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection(FormValueTable* table, FormValueEntry* entries, uint32_t hash,
    const uint32_t& formId, const uint32_t& value, bool* inserted);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(FormValueTable* table);

inline uint32_t HashFormId(const uint32_t& formId)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, formId, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSPointerHandle_BGSLoadedReferenceCollection_2(FormValueTable* table, const uint32_t& aKey, const uint32_t& aValue)
{
    const uint32_t hash = HashFormId(aKey);
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BGSLoadedReferenceCollection(table, table->entries, hash, aKey, aValue, &inserted))
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_uint_BSPointerHandle_TESObjectREFR(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSPointerHandle_BGSLoadedReferenceCollection_2

// @f4 0x14037d2e0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_Swap {
struct Record {
    uint8_t unknown000[0x20];
};

struct BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator {
    uint8_t unknown000[8];
    Record* pBuffer;
};

void BSTArrayInternal_SwapElements(Record* first, Record* second, Record* result, uint64_t size);

void BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_Swap(BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Record result;
    BSTArrayInternal_SwapElements(object->pBuffer + aiIndex1, object->pBuffer + aiIndex2, &result, sizeof(Record));
}
}   // namespace ns_BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_Swap

// @f4 0x14037d320  bscore/BSTArray.inl:1231
struct Object;

void BSTArrayInternal_SwapElements(Object* object, void* argument, void* buffer, uint32_t bufferSize);

// Calls the worker with a 32-byte scratch buffer.
void BSTArrayInternal_SwapItems_FindObjectIterator_ObjectData_32_Swap(Object* apItem1, void* apItem2)
{
    uint8_t tempBuffer[0x20];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, sizeof(tempBuffer));
}

// @f4 0x1429cad50  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadedReferenceCollection {
extern unsigned char EmptyIdentifierSC_BGSLoadedReferenceCollection[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadedReferenceCollection()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSLoadedReferenceCollection, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSLoadedReferenceCollection

// @f4 0x142b681a0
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
