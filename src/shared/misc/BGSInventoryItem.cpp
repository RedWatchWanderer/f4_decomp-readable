// Functions of shared/misc/BGSInventoryItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include "BSScrapArray.h"
#include "shared/BSTArrayIterator.h"
#include "shared/ManagedObject.h"
#include "shared/RefObject.h"
#include "shared/SourceStruct.h"
#include "TESObjectREFR.h"
#include "shared/BGSObjectInstance.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSExtraData.h"
#include "shared/HandleManager.h"
#include "fields/BGSInventoryItem.h"
#include "types/ScrapHeap.h"
#include "types/ExtraDataList.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/TESWeightForm.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSEquipSlot.h"
#include "enums/BSContainer.h"
#include "enums/EXTRA_DATA_TYPE.h"
#include "types/BGSInventoryEquipSlots.h"
#include "layout/BGSInventoryItem.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"

// @f4 0x1401a5530  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSInventoryItem_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1401a5550  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSInventoryItem_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::BGSInventoryItem_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x1401a5590  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSInventoryItem_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1401a55a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInventoryItem_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryItem_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_lambda_3917b636_operator_call

// @f4 0x1401a55f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInventoryItem_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSInventoryItem_lambda_4b841932_operator_call

// @f4 0x1401a5640  shared/misc/BGSInventoryItem.cpp:496
namespace ns_BGSInventoryItem_Stack_ctor_ExtraDataList {
struct ExtraDataList {
  long uiRefCount;
};
struct BSIntrusiveRefCounted {
  BSIntrusiveRefCounted() : references(0) {}
  uint32_t references;
};
class BGSInventoryItem {
public:
  class Stack : public BSIntrusiveRefCounted {
  public:
    Stack(ExtraDataList *extra, uint32_t count, uint16_t flags);
    virtual ~Stack();
    void *spNextStack;
    ExtraDataList *spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
  };
};

// src: RTTI and modding community BGSInventoryItem::Stack; construction retaining its extra data.
BGSInventoryItem::Stack::Stack(ExtraDataList *extra, uint32_t auiCount,
                                uint16_t ausFlags)
    : BSIntrusiveRefCounted(), spNextStack(0), spExtra(extra) {
  if (extra)
    _InterlockedIncrement(&extra->uiRefCount);
  this->uiCount = auiCount;
  this->usFlags = ausFlags;
}
}   // namespace ns_BGSInventoryItem_Stack_ctor_ExtraDataList

// @f4 0x1401a5680  shared/misc/BGSInventoryItem.cpp:507
namespace ns_BGSInventoryItem_Stack_ctor {
// src: RTTI (base of BGSInventoryItem::Stack)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;

    BSIntrusiveRefCounted() : refCount(0) {}
};

class ExtraDataList : public BSIntrusiveRefCounted
{
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->refCount));
    }

    T* pPtr;
};

class BGSInventoryItem
{
public:
    // src: RTTI
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        Stack(const Stack& other);
        virtual void* DeleteThis(uint32_t flags);

        Stack* spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };
};

// src: RTTI (copy constructor of BGSInventoryItem::Stack; the copy starts unlinked with no references)
BGSInventoryItem::Stack::Stack(const Stack& arSourceStack)
    : spNextStack(0), spExtra(arSourceStack.spExtra), uiCount(arSourceStack.uiCount), usFlags(arSourceStack.usFlags)
{
}
}   // namespace ns_BGSInventoryItem_Stack_ctor

// @f4 0x1401a56d0  shared/misc/BGSInventoryItem.cpp:531
namespace ns_BGSInventoryItem_Stack_dtor {
extern "C" void ExtraDataList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void* BGSInventoryItem_Stack_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct ExtraDataList {
    volatile long uiRefCount;
};

struct RefCounted2_1401a56d0 {
    void** vtbl;
    volatile long refCount;
};

struct Stack {
    void** vtbl;
    uint8_t unk08[8];
    RefCounted2_1401a56d0* spNextStack;
    RefCounted2_1401a56d0* spExtra;
};

extern "C" void BGSInventoryItem_Stack_dtor(Stack* self)
{
    ExtraDataList* rdi = reinterpret_cast<ExtraDataList*>(self->spExtra);
    self->vtbl = &BGSInventoryItem_Stack_vftable;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->uiRefCount) == 0) {
            ExtraDataList_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    RefCounted2_1401a56d0* rcx = self->spNextStack;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = rcx->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace ns_BGSInventoryItem_Stack_dtor

// @f4 0x1401a5760  shared/misc/BGSInventoryItem.cpp:514
namespace ns_BGSInventoryItem_Stack_MakeDeepCopy {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_1401a5760;
struct Stack;
struct ExtraDataList;
struct BSTSmartPointer_BGSInventoryItem_Stack;
struct BGSInventoryItem_Stack;
struct Object6_1401a5760;
struct Object7_1401a5760;
struct Object8_1401a5760;
struct Object9_1401a5760;
struct Object10_1401a5760;

struct Object_1401a5760
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object9_1401a5760* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
    unsigned short m24; // +0x24
};

struct Stack
{
    void MakeDeepCopy(BSTSmartPointer_BGSInventoryItem_Stack* arspOutCopy) const;
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    ExtraDataList* spExtra; // +0x18
    int uiCount; // +0x20
    unsigned short usFlags; // +0x24
};

struct ExtraDataList
{
    int uiRefCount; // +0x0
};

struct BSTSmartPointer_BGSInventoryItem_Stack
{
    BGSInventoryItem_Stack* pPtr; // +0x0
};

struct BGSInventoryItem_Stack
{
    virtual ~BGSInventoryItem_Stack();
    int uiRefCount; // +0x8
};

struct Object6_1401a5760
{
    Object7_1401a5760* m0; // +0x0
};

struct Object7_1401a5760
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    Object8_1401a5760* m18; // +0x18
    int m20; // +0x20
    unsigned short m24; // +0x24
};

struct Object8_1401a5760
{
    int m0; // +0x0
};

struct Object9_1401a5760
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object10_1401a5760
{
    void* m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BGSInventoryItem_Stack_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
Object_1401a5760* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);

// src: PC_PDB_2019 0x1401a5760
void Stack::MakeDeepCopy(BSTSmartPointer_BGSInventoryItem_Stack* arspOutCopy) const
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object_1401a5760* result2 = (Object_1401a5760*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
    Object_1401a5760* value5;
    if (result2 != 0)
    {
        result2->m8 = 0;
        result2->m0 = BGSInventoryItem_Stack_vftable;
        result2->m10 = 0;
        result2->m18 = this->spExtra;
        if (this->spExtra != 0)
        {
            _InterlockedIncrement((long*)&this->spExtra->uiRefCount);
        }
        result2->m20 = this->uiCount;
        result2->m24 = this->usFlags;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    if (value5 != (void*)arspOutCopy->pPtr)
    {
        BGSInventoryItem_Stack* value7 = arspOutCopy->pPtr;
        if (value5 != 0)
        {
            void* value6 = arspOutCopy->pPtr;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (BGSInventoryItem_Stack*)value6;
        }
        arspOutCopy->pPtr = (BGSInventoryItem_Stack*)value5;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->uiRefCount) == 0)
            {
                delete value7;
            }
        }
    }
    Object6_1401a5760* sub = (Object6_1401a5760*)&this->m10;
    Object_1401a5760* cur = value5;
    Object6_1401a5760* psourceStack = sub;
    while (psourceStack->m0 != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        Object_1401a5760* result5 = (Object_1401a5760*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
        Object_1401a5760* value17;
        if (result5 != 0)
        {
            Object7_1401a5760* value14 = psourceStack->m0;
            result5->m8 = 0;
            result5->m0 = BGSInventoryItem_Stack_vftable;
            result5->m10 = 0;
            result5->m18 = value14->m18;
            if (value14->m18 != 0)
            {
                _InterlockedIncrement((long*)&value14->m18->m0);
            }
            result5->m20 = value14->m20;
            result5->m24 = value14->m24;
            value17 = result5;
        }
        else
        {
            value17 = 0;
        }
        if (value17 != (void*)cur->m10)
        {
            Object9_1401a5760* value19 = cur->m10;
            if (value17 != 0)
            {
                void* value18 = cur->m10;
                _InterlockedIncrement((long*)&value17->m8);
                value19 = (Object9_1401a5760*)value18;
            }
            cur->m10 = (Object9_1401a5760*)value17;
            if (value19 != 0)
            {
                if (_InterlockedDecrement((long*)&value19->uiRefCount) == 0)
                {
                    value19->vf0(1);
                }
            }
        }
        Object10_1401a5760* sub2 = (Object10_1401a5760*)&psourceStack->m0->m10;
        cur = (Object_1401a5760*)cur->m10;
        psourceStack = (Object6_1401a5760*)sub2;
    }
}
}   // namespace ns_BGSInventoryItem_Stack_MakeDeepCopy

// @f4 0x1401a5900  shared/misc/BGSInventoryItem.cpp:552
namespace ns_BGSInventoryItem_Stack_operator_eq {
struct BGSInventoryItem_Stack {
  bool HaveCompatibleStackData(const BGSInventoryItem_Stack *other) const;
  uint8_t unknown00[0x18];
  void *spExtra;
  uint32_t uiCount;
  uint16_t usFlags;
};
extern bool ExtraDataList_CompareListForContainer(void *first, void *second);
// src: reasoned comparison of stack flags and their extra-data equivalence.
bool BGSInventoryItem_Stack::HaveCompatibleStackData(
    const BGSInventoryItem_Stack *arCompStack) const {
  if (((usFlags ^ arCompStack->usFlags) & ~0x17) == 0 &&
      !ExtraDataList_CompareListForContainer(spExtra, arCompStack->spExtra))
    return true;
  return false;
}
}   // namespace ns_BGSInventoryItem_Stack_operator_eq

// @f4 0x1401a5940  shared/misc/BGSInventoryItem.cpp:562
namespace ns_BGSInventoryItem_Stack_IsUIEqual {
struct BGSInventoryItem_Stack {
  bool HaveEquivalentStackData(const BGSInventoryItem_Stack *other) const;
  uint8_t unknown00[0x18];
  void *spExtra;
  uint32_t uiCount;
  uint16_t usFlags;
};
extern bool ExtraDataList_CompareListForUI(void *first, void *second);
// src: reasoned comparison of stack flags and their extra-data equivalence.
bool BGSInventoryItem_Stack::HaveEquivalentStackData(
    const BGSInventoryItem_Stack *arCompStack) const {
  if (((usFlags ^ arCompStack->usFlags) & ~0x17) == 0 &&
      !ExtraDataList_CompareListForUI(spExtra, arCompStack->spExtra))
    return true;
  return false;
}
}   // namespace ns_BGSInventoryItem_Stack_IsUIEqual

// @f4 0x1401a5980  shared/misc/BGSInventoryItem.cpp:575
namespace ns_BGSInventoryItem_Stack_HasKeyword {
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};
class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t uiRefCount;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        bool HasKeyword(const BGSKeyword* keyword, const BGSKeywordForm* form) const;
    };
};

// src: PC_PDB_2019 0x1401a5980
bool BGSInventoryItem::Stack::HasKeyword(const BGSKeyword* apKeyword, const BGSKeywordForm* apBaseKeywords) const
{
    return spExtra->HasKeyWordOnAlias(apKeyword) || (apBaseKeywords && apBaseKeywords->HasKeyword(apKeyword, spExtra->GetInstanceData()));
}
}   // namespace ns_BGSInventoryItem_Stack_HasKeyword

// @f4 0x1401a5a00  shared/misc/BGSInventoryItem.cpp:758
extern "C" void ExtraDataList_SaveGame(void* self, void* writer);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Writer_1401a5a00 {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

struct Node_1401a5a00 {
    uint8_t unk00[0x10];
    Node_1401a5a00* spNextStack;
    void* spExtra;
    uint32_t uiCount;
    uint16_t usFlags;
};

extern "C" void BGSInventoryItem_Stack_SaveGame(Node_1401a5a00* self, Writer_1401a5a00* writer)
{
    do {
        ExtraDataList_SaveGame(self->spExtra, writer);
        uint32_t edi = writer->iBufferPosition + 4;
        uint32_t ebp = self->uiCount;
        if (edi > writer->iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(writer, edi);
        }
        *reinterpret_cast<uint32_t*>(writer->Buffer + writer->iBufferPosition) = ebp;
        writer->iBufferPosition = edi;
        uint16_t bp = self->usFlags;
        edi += 2;
        if (edi > writer->iBufferSize) {
            BGSSaveGameBuffer_ExpandBuffer(writer, edi);
        }
        *reinterpret_cast<uint16_t*>(writer->Buffer + writer->iBufferPosition) = bp;
        writer->iBufferPosition = edi;
        self = self->spNextStack;
    } while (self != nullptr);
}

// @f4 0x1401a5aa0  shared/misc/BGSInventoryItem.cpp:800
namespace ns_BGSInventoryItem_Stack_LoadGame {
// src: PC_PDB_2019 0x1401a5aa0

class BGSLoadFormBuffer;
class BSExtraData;
class ExtraDataList;

extern uint8_t MemoryManager_Instance_cbuffer[];        // the memory manager instance
extern unsigned int MemoryManager_Instance_uiinitFence;     // its init fence

extern "C" void BaseExtraList_RemoveExtra_BSExtraData(void* apBaseExtraList, void* apExtra, bool abArg);
extern "C" void* ExtraDataList_GetOutfitItem(void* apExtraList);
extern "C" void ExtraDataList_LoadGame(void* apExtraList, BGSLoadFormBuffer* apLoadGameBuffer);
extern "C" void* TESForm_GetFormByNumericID(unsigned int auiFormID);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* apLoadGameBuffer, void* apData, unsigned int auiSize, unsigned int auiCount);
extern "C" void* MemoryManager_Allocate(void* apManager, unsigned __int64 auiSize, unsigned int auiAlignment, bool abZero);
extern "C" void MemoryManager_UpdateInitState(void* apManager, unsigned int* apuiInitFence);
extern "C" void BSReadWriteLock_LockForWrite(void* apLock);
extern "C" void BSReadWriteLock_UnlockWrite(void* apLock);


// The list of extra data attached to an item.
class BaseExtraList
{
public:
    virtual void Unk_00();

    void* ppTail;      // +0x08
    void* pFlags;      // +0x10
};

// The reference-counting policy of the engine's smart pointer.
struct BSTSmartPointerIntrusiveRefCount
{
};

// A reference-counted pointer to an engine object.
template <class T, class TRefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(T* apObject);   // declared only

    T* pPtr;
};

// An owned list of extra data entries, 0x28 bytes.
class ExtraDataList
{
public:
    __declspec(nothrow) ExtraDataList();

    static void* operator new(size_t auiSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
    }

    virtual void Unk_00();

    BaseExtraList ExtraData;      // +0x08
    BSReadWriteLock ExtraRWLock;         // +0x20
};

// The extra data entry holding an outfit form id.
class BSExtraData
{
public:
    virtual void Unk_00();

    BSExtraData* m_pNext;         // +0x08
    void* m_pUnk10;        // +0x10
    uint32_t m_uiFormID;   // +0x18
};

// Write access to a read/write lock: enter with the lock, leave once the work is done.
class ExtraDataWriteLock
{
public:
    void Enter(BSReadWriteLock& arLock)
    {
        m_pLock = &arLock;
        BSReadWriteLock_LockForWrite(m_pLock);
    }

    void Leave()
    {
        if (m_pLock)
            BSReadWriteLock_UnlockWrite(m_pLock);
    }

    BSReadWriteLock* m_pLock;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual void Unk_00();
        void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

        uint32_t uiRefCount;      // +0x08
        void* spNextStack;        // +0x10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;   // +0x18
        uint32_t uiCount;         // +0x20
        uint16_t usFlags;         // +0x24
    };
};

void BGSInventoryItem::Stack::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!spExtra.pPtr)
        spExtra = new ExtraDataList;

    ExtraDataList_LoadGame(spExtra.pPtr, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &uiCount, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usFlags, 2, 2);

    BSExtraData* pOutfit = (BSExtraData*)ExtraDataList_GetOutfitItem(spExtra.pPtr);
    if (pOutfit)
    {
        if (!TESForm_GetFormByNumericID(pOutfit->m_uiFormID))
        {
            ExtraDataList* pExtra = spExtra.pPtr;
            ExtraDataWriteLock writeLock;
            writeLock.Enter(pExtra->ExtraRWLock);
            BaseExtraList_RemoveExtra_BSExtraData(&pExtra->ExtraData, pOutfit, true);
            writeLock.Leave();

            --uiCount;
        }
    }
}
}   // namespace ns_BGSInventoryItem_Stack_LoadGame

// @f4 0x1401a5ca0  shared/misc/BGSInventoryItem.cpp:535
namespace ns_BGSInventoryItem_Stack_operator_assign {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Extra data shared between stacks; the reference count is its first member.
struct ExtraDataList
{
    volatile long uiRefCount;
};

struct BSTSmartPointer_ExtraDataList
{
    ExtraDataList* pPtr;

    BSTSmartPointer_ExtraDataList(const BSTSmartPointer_ExtraDataList& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            _InterlockedIncrement(&other.pPtr->uiRefCount);
    }
};

void BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler(BSTSmartPointer_ExtraDataList* target, const BSTSmartPointer_ExtraDataList* source);

// Base of objects shared through intrusive smart pointers.
struct BSIntrusiveRefCounted
{
    long refCount;

    BSIntrusiveRefCounted() : refCount(0) {}
};

template <class T>
struct BSTSmartPointer
{
    T* pPtr;

    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(T* object)
    {
        T* previous = pPtr;
        if (object != previous)
        {
            if (object)
                object->IncRef();
            pPtr = object;
            if (previous)
                previous->DecRef();
        }
        return *this;
    }
};

struct BGSInventoryItem
{
    class Stack : public BSIntrusiveRefCounted
    {
    public:
        virtual ~Stack();

        static void* operator new(size_t size) { return Allocate(size); }
        static void operator delete(void* memory);

        Stack(const Stack& other)
            : BSIntrusiveRefCounted(), spNextStack(), spExtra(other.spExtra), uiCount(other.uiCount), usFlags(other.usFlags)
        {
        }

        void IncRef() { _InterlockedIncrement(&refCount); }
        void DecRef()
        {
            if (_InterlockedDecrement(&refCount) == 0)
                delete this;
        }

        Stack& BGSInventoryItem_Stack_operator_assign(const Stack& other);

        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer_ExtraDataList spExtra;
        int32_t uiCount;
        uint16_t usFlags;

    };
};

// Copies the stack's extra data, count and flags, and gives this stack its own copy of the following stack.
BGSInventoryItem::Stack& BGSInventoryItem::Stack::BGSInventoryItem_Stack_operator_assign(const Stack& arSourceStack)
{
    BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler(&spExtra, &arSourceStack.spExtra);
    uiCount = arSourceStack.uiCount;
    usFlags = arSourceStack.usFlags;
    if (arSourceStack.spNextStack.pPtr)
        spNextStack = new Stack(*arSourceStack.spNextStack.pPtr);
    else
        spNextStack = 0;
    return *this;
}
}   // namespace ns_BGSInventoryItem_Stack_operator_assign

// @f4 0x1401a5e80  shared/misc/BGSInventoryItem.cpp:60
uint64_t BGSInventoryItem_Stack_MakeDeepCopy(uint64_t, uint64_t);

uint64_t BGSInventoryItem_ctor_Stack(uint64_t self, uint64_t apObject, uint64_t arStack)
{
    *reinterpret_cast<uint64_t*>(self) = apObject;
    *reinterpret_cast<uint64_t*>(self + 0x8) = 0;
    BGSInventoryItem_Stack_MakeDeepCopy(arStack, self + 0x8);
    return self;
}

// @f4 0x1401a5eb0  shared/misc/BGSInventoryItem.cpp:66
namespace ns_BGSInventoryItem_ctor {
class TESBoundObject;

// A counted reference to an object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

// An item in an inventory: its form and its stacks.  src: modding community (Buffout 4 PDB)
class BGSInventoryItem {
public:
    // One stack of the item.  src: modding community (Buffout 4 PDB)
    class Stack {
    public:
        // BGSInventoryItem::Stack::MakeDeepCopy  // src: modding community (Buffout 4 PDB)
        void BGSInventoryItem_Stack_MakeDeepCopy(BSTSmartPointer<Stack>& copy);
    };

    BGSInventoryItem(BGSInventoryItem& other);

    TESBoundObject* pObject;  // src: modding community
    BSTSmartPointer<Stack> spStackData;  // src: modding community
};

// Copies the item with deep copies of its stacks.  src: modding community (Buffout 4 PDB, name); body src: reasoned
BGSInventoryItem::BGSInventoryItem(BGSInventoryItem& arItem) : pObject(arItem.pObject)
{
    arItem.spStackData.pPtr->BGSInventoryItem_Stack_MakeDeepCopy(spStackData);
}
}   // namespace ns_BGSInventoryItem_ctor

