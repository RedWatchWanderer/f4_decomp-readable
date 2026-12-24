// Functions of shared/misc/BGSInventoryItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x1401a5530
namespace ns_BGSInventoryItem_lambda_3763db3e_ctor {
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
}   // namespace ns_BGSInventoryItem_lambda_3763db3e_ctor

// @f4 0x1401a5550
namespace ns_BGSInventoryItem_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSInventoryItem_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSInventoryItem_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSInventoryItem_lambda_3763db3e_operator_call

// @f4 0x1401a5590
namespace ns_BGSInventoryItem_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSInventoryItem_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSInventoryItem_lambda_3917b636_ctor

// @f4 0x1401a55a0
namespace ns_BGSInventoryItem_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryItem_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_lambda_3917b636_operator_call

// @f4 0x1401a55f0
namespace ns_BGSInventoryItem_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSInventoryItem_lambda_4b841932_operator_call

// @f4 0x1401a5640
namespace ns_BGSInventoryItem_Stack_ctor_ExtraDataList {
struct InventoryExtraData {
  long references;
};
struct BSIntrusiveRefCounted {
  BSIntrusiveRefCounted() : references(0) {}
  uint32_t references;
};
class BGSInventoryItem {
public:
  class Stack : public BSIntrusiveRefCounted {
  public:
    Stack(InventoryExtraData *extra, uint32_t count, uint16_t flags);
    virtual ~Stack();
    void *next;
    InventoryExtraData *extra;
    uint32_t count;
    uint16_t flags;
  };
};

// src: RTTI and modding community BGSInventoryItem::Stack; construction retaining its extra data.
BGSInventoryItem::Stack::Stack(InventoryExtraData *extra, uint32_t count,
                                uint16_t flags)
    : BSIntrusiveRefCounted(), next(0), extra(extra) {
  if (extra)
    _InterlockedIncrement(&extra->references);
  this->count = count;
  this->flags = flags;
}
}   // namespace ns_BGSInventoryItem_Stack_ctor_ExtraDataList

// @f4 0x1401a5680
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
    BSTSmartPointer(const BSTSmartPointer& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(reinterpret_cast<long*>(&other.object->refCount));
    }

    T* object;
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

        Stack* nextStack;
        BSTSmartPointer<ExtraDataList> extra;
        uint32_t count;
        uint16_t flags;
    };
};

// src: RTTI (copy constructor of BGSInventoryItem::Stack; the copy starts unlinked with no references)
BGSInventoryItem::Stack::Stack(const Stack& other)
    : nextStack(0), extra(other.extra), count(other.count), flags(other.flags)
{
}
}   // namespace ns_BGSInventoryItem_Stack_ctor

// @f4 0x1401a56d0
namespace ns_BGSInventoryItem_Stack_dtor {
extern "C" void ExtraDataList_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void* BGSInventoryItem_Stack_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted_1401a56d0 {
    volatile long refCount;
};

struct RefCounted2_1401a56d0 {
    void** vtbl;
    volatile long refCount;
};

struct Cls_1401a56d0 {
    void** vtbl;
    uint8_t unk08[8];
    RefCounted2_1401a56d0* unk10;
    RefCounted2_1401a56d0* unk18;
};

extern "C" void BGSInventoryItem_Stack_dtor(Cls_1401a56d0* self)
{
    RefCounted_1401a56d0* rdi = reinterpret_cast<RefCounted_1401a56d0*>(self->unk18);
    self->vtbl = &BGSInventoryItem_Stack_vftable;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            ExtraDataList_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    RefCounted2_1401a56d0* rcx = self->unk10;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&rcx->refCount) == 0) {
            void** vtbl = rcx->vtbl;
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace ns_BGSInventoryItem_Stack_dtor

// @f4 0x1401a5760
namespace ns_BGSInventoryItem_Stack_MakeDeepCopy {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct Object_1401a5760;
struct Stack;
struct Object3_1401a5760;
struct Object4_1401a5760;
struct Object5_1401a5760;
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
    void MakeDeepCopy(Object4_1401a5760* arspOutCopy) const;
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    Object3_1401a5760* m18; // +0x18
    int m20; // +0x20
    unsigned short m24; // +0x24
};

struct Object3_1401a5760
{
    int m0; // +0x0
};

struct Object4_1401a5760
{
    Object5_1401a5760* m0; // +0x0
};

struct Object5_1401a5760
{
    virtual void* vf0(int);
    int m8; // +0x8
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
    int m8; // +0x8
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
void Stack::MakeDeepCopy(Object4_1401a5760* arspOutCopy) const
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
        result2->m18 = this->m18;
        if (this->m18 != 0)
        {
            _InterlockedIncrement((long*)&this->m18->m0);
        }
        result2->m20 = this->m20;
        result2->m24 = this->m24;
        value5 = result2;
    }
    else
    {
        value5 = 0;
    }
    if ((void*)value5 != (void*)arspOutCopy->m0)
    {
        Object5_1401a5760* value7 = arspOutCopy->m0;
        if (value5 != 0)
        {
            void* value6 = arspOutCopy->m0;
            _InterlockedIncrement((long*)&value5->m8);
            value7 = (Object5_1401a5760*)value6;
        }
        arspOutCopy->m0 = (Object5_1401a5760*)value5;
        if (value7 != 0)
        {
            if (_InterlockedDecrement((long*)&value7->m8) == 0)
            {
                value7->vf0(1);
            }
        }
    }
    Object6_1401a5760* sub = (Object6_1401a5760*)&this->m10;
    Object_1401a5760* cur = value5;
    Object6_1401a5760* cur2 = sub;
    while (cur2->m0 != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        Object_1401a5760* result5 = (Object_1401a5760*)(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x28, 0, 0));
        Object_1401a5760* value17;
        if (result5 != 0)
        {
            Object7_1401a5760* value14 = cur2->m0;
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
        if ((void*)value17 != (void*)cur->m10)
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
                if (_InterlockedDecrement((long*)&value19->m8) == 0)
                {
                    value19->vf0(1);
                }
            }
        }
        Object10_1401a5760* sub2 = (Object10_1401a5760*)&cur2->m0->m10;
        cur = (Object_1401a5760*)cur->m10;
        cur2 = (Object6_1401a5760*)sub2;
    }
}
}   // namespace ns_BGSInventoryItem_Stack_MakeDeepCopy

// @f4 0x1401a5900
namespace ns_BGSInventoryItem_Stack_operator_eq {
struct InventoryStackState {
  bool HaveCompatibleStackData(const InventoryStackState *other) const;
  uint8_t unknown00[0x18];
  void *extraData;
  uint32_t count;
  uint16_t flags;
};
extern bool ExtraDataList_CompareListForContainer(void *first, void *second);
// src: reasoned comparison of stack flags and their extra-data equivalence.
bool InventoryStackState::HaveCompatibleStackData(
    const InventoryStackState *other) const {
  if (((flags ^ other->flags) & ~0x17) == 0 &&
      !ExtraDataList_CompareListForContainer(extraData, other->extraData))
    return true;
  return false;
}
}   // namespace ns_BGSInventoryItem_Stack_operator_eq

// @f4 0x1401a5940
namespace ns_BGSInventoryItem_Stack_IsUIEqual {
struct InventoryStackState {
  bool HaveEquivalentStackData(const InventoryStackState *other) const;
  uint8_t unknown00[0x18];
  void *extraData;
  uint32_t count;
  uint16_t flags;
};
extern bool ExtraDataList_CompareListForUI(void *first, void *second);
// src: reasoned comparison of stack flags and their extra-data equivalence.
bool InventoryStackState::HaveEquivalentStackData(
    const InventoryStackState *other) const {
  if (((flags ^ other->flags) & ~0x17) == 0 &&
      !ExtraDataList_CompareListForUI(extraData, other->extraData))
    return true;
  return false;
}
}   // namespace ns_BGSInventoryItem_Stack_IsUIEqual

// @f4 0x1401a5980
namespace ns_BGSInventoryItem_Stack_HasKeyword {
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const = 0;
};
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {};
class ExtraDataList {
public:
    bool HasKeyWordOnAlias(const BGSKeyword*) const;
    TBO_InstanceData* GetInstanceData() const;
};
class BGSInventoryItem {
public:
    class Stack {
    public:
        virtual ~Stack();
        uint32_t refCount;
        Stack* nextStack;
        ExtraDataList* extra;
        bool HasKeyword(const BGSKeyword* keyword, const BGSKeywordForm* form) const;
    };
};

// src: PC_PDB_2019 0x1401a5980
bool BGSInventoryItem::Stack::HasKeyword(const BGSKeyword* keyword, const BGSKeywordForm* form) const
{
    return extra->HasKeyWordOnAlias(keyword) || (form && form->HasKeyword(keyword, extra->GetInstanceData()));
}
}   // namespace ns_BGSInventoryItem_Stack_HasKeyword

// @f4 0x1401a5a00
namespace ns_BGSInventoryItem_Stack_SaveGame {
extern "C" void ExtraDataList_SaveGame(void* self, void* writer);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Writer_1401a5a00 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
};

struct Node_1401a5a00 {
    uint8_t unk00[0x10];
    Node_1401a5a00* next;
    void* unk18;
    uint32_t unk20;
    uint16_t unk24;
};

extern "C" void BGSInventoryItem_Stack_SaveGame(Node_1401a5a00* self, Writer_1401a5a00* writer)
{
    do {
        ExtraDataList_SaveGame(self->unk18, writer);
        uint32_t edi = writer->pos + 4;
        uint32_t ebp = self->unk20;
        if (edi > writer->capacity) {
            BGSSaveGameBuffer_ExpandBuffer(writer, edi);
        }
        *reinterpret_cast<uint32_t*>(writer->data + writer->pos) = ebp;
        writer->pos = edi;
        uint16_t bp = self->unk24;
        edi += 2;
        if (edi > writer->capacity) {
            BGSSaveGameBuffer_ExpandBuffer(writer, edi);
        }
        *reinterpret_cast<uint16_t*>(writer->data + writer->pos) = bp;
        writer->pos = edi;
        self = self->next;
    } while (self != nullptr);
}
}   // namespace ns_BGSInventoryItem_Stack_SaveGame

// @f4 0x1401a5aa0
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

// The engine's read/write lock, 8 bytes: owner thread, then the reader count.
class BSReadWriteLock
{
public:
    uint32_t m_uiWriterThread;
    uint32_t m_uiReaderCount;
};

// The list of extra data attached to an item.
class BaseExtraList
{
public:
    virtual void Unk_00();

    void* m_pExtra;      // +0x08
    void* m_pUnk10;      // +0x10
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

    T* m_pObject;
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

    BaseExtraList m_extraList;      // +0x08
    BSReadWriteLock m_lock;         // +0x20
};

// The extra data entry holding an outfit form id.
class BSExtraData
{
public:
    virtual void Unk_00();

    void* m_pNext;         // +0x08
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

        uint32_t m_uiRefCount;      // +0x08
        void* m_spNextStack;        // +0x10
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> m_spExtra;   // +0x18
        uint32_t m_uiCount;         // +0x20
        uint16_t m_usFlags;         // +0x24
    };
};

void BGSInventoryItem::Stack::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    if (!m_spExtra.m_pObject)
        m_spExtra = new ExtraDataList;

    ExtraDataList_LoadGame(m_spExtra.m_pObject, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m_uiCount, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &m_usFlags, 2, 2);

    BSExtraData* pOutfit = (BSExtraData*)ExtraDataList_GetOutfitItem(m_spExtra.m_pObject);
    if (pOutfit)
    {
        if (!TESForm_GetFormByNumericID(pOutfit->m_uiFormID))
        {
            ExtraDataList* pExtra = m_spExtra.m_pObject;
            ExtraDataWriteLock writeLock;
            writeLock.Enter(pExtra->m_lock);
            BaseExtraList_RemoveExtra_BSExtraData(&pExtra->m_extraList, pOutfit, true);
            writeLock.Leave();

            --m_uiCount;
        }
    }
}
}   // namespace ns_BGSInventoryItem_Stack_LoadGame

// @f4 0x1401a5ca0
namespace ns_BGSInventoryItem_Stack_operator_assign {
struct MemoryManager;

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
    volatile long refCount;
};

struct ExtraDataPointer
{
    ExtraDataList* list;

    ExtraDataPointer(const ExtraDataPointer& other) : list(other.list)
    {
        if (other.list)
            _InterlockedIncrement(&other.list->refCount);
    }
};

void BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler(ExtraDataPointer* target, const ExtraDataPointer* source);

// Base of objects shared through intrusive smart pointers.
struct BSIntrusiveRefCounted
{
    long refCount;

    BSIntrusiveRefCounted() : refCount(0) {}
};

template <class T>
struct BSTSmartPointer
{
    T* ptr;

    BSTSmartPointer() : ptr(0) {}

    BSTSmartPointer& operator=(T* object)
    {
        T* previous = ptr;
        if (object != previous)
        {
            if (object)
                object->IncRef();
            ptr = object;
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
            : BSIntrusiveRefCounted(), next(), extraData(other.extraData), count(other.count), flags(other.flags)
        {
        }

        void IncRef() { _InterlockedIncrement(&refCount); }
        void DecRef()
        {
            if (_InterlockedDecrement(&refCount) == 0)
                delete this;
        }

        Stack& BGSInventoryItem_Stack_operator_assign(const Stack& other);

        BSTSmartPointer<Stack> next;
        ExtraDataPointer extraData;
        int32_t count;
        uint16_t flags;

    };
};

// Copies the stack's extra data, count and flags, and gives this stack its own copy of the following stack.
BGSInventoryItem::Stack& BGSInventoryItem::Stack::BGSInventoryItem_Stack_operator_assign(const Stack& other)
{
    BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler(&extraData, &other.extraData);
    count = other.count;
    flags = other.flags;
    if (other.next.ptr)
        next = new Stack(*other.next.ptr);
    else
        next = 0;
    return *this;
}
}   // namespace ns_BGSInventoryItem_Stack_operator_assign

// @f4 0x1401a5e80
namespace ns_BGSInventoryItem_ctor_Stack {
uint64_t BGSInventoryItem_Stack_MakeDeepCopy(uint64_t, uint64_t);

uint64_t BGSInventoryItem_ctor_Stack(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = 0;
    BGSInventoryItem_Stack_MakeDeepCopy(arg3, arg1 + 0x8);
    return arg1;
}
}   // namespace ns_BGSInventoryItem_ctor_Stack

// @f4 0x1401a5eb0
namespace ns_BGSInventoryItem_ctor {
class TESBoundObject;

// A counted reference to an object.  src: modding community (Buffout 4 PDB)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}

    T* object;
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

