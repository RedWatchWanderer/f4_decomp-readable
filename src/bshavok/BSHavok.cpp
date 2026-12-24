// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dbb030
namespace ns_BSCRC32_CRC_BSThread_BSThread_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSThread_BSThread_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSThread_BSThread_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BSThread_BSThread_u_int

// @f4 0x141dbb050
namespace ns_BSCRC32_CRC_BSThread_BSThread_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSThread_BSThread_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSThread_BSThread_u_int_BSIntToType_8

// @f4 0x141dbb070
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSHavok {
class BSThread;
class bhkThreadMemoryRouter
{
public:
    ~bhkThreadMemoryRouter();
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    volatile long lRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pPointer;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);
    T* pPointer;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arRHS)
    {
        if (&arRHS != this) {
            First = arRHS.First;
            Second = arRHS.Second;
        }
        return *this;
    }
    T1 First;
    T2 Second;
};

struct BSTScatterTableDefaultKVStorage {};

template <class K>
struct BSTScatterTableDefaultHashPolicy {};

template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    ~BSTScatterTableEntry() { pNext = 0; }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    K Key;                          // +0x00
    V Value;                        // +0x08
    BSTScatterTableEntry* pNext;    // +0x18
};

template <class K, class V, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class E>
    struct Allocator;
};

template <class K, class V, class Storage, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct AlwaysMatchExtractValueFunctor
    {
        bool operator()(value_type& arValue)
        {
            rValue = arValue;
            return true;
        }
        value_type& rValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor);

    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;        // +0x08
    unsigned int uiLastFree;    // +0x0c
    entry_type* pSentinel;      // +0x10
};

typedef BSTTuple<BSTSmartPointer<bhkThreadMemoryRouter, BSTSmartPointerIntrusiveRefCount>, unsigned int> RouterTuple;
typedef BSTScatterTableEntry<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage> RouterEntry;
typedef BSTScatterTableTraits<const BSThread*, RouterTuple, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BSThread*>,
    BSTStaticHashMapBase<const BSThread*, RouterTuple, 96, BSTScatterTableDefaultHashPolicy>::Allocator<RouterEntry>,
    128> RouterTraits;
typedef BSTScatterTableKernel<RouterTraits> RouterKernel;

// src: PC_PDB_2019 0x141dbb070
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(entry_type* apTable, unsigned int auiHashValue, const key_type& arKey, F& arFunctor)
{
    bool bRemoved = false;
    if (apTable) {
        entry_type* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (pEntry->pNext) {
            entry_type* pPrev = 0;
            do {
                if (pEntry->Key == arKey && arFunctor(pEntry->Value)) {
                    bRemoved = true;
                    entry_type* pNext = pEntry->pNext;
                    if (pNext == pSentinel) {
                        if (pPrev)
                            pPrev->pNext = pSentinel;
                        pEntry->~entry_type();
                    } else {
                        pEntry->~entry_type();
                        memcpy_s(pEntry, sizeof(entry_type), pNext, sizeof(entry_type));
                        pNext->pNext = 0;
                    }
                    ++uiFree;
                } else {
                    pPrev = pEntry;
                    pEntry = pEntry->pNext;
                }
            } while (!bRemoved && pEntry != pSentinel);
        }
    }
    return bRemoved;
}

template bool RouterKernel::ConditionalRemoveAt<RouterKernel::AlwaysMatchExtractValueFunctor>(RouterEntry*, unsigned int, const BSThread* const&, RouterKernel::AlwaysMatchExtractValueFunctor&);
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSHavok

// @f4 0x141dbb190
namespace ns_BSTScatterTableKernel_GetAt_BSHavok {
void BSTSmartPointer_operator_assign_BSHavok(void* dest, void* src);

struct HashNode {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
    HashNode* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t unk08;
    HashNode* end;
};

struct ValueSlot {
    uint64_t unk00;
    uint32_t unk08;
};

bool BSTScatterTableKernel_GetAt_BSHavok(HashTable* table, HashNode* buckets, uint32_t hash, uint64_t* key, ValueSlot* out)
{
    HashNode* found = 0;

    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        HashNode* node = (HashNode*)((char*)buckets + index * 32);
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (!node)
                    break;
            } while (node != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        ValueSlot* slot = (ValueSlot*)&found->unk08;
        if (slot != (ValueSlot*)((char*)out + 0)) {
            BSTSmartPointer_operator_assign_BSHavok(out, slot);
            out->unk08 = slot->unk08;
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSHavok

// @f4 0x141dbb230
namespace ns_BSTScatterTableBase_KillTable_BSHavok {
struct RefCountedBlock;
void bhkThreadMemoryRouter_dtor(RefCountedBlock*);
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct Object {
    void* key;
    void* value;
    uint64_t unk10;
    void* unk18;
};

struct Table {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t pad[0x1008];
    Object* entries;
};

typedef void (*Callback)(Object*, void** value);

void BSTScatterTableBase_KillTable_BSHavok(Table* table, Callback callback, bool freeEntries)
{
    Object* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        while (remaining--)
        {
            if (entry->unk18 != 0)
            {
                callback(entry, &entry->value);
                void* object = entry->value;
                entry->unk18 = 0;
                if (object != nullptr && _InterlockedDecrement((long*)object) == 0)
                {
                    bhkThreadMemoryRouter_dtor((RefCountedBlock*)object);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, object, 0);
                }
            }
            ++entry;
        }
        if (freeEntries)
        {
            table->count = 0;
            table->entries = nullptr;
        }
    }
    else
    {
        table->count = 0;
    }
    table->unk08 = table->count;
    table->unk0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSHavok

// @f4 0x141dbb320
namespace ns_BSTScatterTableKernel_SetAt_BSHavok {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSThread;
struct RouterObject {
    volatile long refCount;
};
struct RouterPtr {
    RouterObject* pPtr;
    RouterPtr(const RouterPtr& arOther) : pPtr(arOther.pPtr) {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->refCount);
    }
    RouterPtr& BSTSmartPointer_operator_assign_BSHavok(const RouterPtr& arOther);
};
struct RouterValue {
    RouterPtr router;
    unsigned int uiCount;
    RouterValue(const RouterValue& arOther) : router(arOther.router), uiCount(arOther.uiCount) {}
    RouterValue& operator=(const RouterValue& arOther) {
        if (&arOther != this) {
            router.BSTSmartPointer_operator_assign_BSHavok(arOther.router);
            uiCount = arOther.uiCount;
        }
        return *this;
    }
};
struct HandlePair {
    BSThread const* key;
    RouterValue value;
    HandlePair(BSThread const* const& aKey, const RouterValue& aValue) : key(aKey), value(aValue) {}
};
struct HandleEntry {
    HandlePair pair;
    HandleEntry* next;
};
struct NoOpFunctor {};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_BSHavok(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSHavok(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x141dbb320
bool HandleKernel::BSTScatterTableKernel_SetAt_BSHavok(HandleEntry* apTable, unsigned int auiHashValue, BSThread const* const& aKey, const RouterValue& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            new (&pEntry->pair) HandlePair(aKey, aValue);
            pEntry->next = pSent;
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->pair.key == aKey) {
                    pIter->pair.value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_BSHavok(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(pEntry->pair.key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        HandleEntry* pNext = pEntry->next;
                        new (&pFree->pair) HandlePair(aKey, aValue);
                        pFree->next = pNext;
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        HandleEntry* pSent = pSentinel;
                        new (&pEntry->pair) HandlePair(aKey, aValue);
                                    pEntry->next = pSent;
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSHavok

// @f4 0x141dbb4d0
namespace ns_BSTScatterTableBase_SetAtImpl_BSHavok {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* outSlot, void*, unsigned int);
unsigned char BSTScatterTableKernel_SetAt_BSHavok(void* self, void* list, unsigned int index, void* item, void* arg5, void* arg6);
void BSTScatterTableBase_Rehash_BSHavok(void* self);
}

struct EntryOwner
{
    char pad_0[0x1018];
    void* entryList_1018;
};

// src: reasoned name
unsigned char ResolveEntryAndInvoke(EntryOwner* self, void** item, void* arg3, void* arg4)
{
    unsigned int slot;
    unsigned int index;
    unsigned char result;

    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&slot, *item, 0);
    index = slot;
    result = BSTScatterTableKernel_SetAt_BSHavok(self, self->entryList_1018, index, item, arg3, arg4);
    while (result == 0)
    {
        BSTScatterTableBase_Rehash_BSHavok(self);
        result = BSTScatterTableKernel_SetAt_BSHavok(self, self->entryList_1018, index, item, arg3, arg4);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSHavok

// @f4 0x141dbb8c0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSHavok {
// Releases a reference-counted object held at offset 8 and frees it when the count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct RefCountedData_141dbb8c0 {
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(RefCountedData_141dbb8c0* data);

struct RefHolder_141dbb8c0 {
    uint64_t unk00;
    RefCountedData_141dbb8c0* data;
};

void BSTScatterTableDefaultKVStorage_dtor_BSHavok(RefHolder_141dbb8c0* holder)
{
    RefCountedData_141dbb8c0* data = holder->data;
    if (data && _InterlockedDecrement(&data->refCount) == 0) {
        bhkThreadMemoryRouter_dtor(data);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(data, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSHavok

// @f4 0x141dbb920
namespace ns_BSTScatterTableEntry_dtor_BSHavok {
// BSTScatterTableEntry_dtor_BSHavok: clears the cached pointer and drops the shared block's reference; the last
// reference tears down the block and returns the block to the small-block pool.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct SharedBlock
{
    void bhkThreadMemoryRouter_dtor();

    long refCount;
};

struct SharedHandle
{
    void BSTScatterTableEntry_dtor_BSHavok();

    void* unk00;
    SharedBlock* block;
    void* unk10;
    void* cached;
};

void SharedHandle::BSTScatterTableEntry_dtor_BSHavok()
{
    SharedBlock* shared = block;
    cached = 0;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        shared->bhkThreadMemoryRouter_dtor();
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, 0);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSHavok

// @f4 0x141dbb980
namespace ns_BSTScatterTableKernel_dtor_BSHavok {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_dtor_BSHavok()
{
}
}   // namespace ns_BSTScatterTableKernel_dtor_BSHavok

// @f4 0x141dbb990
namespace ns_BSTSingletonSDM_HavokThreadMemorySink_BSTSingletonSDMOpStaticBuffer_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_354;

void BSTSingletonSDM_HavokThreadMemorySink_BSTSingletonSDMOpStaticBuffer_dtor()
{
    BSTSingletonSDMBase_pinstanceS_354 = 0;
}
}   // namespace ns_BSTSingletonSDM_HavokThreadMemorySink_BSTSingletonSDMOpStaticBuffer_dtor

// @f4 0x141dbb9a0
namespace ns_BSTSingletonSDMBase_dtor_BSHavok {
extern void* BSTSingletonSDMBase_pinstanceS_354;

void BSTSingletonSDMBase_dtor_BSHavok()
{
    BSTSingletonSDMBase_pinstanceS_354 = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_BSHavok

// @f4 0x141dbb9b0
namespace ns_BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_dtor()
{
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_HavokThreadMemorySink_dtor

// @f4 0x141dbb9c0
namespace ns_BSTSmartPointer_dtor_BSHavok {
struct RefCountedBlock;

// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock_141dbb9c0
{
    volatile long refCount;
};
void bhkThreadMemoryRouter_dtor(RefCountedBlock*);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTSmartPointer_dtor_BSHavok(RefCountedBlock_141dbb9c0** slot)
{
    RefCountedBlock_141dbb9c0* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    bhkThreadMemoryRouter_dtor((RefCountedBlock*)object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTSmartPointer_dtor_BSHavok

// @f4 0x141dbba40
namespace ns_BSTTuple_dtor_BSHavok {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Intrusive reference count of the block released below.
struct RefCountedBlock
{
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(RefCountedBlock* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Drops the count of the held block; the last owner runs its finaliser and
// hands the block to the default allocator.
void BSTTuple_dtor_BSHavok(RefCountedBlock** slot)
{
    RefCountedBlock* object = *slot;
    if (object == nullptr)
        return;

    if (_InterlockedDecrement(&object->refCount) != 0)
        return;

    bhkThreadMemoryRouter_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSTTuple_dtor_BSHavok

// @f4 0x141dbbab0
namespace ns_HavokThreadMemorySink_dtor {
extern unsigned char HavokThreadMemorySink_vftable[];  // HavokThreadMemorySink vftable
extern unsigned char BSTEventSink_BSThreadEvent_ThreadEvent_vftable[];  // BSTEventSink<BSThreadEvent::ThreadEvent> vftable
extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager init fence
extern unsigned HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;         // thread-memory map size
extern unsigned HavokThreadMemorySink_HavokThreadMemoryMap_uiFree;         // thread-memory map free count
extern unsigned HavokThreadMemorySink_HavokThreadMemoryMap_uiLastFree;         // thread-memory map last free count
extern void* HavokThreadMemorySink_HavokThreadMemoryMap_pTable;            // thread-memory map table
extern void* BSTSingletonSDMBase_pinstanceS_354;            // singleton instance pointer

// Thread-local allocation tag at .tls + 0x9c0.
extern "C" __declspec(thread) int etMemContextS_2;

extern void BSThreadEvent_UnregisterSink(void* apSink);                        // BSThreadEvent::UnregisterSink
extern void BSTScatterTableKernel_NoOpFunctor_BSHavok(void* apKey, void* apValue);          // map slot functor
extern void bhkThreadMemoryRouter_dtor(void* apRouter);                      // bhkThreadMemoryRouter::~bhkThreadMemoryRouter
extern void MemoryManager_UpdateInitState(void* apBuffer, void* apFence);       // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(void* apBuffer, void* apObject, bool abZero); // MemoryManager::Deallocate

// One slot of the thread-memory router map.  src: PDB 1.10.155
struct RouterTableEntry
{
    const void* pKey;              // 0x00  BSThread const*
    void* pRouter;                 // 0x08  BSTSmartPointer<bhkThreadMemoryRouter>
    unsigned int uiHash;           // 0x10
    char pad[4];                   // 0x14
    RouterTableEntry* pNext;       // 0x18
};

// Saves the thread-local allocation tag on construction.
struct ThreadMemorySinkTagGuard
{
    int saved;
    ThreadMemorySinkTagGuard() : saved(etMemContextS_2) { etMemContextS_2 = 50; }
};

struct HavokThreadMemorySink
{
    void* __vftable;  // 0x00
};

// ~HavokThreadMemorySink  // src: PC_PDB_2019 0x141dbbab0
void HavokThreadMemorySink_dtor(HavokThreadMemorySink* self)
{
    self->__vftable = (void*)HavokThreadMemorySink_vftable;
    ThreadMemorySinkTagGuard guard;

    BSThreadEvent_UnregisterSink(BSTSingletonSDMBase_pinstanceS_354);

    RouterTableEntry* pTable = (RouterTableEntry*)HavokThreadMemorySink_HavokThreadMemoryMap_pTable;
    unsigned int uiSize;
    if (pTable != nullptr)
    {
        uiSize = HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;
        if (uiSize != 0)
        {
            do
            {
                --uiSize;
                if (pTable->pNext != nullptr)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSHavok(&pTable->pKey, &pTable->pRouter);
                    void* pRouter = pTable->pRouter;
                    pTable->pNext = nullptr;
                    if (pRouter != nullptr &&
                        _InterlockedDecrement((long*)pRouter) == 0)
                    {
                        bhkThreadMemoryRouter_dtor(pRouter);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pRouter, false);
                    }
                }
                ++pTable;
            } while (uiSize != 0);
            uiSize = HavokThreadMemorySink_HavokThreadMemoryMap_uiSize;
        }
    }
    else
    {
        uiSize = 0;
        HavokThreadMemorySink_HavokThreadMemoryMap_uiSize = 0;
    }

    HavokThreadMemorySink_HavokThreadMemoryMap_uiFree = uiSize;
    HavokThreadMemorySink_HavokThreadMemoryMap_uiLastFree = uiSize;
    etMemContextS_2 = guard.saved;
    BSTSingletonSDMBase_pinstanceS_354 = nullptr;
    self->__vftable = (void*)BSTEventSink_BSThreadEvent_ThreadEvent_vftable;
}
}   // namespace ns_HavokThreadMemorySink_dtor

// @f4 0x141dbbbf0
namespace ns_BSTSmartPointer_operator_assign_BSHavok {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void bhkThreadMemoryRouter_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSHavok(Handle* handle, Handle* other)
{
    Counted* incoming = other->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            bhkThreadMemoryRouter_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSHavok

// @f4 0x141dbbc70
namespace ns_BSTSmartPointer_operator_assign_bhkThreadMemoryRouter {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void bhkThreadMemoryRouter_dtor(RefCountedObject* a_object);

struct RefCountedPtr
{
    RefCountedObject* ptr;
};

RefCountedPtr* BSTSmartPointer_operator_assign_bhkThreadMemoryRouter(RefCountedPtr* a_this, RefCountedObject* a_rhs)
{
    RefCountedObject* old = a_this->ptr;
    if (a_rhs != old) {
        if (a_rhs) {
            _InterlockedIncrement(&a_rhs->refCount);
        }
        a_this->ptr = a_rhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            bhkThreadMemoryRouter_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_bhkThreadMemoryRouter

// @f4 0x141dbbce0
namespace ns_BSTTuple_operator_assign {
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Assigns the source to the target: the common part with BSTSmartPointer_operator_assign_BSHavok and the 32-bit value at +0x8, unless both are
// the same object; returns the target.
char* BSTTuple_operator_assign(char* target, const char* source)
{
    if (source != target) {
        BSTSmartPointer_operator_assign_BSHavok(target, source);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
    return target;
}
}   // namespace ns_BSTTuple_operator_assign

// @f4 0x141dbbd30
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSHavok {
void BSTSmartPointer_operator_assign_BSHavok(void* target, const void* source);

// Assigns the source to the object the holder points to (BSTSmartPointer_operator_assign_BSHavok and the 32-bit value at +0x8), unless it is
// that object; answers true.
bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSHavok(char** holder, void* unused, const char* source)
{
    char* target = *holder;
    if (source != target) {
        BSTSmartPointer_operator_assign_BSHavok(target, source);
        *reinterpret_cast<uint32_t*>(target + 8) = *reinterpret_cast<const uint32_t*>(source + 8);
    }
    return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_BSHavok

// @f4 0x141dbbd70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSHavok {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    int m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* bhkThreadMemoryRouter_dtor(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSHavok(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m8;
    apArg1->m18 = 0;
    if (value != 0)
    {
        if (_InterlockedDecrement((long*)&value->m0) == 0)
        {
            bhkThreadMemoryRouter_dtor(value, apArg2);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSHavok

// @f4 0x141dbbe20
namespace ns_HavokThreadMemorySink_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void HavokThreadMemorySink_dtor(void*, int);

void* HavokThreadMemorySink_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    HavokThreadMemorySink_dtor(apArg1, apArg2);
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
}   // namespace ns_HavokThreadMemorySink_scalar_deleting_dtor

// @f4 0x141dbbe80
namespace ns_bhkThreadMemoryRouter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkThreadMemoryRouter_dtor(void*, int);

void* bhkThreadMemoryRouter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkThreadMemoryRouter_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkThreadMemoryRouter_scalar_deleting_dtor

// @f4 0x141dbbfa0
namespace ns_BSTHashMapBase_GetAt_BSHavok {
struct Arg1;
struct Object;
struct Local8;

struct Arg1
{
	unsigned __int64 u0;
};

struct Member8_Object
{
	char data[0x1018];
	unsigned __int64 u1018;
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(void*, unsigned __int64, unsigned int);
void BSTScatterTableKernel_GetAt_BSHavok(void*, unsigned __int64, unsigned int, Arg1*, unsigned __int64);

void BSTHashMapBase_GetAt_BSHavok(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Member8_Object* t = &apThis->k8;
	Local8 kLocal8;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&kLocal8, apArg1->u0, 0);
	BSTScatterTableKernel_GetAt_BSHavok(t, t->u1018, kLocal8.u0, apArg1, auiArg2);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSHavok

// @f4 0x142c00430
namespace ns_atexit_HavokThreadMemorySink_HavokThreadMemoryMap {
extern unsigned char HavokThreadMemorySink_HavokThreadMemoryMap_at_8[];
void BSTScatterTableBase_KillTable_BSHavok(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSHavok(void*);
void BSTScatterTableKernel_NoOpFunctor_BSHavok();

void atexit_HavokThreadMemorySink_HavokThreadMemoryMap()
{
    BSTScatterTableBase_KillTable_BSHavok(HavokThreadMemorySink_HavokThreadMemoryMap_at_8, BSTScatterTableKernel_NoOpFunctor_BSHavok, 1);
    BSTScatterTableKernel_dtor_BSHavok(HavokThreadMemorySink_HavokThreadMemoryMap_at_8);
}
}   // namespace ns_atexit_HavokThreadMemorySink_HavokThreadMemoryMap

// @f4 0x142c00460
namespace ns_atexit_HavokThreadMemorySink_MapLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_HavokThreadMemorySink_MapLock()
{
}
}   // namespace ns_atexit_HavokThreadMemorySink_MapLock

// @f4 0x142c00470
namespace ns_atexit_HavokStackThreadNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HavokStackThreadNameSC;
void BSFixedString_dtor(void *object);

void atexit_HavokStackThreadNameSC() { BSFixedString_dtor(&HavokStackThreadNameSC); }
}   // namespace ns_atexit_HavokStackThreadNameSC