// @f4 0x1401a5ef0  shared/misc/BGSInventoryItem.cpp:73
namespace ns_BGSInventoryItem_ctor_2 {
class Stack {
public:
  virtual ~Stack();
  long uiRefCount;
};
struct BSTSmartPointer_BGSInventoryItem_Stack {
  Stack *pPtr;
  BSTSmartPointer_BGSInventoryItem_Stack(const BSTSmartPointer_BGSInventoryItem_Stack &source) : pPtr(source.pPtr) {
    if (source.pPtr)
      _InterlockedIncrement(&source.pPtr->uiRefCount);
  }
  void Reset() {
    Stack *previous = pPtr;
    if (previous) {
      pPtr = 0;
      if (_InterlockedDecrement(&previous->uiRefCount) == 0)
        delete previous;
    }
  }
};
// src: reasoned — transfers an entry key and its intrusive state reference.
struct TransferredStateEntry {
  void *pObject;
  BSTSmartPointer_BGSInventoryItem_Stack spStackData;
  TransferredStateEntry(TransferredStateEntry &&source);
};
TransferredStateEntry::TransferredStateEntry(TransferredStateEntry &&arItem)
    : pObject(arItem.pObject), spStackData(arItem.spStackData) {
  arItem.pObject = 0;
  arItem.spStackData.Reset();
}
}   // namespace ns_BGSInventoryItem_ctor_2

// @f4 0x1401a5f50  shared/misc/BGSInventoryItem.cpp:78
struct RefCountedObject_1401a5f50 {
    void* vtable;
    volatile long refCount;
};

extern "C" {
    typedef void (*BGSInventoryItem_dtor_VirtualCall)(void*, int);
}

extern "C" void BGSInventoryItem_dtor(void** obj_ptr_container)
{
    void** container = obj_ptr_container;
    RefCountedObject_1401a5f50* obj = (RefCountedObject_1401a5f50*)container[1];

    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            void** vtable = (void**)obj->vtable;
            BGSInventoryItem_dtor_VirtualCall func = (BGSInventoryItem_dtor_VirtualCall)vtable[0];
            func(obj, 1);
        }
    }
}

// @f4 0x1401a6070  shared/misc/BGSInventoryItem.cpp:109
namespace ns_BGSInventoryItem_operator_assign {
struct InventoryForm;

struct Stack
{
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct BSTSmartPointer_BGSInventoryItem_Stack
{
    Stack* pPtr;

    static void ReleaseStack(Stack* stack)
    {
        if (stack && !_InterlockedDecrement(&stack->uiRefCount))
            stack->DeleteThis(1);
    }

    void TakeFrom(BSTSmartPointer_BGSInventoryItem_Stack& source)
    {
        pPtr = nullptr;
        if (source.pPtr)
        {
            pPtr = source.pPtr;
            source.pPtr = nullptr;
        }
    }

    void Adopt(Stack* replacement)
    {
        Stack* previous = pPtr;
        if (previous != replacement)
        {
            pPtr = replacement;
            replacement = previous;
        }
        ReleaseStack(replacement);
    }

    void Release()
    {
        if (pPtr && !_InterlockedDecrement(&pPtr->uiRefCount))
            pPtr->DeleteThis(1);
    }
};

void BGSInventoryItem_Stack_MakeDeepCopy(const Stack* source, BSTSmartPointer_BGSInventoryItem_Stack* result);

struct InventoryItem
{
    InventoryForm* pObject;
    BSTSmartPointer_BGSInventoryItem_Stack spStackData;

    InventoryItem& BGSInventoryItem_operator_assign(const InventoryItem& source);
};

InventoryItem& InventoryItem::BGSInventoryItem_operator_assign(const InventoryItem& arRhs)
{
    InventoryItem copy = {arRhs.pObject, {nullptr}};
    BGSInventoryItem_Stack_MakeDeepCopy(arRhs.spStackData.pPtr, &copy.spStackData);

    Stack* replacement = copy.spStackData.pPtr;
    pObject = copy.pObject;
    copy.spStackData.TakeFrom(spStackData);
    spStackData.Adopt(replacement);
    copy.spStackData.Release();
    return *this;
}
}   // namespace ns_BGSInventoryItem_operator_assign

// @f4 0x1401a6120  shared/misc/BGSInventoryItem.cpp:100
namespace ns_BGSInventoryItem_operator_assign_2 {
struct BGSInventoryItem_Stack {
    void** vtable;
    volatile long uiRefCount;
};

struct BGSInventoryItem {
    void* pObject;
    BGSInventoryItem_Stack* spStackData;
};

extern "C" BGSInventoryItem* BGSInventoryItem_operator_assign_2(BGSInventoryItem* self, BGSInventoryItem* arRhs)
{
    void* tmp = self->pObject;
    void* otherPtr = arRhs->pObject;
    arRhs->pObject = tmp;
    self->pObject = otherPtr;

    BGSInventoryItem_Stack* oldRef = arRhs->spStackData;
    arRhs->spStackData = nullptr;

    BGSInventoryItem_Stack* selfRef = self->spStackData;
    if (selfRef != nullptr) {
        arRhs->spStackData = selfRef;
        self->spStackData = nullptr;
    }

    BGSInventoryItem_Stack* cur = self->spStackData;
    if (cur != oldRef) {
        self->spStackData = oldRef;
        oldRef = cur;
    }

    if (oldRef != nullptr) {
        if (_InterlockedDecrement(&oldRef->uiRefCount) == 0) {
            void** vt = oldRef->vtable;
            reinterpret_cast<void(__fastcall*)(BGSInventoryItem_Stack*, int)>(vt[0])(oldRef, 1);
        }
    }

    return self;
}
}   // namespace ns_BGSInventoryItem_operator_assign_2

// @f4 0x1401a6190  shared/misc/BGSInventoryItem.cpp:116
namespace ns_BGSInventoryItem_ShareWith {
extern "C" long _InterlockedIncrement(long* value);
extern "C" long _InterlockedDecrement(long* value);

struct Stack
{
    virtual ~Stack();
    long uiRefCount;
};

struct BGSInventoryItem
{
    void* pObject;
    Stack* spStackData;
    void ShareWith(BGSInventoryItem& destination);
};

void BGSInventoryItem::ShareWith(BGSInventoryItem& arRhs)
{
    arRhs.pObject = pObject;

    Stack* newValue = spStackData;
    Stack* oldValue = arRhs.spStackData;

    if (newValue == oldValue)
        return;

    if (newValue != NULL)
        _InterlockedIncrement(&newValue->uiRefCount);

    arRhs.spStackData = newValue;

    if (oldValue == NULL)
        return;

    if (_InterlockedDecrement(&oldValue->uiRefCount) == 0)
        delete oldValue;
}
}   // namespace ns_BGSInventoryItem_ShareWith

// @f4 0x1401a61d0  shared/misc/BGSInventoryItem.cpp:138
namespace ns_BGSInventoryItem_SumStackCounts {
struct Stack {
  uint8_t pad00[0x10];
  Stack* spNextStack;
  uint8_t pad18[0x08];
  uint32_t uiCount;
};

struct BGSInventoryItem {
  uint8_t pad00[0x08];
  Stack* spStackData;
    uint32_t SumStackCounts() const;
};

struct GetCountFunctor {
  uint32_t uiCount;
};

static bool HasNext(const Stack* stack)
{
  if (stack) {
    return true;
  }
  return false;
}

uint32_t BGSInventoryItem::SumStackCounts() const
{
  GetCountFunctor countItems = { 0 };
  const Stack* cur = spStackData;
  while (HasNext(cur)) {
    countItems.uiCount += cur->uiCount;
    cur = cur->spNextStack;
  }
  return countItems.uiCount;
}
}   // namespace ns_BGSInventoryItem_SumStackCounts

// @f4 0x1401a61f0  shared/misc/BGSInventoryItem.cpp:148
namespace ns_BGSInventoryItem_GetInstanceData {
class TESBoundObject;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryItem {
public:
    TBO_InstanceData* GetInstanceData(unsigned int stackIndex) const;

private:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> nextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    };

    const Stack* GetStack(unsigned int index) const
    {
        for (const Stack* stack = stackData.get(); stack; stack = stack->nextStack.get()) {
            if (!index--)
                return stack;
        }
        return 0;
    }

    TESBoundObject* object;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> stackData;
};

// src: PC_PDB_2019 0x1401a61f0
TBO_InstanceData* BGSInventoryItem::GetInstanceData(unsigned int auiStackID) const
{
    const Stack* stack = GetStack(auiStackID);
    return stack ? stack->extra.get()->GetInstanceData() : 0;
}
}   // namespace ns_BGSInventoryItem_GetInstanceData

// @f4 0x1401a6230  shared/misc/BGSInventoryItem.cpp:157
namespace ns_BGSInventoryItem_GetInstanceDataStack {
class TBO_InstanceData;
// BGSInventoryItem_GetInstanceDataStack: returns the position of the first node whose entry resolves to a_target,
// or -1 when no node in the list does.

struct Stack
{
    unsigned char pad00[0x10];
    Stack* spNextStack;
    void* spExtra;
};

struct BGSInventoryItem
{
    void* pObject;
    Stack* spStackData;
    int GetInstanceDataStack(const TBO_InstanceData* a_target);
};

void* ExtraDataList_GetInstanceData(void* a_entry);

int BGSInventoryItem::GetInstanceDataStack(const TBO_InstanceData* apInstanceData)
{
    unsigned int uistackCounter = 0;
    for (Stack* pstack = spStackData; pstack != 0; pstack = pstack->spNextStack) {
        if (ExtraDataList_GetInstanceData(pstack->spExtra) == apInstanceData) {
            return uistackCounter;
        }
        ++uistackCounter;
    }
    return -1;
}
}   // namespace ns_BGSInventoryItem_GetInstanceDataStack

// @f4 0x1401a62a0  shared/misc/BGSInventoryItem.cpp:223
namespace ns_BGSInventoryItem_GetTotalWeight {



class TESBoundObject;

// src: PC_PDB_2019 (class and member names, layout)
class BGSInventoryItem {
public:
    // One stack of the item: its extra data and count, linked to the next stack.
    struct Stack {
        char pad00[0x10];
        Stack* spNextStack;          // 10
        ExtraDataList* spExtra;      // 18
        unsigned int uiCount;        // 20
    };

    float GetTotalWeight() const;

    enum ForEachResult { Stop = 0, Continue = 1 };

    template <class F>
    ForEachResult ForEachStack(F& arFunctor) const
    {
        ForEachResult eResult = Continue;
        const Stack* pStack = spStackData;
        while (eResult == Continue) {
            if (!pStack)
                break;
            eResult = arFunctor(*pStack);
            pStack = pStack->spNextStack;
        }
        return eResult;
    }

    TESBoundObject* pObject;  // 00
    Stack* spStackData;        // 08 (BSTSmartPointer<Stack>)
};

// Adds each stack's weight (the object's weight for that stack's instance data, times its count) to a total.
struct StackWeightFunctor {
    const TESForm* pForm;
    float& fTotal;

    BGSInventoryItem::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        const unsigned int uiCount = arStack.uiCount;
        fTotal += TESWeightForm::GetFormWeight(pForm, arStack.spExtra->GetInstanceData()) * uiCount;
        return BGSInventoryItem::Continue;
    }
};

// src: PC_PDB_2019 0x1401a62a0
float BGSInventoryItem::GetTotalWeight() const
{
    float fTotal = 0.0f;
    StackWeightFunctor kFunctor = { reinterpret_cast<const TESForm*>(pObject), fTotal };
    ForEachStack(kFunctor);
    return fTotal;
}
}   // namespace ns_BGSInventoryItem_GetTotalWeight

// @f4 0x1401a6320  shared/misc/BGSInventoryItem.cpp:252
namespace ns_BGSInventoryItem_GetTotalValue {
// addr: 0x1401a6320
// src: reasoned

struct Stack
{
    char pad00[0x10];
    Stack* spNextStack;       // 0x10
    void* spExtra;                 // 0x18
    int uiCount;                  // 0x20
};

void* ExtraDataList_GetInstanceData(void* item);
int TESValueForm_GetFormValue(void* owner, void* value);

inline bool AccumulateNode(Stack*& node, void* owner, int& total)
{
    if (!node)
    {
        return false;
    }
    void* item = node->spExtra;
    int count = node->uiCount;
    void* value = ExtraDataList_GetInstanceData(item);
    int weight = TESValueForm_GetFormValue(owner, value);
    node = node->spNextStack;
    total += weight * count;
    return true;
}

struct BGSInventoryItem
{
    void* pObject;                // 0x00
    Stack* spStackData;       // 0x08

    int BGSInventoryItem_GetTotalValue();
};

int BGSInventoryItem::BGSInventoryItem_GetTotalValue()
{
    void* o = pObject;
    Stack* node = spStackData;
    int total = 0;
    while (AccumulateNode(node, o, total))
    {
    }
    return total;
}
}   // namespace ns_BGSInventoryItem_GetTotalValue

// @f4 0x1401a6390  shared/misc/BGSInventoryItem.cpp:263
namespace ns_BGSInventoryItem_IsQuestObject {
class TESBoundObject;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }
private:
    T* pointer;
};
class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> nextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> extra;
    };
    TESBoundObject* object;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> stackData;
    const Stack* GetStack(unsigned int index) const {
        for (const Stack* stack = stackData.get(); stack; stack = stack->nextStack.get()) {
            if (!index--)
                return stack;
        }
        return 0;
    }
    bool IsQuestObject(unsigned int stackIndex) const;
};

// src: PC_PDB_2019 0x1401a6390
bool BGSInventoryItem::IsQuestObject(unsigned int auiStackID) const
{
    const Stack* stack = GetStack(auiStackID);
    return stack && stack->extra.get()->HasQuestObjectAlias();
}
}   // namespace ns_BGSInventoryItem_IsQuestObject

// @f4 0x1401a63e0  shared/misc/BGSInventoryItem.cpp:271
namespace ns_BGSInventoryItem_CanBePickedUp {

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
    TBO_InstanceData* GetInstanceData() const;
};

struct Stack
{
    uint8_t pad00[0x10];
    Stack* spNextStack;
    ExtraDataList* spExtra;
};

class TESBoundObject
{
public:
    virtual void vf00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf28();
    virtual void vf30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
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
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual bool GetPlayable(TBO_InstanceData* apInstanceData) const;

    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1B[0x28D];
    uint32_t uiFlags;
};

class BGSInventoryItem
{
public:
    const Stack* GetStackByID(uint32_t auiID) const
    {
        const Stack* pStack = spStackData;
        while (pStack)
        {
            if (auiID-- == 0)
            {
                break;
            }
            pStack = pStack->spNextStack;
        }
        return pStack;
    }