    TESBoundObject* object;  // src: modding community
    BSTSmartPointer<Stack> stacks;  // src: modding community
};

// Copies the item with deep copies of its stacks.  src: modding community (Buffout 4 PDB, name); body src: reasoned
BGSInventoryItem::BGSInventoryItem(BGSInventoryItem& other) : object(other.object)
{
    other.stacks.object->BGSInventoryItem_Stack_MakeDeepCopy(stacks);
}
}   // namespace ns_BGSInventoryItem_ctor

// @f4 0x1401a5ef0
namespace ns_BGSInventoryItem_ctor_2 {
class EntryReferencedState {
public:
  virtual ~EntryReferencedState();
  long referenceCount;
};
struct EntryStatePointer {
  EntryReferencedState *value;
  EntryStatePointer(const EntryStatePointer &source) : value(source.value) {
    if (source.value)
      _InterlockedIncrement(&source.value->referenceCount);
  }
  void Reset() {
    EntryReferencedState *previous = value;
    if (previous) {
      value = 0;
      if (_InterlockedDecrement(&previous->referenceCount) == 0)
        delete previous;
    }
  }
};
// src: reasoned — transfers an entry key and its intrusive state reference.
struct TransferredStateEntry {
  void *key;
  EntryStatePointer state;
  TransferredStateEntry(TransferredStateEntry &&source);
};
TransferredStateEntry::TransferredStateEntry(TransferredStateEntry &&source)
    : key(source.key), state(source.state) {
  source.key = 0;
  source.state.Reset();
}
}   // namespace ns_BGSInventoryItem_ctor_2

// @f4 0x1401a5f50
namespace ns_BGSInventoryItem_dtor {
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
}   // namespace ns_BGSInventoryItem_dtor

// @f4 0x1401a6070
namespace ns_BGSInventoryItem_operator_assign {
struct InventoryForm;

struct InventoryStack
{
    virtual void DeleteThis(uint32_t flags);
    long references;
};

struct StackReference
{
    InventoryStack* stack;

    static void ReleaseStack(InventoryStack* stack)
    {
        if (stack && !_InterlockedDecrement(&stack->references))
            stack->DeleteThis(1);
    }

    void TakeFrom(StackReference& source)
    {
        stack = nullptr;
        if (source.stack)
        {
            stack = source.stack;
            source.stack = nullptr;
        }
    }

    void Adopt(InventoryStack* replacement)
    {
        InventoryStack* previous = stack;
        if (previous != replacement)
        {
            stack = replacement;
            replacement = previous;
        }
        ReleaseStack(replacement);
    }

    void Release()
    {
        if (stack && !_InterlockedDecrement(&stack->references))
            stack->DeleteThis(1);
    }
};

void BGSInventoryItem_Stack_MakeDeepCopy(const InventoryStack* source, StackReference* result);

struct InventoryItem
{
    InventoryForm* form;
    StackReference stacks;

    InventoryItem& BGSInventoryItem_operator_assign(const InventoryItem& source);
};

InventoryItem& InventoryItem::BGSInventoryItem_operator_assign(const InventoryItem& source)
{
    InventoryItem copy = {source.form, {nullptr}};
    BGSInventoryItem_Stack_MakeDeepCopy(source.stacks.stack, &copy.stacks);

    InventoryStack* replacement = copy.stacks.stack;
    form = copy.form;
    copy.stacks.TakeFrom(stacks);
    stacks.Adopt(replacement);
    copy.stacks.Release();
    return *this;
}
}   // namespace ns_BGSInventoryItem_operator_assign

// @f4 0x1401a6120
namespace ns_BGSInventoryItem_operator_assign_2 {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Holder {
    void* ptr;
    RefCounted* ref;
};

extern "C" Holder* BGSInventoryItem_operator_assign_2(Holder* self, Holder* other)
{
    void* tmp = self->ptr;
    void* otherPtr = other->ptr;
    other->ptr = tmp;
    self->ptr = otherPtr;

    RefCounted* oldRef = other->ref;
    other->ref = nullptr;

    RefCounted* selfRef = self->ref;
    if (selfRef != nullptr) {
        other->ref = selfRef;
        self->ref = nullptr;
    }

    RefCounted* cur = self->ref;
    if (cur != oldRef) {
        self->ref = oldRef;
        oldRef = cur;
    }

    if (oldRef != nullptr) {
        if (_InterlockedDecrement(&oldRef->refCount) == 0) {
            void** vt = oldRef->vtable;
            reinterpret_cast<void(__fastcall*)(RefCounted*, int)>(vt[0])(oldRef, 1);
        }
    }

    return self;
}
}   // namespace ns_BGSInventoryItem_operator_assign_2

// @f4 0x1401a6190
namespace ns_BGSInventoryItem_ShareWith {
extern "C" long _InterlockedIncrement(long* value);
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int flags);
    long refCount;
};

struct Wrapper
{
    void* unknown000;
    RefCounted* unknown008;
};

void BGSInventoryItem_ShareWith(Wrapper* source, Wrapper* destination)
{
    destination->unknown000 = source->unknown000;

    RefCounted* newValue = source->unknown008;
    RefCounted* oldValue = destination->unknown008;

    if (newValue == oldValue)
        return;

    if (newValue != NULL)
        _InterlockedIncrement(&newValue->refCount);

    destination->unknown008 = newValue;

    if (oldValue == NULL)
        return;

    if (_InterlockedDecrement(&oldValue->refCount) == 0)
        oldValue->unknown000(1);
}
}   // namespace ns_BGSInventoryItem_ShareWith

// @f4 0x1401a61d0
namespace ns_BGSInventoryItem_SumStackCounts {
struct InventoryStack {
  uint8_t pad00[0x10];
  InventoryStack* next;
  uint8_t pad18[0x08];
  uint32_t count;
};

struct InventoryItem {
  uint8_t pad00[0x08];
  InventoryStack* stack;
};

struct Sum {
  uint32_t value;
};

static bool HasNext(const InventoryStack* stack)
{
  if (stack) {
    return true;
  }
  return false;
}

uint32_t BGSInventoryItem_SumStackCounts(const InventoryItem* item)
{
  Sum total = { 0 };
  const InventoryStack* cur = item->stack;
  while (HasNext(cur)) {
    total.value += cur->count;
    cur = cur->next;
  }
  return total.value;
}
}   // namespace ns_BGSInventoryItem_SumStackCounts

// @f4 0x1401a61f0
namespace ns_BGSInventoryItem_GetInstanceData {
class TESBoundObject;
class TBO_InstanceData;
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
TBO_InstanceData* BGSInventoryItem::GetInstanceData(unsigned int stackIndex) const
{
    const Stack* stack = GetStack(stackIndex);
    return stack ? stack->extra.get()->GetInstanceData() : 0;
}
}   // namespace ns_BGSInventoryItem_GetInstanceData

// @f4 0x1401a6230
namespace ns_BGSInventoryItem_GetInstanceDataStack {
// BGSInventoryItem_GetInstanceDataStack: returns the position of the first node whose entry resolves to a_target,
// or -1 when no node in the list does.

struct ListNode
{
    unsigned char pad00[0x10];
    ListNode* next;
    void* entry;
};

struct NodeList
{
    void* unk00;
    ListNode* head;
};

void* ExtraDataList_GetInstanceData(void* a_entry);

int BGSInventoryItem_GetInstanceDataStack(NodeList* a_list, void* a_target)
{
    int index = 0;
    for (ListNode* node = a_list->head; node != 0; node = node->next) {
        if (ExtraDataList_GetInstanceData(node->entry) == a_target) {
            return index;
        }
        ++index;
    }
    return -1;
}
}   // namespace ns_BGSInventoryItem_GetInstanceDataStack

// @f4 0x1401a62a0
namespace ns_BGSInventoryItem_GetTotalWeight {
class TESForm;
class TBO_InstanceData;

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESWeightForm {
public:
    static float GetFormWeight(const TESForm* apForm, const TBO_InstanceData* apInstanceData);
};

class TESBoundObject;

// src: PC_PDB_2019 (class and member names, layout)
class BGSInventoryItem {
public:
    // One stack of the item: its extra data and count, linked to the next stack.
    struct Stack {
        char pad00[0x10];
        Stack* pNextStack;          // 10
        ExtraDataList* pExtra;      // 18
        unsigned int iCount;        // 20
    };

    float GetTotalWeight() const;

    enum ForEachResult { kStop = 0, kContinue = 1 };

    template <class F>
    ForEachResult ForEachStack(F& arFunctor) const
    {
        ForEachResult eResult = kContinue;
        const Stack* pStack = pStackData;
        while (eResult == kContinue) {
            if (!pStack)
                break;
            eResult = arFunctor(*pStack);
            pStack = pStack->pNextStack;
        }
        return eResult;
    }

    TESBoundObject* pObject;  // 00
    Stack* pStackData;        // 08 (BSTSmartPointer<Stack>)
};

// Adds each stack's weight (the object's weight for that stack's instance data, times its count) to a total.
struct StackWeightFunctor {
    const TESForm* pForm;
    float& fTotal;

    BGSInventoryItem::ForEachResult operator()(const BGSInventoryItem::Stack& arStack)
    {
        const unsigned int uiCount = arStack.iCount;
        fTotal += TESWeightForm::GetFormWeight(pForm, arStack.pExtra->GetInstanceData()) * uiCount;
        return BGSInventoryItem::kContinue;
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

// @f4 0x1401a6320
namespace ns_BGSInventoryItem_GetTotalValue {
// addr: 0x1401a6320
// src: reasoned

struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
    void* item;                 // 0x18
    int count;                  // 0x20
};

void* ExtraDataList_GetInstanceData(void* item);
int TESValueForm_GetFormValue(void* owner, void* value);

inline bool AccumulateNode(Node*& node, void* owner, int& total)
{
    if (!node)
    {
        return false;
    }
    void* item = node->item;
    int count = node->count;
    void* value = ExtraDataList_GetInstanceData(item);
    int weight = TESValueForm_GetFormValue(owner, value);
    node = node->next;
    total += weight * count;
    return true;
}

struct Closure
{
    void* owner;                // 0x00
    Node* head;       // 0x08

    int BGSInventoryItem_GetTotalValue();
};

int Closure::BGSInventoryItem_GetTotalValue()
{
    void* o = owner;
    Node* node = head;
    int total = 0;
    while (AccumulateNode(node, o, total))
    {
    }
    return total;
}
}   // namespace ns_BGSInventoryItem_GetTotalValue

// @f4 0x1401a6390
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
class ExtraDataList {
public:
    bool HasQuestObjectAlias() const;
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
bool BGSInventoryItem::IsQuestObject(unsigned int stackIndex) const
{
    const Stack* stack = GetStack(stackIndex);
    return stack && stack->extra.get()->HasQuestObjectAlias();
}
}   // namespace ns_BGSInventoryItem_IsQuestObject

// @f4 0x1401a63e0
namespace ns_BGSInventoryItem_CanBePickedUp {
class TBO_InstanceData;

class ExtraDataList
{
public:
    bool HasQuestObjectAlias() const;
    TBO_InstanceData* GetInstanceData() const;
};

struct BGSInventoryItemStack
{
    uint8_t pad00[0x10];
    BGSInventoryItemStack* pNext;
    ExtraDataList* pExtraData;
};

class TESBoundObject
{
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void vf68();
    virtual void vf70();
    virtual void vf78();
    virtual void vf80();
    virtual void vf88();
    virtual void vf90();
    virtual void vf98();
    virtual void vfA0();
    virtual void vfA8();
    virtual void vfB0();
    virtual void vfB8();
    virtual void vfC0();
    virtual void vfC8();
    virtual void vfD0();
    virtual void vfD8();
    virtual void vfE0();
    virtual bool CanBePickedUp(TBO_InstanceData* apInstanceData) const;

    uint8_t pad08[0x12];
    uint8_t cFormType;
    uint8_t pad1B[0x28D];
    uint32_t uiFlags;
};

class BGSInventoryItem
{
public:
    const BGSInventoryItemStack* GetStackByID(uint32_t auiID) const
    {
        const BGSInventoryItemStack* pStack = spStackData;
        while (pStack)
        {
            if (auiID-- == 0)
            {
                break;
            }
            pStack = pStack->pNext;
        }
        return pStack;
    }

    bool CanBePickedUp() const;

