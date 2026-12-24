// Functions of bsanimation/BShkbHkxDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <stdint.h>
#include "havok_base.h"
#include "MemoryManager.h"

// @f4 0x1414ab050
namespace ns_LoadedBehavior_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, Object*, int);
void MemoryManager_UpdateInitState(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* LoadedBehavior_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m0 != 0)
    {
        HkRemoveReference(apArg1->m0);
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
}   // namespace ns_LoadedBehavior_scalar_deleting_dtor

// @f4 0x1414ab0f0
namespace ns_BShkbHkxDB_ProjectDBData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int numBytes);
    virtual void BlockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

struct ProjectDBData {
    const void* const* vtable;
    uint16_t unk08;
    uint16_t memSize;

    void BShkbHkxDB_ProjectDBData_dtor();
    ProjectDBData* BShkbHkxDB_ProjectDBData_scalar_deleting_dtor(uint32_t flags);
};

// Destroys the object and, when asked, returns its block to the thread's Havok heap.
ProjectDBData* ProjectDBData::BShkbHkxDB_ProjectDBData_scalar_deleting_dtor(uint32_t flags) {
    BShkbHkxDB_ProjectDBData_dtor();
    if (flags & 1) {
        int size = memSize == 0xffff ? 0x198 : memSize;
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, size);
    }
    return this;
}
}   // namespace ns_BShkbHkxDB_ProjectDBData_scalar_deleting_dtor

// @f4 0x1414ab150
namespace ns_BShkbHkxDB_QueuedHandles_scalar_deleting_dtor {
// The queue's vtables (primary, then the notify base's).  src: RTTI BShkbHkxDB::QueuedHandles
extern void* BShkbHkxDB_QueuedHandles_vftable_QueuedFile[];
extern void* BShkbHkxDB_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BShkbHkxDB_48(HandleArray* array, bool freeMemory) throw();   // BSTArray<...>::Clear
void BSTArrayBase_dtor(ArrayBase* base) throw();

// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: RTTI BSResource::IEntryDB<PostFlushNotify>
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BShkbHkxDB_48(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BShkbHkxDB::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BShkbHkxDB_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BShkbHkxDB_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* BShkbHkxDB_QueuedHandles_scalar_deleting_dtor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BShkbHkxDB_QueuedHandles_scalar_deleting_dtor

// @f4 0x1414ab200
namespace ns_BShkbHkxDB_StreamAdaptor_scalar_deleting_dtor {
// StreamAdaptor scalar deleting destructor (vtable slot 0): run the base-class
// destructor, then, when the delete flag is set, release the object through the
// per-thread memory manager with the size recorded in the object header.

class Manager;

class StreamAdaptor {
public:
    void* vftable;         // +0x00
    unsigned short unk08;  // +0x08
    unsigned short size;   // +0x0a
};

class Manager {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void Free(void* block, unsigned int size);  // +0x10
};

struct ThreadContext {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Manager* manager;  // +0x58
};

void BShkbHkxDB_StreamAdaptor_dtor(StreamAdaptor* self);

extern unsigned int hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

StreamAdaptor* BShkbHkxDB_StreamAdaptor_scalar_deleting_dtor(StreamAdaptor* self, int flags) {
    BShkbHkxDB_StreamAdaptor_dtor(self);
    if ((flags & 1) != 0) {
        unsigned int size = 0x20;
        unsigned short stored = self->size;
        if (stored != 0xffff) size = stored;
        ThreadContext* ctx = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        ctx->manager->Free(self, size);
    }
    return self;
}
}   // namespace ns_BShkbHkxDB_StreamAdaptor_scalar_deleting_dtor

// @f4 0x1414ab260
namespace ns_hkLoader_scalar_deleting_dtor {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

extern void hkLoader_dtor(hkReferencedObject* self);

void* hkLoader_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkLoader_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkLoader_scalar_deleting_dtor

// @f4 0x1414ab2c0
namespace ns_BShkbHkxDB_hkxDBData_scalar_deleting_dtor {
extern uint8_t* hkMemoryRouter_s_memoryRouter;
extern void* BShkbHkxDB_hkxDBData_vftable;
extern void* BSAnimationDBData_vftable;

struct Deleter {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Deleter* deleter;
};

struct Object {
    void* vtable;
    uint8_t unk08[2];
    uint16_t size;
    uint8_t unk0c[0x14];
    void* vtable20;
};

void hkLoader_dtor(Object* object);

Object* BShkbHkxDB_hkxDBData_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    object->vtable = &BShkbHkxDB_hkxDBData_vftable;
    object->vtable20 = &BSAnimationDBData_vftable;
    hkLoader_dtor(object);

    if (flags & 1)
    {
        uint32_t size = 0x30;
        uint16_t stored = object->size;
        if (stored != 0xffff)
            size = stored;

        TlsBlock* tls = (TlsBlock*)TlsGetValue((DWORD)(uintptr_t)hkMemoryRouter_s_memoryRouter);
        Deleter* deleter = tls->deleter;
        deleter->unk10(object, size);
    }

    return object;
}
}   // namespace ns_BShkbHkxDB_hkxDBData_scalar_deleting_dtor

// @f4 0x1414ab340
namespace ns_BSResource_REntryCache_AcquireIfExist_BSAnimationDBData {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }
};

class BSAnimationDBData;

namespace BShkbHkxDB {
struct DBTraits {};
}

namespace BSResource {

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {};

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

template <class TType, class TCArgs>
class Entry;

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    TEntry* AcquireIfExistImpl(const ID& arID) const;

public:
    TEntry* AcquireIfExist(const ID& arID);
};

typedef EntryCacheTraits<
    BSAnimationDBData*,
    EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs,
    DAP,
    64> AnimationCacheTraits;

// src: PC_PDB_2019 0x1414ab340
template <>
AnimationCacheTraits::TEntry* REntryCache<AnimationCacheTraits>::AcquireIfExist(const ID& arID)
{
    SpinBackoff spinCount;
    uint32_t expected = Ctrl.Value & 0x7fffffffU;
    uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
    while (prev != expected) {
        if (static_cast<int32_t>(prev) < 0) {
            spinCount.Wait();
            expected = Ctrl.Value;
        } else {
            expected = prev;
        }
        expected &= 0x7fffffffU;
        prev = Ctrl.CompareExchange(expected, expected + 1);
    }
    TEntry* pEntry = AcquireIfExistImpl(arID);
    Ctrl.Decrement();
    return pEntry;
}

} // namespace BSResource
}   // namespace ns_BSResource_REntryCache_AcquireIfExist_BSAnimationDBData