    bool CanBePickedUp() const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: PC_PDB_2019 0x1401a63e0
bool BGSInventoryItem::CanBePickedUp() const
{
    if (pObject)
    {
        const Stack* pStack = GetStackByID(0);
        if (pStack && pStack->spExtra->HasQuestObjectAlias())
        {
            return false;
        }

        TESBoundObject* pObj = pObject;
        if (pObj->cFormType == WEAP_ID && (static_cast<uint8_t>(pObj->uiFlags >> 19) & 1) != 0)
        {
            return false;
        }

        const Stack* pStack2 = GetStackByID(0);
        if (pObj->GetPlayable(pStack2 ? pStack2->spExtra->GetInstanceData() : 0))
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_CanBePickedUp

// @f4 0x1401a64c0  shared/misc/BGSInventoryItem.cpp:690
namespace ns_BGSInventoryItem_GetDisplayFullName_TESBoundObject {
extern "C" void* ExtraDataList_GetTextData(void* extraDataList);
extern "C" void* ExtraTextDisplayData_GetDisplayName(void* self, void* a);
extern "C" void* BSFixedStringCS_QString(void* self);
extern "C" void* TESFullName_GetFullName_TESForm(void* self);
extern "C" void* sMissingName_uValue_str;

extern "C" void* BGSInventoryItem_GetDisplayFullName_TESBoundObject(void* arObject, void* arExtra)
{
    void* result = ExtraDataList_GetTextData(arExtra);
    if (result != nullptr) {
        void* p = ExtraTextDisplayData_GetDisplayName(result, arObject);
        result = BSFixedStringCS_QString(p);
    } else {
        result = TESFullName_GetFullName_TESForm(arObject);
    }
    if (result != nullptr && *static_cast<uint8_t*>(result) != 0) {
        return result;
    }
    return sMissingName_uValue_str;
}
}   // namespace ns_BGSInventoryItem_GetDisplayFullName_TESBoundObject

// @f4 0x1401a6510  shared/misc/BGSInventoryItem.cpp:724
namespace ns_BGSInventoryItem_GetDisplayFullName_uint {
class BSExtraData;
class ExtraDataList;
class TESBoundObject;
class BSFixedStringCS;

BSExtraData* ExtraDataList_GetTextData(const ExtraDataList* list);
const BSFixedStringCS& ExtraTextDisplayData_GetDisplayName(BSExtraData* extra, TESBoundObject* object);
const char* BSFixedStringCS_QString(const BSFixedStringCS* s);
const char* TESFullName_GetFullName_TESForm(const TESBoundObject* form);

extern const char* sMissingName_uValue_str;

class BGSInventoryItem
{
public:
    struct Stack
    {
        char pad00[0x10];
        Stack* spNextStack;                   // 0x10
        ExtraDataList* spExtra;          // 0x18
    };

    const char* GetDisplayFullName(unsigned int auiStackID) const;

    TESBoundObject* pObject;            // 0x00
    Stack* spStackData;                 // 0x08
};

// src: PC_PDB_2019 0x1401a6510
const char* BGSInventoryItem::GetDisplayFullName(unsigned int auiStackID) const
{
    const Stack* stack = spStackData;
    while (stack)
    {
        if (auiStackID-- == 0)
            break;
        stack = stack->spNextStack;
    }
    if (!stack)
        return 0;
    ExtraDataList* list = stack->spExtra;
    TESBoundObject* object = pObject;
    BSExtraData* extra = ExtraDataList_GetTextData(list);
    const char* text;
    if (extra)
        text = BSFixedStringCS_QString(&ExtraTextDisplayData_GetDisplayName(extra, object));
    else
        text = TESFullName_GetFullName_TESForm(object);
    if (!text || !*text)
        text = sMissingName_uValue_str;
    return text;
}
}   // namespace ns_BGSInventoryItem_GetDisplayFullName_uint

// @f4 0x1401a6590  shared/misc/BGSInventoryItem.cpp:733
namespace ns_BGSInventoryItem_GetDisplayFullName_ExtraDataList {
class BSExtraData;
class ExtraDataList;

BSExtraData* ExtraDataList_GetTextData(const ExtraDataList* list);

extern const char* sMissingName_uValue_str;

void* ExtraTextDisplayData_GetDisplayName(BSExtraData* extra, void* name);
const char* BSFixedStringCS_QString(void* object);
const char* TESFullName_GetFullName_TESForm(void* name);

const char* BGSInventoryItem_GetDisplayFullName_ExtraDataList(layout::BGSInventoryItem* namePtr, const ExtraDataList& arExtra)
{
    void* name = namePtr->pObject;
    BSExtraData* extra = ExtraDataList_GetTextData(&arExtra);
    const char* text;
    if (extra)
        text = BSFixedStringCS_QString(ExtraTextDisplayData_GetDisplayName(extra, name));
    else
        text = TESFullName_GetFullName_TESForm(name);
    if (!text || !*text)
        text = sMissingName_uValue_str;
    return text;
}
}   // namespace ns_BGSInventoryItem_GetDisplayFullName_ExtraDataList

// @f4 0x1401a65e0  shared/misc/BGSInventoryItem.cpp:739
namespace ns_BGSInventoryItem_SaveGame {
class TESBoundObject : public TESForm
{
};

class BGSSaveFormBuffer;

class ExtraDataList
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
};

class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElemSize, uint32_t auiUnk);

    template <typename T>
    void SaveDataValue(T aValue)
    {
        uint32_t newSize = uiBufferPosition + sizeof(T);
        if (newSize > uiBufferSize)
        {
            ExpandBuffer(newSize);
        }
        *reinterpret_cast<T*>(&pBuffer[uiBufferPosition]) = aValue;
        uiBufferPosition = newSize;
    }

    void SaveData(const void* apData, uint32_t auiSize)
    {
        if (auiSize == 4)
        {
            SaveDataValue(*reinterpret_cast<const uint32_t*>(apData));
        }
        else if (auiSize == 2)
        {
            SaveDataValue(*reinterpret_cast<const uint16_t*>(apData));
        }
        else
        {
            SaveDataEndian(apData, auiSize, auiSize, 0);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

public:
    void* pVftable;
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint64_t kHeaderLow;
    uint64_t kHeaderHigh;
    TESForm* pForm;
};

template <typename T>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

        void* pVftable;
        uint64_t uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    uint32_t GetStackCount() const
    {
        uint32_t count = 0;
        for (const Stack* stack = spStackData.pObject; stack; stack = stack->spNextStack.pObject)
        {
            ++count;
        }
        return count;
    }

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PC_PDB_2019 0x1401a65e0
void BGSInventoryItem::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    apSaveGameBuffer->SaveFormID(pObject, 0);

    uint32_t istackCount = GetStackCount();
    apSaveGameBuffer->SaveData(&istackCount, sizeof(istackCount));
    apSaveGameBuffer->pForm = pObject;

    const Stack* stack = spStackData.pObject;
    stack->spExtra.pObject->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataValue(stack->uiCount);
    apSaveGameBuffer->SaveDataValue(stack->usFlags);
    if (stack->spNextStack.pObject)
    {
        stack->spNextStack.pObject->SaveGame(apSaveGameBuffer);
    }

    apSaveGameBuffer->pForm = 0;
}
}   // namespace ns_BGSInventoryItem_SaveGame

// @f4 0x1401a66e0  shared/misc/BGSInventoryItem.cpp:768
namespace ns_BGSInventoryItem_LoadGame {
struct ExtraDataList;

extern "C" {
extern const unsigned char BGSInventoryItem_Stack_vftable[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESBoundObject_RTTI_Type_Descriptor[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
__int64 RTDynamicCast(__int64, int, __int64, __int64, int);
void BGSLoadGameBuffer_LoadFormID(void*, unsigned int*);
void* TESForm_GetFormByNumericID(unsigned int);
void BGSLoadGameBuffer_LoadDataEndian(void*, unsigned int*, unsigned int, unsigned int);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, unsigned int, int, int);
ExtraDataList* ExtraDataList_ctor(ExtraDataList*);
void BGSInventoryItem_Stack_LoadGame(void*, void*);
}

struct ExtraDataList {
    volatile long uiRefCount;
};

struct BGSLoadFormBuffer {
    char pad[0x38];
    void* pForm;
};

struct Stack {
    void** vtable;
    volatile long uiRefCount;
    Stack* spNextStack;
    void* spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
};

class TESBoundObject;
struct BGSInventoryItem {
    void* pObject;
    Stack* spStackData;
    void LoadGame(BGSLoadFormBuffer* loadBuffer);
};

static void ReleaseStack(Stack* stack) {
    ((void(__fastcall*)(Stack*, int))stack->vtable[0])(stack, 1);
}

// BGSInventoryItem::LoadGame  // src: PDB 1.10.155
void BGSInventoryItem::LoadGame(BGSLoadFormBuffer* loadBuffer) {
    unsigned int formId = 0;
    BGSLoadGameBuffer_LoadFormID(loadBuffer, &formId);
    void* boundObject = (void*)RTDynamicCast((__int64)TESForm_GetFormByNumericID(formId), 0,
                                            (__int64)TESForm_RTTI_Type_Descriptor,
                                            (__int64)TESBoundObject_RTTI_Type_Descriptor, 0);
    unsigned int istackCount = 0;
    pObject = boundObject;
    BGSLoadGameBuffer_LoadDataEndian(loadBuffer, &istackCount, 4, 4);
    loadBuffer->pForm = pObject;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Stack* firstStack = (Stack*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (firstStack != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ExtraDataList* extraMem = (ExtraDataList*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
        ExtraDataList* extra = extraMem != nullptr ? ExtraDataList_ctor(extraMem) : nullptr;
        firstStack->uiRefCount = 0;
        firstStack->vtable = (void**)BGSInventoryItem_Stack_vftable;
        firstStack->spNextStack = nullptr;
        firstStack->spExtra = extra;
        if (extra != nullptr)
            _InterlockedIncrement(&extra->uiRefCount);
        firstStack->uiCount = 1;
        firstStack->usFlags = 0;
    } else {
        firstStack = nullptr;
    }

    Stack* oldStack = spStackData;
    if (firstStack != oldStack) {
        if (firstStack != nullptr)
            _InterlockedIncrement(&firstStack->uiRefCount);
        spStackData = firstStack;
        if (oldStack != nullptr && _InterlockedDecrement(&oldStack->uiRefCount) == 0)
            ReleaseStack(oldStack);
    }

    for (Stack* pcurStack = spStackData; pcurStack != nullptr; pcurStack = pcurStack->spNextStack) {
        BGSInventoryItem_Stack_LoadGame(pcurStack, loadBuffer);
        if (--istackCount != 0) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            Stack* newStack = (Stack*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
            if (newStack != nullptr) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ExtraDataList* extraMem = (ExtraDataList*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
                ExtraDataList* extra = extraMem != nullptr ? ExtraDataList_ctor(extraMem) : nullptr;
                newStack->uiRefCount = 0;
                newStack->vtable = (void**)BGSInventoryItem_Stack_vftable;
                newStack->spNextStack = nullptr;
                newStack->spExtra = extra;
                if (extra != nullptr)
                    _InterlockedIncrement(&extra->uiRefCount);
                newStack->uiCount = 1;
                newStack->usFlags = 0;

                _InterlockedIncrement(&newStack->uiRefCount);
                Stack* tailAfter = pcurStack->spNextStack;
                Stack* oldTail = newStack->spNextStack;
                if (tailAfter != oldTail) {
                    if (tailAfter != nullptr)
                        _InterlockedIncrement(&tailAfter->uiRefCount);
                    newStack->spNextStack = tailAfter;
                    if (oldTail != nullptr && _InterlockedDecrement(&oldTail->uiRefCount) == 0)
                        ReleaseStack(oldTail);
                }
                Stack* currentNext = pcurStack->spNextStack;
                if (newStack != currentNext) {
                    _InterlockedIncrement(&newStack->uiRefCount);
                    pcurStack->spNextStack = newStack;
                    if (currentNext != nullptr && _InterlockedDecrement(&currentNext->uiRefCount) == 0)
                        ReleaseStack(currentNext);
                }
                if (_InterlockedDecrement(&newStack->uiRefCount) == 0)
                    ReleaseStack(newStack);
            }
        }
    }
    loadBuffer->pForm = nullptr;
}
}   // namespace ns_BGSInventoryItem_LoadGame

// @f4 0x1401a6990  shared/misc/BGSInventoryItem.cpp:851
namespace ns_BGSInventoryItem_InitLoadGame {
// src: PC_PDB_2019 0x1401a6990

class TESBoundObject;
class TESObjectREFR;

struct Record;

template <unsigned B, unsigned S> class BSUntypedPointerHandle {
public:
    unsigned int bits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    H handle;
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};


class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char aType) const;
    char pad00[8];
};

class ExtraDataList {
public:
    volatile long refCount;
    char pad04[4];
    BaseExtraList base;
    char pad10[0x10];
    BSReadWriteLock ExtraRWLock;

    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    void SetInstanceData(TBO_InstanceData* aData, const TESBoundObject* aObject);
    void InitLoadGame(BGSLoadFormBuffer* aBuffer);
};


struct Record;
void ClearEmbeddedList(Record* aList);

extern "C" {
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern unsigned int BSUntypedPointerHandle_21_5_hNull;
    void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
    void MemoryManager_Deallocate(void* manager, void* object, bool freeIt);
}

struct BSHandleRefObject {
    void** vtbl;
    volatile long refCount;
};

static inline void releaseRefr(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = (BSHandleRefObject*)((char*)p + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->vtbl[1])(rc);
}

struct Stack {
    char pad00[0x10];
    Stack* spNextStack;
    ExtraDataList* extra;
    char pad20[8];
};

class TESObjectREFR {
public:
    char pad00[0x100];
    ExtraDataList* extra;
};

struct StackData {
    char pad00[0x18];
    TESBoundObject* boundObject;
    TBO_InstanceData* instanceData;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    Stack* spStackData;
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1401a6990
void BGSInventoryItem::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Stack* pstack = spStackData;
    if (!pstack) return;

    for (;;) {
        BSPointerHandle<TESObjectREFR> handle = pstack->extra->GetOriginalReferenceHandle();

        if (handle.handle.bits != BSUntypedPointerHandle_21_5_hNull) {
            NiPointer<TESObjectREFR> sp;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, sp);
            ExtraDataList* extra = pstack->extra;
            struct LockRef { BSReadWriteLock* p; } lr = { &extra->ExtraRWLock };
            lr.p->LockForRead();
            BSExtraData* data = extra->base.GetExtraData(EXTRA_INSTANCE_DATA);
            if (lr.p) lr.p->UnlockRead();
            if (data) {
                StackData* sd = (StackData*)data;
                sp.m_pObject->extra->SetInstanceData(sd->instanceData, sd->boundObject);
            }
            ExtraDataList* oldExtra = pstack->extra;
            ExtraDataList* newExtra = sp.m_pObject->extra;
            if (newExtra != oldExtra) {
                if (newExtra) _InterlockedIncrement(&newExtra->refCount);
                pstack->extra = newExtra;
                if (oldExtra) {
                    if (_InterlockedDecrement(&oldExtra->refCount) == 0) {
                        ClearEmbeddedList((Record*)oldExtra);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldExtra, false);
                    }
                }
            }
            releaseRefr(sp.m_pObject);
        } else {
            pstack->extra->InitLoadGame(apLoadGameBuffer);
        }
        pstack = pstack->spNextStack;
        if (!pstack) break;
    }
}
}   // namespace ns_BGSInventoryItem_InitLoadGame

// @f4 0x1401a6b00  shared/misc/BGSInventoryItem.cpp:861
namespace ns_BGSInventoryItem_FinishLoadGame {
void BGSInventoryItem_MergeStacks();

void BGSInventoryItem_FinishLoadGame(void)
{
    BGSInventoryItem_MergeStacks();
    return;
}
}   // namespace ns_BGSInventoryItem_FinishLoadGame

// @f4 0x1401a6b10  shared/misc/BGSInventoryItem.cpp:289
struct SlotForm
{
    char pad00[0x1a];
    uint8_t cFormType;
    char pad1b[0x2cf - 0x1b];
    int8_t race;
};

struct SlotNode
{
    char pad00[0x10];
    SlotNode* spNextStack;
    char pad18[0x24 - 0x18];
    uint8_t flags;
};

struct SlotObjVtbl
{
    void* pad[7];
    bool (*HasSlot)(void* obj, int slot);
};

struct SlotObj
{
    SlotObjVtbl* vt;
};

struct SlotOwner
{
    SlotForm* pObject;
    SlotNode* spStackData;
};

void* BGSBipedObjectForm_GetFormAsBipedObject(void* form);
extern int weaponToBipedObject[];

static inline SlotNode* GetNodeAt(SlotNode* node, unsigned int index)
{
    while (node)
    {
        if (index-- == 0)
            return node;
        node = node->spNextStack;
    }
    return 0;
}

static inline bool IsBipedSlot(int slot)
{
    bool valid = false;
    if (slot >= 0x20 && (slot <= 0x27 || (unsigned int)(slot - 0x29) <= 2))
        valid = true;
    return valid;
}

bool BGSInventoryItem_IsEquipped_BIPED_OBJECT(SlotOwner* owner, int slot)
{
    bool bresult = false;
    SlotNode* node = GetNodeAt(owner->spStackData, 0);
    if (node && (node->flags & 7))
    {
        if (slot == -1)
        {
            bresult = true;
        }
        else
        {
            SlotForm* form = owner->pObject;
            switch (form->cFormType)
            {
            case 0x22:
                bresult = true;
                break;
            case 0x2b:
                bresult = IsBipedSlot(slot);
                if (bresult)
                {
                    if (slot == 0x20)
                    {
                        if (form->race != 7)
                        {
                            bresult = true;
                            break;
                        }
                    }
                    else if (weaponToBipedObject[form->race] == slot)
                    {
                        bresult = true;
                        break;
                    }
                    bresult = false;
                }
                break;
            case 0x2c:
                bresult = slot == 0x28;
                break;
            default:
                {
                    SlotObj* obj = (SlotObj*)BGSBipedObjectForm_GetFormAsBipedObject(form);
                    bresult = obj && obj->vt->HasSlot(obj, slot);
                }
                break;
            }
        }
    }
    return bresult;
}

// @f4 0x1401a6c20  shared/misc/BGSInventoryItem.cpp:332
// src: PDB 1.10.155 name BGSInventoryItem::IsEquipped.
struct InventoryFlaggedStack {
  uint8_t unknown00[0x10];
  InventoryFlaggedStack *spNextStack;
  uint8_t unknown18[0xC];
  uint8_t flags;
};
// src: reasoned active-flag predicate for an indexed inventory stack.
bool BGSInventoryItem_IsEquipped(const void *owner, uint32_t auiStackID) {
  InventoryFlaggedStack *node = *reinterpret_cast<InventoryFlaggedStack *const *>(
      static_cast<const uint8_t *>(owner) + 8);
  for (; node; node = node->spNextStack) {
    if (!auiStackID--)
      break;
  }
  return node && (node->flags & 7) != 0;
}

// @f4 0x1401a6c60  shared/misc/BGSInventoryItem.cpp:340
namespace ns_BGSInventoryItem_GetEquippedCount {
class TESBoundObject;
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t pad00[0x10];
        Stack* pNextStack;            // +0x10
        void* pExtra;                 // +0x18
        int32_t iCount;               // +0x20
        uint16_t usFlags;             // +0x24
    };

    unsigned int GetEquippedCount() const;

    template <class F>
    int ForEachStack(F& arFunctor) const
    {
        int eResult = 1;
        for (Stack* pStack = pStackData; eResult == 1 && pStack; pStack = pStack->pNextStack)
            eResult = arFunctor(*pStack);
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

inline unsigned int CountBits(unsigned int auiBits)
{
    unsigned int uiCount = 0;
    while (auiBits)
    {
        auiBits &= auiBits - 1;
        ++uiCount;
    }
    return uiCount;
}

struct CountEquippedFunctor
{
    CountEquippedFunctor(unsigned int& aruiCount) : ruiCount(aruiCount) {}
    int operator()(const BGSInventoryItem::Stack& arStack)
    {
        unsigned int uiEquipped = 0;
        for (unsigned int uiBits = arStack.usFlags & 7; uiBits; uiBits &= uiBits - 1)
            ++uiEquipped;
        ruiCount += uiEquipped;
        return 1;
    }
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1401a6c60
unsigned int BGSInventoryItem::GetEquippedCount() const
{
    unsigned int uiequippedCount = 0;
    CountEquippedFunctor functor(uiequippedCount);
    ForEachStack(functor);
    return uiequippedCount;
}
}   // namespace ns_BGSInventoryItem_GetEquippedCount

// @f4 0x1401a6ca0  shared/misc/BGSInventoryItem.cpp:350
uint64_t BGSInventoryItem_ForEachStack_lambda_5cf4822e(uint64_t, uint64_t);

uint32_t BGSInventoryItem_GetEquippedSlots(uint64_t self, uint64_t arEquipSlotArray)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arEquipSlotArray;
    localState1.value1 = self;
    BGSInventoryItem_ForEachStack_lambda_5cf4822e(self, reinterpret_cast<uintptr_t>(&localState1));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arEquipSlotArray + 0x18);
    return value4;
}

// @f4 0x1401a6cd0  shared/misc/BGSInventoryItem.cpp:370
namespace ns_BGSInventoryItem_GetEquippedStackID {
struct Form;
struct InventoryStack;
struct StackFilter;

struct BGSInventoryItem
{
    const Form* pObject;
    InventoryStack* spStackData;
    int32_t GetEquippedStackID() const;
};

struct BGSInventoryItem_GetEquippedStackFunctor
{
    InventoryStack* pFoundStack;
    uint16_t usFoundStackID;
    const Form* pObject;
    const StackFilter* pEquipSlot;
};

void BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(const BGSInventoryItem* item, BGSInventoryItem_GetEquippedStackFunctor* search);

int32_t BGSInventoryItem::GetEquippedStackID() const
{
    BGSInventoryItem_GetEquippedStackFunctor func = { 0, 0, pObject, 0 };
    BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(this, &func);
    return func.pFoundStack ? func.usFoundStackID : -1;
}
}   // namespace ns_BGSInventoryItem_GetEquippedStackID

// @f4 0x1401a6d20  shared/misc/BGSInventoryItem.cpp:895
namespace ns_BGSInventoryItem_HasExtra {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};
struct BaseExtraList
{
    bool BaseExtraList_HasExtra(uint8_t id) throw();
};

struct ExtraDataList
{
    char pad00[8];
    BaseExtraList ExtraData;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock ExtraRWLock;   // 0x20
};

struct Stack
{
    char pad00[0x10];
    Stack* spNextStack;             // 0x10
    ExtraDataList* spExtra;             // 0x18
};

struct BGSInventoryItem
{
    char pad00[8];
    Stack* spStackData;             // 0x08

    uint8_t BGSInventoryItem_HasExtra(uint32_t id);
};

uint8_t BGSInventoryItem::BGSInventoryItem_HasExtra(uint32_t aeExtra)
{
    uint8_t result = 0;
    int more;
    Stack* node = spStackData;
    do
    {
        if (!node)
            break;
        ExtraDataList* d = node->spExtra;
        more = 1;
        bool found;
        {
            BSAutoWriteLock guard(&d->ExtraRWLock);
            found = d->ExtraData.BaseExtraList_HasExtra(aeExtra);
        }
        if (found)
        {
            result = more;
            more = 0;
        }
        node = node->spNextStack;
    } while (more == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_HasExtra

// @f4 0x1401a6e50  shared/misc/BGSInventoryItem.cpp:913
// src: PDB 1.10.155 name BGSInventoryItem::GetExtraDataAt.
inline const uint8_t *FindIndexedStackNode(const void *owner, uint32_t index) {
  const uint8_t *node = *reinterpret_cast<const uint8_t *const *>(
      static_cast<const uint8_t *>(owner) + 8);
  while (node && index--)
    node = *reinterpret_cast<const uint8_t *const *>(node + 0x10);
  return node;
}

// src: reasoned lookup of the value stored in an indexed stack-list node.
void *BGSInventoryItem_GetExtraDataAt(const void *owner, uint32_t index) {
  const uint8_t *node = FindIndexedStackNode(owner, index);
  return node ? *reinterpret_cast<void *const *>(node + 0x18) : 0;
}

// @f4 0x1401a6e90  shared/misc/BGSInventoryItem.cpp:920
namespace ns_BGSInventoryItem_SetEquipStateLocked {
class TESBoundObject;

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (template from callee symbols)
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handleBits(BSUntypedPointerHandle_21_5_hNull) {}

    // src: reasoned name
    bool IsNull() const { return handleBits == BSUntypedPointerHandle_21_5_hNull; }

    uint32_t handleBits; // src: reasoned name
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle handle; // src: reasoned name
};

// src: PC_PDB_2019 (class name from callee symbols)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (template from callee symbols)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* object) : pPtr(object)
    {
        if (pPtr)
        {
            _InterlockedIncrement(&pPtr->refCount);
        }
    }
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

    T* get() const { return pPtr; }

    T* pPtr; // src: reasoned name
};

// src: PC_PDB_2019 (class name from callee symbols)
class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR>& refHandle, TESBoundObject* object);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;

// src: PC_PDB_2019 (class name from symbols)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (class name from symbols)
    class Stack
    {
    public:
        void* vtable;                     // 00
        long refCount;                    // 08 // src: reasoned name
        BSTSmartPointer<Stack> nextStack; // 10 // src: modding community
    };

    // src: PC_PDB_2019 (class name from symbols)
    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(Stack& stack) = 0; // src: reasoned name
        virtual bool UseDefaultStackIfNoMatch() = 0;              // src: reasoned name
    };

    // src: PC_PDB_2019 (class name from symbols)
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(true), bTransferEquippedToSplitStack(false) {}

        virtual void WriteDataImpl(TESBoundObject& object, Stack& stack) = 0; // src: reasoned name

        bool bShouldSplitStacks;            // 08 // src: modding community
        bool bTransferEquippedToSplitStack; // 09 // src: modding community
    };

    // src: PC_PDB_2019 (class name from symbols)
    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(Stack& stack);
        virtual bool UseDefaultStackIfNoMatch();
    };

    // src: reasoned name
    enum StackFlag
    {
        kStackFlag_EquipStateLocked = 3 // src: reasoned name
    };

    // src: PC_PDB_2019 (class name from symbols)
    class SetFlagFunctor : public StackDataWriteFunctor
    {
    public:
        SetFlagFunctor(StackFlag flag, bool value) : eFlag(flag), bSetting(value) {}

        virtual void WriteDataImpl(TESBoundObject& object, Stack& stack);

        StackFlag eFlag; // 10 // src: reasoned name
        bool bSetting;     // 14 // src: reasoned name
    };

    void SetEquipStateLocked(bool locked);
    void MergeStacks();

    // src: PC_PDB_2019 0x1401a84b0
    bool FindAndWriteStackData(StackDataCompareFunctor& compareFunctor, StackDataWriteFunctor& writeFunctor, bool skipMerge, BSPointerHandle<TESObjectREFR> refHandle)
    {
        Stack* stack;
        for (stack = stackData.get(); stack; stack = stack->nextStack.get())
        {
            if (compareFunctor.CompareData(*stack))
            {
                break;
            }
        }
        if (!stack && compareFunctor.UseDefaultStackIfNoMatch())
        {
            stack = stackData.get();
        }
        if (!stack)
        {
            return false;
        }
        WriteStackData(BSTSmartPointer<Stack>(stack), writeFunctor);
        if (!skipMerge)
        {
            MergeStacks();
            if (!refHandle.handle.IsNull())
            {
                TaskQueueInterface_pInstance->QueueInventoryItemStackUpdated(refHandle, object);
            }
        }
        return true;
    }

protected:
    void WriteStackData(BSTSmartPointer<Stack> stack, StackDataWriteFunctor& writeFunctor);

public:
    TESBoundObject* object;          // 00 // src: modding community
    BSTSmartPointer<Stack> stackData; // 08 // src: modding community
};

// src: PC_PDB_2019 0x1401a6e90
void BGSInventoryItem::SetEquipStateLocked(bool abLock)
{
    FindEquippedStackFunctor comparitor;
    SetFlagFunctor writeControl(kStackFlag_EquipStateLocked, abLock);
    FindAndWriteStackData(comparitor, writeControl, false, BSPointerHandle<TESObjectREFR>());
}
}   // namespace ns_BGSInventoryItem_SetEquipStateLocked

