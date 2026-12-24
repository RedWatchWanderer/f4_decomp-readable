// Functions of shared/tesforms/character/TESQuestStage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include <emmintrin.h>

// @f4 0x1405f8d70
namespace ns_TESQuestStage_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESQuestStage_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESQuestStage_lambda_3917b636_operator_call

// @f4 0x1405f8dc0
namespace ns_TESQuestStage_lambda_4b841932_operator_call {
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

bool TESQuestStage_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESQuestStage_lambda_4b841932_operator_call

// @f4 0x1405f8e10
namespace ns_TESQuestStage_ctor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned short u18;
	unsigned char u1a;
};
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* TESQuestStage_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0;
	apThis->u1a = 0;
	return apThis;
}
}   // namespace ns_TESQuestStage_ctor

// @f4 0x1405f8e40
namespace ns_TESQuestStage_dtor {
extern "C" void ClearArray_TESQuestStageItem_BSTArrayHeapAllocator(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);

struct Container {
    BSTArrayHeapAllocator allocator;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase base;
};

extern "C" void TESQuestStage_dtor(Container* self)
{
    ClearArray_TESQuestStageItem_BSTArrayHeapAllocator(self, 1);
    if (self->allocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&self->allocator);
        self->unk10 = 0;
    }
    BSTArrayBase_dtor(&self->unk10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_TESQuestStage_dtor

// @f4 0x1405f8e90
namespace ns_TESQuestStage_AddStageItem {
// The array object: the heap block and its capacity, followed by the element count.
struct PointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one pointer, growing the array first when it is full.
void TESQuestStage_AddStageItem(PointerArray* array, void* value)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != UINT32_MAX)
    {
        new (static_cast<void**>(array->storage.data) + index) void*(value);
    }
}
}   // namespace ns_TESQuestStage_AddStageItem

// @f4 0x1405f8ef0
namespace ns_TESQuestStage_GetStageItemAt {
// An array of pointers with its count at +0x10.  src: reasoned name
struct List {
    void** items;
    char unknown008[8];
    uint32_t count;

    void* TESQuestStage_GetStageItemAt(uint32_t index) const;
};

// The item at the index, or null past the end.
void* List::TESQuestStage_GetStageItemAt(uint32_t index) const
{
    return count > index ? items[index] : 0;
}
}   // namespace ns_TESQuestStage_GetStageItemAt

// @f4 0x1405f8f10
namespace ns_TESQuestStage_GetStageItem {
class TESQuestStageItem
{
public:
    void* objConditions;
    void* m_pNextQuest;
    uint32_t LogEntry;
    unsigned char m_Data;
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    void* m_pOwner;
    void* pOwningStage;
};

struct StageItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESQuestStageItem** GetData() const { return static_cast<TESQuestStageItem**>(data); }
    uint32_t FindIndex(unsigned char acIndex) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i]->ucIndex == acIndex)
                index = i;
        }
        return index;
    }
};

class TESQuestStage
{
public:
    TESQuestStageItem* GetStageItem(unsigned char acIndex) const;

    StageItemArray ListStageItemsA;
    uint64_t m_Data;
};

// src: PC_PDB_2019 0x1405f8f10
TESQuestStageItem* TESQuestStage::GetStageItem(unsigned char acIndex) const
{
    uint32_t index = ListStageItemsA.FindIndex(acIndex);
    return index != 0xFFFFFFFF ? ListStageItemsA.GetData()[index] : 0;
}
}   // namespace ns_TESQuestStage_GetStageItem

// @f4 0x1405f8f80
namespace ns_TESQuestStage_Load {
struct PluginFile
{
    uint16_t FormatVersion() const
    {
        const size_t versionOffset = 0x2b0;
        return *reinterpret_cast<const uint16_t*>(reinterpret_cast<const char*>(this) + versionOffset);
    }
};

struct IndexRecord
{
    uint16_t index;
    uint8_t variation;
    uint8_t flags;
};

struct IndexedForm
{
    void* formDispatch;
    void* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    IndexRecord indexRecord;

    void TESQuestStage_Load(PluginFile* file);
};

uint32_t TESFile_GetTESChunk(PluginFile* file);
bool TESFile_GetChunkData_uint(PluginFile* file, void* data, uint32_t size);

void IndexedForm::TESQuestStage_Load(PluginFile* file)
{
    const uint32_t indexChunk = 0x58444e49; // INDX
    if (file && TESFile_GetTESChunk(file) == indexChunk)
    {
        if (file->FormatVersion() > 23)
            return static_cast<void>(TESFile_GetChunkData_uint(file, &indexRecord, sizeof(indexRecord)));

        {
            struct LegacyIndex
            {
                uint8_t index;
                uint8_t variation;
            };
            LegacyIndex legacy;
            legacy.index = 0;
            legacy.variation = 0;
            TESFile_GetChunkData_uint(file, &legacy, sizeof(legacy));
            indexRecord.index = legacy.index;
            indexRecord.variation = legacy.variation;
        }
    }
}
}   // namespace ns_TESQuestStage_Load

// @f4 0x1405f9010
namespace ns_TESQuestStage_InitItem {
extern "C" void BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_aaceff5c(void* self, void* arg2);

extern "C" void TESQuestStage_InitItem(void* self, void* arg2)
{
    void* args[2];
    args[0] = self;
    args[1] = arg2;
    BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_aaceff5c(self, args);
}
}   // namespace ns_TESQuestStage_InitItem

// @f4 0x1405f9050
namespace ns_TESQuestStage_RemoveStageItem {
// Reference: saved FNV ReleaseObject/FindOrAdd wrapper. Target passes its copied node pointer parameter by reference.
struct Node;struct Object {void RemoveFirstEqual_TESQuestStageItem(Node* const&);void TESQuestStage_RemoveStageItem(Node*);};
void Object::TESQuestStage_RemoveStageItem(Node* node){RemoveFirstEqual_TESQuestStageItem(node);}
}   // namespace ns_TESQuestStage_RemoveStageItem

