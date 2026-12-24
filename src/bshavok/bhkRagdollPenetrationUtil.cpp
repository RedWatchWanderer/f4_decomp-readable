// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x141db8040
namespace ns_bhkRagdollPenetrationUtil_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char hkaNpRagdollRaycastInterface_vftable[];
extern unsigned char bhkRagdollPenetrationUtil_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* bhkRagdollPenetrationUtil_Clear(Object*, int);

void* bhkRagdollPenetrationUtil_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = bhkRagdollPenetrationUtil_vftable;
    bhkRagdollPenetrationUtil_Clear(apArg1, apArg2);
    if (apArg1->m10 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    apArg1->m0 = hkaNpRagdollRaycastInterface_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkRagdollPenetrationUtil_scalar_deleting_dtor

// @f4 0x141db80e0
namespace ns_hkaNpRagdollRaycastInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkaNpRagdollRaycastInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkaNpRagdollRaycastInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkaNpRagdollRaycastInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkaNpRagdollRaycastInterface_scalar_deleting_dtor

// @f4 0x141db8120
namespace ns_hknpRagdollPenetrationHitCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpRagdollPenetrationHitCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return argument1;
}
}   // namespace ns_hknpRagdollPenetrationHitCollector_scalar_deleting_dtor

// @f4 0x141db8170
namespace ns_BSTArray_Add_bhkRagdollPenetrationUtil_ConstrainedSystem {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

namespace bhkRagdollPenetrationUtil {
    struct ConstrainedSystem;
}

// src: PC_PDB_2019 0x141db8170
template uint32_t BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>::Add(bhkRagdollPenetrationUtil::ConstrainedSystem* const&);
}   // namespace ns_BSTArray_Add_bhkRagdollPenetrationUtil_ConstrainedSystem