// @f4 0x1401a7190  shared/misc/BGSInventoryItem.cpp:988
namespace ns_BGSInventoryItem_GetQuickkeyIndex {
// addr: 0x1401a7190
// src: reasoned; PC_PDB_2019 0x1401a7190
// BGSInventoryItem::GetQuickkeyIndex

struct LocalExtraDataList {
    // ExtraDataList::GetQuickkeyIndex
    char ExtraDataList_GetQuickkeyIndex() const;
};

struct Stack {
    void* pad00;
    void* pad08;
    Stack* spNextStack;
    LocalExtraDataList* spExtra;
};

struct BGSInventoryItem {
    void* pObject;
    Stack* spStackData;

    char BGSInventoryItem_GetQuickkeyIndex(unsigned int auiStackID) const;
};

char BGSInventoryItem::BGSInventoryItem_GetQuickkeyIndex(unsigned int auiStackID) const
{
    char cIndex = (char)0xfe;
    if (auiStackID == 0xffffffff) {
        Stack* pStack = spStackData;
        while (pStack) {
            cIndex = pStack->spExtra->ExtraDataList_GetQuickkeyIndex();
            pStack = pStack->spNextStack;
            if (cIndex == (char)0xfe) continue;
            break;
        }
    } else {
        Stack* pStack = spStackData;
        while (pStack) {
            if (auiStackID-- == 0) break;
            pStack = pStack->spNextStack;
        }
        if (pStack) cIndex = pStack->spExtra->ExtraDataList_GetQuickkeyIndex();
    }
    return cIndex;
}
}   // namespace ns_BGSInventoryItem_GetQuickkeyIndex

// @f4 0x1401a7210  shared/misc/BGSInventoryItem.cpp:1052
namespace ns_BGSInventoryItem_SetQuickkeyIndex {
struct Stack {
    void* vtbl;
    long uiRefCount;              // +0x08
    Stack* spNextStack;                 // +0x10
};
struct BGSInventoryItem {
    __int64 pObject;              // +0x00
    Stack* spStackData;                 // +0x08
    void SetQuickkeyIndex(unsigned int id, char arg);
};

struct BGSInventoryItem_CheckStackIDFunctor;
struct VisitorVtbl {
    bool (*Match)(BGSInventoryItem_CheckStackIDFunctor*, Stack*);
    bool (*Fallback)(BGSInventoryItem_CheckStackIDFunctor*);
};
struct BGSInventoryItem_CheckStackIDFunctor { const VisitorVtbl* vtbl; int uiTargetIndex; };

struct Applier;
struct ApplierVtbl { void (*Apply)(Applier*, __int64, Stack*); };
struct Applier {
    const ApplierVtbl* vtbl;
    bool bShouldSplitStacks;                  // +0x08
    bool bTransferEquippedToSplitStack;               // +0x09
    char pad[6];
    unsigned char arg;          // +0x10
};

struct Frame { BGSInventoryItem_CheckStackIDFunctor vis; Applier ap; };

extern void (*imp_LeaveCriticalSection)(void*);
extern void (*imp_EnterCriticalSection)(void*);
extern const VisitorVtbl BGSInventoryItem_CheckStackIDFunctor_vftable_global;
extern const ApplierVtbl SetFavoriteFunctor_vftable;
extern int BSUntypedPointerHandle_21_5_hNull_global;
extern unsigned char BGSInventoryItem_InventoryCS[];
extern __int64 TaskQueueInterface_pInstance_global;
__int64 BGSInventoryItem_MergeStacks(BGSInventoryItem*);
void BGSInventoryItem_WriteStackData(BGSInventoryItem*, Stack**, Applier*);
__int64 TaskQueueInterface_QueueInventoryItemStackUpdated(__int64, int*, __int64);

void BGSInventoryItem::SetQuickkeyIndex(unsigned int auiStackID, char arg)
{
    Frame comparitor;
    comparitor.ap.bShouldSplitStacks = false;
    comparitor.ap.bTransferEquippedToSplitStack = false;
    comparitor.ap.arg = arg;
    comparitor.ap.vtbl = &SetFavoriteFunctor_vftable;
    if (auiStackID == -1) {
        for (Stack* n = spStackData; n; n = n->spNextStack) {
            __int64 owner = this->pObject;
            imp_EnterCriticalSection(BGSInventoryItem_InventoryCS);
            comparitor.ap.vtbl->Apply(&comparitor.ap, owner, n);
            imp_LeaveCriticalSection(BGSInventoryItem_InventoryCS);
        }
        BGSInventoryItem_MergeStacks(this);
        return;
    }
    Stack* n = spStackData;
    comparitor.vis.uiTargetIndex = auiStackID;
    comparitor.vis.vtbl = &BGSInventoryItem_CheckStackIDFunctor_vftable_global;
    int stamp = BSUntypedPointerHandle_21_5_hNull_global;
    for (; n; n = n->spNextStack) {
        if (comparitor.vis.vtbl->Match(&comparitor.vis, n))
            break;
    }
    if (!n) {
        if (comparitor.vis.vtbl->Fallback(&comparitor.vis))
            n = spStackData;
        if (!n)
            return;
    }
    Stack* held = n;
    if (held)
        _InterlockedIncrement(&held->uiRefCount);
    BGSInventoryItem_WriteStackData(this, &held, &comparitor.ap);
    BGSInventoryItem_MergeStacks(this);
    if (stamp != BSUntypedPointerHandle_21_5_hNull_global)
        TaskQueueInterface_QueueInventoryItemStackUpdated(TaskQueueInterface_pInstance_global, &stamp, this->pObject);
}
}   // namespace ns_BGSInventoryItem_SetQuickkeyIndex

// @f4 0x1401a7370  shared/misc/BGSInventoryItem.cpp:1086
namespace ns_BGSInventoryItem_ToggleFavorite {
class TESBoundObject;

struct BSIntrusiveRefCounted {
  long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() : pPointer(0) {}
  BSTSmartPointer(T *apPointer) : pPointer(apPointer) {
    if (pPointer)
      _InterlockedIncrement(&pPointer->uiRefCount);
  }
  BSTSmartPointer(const BSTSmartPointer &arRhs) : pPointer(arRhs.pPointer) {
    if (pPointer)
      _InterlockedIncrement(&pPointer->uiRefCount);
  }
  ~BSTSmartPointer() {
    T *pOld = pPointer;
    if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
      delete pOld;
  }
  T *pPointer;
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : value(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) : value(other.value) {}
  unsigned value;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) : H(other) {}
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class TaskQueueInterface {
public:
  void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR> &ahOwner, TESBoundObject *apObject);
};
extern TaskQueueInterface *TaskQueueInterface_pInstance;

class BGSInventoryItem {
public:
  class Stack : public BSIntrusiveRefCounted {
  public:
    virtual ~Stack();
    BSTSmartPointer<Stack> spNextStack;
  };

  class StackDataCompareFunctor {
  public:
    virtual bool CompareData(const Stack &arStack) = 0;
    virtual bool UseDefaultStackIfNoMatch() const { return false; }
  };

  class CheckStackIDFunctor : public StackDataCompareFunctor {
  public:
    CheckStackIDFunctor(unsigned auiTargetIndex) : uiTargetIndex(auiTargetIndex) {}
    virtual bool CompareData(const Stack &) { return uiTargetIndex-- == 0; }
    unsigned uiTargetIndex;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;
    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

  void ToggleFavorite(unsigned auiStackID);
  void MergeStacks();

protected:
  void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spTargetStack,
                      StackDataWriteFunctor &arWriteFunc);

private:
  __forceinline bool ModifyStackData(StackDataCompareFunctor &arCompareFunc, StackDataWriteFunctor &arWriteFunc,
                                     bool abManualMerge, BSPointerHandle<TESObjectREFR> ahListOwner) {
    Stack *pStack = spStackData.pPointer;
    for (; pStack; pStack = pStack->spNextStack.pPointer) {
      if (arCompareFunc.CompareData(*pStack))
        break;
    }
    if (!pStack && arCompareFunc.UseDefaultStackIfNoMatch())
      pStack = spStackData.pPointer;
    if (!pStack)
      return false;
    WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>(pStack), arWriteFunc);
    if (!abManualMerge) {
      MergeStacks();
      if (ahListOwner.value != BSUntypedPointerHandle_21_5_hNull.value)
        TaskQueueInterface_pInstance->QueueInventoryItemStackUpdated(ahListOwner, pObject);
    }
    return true;
  }

public:
  TESBoundObject *pObject;
  BSTSmartPointer<Stack> spStackData;
};

class IsFavoriteFunctor : public BGSInventoryItem::StackDataCompareFunctor {
public:
  IsFavoriteFunctor(unsigned auiStackID) : uiTargetStack(auiStackID) {}
  virtual bool CompareData(const BGSInventoryItem::Stack &arStack);
  unsigned uiTargetStack;
};

class RemoveFavoriteFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
  RemoveFavoriteFunctor() {
    bShouldSplitStacks = false;
    bTransferEquippedToSplitStack = false;
  }
  virtual void WriteDataImpl(TESBoundObject &arBaseObj, BGSInventoryItem::Stack &arStack);
};

class SetFavoriteFunctor : public BGSInventoryItem::StackDataWriteFunctor {
public:
  SetFavoriteFunctor(unsigned char aucQuickkey) {
    bShouldSplitStacks = false;
    bTransferEquippedToSplitStack = false;
    cIndex = aucQuickkey;
  }
  virtual void WriteDataImpl(TESBoundObject &arBaseObj, BGSInventoryItem::Stack &arStack);
  unsigned char cIndex;
};

// src: PC_PDB_2019 0x1401a7370
void BGSInventoryItem::ToggleFavorite(unsigned auiStackID) {
  IsFavoriteFunctor comparitor(auiStackID);
  RemoveFavoriteFunctor writeControl;
  if (!ModifyStackData(comparitor, writeControl, false, BSUntypedPointerHandle_21_5_hNull)) {
    CheckStackIDFunctor checkStack(auiStackID);
    SetFavoriteFunctor setQuickkey(0xff);
    ModifyStackData(checkStack, setQuickkey, false, BSUntypedPointerHandle_21_5_hNull);
  }
}
}   // namespace ns_BGSInventoryItem_ToggleFavorite

// @f4 0x1401a74f0  shared/misc/BGSInventoryItem.cpp:1142
namespace ns_BGSInventoryItem_GetInventoryValue {
int BGSInventoryItemUtils_GetInventoryValue(uint64_t, uint64_t);

static inline bool HasStack(uint64_t p, uint64_t q)
{
    return p != 0 && q != 0;
}

int BGSInventoryItem_GetInventoryValue(uint64_t* self, bool abScale)
{
    uint64_t l2 = self[1];
    uint8_t scale = abScale;
    uint64_t* p = self;
    int ivalue = 0;
    while (HasStack(l2, l2))
    {
        int i1 = BGSInventoryItemUtils_GetInventoryValue(p[0], *(uint64_t*)(l2 + 0x18));
        if (scale != 0)
        {
            i1 = i1 * *(int32_t*)(l2 + 0x20);
        }
        l2 = *(uint64_t*)(l2 + 0x10);
        ivalue = ivalue + i1;
    }
    return ivalue;
}
}   // namespace ns_BGSInventoryItem_GetInventoryValue

// @f4 0x1401a7550  shared/misc/BGSInventoryItem.cpp:1161
// src: PC_PDB_2019 0x1401a7550

class TESBoundObject;

namespace BGSInventoryItemUtils {
    int GetInventoryValue(TESBoundObject* pObject, const ExtraDataList& rExtraData);
}

class BGSInventoryItem {
public:
    class Stack {
    public:
        unsigned int uiFlags;         // 0x00
        unsigned int uiPad04;         // 0x04
        unsigned long long ullPad08;  // 0x08
        Stack* pNext;                 // 0x10
        ExtraDataList* pExtraData;    // 0x18
        unsigned int uiCount;         // 0x20
        unsigned int uiPad24;         // 0x24
    };

    TESBoundObject* pObject;  // 0x00
    Stack* spStackData;        // 0x08 (raw pointer held by spStackData)

    int GetInventoryValue(unsigned int auiStackID, bool abScale) const;
};

int BGSInventoryItem::GetInventoryValue(unsigned int auiStackID, bool abScale) const
{
    int ivalue = 0;
    const Stack* pStack = spStackData;
    while (pStack && auiStackID--)
        pStack = pStack->pNext;
    if (pStack)
    {
        ivalue = BGSInventoryItemUtils::GetInventoryValue(pObject, *pStack->pExtraData);
        if (abScale)
            ivalue *= (int)pStack->uiCount;
    }
    return ivalue;
}

// @f4 0x1401a75c0  shared/misc/BGSInventoryItem.cpp:1192
namespace ns_BGSInventoryItem_GetOwnerForm {
struct BGSInventoryItem_Stack {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    BGSInventoryItem_Stack* spNextStack;
    unsigned __int64 spExtra;
};
    struct BGSInventoryItem { unsigned __int64 pObject; BGSInventoryItem_Stack* spStackData;
    unsigned __int64 GetOwnerForm();
};
extern "C" unsigned __int64 ExtraDataList_GetOwner(unsigned __int64 arg);

unsigned __int64 BGSInventoryItem::GetOwnerForm() {
    BGSInventoryItem_Stack* node = spStackData;
    unsigned __int64 result = 0;
    do {
        if (!node) break;
        result = ExtraDataList_GetOwner(node->spExtra);
        node = node->spNextStack;
    } while (!result);
    return result;
}
}   // namespace ns_BGSInventoryItem_GetOwnerForm

// @f4 0x1401a7600  shared/misc/BGSInventoryItem.cpp:1240
namespace ns_BGSInventoryItem_GetStealValue {
class TESBoundObject;


namespace BGSInventoryItemUtils {
    int GetInventoryValue(TESBoundObject* apObject, ExtraDataList const& arExtra);
}

class BGSInventoryItem {
public:
    struct Stack {
        uint64_t unk00;
        uint64_t unk08;
        Stack* spNextStack;
        ExtraDataList* spExtra;
        uint32_t uiCount;
    };

    unsigned int GetStealValue(TESForm* apOwner, unsigned int auiStackID, int aiAmountToTake, bool abDefaultStolen) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: PC_PDB_2019 0x1401a7600
unsigned int BGSInventoryItem::GetStealValue(TESForm* apOwner, unsigned int auiStackID, int aiAmountToTake, bool abDefaultStolen) const
{
    unsigned int uiValue = 0;
    Stack* pStack = spStackData;
    while (pStack && auiStackID-- != 0) {
        pStack = pStack->spNextStack;
    }
    if (pStack) {
        uiValue = BGSInventoryItemUtils::GetInventoryValue(pObject, *pStack->spExtra);
    }

    pStack = spStackData;
    int iRemaining = aiAmountToTake;
    unsigned int uiTotal = 0;
    do {
        if (!pStack) {
            break;
        }
        TESForm* pOwner = pStack->spExtra->GetOwner();
        bool bNullStolen = (!pOwner && abDefaultStolen);
        bNullStolen |= (pOwner && pOwner == apOwner);
        if (bNullStolen) {
            uiTotal += pStack->uiCount * uiValue;
        }
        iRemaining -= pStack->uiCount;
        pStack = pStack->spNextStack;
    } while (iRemaining > 0);

    if (abDefaultStolen) {
        return uiTotal + uiValue * aiAmountToTake;
    }
    return uiTotal;
}
}   // namespace ns_BGSInventoryItem_GetStealValue

// @f4 0x1401a76f0  shared/misc/BGSInventoryItem.cpp:1540
namespace ns_BGSInventoryItem_Poison {
class AlchemyItem;
// addr: 0x1401a76f0
// src: reasoned from the PC_PDB_2019 0x1401a76f0 names (BGSInventoryItem::Poison)

struct Stack
{
    void** vtable;               // 00
    volatile long uiRefCount;      // 08
    Stack* spNextStack;  // 10
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;                  // 00
    Stack* spStackData;   // 08
    void Poison(AlchemyItem* apPoison, unsigned int auiUses);
};

struct BSTSmartPointer_BGSInventoryItem_Stack
{
    Stack* pPtr;  // 00
};

struct BGSInventoryItem_CheckStackIDFunctor;

typedef bool(__fastcall* CompareDataFn)(BGSInventoryItem_CheckStackIDFunctor*, Stack*);
typedef bool(__fastcall* UseDefaultFn)(BGSInventoryItem_CheckStackIDFunctor*);

struct CompareVtable
{
    CompareDataFn CompareData;           // 00
    UseDefaultFn UseDefaultStackIfNoMatch; // 08
};

// stack lookup functor that picks the stack with a given index
struct BGSInventoryItem_CheckStackIDFunctor
{
    const CompareVtable* vtable;  // 00
    unsigned int uiTargetIndex;               // 08
};

// stack writer that stores a poison and its remaining uses
struct SetPoisonFunctor
{
    const void* vtable;                 // 00
    bool bShouldSplitStacks;             // 08
    bool bTransferEquippedToSplitStack;  // 09
    void* pPoison;                      // 10
    unsigned int uiUses;                // 18
};

struct BSPointerHandle_TESObjectREFR
{
    unsigned int iBits;  // 00
};

extern const CompareVtable BGSInventoryItem_CheckStackIDFunctor_vftable;  // stack index functor table
extern const void* const SetPoisonFunctor_vftable;              // poison writer table
extern unsigned int BSUntypedPointerHandle_21_5_hNull;                   // null handle bits
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;                          // task queue

void BGSInventoryItem_WriteStackData(BGSInventoryItem* a_this, BSTSmartPointer_BGSInventoryItem_Stack* a_stack, SetPoisonFunctor* a_writeFunc);
void BGSInventoryItem_MergeStacks(BGSInventoryItem* a_this);
void TaskQueueInterface_QueueInventoryItemStackUpdated(void* a_taskQueue, BSPointerHandle_TESObjectREFR* a_handle, void* a_object);

void BGSInventoryItem::Poison(AlchemyItem* apPoison, unsigned int auiUses)
{
    Stack* pStack = spStackData;
    BGSInventoryItem_CheckStackIDFunctor useTopStack;
    useTopStack.vtable = &BGSInventoryItem_CheckStackIDFunctor_vftable;
    useTopStack.uiTargetIndex = 0;
    SetPoisonFunctor writeData;
    writeData.vtable = &SetPoisonFunctor_vftable;
    writeData.bShouldSplitStacks = true;
    writeData.bTransferEquippedToSplitStack = false;
    writeData.pPoison = apPoison;
    writeData.uiUses = auiUses;
    BSPointerHandle_TESObjectREFR stackHandle;
    stackHandle.iBits = BSUntypedPointerHandle_21_5_hNull;

    if (pStack != NULL) {
        do {
            if (useTopStack.vtable->CompareData(&useTopStack, pStack))
                break;
            pStack = pStack->spNextStack;
        } while (pStack != NULL);
    }

    if (pStack == NULL && useTopStack.vtable->UseDefaultStackIfNoMatch(&useTopStack))
        pStack = spStackData;

    if (pStack != NULL) {
        BSTSmartPointer_BGSInventoryItem_Stack spStack;
        spStack.pPtr = pStack;
        if (spStack.pPtr != NULL)
            _InterlockedIncrement(&spStack.pPtr->uiRefCount);
        BGSInventoryItem_WriteStackData(this, &spStack, &writeData);
        BGSInventoryItem_MergeStacks(this);
        if (stackHandle.iBits != BSUntypedPointerHandle_21_5_hNull)
            TaskQueueInterface_QueueInventoryItemStackUpdated(TaskQueueInterface_pInstance, &stackHandle, pObject);
    }
}
}   // namespace ns_BGSInventoryItem_Poison

// @f4 0x1401a77e0  shared/misc/BGSInventoryItem.cpp:1566
namespace ns_BGSInventoryItem_Enchant {
struct EnchantmentItem;

class TESBoundObject;
struct BGSInventoryItem
{
    struct Stack
    {
        uint64_t data;
        volatile long uiRefCount;
        Stack* spNextStack;
    };

    struct StackPointer
    {
        Stack* pPtr;
    };

    struct CheckStackIDFunctor
    {
        void* vtable;
        uint32_t uiTargetIndex;
    };

    TESBoundObject* pObject;
    StackPointer spStackData;

