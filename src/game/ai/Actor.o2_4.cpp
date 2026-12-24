// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140df2660
namespace ns_BSTObjectArena_RemoveHeadPage_Actor_2 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage_Actor_2(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Actor_2

// @f4 0x140df26e0
namespace ns_BSTObjectArena_RemoveHeadPage_Actor_3 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Actor_3

// @f4 0x140df2780
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140df2810
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x140df2960
namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl {
class Actor;

class ActorWantBlockChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, int, ActorWantBlockChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_int_ActorWantBlockChannel_ResetImpl

// @f4 0x140df2970
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor {
class Actor;

class ActorCCNormDotUpChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_Actor(BSTAnimationGraphDataChannel<Actor, float, ActorCCNormDotUpChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor

// @f4 0x140df2980
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl();
};

void ActorDirectionChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl()
{
    ActorDirectionChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorDirectionChannel_ResetImpl

// @f4 0x140df2990
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_2 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_Actor_2();
};

void ActorDirectionDegreesChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_Actor_2()
{
    ActorDirectionDegreesChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_2

// @f4 0x140df29a0
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_3 {
class Actor;

class ActorLeftWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_Actor_3(BSTAnimationGraphDataChannel<Actor, float, ActorLeftWeaponSpeedChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_3

// @f4 0x140df29b0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl {
class Actor;

class ActorPitchChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorPitchChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorPitchChannel_ResetImpl

// @f4 0x140df29c0
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_4 {
class Actor;

class ActorPitchDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_Actor_4(BSTAnimationGraphDataChannel<Actor, float, ActorPitchDeltaChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_4

// @f4 0x140df29d0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl {
class Actor;

class ActorRollChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorRollChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorRollChannel_ResetImpl

// @f4 0x140df29e0
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl();
};

void ActorSpeedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl()
{
    ActorSpeedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorSpeedChannel_ResetImpl

// @f4 0x140df29f0
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_5 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x48.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x27];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_Actor_5();
};

void ActorSpeedSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_Actor_5()
{
    ActorSpeedSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_5

// @f4 0x140df2a00
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl {
class Actor;

class ActorTimeDeltaChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorTimeDeltaChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTimeDeltaChannel_ResetImpl

// @f4 0x140df2a10
namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl();
};

void ActorTurnDeltaChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl()
{
    ActorTurnDeltaChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_float_ActorTurnDeltaChannel_ResetImpl

// @f4 0x140df2a20
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_6 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void BSTAnimationGraphDataChannel_ResetImpl_Actor_6();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void Owner::BSTAnimationGraphDataChannel_ResetImpl_Actor_6()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, item);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_6

// @f4 0x140df2a30
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_7 {
class Actor;

class ActorWeaponSpeedChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_Actor_7(BSTAnimationGraphDataChannel<Actor, float, ActorWeaponSpeedChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_Actor_7

// @f4 0x140df2a40
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl {
class Actor;

class ActorCCOnStairsChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, bool, ActorCCOnStairsChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCOnStairsChannel_ResetImpl

// @f4 0x140df2a50
namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl {
class Actor;

class ActorCCSuportChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, bool, ActorCCSuportChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_Actor_bool_ActorCCSuportChannel_ResetImpl

// @f4 0x140df2a60
namespace ns_CombatQueuedEventT_CombatAnimationEvent_SendEvent {
struct Obj {
    char m_pad_0[0x8];
    char m_arr[1];
};

extern "C" void CombatEventSource_NotifyInternal_CombatAnimationEvent_Actor_2(unsigned __int64, void*);
void CombatQueuedEventT_CombatAnimationEvent_SendEvent(Obj* self, unsigned __int64 a) { CombatEventSource_NotifyInternal_CombatAnimationEvent_Actor_2(a, self->m_arr); }
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_SendEvent

// @f4 0x140df2a70
namespace ns_Actor_ServePrisonTime {
class Actor;

// src: RTTI (slot 219 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_ServePrisonTime(Actor* object)
{
}
}   // namespace ns_Actor_ServePrisonTime

// @f4 0x140df2a80
namespace ns_bhkCharacterControllerCinfo_SetAcrobatics {
struct Self {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - field accessor at offset 0x20
void bhkCharacterControllerCinfo_SetAcrobatics(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_bhkCharacterControllerCinfo_SetAcrobatics

// @f4 0x140df2a90
namespace ns_BSPathingRequest_SetActorFloatHeight {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0;
    float value;
};

// src: reasoned - field accessor at offset 0xc8
void BSPathingRequest_SetActorFloatHeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingRequest_SetActorFloatHeight

// @f4 0x140df2aa0
namespace ns_Actor_SetActorGuard {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt2D0Mask40000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[180] |= 0x40000000;
    } else {
        fields[180] &= ~0x40000000;
    }
}
}   // namespace ns_Actor_SetActorGuard

// @f4 0x140df2ac0
namespace ns_BSPathingRequest_SetActorHeight {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; int f0c0;
    float value;
};

// src: reasoned - field accessor at offset 0xc4
void BSPathingRequest_SetActorHeight(Self* self, float value)
{
    self->value = value;
}
}   // namespace ns_BSPathingRequest_SetActorHeight

// @f4 0x140df2ad0
namespace ns_HitData_SetAggressor {
// Stores the 32-bit value pointed at by src into the object's field at offset 0x40.
void HitData_SetAggressor(int* dest, const int* src)
{
    dest[16] = *src;
}
}   // namespace ns_HitData_SetAggressor

// @f4 0x140df2ae0
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_SetAllocSize {
struct SpellItem;  // SpellItem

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
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<SpellItem*, BSTSmallArrayHeapAllocator<8>>
struct SpellItemPtrArraySmall8 : BSTSmallArrayHeapAllocator<8>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void SpellItemPtrArraySmall8::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, sizeof(SpellItem*));
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_SetAllocSize

// @f4 0x140df2b20
namespace ns_BSTArray_SetAllocSize_Actor {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_Actor(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_Actor(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_Actor

// @f4 0x140df2bb0
namespace ns_TESIdleForm_SetAnimEventName {
// The engine's interned string type; the constructor owns one reference.
// src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* text);
    ~BSFixedString();
};

// The object that stores an interned name at +0x50.  src: reasoned name
struct NamedObject {
    char pad00[0x50];
    BSFixedString name;   // +0x50
};

extern "C" void BSFixedString_operator_assign_BSFixedString_2(BSFixedString* target, const BSFixedString& source);

// Interns the caller's text and stores it into the object's name slot.
// src: reasoned name
void TESIdleForm_SetAnimEventName(NamedObject* self, const char* text)
{
    BSFixedString_operator_assign_BSFixedString_2(&self->name, BSFixedString(text));
}
}   // namespace ns_TESIdleForm_SetAnimEventName

// @f4 0x140df2be0
namespace ns_TESIdleForm_SetAnimFileName {
char* BSFixedString_ctor_char(uint64_t*);
void BSFixedString_operator_assign_BSFixedString_2(char*, char*);
void BSFixedString_dtor(uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TESIdleForm_SetAnimFileName(char* arg0)
{
    uint64_t out1;
    char* result1 = BSFixedString_ctor_char(&out1);
    BSFixedString_operator_assign_BSFixedString_2((arg0 + 0x58), result1);
    BSFixedString_dtor(&out1);
}
}   // namespace ns_TESIdleForm_SetAnimFileName

// @f4 0x140df2c30
namespace ns_BSTScatterTableKernel_SetAt_Actor_3 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Actor(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Actor_3(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Actor(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_3

// @f4 0x140df2d80
namespace ns_BSTScatterTableKernel_SetAt_Actor_4 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Actor_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_Actor_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Actor_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_Actor_4

// @f4 0x140df2ed0
namespace ns_BSTScatterTableBase_SetAtImpl_Actor_3 {
// addr: 0x140df2ed0
// src: public symbol PC_PDB_2019 0x140df2ed0
// BSTScatterTableBase<...ActorMovementMessageMap<16>...>::SetAtImpl(aKey, aValue)

struct RawMessageHandlerElem;
struct BSTScatterTableEntry;
struct NoOpPreviousValueFunctor {};

class BSTScatterTableBase_140df2ed0;

// BSCRC32::GenerateCRC
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& result, uint32_t value, uint32_t seed);

inline uint32_t CalculateHash(const uint32_t& aKey)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(result, aKey, 0);
    return result;
}

// BSTScatterTableKernel::SetAt, BSTScatterTableBase::Rehash
extern bool BSTScatterTableKernel_SetAt_Actor(BSTScatterTableBase_140df2ed0* self, BSTScatterTableEntry* entries, uint32_t hash, const uint32_t& key, RawMessageHandlerElem* const& value, NoOpPreviousValueFunctor& functor);
extern void BSTScatterTableBase_Rehash_Actor(BSTScatterTableBase_140df2ed0* self);

class BSTScatterTableBase_140df2ed0 {
public:
    void BSTScatterTableBase_SetAtImpl_Actor_2(const uint32_t& aKey, RawMessageHandlerElem* const& aValue);

    char pad000[0x198];
    BSTScatterTableEntry* entries;
};

void BSTScatterTableBase_140df2ed0::BSTScatterTableBase_SetAtImpl_Actor_2(const uint32_t& aKey, RawMessageHandlerElem* const& aValue)
{
    const uint32_t hash = CalculateHash(aKey);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_Actor(this, entries, hash, aKey, aValue, functor)) {
        BSTScatterTableBase_Rehash_Actor(this);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Actor_3

// @f4 0x140df2f60
namespace ns_BSTScatterTableBase_SetAtImpl_Actor_4 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_Actor_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_Actor_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_Actor_3(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_Actor_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_Actor_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_Actor_4

// @f4 0x140df4000
namespace ns_Actor_ShouldHandleEquipNow {
void Actor_IsEquipReady();

void Actor_ShouldHandleEquipNow(void)
{
    Actor_IsEquipReady();
    return;
}
}   // namespace ns_Actor_ShouldHandleEquipNow

// @f4 0x140df4010
namespace ns_ActorUtils_ArmorRatingVisitor_ShouldProcess {
struct Cls {
    uint8_t unk00[0x28];
    void** data;
    uint8_t unk30[0x8];
    uint32_t count;
};

extern "C" bool ActorUtils_ArmorRatingVisitor_ShouldProcess(Cls* self, void* value)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            if (*(void**)((uint8_t*)self->data + offset) == value) {
                idx = i;
            }
            ++i;
            offset += 8;
        } while (i < count);
    }
    return idx == 0xFFFFFFFF;
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_ShouldProcess

// @f4 0x140df4090
namespace ns_NiPoint3_UnitizeVector {
extern unsigned* NiPoint3_ms_pSqrtTable;
static float ReciprocalLength(float f){unsigned* bits=reinterpret_cast<unsigned*>(&f);float reciprocal;if(*bits==0)reciprocal=0;else{short exponent=(short)((*bits>>23)-0x7f);*bits&=0x7fffff;if(exponent&1)*bits|=0x800000;exponent>>=1;*bits=NiPoint3_ms_pSqrtTable[*bits>>16]|((exponent+0x7f)<<23);reciprocal=1.0f/f;}return reciprocal;}
void NiPoint3_UnitizeVector(float* v){float reciprocal=ReciprocalLength(v[0]*v[0]+v[1]*v[1]+v[2]*v[2]);v[0]*=reciprocal;v[1]*=reciprocal;v[2]*=reciprocal;}
}   // namespace ns_NiPoint3_UnitizeVector

// @f4 0x140df4140
namespace ns_Calendar_UnpackDay {
// src: reasoned — masks a value to its low 9 bits
unsigned int Calendar_UnpackDay(unsigned int value)
{
    return value & 0x1ff;
}
}   // namespace ns_Calendar_UnpackDay

// @f4 0x140df4150
namespace ns_BSTEventSource_BSMovementDataChangedEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_UnregisterSink

// @f4 0x140df42f0
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_2(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_2(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_UnregisterSink

// @f4 0x140df4490
namespace ns_BSTEventSource_ActorItemEquipped_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_3(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_3(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_UnregisterSink

// @f4 0x140df4630
namespace ns_BSTEventSource_ActorKill_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_ActorKill_Event_UnregisterSink

// @f4 0x140df47d0
namespace ns_BSTEventSource_AssaultCrime_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_4(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_4(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_UnregisterSink

// @f4 0x140df4970
namespace ns_BSTEventSource_AttachReference_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_5(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_5(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_AttachReference_Event_UnregisterSink

// @f4 0x140df4b10
namespace ns_BSTEventSource_DisarmedEvent_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_6(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_6(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_UnregisterSink

// @f4 0x140df4cb0
namespace ns_BSTEventSource_FactionRankChange_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_7(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_7(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_UnregisterSink

// @f4 0x140df4e50
namespace ns_BSTEventSource_GrandTheftHorse_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_8(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_8(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_UnregisterSink

// @f4 0x140df4ff0
namespace ns_BSTEventSource_MurderCrime_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_UnregisterSink

// @f4 0x140df5190
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_9(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_9(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_UnregisterSink

// @f4 0x140df5330
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_Actor_10(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t                 notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* sink) {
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
            BSTArray_RemoveFast_Actor_10(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_UnregisterSink

// @f4 0x140df54f0
namespace ns_AddPackagesToListFunc_VisitPackage {
struct Container
{
    uint8_t unknown000[8];
    void* unknown008;
};

void AddUnique_TESPackage_BSScrapArrayAllocator(void* object, void** value);

int AddPackagesToListFunc_VisitPackage(Container* object, void* value)
{
    if (value != nullptr)
    {
        AddUnique_TESPackage_BSScrapArrayAllocator(object->unknown008, &value);
    }
    return 1;
}
}   // namespace ns_AddPackagesToListFunc_VisitPackage

// @f4 0x140df5520
namespace ns_QualifyAsCurrentPackage_VisitPackage {
extern "C" bool TESPackage_QualifyAsCurrentPackage(void* self, void* arg);

struct QualifyAsCurrentPackage_VisitPackage_Struct {
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

extern "C" int32_t QualifyAsCurrentPackage_VisitPackage(QualifyAsCurrentPackage_VisitPackage_Struct* self, void* arg)
{
    if (arg != nullptr && TESPackage_QualifyAsCurrentPackage(arg, self->unk08)) {
        self->unk10 = arg;
        return 0;
    }
    return 1;
}
}   // namespace ns_QualifyAsCurrentPackage_VisitPackage

// @f4 0x140df57f0
namespace ns_BSTObjectArena_begin_void_Actor {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_void_Actor

// @f4 0x140df5bf0
namespace ns_BSTObjectDictionary_getObjectDefinition_Actor {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // CRC32 of a 64-bit value

class Registry
{
public:
    bool BSTObjectDictionary_getObjectDefinition_Actor(const uint64_t* key, void* value);
    bool ResponseDefinitionMissPolicy_OnMiss(const uint64_t* key, void* value) throw();

    char pad00[0x20];
    struct Map
    {
        bool BSTScatterTableKernel_GetAt_Actor_3(void* entries, uint32_t hash, const uint64_t* key, void* value) throw();
        void BSTScatterTableBase_SetAtImpl_Actor_3(const uint64_t* key, void* value) throw();

        char pad00[0x20];
        void* entries;      // 0x20
    } map;                  // 0x20
    BSSpinLock lock;        // 0x48
};

// Adds the key's value under the lock: an existing entry is updated in place; otherwise ResponseDefinitionMissPolicy_OnMiss decides whether to insert.
bool Registry::BSTObjectDictionary_getObjectDefinition_Actor(const uint64_t* key, void* value)
{
    bool result = true;
    BSAutoLock guard(&lock);
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, *key, 0);
    Map& table = map;
    if (!table.BSTScatterTableKernel_GetAt_Actor_3(table.entries, hash, key, value))
    {
        if (ResponseDefinitionMissPolicy_OnMiss(key, value))
            table.BSTScatterTableBase_SetAtImpl_Actor_3(key, value);
        else
            result = false;
    }
    return result;
}
}   // namespace ns_BSTObjectDictionary_getObjectDefinition_Actor

// @f4 0x140df5ce0
namespace ns_BSResponse_handleEvent {
uint64_t BSResponse_handleEventHelper(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t BSResponse_handleEvent(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint8_t outputValue1;
    outputValue1 = 0;
    const uint64_t callResult1 = BSResponse_handleEventHelper(arg1, arg2, arg3, arg4, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace ns_BSResponse_handleEvent

// @f4 0x140df5e20
namespace ns_hkQuaternionf_mul {
void hkQuaternionf_mul(__m128* a, const __m128* b)
{
    __m128 va = *a;
    __m128 vb = *b;
    __m128 cross = _mm_shuffle_ps(
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(vb, vb, 0xc9), va),
                   _mm_mul_ps(_mm_shuffle_ps(va, va, 0xc9), vb)),
        0xc9);
    __m128 aw = _mm_shuffle_ps(va, va, 0xff);
    __m128 bw = _mm_shuffle_ps(vb, vb, 0xff);
    __m128 r = _mm_add_ps(_mm_add_ps(cross, _mm_mul_ps(aw, vb)), _mm_mul_ps(bw, va));
    __m128 d = _mm_mul_ps(vb, va);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d, d, 0x55), _mm_shuffle_ps(d, d, 0)),
                            _mm_shuffle_ps(d, d, 0xaa));
    __m128 w = _mm_sub_ps(_mm_mul_ps(bw, aw), sum);
    *a = _mm_shuffle_ps(r, _mm_unpackhi_ps(r, w), 0xc4);
}
}   // namespace ns_hkQuaternionf_mul

// @f4 0x142aa6480
namespace ns_init_Movement_Constants_fSmallAngleS_Actor {
extern float DEG_1_Actor;
extern float fSmallAngleS_Actor;

void init_Movement_Constants_fSmallAngleS_Actor()
{
    fSmallAngleS_Actor = DEG_1_Actor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Actor

// @f4 0x142aa64a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor {
extern float DEG_1_Actor;
extern float fSmallAngleSpeedS_Actor;

void init_Movement_Constants_fSmallAngleSpeedS_Actor()
{
    fSmallAngleSpeedS_Actor = DEG_1_Actor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Actor

// @f4 0x142aa66d0
namespace ns_init_iMaxHiPerfCombatCount {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMaxHiPerfCombatCount_2;   // INISetting "iMaxHiPerfCombatCount:Combat"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMaxHiPerfCombatCount();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxHiPerfCombatCount:Combat": registers it with the INISettingCollection.
// src: STRING "iMaxHiPerfCombatCount:Combat" (the key of the setting at iMaxHiPerfCombatCount_2)
void InitINISetting_iMaxHiPerfCombatCount_Combat()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMaxHiPerfCombatCount_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iMaxHiPerfCombatCount);
}
}   // namespace ns_init_iMaxHiPerfCombatCount

// @f4 0x142aa6730
namespace ns_init_iMinBonesForForceMinimalBoneUpdateS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMinBonesForForceMinimalBoneUpdateS;   // INISetting "iMinBonesForForceMinimalBoneUpdate:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMinBonesForForceMinimalBoneUpdateS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMinBonesForForceMinimalBoneUpdate:Animation": registers it with the INISettingCollection.
// src: STRING "iMinBonesForForceMinimalBoneUpdate:Animation" (the key of the setting at iMinBonesForForceMinimalBoneUpdateS)
void InitINISetting_iMinBonesForForceMinimalBoneUpdate_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMinBonesForForceMinimalBoneUpdateS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iMinBonesForForceMinimalBoneUpdateS);
}
}   // namespace ns_init_iMinBonesForForceMinimalBoneUpdateS

// @f4 0x142aa6790
namespace ns_init_iMinBonesToGenerateWhileSittingS {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMinBonesToGenerateWhileSittingS;   // INISetting "iMinBonesToGenerateWhileSitting:Animation"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMinBonesToGenerateWhileSittingS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMinBonesToGenerateWhileSitting:Animation": registers it with the INISettingCollection.
// src: STRING "iMinBonesToGenerateWhileSitting:Animation" (the key of the setting at iMinBonesToGenerateWhileSittingS)
void InitINISetting_iMinBonesToGenerateWhileSitting_Animation()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMinBonesToGenerateWhileSittingS);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iMinBonesToGenerateWhileSittingS);
}
}   // namespace ns_init_iMinBonesToGenerateWhileSittingS

// @f4 0x142aa6970
namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor {
extern float fBS2HkScaleSC_Actor;
extern float vBS2HkScaleSC_Actor;
extern float vBS2HkScaleSC_m128_f32_1_Actor;
extern float vBS2HkScaleSC_m128_f32_2_Actor;

void init_bhkConvert_vBS2HkScaleSC_Actor()
{
	vBS2HkScaleSC_Actor = fBS2HkScaleSC_Actor;
	vBS2HkScaleSC_m128_f32_1_Actor = fBS2HkScaleSC_Actor;
	vBS2HkScaleSC_m128_f32_2_Actor = fBS2HkScaleSC_Actor;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Actor

// @f4 0x142aa69a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor {
extern float fHk2BSScaleSC_Actor;
extern float vHk2BSScaleSC_Actor;
extern float vHk2BSScaleSC_m128_f32_1_Actor;
extern float vHk2BSScaleSC_m128_f32_2_Actor;

void init_bhkConvert_vHk2BSScaleSC_Actor()
{
	vHk2BSScaleSC_Actor = fHk2BSScaleSC_Actor;
	vHk2BSScaleSC_m128_f32_1_Actor = fHk2BSScaleSC_Actor;
	vHk2BSScaleSC_m128_f32_2_Actor = fHk2BSScaleSC_Actor;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Actor

// @f4 0x142bdcfb0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_Actor

// @f4 0x142bdd010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor

// @f4 0x142bdd020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_2

// @f4 0x142bdd030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_3

// @f4 0x142bdd040
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_4

// @f4 0x142bdd050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_5

// @f4 0x142bdd060
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_6

// @f4 0x142bdd070
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_7

// @f4 0x142bdd080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_Actor_8

// @f4 0x142bdd090
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_Actor

// @f4 0x142bdd0a0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Actor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_Actor;
void BSTScatterTableBase_dtor_BGSAttachTechniques_2(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_Actor() { BSTScatterTableBase_dtor_BGSAttachTechniques_2(&AttachTechniqueM_at_8_Actor); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_Actor

// @f4 0x142bdd0b0
namespace ns_atexit_AttachReference_BGSAttachReferenceEventSource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachReference_BGSAttachReferenceEventSource;
void BSTEventSource_AttachReference_Event_dtor(void *object);

void atexit_AttachReference_BGSAttachReferenceEventSource() { BSTEventSource_AttachReference_Event_dtor(&AttachReference_BGSAttachReferenceEventSource); }
}   // namespace ns_atexit_AttachReference_BGSAttachReferenceEventSource

// @f4 0x142bdd0c0
namespace ns_atexit_DefaultMovementParametersS {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IMovementParameters_vftable[];
extern unsigned char DefaultMovementParametersS_uiRefCount_Actor[];
extern void* DefaultMovementParametersS_Actor;
void BSIntrusiveRefCounted_dtor(void*);

void atexit_DefaultMovementParametersS()
{
    DefaultMovementParametersS_Actor = IMovementParameters_vftable;
    BSIntrusiveRefCounted_dtor(DefaultMovementParametersS_uiRefCount_Actor);
}
}   // namespace ns_atexit_DefaultMovementParametersS

// @f4 0x142bdd0e0
namespace ns_atexit_FXPickBoneBaseName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneBaseName;
void BSFixedString_dtor(void *object);

void atexit_FXPickBoneBaseName() { BSFixedString_dtor(&FXPickBoneBaseName); }
}   // namespace ns_atexit_FXPickBoneBaseName

// @f4 0x142bdd0f0
namespace ns_atexit_FXPickBoneVariableName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneVariableName;
void BSFixedString_dtor(void *object);

void atexit_FXPickBoneVariableName() { BSFixedString_dtor(&FXPickBoneVariableName); }
}   // namespace ns_atexit_FXPickBoneVariableName

// @f4 0x142bdd100
namespace ns_atexit_FXPickBoneVariableType {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickBoneVariableType;
void BSFixedString_dtor(void *object);

void atexit_FXPickBoneVariableType() { BSFixedString_dtor(&FXPickBoneVariableType); }
}   // namespace ns_atexit_FXPickBoneVariableType

// @f4 0x142bdd110
namespace ns_atexit_FXPickEndBaseName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FXPickEndBaseName;
void BSFixedString_dtor(void *object);

void atexit_FXPickEndBaseName() { BSFixedString_dtor(&FXPickEndBaseName); }
}   // namespace ns_atexit_FXPickEndBaseName

// @f4 0x142bdd120
namespace ns_atexit_ManualGraphChange {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ManualGraphChange_Actor;
void BSFixedString_dtor(void *object);

void atexit_ManualGraphChange() { BSFixedString_dtor(&ManualGraphChange_Actor); }
}   // namespace ns_atexit_ManualGraphChange

// @f4 0x142bdd130
namespace ns_atexit_bActorSelfShadowing {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bActorSelfShadowing:Display".
extern SettingT<INISettingCollection> bActorSelfShadowing_2;

// Exit-time destructor of the INI setting "bActorSelfShadowing:Display".  src: STRING "bActorSelfShadowing:Display" (the setting's key)
void DestroyINISetting_bActorSelfShadowing_Display()
{
    bActorSelfShadowing_2.~SettingT();
}
}   // namespace ns_atexit_bActorSelfShadowing

// @f4 0x142bdd170
namespace ns_atexit_bAllowGraphDrivenS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAllowGraphDriven:Animation".
extern SettingT<INISettingCollection> bAllowGraphDrivenS;

// Exit-time destructor of the INI setting "bAllowGraphDriven:Animation".  src: STRING "bAllowGraphDriven:Animation" (the setting's key)
void DestroyINISetting_bAllowGraphDriven_Animation()
{
    bAllowGraphDrivenS.~SettingT();
}
}   // namespace ns_atexit_bAllowGraphDrivenS

// @f4 0x142bdd1b0
namespace ns_atexit_bAnimInterpEnableS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAnimInterpEnable:Animation".
extern SettingT<INISettingCollection> bAnimInterpEnableS;

// Exit-time destructor of the INI setting "bAnimInterpEnable:Animation".  src: STRING "bAnimInterpEnable:Animation" (the setting's key)
void DestroyINISetting_bAnimInterpEnable_Animation()
{
    bAnimInterpEnableS.~SettingT();
}
}   // namespace ns_atexit_bAnimInterpEnableS

// @f4 0x142bdd1f0
namespace ns_atexit_bAssertOnBadMovementAngleFromGraph {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bAssertOnBadMovementAngle:Animation".
extern SettingT<INISettingCollection> bAssertOnBadMovementAngleFromGraph;

// Exit-time destructor of the INI setting "bAssertOnBadMovementAngle:Animation".  src: STRING "bAssertOnBadMovementAngle:Animation" (the setting's key)
void DestroyINISetting_bAssertOnBadMovementAngle_Animation()
{
    bAssertOnBadMovementAngleFromGraph.~SettingT();
}
}   // namespace ns_atexit_bAssertOnBadMovementAngleFromGraph

// @f4 0x142bdd3b0
namespace ns_atexit_bDismemberRedressLimb {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDismemberRedressLimb:GamePlay".
extern SettingT<INISettingCollection> bDismemberRedressLimb_2;

// Exit-time destructor of the INI setting "bDismemberRedressLimb:GamePlay".  src: STRING "bDismemberRedressLimb:GamePlay" (the setting's key)
void DestroyINISetting_bDismemberRedressLimb_GamePlay()
{
    bDismemberRedressLimb_2.~SettingT();
}
}   // namespace ns_atexit_bDismemberRedressLimb

// @f4 0x142bdd3f0
namespace ns_atexit_bFeedbackToGraphFromCharacterControllerS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bFeedbackToGraphFromCharacterController:Animation".
extern SettingT<INISettingCollection> bFeedbackToGraphFromCharacterControllerS;

// Exit-time destructor of the INI setting "bFeedbackToGraphFromCharacterController:Animation".  src: STRING "bFeedbackToGraphFromCharacterController:Animation" (the setting's key)
void DestroyINISetting_bFeedbackToGraphFromCharacterController_Animation()
{
    bFeedbackToGraphFromCharacterControllerS.~SettingT();
}
}   // namespace ns_atexit_bFeedbackToGraphFromCharacterControllerS

// @f4 0x142bdd430
namespace ns_atexit_bForceJumpingFromGraph {
extern const void* SettingT_INISettingCollection_vftable[];

struct Setting
{
    const void* dispatch;
};

struct INISettingCollection
{
    virtual void Load();
    virtual void Save();
    virtual void Remove(Setting* setting);
};

extern Setting bForceJumpingFromGraph_2;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

void atexit_bForceJumpingFromGraph()
{
    bForceJumpingFromGraph_2.dispatch = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&bForceJumpingFromGraph_2);
    Setting_dtor(&bForceJumpingFromGraph_2);
}
}   // namespace ns_atexit_bForceJumpingFromGraph

// @f4 0x142bdd470
namespace ns_atexit_bHumanoidFootIKEnableS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bHumanoidFootIKEnable:Animation".
extern SettingT<INISettingCollection> bHumanoidFootIKEnableS;

// Exit-time destructor of the INI setting "bHumanoidFootIKEnable:Animation".  src: STRING "bHumanoidFootIKEnable:Animation" (the setting's key)
void DestroyINISetting_bHumanoidFootIKEnable_Animation()
{
    bHumanoidFootIKEnableS.~SettingT();
}
}   // namespace ns_atexit_bHumanoidFootIKEnableS

// @f4 0x142bdd5b0
namespace ns_atexit_bUseAnimationBoneLOD {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseAnimationBoneLOD:Animation".
extern SettingT<INISettingCollection> bUseAnimationBoneLOD_2;

// Exit-time destructor of the INI setting "bUseAnimationBoneLOD:Animation".  src: STRING "bUseAnimationBoneLOD:Animation" (the setting's key)
void DestroyINISetting_bUseAnimationBoneLOD_Animation()
{
    bUseAnimationBoneLOD_2.~SettingT();
}
}   // namespace ns_atexit_bUseAnimationBoneLOD

// @f4 0x142bdd6b0
namespace ns_atexit_NavMeshMovement_bUseNavMeshForMovement {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseNavMeshForMovement:Actor".
extern SettingT<INISettingCollection> NavMeshMovement_bUseNavMeshForMovement;

// Exit-time destructor of the INI setting "bUseNavMeshForMovement:Actor".  src: STRING "bUseNavMeshForMovement:Actor" (the setting's key)
void DestroyINISetting_bUseNavMeshForMovement_Actor()
{
    NavMeshMovement_bUseNavMeshForMovement.~SettingT();
}
}   // namespace ns_atexit_NavMeshMovement_bUseNavMeshForMovement

// @f4 0x142bdd7b0
namespace ns_atexit_Actor_OnFreezeDirection_blendEventSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char blendEventSC;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_blendEventSC() { BSFixedString_dtor(&blendEventSC); }
}   // namespace ns_atexit_Actor_OnFreezeDirection_blendEventSC

// @f4 0x142bdd7c0
namespace ns_atexit_anonymous_namespace_IsBow_bowName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bowName;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_IsBow_bowName() { BSFixedString_dtor(&bowName); }
}   // namespace ns_atexit_anonymous_namespace_IsBow_bowName

// @f4 0x142bdd7d0
namespace ns_atexit_Actor_Load3D_cam {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cam_Actor;
void BSFixedString_dtor(void *object);

void atexit_Actor_Load3D_cam() { BSFixedString_dtor(&cam_Actor); }
}   // namespace ns_atexit_Actor_Load3D_cam

// @f4 0x142bdd7e0
namespace ns_atexit_Actor_Load3D_cc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char cc_Actor;
void BSFixedString_dtor(void *object);

void atexit_Actor_Load3D_cc() { BSFixedString_dtor(&cc_Actor); }
}   // namespace ns_atexit_Actor_Load3D_cc

// @f4 0x142bdd7f0
namespace ns_atexit_Actor_Load3D_ctp {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ctp;
void BSFixedString_dtor(void *object);

void atexit_Actor_Load3D_ctp() { BSFixedString_dtor(&ctp); }
}   // namespace ns_atexit_Actor_Load3D_ctp

// @f4 0x142bdd800
namespace ns_atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Actor(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor;
extern ElementArray evtSource_pSinksA_pBuffer_Actor;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Actor(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor);
}
}   // namespace ns_atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdd8f0
namespace ns_atexit_ActorKill_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Actor_2(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_2;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Actor_2(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ActorKill_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_2);
}
}   // namespace ns_atexit_ActorKill_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdd9e0
namespace ns_atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Actor_3(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_5;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_5;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_5;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Actor_3(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_5);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_5);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_5);
}
}   // namespace ns_atexit_AssaultCrime_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddad0
namespace ns_atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Actor_5(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_3;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_3;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_3;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Actor_5(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_3);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_3);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_3);
}
}   // namespace ns_atexit_DisarmedEvent_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddbc0
namespace ns_atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Actor_6(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_4;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_4;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_4;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Actor_6(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_4);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_4);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_4);
}
}   // namespace ns_atexit_FactionRankChange_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddcb0
namespace ns_atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Actor_7(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_7;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_7;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_7;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Actor_7(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_7);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_7);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_7);
}
}   // namespace ns_atexit_GrandTheftHorse_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bddda0
namespace ns_atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_Actor_8(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_Actor_6;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_Actor_6;
extern ElementArray evtSource_pSinksA_pBuffer_Actor_6;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_Actor_8(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_Actor_6);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_Actor_6);
    DestroyArray(&evtSource_pSinksA_pBuffer_Actor_6);
}
}   // namespace ns_atexit_MurderCrime_anonymous_namespace_QEventSource_evtSource

// @f4 0x142bdde90
namespace ns_atexit_fDecapInitialSpeed {
// vftable of SettingT<INISettingCollection>.  src: RTTI
extern const void* const SettingT_INISettingCollection_vftable[];

// A setting registered with INISettingCollection.
struct Setting142bdde90 {
    const void* const* vftable;
};

// The INISettingCollection singleton; slot 2 removes a setting.
struct SettingCollection {
    virtual void Slot0();
    virtual void Slot1();
    virtual void RemoveSetting(Setting142bdde90* setting);
};

extern Setting142bdde90 fDecapInitialSpeed;
extern SettingCollection* SettingT_INISettingCollection_pCollection;
// Makes sure the collection singleton exists.
void SettingT_INISettingCollection_InitCollection();
// Setting::~Setting
void Setting_dtor(Setting142bdde90* setting);

// At exit: destroy the global SettingT<INISettingCollection> at fDecapInitialSpeed, unregistering it first.
void atexit_fDecapInitialSpeed()
{
    fDecapInitialSpeed.vftable = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->RemoveSetting(&fDecapInitialSpeed);
    Setting_dtor(&fDecapInitialSpeed);
}
}   // namespace ns_atexit_fDecapInitialSpeed

// @f4 0x142bddf10
namespace ns_atexit_fFXPickMaxDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fFXPickMaxDistance:Display".
extern SettingT<INISettingCollection> fFXPickMaxDistance_2;

// Exit-time destructor of the INI setting "fFXPickMaxDistance:Display".  src: STRING "fFXPickMaxDistance:Display" (the setting's key)
void DestroyINISetting_fFXPickMaxDistance_Display()
{
    fFXPickMaxDistance_2.~SettingT();
}
}   // namespace ns_atexit_fFXPickMaxDistance

// @f4 0x142bddf50
namespace ns_atexit_fFollowerTeleportOffsetFudgeSC {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fFollowerTeleportOffsetFudge:Pathfinding".
extern SettingT<INISettingCollection> fFollowerTeleportOffsetFudgeSC;

// Exit-time destructor of the INI setting "fFollowerTeleportOffsetFudge:Pathfinding".  src: STRING "fFollowerTeleportOffsetFudge:Pathfinding" (the setting's key)
void DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding()
{
    fFollowerTeleportOffsetFudgeSC.~SettingT();
}
}   // namespace ns_atexit_fFollowerTeleportOffsetFudgeSC

// @f4 0x142bde290
namespace ns_atexit_NavMeshMovement_fNotVisibleNavmeshMoveDist {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fNotVisibleNavmeshMoveDist:Actor".
extern SettingT<INISettingCollection> NavMeshMovement_fNotVisibleNavmeshMoveDist;

// Exit-time destructor of the INI setting "fNotVisibleNavmeshMoveDist:Actor".  src: STRING "fNotVisibleNavmeshMoveDist:Actor" (the setting's key)
void DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor()
{
    NavMeshMovement_fNotVisibleNavmeshMoveDist.~SettingT();
}
}   // namespace ns_atexit_NavMeshMovement_fNotVisibleNavmeshMoveDist

// @f4 0x142bde490
namespace ns_atexit_fUpdateDelaySecondsMin {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fUpdateDelaySecondsMin:HeadTracking".
extern SettingT<INISettingCollection> fUpdateDelaySecondsMin_2;

// Exit-time destructor of the INI setting "fUpdateDelaySecondsMin:HeadTracking".  src: STRING "fUpdateDelaySecondsMin:HeadTracking" (the setting's key)
void DestroyINISetting_fUpdateDelaySecondsMin_HeadTracking()
{
    fUpdateDelaySecondsMin_2.~SettingT();
}
}   // namespace ns_atexit_fUpdateDelaySecondsMin

// @f4 0x142bde4d0
namespace ns_atexit_NavMeshMovement_fVisibleNavmeshMoveDist {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fVisibleNavmeshMoveDist:Actor".
extern SettingT<INISettingCollection> NavMeshMovement_fVisibleNavmeshMoveDist;

// Exit-time destructor of the INI setting "fVisibleNavmeshMoveDist:Actor".  src: STRING "fVisibleNavmeshMoveDist:Actor" (the setting's key)
void DestroyINISetting_fVisibleNavmeshMoveDist_Actor()
{
    NavMeshMovement_fVisibleNavmeshMoveDist.~SettingT();
}
}   // namespace ns_atexit_NavMeshMovement_fVisibleNavmeshMoveDist

// @f4 0x142bde510
namespace ns_atexit_Actor_OnFreezeDirection_freezeEventSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char freezeEventSC;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_freezeEventSC() { BSFixedString_dtor(&freezeEventSC); }
}   // namespace ns_atexit_Actor_OnFreezeDirection_freezeEventSC

// @f4 0x142bde520
namespace ns_atexit_Actor_InitiateDismountPackage_fsjumpStateSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fsjumpStateSC;
void BSFixedString_dtor(void *object);

void atexit_Actor_InitiateDismountPackage_fsjumpStateSC() { BSFixedString_dtor(&fsjumpStateSC); }
}   // namespace ns_atexit_Actor_InitiateDismountPackage_fsjumpStateSC

// @f4 0x142bde5b0
namespace ns_atexit_iMaxHiPerfCombatCount {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMaxHiPerfCombatCount:Combat".
extern SettingT<INISettingCollection> iMaxHiPerfCombatCount_2;

// Exit-time destructor of the INI setting "iMaxHiPerfCombatCount:Combat".  src: STRING "iMaxHiPerfCombatCount:Combat" (the setting's key)
void DestroyINISetting_iMaxHiPerfCombatCount_Combat()
{
    iMaxHiPerfCombatCount_2.~SettingT();
}
}   // namespace ns_atexit_iMaxHiPerfCombatCount

// @f4 0x142bde5f0
namespace ns_atexit_iMinBonesForForceMinimalBoneUpdateS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMinBonesForForceMinimalBoneUpdate:Animation".
extern SettingT<INISettingCollection> iMinBonesForForceMinimalBoneUpdateS;

// Exit-time destructor of the INI setting "iMinBonesForForceMinimalBoneUpdate:Animation".  src: STRING "iMinBonesForForceMinimalBoneUpdate:Animation" (the setting's key)
void DestroyINISetting_iMinBonesForForceMinimalBoneUpdate_Animation()
{
    iMinBonesForForceMinimalBoneUpdateS.~SettingT();
}
}   // namespace ns_atexit_iMinBonesForForceMinimalBoneUpdateS

// @f4 0x142bde630
namespace ns_atexit_iMinBonesToGenerateWhileSittingS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "iMinBonesToGenerateWhileSitting:Animation".
extern SettingT<INISettingCollection> iMinBonesToGenerateWhileSittingS;

// Exit-time destructor of the INI setting "iMinBonesToGenerateWhileSitting:Animation".  src: STRING "iMinBonesToGenerateWhileSitting:Animation" (the setting's key)
void DestroyINISetting_iMinBonesToGenerateWhileSitting_Animation()
{
    iMinBonesToGenerateWhileSittingS.~SettingT();
}
}   // namespace ns_atexit_iMinBonesToGenerateWhileSittingS

// @f4 0x142bde6f0
namespace ns_atexit_Actor_SetWantCasting_strbWantCastLeft {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strbWantCastLeft;
void BSFixedString_dtor(void *object);

void atexit_Actor_SetWantCasting_strbWantCastLeft() { BSFixedString_dtor(&strbWantCastLeft); }
}   // namespace ns_atexit_Actor_SetWantCasting_strbWantCastLeft

// @f4 0x142bde700
namespace ns_atexit_Actor_SetWantCasting_strbWantCastRight {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strbWantCastRight;
void BSFixedString_dtor(void *object);

void atexit_Actor_SetWantCasting_strbWantCastRight() { BSFixedString_dtor(&strbWantCastRight); }
}   // namespace ns_atexit_Actor_SetWantCasting_strbWantCastRight

// @f4 0x142bde710
namespace ns_atexit_Actor_SetWantCasting_strbWantCastVoice {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char strbWantCastVoice;
void BSFixedString_dtor(void *object);

void atexit_Actor_SetWantCasting_strbWantCastVoice() { BSFixedString_dtor(&strbWantCastVoice); }
}   // namespace ns_atexit_Actor_SetWantCasting_strbWantCastVoice

// @f4 0x142bde720
namespace ns_atexit_Actor_OnFreezeDirection_syncBlendDirection {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char syncBlendDirection;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_syncBlendDirection() { BSFixedString_dtor(&syncBlendDirection); }
}   // namespace ns_atexit_Actor_OnFreezeDirection_syncBlendDirection

// @f4 0x142bde730
namespace ns_atexit_Actor_OnFreezeDirection_syncFreezeDirection {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char syncFreezeDirection;
void BSFixedString_dtor(void *object);

void atexit_Actor_OnFreezeDirection_syncFreezeDirection() { BSFixedString_dtor(&syncFreezeDirection); }
}   // namespace ns_atexit_Actor_OnFreezeDirection_syncFreezeDirection
