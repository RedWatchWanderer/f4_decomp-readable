// Functions of game/interface/hud/ScopedHUDInventoryChangeMessageHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/Member8_Object.h"
#include "shared/Part.h"
#include "BSTArray_inst.h"
#include "types/BSFixedStringCS.h"
#include "types/HUDInventoryChangeMessageEvent.h"

// @f4 0x140ae1160  game/interface/hud/ScopedHUDInventoryChangeMessageHelper.cpp:43
namespace ns_HUDInventoryChangeMessageEvent_HandlePlayerItemAdded {
class TESBoundObject;
// Returns the value the guard is built from.  src: reasoned name
extern "C" void* BGSInventoryItem_GetDisplayFullName_TESBoundObject(void* aSelf);

// Builds the guard.  src: reasoned name
extern "C" void BSFixedStringCS_ctor_char(void** aGuard, void* aValue);

// Destroys the guard.  src: reasoned name
extern "C" void BSFixedStringCS_dtor(void** aGuard);

// Lazily creates the global table.  src: reasoned name
extern "C" void* BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(void* aStorage, void* aArgument);

// Inserts the entry into the table.  src: reasoned name
extern "C" void BSTEventSource_HUDInventoryChangeMessageEvent_Notify(void* aTable, void* aEntry);

// The lazily created global table.
// src: reasoned name
struct GlobalTable
{
    char pad0[0x10];
    char m_body;  // +0x10
};

// The table pointer.  src: reasoned name
extern "C" GlobalTable* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;

// Storage for the global table.  src: reasoned name
extern "C" char BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent[];

// The descriptor the table is created from.
// src: reasoned name
struct TableDescriptor
{
    char pad0[0x10];
    char m_field10;  // +0x10
};

// The descriptor itself.  src: reasoned name
extern "C" TableDescriptor* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

// One insert request.
// src: PDB 1.10.155 (name)
struct HUDInventoryChangeMessageEvent
{
    void* pBoundObject;            // +0x00
    void* FullDisplayName;           // +0x08
    unsigned int Count;   // +0x10
    unsigned int eChangeType; // +0x14
};

void HUDInventoryChangeMessageEvent_HandlePlayerItemAdded(TESBoundObject* apBoundObject, void* arExtra, unsigned int aNumAdded)
{
    if (aNumAdded == 0)
        return;

    HUDInventoryChangeMessageEvent entry;
    void* guardValue = BGSInventoryItem_GetDisplayFullName_TESBoundObject(apBoundObject);
    entry.pBoundObject = apBoundObject;
    BSFixedStringCS_ctor_char(&entry.FullDisplayName, guardValue);
    entry.Count = aNumAdded;
    entry.eChangeType = 0;

    if (!BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent)
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = (GlobalTable*)BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->m_field10);

    BSTEventSource_HUDInventoryChangeMessageEvent_Notify(&BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent->m_body, &entry);
    BSFixedStringCS_dtor(&entry.FullDisplayName);
}
}   // namespace ns_HUDInventoryChangeMessageEvent_HandlePlayerItemAdded

// @f4 0x140ae11f0  game/interface/hud/ScopedHUDInventoryChangeMessageHelper.cpp:34
namespace ns_HUDInventoryChangeMessageEvent_ctor_TESBoundObject {
struct HUDInventoryChangeMessageEvent;

struct HUDInventoryChangeMessageEvent
{
	unsigned __int64 pBoundObject;
	Member8_Object FullDisplayName;
	unsigned int Count;
	unsigned int eChangeType;
};

void BSFixedStringCS_ctor_char(void*, unsigned __int64);

HUDInventoryChangeMessageEvent* HUDInventoryChangeMessageEvent_ctor_TESBoundObject(HUDInventoryChangeMessageEvent* apThis, unsigned __int64 apBoundObject, unsigned __int64 apFullDisplayName, unsigned int aCount, unsigned int aeChangeType)
{
	apThis->pBoundObject = apBoundObject;
	BSFixedStringCS_ctor_char(&apThis->FullDisplayName, apFullDisplayName);
	apThis->Count = (unsigned int)aCount;
	apThis->eChangeType = (unsigned int)aeChangeType;
	return apThis;
}
}   // namespace ns_HUDInventoryChangeMessageEvent_ctor_TESBoundObject

// @f4 0x140ae1230  game/interface/hud/ScopedHUDInventoryChangeMessageHelper.cpp:57
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x8];
    void* FullDisplayName;  // 8
};

// src: reasoned name. Whether both records hold the same key.
bool HUDInventoryChangeMessageEvent_MatchesDisplayName(const Record* arLHS, const Record* arRHS)
{
    return arLHS->FullDisplayName == arRHS->FullDisplayName;
}