    void Enchant(EnchantmentItem* apEnch) const;
};

struct Item
{
    void* pObject;
    BGSInventoryItem::StackPointer spStackData;
};

struct BSTSmartPointer_BGSInventoryItem_Stack
{
    BGSInventoryItem::Stack* pPtr;
};

struct WriteFunctor
{
    void* vtable;
    uint8_t bShouldSplitStacks;
    uint8_t bTransferEquippedToSplitStack;
};

struct SetEnchantmentFunctor : WriteFunctor
{
    EnchantmentItem* pEnch;
    uint16_t usCharge;
};

struct BSPointerHandle_TESObjectREFR
{
    uint32_t iBits;
};

struct StackDataCompareFunctor
{
    virtual bool CompareData(BGSInventoryItem::Stack*) = 0;
    virtual bool UseDefaultStackIfNoMatch() = 0;
};

extern uint64_t BGSInventoryItem_CheckStackIDFunctor_vftable;
extern uint64_t SetEnchantmentFunctor_vftable;
extern int BSUntypedPointerHandle_21_5_hNull;
class TaskQueueInterface;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

void BGSInventoryItem_WriteStackData(Item*, BSTSmartPointer_BGSInventoryItem_Stack*, WriteFunctor*);
void BGSInventoryItem_MergeStacks(Item*);
void TaskQueueInterface_QueueInventoryItemStackUpdated(void*, BSPointerHandle_TESObjectREFR*, void*);

void BGSInventoryItem::Enchant(EnchantmentItem* apEnch) const
{
    CheckStackIDFunctor useTopStack;
    SetEnchantmentFunctor writeData;
    BSPointerHandle_TESObjectREFR oldValue;

    void* checkVtable = &BGSInventoryItem_CheckStackIDFunctor_vftable;
    useTopStack.uiTargetIndex = 0;

    BGSInventoryItem::Stack* stack = (&spStackData.pPtr)[0];
    (&useTopStack.vtable)[0] = checkVtable;

    (&writeData.vtable)[0] = &SetEnchantmentFunctor_vftable;
    writeData.bShouldSplitStacks = 1;
    writeData.bTransferEquippedToSplitStack = 0;
    writeData.pEnch = apEnch;
    writeData.usCharge = 0;

    oldValue.iBits = static_cast<uint32_t>(BSUntypedPointerHandle_21_5_hNull);

    while (stack)
    {
        StackDataCompareFunctor* check =
            reinterpret_cast<StackDataCompareFunctor*>(&useTopStack);
        if (check->CompareData(stack))
        {
            break;
        }
        stack = stack->spNextStack;
    }

    if (!stack)
    {
        StackDataCompareFunctor* check =
            reinterpret_cast<StackDataCompareFunctor*>(&useTopStack);
        if (check->UseDefaultStackIfNoMatch())
        {
            stack = spStackData.pPtr;
        }
    }

    if (stack)
    {
        BSTSmartPointer_BGSInventoryItem_Stack stackPtr;
        stackPtr.pPtr = stack;
        if (stackPtr.pPtr)
        {
            _InterlockedIncrement(&stackPtr.pPtr->uiRefCount);
        }

        BGSInventoryItem_WriteStackData(
            reinterpret_cast<Item*>(const_cast<BGSInventoryItem*>(this)),
            &stackPtr,
            &writeData);
        BGSInventoryItem_MergeStacks(
            reinterpret_cast<Item*>(const_cast<BGSInventoryItem*>(this)));

        if (oldValue.iBits != static_cast<uint32_t>(BSUntypedPointerHandle_21_5_hNull))
        {
            TaskQueueInterface_QueueInventoryItemStackUpdated(
                TaskQueueInterface_pInstance,
                &oldValue,
                pObject);
        }
    }
}
}   // namespace ns_BGSInventoryItem_Enchant

// @f4 0x1401a7af0  shared/misc/BGSInventoryItem.cpp:671
namespace ns_BGSInventoryItem_RemoveFromStack {
// src: PC_PDB_2019 0x1401a7af0

class TESBoundObject;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            pPtr->AddRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            pPtr->AddRef();
    }

    T* pPtr;
};

template <int Size, int Bits>
class BSUntypedPointerHandle
{
public:
    unsigned int m_uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) { m_uiHandle = arOther.m_uiHandle; }
};

class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arOwner,
                                        TESBoundObject* pObject);
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual void Destroy();

        void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }

        unsigned int uiRefCount;                                              // 0x08
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;      // 0x10
        ExtraDataList* spExtra;                                            // 0x18
        unsigned int uiCount;                                                 // 0x20
        unsigned short usFlags;                                               // 0x24
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(Stack* pStack);
        virtual bool UseDefaultStackIfNoMatch();
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiStackID) : uiTargetIndex(auiStackID) {}

        unsigned int uiTargetIndex;   // 0x08
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : bShouldSplitStacks(false), bTransferEquippedToSplitStack(false) {}

        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        void WriteData(TESBoundObject& arObject, Stack& arStack);

        bool bShouldSplitStacks;      // 0x08
        bool bTransferEquippedToSplitStack;      // 0x09
    };

    class ModCountFunctor : public StackDataWriteFunctor
    {
    public:
        int iDelta;       // 0x10
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abManualMerge,
                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner)
    {
        Stack* pStack = spStackData.pPtr;
        while (pStack && !arCompare.CompareData(pStack))
            pStack = pStack->spNextStack.pPtr;

        if (!pStack)
        {
            if (arCompare.UseDefaultStackIfNoMatch())
                pStack = spStackData.pPtr;
        }

        if (!pStack)
            return false;

        WriteStackData(pStack, arWrite);

        if (!abManualMerge)
        {
            MergeStacks();

            if (ahListOwner.m_uiHandle != BSUntypedPointerHandle_21_5_hNull)
                TaskQueueInterface_pInstance->QueueInventoryItemStackUpdated(ahListOwner, pObject);
        }

        return true;
    }

    unsigned int RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge,
                                 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);

protected:
    void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStack, StackDataWriteFunctor& arWrite);

public:
    void MergeStacks();

private:
    TESBoundObject* pObject;                                                // 0x00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;   // 0x08
};

unsigned int BGSInventoryItem::RemoveFromStack(unsigned int auiStackID, unsigned int auiNumberToRemove, bool abManualMerge,
                                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner)
{
    CheckStackIDFunctor comparitor(auiStackID);
    ModCountFunctor writeControl;
    writeControl.iDelta = -static_cast<int>(auiNumberToRemove);

    FindAndWriteStackData(comparitor, writeControl, abManualMerge, ahListOwner);

    return -writeControl.iDelta;
}
}   // namespace ns_BGSInventoryItem_RemoveFromStack

// @f4 0x1401a7c00  shared/misc/BGSInventoryItem.cpp:400
namespace ns_BGSInventoryItem_IsAnyStackFlagged {
// src: reasoned (a linked list node with a 16-bit mask)
struct Stack
{
    uint8_t         unk00[0x10];
    Stack* spNextStack; // 0x10
    uint8_t         unk18[0xC];
    uint16_t        usFlags; // 0x24
};

// src: reasoned
struct BGSInventoryItem
{
    bool BGSInventoryItem_IsAnyStackFlagged(uint32_t bit) const;

    uint64_t        pObject;
    Stack* spStackData; // 0x08
};

// Whether any node has the bit set in its mask.
bool BGSInventoryItem::BGSInventoryItem_IsAnyStackFlagged(uint32_t aeFlag) const
{
    int32_t result = 1;
    Stack* node = spStackData;
    do
    {
        if (!node)
            break;
        uint32_t mask = node->usFlags;
        node = node->spNextStack;
        result = (mask & (1 << aeFlag)) ? 0 : result;
    } while (result == 1);
    return result == 0;
}
}   // namespace ns_BGSInventoryItem_IsAnyStackFlagged

// @f4 0x1401a7c40  shared/misc/BGSInventoryItem.cpp:408
struct BGSInventoryItem_GetStackCount_Base {
    uint64_t pObject;
    void* spStackData;
};

struct BGSInventoryItem_GetStackCount_Node {
    uint64_t unk00;
    uint64_t unk08;
    void* spNextStack;
};

extern "C" uint32_t BGSInventoryItem_GetStackCount(BGSInventoryItem_GetStackCount_Base* self)
{
    uint32_t uicount = 0;
    BGSInventoryItem_GetStackCount_Node* pstack = reinterpret_cast<BGSInventoryItem_GetStackCount_Node*>(self->spStackData);
    if (pstack != nullptr) {
        do {
            pstack = reinterpret_cast<BGSInventoryItem_GetStackCount_Node*>(pstack->spNextStack);
            ++uicount;
        } while (pstack != nullptr);
    }
    return uicount;
}

// @f4 0x1401a7c70  shared/misc/BGSInventoryItem.cpp:418
struct BGSInventoryItem_GetStackAt_Node
{
    uint8_t             unk00[0x10];
    BGSInventoryItem_GetStackAt_Node* spNextStack; // 0x10
};

// Reasoned: the node at an index in the list (0x08), or none.
struct BGSInventoryItem_GetStackAt_List
{
    BGSInventoryItem_GetStackAt_Node* BGSInventoryItem_GetStackAt(uint32_t auiIndex) const;

    uint64_t            unk00;
    BGSInventoryItem_GetStackAt_Node* spStackData; // 0x08
};

BGSInventoryItem_GetStackAt_Node* BGSInventoryItem_GetStackAt_List::BGSInventoryItem_GetStackAt(uint32_t auiIndex) const
{
    BGSInventoryItem_GetStackAt_Node* pstack = spStackData;
    while (pstack && auiIndex-- != 0)
        pstack = pstack->spNextStack;
    return pstack;
}

// @f4 0x1401a7ca0  shared/misc/BGSInventoryItem.cpp:429
namespace ns_BGSInventoryItem_MergeStacks {
template <class T> struct StackOwner {
  T *pPtr;
  StackOwner() : pPtr(0) {}
  StackOwner(const StackOwner &other) : pPtr(0) {
    T *value = other.pPtr;
    if (value)
      value->retain();
    pPtr = value;
  }
  ~StackOwner() {
    if (pPtr)
      pPtr->release();
  }
  void reset(T *value) {
    if (value != pPtr) {
      T *old = pPtr;
      if (value)
        value->retain();
      pPtr = value;
      if (old)
        old->release();
    }
  }
  StackOwner &operator=(const StackOwner &other) {
    reset(other.pPtr);
    return *this;
  }
  T *operator->() const { return pPtr; }
};
struct ExtraDataList {
  bool ExtraDataList_CompareListForContainer(ExtraDataList *) throw();
  unsigned char ExtraDataList_GetQuickkeyIndex() throw();
  void SetFavorite(unsigned char) throw();
};
class TESBoundObject;
struct BGSInventoryItem {
  struct Stack {
    virtual ~Stack() throw();
    void retain() { _InterlockedIncrement(&uiRefCount); }
    void release() {
      if (!_InterlockedDecrement(&uiRefCount))
        delete this;
    }
    long uiRefCount;
    StackOwner<Stack> nextStack;
    ExtraDataList *extra;
    unsigned uiCount;
    unsigned short usFlags;
  };
  TESBoundObject* pObject;
  StackOwner<Stack> stackData;
  bool RemoveStack(Stack *) throw();
  static Stack *hold(Stack *ptr) {
    if (ptr)
      ptr->retain();
    return ptr;
  }
  static void drop(Stack *ptr) {
    if (ptr)
      ptr->release();
  }
  static void assign(Stack *&ptr, Stack *value) {
    if (value != ptr) {
      Stack *old = ptr;
      ptr = value;
      hold(value);
      drop(old);
    }
  }
  void BGSInventoryItem_MergeStacks() throw();
};
void BGSInventoryItem::BGSInventoryItem_MergeStacks() throw() {
  StackOwner<Stack> equipped;
  Stack *current = hold(stackData.pPtr);
  while (current) {
    Stack *other = hold(current->nextStack.pPtr);
    bool restart = false;
    if (!current->uiCount) {
      restart = RemoveStack(current);
    } else {
      if (current->usFlags & 7)
        equipped.reset(current);
      while (other) {

        if (!((current->usFlags ^ other->usFlags) & ~0x17) &&
            !current->extra->ExtraDataList_CompareListForContainer(other->extra)) {
          current->uiCount += other->uiCount;
          current->usFlags |= other->usFlags;
          unsigned char cQKIndex = other->extra->ExtraDataList_GetQuickkeyIndex();
          if (cQKIndex != 0xfe)
            current->extra->SetFavorite(cQKIndex);
          if (RemoveStack(other)) {
            restart = true;
            break;
          }
        }
        assign(other, other->nextStack.pPtr);
      }
    }
    assign(current, (restart ? stackData : current->nextStack).pPtr);
    drop(other);
  }
  if (equipped.pPtr && stackData.pPtr != equipped.pPtr) {
    Stack *prev = hold(stackData.pPtr);
    while (prev) {
      if (prev->nextStack.pPtr == equipped.pPtr) {
        prev->nextStack = equipped->nextStack;
        equipped->nextStack = stackData;
        stackData = equipped;
        break;
      }
      assign(prev, prev->nextStack.pPtr);
    }
    drop(prev);
  }
}
}   // namespace ns_BGSInventoryItem_MergeStacks

// @f4 0x1401a7f80  shared/misc/BGSInventoryItem.cpp:1509
namespace ns_BGSInventoryItem_CheckStackIDFunctor_CompareData {
// Reasoned: counts down; true when the count was already 0.
struct CheckStackIDFunctor
{
    bool BGSInventoryItem_CheckStackIDFunctor_CompareData();

    uint64_t unk00;
    uint32_t uiTargetIndex; // 0x08
};

bool CheckStackIDFunctor::BGSInventoryItem_CheckStackIDFunctor_CompareData()
{
    return uiTargetIndex-- == 0;
}
}   // namespace ns_BGSInventoryItem_CheckStackIDFunctor_CompareData

// @f4 0x1401a7fa0  shared/misc/BGSInventoryItem.cpp:1497
struct BGSInventoryItem_CheckExtraDataFunctor_CompareData_Other
{
    uint8_t unk00[0x18];
    void*   spExtra; // 0x18
};

// Reasoned: whether the other object has this one's key.
struct BGSInventoryItem_CheckExtraDataFunctor_CompareData_Object
{
    bool BGSInventoryItem_CheckExtraDataFunctor_CompareData(const BGSInventoryItem_CheckExtraDataFunctor_CompareData_Other* other) const;

    uint64_t unk00;
    void*    key; // 0x08
};

bool BGSInventoryItem_CheckExtraDataFunctor_CompareData_Object::BGSInventoryItem_CheckExtraDataFunctor_CompareData(const BGSInventoryItem_CheckExtraDataFunctor_CompareData_Other* other) const
{
    return key == other->spExtra;
}

// @f4 0x1401a7fc0  shared/misc/BGSInventoryItem.cpp:1501
namespace ns_BGSInventoryItem_CompareExtraDataFunctor_CompareData {
struct CompareExtraDataFunctor;
struct Stack;

struct CompareExtraDataFunctor
{
	char pad00[0x8];
	unsigned __int64 pExtra;
};

struct Stack
{
	char pad00[0x18];
	unsigned __int64 spExtra;
};

unsigned char ExtraDataList_CompareListForContainer(unsigned __int64, unsigned __int64);

unsigned char BGSInventoryItem_CompareExtraDataFunctor_CompareData(CompareExtraDataFunctor* apThis, Stack* arStack)
{
	unsigned __int64 v0 = apThis->pExtra;
	if (v0)
	{
	unsigned char u182 = ExtraDataList_CompareListForContainer(v0, arStack->spExtra);
	unsigned __int64 v1 = u182;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSInventoryItem_CompareExtraDataFunctor_CompareData

// @f4 0x1401a7ff0  shared/misc/BGSInventoryItem.cpp:1505
namespace ns_BGSInventoryItem_HasExtraDataFunctor_CompareData {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Inner
{
    bool BaseExtraList_HasExtra(uint8_t id) throw();
};

struct ExtraDataList
{
    char pad00[8];
    Inner inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock ExtraRWLock;   // 0x20
};

struct Stack
{
    char pad00[0x18];
    ExtraDataList* spExtra;             // 0x18
};

class BGSInventoryItem
{
public:
    class HasExtraDataFunctor
    {
    public:
        virtual bool CompareData(Stack* stack);

        uint8_t cExtraType;                 // 0x08
    };
};

bool BGSInventoryItem::HasExtraDataFunctor::CompareData(Stack* arStack)
{
    ExtraDataList* d = arStack->spExtra;
    uint8_t id = cExtraType;
    bool found;
    {
        BSAutoWriteLock guard(&d->ExtraRWLock);
        found = d->inner.BaseExtraList_HasExtra(id);
    }
    return found;
}
}   // namespace ns_BGSInventoryItem_HasExtraDataFunctor_CompareData

// @f4 0x1401a8050  shared/misc/BGSInventoryItem.cpp:1513
namespace ns_BGSInventoryItem_FindEquippedStackFunctor_CompareData {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int unk20;
    unsigned char flags;
};

bool BGSInventoryItem_FindEquippedStackFunctor_CompareData(const void*, const Record* arStack)
{
    return (arStack->flags & 7) != 0;
}
}   // namespace ns_BGSInventoryItem_FindEquippedStackFunctor_CompareData

// @f4 0x1401a8060  shared/misc/BGSInventoryItem.cpp:1517
namespace ns_BGSInventoryItem_IsUIEquivalentStackFunctor_CompareData {
// addr: 0x1401a8060
// src: reasoned name

extern "C" bool ExtraDataList_CompareListForUI(void* a1, void* a2);

struct Stack
{
    char pad000[0x18];
    void* spExtra;
    char pad020[4];
    uint16_t usFlags;
};

struct IsUIEquivalentStackFunctor
{
    char pad000[8];
    Stack* spModelStack;
};

bool BGSInventoryItem_IsUIEquivalentStackFunctor_CompareData(IsUIEquivalentStackFunctor* self, Stack* arStack)
{
    Stack* p = self->spModelStack;
    if (p != arStack)
    {
        if ((p->usFlags & ~0x17) != (arStack->usFlags & ~0x17))
            return false;
        if (!ExtraDataList_CompareListForUI(p->spExtra, arStack->spExtra))
            return true;
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_IsUIEquivalentStackFunctor_CompareData

// @f4 0x1401a80b0  shared/misc/BGSInventoryItem.cpp:1263
namespace ns_BGSInventoryItem_StackDataWriteFunctor_WriteData {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" char BGSInventoryItem_InventoryCS;

struct StackDataWriteFunctor {
    virtual void WriteDataImpl(void* a, void* b);
};

extern "C" void BGSInventoryItem_StackDataWriteFunctor_WriteData(StackDataWriteFunctor* self, void* arBaseObj, void* arStack)
{
    EnterCriticalSection(&BGSInventoryItem_InventoryCS);
    self->WriteDataImpl(arBaseObj, arStack);
    LeaveCriticalSection(&BGSInventoryItem_InventoryCS);
}
}   // namespace ns_BGSInventoryItem_StackDataWriteFunctor_WriteData

// @f4 0x1401a8110  shared/misc/BGSInventoryItem.cpp:1385
namespace ns_BGSInventoryItem_ClearEquipFlagsFunctor_WriteDataImpl {
struct BGSInventoryItem_Stack;

struct BGSInventoryItem_Stack
{
	char pad00[0x24];
	unsigned short usFlags;
};

void BGSInventoryItem_ClearEquipFlagsFunctor_WriteDataImpl(void*, void*, BGSInventoryItem_Stack* arStack)
{
	arStack->usFlags = arStack->usFlags & 0xfff0;
}
}   // namespace ns_BGSInventoryItem_ClearEquipFlagsFunctor_WriteDataImpl

// @f4 0x1401a8130  shared/misc/BGSInventoryItem.cpp:1392
struct BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Target
{
    uint8_t  unk00[0x24];
    uint16_t usFlags; // 0x24
};

// Reasoned: sets or clears the configured flag bit on the target.
struct BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Setter
{
    void BGSInventoryItem_SetFlagFunctor_WriteDataImpl(void* unused, BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Target* arStack) const;

    uint8_t  unk00[0x10];
    uint32_t eFlag; // 0x10
    bool     bSetting; // 0x14
};

void BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Setter::BGSInventoryItem_SetFlagFunctor_WriteDataImpl(void* unused, BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Target* arStack) const
{
    uint32_t b = eFlag;
    if (bSetting)
        arStack->usFlags |= (uint16_t)(1 << b);
    else
        arStack->usFlags &= ~(uint16_t)(1 << b);
}

// @f4 0x1401a8160  shared/misc/BGSInventoryItem.cpp:1396
namespace ns_BGSInventoryItem_SetHealthFunctor_WriteDataImpl {
class ExtraDataList;
class TESBoundObject;
struct BGSInventoryItem_Stack
{
    virtual ~BGSInventoryItem_Stack();
    uint32_t uiRefCount;
    BGSInventoryItem_Stack* spNextStack;
    ExtraDataList* spExtra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, BGSInventoryItem_Stack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void ExtraDataList_SetHealthPerc(ExtraDataList* extra, float timeLeft);

class SetTimeLeftFunctor : public StackDataWriteFunctor
{
public:
    void BGSInventoryItem_SetHealthFunctor_WriteDataImpl(TESBoundObject&, BGSInventoryItem_Stack& stack);
private:
    float fHealth;
};

void SetTimeLeftFunctor::BGSInventoryItem_SetHealthFunctor_WriteDataImpl(TESBoundObject&, BGSInventoryItem_Stack& arStack)
{
    ExtraDataList_SetHealthPerc(arStack.spExtra, fHealth);
}
}   // namespace ns_BGSInventoryItem_SetHealthFunctor_WriteDataImpl

// @f4 0x1401a8180  shared/misc/BGSInventoryItem.cpp:1400
struct BGSInventoryItem_ModCountFunctor_WriteDataImpl_Other
{
    uint8_t unk00[0x20];
    int32_t uiCount; // 0x20
};

// Reasoned: moves the other's amount (0x20) into this balance (0x10), never letting the total go negative.
struct BGSInventoryItem_ModCountFunctor_WriteDataImpl_Object
{
    void BGSInventoryItem_ModCountFunctor_WriteDataImpl(void* unused, BGSInventoryItem_ModCountFunctor_WriteDataImpl_Other* arStack);

    uint8_t unk00[0x10];
    int32_t iDelta; // 0x10
};

void BGSInventoryItem_ModCountFunctor_WriteDataImpl_Object::BGSInventoryItem_ModCountFunctor_WriteDataImpl(void* unused, BGSInventoryItem_ModCountFunctor_WriteDataImpl_Other* arStack)
{
    int32_t b = iDelta;
    int32_t inewcount = arStack->uiCount + b;
    if (inewcount < 0)
    {
        iDelta = b - inewcount;
        arStack->uiCount = 0;
    }
    else
    {
        arStack->uiCount = inewcount;
    }
}

// @f4 0x1401a84b0  shared/misc/BGSInventoryItem.cpp:1313
namespace ns_BGSInventoryItem_FindAndWriteStackData {
class BGSInventoryItem;
bool BGSInventoryItem_FindAndWriteStackData(uint8_t *self,int64_t *a1,uint64_t a2,bool a3, uint8_t *a5);
class BGSInventoryItem {
public:
    void MergeStacks();
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern uint8_t * TaskQueueInterface_pInstance;

struct RefHandle {
    int64_t object;
    RefHandle(int64_t aObject) : object(aObject) {
        if (object != 0) {
            _InterlockedIncrement((long *)(object + 8));
        }
    }
    RefHandle(const RefHandle &aOther);
    ~RefHandle();
};
void BGSInventoryItem_WriteStackData(uint8_t *, RefHandle, uint8_t *);
void TaskQueueInterface_QueueInventoryItemStackUpdated(uint8_t *, uint8_t *, uint8_t *);

bool BGSInventoryItem_FindAndWriteStackData(uint8_t *self,int64_t *arCompareFunc,uint64_t arWriteFunc,bool abManualMerge, uint8_t *ahListOwner)
{
    char v1;
    bool v2;
    int64_t pstack;

    pstack = *(int64_t *)&((fields::BGSInventoryItem *)self)->spStackData_pPtr;
    do {
        if (pstack == 0) {
LAB:
            v1 = (*(char (**)(int64_t *))(*arCompareFunc + 8))(arCompareFunc);
            if (v1 != '\0') {
                pstack = *(int64_t *)&((fields::BGSInventoryItem *)self)->spStackData_pPtr;
            }
            if (pstack != 0) {
LocalLAB:
                BGSInventoryItem_WriteStackData(self,RefHandle(pstack),(uint8_t *)(arWriteFunc));
                if ((abManualMerge == '\0') && (((BGSInventoryItem *)(self))->MergeStacks(), *(int *)ahListOwner != BSUntypedPointerHandle_21_5_hNull)) {
                    TaskQueueInterface_QueueInventoryItemStackUpdated(TaskQueueInterface_pInstance,ahListOwner,*(uint8_t **)self);
                }
                v2 = true;
            }
            else {
                v2 = false;
            }
            return v2;
        }
        v1 = (*(char (**)(int64_t *, int64_t))*arCompareFunc)(arCompareFunc,pstack);
        if (v1 != '\0') {
            if (pstack != 0) goto LocalLAB;
            goto LAB;
        }
        pstack = *(int64_t *)(pstack + 0x10);
    } while(true);
}
}   // namespace ns_BGSInventoryItem_FindAndWriteStackData

// @f4 0x1401a8580  shared/misc/BGSInventoryItem.cpp:1354
namespace ns_BGSInventoryItem_MassWriteStackData {
class TESBoundObject;

extern const uint32_t BSUntypedPointerHandle_21_5_hNull;    // invalid handle

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->m_uiRefCount);
    }
    BSTSmartPointer(const BSTSmartPointer& o) : pPtr(o.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->m_uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->m_uiRefCount) == 0)
            delete pPtr;
    }
    T* pPtr;
};

template <unsigned A, unsigned B>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base
{
public:
    BSPointerHandle() { this->iBits = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& o) { this->iBits = o.iBits; }
    bool IsValid() const { return this->iBits != BSUntypedPointerHandle_21_5_hNull; }
};

class TaskQueueInterface
{
public:
    void QueueInventoryItemStackUpdated(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESBoundObject* apObject);
};
extern TaskQueueInterface* TaskQueueInterface_pInstance;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();
        volatile long m_uiRefCount;     // 0x08
        Stack* spNextStack;                   // 0x10
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(Stack* apStack);
    };

    class StackDataWriteFunctor
    {
    public:
        virtual ~StackDataWriteFunctor();
        bool bShouldSplitStacks;                // 0x08
        bool bTransferEquippedToSplitStack;     // 0x09
    };

    void MergeStacks();
protected:
    void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> aspStack, StackDataWriteFunctor& arWriteFunc);
public:
    void MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc, bool abManualMerge, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner);

    TESBoundObject* pObject;        // 0x00
    Stack* spStackData;             // 0x08
};