// @f4 0x1414ab3f0
namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSAnimationDBData {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry BSResource_REntryCache_deadbeef_BSAnimationDBData;

Entry** BSResource_REntryCache_Search_BSAnimationDBData(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl_BSAnimationDBData(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search_BSAnimationDBData(a_map, a_key, &BSResource_REntryCache_deadbeef_BSAnimationDBData);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &BSResource_REntryCache_deadbeef_BSAnimationDBData && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace ns_BSResource_REntryCache_AcquireIfExistImpl_BSAnimationDBData

// @f4 0x1414ab470
namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSAnimationDBData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

static inline long CompareExchange(volatile long* addr, volatile long& exchange, volatile long& comparand)
{
    return _InterlockedCompareExchange(addr, exchange, comparand);
}

void BSResource_REntryCache_AcquireReadCtrl_BSAnimationDBData(volatile long* lock, uint32_t* spin)
{
    long cur = *lock;
    cur &= 0x7fffffff;
    for (;;)
    {
        long comparand = cur;
        long exchange = cur + 1;
        long prev = CompareExchange(lock, exchange, comparand);
        if (prev == cur)
        {
            break;
        }
        if (prev < 0)
        {
            uint32_t n = *spin;
            if (n < 10000)
            {
                *spin = n + 1;
                Sleep(0);
                cur = *lock;
            }
            else
            {
                Sleep(1);
                cur = *lock;
            }
        }
        else
        {
            cur = prev;
        }
        cur &= 0x7fffffff;
    }
}
}   // namespace ns_BSResource_REntryCache_AcquireReadCtrl_BSAnimationDBData

// @f4 0x1414ab600
namespace ns_BSTArray_Add_BShkbHkxDB_48 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSTSmallArray with room for 48 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[6];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

struct Unknown_Field {
    void* unk00;
};

void BSFixedString_ctor_3(Unknown_Field* field, Unknown_Field* other) throw();

// An item of the array; moving it leaves the source empty.
struct Unknown_Item {
    Unknown_Item(Unknown_Item&& other)
    {
        unk00 = other.unk00;
        other.unk00 = nullptr;
        BSFixedString_ctor_3(&unk08, &other.unk08);
        unk10 = other.unk10;
        other.unk10 = 0xffffffff;
    }

    void* unk00;
    Unknown_Field unk08;
    uint32_t unk10;
};

// A BSTSmallArray of 24-byte items.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }

    uint32_t BSTArray_Add_BShkbHkxDB_48(Unknown_Item& item);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds an item at the end, moving it in; returns its index.
uint32_t Unknown::BSTArray_Add_BShkbHkxDB_48(Unknown_Item& item)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_48_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 24);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    new (Data() + index) Unknown_Item(static_cast<Unknown_Item&&>(item));
    return index;
}
}   // namespace ns_BSTArray_Add_BShkbHkxDB_48