    TESBoundObject* pObject;
    BGSInventoryItemStack* spStackData;
};

// src: PC_PDB_2019 0x1401a63e0
bool BGSInventoryItem::CanBePickedUp() const
{
    if (pObject)
    {
        const BGSInventoryItemStack* pStack = GetStackByID(0);
        if (pStack && pStack->pExtraData->HasQuestObjectAlias())
        {
            return false;
        }

        TESBoundObject* pObj = pObject;
        if (pObj->cFormType == 0x2B && (static_cast<uint8_t>(pObj->uiFlags >> 19) & 1) != 0)
        {
            return false;
        }

        const BGSInventoryItemStack* pStack2 = GetStackByID(0);
        if (pObj->CanBePickedUp(pStack2 ? pStack2->pExtraData->GetInstanceData() : 0))
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_CanBePickedUp

// @f4 0x1401a64c0
namespace ns_BGSInventoryItem_GetDisplayFullName_TESBoundObject {
extern "C" void* ExtraDataList_GetTextData(void* extraDataList);
extern "C" void* ExtraTextDisplayData_GetDisplayName(void* self, void* a);
extern "C" void* BSFixedStringCS_QString(void* self);
extern "C" void* TESFullName_GetFullName_TESForm(void* self);
extern "C" void* sMissingName_uValue_str;

extern "C" void* BGSInventoryItem_GetDisplayFullName_TESBoundObject(void* self, void* extraDataList)
{
    void* result = ExtraDataList_GetTextData(extraDataList);
    if (result != nullptr) {
        void* p = ExtraTextDisplayData_GetDisplayName(result, self);
        result = BSFixedStringCS_QString(p);
    } else {
        result = TESFullName_GetFullName_TESForm(self);
    }
    if (result != nullptr && *static_cast<uint8_t*>(result) != 0) {
        return result;
    }
    return sMissingName_uValue_str;
}
}   // namespace ns_BGSInventoryItem_GetDisplayFullName_TESBoundObject

// @f4 0x1401a6510
namespace ns_BGSInventoryItem_GetDisplayFullName_uint {
class BSExtraData;
class ExtraDataList;
class TESBoundObject;
class BSFixedStringCS;

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);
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
        Stack* pNext;                   // 0x10
        ExtraDataList* pExtra;          // 0x18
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
        stack = stack->pNext;
    }
    if (!stack)
        return 0;
    ExtraDataList* list = stack->pExtra;
    TESBoundObject* object = pObject;
    BSExtraData* extra = GetTextDisplayDataExtraData(list);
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

// @f4 0x1401a6590
namespace ns_BGSInventoryItem_GetDisplayFullName_ExtraDataList {
class BSExtraData;
class ExtraDataList;

BSExtraData* GetTextDisplayDataExtraData(const ExtraDataList* list);

extern const char* sMissingName_uValue_str;

void* ExtraTextDisplayData_GetDisplayName(BSExtraData* extra, void* name);
const char* BSFixedStringCS_QString(void* object);
const char* TESFullName_GetFullName_TESForm(void* name);

const char* BGSInventoryItem_GetDisplayFullName_ExtraDataList(void** namePtr, const ExtraDataList* list)
{
    void* name = *namePtr;
    BSExtraData* extra = GetTextDisplayDataExtraData(list);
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

// @f4 0x1401a65e0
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

// @f4 0x1401a66e0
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
    volatile long refCount;
};

struct LoadBuffer {
    char pad[0x38];
    void* pForm;
};

struct InventoryStack {
    void** vtable;
    volatile long refCount;
    InventoryStack* next;
    void* extra;
    unsigned int count;
    unsigned short flags;
};

struct InventoryItem {
    void* pObject;
    InventoryStack* pStack;
};

static void ReleaseStack(InventoryStack* stack) {
    ((void(__fastcall*)(InventoryStack*, int))stack->vtable[0])(stack, 1);
}

// BGSInventoryItem::LoadGame  // src: PDB 1.10.155
void BGSInventoryItem_LoadGame(InventoryItem* thisPtr, LoadBuffer* loadBuffer) {
    unsigned int formId = 0;
    BGSLoadGameBuffer_LoadFormID(loadBuffer, &formId);
    void* boundObject = (void*)RTDynamicCast((__int64)TESForm_GetFormByNumericID(formId), 0,
                                            (__int64)TESForm_RTTI_Type_Descriptor,
                                            (__int64)TESBoundObject_RTTI_Type_Descriptor, 0);
    unsigned int stackCount = 0;
    thisPtr->pObject = boundObject;
    BGSLoadGameBuffer_LoadDataEndian(loadBuffer, &stackCount, 4, 4);
    loadBuffer->pForm = thisPtr->pObject;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    InventoryStack* firstStack = (InventoryStack*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if (firstStack != nullptr) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ExtraDataList* extraMem = (ExtraDataList*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
        ExtraDataList* extra = extraMem != nullptr ? ExtraDataList_ctor(extraMem) : nullptr;
        firstStack->refCount = 0;
        firstStack->vtable = (void**)BGSInventoryItem_Stack_vftable;
        firstStack->next = nullptr;
        firstStack->extra = extra;
        if (extra != nullptr)
            _InterlockedIncrement(&extra->refCount);
        firstStack->count = 1;
        firstStack->flags = 0;
    } else {
        firstStack = nullptr;
    }

    InventoryStack* oldStack = thisPtr->pStack;
    if (firstStack != oldStack) {
        if (firstStack != nullptr)
            _InterlockedIncrement(&firstStack->refCount);
        thisPtr->pStack = firstStack;
        if (oldStack != nullptr && _InterlockedDecrement(&oldStack->refCount) == 0)
            ReleaseStack(oldStack);
    }

    for (InventoryStack* stack = thisPtr->pStack; stack != nullptr; stack = stack->next) {
        BGSInventoryItem_Stack_LoadGame(stack, loadBuffer);
        if (--stackCount != 0) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            InventoryStack* newStack = (InventoryStack*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
            if (newStack != nullptr) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ExtraDataList* extraMem = (ExtraDataList*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x28, 0, 0);
                ExtraDataList* extra = extraMem != nullptr ? ExtraDataList_ctor(extraMem) : nullptr;
                newStack->refCount = 0;
                newStack->vtable = (void**)BGSInventoryItem_Stack_vftable;
                newStack->next = nullptr;
                newStack->extra = extra;
                if (extra != nullptr)
                    _InterlockedIncrement(&extra->refCount);
                newStack->count = 1;
                newStack->flags = 0;

                _InterlockedIncrement(&newStack->refCount);
                InventoryStack* tailAfter = stack->next;
                InventoryStack* oldTail = newStack->next;
                if (tailAfter != oldTail) {
                    if (tailAfter != nullptr)
                        _InterlockedIncrement(&tailAfter->refCount);
                    newStack->next = tailAfter;
                    if (oldTail != nullptr && _InterlockedDecrement(&oldTail->refCount) == 0)
                        ReleaseStack(oldTail);
                }
                InventoryStack* currentNext = stack->next;
                if (newStack != currentNext) {
                    _InterlockedIncrement(&newStack->refCount);
                    stack->next = newStack;
                    if (currentNext != nullptr && _InterlockedDecrement(&currentNext->refCount) == 0)
                        ReleaseStack(currentNext);
                }
                if (_InterlockedDecrement(&newStack->refCount) == 0)
                    ReleaseStack(newStack);
            }
        }
    }
    loadBuffer->pForm = nullptr;
}
}   // namespace ns_BGSInventoryItem_LoadGame

// @f4 0x1401a6990
namespace ns_BGSInventoryItem_InitLoadGame {
// src: PC_PDB_2019 0x1401a6990

class BGSLoadFormBuffer;
class TESBoundObject;
class TBO_InstanceData;
class TESObjectREFR;
class BSExtraData;
class HandleManager;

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

struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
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
    BSReadWriteLock lock;

    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    void SetInstanceData(TBO_InstanceData* aData, const TESBoundObject* aObject);
    void InitLoadGame(BGSLoadFormBuffer* aBuffer);
};

class MemoryManager {
public:
    void Deallocate(void* aData, bool aForce);
protected:
public:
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
    Stack* next;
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
    void* pObject;
    Stack* spStackData;
    void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1401a6990
void BGSInventoryItem::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Stack* stack = spStackData;
    if (!stack) return;

    for (;;) {
        BSPointerHandle<TESObjectREFR> handle = stack->extra->GetOriginalReferenceHandle();

        if (handle.handle.bits != BSUntypedPointerHandle_21_5_hNull) {
            NiPointer<TESObjectREFR> sp;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, sp);
            ExtraDataList* extra = stack->extra;
            struct LockRef { BSReadWriteLock* p; } lr = { &extra->lock };
            lr.p->LockForRead();
            BSExtraData* data = extra->base.GetExtraData(0xba);
            if (lr.p) lr.p->UnlockRead();
            if (data) {
                StackData* sd = (StackData*)data;
                sp.m_pObject->extra->SetInstanceData(sd->instanceData, sd->boundObject);
            }
            ExtraDataList* oldExtra = stack->extra;
            ExtraDataList* newExtra = sp.m_pObject->extra;
            if (newExtra != oldExtra) {
                if (newExtra) _InterlockedIncrement(&newExtra->refCount);
                stack->extra = newExtra;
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
            stack->extra->InitLoadGame(apLoadGameBuffer);
        }
        stack = stack->next;
        if (!stack) break;
    }
}
}   // namespace ns_BGSInventoryItem_InitLoadGame

// @f4 0x1401a6b00
namespace ns_BGSInventoryItem_FinishLoadGame {
void BGSInventoryItem_MergeStacks();

void BGSInventoryItem_FinishLoadGame(void)
{
    BGSInventoryItem_MergeStacks();
    return;
}
}   // namespace ns_BGSInventoryItem_FinishLoadGame

// @f4 0x1401a6b10
namespace ns_BGSInventoryItem_IsEquipped_BIPED_OBJECT {
struct SlotForm
{
    char pad00[0x1a];
    uint8_t formType;
    char pad1b[0x2cf - 0x1b];
    int8_t race;
};

struct SlotNode
{
    char pad00[0x10];
    SlotNode* next;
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
    SlotForm* form;
    SlotNode* nodes;
};

void* SelectSubObject(void* form);
extern int weaponToBipedObject[];

static inline SlotNode* GetNodeAt(SlotNode* node, unsigned int index)
{
    while (node)
    {
        if (index-- == 0)
            return node;
        node = node->next;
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
    bool result = false;
    SlotNode* node = GetNodeAt(owner->nodes, 0);
    if (node && (node->flags & 7))
    {
        if (slot == -1)
        {
            result = true;
        }
        else
        {
            SlotForm* form = owner->form;
            switch (form->formType)
            {
            case 0x22:
                result = true;
                break;
            case 0x2b:
                result = IsBipedSlot(slot);
                if (result)
                {
                    if (slot == 0x20)
                    {
                        if (form->race != 7)
                        {
                            result = true;
                            break;
                        }
                    }
                    else if (weaponToBipedObject[form->race] == slot)
                    {
                        result = true;
                        break;
                    }
                    result = false;
                }
                break;
            case 0x2c:
                result = slot == 0x28;
                break;
            default:
                {
                    SlotObj* obj = (SlotObj*)SelectSubObject(form);
                    result = obj && obj->vt->HasSlot(obj, slot);
                }
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_IsEquipped_BIPED_OBJECT

// @f4 0x1401a6c20
namespace ns_BGSInventoryItem_IsEquipped_uint {
struct InventoryFlaggedStack {
  uint8_t unknown00[0x10];
  InventoryFlaggedStack *next;
  uint8_t unknown18[0xC];
  uint8_t flags;
};
// src: reasoned active-flag predicate for an indexed inventory stack.
bool HasIndexedStackActivity(const void *owner, uint32_t index) {
  InventoryFlaggedStack *node = *reinterpret_cast<InventoryFlaggedStack *const *>(
      static_cast<const uint8_t *>(owner) + 8);
  for (; node; node = node->next) {
    if (!index--)
      break;
  }
  return node && (node->flags & 7) != 0;
}
}   // namespace ns_BGSInventoryItem_IsEquipped_uint

// @f4 0x1401a6c60
namespace ns_BGSInventoryItem_GetEquippedCount {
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

    void* pObject;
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
    unsigned int uiCount = 0;
    CountEquippedFunctor functor(uiCount);
    ForEachStack(functor);
    return uiCount;
}
}   // namespace ns_BGSInventoryItem_GetEquippedCount

// @f4 0x1401a6ca0
namespace ns_BGSInventoryItem_GetEquippedSlots {
uint64_t BGSInventoryItem_ForEachStack_lambda_5cf4822e(uint64_t, uint64_t);

uint32_t BGSInventoryItem_GetEquippedSlots(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = arg2;
    localState1.value1 = arg1;
    BGSInventoryItem_ForEachStack_lambda_5cf4822e(arg1, reinterpret_cast<uintptr_t>(&localState1));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    return value4;
}
}   // namespace ns_BGSInventoryItem_GetEquippedSlots

// @f4 0x1401a6cd0
namespace ns_BGSInventoryItem_GetEquippedStackID {
struct Form;
struct InventoryStack;
struct StackFilter;

struct InventoryItem
{
    const Form* form;
    InventoryStack* stacks;
};

struct EquippedStackSearch
{
    InventoryStack* match;
    uint16_t index;
    const Form* form;
    const StackFilter* filter;
};

void BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(const InventoryItem* item, EquippedStackSearch* search);

int32_t BGSInventoryItem_GetEquippedStackID(const InventoryItem* item)
{
    EquippedStackSearch search = { 0, 0, item->form, 0 };
    BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(item, &search);
    return search.match ? search.index : -1;
}
}   // namespace ns_BGSInventoryItem_GetEquippedStackID

// @f4 0x1401a6d20
namespace ns_BGSInventoryItem_HasExtra {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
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

struct Data
{
    char pad00[8];
    Inner inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock lock;   // 0x20
};

struct Node
{
    char pad00[0x10];
    Node* next;             // 0x10
    Data* data;             // 0x18
};

struct List
{
    char pad00[8];
    Node* head;             // 0x08

    uint8_t BGSInventoryItem_HasExtra(uint32_t id);
};

uint8_t List::BGSInventoryItem_HasExtra(uint32_t id)
{
    uint8_t result = 0;
    int more;
    Node* node = head;
    do
    {
        if (!node)
            break;
        Data* d = node->data;
        more = 1;
        bool found;
        {
            BSAutoWriteLock guard(&d->lock);
            found = d->inner.BaseExtraList_HasExtra(id);
        }
        if (found)
        {
            result = more;
            more = 0;
        }
        node = node->next;
    } while (more == 1);
    return result;
}
}   // namespace ns_BGSInventoryItem_HasExtra

// @f4 0x1401a6e50
namespace ns_BGSInventoryItem_GetExtraDataAt {
inline const uint8_t *FindIndexedStackNode(const void *owner, uint32_t index) {
  const uint8_t *node = *reinterpret_cast<const uint8_t *const *>(
      static_cast<const uint8_t *>(owner) + 8);
  while (node && index--)
    node = *reinterpret_cast<const uint8_t *const *>(node + 0x10);
  return node;
}

// src: reasoned lookup of the value stored in an indexed stack-list node.
void *GetIndexedStackNodeValue(const void *owner, uint32_t index) {
  const uint8_t *node = FindIndexedStackNode(owner, index);
  return node ? *reinterpret_cast<void *const *>(node + 0x18) : 0;
}
}   // namespace ns_BGSInventoryItem_GetExtraDataAt

// @f4 0x1401a6e90
namespace ns_BGSInventoryItem_SetEquipStateLocked {
class TESBoundObject;
class TESObjectREFR;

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
    BSTSmartPointer(T* object) : ptr(object)
    {
        if (ptr)
        {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    BSTSmartPointer(const BSTSmartPointer& other);
    ~BSTSmartPointer();

    T* get() const { return ptr; }

    T* ptr; // src: reasoned name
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
        virtual bool UseDefault() = 0;              // src: reasoned name
    };

    // src: PC_PDB_2019 (class name from symbols)
    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : shouldSplitStacks(true), transferEquippedToSplitStack(false) {}

        virtual void WriteDataImpl(TESBoundObject& object, Stack& stack) = 0; // src: reasoned name

        bool shouldSplitStacks;            // 08 // src: modding community
        bool transferEquippedToSplitStack; // 09 // src: modding community
    };

    // src: PC_PDB_2019 (class name from symbols)
    class FindEquippedStackFunctor : public StackDataCompareFunctor
    {
    public:
        virtual bool CompareData(Stack& stack);
        virtual bool UseDefault();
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
        SetFlagFunctor(StackFlag flag, bool value) : flag(flag), value(value) {}

        virtual void WriteDataImpl(TESBoundObject& object, Stack& stack);

        StackFlag flag; // 10 // src: reasoned name
        bool value;     // 14 // src: reasoned name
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
        if (!stack && compareFunctor.UseDefault())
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
void BGSInventoryItem::SetEquipStateLocked(bool locked)
{
    FindEquippedStackFunctor findEquipped;
    SetFlagFunctor setFlag(kStackFlag_EquipStateLocked, locked);
    FindAndWriteStackData(findEquipped, setFlag, false, BSPointerHandle<TESObjectREFR>());
}
}   // namespace ns_BGSInventoryItem_SetEquipStateLocked

// @f4 0x1401a7190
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
    Stack* nextStack;
    LocalExtraDataList* spExtra;
};

struct LocalBGSInventoryItem {
    void* pObject;
    Stack* spStackData;

    char BGSInventoryItem_GetQuickkeyIndex(unsigned int auiStackID) const;
};

char LocalBGSInventoryItem::BGSInventoryItem_GetQuickkeyIndex(unsigned int auiStackID) const
{
    char cIndex = (char)0xfe;
    if (auiStackID == 0xffffffff) {
        Stack* pStack = spStackData;
        while (pStack) {
            cIndex = pStack->spExtra->ExtraDataList_GetQuickkeyIndex();
            pStack = pStack->nextStack;
            if (cIndex == (char)0xfe) continue;
            break;
        }
    } else {
        Stack* pStack = spStackData;
        while (pStack) {
            if (auiStackID-- == 0) break;
            pStack = pStack->nextStack;
        }
        if (pStack) cIndex = pStack->spExtra->ExtraDataList_GetQuickkeyIndex();
    }
    return cIndex;
}
}   // namespace ns_BGSInventoryItem_GetQuickkeyIndex

// @f4 0x1401a7210
namespace ns_BGSInventoryItem_SetQuickkeyIndex {
struct Node {
    void* vtbl;
    long refCount;              // +0x08
    Node* next;                 // +0x10
};
struct List {
    __int64 owner;              // +0x00
    Node* head;                 // +0x08
};

struct Visitor;
struct VisitorVtbl {
    bool (*Match)(Visitor*, Node*);
    bool (*Fallback)(Visitor*);
};
struct Visitor { const VisitorVtbl* vtbl; int id; };

struct Applier;
struct ApplierVtbl { void (*Apply)(Applier*, __int64, Node*); };
struct Applier {
    const ApplierVtbl* vtbl;
    bool done;                  // +0x08
    bool skipped;               // +0x09
    char pad[6];
    unsigned char arg;          // +0x10
};

struct Frame { Visitor vis; Applier ap; };

extern void (*imp_LeaveCriticalSection)(void*);
extern void (*imp_EnterCriticalSection)(void*);
extern const VisitorVtbl BGSInventoryItem_CheckStackIDFunctor_vftable_global;
extern const ApplierVtbl SetFavoriteFunctor_vftable;
extern int BSUntypedPointerHandle_21_5_hNull_global;
extern unsigned char BGSInventoryItem_InventoryCS[];
extern __int64 TaskQueueInterface_pInstance_global;
__int64 BGSInventoryItem_MergeStacks(List*);
void BGSInventoryItem_WriteStackData(List*, Node**, Applier*);
__int64 TaskQueueInterface_QueueInventoryItemStackUpdated(__int64, int*, __int64);

void BGSInventoryItem_SetQuickkeyIndex(List* self, int id, unsigned char arg)
{
    Frame f;
    f.ap.done = false;
    f.ap.skipped = false;
    f.ap.arg = arg;
    f.ap.vtbl = &SetFavoriteFunctor_vftable;
    if (id == -1) {
        for (Node* n = self->head; n; n = n->next) {
            __int64 owner = self->owner;
            imp_EnterCriticalSection(BGSInventoryItem_InventoryCS);
            f.ap.vtbl->Apply(&f.ap, owner, n);
            imp_LeaveCriticalSection(BGSInventoryItem_InventoryCS);
        }
        BGSInventoryItem_MergeStacks(self);
        return;
    }
    Node* n = self->head;
    f.vis.id = id;
    f.vis.vtbl = &BGSInventoryItem_CheckStackIDFunctor_vftable_global;
    int stamp = BSUntypedPointerHandle_21_5_hNull_global;
    for (; n; n = n->next) {
        if (f.vis.vtbl->Match(&f.vis, n))
            break;
    }
    if (!n) {
        if (f.vis.vtbl->Fallback(&f.vis))
            n = self->head;
        if (!n)
            return;
    }
    Node* held = n;
    if (held)
        _InterlockedIncrement(&held->refCount);
    BGSInventoryItem_WriteStackData(self, &held, &f.ap);
    BGSInventoryItem_MergeStacks(self);
    if (stamp != BSUntypedPointerHandle_21_5_hNull_global)
        TaskQueueInterface_QueueInventoryItemStackUpdated(TaskQueueInterface_pInstance_global, &stamp, self->owner);
}
}   // namespace ns_BGSInventoryItem_SetQuickkeyIndex

// @f4 0x1401a7370
namespace ns_BGSInventoryItem_ToggleFavorite {
class TESBoundObject;
class TESObjectREFR;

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
  IsFavoriteFunctor(unsigned auiStackID) : uiStackID(auiStackID) {}
  virtual bool CompareData(const BGSInventoryItem::Stack &arStack);
  unsigned uiStackID;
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
    ucQuickkey = aucQuickkey;
  }
  virtual void WriteDataImpl(TESBoundObject &arBaseObj, BGSInventoryItem::Stack &arStack);
  unsigned char ucQuickkey;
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

// @f4 0x1401a74f0
namespace ns_BGSInventoryItem_GetInventoryValue {
int BGSInventoryItemUtils_GetInventoryValue(uint64_t, uint64_t);

static inline bool HasStack(uint64_t p, uint64_t q)
{
    return p != 0 && q != 0;
}

int BGSInventoryItem_GetInventoryValue(uint64_t* a1, uint8_t a2)
{
    uint64_t l2 = a1[1];
    uint8_t scale = a2;
    uint64_t* p = a1;
    int i3 = 0;
    while (HasStack(l2, l2))
    {
        int i1 = BGSInventoryItemUtils_GetInventoryValue(p[0], *(uint64_t*)(l2 + 0x18));
        if (scale != 0)
        {
            i1 = i1 * *(int32_t*)(l2 + 0x20);
        }
        l2 = *(uint64_t*)(l2 + 0x10);
        i3 = i3 + i1;
    }
    return i3;
}
}   // namespace ns_BGSInventoryItem_GetInventoryValue

// @f4 0x1401a7550
namespace ns_BGSInventoryItem_GetInventoryValue_uint {
// src: PC_PDB_2019 0x1401a7550

class TESBoundObject;
class ExtraDataList;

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
    Stack* pStackData;        // 0x08 (raw pointer held by spStackData)

    int GetInventoryValue(unsigned int auiStackID, bool abScale) const;
};

int BGSInventoryItem::GetInventoryValue(unsigned int auiStackID, bool abScale) const
{
    int iValue = 0;
    const Stack* pStack = pStackData;
    while (pStack && auiStackID--)
        pStack = pStack->pNext;
    if (pStack)
    {
        iValue = BGSInventoryItemUtils::GetInventoryValue(pObject, *pStack->pExtraData);
        if (abScale)
            iValue *= (int)pStack->uiCount;
    }
    return iValue;
}
}   // namespace ns_BGSInventoryItem_GetInventoryValue_uint

// @f4 0x1401a75c0
namespace ns_BGSInventoryItem_GetOwnerForm {
struct Node {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    Node* next;
    unsigned __int64 payload;
};
struct Ctx { unsigned __int64 unk00; Node* head; };
extern "C" unsigned __int64 ExtraDataList_GetOwner(unsigned __int64 arg);

unsigned __int64 BGSInventoryItem_GetOwnerForm(Ctx* ctx) {
    Node* node = ctx->head;
    unsigned __int64 result = 0;
loop_head:
    if (!node) goto done;
    result = ExtraDataList_GetOwner(node->payload);
    node = node->next;
    if (!result) goto loop_head;
done:
    return result;
}
}   // namespace ns_BGSInventoryItem_GetOwnerForm

// @f4 0x1401a7600
namespace ns_BGSInventoryItem_GetStealValue {
class TESForm;
class TESBoundObject;

class ExtraDataList {
public:
    TESForm* GetOwner() const;
};

namespace BGSInventoryItemUtils {
    int GetInventoryValue(TESBoundObject* apObject, ExtraDataList const& arExtra);
}

class BGSInventoryItem {
public:
    struct Stack {
        uint64_t unk00;
        uint64_t unk08;
        Stack* pNextStack;
        ExtraDataList* pExtra;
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
        pStack = pStack->pNextStack;
    }
    if (pStack) {
        uiValue = BGSInventoryItemUtils::GetInventoryValue(pObject, *pStack->pExtra);
    }

    pStack = spStackData;
    int iRemaining = aiAmountToTake;
    unsigned int uiTotal = 0;
    do {
        if (!pStack) {
            break;
        }
        TESForm* pOwner = pStack->pExtra->GetOwner();
        bool bNullStolen = (!pOwner && abDefaultStolen);
        bNullStolen |= (pOwner && pOwner == apOwner);
        if (bNullStolen) {
            uiTotal += pStack->uiCount * uiValue;
        }
        iRemaining -= pStack->uiCount;
        pStack = pStack->pNextStack;
    } while (iRemaining > 0);

    if (abDefaultStolen) {
        return uiTotal + uiValue * aiAmountToTake;
    }
    return uiTotal;
}
}   // namespace ns_BGSInventoryItem_GetStealValue

// @f4 0x1401a76f0
namespace ns_BGSInventoryItem_Poison {
// addr: 0x1401a76f0
// src: reasoned from the PC_PDB_2019 0x1401a76f0 names (BGSInventoryItem::Poison)

struct Stack
{
    void** vtable;               // 00
    volatile long refCount;      // 08
    Stack* nextStack;  // 10
};

struct Item
{
    void* pObject;                  // 00
    Stack* spStackData;   // 08
};

struct StackPtr
{
    Stack* pPtr;  // 00
};

struct CompareFunctor;

typedef bool(__fastcall* CompareDataFn)(CompareFunctor*, Stack*);
typedef bool(__fastcall* UseDefaultFn)(CompareFunctor*);

struct CompareVtable
{
    CompareDataFn CompareData;           // 00
    UseDefaultFn UseDefaultStackIfNoMatch; // 08
};

// stack lookup functor that picks the stack with a given index
struct CompareFunctor
{
    const CompareVtable* vtable;  // 00
    unsigned int targetIndex;               // 08
};

// stack writer that stores a poison and its remaining uses
struct WriteFunctor
{
    const void* vtable;                 // 00
    bool shouldSplitStacks;             // 08
    bool transferEquippedToSplitStack;  // 09
    void* pPoison;                      // 10
    unsigned int uiUses;                // 18
};

struct Handle
{
    unsigned int iBits;  // 00
};

extern const CompareVtable BGSInventoryItem_CheckStackIDFunctor_vftable;  // stack index functor table
extern const void* const SetPoisonFunctor_vftable;              // poison writer table
extern unsigned int BSUntypedPointerHandle_21_5_hNull;                   // null handle bits
extern void* TaskQueueInterface_pInstance;                          // task queue

void BGSInventoryItem_WriteStackData(Item* a_this, StackPtr* a_stack, WriteFunctor* a_writeFunc);
void BGSInventoryItem_MergeStacks(Item* a_this);
void TaskQueueInterface_QueueInventoryItemStackUpdated(void* a_taskQueue, Handle* a_handle, void* a_object);

void BGSInventoryItem_Poison(Item* self, void* apPoison, unsigned int auiUses)
{
    Stack* pStack = self->spStackData;
    CompareFunctor useTopStack;
    useTopStack.vtable = &BGSInventoryItem_CheckStackIDFunctor_vftable;
    useTopStack.targetIndex = 0;
    WriteFunctor writeData;
    writeData.vtable = &SetPoisonFunctor_vftable;
    writeData.shouldSplitStacks = true;
    writeData.transferEquippedToSplitStack = false;
    writeData.pPoison = apPoison;
    writeData.uiUses = auiUses;
    Handle stackHandle;
    stackHandle.iBits = BSUntypedPointerHandle_21_5_hNull;

    if (pStack != NULL) {
        do {
            if (useTopStack.vtable->CompareData(&useTopStack, pStack))
                break;
            pStack = pStack->nextStack;
        } while (pStack != NULL);
    }

    if (pStack == NULL && useTopStack.vtable->UseDefaultStackIfNoMatch(&useTopStack))
        pStack = self->spStackData;

    if (pStack != NULL) {
        StackPtr spStack;
        spStack.pPtr = pStack;
        if (spStack.pPtr != NULL)
            _InterlockedIncrement(&spStack.pPtr->refCount);
        BGSInventoryItem_WriteStackData(self, &spStack, &writeData);
        BGSInventoryItem_MergeStacks(self);
        if (stackHandle.iBits != BSUntypedPointerHandle_21_5_hNull)
            TaskQueueInterface_QueueInventoryItemStackUpdated(TaskQueueInterface_pInstance, &stackHandle, self->pObject);
    }
}
}   // namespace ns_BGSInventoryItem_Poison

// @f4 0x1401a77e0
namespace ns_BGSInventoryItem_Enchant {
struct EnchantmentItem;

struct BGSInventoryItem
{
    struct Stack
    {
        uint64_t data;
        volatile long refCount;
        Stack* next;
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

    void* pObject;
    StackPointer spStackData;

    void Enchant(EnchantmentItem* apEnch) const;
};

struct Item
{
    void* pObject;
    BGSInventoryItem::StackPointer spStackData;
};

struct StackPtr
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

struct Handle
{
    uint32_t value;
};

struct CheckStackIDFunctorDispatch
{
    virtual bool CompareData(BGSInventoryItem::Stack*) = 0;
    virtual bool UseDefaultStackIfNoMatch() = 0;
};

extern uint64_t BGSInventoryItem_CheckStackIDFunctor_vftable;
extern uint64_t SetEnchantmentFunctor_vftable;
extern int BSUntypedPointerHandle_21_5_hNull;
extern void* TaskQueueInterface_pInstance;

void BGSInventoryItem_WriteStackData(Item*, StackPtr*, WriteFunctor*);
void BGSInventoryItem_MergeStacks(Item*);
void TaskQueueInterface_QueueInventoryItemStackUpdated(void*, Handle*, void*);

void BGSInventoryItem::Enchant(EnchantmentItem* apEnch) const
{
    CheckStackIDFunctor useTopStack;
    SetEnchantmentFunctor writeData;
    Handle oldValue;

    void* checkVtable = &BGSInventoryItem_CheckStackIDFunctor_vftable;
    useTopStack.uiTargetIndex = 0;

    BGSInventoryItem::Stack* stack = (&spStackData.pPtr)[0];
    (&useTopStack.vtable)[0] = checkVtable;

    (&writeData.vtable)[0] = &SetEnchantmentFunctor_vftable;
    writeData.bShouldSplitStacks = 1;
    writeData.bTransferEquippedToSplitStack = 0;
    writeData.pEnch = apEnch;
    writeData.usCharge = 0;

    oldValue.value = static_cast<uint32_t>(BSUntypedPointerHandle_21_5_hNull);

    while (stack)
    {
        CheckStackIDFunctorDispatch* check =
            reinterpret_cast<CheckStackIDFunctorDispatch*>(&useTopStack);
        if (check->CompareData(stack))
        {
            break;
        }
        stack = stack->next;
    }

    if (!stack)
    {
        CheckStackIDFunctorDispatch* check =
            reinterpret_cast<CheckStackIDFunctorDispatch*>(&useTopStack);
        if (check->UseDefaultStackIfNoMatch())
        {
            stack = spStackData.pPtr;
        }
    }

    if (stack)
    {
        StackPtr stackPtr;
        stackPtr.pPtr = stack;
        if (stackPtr.pPtr)
        {
            _InterlockedIncrement(&stackPtr.pPtr->refCount);
        }

        BGSInventoryItem_WriteStackData(
            reinterpret_cast<Item*>(const_cast<BGSInventoryItem*>(this)),
            &stackPtr,
            &writeData);
        BGSInventoryItem_MergeStacks(
            reinterpret_cast<Item*>(const_cast<BGSInventoryItem*>(this)));

        if (oldValue.value != static_cast<uint32_t>(BSUntypedPointerHandle_21_5_hNull))
        {
            TaskQueueInterface_QueueInventoryItemStackUpdated(
                TaskQueueInterface_pInstance,
                &oldValue,
                pObject);
        }
    }
}
}   // namespace ns_BGSInventoryItem_Enchant

// @f4 0x1401a7af0
namespace ns_BGSInventoryItem_RemoveFromStack {
// src: PC_PDB_2019 0x1401a7af0

class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pObject(0) {}
    BSTSmartPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->AddRef();
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->AddRef();
    }

    T* m_pObject;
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

        void AddRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }

        unsigned int m_uiRefCount;                                              // 0x08
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> m_spNext;      // 0x10
        ExtraDataList* m_pExtraData;                                            // 0x18
        unsigned int m_uiCount;                                                 // 0x20
        unsigned short m_usFlags;                                               // 0x24
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool BGSInventoryItem_CheckStackIDFunctor_CompareData(Stack* pStack);
        virtual bool BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch();
    };

    class CheckStackIDFunctor : public StackDataCompareFunctor
    {
    public:
        CheckStackIDFunctor(unsigned int auiStackID) : m_uiStackID(auiStackID) {}

        unsigned int m_uiStackID;   // 0x08
    };

    class StackDataWriteFunctor
    {
    public:
        StackDataWriteFunctor() : m_bSplit(false), m_bMerge(false) {}

        virtual void WriteDataImpl(TESBoundObject& arObject, Stack& arStack);
        void WriteData(TESBoundObject& arObject, Stack& arStack);

        bool m_bSplit;      // 0x08
        bool m_bMerge;      // 0x09
    };

    class ModCountFunctor : public StackDataWriteFunctor
    {
    public:
        int m_iCount;       // 0x10
    };

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abManualMerge,
                               BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahListOwner)
    {
        Stack* pStack = spStackData.m_pObject;
        while (pStack && !arCompare.BGSInventoryItem_CheckStackIDFunctor_CompareData(pStack))
            pStack = pStack->m_spNext.m_pObject;

        if (!pStack)
        {
            if (arCompare.BGSInventoryItem_StackDataCompareFunctor_UseDefaultStackIfNoMatch())
                pStack = spStackData.m_pObject;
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
    writeControl.m_iCount = -static_cast<int>(auiNumberToRemove);

    FindAndWriteStackData(comparitor, writeControl, abManualMerge, ahListOwner);

    return -writeControl.m_iCount;
}
}   // namespace ns_BGSInventoryItem_RemoveFromStack

// @f4 0x1401a7c00
namespace ns_BGSInventoryItem_IsAnyStackFlagged {
// src: reasoned (a linked list node with a 16-bit mask)
struct Node
{
    uint8_t         unk00[0x10];
    Node* next; // 0x10
    uint8_t         unk18[0xC];
    uint16_t        mask; // 0x24
};

// src: reasoned
struct List
{
    bool BGSInventoryItem_IsAnyStackFlagged(uint32_t bit) const;