// src: PC_PDB_2019 0x1401a8580
void BGSInventoryItem::MassWriteStackData(StackDataCompareFunctor& arCompareFunc, StackDataWriteFunctor& arWriteFunc, bool abManualMerge, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner)
{
    if (!arWriteFunc.bShouldSplitStacks) {
        for (Stack* pstack = spStackData; pstack; pstack = pstack->spNextStack) {
            if (arCompareFunc.CompareData(pstack))
                WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>(pstack), arWriteFunc);
        }
        if (!abManualMerge) {
            MergeStacks();
            if (ahListOwner.IsValid())
                TaskQueueInterface_pInstance->QueueInventoryItemStackUpdated(ahListOwner, pObject);
        }
    }
}
}   // namespace ns_BGSInventoryItem_MassWriteStackData

// @f4 0x1401a8630  shared/misc/BGSInventoryItem.cpp:1275
namespace ns_BGSInventoryItem_WriteStackData {
class TESBoundObject;

class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment,
                 bool abAlignmentRequired) throw();
};
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline void *AllocateFromHeap(unsigned __int64 aSize) throw() {
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  }
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)
      ->Allocate(aSize, 0, false);
}

struct BSIntrusiveRefCounted {
  BSIntrusiveRefCounted() throw() : uiRefCount(0) {}
  long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer() throw() : pPointer(0) {}
  BSTSmartPointer(T *apPointer) throw() : pPointer(apPointer) {
    if (pPointer) {
      _InterlockedIncrement(&pPointer->uiRefCount);
    }
  }
  BSTSmartPointer(const BSTSmartPointer &arRhs) throw()
      : pPointer(arRhs.pPointer) {
    if (pPointer) {
      _InterlockedIncrement(&pPointer->uiRefCount);
    }
  }
  ~BSTSmartPointer() throw() {
    T *pOld = pPointer;
    if (pOld) {
      if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
        delete pOld;
      }
    }
  }

  BSTSmartPointer &operator=(const BSTSmartPointer &arRhs) throw() {
    T *pNew = arRhs.pPointer;
    T *pOld = pPointer;
    if (pNew != pOld) {
      if (pNew) {
        _InterlockedIncrement(&pNew->uiRefCount);
      }
      pPointer = pNew;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
          delete pOld;
        }
      }
    }
    return *this;
  }

  BSTSmartPointer &operator=(T *apPointer) throw() {
    T *pOld = pPointer;
    if (apPointer != pOld) {
      if (apPointer) {
        _InterlockedIncrement(&apPointer->uiRefCount);
      }
      pPointer = apPointer;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0) {
          delete pOld;
        }
      }
    }
    return *this;
  }

  T *get() const { return pPointer; }
  operator T *() const { return pPointer; }
  T *operator->() const { return pPointer; }

  T *pPointer;
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
  ExtraDataList() throw();
  void *operator new(size_t aSize) throw() { return AllocateFromHeap(aSize); }
  void operator delete(void *) throw();
  void CopyList(const ExtraDataList *apCopy) throw();

  void *ExtraData[3];
  unsigned int uiWriterThread;
  volatile unsigned int uiLock;
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall
EnterCriticalSection(CRITICAL_SECTION *) throw();
extern "C" __declspec(dllimport) void __stdcall
LeaveCriticalSection(CRITICAL_SECTION *) throw();
extern CRITICAL_SECTION BGSInventoryItem_InventoryCS;

class BSCriticalSectionLock {
public:
  explicit BSCriticalSectionLock(CRITICAL_SECTION &arSection) throw()
      : pSection(&arSection) {
    EnterCriticalSection(pSection);
  }
  ~BSCriticalSectionLock() throw() { LeaveCriticalSection(pSection); }

  CRITICAL_SECTION *pSection;
};

class BGSInventoryItem {
public:
  class Stack : public BSIntrusiveRefCounted {
  public:
    Stack(ExtraDataList *apExtra, unsigned int auiCount,
          unsigned short ausFlags) throw()
        : spNextStack(0), spExtra(apExtra), uiCount(auiCount),
          usFlags(ausFlags) {}
    virtual ~Stack();

    void *operator new(size_t aSize) throw() { return AllocateFromHeap(aSize); }
    void operator delete(void *) throw();

  protected:
    void InsertStack(Stack *apNewStack) throw();
    friend class BGSInventoryItem;

  public:
    BSTSmartPointer<Stack> spNextStack;
    BSTSmartPointer<ExtraDataList> spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
  };

  class StackDataWriteFunctor {
  public:
    virtual void WriteDataImpl(TESBoundObject &arBaseObj, Stack &arStack) = 0;
    void WriteData(TESBoundObject &arBaseObj, Stack &arStack) throw() {
      BSCriticalSectionLock lock(BGSInventoryItem_InventoryCS);
      WriteDataImpl(arBaseObj, arStack);
    }

    bool bShouldSplitStacks;
    bool bTransferEquippedToSplitStack;
  };

protected:
  void WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spTargetStack,
                      StackDataWriteFunctor &arWriteFunc);

public:
  TESBoundObject *pObject;
  BSTSmartPointer<Stack> spStackData;
};

// src: PC_PDB_2019 0x1401a8630
void BGSInventoryItem::WriteStackData(
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spTargetStack,
    StackDataWriteFunctor &arWriteFunc) {
  if (spTargetStack) {
    const unsigned int uiCount = spTargetStack->uiCount;
    if (uiCount != 1 && arWriteFunc.bShouldSplitStacks) {
      spTargetStack->uiCount = uiCount - 1;
      BSTSmartPointer<Stack> spNewStack;
      ExtraDataList *pnewExtra = new ExtraDataList;
      pnewExtra->CopyList(spTargetStack->spExtra.pPointer);
      spNewStack = new Stack(pnewExtra, 1, spTargetStack->usFlags);
      if (arWriteFunc.bTransferEquippedToSplitStack) {
        spNewStack->usFlags |= spTargetStack->usFlags & 0x17;
        spTargetStack->usFlags &= ~0x17;
      }
      spTargetStack->InsertStack(spNewStack);
      spTargetStack = spNewStack;
    }
    arWriteFunc.WriteData(*pObject, *spTargetStack);
  }
}
}   // namespace ns_BGSInventoryItem_WriteStackData

// @f4 0x1401a89c0  shared/misc/BGSInventoryItem.cpp:1587
namespace ns_BGSInventoryItemEvent_Event_ctor {
struct BSPointerHandle_TESObjectREFR;
struct Event;

struct BSPointerHandle_TESObjectREFR
{
	unsigned int iBits;
};

struct Handle
{
	char data[0x8];
};

struct Event
{
	unsigned int hOwner;
	Handle hItem;
};

void InventoryInterface_Handle_ctor_BGSInventoryInterface(void*, unsigned __int64);
void InventoryInterface_Handle_dtor(unsigned __int64);

Event* BGSInventoryItemEvent_Event_ctor(Event* apThis, BSPointerHandle_TESObjectREFR* arOwner, unsigned __int64 ahItem)
{
	apThis->hOwner = arOwner->iBits;
	InventoryInterface_Handle_ctor_BGSInventoryInterface(&apThis->hItem, ahItem);
	InventoryInterface_Handle_dtor(ahItem);
	return apThis;
}
}   // namespace ns_BGSInventoryItemEvent_Event_ctor