// @f4 0x1405f9070
namespace ns_TESQuestStage_HasJournalEntry {
// The checked object: its flag byte sits at 0x16.  src: reasoned name
struct FlaggedObject {
    uint8_t pad00[0x16];
    uint8_t flag;  // 0x16
};

// The heap-backed array of object pointers.  src: reasoned name
struct ObjectArray {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Tells whether any stored object has the flag set.
// src: reasoned name
bool ObjectArray_AnyFlagged(ObjectArray* self)
{
    FlaggedObject** end = NULL;
    FlaggedObject** begin = NULL;

    if (self->base.size != 0)
        begin = (FlaggedObject**)self->allocator.data;
    if (self->base.size != 0)
        end = (FlaggedObject**)self->allocator.data + self->base.size;

    for (FlaggedObject** p = begin; p != end; ++p) {
        if ((*p)->flag != 0)
            return true;
    }

    return false;
}
}   // namespace ns_TESQuestStage_HasJournalEntry

// @f4 0x1405f90b0
namespace ns_TESQuestStage_SetDone {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<const T*>(data) + size);
    }

    bool empty() const { return size == 0; }
};

// The part of a form every form type starts with.
class TESForm
{
public:
    void* pVtable;
    void* pSourceFiles;
    uint32_t uiFormFlags;
    uint32_t uiFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t cFormPad;
    uint32_t uiFormPad;
};

struct QUEST_DATA
{
    enum
    {
        kAllowRepeatedStagesBit = 3
    };

    float fQuestDelayTime;
    uint16_t usFlags;
    int8_t cPriority;
    int8_t cType;
};

class TESQuest : public TESForm
{
public:
    void SetKeepInstance(bool abKeep);

    bool QAllowRepeatedStages() const { return (static_cast<uint8_t>(data.usFlags >> QUEST_DATA::kAllowRepeatedStagesBit) & 1) != 0; }

    uint64_t uiLastVisitorIndex;
    void* pFullNameVtable;
    void* pFullName;
    BSTArray<void*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<void*> pAliasesA;
    void* pAliasedLocMap[6];
    BSTArray<void*> hAliasedHandlesA;
    uint64_t AliasAccessLock;
    void* pNonDormantLocation;
    void* pQuestCompleteXPGlobal;
    void* cSWFFile;
    QUEST_DATA data;
};

// One log entry of a quest stage.
class TESQuestStageItem
{
public:
    void Resolve(bool abAllItems);

    void* pConditions;
    void* pNextQuest;
    uint32_t uiLogEntryOffset;
    uint8_t cFlags;
    uint8_t cItemIndex;
};

class BGSStoryTeller
{
public:
    void AddWaitingStageForQuest(uint32_t auiQuestID, uint32_t auiStage, uint32_t auiItem);
};

// BGSStoryTeller::pinstanceS
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

struct QUEST_STAGE_DATA
{
    uint16_t sIndex;
    uint8_t bDone : 1;
    uint8_t bStartUpStage : 1;
    uint8_t bShutDownStage : 1;
    uint8_t bKeepInstance : 1;

    bool IsDone() const { return bDone; }
    void SetDone(bool abDone) { bDone = abDone; }
};

class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abAllItems);

    BSTArray<TESQuestStageItem*> ListStageItemsA;
    QUEST_STAGE_DATA m_Data;
};

// src: PC_PDB_2019 0x1405f90b0
// Marks the stage done and resolves its log entries; a stage already done runs again only when the quest allows it.
bool TESQuestStage::SetDone(TESQuest* apQuest, bool abAllItems)
{
    bool bResult = false;
    if (!m_Data.IsDone() || (apQuest && apQuest->QAllowRepeatedStages()))
    {
        m_Data.SetDone(true);
        const bool bNotifyStoryTeller = m_Data.bStartUpStage || m_Data.bShutDownStage;
        if (m_Data.bKeepInstance)
        {
            apQuest->SetKeepInstance(true);
        }

        for (TESQuestStageItem* pItem : ListStageItemsA)
        {
            if (bNotifyStoryTeller)
            {
                BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->AddWaitingStageForQuest(apQuest->uiFormID, m_Data.sIndex, pItem->cItemIndex);
            }
            pItem->Resolve(abAllItems);
        }
        bResult = ListStageItemsA.size ? true : false;
    }
    return bResult;
}
}   // namespace ns_TESQuestStage_SetDone

// @f4 0x1405f91b0
namespace ns_TESQuestStageItem_ctor {
struct TESQuestStageItem
{
    uint64_t objConditions;
    void* m_pNextQuest;
    uint32_t LogEntry;
    uint8_t m_Data;
    uint8_t ucIndex;
    bool m_bHasLogEntry;
    void* __restrict m_pOwner;
    void* pOwningStage;
    void* TESQuestStageItem_ctor() throw();
};

struct ZeroByte
{
    uint8_t value; // +0x0
};

void TESCondition_ctor(void*);
void BGSLocalizedStringDL_ctor(void*);

void* TESQuestStageItem::TESQuestStageItem_ctor()
{
    TESCondition_ctor(this);
    this->m_pNextQuest = 0;
    BGSLocalizedStringDL_ctor((uint8_t*)this + 0x10);
    this->ucIndex = 0;
    this->m_bHasLogEntry = false;
    this->m_pOwner = 0;
    this->pOwningStage = 0;
    ZeroByte zero = {};
    (&this->m_Data)[0] = zero.value;
    return this;
}
}   // namespace ns_TESQuestStageItem_ctor

// @f4 0x1405f9210
namespace ns_TESQuestStageItem_Load {
struct Object;
struct Local10;

struct Member14_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x4];
	Member14_Object k14;
};

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

unsigned int TESFile_GetTESChunk(unsigned __int64);
void TESFile_GetChunkData_uint(unsigned __int64, void*, unsigned int);
unsigned char TESFile_NextChunk(unsigned __int64);

unsigned char TESQuestStageItem_Load(Object* apThis, unsigned __int64 auiArg1)
{
	Local10 kLocal10;
	if (!auiArg1)
	{
	return 0;
	}
	unsigned int r0 = TESFile_GetTESChunk(auiArg1);
	if ((unsigned int)r0 == 0x54445351)
	{
	TESFile_GetChunkData_uint(auiArg1, &apThis->k14, 1);
	}
	unsigned char r2 = TESFile_NextChunk(auiArg1);
	if (!(unsigned char)r2)
	{
	return 0;
	}
	unsigned int r3 = TESFile_GetTESChunk(auiArg1);
	unsigned __int64 v0;
	v0 = r3;
	if ((unsigned int)r3 == 0x304d414e)
	{
	TESFile_GetChunkData_uint(auiArg1, &kLocal10, 4);
	apThis->u8 = (unsigned __int64)kLocal10.u0;
	unsigned char r5 = TESFile_NextChunk(auiArg1);
	if (!(unsigned char)r5)
	{
	return 0;
	}
	v0 = r5;
	}
	return 1;
}
}   // namespace ns_TESQuestStageItem_Load