    uint64_t        unk00;
    Node* head; // 0x08
};

// Whether any node has the bit set in its mask.
bool List::BGSInventoryItem_IsAnyStackFlagged(uint32_t bit) const
{
    int32_t result = 1;
    Node* node = head;
    do
    {
        if (!node)
            break;
        uint32_t mask = node->mask;
        node = node->next;
        result = (mask & (1 << bit)) ? 0 : result;
    } while (result == 1);
    return result == 0;
}
}   // namespace ns_BGSInventoryItem_IsAnyStackFlagged

// @f4 0x1401a7c40
namespace ns_BGSInventoryItem_GetStackCount {
struct BGSInventoryItem_GetStackCount_Base {
    uint64_t unk00;
    void* unk08;
};

struct BGSInventoryItem_GetStackCount_Node {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

extern "C" uint32_t BGSInventoryItem_GetStackCount(BGSInventoryItem_GetStackCount_Base* self)
{
    uint32_t count = 0;
    BGSInventoryItem_GetStackCount_Node* node = reinterpret_cast<BGSInventoryItem_GetStackCount_Node*>(self->unk08);
    if (node != nullptr) {
        do {
            node = reinterpret_cast<BGSInventoryItem_GetStackCount_Node*>(node->unk10);
            ++count;
        } while (node != nullptr);
    }
    return count;
}
}   // namespace ns_BGSInventoryItem_GetStackCount

// @f4 0x1401a7c70
namespace ns_BGSInventoryItem_GetStackAt {
struct BGSInventoryItem_GetStackAt_Node
{
    uint8_t             unk00[0x10];
    BGSInventoryItem_GetStackAt_Node* next; // 0x10
};

// Reasoned: the node at an index in the list (0x08), or none.
struct BGSInventoryItem_GetStackAt_List
{
    BGSInventoryItem_GetStackAt_Node* BGSInventoryItem_GetStackAt(uint32_t index) const;

