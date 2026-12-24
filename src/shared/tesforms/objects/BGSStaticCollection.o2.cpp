// Functions of shared/tesforms/objects/BGSStaticCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "BSSimpleList.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140302090
namespace ns_BGSStaticCollection_RootFacade_ctor_void {
extern "C" void BSFadeNode_ctor_void(void* self);
extern "C" void* BGSStaticCollection_RootFacade_vftable;

struct RootFacade {
    void* vtable;
    uint8_t unk08[0x1b8];
    void* unk1c0;
    void* unk1c8;
};

extern "C" RootFacade* BGSStaticCollection_RootFacade_ctor(RootFacade* self)
{
    BSFadeNode_ctor_void(self);
    self->vtable = &BGSStaticCollection_RootFacade_vftable;
    self->unk1c0 = nullptr;
    self->unk1c8 = nullptr;
    return self;
}
}   // namespace ns_BGSStaticCollection_RootFacade_ctor_void

// @f4 0x1403020d0
namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_dtor {
class DispatchInterface_3d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t QueuedFile_QueueMe(uint64_t);

extern unsigned char BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable[];

void BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_vftable);
    const uint64_t value191 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value191 == 0)) {
        QueuedFile_QueueMe(value191);
    }
    const uint64_t value331 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value331 == 0)) {
        const uint32_t atomicValue421 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value331 + 0x30)->fetch_sub(1) - 1);
        if (!(atomicValue421 != 0)) {
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value331);
            reinterpret_cast<DispatchInterface_3d*>(value331)->Invoke(1);
        }
    }
}
}   // namespace ns_BSAutoQueuedResourceCollection_QueuedBGSStaticCollection_dtor

// @f4 0x140302120
namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor {
// src: PC_PDB_2019 0x140302120
// BSSimpleList<BGSStaticCollection::REF_COL_DATA>::~BSSimpleList (Shared/TESForms/Objects/BGSStaticCollection.cpp):
// RemoveAll inlined. Written free because the shared BSSimpleList template does not declare the destructor yet.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}
    NiPoint3& operator=(const NiPoint3& kPt) { x = kPt.x; y = kPt.y; z = kPt.z; return *this; }

    float x;
    float y;
    float z;

};

// NiPoint3::ZERO (built at startup)
extern const NiPoint3 NiPoint3_ZERO_2;

class BGSStaticCollection
{
public:
    struct REF_COL_DATA
    {
        REF_COL_DATA() : kLocation(NiPoint3_ZERO_2), kAngle(NiPoint3_ZERO_2), fScale(-1.0f) {}

        NiPoint3 kLocation;
        NiPoint3 kAngle;
        float    fScale;
    };
};

void BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(BSSimpleList<BGSStaticCollection::REF_COL_DATA>* apList)
{
    while (apList->m_pkNext)
    {
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNext = apList->m_pkNext->m_pkNext;
        apList->m_pkNext->m_pkNext = 0;
        BSSimpleList<BGSStaticCollection::REF_COL_DATA>* pNode = apList->m_pkNext;
        if (pNode) {
            BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor(pNode);
            MemoryManager::GetSingleton().Deallocate(pNode, false);
        }
        apList->m_pkNext = pNext;
    }
    apList->m_item = BGSStaticCollection::REF_COL_DATA();
}
}   // namespace ns_BSSimpleList_BGSStaticCollection_REF_COL_DATA_dtor