// @f4 0x1405f92b0
namespace ns_TESQuestStageItem_LoadLogEntry {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void BGSLocalizedStringDL_LoadChunk(void*);

void TESQuestStageItem_LoadLogEntry(Object* apArg1)
{
    BGSLocalizedStringDL_LoadChunk(&apArg1->m10);
}
}   // namespace ns_TESQuestStageItem_LoadLogEntry

// @f4 0x1405f92c0
namespace ns_TESQuestStageItem_InitItem {
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESQuest_RTTI_Type_Descriptor[];
extern uint64_t TESForm_GetFormByNumericID(uint32_t);
extern uint64_t TESForm_GetFile(uint64_t, uint32_t);
extern void TESForm_AddCompileIndex(uint64_t, uint64_t);
extern void TESCondition_InitItem(void);

void TESQuestStageItem_InitItem(int64_t argument1,int64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int buffer8 [2];

  if (argument1 != 0) {
    TESCondition_InitItem();
  }
  buffer8[0] = *(int *)(argument1 + 8);
  *(int64_t *)(argument1 + 0x18) = argument2;
  *(uint64_t *)(argument1 + 0x20) = argument3;
  if ((buffer8[0] != 0) && (argument2 != 0)) {
    value1 = TESForm_GetFile((uint64_t)(argument2), (uint32_t)(0xffffffff));
    TESForm_AddCompileIndex((uint64_t)(buffer8), (uint64_t)(value1));
    value1 = TESForm_GetFormByNumericID((uint32_t)(buffer8[0]));
    value1 = (uint64_t)__RTDynamicCast((void *)(value1), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESQuest_RTTI_Type_Descriptor), (int)(0));
    *(uint64_t *)(argument1 + 8) = value1;
  }
  return;
}
}   // namespace ns_TESQuestStageItem_InitItem

// @f4 0x1405f9360
namespace ns_TESQuestStageItem_SetConditions {
// Initializes the value.  src: reasoned name
extern "C" void TESCondition_ctor(void* aOut);

// Assigns the value.  src: reasoned name
extern "C" void TESCondition_Copy(void* aOut, const void* aIn, int aFlags);

// Releases the value.  src: reasoned name
extern "C" void TESCondition_dtor(void* aValue);

// The 8-byte value.  src: reasoned name
struct Local
{
    void* m_p0;   // 0x00
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x50];
};

// Assigns the value, defaulting it when absent.
// src: reasoned name
void TESQuestStageItem_SetConditions(Self* self, const Local* a2)
{
    if (a2 != NULL)
    {
        TESCondition_Copy(self, a2, 0);
    }
    else
    {
        Local local;
        TESCondition_ctor(&local);
        TESCondition_Copy(self, &local, 0);
        TESCondition_dtor(&local);
    }
}
}   // namespace ns_TESQuestStageItem_SetConditions

// @f4 0x1405f96b0
namespace ns_TESQuestStageItem_Resolve {
// src: PC_PDB_2019 0x1405f96b0

class TESObjectREFR;
class TESForm;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
struct ConditionCheckParams;

extern "C" {
extern void* pPlayer_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char StageItemFinishedCallback_vftable[];
}

struct BSTSmartPointerIntrusiveRefCount {};
namespace REFREventCallbacks {
class IEventCallback {
public:
    void* m_vtable;
    volatile long m_uiRefCount;
};
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* m_pObject;
    BSTSmartPointer() throw() : m_pObject(0) {}
    BSTSmartPointer(T* p) throw() : m_pObject(p) { if (p) _InterlockedIncrement(&p->m_uiRefCount); }
    ~BSTSmartPointer() throw() {
        T* p = m_pObject;
        if (p && !_InterlockedDecrement(&p->m_uiRefCount))
            ((void (*)(T*, int))*(void**)p->m_vtable)(p, 1);
    }
};

class TESCondition {
public:
    bool IsTrue(ConditionCheckParams& arParams) const;
    char pad[8];
};

class TESQuest {
public:
    char pad[0x14];
    void SetCompleted(bool abSet) throw();
    void SetFailed(bool abSet) throw();
    void SetCurrentJournalText(unsigned short auiText, unsigned char aucIndex) throw();
    unsigned int uiStage;   // +0x14
};

namespace TESObjectREFR_Events {
void SendQuestStage(unsigned int auiStage, unsigned short auiText, unsigned char aucIndex,
                    BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> const& arCallback) throw();
void SendQuestStageItemDone(unsigned int auiStage, unsigned short auiText, unsigned char aucIndex) throw();
}

class PlayerCharacter {
public:
    bool AddQuestStageItem(TESQuestStageItem* apItem) throw();
    void RemoveQuestTargets(TESQuest* apQuest) throw();
};

class MemoryManager {
public:
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bDebug) throw();
protected:
    static void UpdateInitState(char* pData, unsigned int* pState) throw();
    friend class TESQuestStageItem;
};

struct ConditionCheckParams {
    ConditionCheckParams(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESForm* apForm);
    char pad[0x68];
};

namespace {
class StageItemFinishedCallback {
public:
    void* m_vtable;              // +0
    volatile long m_uiRefCount;  // +8
    char pad[4];                 // +0x0c
    unsigned int uiQuestStage;   // +0x10
    unsigned short usLogText;    // +0x14
    unsigned char ucIndex;       // +0x16
};
}

class TESQuestStageItem {
public:
    void Resolve(bool abAlwaysPass); // src: PC_PDB_2019 0x1405f96b0
    TESCondition objConditions;
    TESQuest* m_pNextQuest;
    unsigned int LogEntry;
    unsigned char m_Data;
    unsigned char ucIndex;
    bool m_bHasLogEntry;
    TESQuest* m_pOwner;
    TESQuestStage* pOwningStage;
};