    uint64_t            unk00;
    BGSInventoryItem_GetStackAt_Node* head; // 0x08
};

BGSInventoryItem_GetStackAt_Node* BGSInventoryItem_GetStackAt_List::BGSInventoryItem_GetStackAt(uint32_t index) const
{
    BGSInventoryItem_GetStackAt_Node* node = head;
    while (node && index-- != 0)
        node = node->next;
    return node;
}
}   // namespace ns_BGSInventoryItem_GetStackAt

// @f4 0x1401a7ca0
namespace ns_BGSInventoryItem_MergeStacks {
template <class T> struct StackOwner {
  T *ptr;
  StackOwner() : ptr(0) {}
  StackOwner(const StackOwner &other) : ptr(0) {
    T *value = other.ptr;
    if (value)
      value->retain();
    ptr = value;
  }
  ~StackOwner() {
    if (ptr)
      ptr->release();
  }
  void reset(T *value) {
    if (value != ptr) {
      T *old = ptr;
      if (value)
        value->retain();
      ptr = value;
      if (old)
        old->release();
    }
  }
  StackOwner &operator=(const StackOwner &other) {
    reset(other.ptr);
    return *this;
  }
  T *operator->() const { return ptr; }
};
struct ExtraDataList {
  bool ExtraDataList_CompareListForContainer(ExtraDataList *) throw();
  unsigned char ExtraDataList_GetQuickkeyIndex() throw();
  void SetFavorite(unsigned char) throw();
};
struct BGSInventoryItem {
  struct Stack {
    virtual ~Stack() throw();
    void retain() { _InterlockedIncrement(&refs); }
    void release() {
      if (!_InterlockedDecrement(&refs))
        delete this;
    }
    long refs;
    StackOwner<Stack> nextStack;
    ExtraDataList *extra;
    unsigned count;
    unsigned short flags;
  };
  void *object;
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
  Stack *current = hold(stackData.ptr);
  while (current) {
    Stack *other = hold(current->nextStack.ptr);
    bool restart = false;
    if (!current->count) {
      restart = RemoveStack(current);
    } else {
      if (current->flags & 7)
        equipped.reset(current);
      while (other) {

        if (!((current->flags ^ other->flags) & ~0x17) &&
            !current->extra->ExtraDataList_CompareListForContainer(other->extra)) {
          current->count += other->count;
          current->flags |= other->flags;
          unsigned char favorite = other->extra->ExtraDataList_GetQuickkeyIndex();
          if (favorite != 0xfe)
            current->extra->SetFavorite(favorite);
          if (RemoveStack(other)) {
            restart = true;
            break;
          }
        }
        assign(other, other->nextStack.ptr);
      }
    }
    assign(current, (restart ? stackData : current->nextStack).ptr);
    drop(other);
  }
  if (equipped.ptr && stackData.ptr != equipped.ptr) {
    Stack *prev = hold(stackData.ptr);
    while (prev) {
      if (prev->nextStack.ptr == equipped.ptr) {
        prev->nextStack = equipped->nextStack;
        equipped->nextStack = stackData;
        stackData = equipped;
        break;
      }
      assign(prev, prev->nextStack.ptr);
    }
    drop(prev);
  }
}
}   // namespace ns_BGSInventoryItem_MergeStacks

// @f4 0x1401a7f80
namespace ns_BGSInventoryItem_CheckStackIDFunctor_CompareData {
// Reasoned: counts down; true when the count was already 0.
struct BGSInventoryItem_CheckStackIDFunctor_CompareData_Counter
{
    bool BGSInventoryItem_CheckStackIDFunctor_CompareData();