// @f4 0x141db81d0
namespace ns_BSTObjectArena_Add_bhkRagdollPenetrationUtil_ConstrainedSystem {
extern uint64_t BSTObjectArena_Reserve_bhkRagdollPenetrationUtil(void);

int BSTObjectArena_Add_bhkRagdollPenetrationUtil_ConstrainedSystem(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_Reserve_bhkRagdollPenetrationUtil();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_Add_bhkRagdollPenetrationUtil_ConstrainedSystem

// @f4 0x141db8200
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_bhkRagdollPenetrationUtil {
extern uint64_t BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(void);

int BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_bhkRagdollPenetrationUtil(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_bhkRagdollPenetrationUtil

// @f4 0x141db8230
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Add {
extern uint64_t BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve(void);

int BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Add(int64_t argument1,uint64_t *argument2)
{
  uint64_t *value1;

  value1 = (uint64_t *)BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve();
  if (value1 != (uint64_t *)0x0) {
    *value1 = *argument2;
  }
  return *(int *)(argument1 + 0x38) + -1;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x141db8260
namespace ns_BSTArray_AddUninitialized_bhkRagdollPenetrationUtil {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_bhkRagdollPenetrationUtil(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_bhkRagdollPenetrationUtil

// @f4 0x141db82a0
namespace ns_BSTObjectArena_Begin_bhkRagdollPenetrationUtil {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_bhkRagdollPenetrationUtil() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_bhkRagdollPenetrationUtil() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_bhkRagdollPenetrationUtil

// @f4 0x141db8310
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin_void {
// Returns the read position of a paged buffer: at the end of the current page, the start of the next page when
// there is one; otherwise the current position with its owner.

struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x100 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin_void() const;

    unsigned char unknown000[8];
    void* owner;
    unsigned char unknown010[8];
    Page* page;
    unsigned char unknown020[8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin_void() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Begin_void

// @f4 0x141db8380
namespace ns_BSTArray_Clear_bhkRagdollPenetrationUtil {
// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the element pointers need no destructor, so only the
// block is released, and only when freeMemory is set.
void BSTArray_Clear_bhkRagdollPenetrationUtil(BGSKeywordPtrArray* array, bool freeMemory)
{
    if (array->data) {
        if (freeMemory) {
            array->Deallocate();
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkRagdollPenetrationUtil

// @f4 0x141db83b0
namespace ns_BSTObjectArena_Clear_bhkRagdollPenetrationUtil {
// Empties a paged object arena: drops every item, returns every page to the free list (or frees it), and when asked
// also frees the free list.

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    void* unk00;
};

namespace bhkRagdollPenetrationUtil
{
    struct ConstrainedSystem;
}

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// src: PC_PDB_2019 0x141db83b0
template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

template void BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
}   // namespace ns_BSTObjectArena_Clear_bhkRagdollPenetrationUtil

// @f4 0x141db8500
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Clear {
// Empties a paged object arena: drops every item, returns every page to the free list (or frees it), and when asked
// also frees the free list.

// src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* memory) const;

    void* unk00;
};

class bhkRagdollSystem;

// Paged FIFO; each page holds PageSize items followed by the next-page link.  src: PC_PDB_2019 (class name)
template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T items[PageSize];
        Page* next;
    };

private:
    void RemoveHeadPage(bool freePage)
    {
        Page* next = head->next;
        Page* page = head;
        if (page == tail) {
            writeCursor = 0;
            readCursor = 0;
            tailLink = &head;
            tail = 0;
        } else {
            readCursor = next->items;
        }
        if (freePage) {
            this->Deallocate(page);
            head = next;
        } else {
            head->next = freePages;
            freePages = head;
            head = next;
        }
    }

public:
    void ClearFront(bool freePage)
    {
        ++readCursor;
        if (readCursor >= head->items + PageSize) {
            RemoveHeadPage(freePage);
        }
        --count;
    }

    void Clear(bool abFreeMemory);

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* writeCursor;
    T* readCursor;
    uint32_t count;
};

// src: PC_PDB_2019 0x141db8500
template <class T, class Allocator, unsigned int PageSize>
void BSTObjectArena<T, Allocator, PageSize>::Clear(bool abFreeMemory)
{
    while (count != 0) {
        ClearFront(abFreeMemory);
    }
    while (head) {
        RemoveHeadPage(abFreeMemory);
    }
    tail = 0;
    writeCursor = 0;
    readCursor = 0;
    tailLink = &head;
    if (abFreeMemory) {
        while (freePages) {
            Page* next = freePages->next;
            this->Deallocate(freePages);
            freePages = next;
        }
    }
}

template void BSTObjectArena<bhkRagdollSystem*, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x141db8650
namespace ns_BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil {
// BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil(bool releaseBlock);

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

void SlotPool::BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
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
}   // namespace ns_BSTObjectArena_ClearFront_bhkRagdollPenetrationUtil

// @f4 0x141db86e0
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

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

void SlotPool::BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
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
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x141db88c0
namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ConstrainedSystem
{
    uint8_t unknown000[0x100];
    ConstrainedSystem* unknown100;
};

struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* pointer) const;
};

struct Arena
{
    uint8_t unknown000[0x08];
    ConstrainedSystem* head;
    ConstrainedSystem** headLink;
    ConstrainedSystem* tail;
    ConstrainedSystem* unknown020;
    ConstrainedSystem* unknown028;
    ConstrainedSystem* unknown030;
};

void BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil(Arena* arena, bool removeNow)
{
    ConstrainedSystem** headLink = &arena->head;
    ConstrainedSystem* head = *headLink;
    ConstrainedSystem* next = head->unknown100;
    if (head == arena->tail)
    {
        arena->headLink = headLink;
        arena->unknown028 = NULL;
        arena->unknown030 = NULL;
        arena->tail = NULL;
    }
    else
    {
        arena->unknown030 = next;
    }
    if (removeNow)
    {
        static_cast<const BSTObjectArenaScrapAlloc*>(static_cast<const void*>(arena))->Deallocate(head);
        *headLink = next;
    }
    else
    {
        head->unknown100 = arena->unknown020;
        ConstrainedSystem* previousHead = *headLink;
        *headLink = next;
        arena->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil

// @f4 0x141db8940
namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil_2 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct ConstrainedSystem
{
    uint8_t unknown000[0x100];
    ConstrainedSystem* unknown100;
};

struct BSTObjectArenaScrapAlloc
{
    void Deallocate(void* pointer) const;
};

struct Arena
{
    uint8_t unknown000[0x08];
    ConstrainedSystem* head;
    ConstrainedSystem** headLink;
    ConstrainedSystem* tail;
    ConstrainedSystem* unknown020;
    ConstrainedSystem* unknown028;
    ConstrainedSystem* unknown030;
};

void BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil_2(Arena* arena, bool removeNow)
{
    ConstrainedSystem** headLink = &arena->head;
    ConstrainedSystem* head = *headLink;
    ConstrainedSystem* next = head->unknown100;
    if (head == arena->tail)
    {
        arena->headLink = headLink;
        arena->unknown028 = NULL;
        arena->unknown030 = NULL;
        arena->tail = NULL;
    }
    else
    {
        arena->unknown030 = next;
    }
    if (removeNow)
    {
        static_cast<const BSTObjectArenaScrapAlloc*>(static_cast<const void*>(arena))->Deallocate(head);
        *headLink = next;
    }
    else
    {
        head->unknown100 = arena->unknown020;
        ConstrainedSystem* previousHead = *headLink;
        *headLink = next;
        arena->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_bhkRagdollPenetrationUtil_2

// @f4 0x141db89c0
namespace ns_BSTObjectArena_Reserve_bhkRagdollPenetrationUtil {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_Reserve_bhkRagdollPenetrationUtil(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m100)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m100;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m100;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x108, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m100;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace ns_BSTObjectArena_Reserve_bhkRagdollPenetrationUtil

// @f4 0x141db8a50
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object3
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
};

struct Object4
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void* BSTObjectArenaScrapAlloc_Allocate(Object*, int, void*);

void* BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m100)
        {
            goto L_72;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m100;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m100;
    }
    else
    {
        result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x108, apArg1->m20);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m100;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_72: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m8;
    return value8;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x141db8ae0
namespace ns_BSTArray_SetAllocSize_bhkRagdollPenetrationUtil {
// src: PC_PDB_2019 0x141db8ae0

namespace bhkRagdollPenetrationUtil {
struct ConstrainedSystem;
}

bool BSTArrayBase_SetAllocSize(void* self, BSTArrayBase::IAllocatorFunctor const& functor,
                   uint32_t capacity, uint32_t allocSize, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetAllocSize(uint32_t aiAllocSize);
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetAllocSize(uint32_t aiAllocSize) {
    Allocator* allocator = this;
    uint32_t capacity = allocator->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(allocator);
    return BSTArrayBase_SetAllocSize((char*)this + 0x10, functor, capacity, aiAllocSize, sizeof(T*));
}

template class BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_SetAllocSize_bhkRagdollPenetrationUtil

// @f4 0x141db8b20
namespace ns_BSTArray_SetSize_bhkRagdollPenetrationUtil {
class hkbVariableValue;

extern "C" bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount,
                              uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    bool CommitSize(uint32_t count, bool succeeded)
    {
        if (succeeded)
            size = count;
        return succeeded;
    }
};

// src: PC_PDB_2019 0x141722490
template <>
bool BSTArray<hkbVariableValue*, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize)
{
    bool success = true;
    if (aiNewSize == 0)
    {
        if (data)
            size = 0;
    }
    else
    {
        const uint32_t oldSize = size;
        if (aiNewSize == oldSize)
            success = true;
        else if (aiNewSize > capacity)
        {
            if (capacity == 0)
                success = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(hkbVariableValue*));
            else
                success = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, oldSize, 0, 0, sizeof(hkbVariableValue*));
        }
    }

    return CommitSize(aiNewSize, success);
}
}   // namespace ns_BSTArray_SetSize_bhkRagdollPenetrationUtil

// @f4 0x141db8bb0
namespace ns_hkArrayBase_clearAndDeallocate_bhkRagdollPenetrationUtil {
// src: PC_PDB_2019 0x141db8bb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141db8bb0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template class hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_bhkRagdollPenetrationUtil

// @f4 0x141db8c40
namespace ns_hknpRagdollPenetrationHitCollector_addHit {
class hknpBSWorld;
struct hknpBodyId { uint32_t m_serialAndIndex; };

struct hknpCollisionFilterInfo
{
    uint32_t m_value;
    uint32_t getLayer() const { return m_value & 0x7f; }
    uint32_t getGroup() const { return m_value >> 16; }
};

struct hknpCollisionResult
{
    char pad00[0x40];
    hknpBodyId m_hitBodyId;         // 0x40
    char pad44[8];
    hknpCollisionFilterInfo m_hitFilterInfo;       // 0x4c
    char pad50[0x10];
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
    bool IsTrigger() const;
};

class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual void v2();
    virtual void addHit(const hknpCollisionResult& hit);
    char data[0x80];
};

namespace {
class hknpRagdollPenetrationHitCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);
    char pad88[8];
    hknpBSWorld* m_pWorld;          // 0x90
};
}

// src: PC_PDB_2019 0x141db8c40
void hknpRagdollPenetrationHitCollector::addHit(const hknpCollisionResult& hit)
{
    hknpCollisionFilterInfo info = hit.m_hitFilterInfo;
    if (info.getLayer() == 8 || info.getLayer() - 0x20 <= 1 || info.getGroup() == 5 || info.getGroup() == 2)
        return;
    bhkNPCollisionObject* obj = bhkNPCollisionObject::Getbhk(m_pWorld, hit.m_hitBodyId);
    if (obj && obj->IsTrigger())
        return;
    hknpClosestHitCollector::addHit(hit);
}
}   // namespace ns_hknpRagdollPenetrationHitCollector_addHit

// @f4 0x141db8cb0
namespace ns_BSTObjectArena_begin_void_bhkRagdollPenetrationUtil {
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
        char* limit = container->field_18 + 0x100;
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
Cursor* BSTObjectArena_begin_void_bhkRagdollPenetrationUtil(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_begin_void_bhkRagdollPenetrationUtil

// @f4 0x141db8d20
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_begin_bhkRagdollPenetrationUtil {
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
        char* limit = container->field_18 + 0x100;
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
Cursor* BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_begin_bhkRagdollPenetrationUtil(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_begin_bhkRagdollPenetrationUtil

// @f4 0x141db8d90
namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141db8d90
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkaNpRagdollPenetrationDetector { struct BonePenetration
{
    ~BonePenetration();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};
}

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::clear();
}   // namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_clear

// @f4 0x141db8df0
namespace ns_hkArray_clearAndDeallocate_bhkRagdollPenetrationUtil {
// src: PC_PDB_2019 0x141db8df0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x141db8df0
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_bhkRagdollPenetrationUtil