void TESQuestStageItem::Resolve(bool abAlwaysPass)
{
    if (!abAlwaysPass) {
        ConditionCheckParams paramdata((TESObjectREFR*)pPlayer_2, 0, (const TESForm*)m_pOwner);
        if (!objConditions.IsTrue(paramdata))
            goto done;
    }

    if ((m_Data & 1) != 0 && m_pOwner) {
        m_pOwner->SetCompleted(true);
        ((PlayerCharacter*)pPlayer_2)->RemoveQuestTargets(m_pOwner);
    }
    if ((m_Data & 2) != 0 && m_pOwner) {
        m_pOwner->SetFailed(true);
        ((PlayerCharacter*)pPlayer_2)->RemoveQuestTargets(m_pOwner);
    }
    if (m_bHasLogEntry) {
        ((PlayerCharacter*)pPlayer_2)->AddQuestStageItem(this);
        m_pOwner->SetCurrentJournalText(*(unsigned short*)((char*)pOwningStage + 0x18), ucIndex);
    }

    if (m_pOwner && pOwningStage) {
        unsigned int stage = m_pOwner->uiStage;
        unsigned short text = *(unsigned short*)((char*)pOwningStage + 0x18);
        unsigned char index = ucIndex;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        StageItemFinishedCallback* raw = (StageItemFinishedCallback*)((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(0x18, 0, false);
        if (raw) {
            void* vt = (void*)StageItemFinishedCallback_vftable;
            long* prc = (long*)&raw->m_uiRefCount;
            *prc = 0;
            raw->uiQuestStage = stage;
            raw->usLogText = text;
            raw->ucIndex = index;
            raw->m_vtable = vt;
        }
        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> pcallback((REFREventCallbacks::IEventCallback*)raw);
        TESObjectREFR_Events::SendQuestStage(stage, text, index, pcallback);
    } else {
done:
        if (m_pOwner && pOwningStage)
            TESObjectREFR_Events::SendQuestStageItemDone(m_pOwner->uiStage,
                *(unsigned short*)((char*)pOwningStage + 0x18), ucIndex);
    }
}
}   // namespace ns_TESQuestStageItem_Resolve

// @f4 0x1405f9880
namespace ns_TESQuestStage_lambda_e2870bf5_operator_call {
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
int TESQuestStage_lambda_e2870bf5_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_TESQuestStage_lambda_e2870bf5_operator_call

// @f4 0x1405f98b0
namespace ns_TESQuestStage_lambda_e2870bf5_helper_func_cdecl {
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
int TESQuestStage_lambda_e2870bf5_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_TESQuestStage_lambda_e2870bf5_helper_func_cdecl

// @f4 0x1405f9930
namespace ns_TESQuestStage_lambda_aaceff5c_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void TESQuestStageItem_InitItem(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int TESQuestStage_lambda_aaceff5c_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	TESQuestStageItem_InitItem(auiArg1, apThis->u8, apThis->u0);
	return 1;
}
}   // namespace ns_TESQuestStage_lambda_aaceff5c_operator_call

// @f4 0x1405f99c0
namespace ns_TESQuestStage_lambda_fd7e2e76_operator_call {
extern "C" void BGSStoryTeller_AddWaitingStageForQuest(void* a, uint32_t b, uint32_t c, uint32_t d);
extern "C" void TESQuestStageItem_Resolve(void* self, uint32_t value);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

struct Cls {
    void* ptr00;
    void* ptr08;
    uint8_t unk10;
    uint8_t unk11;
};

struct Cls_arg {
    uint8_t unk00[0x15];
    uint8_t unk15;
};

extern "C" int TESQuestStage_lambda_fd7e2e76_operator_call(Cls* self, Cls_arg* arg)
{
    if (self->unk10 != 0) {
        void* p = self->ptr00;
        uint32_t r9 = arg->unk15;
        uint32_t r8 = *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0x18);
        void* p2 = self->ptr08;
        uint32_t edx = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p2) + 0x14);
        BGSStoryTeller_AddWaitingStageForQuest(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, edx, r8, r9);
    }
    TESQuestStageItem_Resolve(arg, self->unk11);
    return 1;
}
}   // namespace ns_TESQuestStage_lambda_fd7e2e76_operator_call

// @f4 0x1405f9a30
namespace ns_TESQuestStage_lambda_f11da5da_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESQuestStage_lambda_f11da5da_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESQuestStage_lambda_f11da5da_operator_call

// @f4 0x1405f9ab0
namespace ns_TESQuestStage_lambda_28a45d4a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESQuestStage_lambda_28a45d4a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESQuestStage_lambda_28a45d4a_operator_call