    uint64_t unk00;
    uint32_t count; // 0x08
};

bool BGSInventoryItem_CheckStackIDFunctor_CompareData_Counter::BGSInventoryItem_CheckStackIDFunctor_CompareData()
{
    return count-- == 0;
}
}   // namespace ns_BGSInventoryItem_CheckStackIDFunctor_CompareData

// @f4 0x1401a7fa0
namespace ns_BGSInventoryItem_CheckExtraDataFunctor_CompareData {
struct BGSInventoryItem_CheckExtraDataFunctor_CompareData_Other
{
    uint8_t unk00[0x18];
    void*   key; // 0x18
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
    return key == other->key;
}
}   // namespace ns_BGSInventoryItem_CheckExtraDataFunctor_CompareData

// @f4 0x1401a7fc0
namespace ns_BGSInventoryItem_CompareExtraDataFunctor_CompareData {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
};

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
};

unsigned char ExtraDataList_CompareListForContainer(unsigned __int64, unsigned __int64);

unsigned char BGSInventoryItem_CompareExtraDataFunctor_CompareData(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	if (v0)
	{
	unsigned char r0 = ExtraDataList_CompareListForContainer(v0, apArg1->u18);
	unsigned __int64 v1 = r0;
	if ((unsigned char)v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_BGSInventoryItem_CompareExtraDataFunctor_CompareData

// @f4 0x1401a7ff0
namespace ns_BGSInventoryItem_HasExtraDataFunctor_CompareData {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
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

struct Data
{
    char pad00[8];
    Inner inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock lock;   // 0x20
};

struct Stack
{
    char pad00[0x18];
    Data* data;             // 0x18
};

class BGSInventoryItem
{
public:
    class HasExtraDataFunctor
    {
    public:
        virtual bool CompareData(Stack* stack);

        uint8_t type;                 // 0x08
    };
};

bool BGSInventoryItem::HasExtraDataFunctor::CompareData(Stack* stack)
{
    Data* d = stack->data;
    uint8_t id = type;
    bool found;
    {
        BSAutoWriteLock guard(&d->lock);
        found = d->inner.BaseExtraList_HasExtra(id);
    }
    return found;
}
}   // namespace ns_BGSInventoryItem_HasExtraDataFunctor_CompareData

// @f4 0x1401a8050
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

bool BGSInventoryItem_FindEquippedStackFunctor_CompareData(const void*, const Record* record)
{
    return (record->flags & 7) != 0;
}
}   // namespace ns_BGSInventoryItem_FindEquippedStackFunctor_CompareData

// @f4 0x1401a8060
namespace ns_BGSInventoryItem_IsUIEquivalentStackFunctor_CompareData {
// addr: 0x1401a8060
// src: reasoned name

extern "C" bool ExtraDataList_CompareListForUI(void* a1, void* a2);

struct Obj
{
    char pad000[0x18];
    void* m_p18;
    char pad020[4];
    uint16_t m_w24;
};

struct Self
{
    char pad000[8];
    Obj* m_p8;
};

bool BGSInventoryItem_IsUIEquivalentStackFunctor_CompareData(Self* self, Obj* a2)
{
    Obj* p = self->m_p8;
    if (p != a2)
    {
        if ((p->m_w24 & ~0x17) != (a2->m_w24 & ~0x17))
            return false;
        if (!ExtraDataList_CompareListForUI(p->m_p18, a2->m_p18))
            return true;
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_IsUIEquivalentStackFunctor_CompareData

// @f4 0x1401a80b0
namespace ns_BGSInventoryItem_StackDataWriteFunctor_WriteData {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" char BGSInventoryItem_InventoryCS;

struct Cls {
    virtual void BGSInventoryItem_StackDataWriteFunctor_WriteData_0(void* a, void* b);
};

extern "C" void BGSInventoryItem_StackDataWriteFunctor_WriteData(Cls* self, void* a, void* b)
{
    EnterCriticalSection(&BGSInventoryItem_InventoryCS);
    self->BGSInventoryItem_StackDataWriteFunctor_WriteData_0(a, b);
    LeaveCriticalSection(&BGSInventoryItem_InventoryCS);
}
}   // namespace ns_BGSInventoryItem_StackDataWriteFunctor_WriteData

// @f4 0x1401a8110
namespace ns_BGSInventoryItem_ClearEquipFlagsFunctor_WriteDataImpl {
struct Arg2;

struct Arg2
{
	char pad00[0x24];
	unsigned short u24;
};

void BGSInventoryItem_ClearEquipFlagsFunctor_WriteDataImpl(void*, void*, Arg2* apArg2)
{
	apArg2->u24 = apArg2->u24 & 0xfff0;
}
}   // namespace ns_BGSInventoryItem_ClearEquipFlagsFunctor_WriteDataImpl

// @f4 0x1401a8130
namespace ns_BGSInventoryItem_SetFlagFunctor_WriteDataImpl {
struct BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Target
{
    uint8_t  unk00[0x24];
    uint16_t flags; // 0x24
};

// Reasoned: sets or clears the configured flag bit on the target.
struct BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Setter
{
    void BGSInventoryItem_SetFlagFunctor_WriteDataImpl(void* unused, BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Target* target) const;

    uint8_t  unk00[0x10];
    uint32_t bit; // 0x10
    bool     set; // 0x14
};

void BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Setter::BGSInventoryItem_SetFlagFunctor_WriteDataImpl(void* unused, BGSInventoryItem_SetFlagFunctor_WriteDataImpl_Target* target) const
{
    uint32_t b = bit;
    if (set)
        target->flags |= (uint16_t)(1 << b);
    else
        target->flags &= ~(uint16_t)(1 << b);
}
}   // namespace ns_BGSInventoryItem_SetFlagFunctor_WriteDataImpl

// @f4 0x1401a8160
namespace ns_BGSInventoryItem_SetHealthFunctor_WriteDataImpl {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

extern void ExtraDataList_SetHealthPerc(ExtraDataList* extra, float timeLeft);

class SetTimeLeftFunctor : public StackDataWriteFunctor
{
public:
    void BGSInventoryItem_SetHealthFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack);
private:
    float timeLeft;
};

void SetTimeLeftFunctor::BGSInventoryItem_SetHealthFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack)
{
    ExtraDataList_SetHealthPerc(stack.extra, timeLeft);
}
}   // namespace ns_BGSInventoryItem_SetHealthFunctor_WriteDataImpl

// @f4 0x1401a8180
namespace ns_BGSInventoryItem_ModCountFunctor_WriteDataImpl {
struct BGSInventoryItem_ModCountFunctor_WriteDataImpl_Other
{
    uint8_t unk00[0x20];
    int32_t amount; // 0x20
};

// Reasoned: moves the other's amount (0x20) into this balance (0x10), never letting the total go negative.
struct BGSInventoryItem_ModCountFunctor_WriteDataImpl_Object
{
    void BGSInventoryItem_ModCountFunctor_WriteDataImpl(void* unused, BGSInventoryItem_ModCountFunctor_WriteDataImpl_Other* other);

    uint8_t unk00[0x10];
    int32_t balance; // 0x10
};

void BGSInventoryItem_ModCountFunctor_WriteDataImpl_Object::BGSInventoryItem_ModCountFunctor_WriteDataImpl(void* unused, BGSInventoryItem_ModCountFunctor_WriteDataImpl_Other* other)
{
    int32_t b = balance;
    int32_t total = other->amount + b;
    if (total < 0)
    {
        balance = b - total;
        other->amount = 0;
    }
    else
    {
        other->amount = total;
    }
}
}   // namespace ns_BGSInventoryItem_ModCountFunctor_WriteDataImpl

// @f4 0x1401a84b0
namespace ns_BGSInventoryItem_FindAndWriteStackData {
class BGSInventoryItem;
bool BGSInventoryItem_FindAndWriteStackData(uint8_t *self,int64_t *a1,uint64_t a2,char a3, uint8_t *a5);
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

bool BGSInventoryItem_FindAndWriteStackData(uint8_t *self,int64_t *a1,uint64_t a2,char a3, uint8_t *a5)
{
    char v1;
    bool v2;
    int64_t v3;

    v3 = *(int64_t *)(self + 8);
    do {
        if (v3 == 0) {
LAB:
            v1 = (*(char (**)(int64_t *))(*a1 + 8))(a1);
            if (v1 != '\0') {
                v3 = *(int64_t *)(self + 8);
            }
            if (v3 != 0) {
LocalLAB:
                BGSInventoryItem_WriteStackData(self,RefHandle(v3),(uint8_t *)(a2));
                if ((a3 == '\0') && (((BGSInventoryItem *)(self))->MergeStacks(), *(int *)a5 != BSUntypedPointerHandle_21_5_hNull)) {
                    TaskQueueInterface_QueueInventoryItemStackUpdated(TaskQueueInterface_pInstance,a5,*(uint8_t **)self);
                }
                v2 = true;
            }
            else {
                v2 = false;
            }
            return v2;
        }
        v1 = (*(char (**)(int64_t *, int64_t))*a1)(a1,v3);
        if (v1 != '\0') {
            if (v3 != 0) goto LocalLAB;
            goto LAB;
        }
        v3 = *(int64_t *)(v3 + 0x10);
    } while(true);
}
}   // namespace ns_BGSInventoryItem_FindAndWriteStackData

// @f4 0x1401a8580
namespace ns_BGSInventoryItem_MassWriteStackData {
class TESObjectREFR;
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
        Stack* pNext;                   // 0x10
    };

    class StackDataCompareFunctor
    {
    public:
        virtual bool CompareStackData(Stack* apStack);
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
        for (Stack* stack = spStackData; stack; stack = stack->pNext) {
            if (arCompareFunc.CompareStackData(stack))
                WriteStackData(BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount>(stack), arWriteFunc);
        }
        if (!abManualMerge) {
            MergeStacks();
            if (ahListOwner.IsValid())
                TaskQueueInterface_pInstance->QueueInventoryItemStackUpdated(ahListOwner, pObject);
        }
    }
}
}   // namespace ns_BGSInventoryItem_MassWriteStackData

// @f4 0x1401a8630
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

  void *pExtraData[3];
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
      ExtraDataList *pExtra = new ExtraDataList;
      pExtra->CopyList(spTargetStack->spExtra.pPointer);
      spNewStack = new Stack(pExtra, 1, spTargetStack->usFlags);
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

// @f4 0x1401a89c0
namespace ns_BGSInventoryItemEvent_Event_ctor {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
};

struct Member4_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	Member4_Object k4;
};

void InventoryInterface_Handle_ctor_BGSInventoryInterface(void*, unsigned __int64);
void InventoryInterface_Handle_dtor(unsigned __int64);

Object* BGSInventoryItemEvent_Event_ctor(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apThis->u0 = apArg1->u0;
	InventoryInterface_Handle_ctor_BGSInventoryInterface(&apThis->k4, auiArg2);
	InventoryInterface_Handle_dtor(auiArg2);
	return apThis;
}
}   // namespace ns_BGSInventoryItemEvent_Event_ctor

// @f4 0x1401a8a00
namespace ns_BGSInventoryItemEvent_RegisterSink {
struct Object;
struct Owner;
Owner* BGSInventoryItemEvent_QEventSource(Object* object);
void BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BGSInventoryItemEvent_RegisterSink(Object* object)
{
    BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink(BGSInventoryItemEvent_QEventSource(object), object);
}
}   // namespace ns_BGSInventoryItemEvent_RegisterSink

// @f4 0x1401a8a30
namespace ns_BGSInventoryItemEvent_UnregisterSink {
struct Object;
struct Owner;
Owner* BGSInventoryItemEvent_QEventSource(Object* object);
void BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BGSInventoryItemEvent_UnregisterSink(Object* object)
{
    BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(BGSInventoryItemEvent_QEventSource(object), object);
}
}   // namespace ns_BGSInventoryItemEvent_UnregisterSink

// @f4 0x1401a8a60
namespace ns_BGSInventoryItemEvent_NotifyOfItemStackUpdated {
struct BGSInventoryItemEvent
{
    int m0; // +0x0
};

struct TableId
{
    int m0; // +0x0
};

struct Event
{
    int m0; // +0x0
    TableId mTable; // +0x4
};

void* InventoryInterface_Handle_ctor_BGSInventoryInterface(void*, void*);
void InventoryInterface_Handle_dtor(void*);
void* BGSInventoryItemEvent_QEventSource();
void* BSTEventSource_BGSInventoryItemEvent_Event_Notify(void*, void*);

void BGSInventoryItemEvent_NotifyOfItemStackUpdated(BGSInventoryItemEvent* apThis, void* arOwner)
{
    {
        TableId table;
        void* result = InventoryInterface_Handle_ctor_BGSInventoryInterface(&table, arOwner);
        Event event;
        event.m0 = apThis->m0;
        InventoryInterface_Handle_ctor_BGSInventoryInterface(&event.mTable, result);
        InventoryInterface_Handle_dtor(result);
        void* result4 = BGSInventoryItemEvent_QEventSource();
        BSTEventSource_BGSInventoryItemEvent_Event_Notify(result4, &event);
        InventoryInterface_Handle_dtor(&event.mTable);
    }
    InventoryInterface_Handle_dtor(arOwner);
}
}   // namespace ns_BGSInventoryItemEvent_NotifyOfItemStackUpdated

// @f4 0x1401a8b40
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

struct InstanceData {
    virtual void DeleteThis(unsigned int aFlags);
    long refCount;
};

struct ObjectInstance {
    ~ObjectInstance() throw() {
        InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->refCount) == 0)
                data->DeleteThis(1);
        }
    }
    TESForm* pObject;
    InstanceData* spInstanceData;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(void* base, AllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);
extern "C" TBO_InstanceData* ExtraDataList_GetInstanceData(const ExtraDataList* extra) throw();
extern "C" void BGSObjectInstance_ctor_TESForm(ObjectInstance* instance, TESForm* form, TBO_InstanceData* data) throw();
extern "C" const BGSEquipSlot* BGSEquipType_GetEquipSlot_uint(const ObjectInstance& instance, unsigned int slotIndex) throw();

struct EquipSlotArray {
    void* heap;
    const BGSEquipSlot** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

struct Lambda {
    TESForm** item;
    EquipSlotArray* slots;
};

struct SlotFlags {
    uint32_t value;
};

struct Stack {
    char pad00[0x18];
    ExtraDataList* extra;
    char pad20[4];
    uint16_t flags;
};

int BGSInventoryItem_lambda_5cf4822e_operator_call(Lambda* self, Stack* arStack)
{
    if (!(arStack->flags & 7))
        goto done;
    {
        TESForm* form = *self->item;
        ObjectInstance instance;
        BGSObjectInstance_ctor_TESForm(&instance, form, ExtraDataList_GetInstanceData(arStack->extra));
        EquipSlotArray* array = self->slots;
        SlotFlags flags = { (arStack->flags & 7) };
        for (uint32_t i = 0; i < 3; ++i) {
            if ((flags.value & (1 << i)) != 0) {
                const BGSEquipSlot* slot = BGSEquipType_GetEquipSlot_uint(instance, i);
                AllocatorFunctor functor;
                functor.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = array;
                uint32_t index = BSTArrayBase_AddUninitialized(&array->size, functor, array->capacity, sizeof(const BGSEquipSlot*));
                functor.vtbl = BSTArrayBase_IAllocatorFunctor_vftable;
                new (array->data + index) const BGSEquipSlot*(slot);
            }
        }
    }
done:
    return 1;
}
}   // namespace ns_BGSInventoryItem_lambda_5cf4822e_operator_call

// @f4 0x1401a8c70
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
    EquipSlotArray& slots;
    const BGSObjectInstance& instance;

    uint32_t BGSInventoryItem_lambda_2f6af06e_operator_call(unsigned int aSlotIndex) const;
};

uint32_t Lambda::BGSInventoryItem_lambda_2f6af06e_operator_call(unsigned int aSlotIndex) const
{
    const BGSEquipSlot* slot = BGSEquipType_GetEquipSlot_uint(instance, aSlotIndex);
    EquipSlotArray& array = slots;
    uint32_t index = array.base.AddUninitialized(
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(reinterpret_cast<BSScrapArrayAllocator*>(&array)),
        array.capacity, sizeof(const BGSEquipSlot*));
    new (array.data + index) const BGSEquipSlot*(slot);
    return 1;
}
}   // namespace ns_BGSInventoryItem_lambda_2f6af06e_operator_call

// @f4 0x1401a8cf0
namespace ns_BGSInventoryItem_lambda_1ac02437_operator_call {
uint8_t ExtraDataList_GetQuickkeyIndex(void* source);

// BGSInventoryItem_lambda_1ac02437_operator_call: stores a converted byte through the pointer held by the first argument and tells whether it is 0xfe.  src: reasoned name (placeholder kept)
int BGSInventoryItem_lambda_1ac02437_operator_call(uint8_t** destination, void* source)
{
    **destination = ExtraDataList_GetQuickkeyIndex(source);
    return **destination == 0xfe;
}
}   // namespace ns_BGSInventoryItem_lambda_1ac02437_operator_call

// @f4 0x1401a8d40
namespace ns_BGSInventoryItem_lambda_efad530c_operator_call {
extern "C" int BGSInventoryItemUtils_GetInventoryValue(void* self, void* param);

struct BGSInventoryItem_lambda_efad530c_operator_call_Struct {
    void** unk00;
    uint8_t* unk08;
    int* unk10;
};

struct BGSInventoryItem_lambda_efad530c_operator_call_Arg {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int unk20;
};

extern "C" int BGSInventoryItem_lambda_efad530c_operator_call(BGSInventoryItem_lambda_efad530c_operator_call_Struct* self, BGSInventoryItem_lambda_efad530c_operator_call_Arg* arg)
{
    void* inner = *self->unk00;
    int result = BGSInventoryItemUtils_GetInventoryValue(inner, *(void**)((uint8_t*)arg + 0x18));
    uint8_t* flag = self->unk08;
    if (*flag != 0) {
        result *= arg->unk20;
    }
    *self->unk10 += result;
    return 1;
}
}   // namespace ns_BGSInventoryItem_lambda_efad530c_operator_call

// @f4 0x1401a8d90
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

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

extern EventSourceState evtSource_BGSInventoryItem;
extern uint32_t S2_BGSInventoryItem;
extern void atexit_BGSInventoryItemEvent_anonymous_namespace_QEventSource_evtSource();
extern int atexit_atonexit(void (*cleanup)());

EventSourceState* BGSInventoryItemEvent_QEventSource()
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

// @f4 0x1401a8e40
namespace ns_BGSInventoryItem_lambda_fdac44e2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryItem_lambda_fdac44e2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_lambda_fdac44e2_operator_call

// @f4 0x1401a8ec0
namespace ns_BGSInventoryItem_lambda_062a408e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSInventoryItem_lambda_062a408e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSInventoryItem_lambda_062a408e_operator_call

// @f4 0x1401a8f40
namespace ns_BGSInventoryItem_lambda_d810e933_operator_call {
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
}   // namespace ns_BGSInventoryItem_lambda_d810e933_operator_call

// @f4 0x1401a8fd0
namespace ns_BGSInventoryItem_lambda_b047d18e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSInventoryItem_lambda_b047d18e_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSInventoryItem_lambda_b047d18e_operator_call

