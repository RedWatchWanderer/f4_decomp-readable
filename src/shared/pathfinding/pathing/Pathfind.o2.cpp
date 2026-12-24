// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <windows.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x140772080
namespace ns_SortedInsert_Pathfind {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_Pathfind(const SortedArray* entries, const uint64_t& entry);
extern void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(SortedArray* entries, uint32_t index, const uint64_t& entry);

int32_t SortedInsert_Pathfind(SortedArray* entries, const uint64_t& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_Pathfind(entries, entry);
    if (index != -1)
        BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_Pathfind

// @f4 0x1407720c0
namespace ns_SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator {
class BSNavmeshInfo;
typedef const BSNavmeshInfo* NavmeshInfoPointer;

class ScrapHeap;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x1407720c0
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;
    int low = 0;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_Insert(index, arValue);
    return index;
}

template unsigned SortedInsert(BSTArray<NavmeshInfoPointer, BSScrapArrayAllocator>&, const NavmeshInfoPointer&);
}   // namespace ns_SortedInsert_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140772170
namespace ns_BSPathfindingTemporary_BSPathingSolution_ctor {
extern "C" void BSPathingSolution_ctor(void* self);
extern "C" void* BSPathfindingTemporary_BSPathingSolution_vftable;

struct BSPathfindingTemporary {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary* BSPathfindingTemporary_BSPathingSolution_ctor(BSPathfindingTemporary* self)
{
    BSPathingSolution_ctor(reinterpret_cast<uint8_t*>(self) + 8);
    self->vtable = &BSPathfindingTemporary_BSPathingSolution_vftable;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace ns_BSPathfindingTemporary_BSPathingSolution_ctor

// @f4 0x1407721b0
namespace ns_BSPathfindingTemporary_PathingRequest_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequest_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequest_ctor_void(void* object);

Object* BSPathfindingTemporary_PathingRequest_ctor(Object* object)
{
    PathingRequest_ctor_void(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequest_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequest_ctor

// @f4 0x1407721e0
namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequestClosePoint_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestClosePoint_ctor_void(void* object);

Object* BSPathfindingTemporary_PathingRequestClosePoint_ctor(Object* object)
{
    PathingRequestClosePoint_ctor_void(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequestClosePoint_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_ctor

// @f4 0x140772210
namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestSafeStraightLine_ctor_void(void* object);

Object* BSPathfindingTemporary_PathingRequestSafeStraightLine_ctor(Object* object)
{
    PathingRequestSafeStraightLine_ctor_void(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_ctor

// @f4 0x140772240
namespace ns_BSScrapArray_float_ctor_u_int_u_int {
void BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int(void* apThis);

void* BSScrapArray_float_ctor_u_int_u_int(void* apThis)
{
	BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_float_ctor_u_int_u_int

// @f4 0x140772260
namespace ns_BSScrapArray_BSNavmeshInfo_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSNavmeshInfo_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSNavmeshInfo_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSNavmeshInfo_ctor_void

// @f4 0x140772290
namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_u_int_u_int {
void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_u_int_u_int(void* apThis);

void* BSScrapArray_BSFastNavmeshEdgeHandle_ctor_u_int_u_int(void* apThis)
{
	BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_u_int_u_int(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_u_int_u_int

// @f4 0x1407722b0
namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_BSFastNavmeshEdgeHandle_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_BSFastNavmeshEdgeHandle_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_ctor_void

// @f4 0x1407722e0
namespace ns_BSScrapArray_BSFastNavmeshTriLocation_ctor_u_int_u_int {
void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_u_int_u_int(void* apThis);

void* BSScrapArray_BSFastNavmeshTriLocation_ctor_u_int_u_int(void* apThis)
{
	BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_u_int_u_int(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshTriLocation_ctor_u_int_u_int

// @f4 0x140772300
namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _140772300_Functor {
    void* vtbl;
    void* target;
};

struct _140772300_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _140772300_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_140772300_Arr* __fastcall _140772300_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _140772300_Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 4)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int

// @f4 0x140772390
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_ctor_void

// @f4 0x1407723c0
namespace ns_BSTArray_ctor_Pathfind {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_ctor_Pathfind

// @f4 0x140772420
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_u_int_u_int {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct BSScrapArrayAllocator {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Functor {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator* BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_u_int_u_int(BSScrapArrayAllocator* self, uint32_t capacity, uint32_t size)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->size);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t allocCount = capacity > size ? capacity : size;
    self->size = 0;
    functor.allocator = self;
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, allocCount, 0x18);
    if (ok && size != 0) {
        self->size = size;
    }
    return self;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_u_int_u_int

// @f4 0x1407724b0
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_void {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_void();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_void()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_ctor_void

// @f4 0x1407724e0
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_u_int_u_int {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct _1407724e0_Functor {
    void* vtbl;
    void* target;
};

struct _1407724e0_Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    _1407724e0_Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
_1407724e0_Arr* __fastcall _1407724e0_Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    _1407724e0_Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 32)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_ctor_u_int_u_int

// @f4 0x140772590
namespace ns_BSTDefaultScatterTable_ctor_Pathfind {
void BSTScatterTableBase_ctor_Pathfind(void* apThis);

void* BSTDefaultScatterTable_ctor_Pathfind(void* apThis)
{
	BSTScatterTableBase_ctor_Pathfind(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_Pathfind

// @f4 0x1407725c0
namespace ns_BSTHashMap_ctor_Pathfind {
void BSTScatterTableBase_ctor_Pathfind(void*);

void* BSTHashMap_ctor_Pathfind(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_Pathfind(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_Pathfind

// @f4 0x1407725e0
namespace ns_BSTHashMapBase_ctor_Pathfind {
void BSTScatterTableBase_ctor_Pathfind(void*);

void* BSTHashMapBase_ctor_Pathfind(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_Pathfind(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_Pathfind

// @f4 0x140772600
namespace ns_BSTScatterTable_ctor_Pathfind {
void BSTScatterTableBase_ctor_Pathfind(void* apThis);

void* BSTScatterTable_ctor_Pathfind(void* apThis)
{
	BSTScatterTableBase_ctor_Pathfind(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_Pathfind

// @f4 0x140772620
namespace ns_BSTScatterTableBase_ctor_Pathfind {
extern char BSTScatterTableKernel_deadbeef_157;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_Pathfind(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_157;
    Entry* entries;
    if (requested != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_Pathfind

// @f4 0x140772ad0
namespace ns_PathingCoverLocation_ctor_PathingCoverLocation {
// src: PDB 1.10.155
struct BSPathingLocation
{
    NiPoint3 Location;              // 0x00
    const void *pNavMesh;           // 0x10
    const void *pNavMeshes;         // 0x18
    void *spCell;                   // 0x20
    unsigned __int16 usTriangle;    // 0x28
    unsigned __int8 uiFlags;        // 0x2a
    unsigned __int8 uiClientData;   // 0x2b
};

// src: PDB 1.10.155
struct PathingCoverLocation
{
    void *__vftable;                // 0x00
    BSPathingLocation CellLoc;      // 0x08
    NiPoint3 LeftVertex;            // 0x38
    NiPoint3 RightVertex;           // 0x44
    NiPoint3 EdgeDirection;         // 0x50
    unsigned __int8 cCoverHeight;   // 0x5c
    bool bStandCover;               // 0x5d
    bool bHigherThanCrouch;         // 0x5e
    bool bLeftEdgeOpen;             // 0x5f
    bool bRightEdgeOpen;            // 0x60
    unsigned __int8 cEdge;          // 0x61
    unsigned __int8 cState;         // 0x62
};

extern const unsigned char PathingCoverLocation_vftable[];
void BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *self, const BSPathingLocation *that);

// PathingCoverLocation::PathingCoverLocation  // src: PDB 1.10.155
PathingCoverLocation *PathingCoverLocation_ctor_PathingCoverLocation(PathingCoverLocation *self, const PathingCoverLocation *that)
{
    const BSPathingLocation *thatCell = that != nullptr
        ? (const BSPathingLocation *)((const char *)that + 8)
        : nullptr;
    BSPathingLocation_ctor_BSPathingLocation((BSPathingLocation *)((char *)self + 8), thatCell);
    self->__vftable = (void *)PathingCoverLocation_vftable;
    self->LeftVertex.x = that->LeftVertex.x;
    self->LeftVertex.y = that->LeftVertex.y;
    self->LeftVertex.z = that->LeftVertex.z;
    self->RightVertex.x = that->RightVertex.x;
    self->RightVertex.y = that->RightVertex.y;
    self->RightVertex.z = that->RightVertex.z;
    self->EdgeDirection.x = that->EdgeDirection.x;
    self->EdgeDirection.y = that->EdgeDirection.y;
    self->EdgeDirection.z = that->EdgeDirection.z;
    self->cCoverHeight = that->cCoverHeight;
    self->bStandCover = that->bStandCover;
    self->bHigherThanCrouch = that->bHigherThanCrouch;
    self->bLeftEdgeOpen = that->bLeftEdgeOpen;
    self->bRightEdgeOpen = that->bRightEdgeOpen;
    self->cEdge = that->cEdge;
    self->cState = that->cState;
    return self;
}
}   // namespace ns_PathingCoverLocation_ctor_PathingCoverLocation

// @f4 0x140772bf0
namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_dtor {
struct Object;
class Type1_140;

struct Member148_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	volatile long u8;
	char pad0c[0x134];
	Type1_140* p140;
	Member148_Object k148;
};

class Type1_140
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

extern void* BSPathfindingTemporary_PathingRequestClosePoint_vftable[];
void BSPathingLocation_dtor(void*);
void PathingRequest_dtor(Object*);

void BSPathfindingTemporary_PathingRequestClosePoint_dtor(Object* apThis)
{
	apThis->pVtable = BSPathfindingTemporary_PathingRequestClosePoint_vftable;
	_InterlockedDecrement(&apThis->u8);
	BSPathingLocation_dtor(&apThis->k148);
	Type1_140* v0 = apThis->p140;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	PathingRequest_dtor(apThis);
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestClosePoint_dtor

// @f4 0x140772c50
namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_dtor {
extern "C" void* BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable;
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[0x134];
    void* ptr140;
    uint8_t unk148[0x148];
};

extern "C" void BSPathfindingTemporary_PathingRequestSafeStraightLine_dtor(Cls* self)
{
    self->vtable = &BSPathfindingTemporary_PathingRequestSafeStraightLine_vftable;
    _InterlockedDecrement(&self->refCount);
    BSPathingLocation_dtor(self->unk148);
    RefCounted* p = static_cast<RefCounted*>(self->ptr140);
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    PathingRequest_dtor(self);
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestSafeStraightLine_dtor

// @f4 0x140772cb0
namespace ns_BSScrapArray_float_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_float_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void FloatArrayScrap::BSScrapArray_float_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_float_dtor

// @f4 0x140772ce0
namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_dtor {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>
struct BSFastNavmeshEdgeHandleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSFastNavmeshEdgeHandle_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshEdgeHandleArrayScrap::BSScrapArray_BSFastNavmeshEdgeHandle_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeHandle_dtor

// @f4 0x140772d10
namespace ns_BSScrapArray_BSFastNavmeshTriLocation_dtor {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>
struct BSFastNavmeshTriLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSFastNavmeshTriLocation_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFastNavmeshTriLocationArrayScrap::BSScrapArray_BSFastNavmeshTriLocation_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSFastNavmeshTriLocation_dtor

// @f4 0x140772d40
namespace ns_BSTArray_float_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_float_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_float_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_dtor

// @f4 0x140772d70
namespace ns_BSTArray_dtor_Pathfind {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedEntry {
    void* key;
    RefCountedObject* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_dtor_Pathfind(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                RefCountedObject* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_Pathfind

// @f4 0x140772df0
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_dtor

// @f4 0x140772e20
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_dtor