// @f4 0x1405f9b40
namespace ns_TESQuestStage_lambda_c4500a11_operator_call {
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

bool TESQuestStage_lambda_c4500a11_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESQuestStage_lambda_c4500a11_operator_call

// @f4 0x1405f9b90
namespace ns_TESQuestStage_lambda_c4500a11_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESQuestStage_lambda_c4500a11_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESQuestStage_lambda_c4500a11_helper_func_cdecl

// @f4 0x1405f9c10
namespace ns_TESQuestStage_lambda_fcf00974_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESQuestStage_lambda_fcf00974_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESQuestStage_lambda_fcf00974_operator_call

// @f4 0x1405f9c30
namespace ns_TESQuestStage_lambda_fcf00974_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESQuestStage_lambda_fcf00974_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESQuestStage_lambda_fcf00974_helper_func_cdecl

// @f4 0x1405f9c80
namespace ns_ClearArray_TESQuestStageItem_BSTArrayHeapAllocator {
struct Record;
struct RecordArray;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void TESCondition_dtor(Record* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTArrayHeapAllocator_Deallocate(RecordArray* array);

struct RecordArray
{
    Record** records;
    uint32_t capacity;
    uint32_t allocationState;
    uint32_t count;

    Record** Begin()
    {
        Record** iterator;
        if (count == 0)
            iterator = 0;
        else
            iterator = records;
        return iterator;
    }

    Record** End()
    {
        Record** iterator;
        if (count == 0)
            iterator = 0;
        else
            iterator = records + count;
        return iterator;
    }

    void ClearArray_TESQuestStageItem_BSTArrayHeapAllocator(bool releaseStorage);
};

void RecordArray::ClearArray_TESQuestStageItem_BSTArrayHeapAllocator(bool releaseStorage)
{
    Record** entry = Begin();
    Record** end = End();
    for (; entry != end; ++entry)
    {
        Record* record = *entry;
        if (record)
        {
            TESCondition_dtor(record);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
        }
    }

    if (records)
    {
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }
}
}   // namespace ns_ClearArray_TESQuestStageItem_BSTArrayHeapAllocator

// @f4 0x1405f9d80
namespace ns_Find_TESQuestStageItem_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESQuestStageItem_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestStageItem_ArrayEqualFunctor

// @f4 0x1405f9dd0
namespace ns_Find_lambda_97a20c06 {
struct Entry
{
    uint8_t unknown000[0x15];
    uint8_t unknown015;
};

struct SearchArray
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_lambda_97a20c06(SearchArray* object, const uint8_t* key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries[index];
        if (entry->unknown015 == *key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace ns_Find_lambda_97a20c06

// @f4 0x1405f9e20
namespace ns_BSTArray_ForEach_TESQuestStageItem {
// BSTArray_ForEach_TESQuestStageItem: destroys every item an array points to with TESCondition_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void TESCondition_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_TESQuestStageItem(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            TESCondition_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_TESQuestStageItem

// @f4 0x1405f9f10
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_aaceff5c {
class TESFile;

// src: PC_PDB_2019 0x140153690
class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// src: RTTI
class TESQuest : public TESForm {};

class TESQuestStage;

// src: PC_PDB_2019 0x14072aae0
class TESCondition {
public:
    void InitItem(TESForm* owner);

    struct Item;
    Item* head;
};

// src: reasoned from the traversal result
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

// src: PC_PDB_2019 0x1405f92c0
class TESQuestStageItem {
public:
    void InitItem(TESForm* parent, TESQuestStage* parentStage)
    {
        if (TESCondition* condition = &conditions) {
            condition->InitItem(parent);
        }
        owner = parent;
        stage = parentStage;
        uint32_t formID = target.formID;
        if (formID && parent) {
            TESForm::AddCompileIndex(formID, parent->GetFile(-1));
            target.quest = dynamic_cast<TESQuest*>(TESForm::GetFormByNumericID(formID));
        }
    }

    TESCondition conditions;
    union {
        uint32_t formID;
        TESQuest* quest;
    } target;
    const char* logEntry;
    TESForm* owner;
    TESQuestStage* stage;
};

// src: reasoned from the references captured during stage item initialization
struct StageItemInitializer {
    TESQuestStage* stage;
    TESForm* owner;

    BSContainer::ForEachResult operator()(TESQuestStageItem* item) const
    {
        item->InitItem(owner, stage);
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1405f9f10
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSContainer::ForEachResult BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_aaceff5c(const StageItemInitializer& functor) const;

    // src: PC_PDB_2019 0x140026fa0
    class const_iterator {
    public:
        const_iterator() : current(nullptr) {}
        explicit const_iterator(const T* value) : current(value) {}

        const T& operator*() const { return *current; }
        bool operator!=(const const_iterator& other) const { return current != other.current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }

    private:
        const T* current;
    };

    const_iterator begin() const
    {
        if (!size) { return const_iterator(); }
        return const_iterator(static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? nullptr : static_cast<const T*>(this->data) + size);
    }
};

// src: PC_PDB_2019 0x1405f9f10
template <>
BSContainer::ForEachResult BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>::BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_aaceff5c(
    const StageItemInitializer& functor) const
{
    for (auto item : *this) {
        if (functor(item) == BSContainer::Stop) {
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_aaceff5c

// @f4 0x1405fa010
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_fd7e2e76 {
struct Inner18 { char pad[0x18]; unsigned short v; };
struct Inner14 { char pad[0x14]; unsigned int v; };
struct Item15 { char pad[0x15]; unsigned char b; };

struct Args {
    Inner18* a;
    Inner14* b;
    unsigned char flag;
    unsigned char arg;
};

struct Arr {
    Item15** data;
    unsigned int cap;
    unsigned int pad;
    unsigned int count;
    Item15** begin() { return count == 0 ? 0 : data; }
    Item15** end() { return count == 0 ? 0 : data + count; }
};

extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern void BGSStoryTeller_AddWaitingStageForQuest(void* g, unsigned int a, unsigned int b, unsigned int c);
extern void TESQuestStageItem_Resolve(Item15* item, unsigned int arg);

int BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_fd7e2e76(Arr* arr, Args* args)
{
    Item15** it = arr->begin();
    Item15** end = arr->end();
    for (; it != end; ++it) {
        Item15* item = *it;
        if (args->flag)
            BGSStoryTeller_AddWaitingStageForQuest(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, args->b->v, args->a->v, item->b);
        TESQuestStageItem_Resolve(item, args->arg);
    }
    return 1;
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_fd7e2e76

// @f4 0x1405fa120
namespace ns_BSStorage_Read_unsigned_char {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSStorage_Read_unsigned_char(char* arg0, char* arg1)
{
    uint8_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, uint8_t*)>(arg0))[4](arg0, 1, &out1);
    if (result2 == 0) {
        uint8_t value3 = out1;
        *reinterpret_cast<uint8_t*>(arg1) = value3;
    }
    return result2;
}
}   // namespace ns_BSStorage_Read_unsigned_char

// @f4 0x1405fa150
namespace ns_RemoveFirstEqual_TESQuestStageItem_ArrayEqualFunctor {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESQuestStageItem_ArrayEqualFunctor(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESQuestStageItem_ArrayEqualFunctor

// @f4 0x1405fa1f0
namespace ns_RemoveFirstEqual_TESQuestStageItem {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESQuestStageItem(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESQuestStageItem

// @f4 0x1405fa290
namespace ns_BSStorage_Write_unsigned_char {
// src: PDB 1.10.155
struct BSStorageDefs_StreamBuffer
{
    char pad0[0x10];
    unsigned char* pHead;
};

// src: PDB 1.10.155
struct BSStorage
{
    void** vftable;
    unsigned int refCount;
    BSStorageDefs_StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

typedef int (*WriteBytesFn)(BSStorage*, unsigned int, void*);

// src: PDB 1.10.155 -- BSStorage::PrepareStreamBuffer
extern "C" int BSStorage_PrepareStreamBuffer(BSStorage*, unsigned int);

// src: PDB 1.10.155 -- BSStorage::Write<unsigned char>
int BSStorage_Write_unsigned_char(BSStorage* self, unsigned char akValue)
{
    if (!self->UseStreamBuffer || self->upStreamBuffer == nullptr)
        return ((WriteBytesFn)self->vftable[5])(self, 1u, &akValue);

    int result = BSStorage_PrepareStreamBuffer(self, 1u);
    if (result == 0)
    {
        BSStorageDefs_StreamBuffer* buffer = self->upStreamBuffer;
        *buffer->pHead++ = akValue;
    }
    return result;
}
}   // namespace ns_BSStorage_Write_unsigned_char

// @f4 0x1405fa310
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ctor

// @f4 0x1405fa340
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_StageItemFinishedCallback {
uint64_t REFREventCallbacks_IEventCallbackFactory_RegisterFactory(uint64_t);

extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback[];

uint64_t REFREventCallbacks_ConcreteEventCallbackFactory_ctor_StageItemFinishedCallback(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((arg1 + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x4f)));
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(arg1);
    return arg1;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_ctor_StageItemFinishedCallback

// @f4 0x1405fa400
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_dtor {
struct TESQuestStageItem;  // TESQuestStageItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESQuestStageItemPtrArray::BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_dtor

// @f4 0x1405fa450
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_StageItemFinishedCallback {
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor_StageItemFinishedCallback(void** apThis)
{
	*apThis = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_dtor_StageItemFinishedCallback

// @f4 0x1405fa4c0
namespace ns_BSContainer_ArrayElementDeleter_TESQuestStageItem_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESCondition_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_TESQuestStageItem_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESCondition_dtor(apArg2, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_TESQuestStageItem_operator_call

// @f4 0x1405fa520
namespace ns_StageItemFinishedCallback_operator_call {
// Finishes one quest stage item; called with the stage data the callback carries.
void TESObjectREFR_Events_SendQuestStageItemDone(uint32_t unk1, uint16_t unk2, uint8_t unk3);

// src: RTTI .?AVStageItemFinishedCallback@@; slot 1 of its vtable runs the callback. Its real name is not known yet.
class StageItemFinishedCallback {
public:
    virtual void StageItemFinishedCallback_operator_call();  // vtable slot 1

    uint64_t unk08;
    uint32_t unk10;  // 10
    uint16_t unk14;  // 14
    uint8_t unk16;   // 16
};

// Passes the stored stage data on.
void StageItemFinishedCallback::StageItemFinishedCallback_operator_call()
{
    TESObjectREFR_Events_SendQuestStageItemDone(unk10, unk14, unk16);
}
}   // namespace ns_StageItemFinishedCallback_operator_call

// @f4 0x1405fa540
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_StageItemFinishedCallback {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfStageItemFinishedCallback; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfStageItemFinishedCallback(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_scalar_deleting_dtor_StageItemFinishedCallback

// @f4 0x1405fa5b0
namespace ns_StageItemFinishedCallback_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void REFREventCallbacks_IEventCallback_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* StageItemFinishedCallback_scalar_deleting_dtor(void* object, uint32_t flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_StageItemFinishedCallback_scalar_deleting_dtor

// @f4 0x1405fa610
namespace ns_TESQuestStageItem_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESCondition_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESQuestStageItem_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESCondition_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESQuestStageItem_scalar_deleting_dtor

// @f4 0x1405fa680
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Add

// @f4 0x1405fa6e0
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_AddUninitialized {
struct TESQuestStageItem;  // TESQuestStageItem

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestStageItemPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestStageItem*));
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1405fa720
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Clear {
struct TESQuestStageItem;  // TESQuestStageItem

// BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator>
struct TESQuestStageItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESQuestStageItemPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Clear

// @f4 0x1405fa750
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_StageItemFinishedCallback {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern const void* const StageItemFinishedCallback_vftable[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiInitFence);
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

namespace REFREventCallbacks {

class IEventCallback {
public:
    const void* const* pVftable;
    volatile long uiRefCount;

    void IncRef() {
        _InterlockedIncrement(&uiRefCount);
    }

    void DecRef() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            reinterpret_cast<void (*)(IEventCallback*, unsigned int)>(const_cast<void*>(pVftable[0]))(this, 1);
        }
    }
};

struct StageItemFinishedCallback : public IEventCallback {
    uint64_t unk10;

    static void* operator new(size_t auiSize) {
        return MemoryManager::GetSingleton()->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    StageItemFinishedCallback() {
        uiRefCount = 0;
        pVftable = StageItemFinishedCallback_vftable;
    }
};

} // namespace REFREventCallbacks

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* apPtr) {
        if (apPtr) {
            apPtr->IncRef();
        }
    }
    static void Release(T* apPtr) {
        if (apPtr) {
            apPtr->DecRef();
        }
    }
};

template <class T, template <class> class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apPtr = 0) : pPtr(apPtr) {
        TRefCount<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer() {
        TRefCount<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(T* apNew) {
        BSTSmartPointer spTemp(apNew);
        if (pPtr != spTemp.pPtr) {
            T* pOld = pPtr;
            pPtr = spTemp.pPtr;
            spTemp.pPtr = pOld;
        }
        return *this;
    }

    T* pPtr;
};

namespace REFREventCallbacks {

class IEventCallbackFactory {
public:
    virtual ~IEventCallbackFactory();
    virtual void Create(BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const = 0;
};

template <class T>
class ConcreteEventCallbackFactory : public IEventCallbackFactory {
public:
    virtual void Create(BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const;
};

// src: PC_PDB_2019 0x1405fa750
template <>
void ConcreteEventCallbackFactory<StageItemFinishedCallback>::Create(
    BSTSmartPointer<IEventCallback, BSTSmartPointerIntrusiveRefCount>& apNewObj) const {
    apNewObj = new StageItemFinishedCallback();
}

} // namespace REFREventCallbacks
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_Create_StageItemFinishedCallback

// @f4 0x1405fa800
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_StageItemFinishedCallback {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_StageItemFinishedCallback(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType_StageItemFinishedCallback

// @f4 0x1405fa810
namespace ns_TESQuestStageItem_GetFailQuest {
struct Object
{
    uint32_t TESQuestStageItem_GetFailQuest() const;

    uint8_t unk00[0x14];
    uint8_t unkBits : 1; // 0x14
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object::TESQuestStageItem_GetFailQuest() const
{
    return flag;
}
}   // namespace ns_TESQuestStageItem_GetFailQuest

// @f4 0x1405fa820
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_StageItemFinishedCallback {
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
    uint64_t unk50;
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_StageItemFinishedCallback(UnkObject* self) {
    return self->unk58;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_GetNext_StageItemFinishedCallback

// @f4 0x1405fa830
namespace ns_StageItemFinishedCallback_GetType {
extern void* StageItemFinishedCallback_sCallbackTypeC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459db198.
void* StageItemFinishedCallback_GetType()
{
    return &StageItemFinishedCallback_sCallbackTypeC;
}
}   // namespace ns_StageItemFinishedCallback_GetType

// @f4 0x1405fa840
namespace ns_StageItemFinishedCallback_Load {
struct Object;
struct StageItemFinishedCallback;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int vf4(int, void*);
};

struct StageItemFinishedCallback
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    unsigned short m14; // +0x14
    unsigned char m16; // +0x16
};

struct StackObj40
{
    uint8_t m0;
    uint8_t m0_hi; // +0x0
    unsigned char m2; // +0x2
};

unsigned char REFREventCallbacks_IEventCallback_Load(void*, void*);
int BGSNumericIDIndex_GetNumericID(void*);

bool StageItemFinishedCallback_Load(StageItemFinishedCallback* apThis, Object* akStorage)
{
    StackObj40 tmp;
    unsigned short tmp2;
    int value3;
    unsigned char result;
    int result2;
    int result3;
    int result4;
    int result5;
    result = REFREventCallbacks_IEventCallback_Load(apThis, akStorage);
    tmp.m0 = 0x0; tmp.m0_hi = 0x0;
    tmp.m2 = 0;
    unsigned char value5;
    if (result != 0)
    {
        result2 = akStorage->vf4(3, &tmp);
        if (result2 != 0)
        {
            value3 = result2;
            goto L_46;
        }
        value5 = 1;
    }
    else
    {
        value3 = result;
        L_46: ;
        value5 = 0;
    }
    result3 = BGSNumericIDIndex_GetNumericID(&tmp);
    apThis->m10 = result3;
    if (value5 != 0)
    {
        result4 = akStorage->vf4(2, &tmp2);
        if (result4 == 0)
        {
            apThis->m14 = tmp2;
            result5 = akStorage->vf4(1, &tmp2);
            if (result5 == 0)
            {
                apThis->m16 = (*(unsigned char*)&tmp2);
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_StageItemFinishedCallback_Load

// @f4 0x1405fa900
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_MoveItems

// @f4 0x1405fa930
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Remove {
void BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_Remove

// @f4 0x1405fa990
namespace ns_StageItemFinishedCallback_Save {
struct SourcePacket {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
    uint16_t shortValue;
    uint8_t byteValue;
};

struct HeaderBuffer {
    uint16_t unk00;
    uint8_t unk02;
};

struct WriteBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* current;
};

struct StreamWriter {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual int write(uint32_t size, void* data);

    uint64_t unk08Pad;
    WriteBuffer* buffer;
    uint8_t directWrite;
};

union ValueLocal {
    uint16_t shortValue;
    uint8_t byteValue;
};

extern "C" bool REFREventCallbacks_IEventCallback_Save(SourcePacket* source, StreamWriter* writer);
extern "C" void BGSNumericIDIndex_SetNumericID(HeaderBuffer* header, uint32_t count);
extern "C" int BSStorage_PrepareStreamBuffer(StreamWriter* writer, uint32_t size);

template <class T>
static inline bool writeInline(StreamWriter* writer, T& value)
{
    const uint32_t size = (uint32_t)sizeof(T);
    if (writer->directWrite && writer->buffer != 0) {
        if (BSStorage_PrepareStreamBuffer(writer, size) != 0)
            return false;
        WriteBuffer* buffer = writer->buffer;
        *(T*)buffer->current = value;
        buffer->current += size;
    } else {
        if (writer->write(size, &value) != 0)
            return false;
    }
    return true;
}

bool StageItemFinishedCallback_Save(SourcePacket* source, StreamWriter* writer)
{
    bool valid = REFREventCallbacks_IEventCallback_Save(source, writer);
    HeaderBuffer header;
    *(uint8_t*)&header = 0;
    *(uint8_t*)((char*)&header + 1) = 0;
    *(uint8_t*)((char*)&header + 2) = 0;
    BGSNumericIDIndex_SetNumericID(&header, source->count);

    if (valid) {
        if (writer->write(3, &header) != 0)
            return false;

        ValueLocal value;
        value.shortValue = source->shortValue;
        if (!writeInline(writer, value.shortValue))
            return false;

        value.byteValue = source->byteValue;
        if (!writeInline(writer, value.byteValue))
            return false;

        return true;
    }
    return false;
}
}   // namespace ns_StageItemFinishedCallback_Save

// @f4 0x1405faad0
namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_StageItemFinishedCallback {
struct StateNode;

struct StateNodeDispatch
{
    void (*stateMethods[4])();
    void (*InheritState)(StateNode* replacement, StateNode* previous);
};

struct StateNode
{
    const StateNodeDispatch* dispatch;
};

struct StateOwner
{
    uint8_t ownerState[0x58];
    StateNode* current;

    void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_StageItemFinishedCallback(StateNode* replacement);
};

void StateOwner::REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_StageItemFinishedCallback(StateNode* replacement)
{
    StateNode* previous = current;
    if (previous)
        replacement->dispatch->InheritState(replacement, previous);
    current = replacement;
}
}   // namespace ns_REFREventCallbacks_ConcreteEventCallbackFactory_SetNext_StageItemFinishedCallback

// @f4 0x1429d7540
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestStage {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestStage();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestStage() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestStage);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestStage

// @f4 0x1429d7570
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuestStage {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuestStage(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESQuestStage

// @f4 0x1429d7580
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage

// @f4 0x1429d7590
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage

// @f4 0x1429d75a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage

// @f4 0x1429d75b0
namespace ns_init_StageItemFinishedCallback_sCallbackTypeC {
class BSFixedString;

extern BSFixedString StageItemFinishedCallback_sCallbackTypeC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_StageItemFinishedCallback_sCallbackTypeC();
extern int atexit_atonexit(void (*cleanup)());

void init_StageItemFinishedCallback_sCallbackTypeC()
{
    BSFixedString_ctor_char(&StageItemFinishedCallback_sCallbackTypeC, "QuestStage");
    atexit_atonexit(atexit_StageItemFinishedCallback_sCallbackTypeC);
}
}   // namespace ns_init_StageItemFinishedCallback_sCallbackTypeC

// @f4 0x1429d75e0
namespace ns_init_DEG_15_TESQuestStage {
extern float DEG_1_TESQuestStage;
extern float real_41700000;
extern float DEG_15_TESQuestStage;

void init_DEG_15_TESQuestStage()
{
	DEG_15_TESQuestStage = real_41700000 * DEG_1_TESQuestStage;
}
}   // namespace ns_init_DEG_15_TESQuestStage

// @f4 0x1429d7600
namespace ns_init_DEG_1_TESQuestStage {
extern float DEG_TO_RAD_TESQuestStage;
extern float DEG_1_TESQuestStage;

void init_DEG_1_TESQuestStage()
{
    DEG_1_TESQuestStage = DEG_TO_RAD_TESQuestStage;
}
}   // namespace ns_init_DEG_1_TESQuestStage

// @f4 0x1429d7620
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESQuestStage {
extern unsigned char EmptyIdentifierSC_TESQuestStage[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESQuestStage()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESQuestStage, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESQuestStage

// @f4 0x1429d7630
namespace ns_init_LogEntryS {
void atexit_LogEntryS();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LogEntryS()
{
    atexit_atonexit(atexit_LogEntryS);
}
}   // namespace ns_init_LogEntryS

// @f4 0x1429d7640
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESQuestStage {
extern float fHk2BSScaleSC_TESQuestStage;
extern float fBS2HkScaleSC_TESQuestStage;

float init_bhkConvert_fBS2HkScaleSC_TESQuestStage()
{
    fBS2HkScaleSC_TESQuestStage = 1.0f / fHk2BSScaleSC_TESQuestStage;
    return 1.0f / fHk2BSScaleSC_TESQuestStage;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESQuestStage

// @f4 0x1429d7660
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuestStage {
extern float DEG_15_TESQuestStage;
extern float fMaxAngleToConsiderForwardC_TESQuestStage;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuestStage()
{
    fMaxAngleToConsiderForwardC_TESQuestStage = DEG_15_TESQuestStage;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESQuestStage

// @f4 0x1429d7680
namespace ns_init_Movement_Constants_fSmallAngleS_TESQuestStage {
extern float DEG_1_TESQuestStage;
extern float fSmallAngleS_TESQuestStage;

void init_Movement_Constants_fSmallAngleS_TESQuestStage()
{
    fSmallAngleS_TESQuestStage = DEG_1_TESQuestStage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESQuestStage

// @f4 0x1429d76a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESQuestStage {
extern float DEG_1_TESQuestStage;
extern float fSmallAngleSpeedS_TESQuestStage;

void init_Movement_Constants_fSmallAngleSpeedS_TESQuestStage()
{
    fSmallAngleSpeedS_TESQuestStage = DEG_1_TESQuestStage;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESQuestStage

// @f4 0x1429d76c0
namespace ns_init_sQuestStageCallbackFactory {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_atonexit(void (*handler)());
void atexit_sQuestStageCallbackFactory();

extern char StageItemFinishedCallback_sCallbackTypeC;
extern void* sQuestStageCallbackFactory;
extern char sQuestStageCallbackFactory_pType_0[0x50];
extern void* sQuestStageCallbackFactory_pNext;
extern void* REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_sQuestStageCallbackFactory()
{
    const char* name = BSFixedString_QString(&StageItemFinishedCallback_sCallbackTypeC);
    sQuestStageCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback;
    sQuestStageCallbackFactory_pNext = 0;
    strncpy_s(sQuestStageCallbackFactory_pType_0, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&sQuestStageCallbackFactory);
    atexit_atonexit(atexit_sQuestStageCallbackFactory);
}
}   // namespace ns_init_sQuestStageCallbackFactory

// @f4 0x1429d7720
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESQuestStage {
extern float fBS2HkScaleSC_TESQuestStage;
extern float vBS2HkScaleSC_TESQuestStage;
extern float vBS2HkScaleSC_m128_f32_1_TESQuestStage;
extern float vBS2HkScaleSC_m128_f32_2_TESQuestStage;

void init_bhkConvert_vBS2HkScaleSC_TESQuestStage()
{
	vBS2HkScaleSC_TESQuestStage = fBS2HkScaleSC_TESQuestStage;
	vBS2HkScaleSC_m128_f32_1_TESQuestStage = fBS2HkScaleSC_TESQuestStage;
	vBS2HkScaleSC_m128_f32_2_TESQuestStage = fBS2HkScaleSC_TESQuestStage;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESQuestStage

// @f4 0x1429d7750
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESQuestStage {
extern float fHk2BSScaleSC_TESQuestStage;
extern float vHk2BSScaleSC_TESQuestStage;
extern float vHk2BSScaleSC_m128_f32_1_TESQuestStage;
extern float vHk2BSScaleSC_m128_f32_2_TESQuestStage;

void init_bhkConvert_vHk2BSScaleSC_TESQuestStage()
{
	vHk2BSScaleSC_TESQuestStage = fHk2BSScaleSC_TESQuestStage;
	vHk2BSScaleSC_m128_f32_1_TESQuestStage = fHk2BSScaleSC_TESQuestStage;
	vHk2BSScaleSC_m128_f32_2_TESQuestStage = fHk2BSScaleSC_TESQuestStage;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESQuestStage

// @f4 0x142b6f240
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestStage {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESQuestStage

// @f4 0x142b6f2a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESQuestStage

// @f4 0x142b6f2b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESQuestStage

// @f4 0x142b6f2c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESQuestStage

// @f4 0x142b6f2d0
namespace ns_atexit_StageItemFinishedCallback_sCallbackTypeC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StageItemFinishedCallback_sCallbackTypeC;
void BSFixedString_dtor(void *object);

void atexit_StageItemFinishedCallback_sCallbackTypeC() { BSFixedString_dtor(&StageItemFinishedCallback_sCallbackTypeC); }
}   // namespace ns_atexit_StageItemFinishedCallback_sCallbackTypeC

// @f4 0x142b6f2e0
namespace ns_atexit_LogEntryS {
struct MemoryPool;

void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);

extern MemoryPool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* LogEntryS_2;

void atexit_LogEntryS()
{
    void* object = LogEntryS_2;
    if (object != NULL)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
        LogEntryS_2 = NULL;
    }
}
}   // namespace ns_atexit_LogEntryS

// @f4 0x142b6f340
namespace ns_atexit_sQuestStageCallbackFactory {
extern unsigned char REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback[];
extern void* sQuestStageCallbackFactory;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void atexit_sQuestStageCallbackFactory()
{
    sQuestStageCallbackFactory = REFREventCallbacks_ConcreteEventCallbackFactory_vftable_StageItemFinishedCallback;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&sQuestStageCallbackFactory);
    REFREventCallbacks_IEventCallbackFactory_dtor(&sQuestStageCallbackFactory);
}
}   // namespace ns_atexit_sQuestStageCallbackFactory
