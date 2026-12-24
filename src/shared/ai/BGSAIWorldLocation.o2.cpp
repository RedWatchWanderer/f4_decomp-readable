// Functions of shared/ai/BGSAIWorldLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <atomic>

// @f4 0x140003060
namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSAIWorldLocation {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void BSFixedString_dtor(RefSlot* slot);

// Releases both held references, the second one in tail position.
void BSResource_EntryDBTraits_CArgs_dtor_BGSAIWorldLocation(RefSlotHolder* self)
{
    BSFixedString_dtor(&self->second);
    return BSFixedString_dtor(&self->first);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_dtor_BGSAIWorldLocation

// @f4 0x1400030d0
namespace ns_operator_new {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool alignmentRequired);

// src: initializes the memory manager and passes the requested byte count to its allocator.
void* AllocateDefaultAlignedBytes(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
}   // namespace ns_operator_new

// @f4 0x140003110
namespace ns_operator_delete_void {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: uses the global memory manager's deallocator with the aligned flag clear.
void FreeDefaultAlignedAllocation(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}
}   // namespace ns_operator_delete_void

// @f4 0x140003180
namespace ns_BShkbHkxDB_DBTraits_ArgsType_operator_assign {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSFixedString_operator_assign_BSFixedString(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* BShkbHkxDB_DBTraits_ArgsType_operator_assign(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_operator_assign_BSFixedString(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace ns_BShkbHkxDB_DBTraits_ArgsType_operator_assign

// @f4 0x1400031b0
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSAIWorldLocation {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_operator_assign_BSFixedString;

// The payload of a shared record: a small POD head followed by a counted
// pointer to the shared body.
struct SharedRecord {
    int64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14;
    void* unk18;
};

// Copy assignment: the POD head is copied field by field and the counted
// pointer at 0x18 is assigned.
SharedRecord* BSResource_EntryDBTraits_CArgs_operator_assign_BGSAIWorldLocation(SharedRecord* self, const SharedRecord* rhs)
{
    self->unk00 = rhs->unk00;
    self->unk08 = rhs->unk08;
    self->unk0c = rhs->unk0c;
    self->unk10 = rhs->unk10;
    self->unk14 = rhs->unk14;
    BSFixedString_operator_assign_BSFixedString((RefPtr*)&self->unk18, (const RefPtr*)&rhs->unk18);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSAIWorldLocation

// @f4 0x1400031f0
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSAIWorldLocation_2 {
// A counted pointer to a shared object; it is declared and defined in the unit.
struct RefPtr;

// The shape of the counted pointer's assignment routine.
typedef void RefAssignFn(RefPtr* self, const RefPtr* rhs);
extern RefAssignFn BSFixedString_operator_assign_BSFixedString;

// A record with two counted pointers.
struct RefPair {
    int64_t unk00;
    void* unk08;
    void* unk10;
};

// Copy assignment: the leading word is copied and both counted pointers are
// assigned one after the other.
RefPair* BSResource_EntryDBTraits_CArgs_operator_assign_BGSAIWorldLocation_2(RefPair* self, const RefPair* rhs)
{
    self->unk00 = rhs->unk00;
    BSFixedString_operator_assign_BSFixedString((RefPtr*)&self->unk08, (const RefPtr*)&rhs->unk08);
    BSFixedString_operator_assign_BSFixedString((RefPtr*)&self->unk10, (const RefPtr*)&rhs->unk10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSAIWorldLocation_2

// @f4 0x140003270
namespace ns_BSFixedString_operator_cast_char {
class BSFixedString;

const char* BSFixedString_QString(const BSFixedString* text);

// src: Reasoned from the node name passed to the MeatCuff_%s formatter.
const char* GetFixedStringData(const BSFixedString* text)
{
    return BSFixedString_QString(text);
}
}   // namespace ns_BSFixedString_operator_cast_char

// @f4 0x140003280
namespace ns_BSTSmartPointer_operator_arrow_BGSAIWorldLocation {
// Returns the pointer stored in the first slot of the object.
void *BSTSmartPointer_operator_arrow_BGSAIWorldLocation(void **ppValue)
{
    return *ppValue;
}
}   // namespace ns_BSTSmartPointer_operator_arrow_BGSAIWorldLocation

// @f4 0x140003290
namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_lt_BGSAIWorldLocation {
struct TEntry {
    uintptr_t first;
    uintptr_t second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_lt_BGSAIWorldLocation(TEntry** a, TEntry** b) {
    TEntry* y = *b;
    TEntry* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_lt_BGSAIWorldLocation

// @f4 0x1400032c0
namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_lt_BGSAIWorldLocation_2 {
struct Range
{
    const void* first;
    const void* second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_lt_BGSAIWorldLocation_2(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second < y->second) & (x->first == y->first)) | (x->first < y->first);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_lt_BGSAIWorldLocation_2

// @f4 0x1400032f0
namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BGSAIWorldLocation {
struct Range
{
    const void* first;
    const void* second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_gt_BGSAIWorldLocation(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BGSAIWorldLocation

// @f4 0x140003320
namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BGSAIWorldLocation_2 {
struct Range
{
    const void* first;
    const void* second;
};

bool BSResource_StreamerTraits_StreamRequestKey_operator_gt_BGSAIWorldLocation_2(Range** a, Range** b)
{
    Range* y = *b;
    Range* x = *a;
    return ((x->second > y->second) & (x->first == y->first)) | (x->first > y->first);
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequestKey_operator_gt_BGSAIWorldLocation_2

// @f4 0x140003350
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAIWorldLocation {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Reference slot released by the shared release routine; it sits at the start
// of the block freed below.
struct RefSlot;

typedef void RefReleaseFn(RefSlot* slot);
extern RefReleaseFn BSFixedString_dtor;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Head of the block being released: the slot first, then the field at +0x10
// that is cleared before the release.
struct ReleasedBlockHead
{
    void*    unk00;
    void*    unk08;
    uint64_t unk10;
};

// Clears the block pointer and releases the block through the default
// allocator when the low flag bit is set.
ReleasedBlockHead* BSTScatterTableEntry_scalar_deleting_dtor_BGSAIWorldLocation(ReleasedBlockHead* object, int flags)
{
    object->unk10 = 0;
    BSFixedString_dtor((RefSlot*)object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSAIWorldLocation

// @f4 0x1400033b0
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation

// @f4 0x140003410
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_2 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_2(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_2

// @f4 0x140003470
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_3 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

// Releases a block through the default allocator when the low flag bit is set.
void* BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_3(void* object, int flags)
{
    BSResource_EntryBase_dtor(object);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_3

// @f4 0x1400034d0
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSPrecomputedVisibility_CellVisibilityData_dtor(long* object);
void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void MemoryManager_Deallocate(void* heap, void* object, bool aligned);
void BSResource_EntryBase_dtor(void* self);
}

void* BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_4(void* self, uint32_t flags)
{
    long* object = *reinterpret_cast<long**>(static_cast<uint8_t*>(self) + 0x20);
    if (object && _InterlockedDecrement(object) == 0) {
        BSPrecomputedVisibility_CellVisibilityData_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    BSResource_EntryBase_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSAIWorldLocation_4

// @f4 0x140003580
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSAIWorldLocation {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);

struct S { char pad[0x18]; uint64_t f18; };
void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSAIWorldLocation(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSAIWorldLocation

// @f4 0x1400035e0
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSAIWorldLocation_2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void BSResource_EntryBase_dtor(void*);
void BSPrecomputedVisibility_CellVisibilityData_dtor(void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);

struct S { char pad[8]; uint64_t f08; uint64_t f10; };
void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSAIWorldLocation_2(S* self, uint32_t flags)
{
    BSFixedString_dtor(&self->f10);
    BSFixedString_dtor(&self->f08);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSAIWorldLocation_2

// @f4 0x140003650
namespace ns_BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSPrecomputedVisibility_CellVisibilityData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSPrecomputedVisibility_CellVisibilityData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSPrecomputedVisibility_CellVisibilityData_scalar_deleting_dtor

// @f4 0x1400036b0
namespace ns_IAIWorldLocation_scalar_deleting_dtor {
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation() {}

    IAIWorldLocation* IAIWorldLocation_scalar_deleting_dtor(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

IAIWorldLocation* IAIWorldLocation::IAIWorldLocation_scalar_deleting_dtor(uint32_t deleteFlags)
{
    IAIWorldLocation::~IAIWorldLocation();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_IAIWorldLocation_scalar_deleting_dtor

// @f4 0x140003700
namespace ns_vector_destructor_iterator {
typedef void (*ElementDestructor)(void* element);

void vector_destructor_iterator(void* elements, size_t elementSize, int32_t count, ElementDestructor destroy)
{
    char* end = static_cast<char*>(elements) + count * elementSize;
    while (--count >= 0)
    {
        end -= elementSize;
        destroy(end);
    }
}
}   // namespace ns_vector_destructor_iterator

// @f4 0x140003780
namespace ns_BSResource_Streamer_AcquireEntry_BGSAIWorldLocation {
extern "C" void BSFixedString_operator_assign_BSFixedString(void* destination, const void* source);

void* BSResource_Streamer_AcquireEntry_BGSAIWorldLocation(uint8_t* base, uint8_t* entry, uint8_t* destination)
{
    void** slot = reinterpret_cast<void**>(entry + 0x38);
    void* value = *slot;

    const uint32_t index = static_cast<uint32_t>(((entry - base) - 0x40000) >> 6);
    const size_t offset = (static_cast<size_t>(index) + 0xe020) << 5;

    *reinterpret_cast<uint64_t*>(destination) =
        *reinterpret_cast<const uint64_t*>(base + offset);
    *reinterpret_cast<uint32_t*>(destination + 0x08) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x08);
    *reinterpret_cast<uint32_t*>(destination + 0x0c) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x0c);
    *reinterpret_cast<uint32_t*>(destination + 0x10) =
        *reinterpret_cast<const uint32_t*>(base + offset + 0x10);
    destination[0x14] = base[offset + 0x14];

    BSFixedString_operator_assign_BSFixedString(destination + 0x18, base + 0x18 + offset);
    *slot = 0;
    return value;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSAIWorldLocation

// @f4 0x140003800
namespace ns_BSResource_Streamer_AcquireEntry_BGSAIWorldLocation_2 {
void BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);

unsigned __int64 BSResource_Streamer_AcquireEntry_BGSAIWorldLocation_2(char* base, char* elem, char* out) {
    unsigned __int64 old = *(unsigned __int64*)(elem + 0x38);
    unsigned __int64 idx = (unsigned int)(((elem - base - 0x4000) >> 6));
    char* rec = base + idx * 24;
    *(unsigned __int64*)out = *(unsigned __int64*)(rec + 0x1c400);
    BSFixedString_operator_assign_BSFixedString(out + 8, rec + 0x1c408);
    BSFixedString_operator_assign_BSFixedString(out + 0x10, rec + 0x1c410);
    *(unsigned __int64*)(elem + 0x38) = 0;
    return old;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSAIWorldLocation_2

// @f4 0x140003890
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation {
template <class T, uint32_t N>
class LockFreeRing
{
public:
	void BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation(T* a_item);

	T*            slots[N];       // 00000
	uint8_t       pad0[0x80];     // 40000
	volatile long readIndex;      // 40080
	uint8_t       pad[0x7C];
	volatile long commitIndex;    // +0x100
	uint8_t       pad2[0x7C];
	volatile long writeIndex;     // +0x180
};

struct RingItem;

template <>
void LockFreeRing<RingItem, 0x8000>::BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation(RingItem* a_item)
{
	long index = writeIndex;
	for (;;) {
		long next = index + 1;
		if (((readIndex ^ next) & 0x7FFF) == 0) {
			Sleep(0);
			index = writeIndex;
			continue;
		}
		if (_InterlockedCompareExchange(&writeIndex, next, index) == index)
			break;
		index = writeIndex;
	}
	slots[index & 0x7FFF] = a_item;
	long commit = commitIndex;
	while (slots[commit & 0x7FFF]) {
		if (commitIndex == writeIndex)
			break;
		if (_InterlockedCompareExchange(&commitIndex, commit + 1, commit) != commit)
			break;
		commit = commitIndex;
	}
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation

// @f4 0x140003960
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation_2 {
// src: PC_PDB_2019 0x140003960

typedef struct
{
    void*    m_slots[2048];
    char     pad0[0x80];
    volatile long m_tail;
    char     pad1[0x7c];
    volatile long m_outHead;
    char     pad2[0x7c];
    volatile long m_head;
    char     pad3[0x80];
} AddQueue;

extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation_2(AddQueue* q, void* apElement)
{
    AddQueue& self = *q;
    long head = self.m_head;
    for (;;)
    {
        long next = head + 1;
        if (((self.m_tail ^ next) & 0x7ff) == 0)
        {
            Sleep(0);
            head = self.m_head;
            continue;
        }
        if (_InterlockedCompareExchange((long*)&self.m_head, next, head) == head)
            break;
        head = self.m_head;
    }
    self.m_slots[head & 0x7ff] = apElement;
    long outHead = self.m_outHead;
    while (self.m_slots[outHead & 0x7ff] != 0)
    {
        if (self.m_outHead == self.m_head)
            break;
        if (_InterlockedCompareExchange((long*)&self.m_outHead, outHead + 1, outHead) != outHead)
            break;
        outHead = self.m_outHead;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSAIWorldLocation_2

// @f4 0x140003b00
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSAIWorldLocation {
// The record whose member at +0x20 is handed on.
struct Record03b00
{
	void* unk00;     // 00
	void* unk08;     // 08
	void* unk10;     // 10
	void* unk18;     // 18
	void* m_member;  // 20
};

// The first argument: a handle passed by value, with a destructor; this callback does not use it.
struct Context03b00
{
	void* m_value;  // 00

	~Context03b00() {}
};

void BSStaticTriShapeDB_DBTraits_Create(void* a_first, void* a_second, void* a_third, void** a_member);

// A callback: drops its first argument, hands the next three on with the address of the record's member at +0x20.
void BSResource_EntryDBBase_CallFactoryCreate_BGSAIWorldLocation(Context03b00 a_context, void* a_first, void* a_second, void* a_third, Record03b00* a_record)
{
	BSStaticTriShapeDB_DBTraits_Create(a_first, a_second, a_third, &a_record->m_member);
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSAIWorldLocation

// @f4 0x140003b30
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSAIWorldLocation_2 {
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void BShkbHkxDB_DBTraits_Create(void*, void*, void*, void*, void*);

void BSResource_EntryDBBase_CallFactoryCreate_BGSAIWorldLocation_2(void* a, void* b, void* c, void* d, char* e)
{
    BShkbHkxDB_DBTraits_Create(b, c, d, e + 0x20, e + 0x28);
    goto done;
done:;
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSAIWorldLocation_2

// @f4 0x140003e70
namespace ns_BSTCreateFactoryManager_BSFixedString_IAIWorldLocation_16_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_BGSAIWorldLocation();
FactoryCreator* BSTFactoryManager_GetFactory_BGSAIWorldLocation(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BGSAIWorldLocation(BSTSingletonImplicit_QInstance_BGSAIWorldLocation(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IAIWorldLocation_16_Create

// @f4 0x140003ec0
namespace ns_MemoryManager_Deallocate_void {
class MemoryManager;

void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

// src: Reasoned from MemoryManager::Deallocate and its callers.
void FreeUnalignedMemory(MemoryManager* manager, void* allocation)
{
    MemoryManager_Deallocate(manager, allocation, false);
}
}   // namespace ns_MemoryManager_Deallocate_void

// @f4 0x140003ed0
namespace ns_BSIntrusiveRefCounted_DecRef {
// Drops the count by one and returns the value after the drop.
int BSIntrusiveRefCounted_DecRef(std::atomic<int> *pReferenceCount)
{
    return --*pReferenceCount;
}
}   // namespace ns_BSIntrusiveRefCounted_DecRef

// @f4 0x140003ee0
namespace ns_BSResource_StreamBase_DecRef {
// Block whose word at offset 0x0C holds a reference count in its upper 20 bits.
struct RefCountedHandle
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile long refCountAndFlags;  // 0C
};

// Drops one reference and returns the remaining reference count.
int BSResource_StreamBase_DecRef(RefCountedHandle* handle)
{
    long current = handle->refCountAndFlags;
    long expected;
    long released;
    do {
        expected = current;
        released = expected - 0x1000;
        current = _InterlockedCompareExchange(&handle->refCountAndFlags, released, expected);
    } while (current != expected);
    return released & 0xfffff000;
}
}   // namespace ns_BSResource_StreamBase_DecRef

// @f4 0x140003f10
namespace ns_BSResource_REntryCache_Destroy_BGSAIWorldLocation {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSAIWorldLocation(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSAIWorldLocation

// @f4 0x140003f60
namespace ns_BSResource_REntryCache_Destroy_BGSAIWorldLocation_2 {
struct MemoryManager;
struct EntryOwner;
struct OwnedEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(OwnedEntry* entry);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BSResource_REntryCache_Destroy_BGSAIWorldLocation_2(EntryOwner* owner, OwnedEntry* entry)
{
    if (entry)
    {
        BSResource_EntryBase_dtor(entry);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
    }
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSAIWorldLocation_2

// @f4 0x140003fb0
namespace ns_BSResource_REntryCache_Destroy_BGSAIWorldLocation_3 {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSAIWorldLocation_3(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSAIWorldLocation_3