// @f4 0x1401a8a00  shared/misc/BGSInventoryItem.cpp:1590
namespace ns_BGSInventoryItemEvent_RegisterSink {
struct Object;
struct Owner;
Owner* BGSInventoryItemEvent_QEventSource(Object* object);
void BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BGSInventoryItemEvent_RegisterSink(Object* apSink)
{
    BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink(BGSInventoryItemEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_BGSInventoryItemEvent_RegisterSink

// @f4 0x1401a8a30  shared/misc/BGSInventoryItem.cpp:1595
struct Object;
struct Owner;
Owner* BGSInventoryItemEvent_QEventSource(Object* object);
void BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BGSInventoryItemEvent_UnregisterSink(Object* apSink)
{
    BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(BGSInventoryItemEvent_QEventSource(apSink), apSink);
}

// @f4 0x1401a8a60  shared/misc/BGSInventoryItem.cpp:1600
namespace ns_BGSInventoryItemEvent_NotifyOfItemStackUpdated {
struct BSPointerHandle_TESObjectREFR
{
    int iBits; // +0x0
};

struct TableId
{
    int uiID; // +0x0
};

struct Event
{
    int hOwner; // +0x0
    TableId hItem; // +0x4
};

void* InventoryInterface_Handle_ctor_BGSInventoryInterface(void*, void*);
void InventoryInterface_Handle_dtor(void*);
void* BGSInventoryItemEvent_QEventSource();
void* BSTEventSource_BGSInventoryItemEvent_Event_Notify(void*, void*);

void BGSInventoryItemEvent_NotifyOfItemStackUpdated(BSPointerHandle_TESObjectREFR* apThis, void* ahItem)
{
    {
        TableId table;
        void* result = InventoryInterface_Handle_ctor_BGSInventoryInterface(&table, ahItem);
        Event event;
        event.hOwner = apThis->iBits;
        InventoryInterface_Handle_ctor_BGSInventoryInterface(&event.hItem, result);
        InventoryInterface_Handle_dtor(result);
        void* result4 = BGSInventoryItemEvent_QEventSource();
        BSTEventSource_BGSInventoryItemEvent_Event_Notify(result4, &event);
        InventoryInterface_Handle_dtor(&event.hItem);
    }
    InventoryInterface_Handle_dtor(ahItem);
}
}   // namespace ns_BGSInventoryItemEvent_NotifyOfItemStackUpdated

// @f4 0x1401a8b40  shared/misc/BGSInventoryItem.cpp:353
namespace ns_BGSInventoryItem_lambda_5cf4822e_operator_call {
// addr: 0x1401a8b40
// src: reasoned name, lambda operator from the PC_PDB_2019 listing at 0x1401a8b40

class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;
class ExtraDataList;

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];

struct AllocatorFunctor {
    void* vtbl;
    void* allocator;
};

struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    long uiRefCount;
};

struct ObjectInstance {
    ~ObjectInstance() throw() {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" TBO_InstanceData* ExtraDataList_GetInstanceData(const ExtraDataList* extra) throw();
extern "C" void BGSObjectInstance_ctor_TESForm(ObjectInstance* instance, TESForm* form, TBO_InstanceData* data) throw();
extern "C" const BGSEquipSlot* BGSEquipType_GetEquipSlot_uint(const ObjectInstance& instance, unsigned int slotIndex) throw();

struct BSScrapArray_BGSEquipSlot_ptr {
    void* pScrapHeap;
    const BGSEquipSlot** pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad14;
    uint32_t size;
};

struct Lambda {
    TESForm** __this;
    BSScrapArray_BGSEquipSlot_ptr* arEquipSlotArray;
};

struct SlotFlags {
    uint32_t value;
};

struct Stack {
    char pad00[0x18];
    ExtraDataList* spExtra;
    char pad20[4];
    uint16_t usFlags;
};

int BGSInventoryItem_lambda_5cf4822e_operator_call(Lambda* self, Stack* arStack)
{
    if (!(arStack->usFlags & 7))
        goto done;
    {
        TESForm* form = *self->__this;
        ObjectInstance object;
        BGSObjectInstance_ctor_TESForm(&object, form, ExtraDataList_GetInstanceData(arStack->spExtra));
        BSScrapArray_BGSEquipSlot_ptr* array = self->arEquipSlotArray;
        SlotFlags flags = { (arStack->usFlags & 7) };
        for (uint32_t i = 0; i < 3; ++i) {
            if ((flags.value & (1 << i)) != 0) {
                const BGSEquipSlot* slot = BGSEquipType_GetEquipSlot_uint(object, i);
                AllocatorFunctor functor;
                functor.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = array;
                uint32_t index = BSTArrayBase_AddUninitialized(&array->size, functor, array->uiAllocSize, sizeof(const BGSEquipSlot*));
                functor.vtbl = BSTArrayBase_IAllocatorFunctor_vftable;
                new (array->pBuffer + index) const BGSEquipSlot*(slot);
            }
        }
    }
done:
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryItem_lambda_5cf4822e_operator_call

// @f4 0x1401a8c70  shared/misc/BGSInventoryItem.cpp:359
namespace ns_BGSInventoryItem_lambda_2f6af06e_operator_call {
// addr: 0x1401a8c70
// src: reasoned name, lambda operator from the PC_PDB_2019 listing at 0x1401a8c70

class BSScrapArrayAllocator;
class BGSEquipSlot;
class BGSObjectInstance;

extern "C" const BGSEquipSlot* BGSEquipType_GetEquipSlot_uint(const BGSObjectInstance& aInstance, unsigned int aSlotIndex);

struct EquipSlotArray {
    void* heap;
    const BGSEquipSlot** data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

struct Lambda {
    EquipSlotArray& arEquipSlotArray;
    const BGSObjectInstance& object;

    uint32_t BGSInventoryItem_lambda_2f6af06e_operator_call(unsigned int aSlotIndex) const;
};

uint32_t Lambda::BGSInventoryItem_lambda_2f6af06e_operator_call(unsigned int aSlotIndex) const
{
    const BGSEquipSlot* slot = BGSEquipType_GetEquipSlot_uint(object, aSlotIndex);
    EquipSlotArray& array = arEquipSlotArray;
    uint32_t index = array.base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(&array)),
        array.capacity, sizeof(const BGSEquipSlot*));
    new (array.data + index) const BGSEquipSlot*(slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryItem_lambda_2f6af06e_operator_call

// @f4 0x1401a8cf0  shared/misc/BGSInventoryItem.cpp:993
namespace ns_BGSInventoryItem_lambda_1ac02437_operator_call {
uint8_t ExtraDataList_GetQuickkeyIndex(void* source);

// BGSInventoryItem_lambda_1ac02437_operator_call: stores a converted byte through the pointer held by the first argument and tells whether it is 0xfe.  src: reasoned name (placeholder kept)
int BGSInventoryItem_lambda_1ac02437_operator_call(uint8_t** destination, void* arExtra)
{
    **destination = ExtraDataList_GetQuickkeyIndex(arExtra);
    return **destination == 0xfe;
}
}   // namespace ns_BGSInventoryItem_lambda_1ac02437_operator_call

// @f4 0x1401a8d40  shared/misc/BGSInventoryItem.cpp:1145
namespace ns_BGSInventoryItem_lambda_efad530c_operator_call {
extern "C" int BGSInventoryItemUtils_GetInventoryValue(void* self, void* param);

struct BGSInventoryItem_lambda_efad530c_operator_call_Struct {
    void** __this;
    uint8_t* abScale;
    int* ivalue;
};

struct BGSInventoryItem_Stack {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t spNextStack;
    uint64_t spExtra;
    int uiCount;
};

extern "C" int BGSInventoryItem_lambda_efad530c_operator_call(BGSInventoryItem_lambda_efad530c_operator_call_Struct* self, BGSInventoryItem_Stack* arStack)
{
    void* inner = *self->__this;
    int ithisValue = BGSInventoryItemUtils_GetInventoryValue(inner, *(void**)((uint8_t*)arStack + 0x18));
    uint8_t* flag = self->abScale;
    if (*flag != 0) {
        ithisValue *= arStack->uiCount;
    }
    *self->ivalue += ithisValue;
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryItem_lambda_efad530c_operator_call

// @f4 0x1401a8d90  shared/misc/BGSInventoryItem.cpp:1579
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BGSInventoryItemEvent_QEventSource {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct BSTEventSource_BGSInventoryItemEvent_Event {
    EventLockState mLock;
    EventSinkList pSinksA;
    EventSinkList pPendingRegistersA;
    EventSinkList pPendingUnregistersA;
    int8_t cNotifying;

    void Initialize()
    {
        mLock.Reset();
        pSinksA.Initialize();
        pPendingRegistersA.Initialize();
        pPendingUnregistersA.Initialize();
        cNotifying = 0;
    }
};
#endif

extern BSTEventSource_BGSInventoryItemEvent_Event evtSource_BGSInventoryItem;
extern uint32_t S2_BGSInventoryItem;
extern void atexit_BGSInventoryItemEvent_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

BSTEventSource_BGSInventoryItemEvent_Event* BGSInventoryItemEvent_QEventSource()
{
    const uint32_t initialized = 1;
    if ((S2_BGSInventoryItem & initialized) == 0) {
        S2_BGSInventoryItem |= initialized;
        evtSource_BGSInventoryItem.Initialize();
        atexit_atonexit(&atexit_BGSInventoryItemEvent_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_BGSInventoryItem;
}
}   // namespace ns_BGSInventoryItemEvent_QEventSource
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401a8e40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInventoryItem_lambda_fdac44e2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryItem_lambda_fdac44e2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_lambda_fdac44e2_operator_call

// @f4 0x1401a8ec0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSInventoryItem_lambda_062a408e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryItem_lambda_062a408e_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_lambda_062a408e_operator_call

// @f4 0x1401a8f40  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryItem_lambda_d810e933_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x1401a8fd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInventoryItem_lambda_b047d18e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSInventoryItem_lambda_b047d18e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSInventoryItem_lambda_b047d18e_operator_call

// @f4 0x1401a8ff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInventoryItem_lambda_b047d18e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSInventoryItem_lambda_b047d18e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSInventoryItem_lambda_b047d18e_helper_func_cdecl

// @f4 0x1401a9060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInventoryItem_lambda_508a807f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_508a807f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSInventoryItem_lambda_508a807f_operator_call

// @f4 0x1401a90b0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_508a807f_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1401a9110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInventoryItem_lambda_c3acce02_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_c3acce02_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSInventoryItem_lambda_c3acce02_operator_call

// @f4 0x1401a9160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSInventoryItem_lambda_c3acce02_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_c3acce02_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSInventoryItem_lambda_c3acce02_helper_func_cdecl

// @f4 0x1401a9280  bscore/bstarrayalg.h:197
namespace ns_Find_BGSInventoryItemEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTEventSink<BGSInventoryItemEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryItemEvent_Event* a, const BSTEventSinkBGSInventoryItemEvent_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSInventoryItemEvent_Event_ArrayEqualFunctor(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& arArray, BSTEventSinkBGSInventoryItemEvent_Event*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSInventoryItemEvent_Event_ArrayEqualFunctor

// @f4 0x1401a92d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSInventoryItemEvent_Event {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSInventoryItemEvent_Event(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& arArray, BSTEventSinkBGSInventoryItemEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSInventoryItemEvent_Event

// @f4 0x1401a9320  shared/misc/BGSInventoryEquipSlots.h:80
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_2f6af06e {

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// The equip type of a form.  src: f4decomp_symbols.json (BGSEquipType::GetEquipSlot)
class BGSEquipType {
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arInstance, uint32_t auiIndex);
};

namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    Stop,
    Continue
};
}

// A BSScrapArray<const BGSEquipSlot*>.
class Unknown_SlotArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const BGSEquipSlot* const& apItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const BGSEquipSlot*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        const BGSEquipSlot** ppItem = static_cast<const BGSEquipSlot**>(pBuffer) + index;
        if (ppItem) {
            *ppItem = apItem;
        }
    }
};

// The captures of the lambda that collects the equip slot of each index.
struct Unknown_Lambda {
    Unknown_SlotArray* arEquipSlotArray;
    const BGSObjectInstance* object;
};

// The equip slots an item uses, one bit each.  src: PC_PDB_2019 BGSInventoryEquipSlots
class BGSInventoryEquipSlots {
public:
    // ForEachEquipSlotIndex with the slot-collecting lambda.  src: PC_PDB_2019 0x1401a9320
    BSContainer::ForEachResult ForEachEquipSlotIndex(const Unknown_Lambda& arFunctor) const;

    uint32_t uiSlots;
};

BSContainer::ForEachResult BGSInventoryEquipSlots::ForEachEquipSlotIndex(const Unknown_Lambda& arFunctor) const
{
    for (uint32_t i = 0; i < 3; ++i) {
        if (uiSlots & (1 << i)) {
            arFunctor.arEquipSlotArray->Add(BGSEquipType::GetEquipSlot(*arFunctor.object, i));
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_2f6af06e

// @f4 0x1401a93d0  shared/misc/BGSInventoryItem.h:283
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_1ac02437 {
struct ListItem;

uint8_t ExtraDataList_GetQuickkeyIndex(ListItem* item);

// Records each item's state; keeps going while the state is 0xfe (undecided).
struct StateVisitor
{
    uint8_t* cindex;

    int Visit(ListItem* item)
    {
        *cindex = ExtraDataList_GetQuickkeyIndex(item);
        return *cindex == 0xfe;
    }
};

struct Stack
{
    uint8_t pad00[0x10];
    Stack* spNextStack;  // 0x10
    ListItem* spExtra;  // 0x18
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;     // 0x00
    Stack* spStackData;  // 0x08

    int BGSInventoryItem_ForEachExtraList_lambda_1ac02437(StateVisitor& visitor);
};

// Visits the items in order until the visitor asks to stop; returns 1 when every item was visited.
int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_lambda_1ac02437(StateVisitor& arFunctor)
{
    int eresult = 1;
    for (Stack* pstack = spStackData; eresult == 1 && pstack; pstack = pstack->spNextStack)
        eresult = arFunctor.Visit(pstack->spExtra);
    return eresult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_1ac02437

// @f4 0x1401a9420  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_FindExtraFunctor {
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

struct TESBoundObject;
struct ExtraDataList;

// Intrusive smart pointer: only the raw pointer is read here.  // src: PDB 1.10.155
template <class T>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BaseExtraList
{
    char pad0[1];
};


// The extra data list of one stack, with its own read/write lock.  // src: PDB 1.10.155
struct ExtraDataList
{
    char pad0[8];
    BaseExtraList extraData;                              // offset 0x08
    char pad1[0x20 - 8 - sizeof(BaseExtraList)];
    BSReadWriteLock extraRWLock;                              // offset 0x20
};

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);   // BSReadWriteLock::LockForRead
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);   // BSReadWriteLock::UnlockRead
extern "C" bool BaseExtraList_HasExtra(BaseExtraList* extraData, unsigned char type);  // BaseExtraList::HasExtra

// Holds the list lock for as long as it lives.
struct ReadGuard
{
    BSReadWriteLock* pLock;
    explicit ReadGuard(BSReadWriteLock* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadGuard() { if (pLock != nullptr) BSReadWriteLock_UnlockRead(pLock); }
};

// Finds one kind of extra data among a stack's extras.  // src: PDB 1.10.155
struct FindExtraFunctor
{
    unsigned char cExtra;                                 // offset 0x00
    bool bFound;                                          // offset 0x01
};

// src: PDB 1.10.155
struct BGSInventoryItem
{
    struct Stack
    {
        char pad0[0x10];
        BSTSmartPointer<Stack> spNextStack;               // offset 0x10
        BSTSmartPointer<ExtraDataList> spExtra;           // offset 0x18
    };

    TESBoundObject* pObject;                              // offset 0x00
    BSTSmartPointer<Stack> spStackData;                   // offset 0x08

    template <class Functor>
    BSContainer::ForEachResult ForEachExtraList(Functor& arFunctor) const;
};

// Visits the extras of every stack under a read lock and stops as soon as the functor's extra kind is present.
// src: PC_PDB_2019 0x1401a9420
template <class Functor>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList(Functor& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    Stack* pstack = spStackData.pPtr;
    do
    {
        if (pstack == nullptr)
            break;

        ExtraDataList* pExtra = pstack->spExtra.pPtr;
        result = BSContainer::Continue;

        unsigned char cExtra = arFunctor.cExtra;
        bool bHasExtra;
        {
            ReadGuard guard(&pExtra->extraRWLock);
            bHasExtra = BaseExtraList_HasExtra(&pExtra->extraData, cExtra);
        }

        if (bHasExtra)
        {
            arFunctor.bFound = true;
            result = BSContainer::Stop;
        }

        pstack = pstack->spNextStack.pPtr;
    } while (result == BSContainer::Continue);

    return result;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindExtraFunctor>(FindExtraFunctor&) const;
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindExtraFunctor

// @f4 0x1401a94c0  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_GetItemOwnershipFunctor {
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


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetOwner  // src: modding community (Buffout 4 PDB)
    TESForm* ExtraDataList_GetOwner();
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* spNextStack;      // src: reasoned (+0x10)
        ExtraDataList* spExtra;  // src: reasoned (+0x18)
        int32_t uiCount;         // src: reasoned (+0x20)
        uint16_t usFlags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* pObject;
    Stack* spStackData;
};

// Finds the owner of the first owned stack of an item.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct GetItemOwnershipFunctor {
    BSContainer::ForEachResult operator()(ExtraDataList* extra)
    {
        owner = extra->ExtraDataList_GetOwner();
        return owner == 0 ? BSContainer::Continue : BSContainer::Stop;
    }

    TESForm* owner;
};

// Calls the functor on the extra data of each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GetItemOwnershipFunctor>(GetItemOwnershipFunctor& functor)
{
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (Stack* pstack = spStackData; eresult == BSContainer::Continue && pstack; pstack = pstack->spNextStack) {
        eresult = functor(pstack->spExtra);
    }
    return eresult;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_GetItemOwnershipFunctor

// @f4 0x1401a9670  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_efad530c {
class TESBoundObject;
class ExtraDataList;

namespace BGSInventoryItemUtils
{
    int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& arExtra);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        volatile long refCount;     // 0x00
        uint32_t pad04;
        uint64_t pad08;
        Stack* spNext;              // 0x10
        ExtraDataList* spExtra;     // 0x18
        uint32_t uiCount;           // 0x20
    };
    struct Functor
    {
        const BGSInventoryItem& __this;
        const bool& abScale;
        int& ivalue;
    };

    int ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: PC_PDB_2019 0x1401a9670
int BGSInventoryItem::ForEachStack(const Functor& arFunctor) const
{
    Stack* pstack = spStackData;
    bool done = false;
    while (!done)
    {
        if (!pstack) done = true;
        else
        {
            TESBoundObject* obj = arFunctor.__this.pObject;
            int value = BGSInventoryItemUtils::GetInventoryValue(obj, *pstack->spExtra);
            if (arFunctor.abScale)
                value *= pstack->uiCount;
            arFunctor.ivalue += value;
            pstack = pstack->spNext;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_efad530c

// @f4 0x1401a97b0  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_GetStealValueFunctor {
// addr: 0x1401a97b0
// src: reasoned

void* ExtraDataList_GetOwner(void* handle);

struct Stack
{
    char pad00[0x10];
    Stack* spNextStack;       // 0x10
    void* spExtra;               // 0x18
    uint32_t uiCount;            // 0x20
};

class TESForm;
struct GetStealValueFunctor
{
    uint8_t bDefaultStolen;                // 0x00
    char pad01[7];
    TESForm* pOwner;               // 0x08
    uint32_t iItemValue;        // 0x10
    int32_t iAmountCounter;          // 0x14
    uint32_t iTotal;             // 0x18
};

struct BGSInventoryItem
{
    char pad00[8];
    Stack* spStackData;       // 0x08

    int BGSInventoryItem_ForEachStack_GetStealValueFunctor(GetStealValueFunctor* totals);
};

int BGSInventoryItem::BGSInventoryItem_ForEachStack_GetStealValueFunctor(GetStealValueFunctor* arFunctor)
{
    int eresult = 1;
    Stack* pstack = spStackData;
    while (eresult == 1 && pstack)
    {
        void* owner = ExtraDataList_GetOwner(pstack->spExtra);
        uint8_t allowAny = (owner == 0 && arFunctor->bDefaultStolen != 0);
        int matchTarget = (owner != 0 && owner == arFunctor->pOwner);
        if (allowAny | static_cast<uint8_t>(matchTarget))
            arFunctor->iTotal += pstack->uiCount * arFunctor->iItemValue;

        arFunctor->iAmountCounter -= pstack->uiCount;
        pstack = pstack->spNextStack;
        eresult = arFunctor->iAmountCounter > 0;
    }
    return eresult;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetStealValueFunctor

// @f4 0x1401a9830  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_GetValueFunctor {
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


// A form.  src: RTTI

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* ExtraDataList_GetInstanceData();
};

// src: RTTI
class TESValueForm {
public:
    // TESValueForm::GetFormValue  // src: modding community (Buffout 4 PDB)
    static int32_t GetFormValue(TESForm* form, TBO_InstanceData* instance);
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack {
        uint8_t pad00[0x10];
        Stack* spNextStack;      // src: reasoned (+0x10)
        ExtraDataList* spExtra;  // src: reasoned (+0x18)
        int32_t uiCount;         // src: reasoned (+0x20)
        uint16_t usFlags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* pObject;
    Stack* spStackData;
};

namespace {
// Adds up the value of all stacks of an item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetValueFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        int32_t count = stack.uiCount;
        value += TESValueForm::GetFormValue(object, stack.spExtra->ExtraDataList_GetInstanceData()) * count;
        return BSContainer::Continue;
    }

    TESForm* object;
    int32_t value;  // src: reasoned (+0x8)
};
}

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<GetValueFunctor>(GetValueFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (Stack* pstack = spStackData; result == BSContainer::Continue && pstack; pstack = pstack->spNextStack) {
        result = functor(*pstack);
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetValueFunctor

// @f4 0x1401a9890  shared/misc/BGSInventoryItem.h:256
namespace ns_BGSInventoryItem_ForEachStack_GetWeightFunctor {
struct TESForm;

// Item data of one list entry; resolves the form it stands for.
struct ExtraDataList {
    TESForm* ExtraDataList_GetInstanceData();
};

// Per-form value lookup used by the accumulator.
struct TESBoundObject {
    float TESWeightForm_GetFormWeight(TESForm* form);
};

// One entry of the singly linked list.
struct Stack {
    uint64_t unk00;
    uint64_t unk08;
    Stack* spNextStack;
    ExtraDataList* spExtra;
    uint32_t uiCount;
};

// Running total: the value source and the sum of value * count.
struct GetWeightFunctor {
    TESBoundObject* pObject;
    float fWeight;
};

struct BGSInventoryItem {
    uint64_t pObject;
    Stack* spStackData;

    int BGSInventoryItem_ForEachStack_GetWeightFunctor(GetWeightFunctor* sum);
};

// Adds value(form) * count of every entry to the running total; always asks to continue (1).
int BGSInventoryItem::BGSInventoryItem_ForEachStack_GetWeightFunctor(GetWeightFunctor* arFunctor)
{
    Stack* pstack = spStackData;
    bool done = false;
    while (!done) {
        if (!pstack) {
            done = true;
        } else {
            uint32_t count = pstack->uiCount;
            TESForm* form = pstack->spExtra->ExtraDataList_GetInstanceData();
            arFunctor->fWeight += arFunctor->pObject->TESWeightForm_GetFormWeight(form) * static_cast<float>(count);
            pstack = pstack->spNextStack;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetWeightFunctor

// @f4 0x1401a9940  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSInventoryItemEvent_Event_ArrayEqualFunctor {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTEventSink<BGSInventoryItemEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryItemEvent_Event* a, const BSTEventSinkBGSInventoryItemEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSInventoryItemEvent_Event_ArrayEqualFunctor(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& arArray, BSTEventSinkBGSInventoryItemEvent_Event*& arValue, BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSInventoryItemEvent_Event_ArrayEqualFunctor

// @f4 0x1401a99a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSInventoryItemEvent_Event {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSInventoryItemEvent_Event(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& arArray, BSTEventSinkBGSInventoryItemEvent_Event*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSInventoryItemEvent_Event

// @f4 0x1401a9a00  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESBoundObject {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESBoundObject; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESBoundObject(Reader* reader, TESBoundObject** arpForm)
{
    uint32_t iformID = 0;
    bool bresult = BGSLoadGameBuffer_LoadFormID(reader, &iformID);
    *arpForm = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(iformID));
    return bresult;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESBoundObject

// @f4 0x1401a9a90  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSInventoryItemEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSInventoryItemEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSInventoryItemEvent

// @f4 0x1401a9ad0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct BSTEventSource_BGSInventoryItemEvent_Event {
    EventLockState mLock;
    EventSinkList pSinksA;
    EventSinkList pPendingRegistersA;
    EventSinkList pPendingUnregistersA;
    int8_t cNotifying;

    void Initialize()
    {
        mLock.Reset();
        pSinksA.Initialize();
        pPendingRegistersA.Initialize();
        pPendingUnregistersA.Initialize();
        cNotifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
BSTEventSource_BGSInventoryItemEvent_Event* BSTEventSource_BGSInventoryItemEvent_Event_ctor(BSTEventSource_BGSInventoryItemEvent_Event* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401a9da0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSInventoryItemEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::BSTArray_dtor_BGSInventoryItemEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSInventoryItemEvent

// @f4 0x1401a9e00
namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_dtor {
struct BGSInventoryItemEvent_EventSink;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BGSInventoryItemEvent_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};


// BSTEventSource<BGSInventoryItemEvent::Event>
struct BSTEventSource_BGSInventoryItemEvent_Event {
    BSSpinLock mLock;
    BGSInventoryItemEvent_EventSinkPtrArray pSinksA;
    BGSInventoryItemEvent_EventSinkPtrArray pPendingRegistersA;
    BGSInventoryItemEvent_EventSinkPtrArray pPendingUnregistersA;
    bool cNotifying;

    void BSTEventSource_BGSInventoryItemEvent_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BSTEventSource_BGSInventoryItemEvent_Event::BSTEventSource_BGSInventoryItemEvent_Event_dtor()
{
    pPendingUnregistersA.Destroy();
    pPendingRegistersA.Destroy();
    pSinksA.Destroy();
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_dtor

// @f4 0x1401a9f30  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSInventoryItem {
// A reference-counted object; slot 0 is its deleting destructor.
struct Stack {
    virtual ~Stack();
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct BSTSmartPointer_BGSInventoryItem_Stack {
    Stack* pPtr;

    BSTSmartPointer_BGSInventoryItem_Stack* BSTSmartPointer_operator_assign_BGSInventoryItem(const BSTSmartPointer_BGSInventoryItem_Stack& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
BSTSmartPointer_BGSInventoryItem_Stack* BSTSmartPointer_BGSInventoryItem_Stack::BSTSmartPointer_operator_assign_BGSInventoryItem(const BSTSmartPointer_BGSInventoryItem_Stack& aRhs)
{
    Stack* newObject = aRhs.pPtr;
    Stack* ptmp = pPtr;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        pPtr = newObject;
        if (ptmp != NULL && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
        {
            delete ptmp;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSInventoryItem

// @f4 0x1401a9f70  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_BGSInventoryItem_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BGSInventoryItem_2(RefObject* other)
{
    RefObject* ptmp = pPtr;
    if (other != ptmp) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        pPtr = other;
        if (ptmp && _InterlockedDecrement(&ptmp->refCount) == 0)
            delete ptmp;
    }
    return this;
}

// @f4 0x1401aa170  shared/misc/BGSInventoryItem.cpp:1180
namespace ns_GetItemOwnershipFunctor_operator_call {
struct GetItemOwnershipFunctor { TESForm* pOwnershipForm; };   // the members used here

struct GetItemOwnershipFunctor_operator_call_Key;
void* ExtraDataList_GetOwner(GetItemOwnershipFunctor_operator_call_Key* key);

// Reasoned: looks the key up into the result; returns whether nothing was found.
int32_t GetItemOwnershipFunctor_operator_call(GetItemOwnershipFunctor* result, GetItemOwnershipFunctor_operator_call_Key* arExtra)
{
    void* found = ExtraDataList_GetOwner(arExtra);
    result->pOwnershipForm = reinterpret_cast<TESForm*>(found);
    return found == NULL;
}
}   // namespace ns_GetItemOwnershipFunctor_operator_call

// @f4 0x1401aa1a0  shared/misc/BGSInventoryItem.cpp:1210
namespace ns_GetStealValueFunctor_operator_call {
// Visitor over item stacks: counts the stack toward the total when its owner is the wanted one (or, when allowed, it
// has no owner), and keeps going while items remain to be consumed.

void* ExtraDataList_GetOwner(void* a_extra);  // the stack's owner

struct BGSInventoryItem_Stack
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t spNextStack;  // 10
	void* spExtra;     // 18
	int32_t uiCount;   // 20
};

struct GetStealValueFunctor
{
	uint32_t GetStealValueFunctor_operator_call(BGSInventoryItem_Stack* a_stack);  // 1: continue, 0: stop

	bool bDefaultStolen;     // 00
	void* pOwner;           // 08
	int32_t iItemValue;     // 10
	int32_t iAmountCounter;     // 14
	int32_t iTotal;         // 18
};

uint32_t GetStealValueFunctor::GetStealValueFunctor_operator_call(BGSInventoryItem_Stack* arStack)
{
	void* pextraOwner = ExtraDataList_GetOwner(arStack->spExtra);
	bool match = !pextraOwner && bDefaultStolen;
	match |= pextraOwner && pextraOwner == pOwner;
	if (match)
		iTotal += arStack->uiCount * iItemValue;
	iAmountCounter -= arStack->uiCount;
	return iAmountCounter > 0 ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace ns_GetStealValueFunctor_operator_call

// @f4 0x1401aa210  shared/misc/BGSInventoryItem.cpp:239
namespace ns_GetValueFunctor_operator_call {
struct BGSInventoryItem_Stack;
struct Object;

struct BGSInventoryItem_Stack
{
	char pad00[0x18];
	unsigned __int64 spExtra;
	unsigned int uiCount;
};

struct Object
{
	unsigned __int64 pObject;
	unsigned int iValue;
};

unsigned __int64 ExtraDataList_GetInstanceData(unsigned __int64);
unsigned int TESValueForm_GetFormValue(unsigned __int64, unsigned __int64);

unsigned int GetValueFunctor_operator_call(Object* apThis, BGSInventoryItem_Stack* arStack)
{
	unsigned int u202 = arStack->uiCount;
	unsigned __int64 u182 = ExtraDataList_GetInstanceData(arStack->spExtra);
	unsigned __int64 v1 = u182;
	unsigned int formValue = TESValueForm_GetFormValue(apThis->pObject, v1);
	apThis->iValue = apThis->iValue + ((unsigned int)formValue * u202);
	return BSContainer::Continue;
}
}   // namespace ns_GetValueFunctor_operator_call

// @f4 0x1401aa250  shared/misc/BGSInventoryItem.cpp:210
namespace ns_GetWeightFunctor_operator_call {
// The source object.  src: reasoned name
struct BGSInventoryItem_Stack
{
    char pad000[0x18];
    void* spExtra;   // 0x18
    unsigned int uiCount;   // 0x20
};

// The owner.  src: reasoned name
struct Self
{
    void* pObject;   // 0x00
    float fWeight;   // 0x08
};

// Resolves the source.  src: reasoned name
extern "C" void* ExtraDataList_GetInstanceData(void* a1);

// Samples the value.  src: reasoned name
extern "C" float TESWeightForm_GetFormWeight(void* a1, void* a2);

// Accumulates the sampled value.
// src: reasoned name
int GetWeightFunctor_operator_call(Self* self, BGSInventoryItem_Stack* arStack)
{
    unsigned int n = arStack->uiCount;
    float v = TESWeightForm_GetFormWeight(self->pObject, ExtraDataList_GetInstanceData(arStack->spExtra));
    float fn = (float)n;
    float acc = v * fn;
    self->fWeight += acc;
    return BSContainer::Continue;
}
}   // namespace ns_GetWeightFunctor_operator_call

// @f4 0x1401aa2c0
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// BGSInventoryItem::Stack::~Stack  // src: PDB 1.10.155
void BGSInventoryItem_Stack_dtor(void* stack);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* cbuffer, void* memory, bool aligned);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);

// BGSInventoryItem::Stack::`scalar deleting destructor'  // src: PDB 1.10.155
void* BGSInventoryItem_Stack_scalar_deleting_dtor(void* thisPtr, unsigned int flags)
{
    BGSInventoryItem_Stack_dtor(thisPtr);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}

// @f4 0x1401aa330  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BGSInventoryItemEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BGSInventoryItemEvent(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BGSInventoryItemEvent

// @f4 0x1401aa390  bscore/BSTArray.inl:602
namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Add {
// The scrap-backed allocator of the array.  src: reasoned name
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pScrapHeap;        // 0x00
    void* pBuffer;        // 0x08
    uint32_t uiAllocSize; // 0x10
};

// The array: scrap allocator followed by the element count.  src: reasoned name
struct PointerArray
{
    BSScrapArrayAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// src: reasoned name — appends a pointer to the array.
uint32_t BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Add(PointerArray* self, void** amValue)
{
    uint32_t capacity = self->m_kAllocator.uiAllocSize;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&self->m_kAllocator);

    uint32_t iindex = self->m_kBase.AddUninitialized(functor, capacity, sizeof(void*));

    void** ploc = (void**)((uint8_t*)self->m_kAllocator.pBuffer + (size_t)iindex * sizeof(void*));
    if (ploc)
        *ploc = *amValue;

    return iindex;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Add

// @f4 0x1401aa3f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSInventoryItemEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSInventoryItemEvent

// @f4 0x1401aa430  bscore/BSTArray.inl:731
namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_AddUninitialized {
struct BGSEquipSlot;  // BGSEquipSlot
class ScrapHeap;

// BSTArray<BGSEquipSlot*, BSScrapArrayAllocator>
struct BGSEquipSlotPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSEquipSlotPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSEquipSlot*));
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1401aa470  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSInventoryItemEvent

// @f4 0x1401aa4a0  shared/misc/BGSInventoryItem.cpp:1017
namespace ns_IsFavoriteFunctor_CompareData {
extern bool ExtraDataList_IsFavorite(const void *extraData);
// src: RTTI for the functor, reasoned inventory-stack favorite test.
class IsFavoriteFunctor {
public:
  virtual bool operator()(const void *stack);
  uint32_t uiTargetStack;
};
bool IsFavoriteFunctor::operator()(const void *stack) {
  if (uiTargetStack-- == 0) {
    return ExtraDataList_IsFavorite(*reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(stack) + 0x18));
  }
  return false;
}
}   // namespace ns_IsFavoriteFunctor_CompareData

// @f4 0x1401aa4c0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BGSInventoryItemEvent {
void BSTArray_DestructItems_BGSInventoryItemEvent()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSInventoryItemEvent

// @f4 0x1401aa4d0  shared/misc/BGSInventoryItem.h:117
// An object with a 16-bit set of flags at +0x24.
struct FlagHolder_1401aa4d0
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* spNextStack;             // 10
	void* spExtra;             // 18
	int unk20;               // 20
	unsigned short usFlags;  // 24

	unsigned short BGSInventoryItem_Stack_GetFlags(unsigned short ausFlags) const;
};

// The flags that are also set in ausFlags.
unsigned short FlagHolder_1401aa4d0::BGSInventoryItem_Stack_GetFlags(unsigned short ausFlags) const
{
	return usFlags & ausFlags;
}

// @f4 0x1401aa4e0  shared/misc/BGSInventoryEquipSlots.h:53
extern "C" uint32_t BGSInventoryEquipSlots_GetSlotCount(BGSInventoryEquipSlots* self)
{
    uint32_t uislotsCopy = self->uiSlots;
    uint32_t uicount = 0;

    if (uislotsCopy != 0)
    {
        do {
            uislotsCopy &= (uislotsCopy - 1);
            uicount++;
        } while (uislotsCopy != 0);
    }

    return uicount;
}

// @f4 0x1401aa500  shared/misc/BGSInventoryItem.h:246
struct BGSInventoryItem_HasMultipleStacks_Data
{
    uint8_t unk00[0x10];
    void*   spNextStack; // 0x10
};

// Reasoned: whether the data at 0x08 holds an object.
struct BGSInventoryItem_HasMultipleStacks_Owner
{
    bool BGSInventoryItem_HasMultipleStacks() const;

    uint64_t            unk00;
    BGSInventoryItem_HasMultipleStacks_Data* spStackData; // 0x08
};

bool BGSInventoryItem_HasMultipleStacks_Owner::BGSInventoryItem_HasMultipleStacks() const
{
    return spStackData->spNextStack != NULL;
}

// @f4 0x1401aa510  shared/misc/BGSInventoryItem.h:134
namespace ns_BGSInventoryItem_Stack_InsertStack {
struct Stack;

struct BSTSmartPointer_BGSInventoryItem_Stack
{
    Stack* pPtr;

    void Set(Stack* replacement);
};

struct Stack
{
    virtual ~Stack();

    long uiRefCount;
    BSTSmartPointer_BGSInventoryItem_Stack spNextStack;

    void BGSInventoryItem_Stack_InsertStack(Stack* stack);
};

inline void BSTSmartPointer_BGSInventoryItem_Stack::Set(Stack* replacement)
{
    Stack* previous = pPtr;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->uiRefCount);
        pPtr = replacement;
        if (previous && _InterlockedDecrement(&previous->uiRefCount) == 0)
            delete previous;
    }
}

void Stack::BGSInventoryItem_Stack_InsertStack(Stack* apNewStack)
{
    if (apNewStack)
    {
        apNewStack->spNextStack.Set(spNextStack.pPtr);
        spNextStack.Set(apNewStack);
    }
}
}   // namespace ns_BGSInventoryItem_Stack_InsertStack

// @f4 0x1401aa5f0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_BGSInventoryItemEvent

// @f4 0x1401aa620  bscore/bstevent.h:207
namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401aa620Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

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
        Unknown1401aa620Functor functor;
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

class UnknownEvent1401aa620;
class BSTEventSource_BGSInventoryItemEvent_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401aa620 {
public:
    virtual ~UnknownSink1401aa620();
    virtual int ProcessEvent(const UnknownEvent1401aa620* event, BSTEventSource_BGSInventoryItemEvent_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_BGSInventoryItemEvent_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink1401aa620*> pSinksA;
    BSTArray<UnknownSink1401aa620*> pPendingRegistersA;
    BSTArray<UnknownSink1401aa620*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_BGSInventoryItemEvent_Event_Notify(const UnknownEvent1401aa620* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_BGSInventoryItemEvent_Event::BSTEventSource_BGSInventoryItemEvent_Event_Notify(const UnknownEvent1401aa620* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_Notify

// @f4 0x1401aaa20  bscore/bstevent.h:131
namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_BGSInventoryItemEvent_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink(BSTEventSource_BGSInventoryItemEvent_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink

// @f4 0x1401aabf0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BGSInventoryItemEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::BSTArray_RemoveFast_BGSInventoryItemEvent(uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t remaining = size - aiIndex - aiHowMany;
    uint32_t moveCount = remaining < aiHowMany ? remaining : aiHowMany;
    MoveItems(data, aiIndex, size - moveCount, moveCount, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BGSInventoryItemEvent

// @f4 0x1401aacc0  bscore/bstevent.h:166
namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink {
extern "C" {
// src: reasoned
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
// src: reasoned
void BSTArray_RemoveFast_BGSInventoryItemEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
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
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    void BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BGSInventoryItemEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink

// @f4 0x1401aae60  shared/misc/BGSInventoryItem.cpp:592
namespace ns_MatchEquippedAndFavoriteDataFunctor_WriteDataImpl {
int ExtraDataList_SetFavorite(__int64, int);
unsigned char ExtraDataList_IsFavorite(__int64);
unsigned char ExtraDataList_GetQuickkeyIndex(__int64);

static __forceinline void Help_1(__int64& v1027, __int64& v1005, __int64& v1028, __int64& v1004, __int64& v1029, unsigned char& v1034)
{
    v1027 = (__int64)(*(__int64*)((char*)(v1005) + 16));
    v1028 = (__int64)(*(__int64*)((char*)(v1004) + 24));
    v1029 = (__int64)(*(__int64*)((char*)(v1027) + 24));
    v1034 = (unsigned char)ExtraDataList_GetQuickkeyIndex((__int64)(v1029));
}
static __forceinline void Help_2(__int64& a2, unsigned int& v1007, __int64& v1008, __int64& a0)
{
    *(unsigned short*)((char*)((__int64)(a2)) + 36) = (unsigned short)((unsigned short)(v1007));
    v1008 = (__int64)(((*(__int64*)((char*)((__int64)(a0)) + 16))));
}

static __forceinline void Help_3(unsigned int& v1009, __int64& v1008, unsigned short& v1010, unsigned short& v1011, unsigned int& v1007, __int64& a2)
{
    v1009 = (unsigned int)(*(unsigned short*)((char*)(v1008) + 36));
    v1010 = (unsigned short)((unsigned short)(v1009) & (unsigned short)7);
    v1011 = (unsigned short)((unsigned short)(v1007) | v1010);
    *(unsigned short*)((char*)((__int64)(a2)) + 36) = (unsigned short)(v1011);
}

void MatchEquippedAndFavoriteDataFunctor_WriteDataImpl(__int64 self, __int64 a1, __int64 arStack)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;

    __int64 v1008;
    unsigned int v1009;
    unsigned short v1010;
    unsigned short v1011;
    __int64 v1012;

    unsigned char favorite;
    __int64 v1027;
    __int64 v1028;

    unsigned char v1034;
    __int64 v1043;
    unsigned int v1044;
    unsigned char t1;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(self)) + 16));
    v1004 = (__int64)((__int64)(arStack));
    t1 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1003) + 36) & (unsigned char)7);
    v1005 = (__int64)((__int64)(self));
    if (t1 != (unsigned char)0) {
        unsigned int v1007;
        v1006 = (unsigned int)(*(unsigned short*)((char*)((__int64)(arStack)) + 36));
        v1007 = (unsigned int)(v1006 & (unsigned int)(-8));
        Help_2(arStack, v1007, v1008, self);
        {
            unsigned int& v1009_in1 = v1009;
            __int64& v1008_in1 = v1008;
            unsigned short& v1010_in1 = v1010;
            unsigned short& v1011_in1 = v1011;
            unsigned int& v1007_in1 = v1007;
            __int64& a2_in1 = arStack;
            v1009_in1 = (unsigned int)(*(unsigned short*)((char*)(v1008_in1) + 36));
            v1010_in1 = (unsigned short)((unsigned short)(v1009_in1) & (unsigned short)7);
            v1011_in1 = (unsigned short)((unsigned short)(v1007_in1) | v1010_in1);
            *(unsigned short*)((char*)((__int64)(a2_in1)) + 36) = (unsigned short)(v1011_in1);
        }
    }
    v1012 = (__int64)(*(__int64*)((signed char*)((__int64)(self)) + 16));
    __int64 v1013;
    v1013 = (__int64)(*(__int64*)((char*)(v1012) + 24));
    favorite = (unsigned char)ExtraDataList_IsFavorite((__int64)(v1013));
    __int64 v1029;
    if (favorite != (unsigned char)0) {
        Help_1(v1027, v1005, v1028, v1004, v1029, v1034);
        v1043 = (__int64)(v1028);
        v1044 = (unsigned int)(v1034);
        ExtraDataList_SetFavorite((__int64)(v1043), (int)((int)(v1044)));
    }
    return;
}
}   // namespace ns_MatchEquippedAndFavoriteDataFunctor_WriteDataImpl

// @f4 0x1401aaee0  shared/misc/BGSInventoryItem.cpp:1081
namespace ns_RemoveFavoriteFunctor_WriteDataImpl {
class ExtraDataList;

extern bool RemoveFavoriteExtraData(ExtraDataList* data);

struct BGSInventoryItem_Stack
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 spNextStack;
    ExtraDataList* spExtra;
};

// src: reasoned - removes favorite extra data from the record's data list.
bool RemoveFavoriteFromRecord(const void*, const void*, const BGSInventoryItem_Stack* arStack)
{
    return RemoveFavoriteExtraData(arStack->spExtra);
}
}   // namespace ns_RemoveFavoriteFunctor_WriteDataImpl

// @f4 0x1401aaef0  shared/misc/BGSInventoryItem.cpp:1556
namespace ns_SetEnchantmentFunctor_WriteDataImpl {
struct SetEnchantmentFunctor;
struct Arg2;

struct SetEnchantmentFunctor
{
	char pad00[0x10];
	unsigned __int64 pEnch;
	unsigned short usCharge;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 spExtra;
};

void ExtraDataList_SetEnchantmentData(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void SetEnchantmentFunctor_WriteDataImpl(SetEnchantmentFunctor* apThis, void*, Arg2* arStack)
{
	ExtraDataList_SetEnchantmentData(arStack->spExtra, apThis->pEnch, apThis->usCharge, 0);
}
}   // namespace ns_SetEnchantmentFunctor_WriteDataImpl

// @f4 0x1401aaf10  shared/misc/BGSInventoryItem.cpp:1044
namespace ns_SetFavoriteFunctor_WriteDataImpl {
struct SetFavoriteFunctor;
struct Arg2;

struct SetFavoriteFunctor
{
	char pad00[0x10];
	unsigned char cIndex;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 spExtra;
};

void ExtraDataList_SetFavorite(unsigned __int64, unsigned int);

void SetFavoriteFunctor_WriteDataImpl(SetFavoriteFunctor* apThis, void*, Arg2* arStack)
{
	ExtraDataList_SetFavorite(arStack->spExtra, apThis->cIndex);
}
}   // namespace ns_SetFavoriteFunctor_WriteDataImpl

// @f4 0x1401aaf20  shared/misc/BGSInventoryItem.cpp:1529
namespace ns_SetPoisonFunctor_WriteDataImpl {
class ExtraDataList;
class TESBoundObject;
struct BGSInventoryItem_Stack
{
    virtual ~BGSInventoryItem_Stack();
    uint32_t uiRefCount;
    BGSInventoryItem_Stack* spNextStack;
    ExtraDataList* spExtra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, BGSInventoryItem_Stack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

class AlchemyItem;
extern void ExtraDataList_SetPoison(ExtraDataList* extra, AlchemyItem* poison, uint32_t count);

class SetPoisonFunctor : public StackDataWriteFunctor
{
public:
    void SetPoisonFunctor_WriteDataImpl(TESBoundObject&, BGSInventoryItem_Stack& stack);
private:
    AlchemyItem* pPoison;
    uint32_t uiUses;
};

void SetPoisonFunctor::SetPoisonFunctor_WriteDataImpl(TESBoundObject&, BGSInventoryItem_Stack& arStack)
{
    ExtraDataList_SetPoison(arStack.spExtra, pPoison, uiUses);
}
}   // namespace ns_SetPoisonFunctor_WriteDataImpl

// @f4 0x1401aaf40  bscore/BSTArray.inl:286
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401aaf40 {
    void* pBuffer;       // +0x00
    void* unk08;       // +0x08
    uint32_t iSize;      // +0x10
};

void* BSTArray_begin_BGSInventoryItemEvent(Owner_1401aaf40* self, void** dst)
{
    if (self->iSize == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->pBuffer;
    return dst;
}

// @f4 0x1401aaf90  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_BGSInventoryItemEvent(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x1401aafc0  VC/limits:738
// Returns -1 (all bits set).
int std_numeric_limits_unsigned_int_max() { return -1; }

// @f4 0x1429aef40  shared/misc/BGSInventoryItem.cpp:43
namespace ns_init_BGSInventoryItem_InventoryCS {
extern unsigned char BGSInventoryItem_InventoryCS[];
extern unsigned char atexit_BGSInventoryItem_InventoryCS[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_atonexit(void (*)());

void init_BGSInventoryItem_InventoryCS()
{
    InitializeCriticalSection(&BGSInventoryItem_InventoryCS);
    atexit_atonexit((void (*)())&atexit_BGSInventoryItem_InventoryCS);
}
}   // namespace ns_init_BGSInventoryItem_InventoryCS

// @f4 0x1429aefb0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSInventoryItem {
extern float DEG_1_BGSInventoryItem;
extern float DEG_15_BGSInventoryItem;

// Derives one global setting from another at startup.
void init_DEG_15_BGSInventoryItem()
{
    DEG_15_BGSInventoryItem = DEG_1_BGSInventoryItem * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSInventoryItem

// @f4 0x1429aefd0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSInventoryItem;
extern float DEG_1_BGSInventoryItem;

void init_DEG_1_BGSInventoryItem()
{
    DEG_1_BGSInventoryItem = DEG_TO_RAD_BGSInventoryItem;
}

// @f4 0x1429aeff0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSInventoryItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSInventoryItem, 0);
}

// @f4 0x1429af000  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSInventoryItem {
extern float fHk2BSScaleSC_BGSInventoryItem;
extern float fBS2HkScaleSC_BGSInventoryItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSInventoryItem()
{
    fBS2HkScaleSC_BGSInventoryItem = 1.0f / fHk2BSScaleSC_BGSInventoryItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSInventoryItem

// @f4 0x1429af020  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInventoryItem {
extern float DEG_15_BGSInventoryItem;
extern float fMaxAngleToConsiderForwardC_BGSInventoryItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInventoryItem()
{
    fMaxAngleToConsiderForwardC_BGSInventoryItem = DEG_15_BGSInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInventoryItem

// @f4 0x1429af040  bspathfinding/MovementDefines.h:205
extern float DEG_1_BGSInventoryItem;
extern float fSmallAngleS_BGSInventoryItem;

void init_Movement_Constants_fSmallAngleS_BGSInventoryItem()
{
    fSmallAngleS_BGSInventoryItem = DEG_1_BGSInventoryItem;
}

// @f4 0x1429af060  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInventoryItem {
extern float DEG_1_BGSInventoryItem;
extern float fSmallAngleSpeedS_BGSInventoryItem;

void init_Movement_Constants_fSmallAngleSpeedS_BGSInventoryItem()
{
    fSmallAngleSpeedS_BGSInventoryItem = DEG_1_BGSInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInventoryItem

// @f4 0x1429af080  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSInventoryItem {
extern "C" float fBS2HkScaleSC_BGSInventoryItem;
extern "C" float vBS2HkScaleSC_BGSInventoryItem;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSInventoryItem;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSInventoryItem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSInventoryItem()
{
    float v = fBS2HkScaleSC_BGSInventoryItem;
    vBS2HkScaleSC_BGSInventoryItem = v;
    vBS2HkScaleSC_m128_f32_1_BGSInventoryItem = v;
    vBS2HkScaleSC_m128_f32_2_BGSInventoryItem = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSInventoryItem

// @f4 0x1429af0b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSInventoryItem {
extern "C" float fHk2BSScaleSC_BGSInventoryItem;
extern "C" float vHk2BSScaleSC_BGSInventoryItem;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSInventoryItem;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSInventoryItem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSInventoryItem()
{
    float v = fHk2BSScaleSC_BGSInventoryItem;
    vHk2BSScaleSC_BGSInventoryItem = v;
    vHk2BSScaleSC_m128_f32_1_BGSInventoryItem = v;
    vHk2BSScaleSC_m128_f32_2_BGSInventoryItem = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSInventoryItem

// @f4 0x142b595c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryItem {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSInventoryItem

// @f4 0x142b59620
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BGSInventoryItem_InventoryCS;

void atexit_BGSInventoryItem_InventoryCS()
{
    DeleteCriticalSection(&BGSInventoryItem_InventoryCS);
}

// @f4 0x142b59670
namespace ns_atexit_BGSInventoryItemEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_BGSInventoryItemEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_BGSInventoryItem;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_BGSInventoryItem;
extern ElementArray evtSource_pSinksA_pBuffer_BGSInventoryItem;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_BGSInventoryItemEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_BGSInventoryItemEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_BGSInventoryItem);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_BGSInventoryItem);
    DestroyArray(&evtSource_pSinksA_pBuffer_BGSInventoryItem);
}
}   // namespace ns_atexit_BGSInventoryItemEvent_anonymous_namespace_QEventSource_evtSource