// @f4 0x140ae1250  game/interface/hud/ScopedHUDInventoryChangeMessageHelper.cpp:66
namespace ns_ScopedHUDInventoryChangeMessageHelper_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// An array that keeps its first items in the object itself.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <int Size>
struct BSTSmallArray {
    BSTSmallArray() : capacity(0x80000000) { BSTArrayBase_ctor(&size); }

    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[Size];
    };
    uint32_t size;
};

class TESBoundObject;

// Collects inventory changes and shows them on the HUD when it ends.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class ScopedHUDInventoryChangeMessageHelper {
public:
    ScopedHUDInventoryChangeMessageHelper(TESBoundObject* object);

    TESBoundObject* pBoundObject;
    BSTSmallArray<0x60> RemoveItemDataA;
};

// src: modding community (Buffout 4 PDB)
ScopedHUDInventoryChangeMessageHelper::ScopedHUDInventoryChangeMessageHelper(TESBoundObject* object) : pBoundObject(object)
{
}
}   // namespace ns_ScopedHUDInventoryChangeMessageHelper_ctor

// @f4 0x140ae1280  game/interface/hud/ScopedHUDInventoryChangeMessageHelper.cpp:74
namespace ns_ScopedHUDInventoryChangeMessageHelper_dtor {
struct String
{
    void* pData;
};

struct Event
{
    uint64_t unk00;
    String text;
    uint64_t unk10;
};

struct Base
{
    uint32_t iSize;
};

struct Array
{
    uint32_t capacityAndStorage;
    uint32_t unk04;
    union
    {
        Event* heapEntries;
        Event inlineStorage[4];
    };
    Base base;

    Event* begin()
    {
        if (!base.iSize)
            return 0;
        if (capacityAndStorage & 0x80000000u)
            return inlineStorage;
        return heapEntries;
    }

    Event* end()
    {
        if (!base.iSize)
            return 0;
        Event* entries;
        if (capacityAndStorage & 0x80000000u)
            entries = inlineStorage;
        else
            entries = heapEntries;
        return entries + base.iSize;
    }
};

class TESBoundObject;
struct ScopedHUDInventoryChangeMessageHelper
{
    TESBoundObject* pBoundObject;
    Array RemoveItemDataA;
};

struct Notifier
{
    uint8_t unk00[0x10];
};

struct EventSource
{
    uint8_t unk00[0x10];
    Notifier notifier;
};

struct KillSource
{
    uint8_t unk00[0x10];
};

extern EventSource* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
extern EventSource BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent;
extern KillSource* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

EventSource* BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(EventSource* source, KillSource* kill);
void BSTEventSource_HUDInventoryChangeMessageEvent_Notify(Notifier* notifier, const Event* event);
void BSFixedStringCS_dtor(String* text);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Array* array);
void BSTArrayBase_dtor(Base* base);

// src: PC_PDB_2019 0x140ae1280
void ScopedHUDInventoryChangeMessageHelper_dtor(ScopedHUDInventoryChangeMessageHelper* self)
{
    Event* it = self->RemoveItemDataA.begin();
    Event* last = self->RemoveItemDataA.end();
    Array* array = &self->RemoveItemDataA;

    for (; it != last; ++it)
    {
        EventSource* source = BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
        if (!source)
        {
            source = BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 1);
            BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = source;
        }
        BSTEventSource_HUDInventoryChangeMessageEvent_Notify(&source->notifier, it);
    }

    uint32_t isInline = array->capacityAndStorage >> 31;
    Event* data = isInline ? array->inlineStorage : array->heapEntries;

    if (data)
    {
        uint32_t elementCount = array->base.iSize;
        Event* elements = isInline ? array->inlineStorage : array->heapEntries;

        for (uint32_t i = 0; i < elementCount; ++i)
            BSFixedStringCS_dtor(&elements[i].text);

        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->base.iSize = 0;
    }

    return BSTArrayBase_dtor(&array->base);
}
}   // namespace ns_ScopedHUDInventoryChangeMessageHelper_dtor

// @f4 0x140ae1480  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_HUDInventoryChangeMessageEvent {
class BGSLocalizedString;
extern void BSFixedStringCS_ctor_2(BGSLocalizedString*, const BGSLocalizedString&) throw();
class BGSLocalizedString {
    const void* entry;
public:
    BGSLocalizedString(const BGSLocalizedString& other) { BSFixedStringCS_ctor_2(this, other); }
};

class TESBoundObject;
struct HUDInventoryChangeMessageEvent {
    TESBoundObject* item;
    BGSLocalizedString name;
    int count;
    unsigned flags;
};