// @f4 0x1414ab6b0
namespace ns_BSTObjectArena_Add_BSAnimationDBData {
struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct SourceObject
{
    void* unknown000;
};

struct DestinationObject
{
    void* unknown000;
};

DestinationObject* BSTObjectArena_Reserve_BSAnimationDBData(TargetObject* object, SourceObject* source);

uint32_t BSTObjectArena_Add_BSAnimationDBData(TargetObject* object, SourceObject* source)
{
    DestinationObject* result = BSTObjectArena_Reserve_BSAnimationDBData(object, source);
    if (result != NULL)
        result->unknown000 = source->unknown000;
    return object->unknown038 - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSAnimationDBData

// @f4 0x1414ab720
namespace ns_BSTArray_AddUninitialized_BShkbHkxDB_48 {
struct BSQueuedResourceCollectionBSResource_EntryDBBShkbHkxDB_DBTraits2_HandleEntry;  // BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry, BSTSmallArrayHeapAllocator<48>>
struct BSQueuedResourceCollectionBSResource_EntryDBBShkbHkxDB_DBTraits2_HandleEntryArraySmall48 : BSTSmallArrayHeapAllocator<48>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSQueuedResourceCollectionBSResource_EntryDBBShkbHkxDB_DBTraits2_HandleEntryArraySmall48::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<48>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::HandleEntry) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbHkxDB_48

// @f4 0x1414ab780
namespace ns_BSTObjectArena_Begin_BSAnimationDBData {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin_BSAnimationDBData(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_BSAnimationDBData

// @f4 0x1414ab800
namespace ns_BSResource_EntryDBBase_CancelEntry_BShkbHkxDB {
// BSResource::EntryDBBase<...>::CancelEntry
// src: PC_PDB_2019
//
// Pushes an entry onto the release queue: the bucket is chosen from the current queue
// count, so the queue fills as a ring. Buckets are 24 bytes and the live count follows
// the array.

struct Entry;

extern "C" int  BSResource_EntryDBBaseUtil_TryFailEntryAction(Entry *apEntry);
extern "C" void BSResource_EntryQueue_Push_BSAnimationDBData(void *apBucket, Entry *apEntry);

struct Bucket
{
    char m_pad[0x18];
};

struct EntryBucketQueue
{
    Bucket       m_Buckets[32];         // +0x0000
    unsigned int m_uiCount;             // +0x300
};

struct EntryDBBase
{
    char             m_pad00[0x22600];
    EntryBucketQueue ReleaseQueue;      // +0x22600

    void CancelEntry(Entry *apEntry);
};

void EntryDBBase::CancelEntry(Entry *apEntry)
{
    if (BSResource_EntryDBBaseUtil_TryFailEntryAction(apEntry) != 1)
        return;

    EntryBucketQueue &queue = ReleaseQueue;

    unsigned int a[1];
    a[0] = queue.m_uiCount + 31;

    Bucket *bucket = &queue.m_Buckets[a[0] & 31];
    BSResource_EntryQueue_Push_BSAnimationDBData(bucket, apEntry);
}
}   // namespace ns_BSResource_EntryDBBase_CancelEntry_BShkbHkxDB

// @f4 0x1414ab850
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_CancelLoads {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

void BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB(void*);

void BSResource_EntryDB_BShkbHkxDB_DBTraits_CancelLoads(Object* apArg1)
{
    BSResource_EntryDBBase_EmptyLoadQueue_BShkbHkxDB(&apArg1->m100);
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_CancelLoads

// @f4 0x1414ab860
namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear {
// src: PC_PDB_2019 0x1414ab860
// void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >::Clear(bool abFreeMemory) (BSAnimation/BShkbHkxDB.cpp):
// drops each loaded behaviour's Havok reference and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void deleteThisReferencedObject() const;   // slot 3

    void removeReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue - 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
            if ((short)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
    }

    T* m_pntr;
};

// src: PC_PDB_2019 (LoadedBehavior, reduced)
struct LoadedBehavior
{
    hkRefPtr<hkReferencedObject> spBehavior;
};

template void BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >::Clear(bool abFreeMemory);
}   // namespace ns_BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x1414ab920
namespace ns_BSTArray_Clear_BSAnimationDBData {
class BSAnimationDBData;

namespace BShkbHkxDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, uint32_t N> class EntryBucketQueue {
    public:
        EntryQueue<T> Buckets[N];
        uint32_t uiStep;

        // Puts the entry in the bucket before the current step.
        void Push(T* apEntry) {
            const uint64_t& ruiPrev = uiStep + (N - 1);
            Buckets[ruiPrev & (N - 1)].Push(apEntry);
        }
    };
}

typedef BSResource::EntryDB<BShkbHkxDB::DBTraits> HkxDB;
typedef BSResource::Entry<BSAnimationDBData*, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, HkxDB>::CArgs> HkxEntry;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits>;
}

extern "C" HkxDB* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

namespace BSResource {
    template <> class EntryDB<BShkbHkxDB::DBTraits> {
    public:
        static EntryDB* GetSingleton() { return BSTSingletonSDMBase_pinstanceS_BShkbHkxDB; }

        uint8_t unk000[0x22700];
        EntryBucketQueue<HkxEntry, 32> ReleaseQueue;
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* pE = pEntry;
            if (pE) {
                DB* pDB = DB::GetSingleton();
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pE))
                    pDB->ReleaseQueue.Push(pE);
            }
        }
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear(bool abFreeMemory);
};

typedef BSResource::RHandleType<HkxEntry, HkxDB> HkxHandle;

// src: PC_PDB_2019 0x1414ab920
template <>
void BSTArray<HkxHandle, BSTArrayHeapAllocator>::Clear(bool abFreeMemory) {
    HkxHandle* pData = static_cast<HkxHandle*>(data);
    if (pData) {
        uint32_t uiCount = size;
        for (uint32_t i = 0; i < uiCount; ++i)
            pData[i].~HkxHandle();
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSAnimationDBData

// @f4 0x1414ab9d0
namespace ns_BSTObjectArena_Clear_BSAnimationDBData {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_BSAnimationDBData(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSAnimationDBData

// @f4 0x1414abb20
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSAnimationDBData {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSAnimationDBData: clears the object's 0x4000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSAnimationDBData();

    uint64_t       table[0x800];  // 0
    Bucket buckets[4];    // 4000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSAnimationDBData()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSAnimationDBData

// @f4 0x1414abb60
namespace ns_BSTObjectArena_ClearFront_BSAnimationDBData {
// BSTObjectArena_ClearFront_BSAnimationDBData: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_BSAnimationDBData(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_BSAnimationDBData(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSAnimationDBData

// @f4 0x1414abbf0
namespace ns_BSTScatterTableKernel_ConstructEntry_BSAnimationDBData {
// Fills a freshly allocated entry when there is one: copies the name from a_name, the value a_value points to and
// the link a_next.

struct EntryName
{
	void BSFixedString_ctor_2(const EntryName& a_source);

	void* data;  // 00
};

struct NamedEntry
{
	EntryName name;  // 00
	void* value;     // 08
	void* next;      // 10
};

void BSTScatterTableKernel_ConstructEntry_BSAnimationDBData(NamedEntry* a_entry, void* a_next, const EntryName& a_name, void* const* a_value)
{
	if (a_entry) {
		a_entry->name.BSFixedString_ctor_2(a_name);
		a_entry->value = *a_value;
		a_entry->next = a_next;
	}
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSAnimationDBData

// @f4 0x1414abc40
namespace ns_BSTCreateFactoryManager_BSFixedString_BSAnimationDBData_32_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_BSAnimationDBData();
FactoryCreator* BSTFactoryManager_GetFactory_BSAnimationDBData(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSAnimationDBData(BSTSingletonImplicit_QInstance_BSAnimationDBData(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_BSAnimationDBData_32_Create

// @f4 0x1414abc80
namespace ns_BSTDerivedCreator_BShkbHkxDB_ProjectDBData_BSAnimationDBData_Create {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct ProjectAllocator
{
    virtual void Release();
    virtual void* Allocate(unsigned size);
};

struct ProjectThreadContext
{
    void* threadState;
    void* memoryRouter;
    void* frameAllocator;
    void* storageAllocator;
    void* jobContext;
    void* heapContext;
    void* scratchContext;
    void* resourceContext;
    void* animationContext;
    void* behaviorContext;
    void* projectContext;
    ProjectAllocator* projectAllocator;
};

struct AnimationDBData;

struct ProjectDBData
{
    void* dispatch;
    void* projectName;
    void* projectFile;
    void* projectState;
    AnimationDBData* AsAnimationData()
    {
        return reinterpret_cast<AnimationDBData*>(this + 1);
    }
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
ProjectDBData* BShkbHkxDB_ProjectDBData_ctor(void* storage);

AnimationDBData* BSTDerivedCreator_BShkbHkxDB_ProjectDBData_BSAnimationDBData_Create()
{
    ProjectThreadContext* thread = static_cast<ProjectThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* storage = thread->projectAllocator->Allocate(0x198);
    ProjectDBData* project = storage ? BShkbHkxDB_ProjectDBData_ctor(storage) : 0;
    return project ? project->AsAnimationData() : 0;
}
}   // namespace ns_BSTDerivedCreator_BShkbHkxDB_ProjectDBData_BSAnimationDBData_Create

// @f4 0x1414abcd0
namespace ns_BSTDerivedCreator_BShkbHkxDB_hkxDBData_BSAnimationDBData_Create {
class BSAnimationDBData
{
public:
    virtual ~BSAnimationDBData();
};

struct hkArrayVoid
{
    hkArrayVoid() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkLoader : public hkReferencedObject
{
public:
    hkLoader() {}
    virtual ~hkLoader();

    hkArrayVoid m_loaded;       // 10
};

namespace BShkbHkxDB
{
class hkxDBData : public hkLoader, public BSAnimationDBData
{
public:
    hkxDBData() : unk28(0) {}
    virtual ~hkxDBData();

    uint64_t unk28;
};
}

template <class Base>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template <class T, class Base>
class BSTDerivedCreator : public IBSTCreator<Base>
{
public:
    virtual Base* Create() const { return new T; }
};

// src: PC_PDB_2019 0x1414abcd0
template class BSTDerivedCreator<BShkbHkxDB::hkxDBData, BSAnimationDBData>;
}   // namespace ns_BSTDerivedCreator_BShkbHkxDB_hkxDBData_BSAnimationDBData_Create

// @f4 0x1414abd50
namespace ns_BSResource_REntryCache_Create_BSAnimationDBData {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor_BSResourceEntryDB(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create_BSAnimationDBData(void* owner, void* argument)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor_BSResourceEntryDB(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSResource_REntryCache_Create_BSAnimationDBData

// @f4 0x1414abdd0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbStateMachine {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_hkbStateMachine(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_hkbStateMachine

// @f4 0x1414abe10
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_int {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_int(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_int

// @f4 0x1414abe60
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Demand_ID {
void BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64);

void BSResource_EntryDB_BShkbHkxDB_DBTraits_Demand(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned __int64 auiArg4)
{
	BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData(auiArg0 + 0x100, 0, auiArg1, auiArg2, (unsigned char)auiArg3, auiArg4);
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Demand_ID

// @f4 0x1414abe90
namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Demand_char {
class BSAnimationDBData;

namespace BSResource {
    enum ErrorCode { EC_OK };
    struct ID {
        unsigned file;
        unsigned extension;
        unsigned directory;
        unsigned entry;
        ID(const char*);
    };
    template <class T, class D> class EntryDBTraits_;
}

namespace BSResource { template <class Traits> class EntryDB; template <class DB, class E> struct EntryDBTraits; template <class T, class A> class Entry; template <class E, class DB> class RHandleType; }

namespace BShkbHkxDB {
    struct DBTraits {
        class ArgsType {
        public:
            bool* pLoadedToken;
            void* DBDataType;
        };
    };
}

namespace BSResource {
    template <class DB, class E> struct EntryDBTraits { struct CArgs { }; };

    template <class E, class DB> class RHandleType { public: void* p; };
    template <class T, class A> class Entry { public: void* p; };

    class IEntryDB { public: virtual ~IEntryDB(); char pad[248]; };

    template <class T> class EntryDBBase {
    public:
        char pad[64];
    friend class EntryDB<BShkbHkxDB::DBTraits>;
    private:
        typedef RHandleType<Entry<BSAnimationDBData*, typename T::CArgs>, EntryDB<BShkbHkxDB::DBTraits> > Handle;
        ErrorCode Demand(const char* apNameText, const ID& aID, Handle& arResult, bool abCreateIfNotExist, const BShkbHkxDB::DBTraits::ArgsType& aArgs);
    };

    template <class Traits> class EntryDB : public IEntryDB, public EntryDBBase<EntryDBTraits<Traits, EntryDB<Traits> > > {
    public:
        typedef RHandleType<Entry<BSAnimationDBData*, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs>, EntryDB<Traits> > Handle;
        ErrorCode Demand(const char* apNameText, Handle& arResult, bool abCreateIfNotExist, const typename Traits::ArgsType& aArgs);
    };
}

// src: PC_PDB_2019 0x1414abe90
template <>
BSResource::ErrorCode BSResource::EntryDB<BShkbHkxDB::DBTraits>::Demand(const char* apNameText, Handle& arResult, bool abCreateIfNotExist, const BShkbHkxDB::DBTraits::ArgsType& aArgs)
{
    return EntryDBBase<EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> > >::Demand(apNameText, ID(apNameText), arResult, abCreateIfNotExist, aArgs);
}
}   // namespace ns_BSResource_EntryDB_BShkbHkxDB_DBTraits_Demand_char

// @f4 0x1414abf00
namespace ns_BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData {
struct BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData_Owner
{
    char  pad00[0x80];
    void* table;
};

void* BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(void* table, void* key, void* create);
void* BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(void* table, void* key);
void* BSResource_REntryCache_Acquire_lambda_4bc9d576(void* table, void* key, void* args);
void  BSResource_REntryCache_NoOpFunctor_BSAnimationDBData();
void  BSResource_SDirectory2_GetReader(void** name);
bool  BSResource_SDirectory2_Exists(void* name, void* key);
void  BSResource_SDirectory2_HandlePolicy_ReleaseReader(void* name);
void  BSResource_RHandleType_operator_assign_BShkbHkxDB(void** slot, void* value);
int   BSResource_EntryDBBase_DemandEntry_BShkbHkxDB(BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData_Owner* owner, void* context, void* entry, void** slot, void* extra, bool create);

// Finds (or creates) the entry for key, clears the slot if it already holds it,
// then hands the entry on to the next step.
int BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData(BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData_Owner* owner, void* context, void* key, void** slot, bool create, void* extra)
{
    void* entry;
    if (create)
    {
        entry = BSResource_REntryCache_Acquire_BSAnimationDBData_BShkbHkxDB(&owner->table, key, (void*)&BSResource_REntryCache_NoOpFunctor_BSAnimationDBData);
    }
    else
    {
        entry = BSResource_REntryCache_AcquireIfExist_BSAnimationDBData(&owner->table, key);
        if (entry)
            goto found;
        void* name;
        BSResource_SDirectory2_GetReader(&name);
        if (BSResource_SDirectory2_Exists(name, key))
        {
            void* args = &name;
            entry = BSResource_REntryCache_Acquire_lambda_4bc9d576(&owner->table, key, &args);
        }
        BSResource_SDirectory2_HandlePolicy_ReleaseReader(name);
    }
    if (!entry)
        return 1;
found:
    if (*slot == entry)
        BSResource_RHandleType_operator_assign_BShkbHkxDB(slot, 0);
    return BSResource_EntryDBBase_DemandEntry_BShkbHkxDB(owner, context, entry, slot, extra, create);
}
}   // namespace ns_BSResource_EntryDBBase_Demand_BShkbHkxDB_char_ID_BSAnimationDBData