// @f4 0x140302200
namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_dtor {
extern void BSMeshCombiner_DescEntry_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSMeshCombiner_DescEntry_dtor(data);
                data += 0x60;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_BSMeshCombiner_DescEntry_BSTArrayHeapAllocator_dtor

// @f4 0x140302270
namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_dtor {
// An intrusively reference-counted object held by pointer in the array.
struct RefCountedItem {
    virtual void Unk00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// One array element: a smart pointer to a reference-counted object and a second word.
struct RefCountedItemEntry {
    RefCountedItem* item;
    uint64_t unk08;
};

// A BSTArray of entries holding reference-counted objects.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_dtor(RefCountedItemArray* array)
{
    RefCountedItemEntry* items = (RefCountedItemEntry*)array->allocator.data;
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            uint64_t remaining = count;
            do {
                RefCountedItem* item = items->item;
                if (item) {
                    item->DecRefCount();
                }
                ++items;
            } while (--remaining);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_BSMeshCombiner_ShapeEntry_BSTArrayHeapAllocator_dtor

// @f4 0x1403022e0
namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor

// @f4 0x140302350
namespace ns_BSTArray_dtor_BGSStaticCollection {
void BSTArray_Clear_BGSStaticCollection(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_BGSStaticCollection(void* apArg1)
{
    BSTArray_Clear_BGSStaticCollection(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_BGSStaticCollection

// @f4 0x1403024e0
namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct RefObj {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    RefObj* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFront() {
        Page* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, head);
        head = next;
    }
    ~ChunkQueue();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~SmartPtr(); ++curItem; if (curItem >= &head->items[32]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_NiPointer_NiNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140302610
namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_dtor {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_COL_LAYER_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140302740
namespace ns_BSTScatterTableBase_dtor_BGSStaticCollection {
struct CacheKey;
struct CacheValue;
struct MemoryManager;

extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA(CacheKey** key, CacheValue** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CacheEntry
{
    CacheKey* key;
    CacheValue* value;
    CacheEntry* next;

    void Clear()
    {
        if (next)
        {
            BSTScatterTableKernel_NoOpFunctor_TESBoundObject_BSSimpleList_BGSStaticCollection_REF_COL_DATA(&key, &value);
            next = 0;
        }
    }
};

struct CacheTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;
};

inline void ReleaseEntries(CacheEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_BGSStaticCollection(CacheTable* table)
{
    CacheEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining--)
        {
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = 0;
        table->lastFreeIndex = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFreeIndex = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSStaticCollection

// @f4 0x140302870
namespace ns_ConcreteFormFactory_BGSStaticCollection_37_dtor {
class TESForm;
class BGSStaticCollection;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSStaticCollection, 37>::~ConcreteFormFactory()
{
    UnregisterFormFactory(37);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSStaticCollection_37_dtor

// @f4 0x1403028d0
namespace ns_std_Func_class_dtor_BGSStaticCollection {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_BGSStaticCollection(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BGSStaticCollection

// @f4 0x140302900
namespace ns_std_function_dtor_BGSStaticCollection {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BGSStaticCollection();
};

void ObjectStub::std_function_dtor_BGSStaticCollection()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BGSStaticCollection

// @f4 0x140302b10
namespace ns_BSMeshCombiner_dtor {
void BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor(uint64_t);
void BSMeshCombiner_DescEntry_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSMeshCombiner_dtor(int64_t *argument1)

{
  int64_t value1;
  uint64_t value2;

  BSTArray_NiPointer_BSTriShape_BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 3));
  value1 = *argument1;
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        BSMeshCombiner_DescEntry_dtor((uint64_t)(value1));
        value1 = value1 + 0x60;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_BSMeshCombiner_dtor

// @f4 0x140302b90
namespace ns_BSMeshCombiner_DescEntry_dtor {
// addr: 0x140302b90
// src: PC_PDB_2019 0x140302b90
// src: public symbol name BSMeshCombiner::DescEntry::~DescEntry

void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct ShapeEntry
{
    ~ShapeEntry()
    {
        NiRefObject* p = shape;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->refCount);
            if (newCount == 0)
                p->DeleteThis();
        }
    }

    NiRefObject* shape;
    uint64_t unk08;
};

struct ShapeArray
{
    ~ShapeArray()
    {
        ShapeEntry* items = (ShapeEntry*)alloc.data;
        if (items)
        {
            int n = base.size;
            if (n)
            {
                uint64_t left = (uint32_t)n;
                for (uint64_t i = 0; i < left; ++i)
                    items[i].~ShapeEntry();
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&alloc);
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

struct DescEntry_140302b90
{
    void BSMeshCombiner_DescEntry_dtor();

    uint64_t uldesc;
    uint8_t shapes[3 * sizeof(ShapeArray)];
    uint32_t uiNumVerts;
    float fExtraLeafAnimData[2];
    bool bHasExtraLeafAnimData;
};

void DescEntry_140302b90::BSMeshCombiner_DescEntry_dtor()
{
    int count = 3;
    ShapeArray* p = (ShapeArray*)shapes + count;
    while (--count >= 0)
        (--p)->~ShapeArray();
}
}   // namespace ns_BSMeshCombiner_DescEntry_dtor

// @f4 0x140302c20
namespace ns_BGSStaticCollection_RootFacade_HandleArray_dtor {
struct BSTArray_140302c20 {
    BSTArrayBase base;
};

void BSTArray_Clear_BGSStaticCollection(BSTArray_140302c20* array, uint8_t flag);
void BSTArrayBase_dtor(void* functor);
void BSTArrayHeapAllocator_dtor(BSTArray_140302c20* array);

struct BSTArrayHolder {
    uint64_t unk00;
    BSTArray_140302c20 array;
};

void BGSStaticCollection_RootFacade_HandleArray_dtor(BSTArrayHolder* holder)
{
    BSTArray_140302c20* array = &holder->array;
    BSTArray_Clear_BGSStaticCollection(array, 1);
    BSTArrayBase_dtor((uint8_t*)array + 0x10);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BGSStaticCollection_RootFacade_HandleArray_dtor

// @f4 0x140302cf0
namespace ns_BGSStaticCollection_RootFacade_dtor {
// addr: 0x140302cf0
// src: PC_PDB_2019 0x140302cf0
// src: RTTI class BGSStaticCollection::RootFacade
extern "C" void BSResource_EntryQueue_Push_BGSDeferredPathHelper(void* queue, void* entry);
extern "C" void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(void* handleArray);
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* entry);
extern "C" void BSFadeNode_dtor(void* self);
extern "C" char* BSTSingletonSDMBase_pinstanceS_4;
extern void* BGSStaticCollection_RootFacade_vftable[];
struct RootFacade_140302cf0 {
    void** vt;
    char pad[0x1b8];
    void* handleArray;
    void* entry;
};
void BGSStaticCollection_RootFacade_dtor(RootFacade_140302cf0* self) {
    self->vt = BGSStaticCollection_RootFacade_vftable;
    void* entry = self->entry;
    if (entry) {
        char* db = BSTSingletonSDMBase_pinstanceS_4;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            unsigned t = *(unsigned*)(db + 0x8b700) + 0x1ff;
            unsigned long long idx = t ^ (t & 0xfffffe00u);
            BSResource_EntryQueue_Push_BGSDeferredPathHelper(db + (idx + idx * 2 + 0x110e0) * 8, entry);
        }
    }
    BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(self->handleArray);
    BSFadeNode_dtor(self);
}
}   // namespace ns_BGSStaticCollection_RootFacade_dtor

// @f4 0x140302da0
namespace ns_BSTSmartPointer_operator_assign_BGSStaticCollection {
struct RefObject
{
    long refCount;
};

struct RefPtr
{
    RefObject* object;
};

void BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(RefObject* object);

RefPtr* BSTSmartPointer_operator_assign_BGSStaticCollection(RefPtr* self, RefPtr* source)
{
    RefObject* newObject = source->object;
    RefObject* oldObject = self->object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
            _InterlockedIncrement(&newObject->refCount);
        self->object = newObject;
        BSTSmartPointerIntrusiveRefCount_Release_BGSStaticCollection_RootFacade_HandleArray(oldObject);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSStaticCollection

// @f4 0x140302dd0
namespace ns_BSTSmartPointer_operator_assign_QueuedBGSStaticCollection {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_QueuedBGSStaticCollection(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_QueuedBGSStaticCollection(RefObject* other)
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
}   // namespace ns_BSTSmartPointer_operator_assign_QueuedBGSStaticCollection

// @f4 0x140302e30
namespace ns_SettingT_INISettingCollection_operator_assign_bool {
struct FlaggedObject_140302e30 {
    void* unk00;
    uint8_t flag;
};

void SettingHandlerMap_SettingUpdated(FlaggedObject_140302e30* self);

FlaggedObject_140302e30* SettingT_INISettingCollection_operator_assign_bool(FlaggedObject_140302e30* self, bool value)
{
    self->flag = (uint8_t)value;
    SettingHandlerMap_SettingUpdated(self);
    return self;
}
}   // namespace ns_SettingT_INISettingCollection_operator_assign_bool

// @f4 0x140302e60
namespace ns_hkRefPtr_hkLocalFrame_operator_assign_hkRefPtr_hkLocalFrame {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void AddRef()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    }

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hkLocalFrame_operator_assign_hkRefPtr_hkLocalFrame(const PackedRefPointer& other);
};

// Copy assignment: takes a reference on the new object, then drops the old one.
void PackedRefPointer::hkRefPtr_hkLocalFrame_operator_assign_hkRefPtr_hkLocalFrame(const PackedRefPointer& other)
{
    PackedRefObject* newObject = other.object;
    if (newObject && newObject->ownerCount)
        newObject->AddRef();
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = other.object;
}
}   // namespace ns_hkRefPtr_hkLocalFrame_operator_assign_hkRefPtr_hkLocalFrame

// @f4 0x140302f40
namespace ns_Setting_operator_assign_bool {
struct FlaggedObject_140302e30;

struct FlaggedObject {
    void* unk00;
    uint8_t flag;
};
void SettingHandlerMap_SettingUpdated(FlaggedObject_140302e30*);

FlaggedObject* Setting_operator_assign_bool(FlaggedObject* self, bool value)
{
    self->flag = (uint8_t)value;
    SettingHandlerMap_SettingUpdated((FlaggedObject_140302e30*)self);
    return self;
}
}   // namespace ns_Setting_operator_assign_bool

// @f4 0x140302f80
namespace ns_hknpBodyCinfo_operator_assign {
struct Ref { virtual void Delete(unsigned);virtual void slot1();virtual void slot2();virtual void Release();
 union {long refs;struct {unsigned short count,flags;};};unsigned unk0c;
 void Add(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old+1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);}}
 void Drop(){if(flags){long old,next;do{old=refs;next=(old&0xffff0000)|((old-1)&0xffff);}while(_InterlockedCompareExchange(&refs,next,old)!=old);if((unsigned short)next==0)Release();}}
};

struct Name{const char* text;void hkStringPtr_operator_assign_hkStringPtr(const Name&);};
struct hknpBodyCinfo{void* shape;unsigned reserved,motion;unsigned char quality;unsigned short material;unsigned filter,flags;float distance;Name name;unsigned long long user;__m128 position,orientation;unsigned char spu;Ref* frame;hknpBodyCinfo& operator=(const hknpBodyCinfo&);};
// src: PC_PDB_2019 0x140302f80
hknpBodyCinfo& hknpBodyCinfo::operator=(const hknpBodyCinfo& other){shape=other.shape;reserved=other.reserved;motion=other.motion;quality=other.quality;material=other.material;filter=other.filter;flags=other.flags;distance=other.distance;name.hkStringPtr_operator_assign_hkStringPtr(other.name);user=other.user;position=other.position;orientation=other.orientation;spu=other.spu;if(other.frame)other.frame->Add();if(frame)frame->Drop();frame=other.frame;return *this;}
}   // namespace ns_hknpBodyCinfo_operator_assign