// @f4 0x1401a8ff0
namespace ns_BGSInventoryItem_lambda_b047d18e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSInventoryItem_lambda_b047d18e_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSInventoryItem_lambda_b047d18e_helper_func_cdecl

// @f4 0x1401a9060
namespace ns_BGSInventoryItem_lambda_508a807f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_508a807f_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSInventoryItem_lambda_508a807f_operator_call

// @f4 0x1401a90b0
namespace ns_BGSInventoryItem_lambda_508a807f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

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
}   // namespace ns_BGSInventoryItem_lambda_508a807f_helper_func_cdecl

// @f4 0x1401a9110
namespace ns_BGSInventoryItem_lambda_c3acce02_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_c3acce02_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSInventoryItem_lambda_c3acce02_operator_call

// @f4 0x1401a9160
namespace ns_BGSInventoryItem_lambda_c3acce02_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSInventoryItem_lambda_c3acce02_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSInventoryItem_lambda_c3acce02_helper_func_cdecl

// @f4 0x1401a9280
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
uint32_t Find_BGSInventoryItemEvent_Event_ArrayEqualFunctor(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key, uint32_t start, BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSInventoryItemEvent_Event_ArrayEqualFunctor

// @f4 0x1401a92d0
namespace ns_Find_BSTEventSink_BGSInventoryItemEvent_Event {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSInventoryItemEvent_Event(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSInventoryItemEvent_Event

// @f4 0x1401a9320
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_2f6af06e {
class ScrapHeap;
class BGSEquipSlot;
class BGSObjectInstance;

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
    kStop,
    kContinue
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
    Unknown_SlotArray* pSlots;
    const BGSObjectInstance* pInstance;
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
            arFunctor.pSlots->Add(BGSEquipType::GetEquipSlot(*arFunctor.pInstance, i));
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_2f6af06e

// @f4 0x1401a93d0
namespace ns_BGSInventoryItem_ForEachExtraList_lambda_1ac02437 {
struct ListItem;

uint8_t ExtraDataList_GetQuickkeyIndex(ListItem* item);

// Records each item's state; keeps going while the state is 0xfe (undecided).
struct StateVisitor
{
    uint8_t* state;

    int Visit(ListItem* item)
    {
        *state = ExtraDataList_GetQuickkeyIndex(item);
        return *state == 0xfe;
    }
};

struct ListNode
{
    uint8_t pad00[0x10];
    ListNode* next;  // 0x10
    ListItem* item;  // 0x18
};

struct ItemList
{
    void* owner;     // 0x00
    ListNode* head;  // 0x08

    int BGSInventoryItem_ForEachExtraList_lambda_1ac02437(StateVisitor& visitor);
};

// Visits the items in order until the visitor asks to stop; returns 1 when every item was visited.
int ItemList::BGSInventoryItem_ForEachExtraList_lambda_1ac02437(StateVisitor& visitor)
{
    int result = 1;
    for (ListNode* node = head; result == 1 && node; node = node->next)
        result = visitor.Visit(node->item);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_lambda_1ac02437

// @f4 0x1401a9420
namespace ns_BGSInventoryItem_ForEachExtraList_FindExtraFunctor {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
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

struct ExtraRWLock
{
    char pad0[8];
};

// The extra data list of one stack, with its own read/write lock.  // src: PDB 1.10.155
struct ExtraDataList
{
    char pad0[8];
    BaseExtraList extraData;                              // offset 0x08
    char pad1[0x20 - 8 - sizeof(BaseExtraList)];
    ExtraRWLock extraRWLock;                              // offset 0x20
};

extern "C" void BSReadWriteLock_LockForRead(ExtraRWLock* lock);   // BSReadWriteLock::LockForRead
extern "C" void BSReadWriteLock_UnlockRead(ExtraRWLock* lock);   // BSReadWriteLock::UnlockRead
extern "C" bool BaseExtraList_HasExtra(BaseExtraList* extraData, unsigned char type);  // BaseExtraList::HasExtra

// Holds the list lock for as long as it lives.
struct ReadGuard
{
    ExtraRWLock* pLock;
    explicit ReadGuard(ExtraRWLock* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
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
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* pStack = spStackData.pPtr;
    do
    {
        if (pStack == nullptr)
            break;

        ExtraDataList* pExtra = pStack->spExtra.pPtr;
        result = BSContainer::kContinue;

        unsigned char cExtra = arFunctor.cExtra;
        bool bHasExtra;
        {
            ReadGuard guard(&pExtra->extraRWLock);
            bHasExtra = BaseExtraList_HasExtra(&pExtra->extraData, cExtra);
        }

        if (bHasExtra)
        {
            arFunctor.bFound = true;
            result = BSContainer::kStop;
        }

        pStack = pStack->spNextStack.pPtr;
    } while (result == BSContainer::kContinue);

    return result;
}

template BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<FindExtraFunctor>(FindExtraFunctor&) const;
}   // namespace ns_BGSInventoryItem_ForEachExtraList_FindExtraFunctor

// @f4 0x1401a94c0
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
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

// A form.  src: RTTI
class TESForm;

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
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// Finds the owner of the first owned stack of an item.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
struct GetItemOwnershipFunctor {
    BSContainer::ForEachResult operator()(ExtraDataList* extra)
    {
        owner = extra->ExtraDataList_GetOwner();
        return owner == 0 ? BSContainer::kContinue : BSContainer::kStop;
    }

    TESForm* owner;
};

// Calls the functor on the extra data of each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachExtraList<GetItemOwnershipFunctor>(GetItemOwnershipFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(stack->extra);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_GetItemOwnershipFunctor

// @f4 0x1401a9670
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
        const BGSInventoryItem& item;
        const bool& bScale;
        int& total;
    };

    int ForEachStack(const Functor& arFunctor) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: PC_PDB_2019 0x1401a9670
int BGSInventoryItem::ForEachStack(const Functor& arFunctor) const
{
    Stack* stack = spStackData;
    bool done = false;
    while (!done)
    {
        if (!stack) done = true;
        else
        {
            TESBoundObject* obj = arFunctor.item.pObject;
            int value = BGSInventoryItemUtils::GetInventoryValue(obj, *stack->spExtra);
            if (arFunctor.bScale)
                value *= stack->uiCount;
            arFunctor.total += value;
            stack = stack->spNext;
        }
    }
    return 1;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_efad530c

// @f4 0x1401a97b0
namespace ns_BGSInventoryItem_ForEachStack_GetStealValueFunctor {
// addr: 0x1401a97b0
// src: reasoned

void* ExtraDataList_GetOwner(void* handle);

struct Node
{
    char pad00[0x10];
    Node* next;       // 0x10
    void* handle;               // 0x18
    uint32_t amount;            // 0x20
};

struct Totals
{
    uint8_t any;                // 0x00
    char pad01[7];
    void* target;               // 0x08
    uint32_t multiplier;        // 0x10
    int32_t remaining;          // 0x14
    uint32_t total;             // 0x18
};

struct List
{
    char pad00[8];
    Node* head;       // 0x08

    int BGSInventoryItem_ForEachStack_GetStealValueFunctor(Totals* totals);
};

int List::BGSInventoryItem_ForEachStack_GetStealValueFunctor(Totals* totals)
{
    int result = 1;
    Node* node = head;
    while (result == 1 && node)
    {
        void* owner = ExtraDataList_GetOwner(node->handle);
        uint8_t allowAny = (owner == 0 && totals->any != 0);
        int matchTarget = (owner != 0 && owner == totals->target);
        if (allowAny | static_cast<uint8_t>(matchTarget))
            totals->total += node->amount * totals->multiplier;

        totals->remaining -= node->amount;
        node = node->next;
        result = totals->remaining > 0;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetStealValueFunctor

// @f4 0x1401a9830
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
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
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

// A form.  src: RTTI
class TESForm;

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
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        int32_t count;         // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(F& functor);
    template <class F>
    BSContainer::ForEachResult ForEachExtraList(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

namespace {
// Adds up the value of all stacks of an item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetValueFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        int32_t count = stack.count;
        value += TESValueForm::GetFormValue(object, stack.extra->ExtraDataList_GetInstanceData()) * count;
        return BSContainer::kContinue;
    }

    TESForm* object;
    int32_t value;  // src: reasoned (+0x8)
};
}

// Calls the functor on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<GetValueFunctor>(GetValueFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetValueFunctor

// @f4 0x1401a9890
namespace ns_BGSInventoryItem_ForEachStack_GetWeightFunctor {
struct TESForm;

// Item data of one list entry; resolves the form it stands for.
struct EntryItem {
    TESForm* ExtraDataList_GetInstanceData();
};

// Per-form value lookup used by the accumulator.
struct FormValueSource {
    float TESWeightForm_GetFormWeight(TESForm* form);
};

// One entry of the singly linked list.
struct ListEntry {
    uint64_t unk00;
    uint64_t unk08;
    ListEntry* next;
    EntryItem* item;
    uint32_t count;
};

// Running total: the value source and the sum of value * count.
struct ValueTotal {
    FormValueSource* source;
    float total;
};

struct EntryList {
    uint64_t unk00;
    ListEntry* head;

    int BGSInventoryItem_ForEachStack_GetWeightFunctor(ValueTotal* sum);
};

// Adds value(form) * count of every entry to the running total; always asks to continue (1).
int EntryList::BGSInventoryItem_ForEachStack_GetWeightFunctor(ValueTotal* sum)
{
    ListEntry* entry = head;
    bool done = false;
    while (!done) {
        if (!entry) {
            done = true;
        } else {
            uint32_t count = entry->count;
            TESForm* form = entry->item->ExtraDataList_GetInstanceData();
            sum->total += sum->source->TESWeightForm_GetFormWeight(form) * static_cast<float>(count);
            entry = entry->next;
        }
    }
    return 1;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_GetWeightFunctor

// @f4 0x1401a9940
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
bool IsInArray_BGSInventoryItemEvent_Event_ArrayEqualFunctor(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key, BSTEventSinkBGSInventoryItemEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSInventoryItemEvent_Event_ArrayEqualFunctor

// @f4 0x1401a99a0
namespace ns_IsInArray_BSTEventSink_BGSInventoryItemEvent_Event {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSInventoryItemEvent_Event(BSTEventSinkBGSInventoryItemEvent_EventPtrArray& array, BSTEventSinkBGSInventoryItemEvent_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSInventoryItemEvent_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSInventoryItemEvent_Event

// @f4 0x1401a9a00
namespace ns_BGSLoadGameBuffer_LoadFormID_TESBoundObject {
// src: RTTI
class TESBoundObject : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a TESBoundObject; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_TESBoundObject(Reader* reader, TESBoundObject** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<TESBoundObject*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESBoundObject

// @f4 0x1401a9a90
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

// @f4 0x1401a9ad0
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

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSInventoryItemEvent_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1401a9da0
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

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<BGSInventoryItemEvent::Event>
struct BGSInventoryItemEvent_EventSource {
    BSSpinLock lock;
    BGSInventoryItemEvent_EventSinkPtrArray sinks;
    BGSInventoryItemEvent_EventSinkPtrArray pendingRegisters;
    BGSInventoryItemEvent_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_BGSInventoryItemEvent_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void BGSInventoryItemEvent_EventSource::BSTEventSource_BGSInventoryItemEvent_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_dtor

// @f4 0x1401a9f30
namespace ns_BSTSmartPointer_operator_assign_BGSInventoryItem {
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* object;

    SmartPointer* BSTSmartPointer_operator_assign_BGSInventoryItem(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BGSInventoryItem(const SmartPointer& other)
{
    RefCounted* newObject = other.object;
    RefCounted* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->refCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSInventoryItem

// @f4 0x1401a9f70
namespace ns_BSTSmartPointer_operator_assign_BGSInventoryItem_2 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BGSInventoryItem_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BGSInventoryItem_2(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSInventoryItem_2

// @f4 0x1401aa170
namespace ns_GetItemOwnershipFunctor_operator_call {
struct GetItemOwnershipFunctor_operator_call_Key;
void* ExtraDataList_GetOwner(GetItemOwnershipFunctor_operator_call_Key* key);

// Reasoned: looks the key up into the result; returns whether nothing was found.
int32_t GetItemOwnershipFunctor_operator_call(void** result, GetItemOwnershipFunctor_operator_call_Key* key)
{
    void* found = ExtraDataList_GetOwner(key);
    *result = found;
    return found == NULL;
}
}   // namespace ns_GetItemOwnershipFunctor_operator_call

// @f4 0x1401aa1a0
namespace ns_GetStealValueFunctor_operator_call {
// Visitor over item stacks: counts the stack toward the total when its owner is the wanted one (or, when allowed, it
// has no owner), and keeps going while items remain to be consumed.

void* ExtraDataList_GetOwner(void* a_extra);  // the stack's owner

struct ItemStack
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	void* extra;     // 18
	int32_t count;   // 20
};

struct OwnedCountVisitor
{
	uint32_t GetStealValueFunctor_operator_call(ItemStack* a_stack);  // 1: continue, 0: stop

	bool allowUnowned;     // 00
	void* owner;           // 08
	int32_t valueEach;     // 10
	int32_t remaining;     // 14
	int32_t total;         // 18
};

uint32_t OwnedCountVisitor::GetStealValueFunctor_operator_call(ItemStack* a_stack)
{
	void* stackOwner = ExtraDataList_GetOwner(a_stack->extra);
	bool match = !stackOwner && allowUnowned;
	match |= stackOwner && stackOwner == owner;
	if (match)
		total += a_stack->count * valueEach;
	remaining -= a_stack->count;
	return remaining > 0 ? 1 : 0;
}
}   // namespace ns_GetStealValueFunctor_operator_call

// @f4 0x1401aa210
namespace ns_GetValueFunctor_operator_call {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

unsigned __int64 ExtraDataList_GetInstanceData(unsigned __int64);
unsigned int TESValueForm_GetFormValue(unsigned __int64, unsigned __int64);

unsigned int GetValueFunctor_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u20;
	unsigned __int64 r0 = ExtraDataList_GetInstanceData(apArg1->u18);
	unsigned __int64 v1 = r0;
	unsigned int r1 = TESValueForm_GetFormValue(apThis->u0, v1);
	apThis->u8 = apThis->u8 + ((unsigned int)r1 * v0);
	return 1;
}
}   // namespace ns_GetValueFunctor_operator_call

// @f4 0x1401aa250
namespace ns_GetWeightFunctor_operator_call {
// The source object.  src: reasoned name
struct Some
{
    char pad000[0x18];
    void* m_p18;   // 0x18
    unsigned int m_i20;   // 0x20
};

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;   // 0x00
    float m_f8;   // 0x08
};

// Resolves the source.  src: reasoned name
extern "C" void* ExtraDataList_GetInstanceData(void* a1);

// Samples the value.  src: reasoned name
extern "C" float TESWeightForm_GetFormWeight(void* a1, void* a2);

// Accumulates the sampled value.
// src: reasoned name
int GetWeightFunctor_operator_call(Self* self, Some* a2)
{
    unsigned int n = a2->m_i20;
    float v = TESWeightForm_GetFormWeight(self->m_p0, ExtraDataList_GetInstanceData(a2->m_p18));
    float fn = (float)n;
    float acc = v * fn;
    self->m_f8 += acc;
    return 1;
}
}   // namespace ns_GetWeightFunctor_operator_call

// @f4 0x1401aa2c0
namespace ns_BGSInventoryItem_Stack_scalar_deleting_dtor {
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
}   // namespace ns_BGSInventoryItem_Stack_scalar_deleting_dtor

// @f4 0x1401aa330
namespace ns_BSTArray_Add_BGSInventoryItemEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BGSInventoryItemEvent(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_Add_BGSInventoryItemEvent

// @f4 0x1401aa390
namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Add {
// The scrap-backed allocator of the array.  src: reasoned name
class BSScrapArrayAllocator
{
public:
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array: scrap allocator followed by the element count.  src: reasoned name
struct PointerArray
{
    BSScrapArrayAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// src: reasoned name — appends a pointer to the array.
uint32_t BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Add(PointerArray* self, void** value)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&self->m_kAllocator);

    uint32_t index = self->m_kBase.AddUninitialized(functor, capacity, sizeof(void*));

    void** element = (void**)((uint8_t*)self->m_kAllocator.m_pData + (size_t)index * sizeof(void*));
    if (element)
        *element = *value;

    return index;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSScrapArrayAllocator_Add

// @f4 0x1401aa3f0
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

// @f4 0x1401aa430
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

// @f4 0x1401aa470
namespace ns_BSTArray_Clear_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSInventoryItemEvent

// @f4 0x1401aa4a0
namespace ns_IsFavoriteFunctor_CompareData {
extern bool ExtraDataList_IsFavorite(const void *extraData);
// src: RTTI for the functor, reasoned inventory-stack favorite test.
class IsFavoriteFunctor {
public:
  virtual bool operator()(const void *stack);
  uint32_t stackIndex;
};
bool IsFavoriteFunctor::operator()(const void *stack) {
  if (stackIndex-- == 0) {
    return ExtraDataList_IsFavorite(*reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(stack) + 0x18));
  }
  return false;
}
}   // namespace ns_IsFavoriteFunctor_CompareData

// @f4 0x1401aa4c0
namespace ns_BSTArray_DestructItems_BGSInventoryItemEvent {
void BSTArray_DestructItems_BGSInventoryItemEvent()
{
}
}   // namespace ns_BSTArray_DestructItems_BGSInventoryItemEvent

// @f4 0x1401aa4d0
namespace ns_BGSInventoryItem_Stack_GetFlags {
// An object with a 16-bit set of flags at +0x24.
struct FlagHolder_1401aa4d0
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	int unk20;               // 20
	unsigned short m_flags;  // 24

	unsigned short BGSInventoryItem_Stack_GetFlags(unsigned short a_mask) const;
};

// The flags that are also set in a_mask.
unsigned short FlagHolder_1401aa4d0::BGSInventoryItem_Stack_GetFlags(unsigned short a_mask) const
{
	return m_flags & a_mask;
}
}   // namespace ns_BGSInventoryItem_Stack_GetFlags

// @f4 0x1401aa4e0
namespace ns_BGSInventoryEquipSlots_GetSlotCount {
extern "C" uint32_t BGSInventoryEquipSlots_GetSlotCount(uint32_t* self)
{
    uint32_t val = *self;
    uint32_t rax = 0;

    if (val != 0)
    {
        do {
            val &= (val - 1);
            rax++;
        } while (val != 0);
    }

    return rax;
}
}   // namespace ns_BGSInventoryEquipSlots_GetSlotCount

// @f4 0x1401aa500
namespace ns_BGSInventoryItem_HasMultipleStacks {
struct BGSInventoryItem_HasMultipleStacks_Data
{
    uint8_t unk00[0x10];
    void*   object; // 0x10
};

// Reasoned: whether the data at 0x08 holds an object.
struct BGSInventoryItem_HasMultipleStacks_Owner
{
    bool BGSInventoryItem_HasMultipleStacks() const;

    uint64_t            unk00;
    BGSInventoryItem_HasMultipleStacks_Data* data; // 0x08
};

bool BGSInventoryItem_HasMultipleStacks_Owner::BGSInventoryItem_HasMultipleStacks() const
{
    return data->object != NULL;
}
}   // namespace ns_BGSInventoryItem_HasMultipleStacks

// @f4 0x1401aa510
namespace ns_BGSInventoryItem_Stack_InsertStack {
struct InventoryStack;

struct StackPtr
{
    InventoryStack* stack;

    void Set(InventoryStack* replacement);
};

struct InventoryStack
{
    virtual ~InventoryStack();

    long references;
    StackPtr next;

    void BGSInventoryItem_Stack_InsertStack(InventoryStack* stack);
};

inline void StackPtr::Set(InventoryStack* replacement)
{
    InventoryStack* previous = stack;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        stack = replacement;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
            delete previous;
    }
}

void InventoryStack::BGSInventoryItem_Stack_InsertStack(InventoryStack* stack)
{
    if (stack)
    {
        stack->next.Set(next.stack);
        next.Set(stack);
    }
}
}   // namespace ns_BGSInventoryItem_Stack_InsertStack

// @f4 0x1401aa5f0
namespace ns_BSTArray_MoveItems_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_BGSInventoryItemEvent

// @f4 0x1401aa620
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
class Unknown1401aa620;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401aa620 {
public:
    virtual ~UnknownSink1401aa620();
    virtual int ProcessEvent(const UnknownEvent1401aa620* event, Unknown1401aa620* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401aa620 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401aa620*> sinks;
    BSTArray<UnknownSink1401aa620*> pendingRegisters;
    BSTArray<UnknownSink1401aa620*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BGSInventoryItemEvent_Event_Notify(const UnknownEvent1401aa620* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401aa620::BSTEventSource_BGSInventoryItemEvent_Event_Notify(const UnknownEvent1401aa620* event)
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
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_Notify

// @f4 0x1401aaa20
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_RegisterSink

// @f4 0x1401aabf0
namespace ns_BSTArray_RemoveFast_BGSInventoryItemEvent {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_BGSInventoryItemEvent(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::BSTArray_RemoveFast_BGSInventoryItemEvent(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BGSInventoryItemEvent

// @f4 0x1401aacc0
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
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BGSInventoryItemEvent(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BGSInventoryItemEvent_Event_UnregisterSink

// @f4 0x1401aae60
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

void MatchEquippedAndFavoriteDataFunctor_WriteDataImpl(__int64 a0, __int64 a1, __int64 a2)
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

    unsigned char v1018;
    __int64 v1027;
    __int64 v1028;

    unsigned char v1034;
    __int64 v1043;
    unsigned int v1044;
    unsigned char t1;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1004 = (__int64)((__int64)(a2));
    t1 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1003) + 36) & (unsigned char)7);
    v1005 = (__int64)((__int64)(a0));
    if (t1 != (unsigned char)0) {
        unsigned int v1007;
        v1006 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a2)) + 36));
        v1007 = (unsigned int)(v1006 & (unsigned int)(-8));
        Help_2(a2, v1007, v1008, a0);
        {
            unsigned int& v1009_in1 = v1009;
            __int64& v1008_in1 = v1008;
            unsigned short& v1010_in1 = v1010;
            unsigned short& v1011_in1 = v1011;
            unsigned int& v1007_in1 = v1007;
            __int64& a2_in1 = a2;
            v1009_in1 = (unsigned int)(*(unsigned short*)((char*)(v1008_in1) + 36));
            v1010_in1 = (unsigned short)((unsigned short)(v1009_in1) & (unsigned short)7);
            v1011_in1 = (unsigned short)((unsigned short)(v1007_in1) | v1010_in1);
            *(unsigned short*)((char*)((__int64)(a2_in1)) + 36) = (unsigned short)(v1011_in1);
        }
    }
    v1012 = (__int64)(*(__int64*)((signed char*)((__int64)(a0)) + 16));
    __int64 v1013;
    v1013 = (__int64)(*(__int64*)((char*)(v1012) + 24));
    v1018 = (unsigned char)ExtraDataList_IsFavorite((__int64)(v1013));
    __int64 v1029;
    if (v1018 != (unsigned char)0) {
        Help_1(v1027, v1005, v1028, v1004, v1029, v1034);
        v1043 = (__int64)(v1028);
        v1044 = (unsigned int)(v1034);
        ExtraDataList_SetFavorite((__int64)(v1043), (int)((int)(v1044)));
    }
    return;
}
}   // namespace ns_MatchEquippedAndFavoriteDataFunctor_WriteDataImpl

// @f4 0x1401aaee0
namespace ns_RemoveFavoriteFunctor_WriteDataImpl {
class ExtraDataList;

extern bool RemoveFavoriteExtraData(ExtraDataList* data);

struct Record_1401aaee0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    ExtraDataList* extraData;
};

// src: reasoned - removes favorite extra data from the record's data list.
bool RemoveFavoriteFromRecord(const void*, const void*, const Record_1401aaee0* record)
{
    return RemoveFavoriteExtraData(record->extraData);
}
}   // namespace ns_RemoveFavoriteFunctor_WriteDataImpl

// @f4 0x1401aaef0
namespace ns_SetEnchantmentFunctor_WriteDataImpl {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned short u18;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void ExtraDataList_SetEnchantmentData(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void SetEnchantmentFunctor_WriteDataImpl(Object* apThis, void*, Arg2* apArg2)
{
	ExtraDataList_SetEnchantmentData(apArg2->u18, apThis->u10, apThis->u18, 0);
}
}   // namespace ns_SetEnchantmentFunctor_WriteDataImpl

// @f4 0x1401aaf10
namespace ns_SetFavoriteFunctor_WriteDataImpl {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned char u10;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void ExtraDataList_SetFavorite(unsigned __int64, unsigned int);

void SetFavoriteFunctor_WriteDataImpl(Object* apThis, void*, Arg2* apArg2)
{
	ExtraDataList_SetFavorite(apArg2->u18, apThis->u10);
}
}   // namespace ns_SetFavoriteFunctor_WriteDataImpl

// @f4 0x1401aaf20
namespace ns_SetPoisonFunctor_WriteDataImpl {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

class AlchemyItem;
extern void ExtraDataList_SetPoison(ExtraDataList* extra, AlchemyItem* poison, uint32_t count);

class SetPoisonFunctor : public StackDataWriteFunctor
{
public:
    void SetPoisonFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack);
private:
    AlchemyItem* poison;
    uint32_t count;
};

void SetPoisonFunctor::SetPoisonFunctor_WriteDataImpl(TESBoundObject&, InventoryStack& stack)
{
    ExtraDataList_SetPoison(stack.extra, poison, count);
}
}   // namespace ns_SetPoisonFunctor_WriteDataImpl

// @f4 0x1401aaf40
namespace ns_BSTArray_begin_BGSInventoryItemEvent {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401aaf40 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_BGSInventoryItemEvent(Owner_1401aaf40* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_begin_BGSInventoryItemEvent

// @f4 0x1401aaf90
namespace ns_BSTArray_end_BGSInventoryItemEvent {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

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
}   // namespace ns_BSTArray_end_BGSInventoryItemEvent

// @f4 0x1401aafc0
namespace ns_std_numeric_limits_unsigned_int_max {
// Returns -1 (all bits set).
int std_numeric_limits_unsigned_int_max() { return -1; }
}   // namespace ns_std_numeric_limits_unsigned_int_max

// @f4 0x1429aef40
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

// @f4 0x1429aefb0
namespace ns_init_DEG_15_BGSInventoryItem {
extern float DEG_1_BGSInventoryItem;
extern float DEG_15_BGSInventoryItem;

// Derives one global setting from another at startup.
void init_DEG_15_BGSInventoryItem()
{
    DEG_15_BGSInventoryItem = DEG_1_BGSInventoryItem * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSInventoryItem

// @f4 0x1429aefd0
namespace ns_init_DEG_1_BGSInventoryItem {
extern float DEG_TO_RAD_BGSInventoryItem;
extern float DEG_1_BGSInventoryItem;

void init_DEG_1_BGSInventoryItem()
{
    DEG_1_BGSInventoryItem = DEG_TO_RAD_BGSInventoryItem;
}
}   // namespace ns_init_DEG_1_BGSInventoryItem

// @f4 0x1429aeff0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryItem {
extern unsigned char EmptyIdentifierSC_BGSInventoryItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSInventoryItem, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSInventoryItem

// @f4 0x1429af000
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSInventoryItem {
extern float fHk2BSScaleSC_BGSInventoryItem;
extern float fBS2HkScaleSC_BGSInventoryItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSInventoryItem()
{
    fBS2HkScaleSC_BGSInventoryItem = 1.0f / fHk2BSScaleSC_BGSInventoryItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSInventoryItem

// @f4 0x1429af020
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInventoryItem {
extern float DEG_15_BGSInventoryItem;
extern float fMaxAngleToConsiderForwardC_BGSInventoryItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInventoryItem()
{
    fMaxAngleToConsiderForwardC_BGSInventoryItem = DEG_15_BGSInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSInventoryItem

// @f4 0x1429af040
namespace ns_init_Movement_Constants_fSmallAngleS_BGSInventoryItem {
extern float DEG_1_BGSInventoryItem;
extern float fSmallAngleS_BGSInventoryItem;

void init_Movement_Constants_fSmallAngleS_BGSInventoryItem()
{
    fSmallAngleS_BGSInventoryItem = DEG_1_BGSInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSInventoryItem

// @f4 0x1429af060
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInventoryItem {
extern float DEG_1_BGSInventoryItem;
extern float fSmallAngleSpeedS_BGSInventoryItem;

void init_Movement_Constants_fSmallAngleSpeedS_BGSInventoryItem()
{
    fSmallAngleSpeedS_BGSInventoryItem = DEG_1_BGSInventoryItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSInventoryItem

// @f4 0x1429af080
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

// @f4 0x1429af0b0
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
namespace ns_atexit_BGSInventoryItem_InventoryCS {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BGSInventoryItem_InventoryCS;

void atexit_BGSInventoryItem_InventoryCS()
{
    DeleteCriticalSection(&BGSInventoryItem_InventoryCS);
}
}   // namespace ns_atexit_BGSInventoryItem_InventoryCS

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