template<unsigned N> class BSTSmallArrayHeapAllocator {
    unsigned capacityAndLocalFlag;
    union {
        void* heapStorage;
        unsigned char localStorage[N];
    };
protected:
    void* GetData() { return (capacityAndLocalFlag & 0x80000000u) ? localStorage : heapStorage; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140ae1480
void BSTArray<HUDInventoryChangeMessageEvent, BSTSmallArrayHeapAllocator<96>>::ConstructItems<const HUDInventoryChangeMessageEvent&>(
    unsigned aiStartIndex, unsigned aiCount, const HUDInventoryChangeMessageEvent& aP0)
{
    typedef HUDInventoryChangeMessageEvent Element;
    Element* ploc = static_cast<Element*>(GetData()) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) Element(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_HUDInventoryChangeMessageEvent

// @f4 0x140ae1500  bscore/bstarrayalg.h:197
namespace ns_Find_HUDInventoryChangeMessageEvent_96 {
struct BSTArray {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x58];
    uint32_t iSize;
};

extern "C" uint32_t Find_HUDInventoryChangeMessageEvent_96(BSTArray* arArray, void* arValue, uint32_t aiStartIndex, bool (**arFunctor)(void*, void*))
{
    uint32_t isize = arArray->iSize;
    uint32_t iretIndex = 0xFFFFFFFF;
    uint32_t i = aiStartIndex;
    if (i < isize) {
        do {
            if (iretIndex != 0xFFFFFFFF) {
                break;
            }
            void* base;
            if (arArray->flags & 0x80000000U) {
                base = &arArray->data;
            } else {
                base = arArray->data;
            }
            void* elem = static_cast<uint8_t*>(base) + static_cast<uint64_t>(i) * 24;
            if ((*arFunctor)(elem, arValue)) {
                iretIndex = i;
            }
            ++i;
        } while (i < isize);
    }
    return iretIndex;
}
}   // namespace ns_Find_HUDInventoryChangeMessageEvent_96

// @f4 0x140ae1580  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_HUDInventoryChangeMessageEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent;
Owner* BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_HUDInventoryChangeMessageEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_HUDInventoryChangeMessageEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent)
        BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent = BSTGlobalEvent_EventSource_HUDInventoryChangeMessageEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_HUDInventoryChangeMessageEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_HUDInventoryChangeMessageEvent_Notify(&BSTSingletonSDMBase_pinstanceS_HUDInventoryChangeMessageEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_HUDInventoryChangeMessageEvent

// @f4 0x140ae15d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_HUDInventoryChangeMessageEvent_96 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray60* BSTArray_ctor_HUDInventoryChangeMessageEvent_96(SmallArray60* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTArray_ctor_HUDInventoryChangeMessageEvent_96

// @f4 0x140ae1640  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_HUDInventoryChangeMessageEvent_4_ctor {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name (BSTSmallArray<T>::BSTSmallArray, one instance of the template, written out as a free
// function). Starts empty with the items stored inline.
SmallArray60* BSTSmallArray_HUDInventoryChangeMessageEvent_4_ctor(SmallArray60* array)
{
    array->capacityAndFlag = 0x80000000;
    BSTArrayBase_ctor(array);
    return array;
}
}   // namespace ns_BSTSmallArray_HUDInventoryChangeMessageEvent_4_ctor

// @f4 0x140ae1670
namespace ns_HUDInventoryChangeMessageEvent_ctor_ScopedHUDInventoryChangeMessageHelper {

// Defined in another unit.
void BSFixedStringCS_ctor_2(BSFixedStringCS* dest, const BSFixedStringCS* src);

// src: PDB 1.10.155 - HUDInventoryChangeMessageEvent
class TESBoundObject;

// src: PDB 1.10.155 - HUDInventoryChangeMessageEvent::HUDInventoryChangeMessageEvent
HUDInventoryChangeMessageEvent* HUDInventoryChangeMessageEvent_ctor_ScopedHUDInventoryChangeMessageHelper(
    HUDInventoryChangeMessageEvent* this_ptr,
    const HUDInventoryChangeMessageEvent* that)
{
    this_ptr->pBoundObject = that->pBoundObject;
    BSFixedStringCS_ctor_2(&this_ptr->FullDisplayName, &that->FullDisplayName);
    this_ptr->Count = that->Count;
    this_ptr->eChangeType = that->eChangeType;
    return this_ptr;
}
}   // namespace ns_HUDInventoryChangeMessageEvent_ctor_ScopedHUDInventoryChangeMessageHelper

// @f4 0x140ae16b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_HUDInventoryChangeMessageEvent_96 {
// src: reasoned name (BSTSmallArray<T, 0x60-byte inline buffer> destructor) for a 0x18-byte entry whose member at
// +8 is destroyed by BSFixedStringCS_dtor: destroys the entries, frees the block (BSTSmallArrayHeapAllocatorCore_Deallocate), empties the array, then
// the BSTArrayBase part (BSTArrayBase_dtor).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct Value
{
    ~Value() throw() { BSFixedStringCS_dtor(); }
    void BSFixedStringCS_dtor() throw();

    void* data;
};

struct Entry
{
    void* key;                // 00
    Value value;     // 08
    void* unk10;              // 10
};

// src: RTTI (BSTSmallArrayHeapAllocator<N>): the top bit of the capacity word marks the inline buffer
template <uint32_t N>
class LocalBSTSmallArrayHeapAllocator
{
public:
    uint32_t IsLocal() const { return capacity >> 31; }
    void* GetData() { return IsLocal() ? local : heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate() throw();   // Deallocate

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct EntrySmallArray : LocalBSTSmallArrayHeapAllocator<0x60>
{
    ~EntrySmallArray() throw();

    BSTArrayBase base;   // 68
};

EntrySmallArray::~EntrySmallArray() throw()
{
    if (GetData()) {
        uint32_t count = base.size;
        Entry* items = (Entry*)GetData();
        for (uint32_t i = 0; i < count; ++i) {
            items->~Entry();
            ++items;
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_HUDInventoryChangeMessageEvent_96

// @f4 0x140ae1830
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* HUDInventoryChangeMessageEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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

// @f4 0x140ae1940  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_HUDInventoryChangeMessageEvent_96 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x60 bytes inline (count after the inline space).
struct SmallArray60 : public BSTSmallArrayHeapAllocator<0x60>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_HUDInventoryChangeMessageEvent(SmallArray60* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x60>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace ns_BSTArray_AddUninitialized_HUDInventoryChangeMessageEvent_96

// @f4 0x140ae1980  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_HUDInventoryChangeMessageEvent_96 {
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

struct BSTArray {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x58];
    uint32_t iSize;
};

extern "C" void BSTArray_Clear_HUDInventoryChangeMessageEvent(BSTArray* self, uint8_t abFreeMemory)
{
    uint32_t eax = self->flags >> 0x1f;
    void** rbx = &self->data;
    void* rcx;
    if (eax != 0) {
        rcx = rbx;
    } else {
        rcx = *rbx;
    }
    if (rcx != nullptr) {
        uint32_t ecx = self->iSize;
        if (eax == 0) {
            rbx = static_cast<void**>(*rbx);
        }
        if (ecx != 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(rbx) + 8;
            uint64_t count = ecx;
            do {
                BSFixedStringCS_dtor(p);
                p += 0x18;
            } while (--count);
        }
        if (abFreeMemory != 0) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        }
        self->iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_HUDInventoryChangeMessageEvent_96

// @f4 0x140ae1a10  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_HUDInventoryChangeMessageEvent {
struct Item {
    void* field_0;
    void* field_8;
    void* field_10;
};

// An array with room for its first elements inside itself: the top bit of the capacity word says the elements
// live in the inline storage; otherwise the storage holds a pointer to a heap block.
struct ItemArray {
    uint32_t capacityAndFlags;
    uint32_t field_4;
    union {
        Item* heapItems;
        Item inlineItems[1];
    };

    Item* GetItems() { return (capacityAndFlags & 0x80000000) ? inlineItems : heapItems; }
};

void BSFixedStringCS_dtor(void* object);

// Releases the member at +8 of each element in [index, index + count).
void BSTArray_DestructItems_HUDInventoryChangeMessageEvent(ItemArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Item* item = &array->GetItems()[aiStartIndex];
    if (aiCount != 0) {
        size_t remaining = aiCount;
        do {
            BSFixedStringCS_dtor(&item->field_8);
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_HUDInventoryChangeMessageEvent

// @f4 0x140ae1a70  bscore/bstevent.h:207
namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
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
        Unknown_Functor functor;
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

class HUDInventoryChangeMessageEvent;
class BSTEventSource_HUDInventoryChangeMessageEvent;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const HUDInventoryChangeMessageEvent* event, BSTEventSource_HUDInventoryChangeMessageEvent* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_HUDInventoryChangeMessageEvent {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_HUDInventoryChangeMessageEvent_Notify(const HUDInventoryChangeMessageEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_HUDInventoryChangeMessageEvent::BSTEventSource_HUDInventoryChangeMessageEvent_Notify(const HUDInventoryChangeMessageEvent* arEvent)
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
}   // namespace ns_BSTEventSource_HUDInventoryChangeMessageEvent_Notify
