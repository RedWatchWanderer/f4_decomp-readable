// Functions of bsshader/BSShaderPropertyLightData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x1428b0b80
namespace ns_Umbra_QueryState_ctor_caller {
namespace Umbra_QueryState_ctor {
struct BufferContext {
    BufferContext(void* data, uint64_t size, void* context);
};
}

void* Umbra_QueryState_ctor_caller(void* basePtr, uint64_t size, uint64_t unused, void* context)
{
    uintptr_t base = (uintptr_t)basePtr;
    uintptr_t aligned = base ? (base + 7) & ~(uintptr_t)7 : 0;
    uintptr_t dataEnd = (aligned + 0xef) & ~(uintptr_t)0xf;
    uint64_t remaining = base - dataEnd + size;
    return new ((void*)aligned) Umbra_QueryState_ctor::BufferContext((void*)dataEnd, remaining, context);
}
}   // namespace ns_Umbra_QueryState_ctor_caller

// @f4 0x1428b9750
namespace ns_BSShaderPropertyLightData_IsAttachedToLight {
struct PointerList {
    uint64_t unk00;
    uint64_t unk08;
    void** items;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t size;
};

bool BSShaderPropertyLightData_IsAttachedToLight(PointerList* list, void* value, int unused, int* outIndex)
{
    uint32_t count = list->size;
    uint32_t index = ~0u;
    for (uint32_t i = 0; i < count && index == ~0u; ++i) {
        if (list->items[i] == value)
            index = i;
    }
    *outIndex = index;
    return index != ~0u;
}
}   // namespace ns_BSShaderPropertyLightData_IsAttachedToLight

// @f4 0x1428b97b0
namespace ns_BSShaderPropertyLightData_AreLightsSorted {
class Track;
float BSLight_GetLuminanceToBound(Track* track, void* time);

extern float real_c47a0000;

struct TrackSet {
    uint32_t count;
    uint32_t unk04;
    uint64_t unk08;
    Track** tracks;
    uint64_t unk18;
    uint32_t limit;
};

// True when the last two present tracks decrease at time (or when fewer than two are present).
bool BSShaderPropertyLightData_AreLightsSorted(TrackSet* set, void* time) {
    uint32_t count = set->limit < set->count ? set->limit : set->count;
    float previous = real_c47a0000;
    bool decreasing = true;
    for (uint32_t i = 0; i < count; ++i) {
        Track* track = set->tracks[i];
        if (track) {
            float value = BSLight_GetLuminanceToBound(track, time);
            decreasing = previous > value;
            previous = value;
        }
    }
    return decreasing;
}
}   // namespace ns_BSShaderPropertyLightData_AreLightsSorted

// @f4 0x1428b9840
namespace ns_BSShaderPropertyLightData_RemoveFromLights {
struct Arr {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    __forceinline void** first() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data);
    }
    __forceinline void** last() const {
        if (!base.size)
            return 0;
        return static_cast<void**>(heap.data) + base.size;
    }
};

struct Target {
    int32_t cursor;
    int32_t unk04;
    int64_t unk08;
    Arr arr;
};

void BSLight_RemoveFadeNode(void* item, void* arg);

void BSShaderPropertyLightData_RemoveFromLights(Target* self, void* arg)
{
    if (!arg)
        return;

    void** items = self->arr.first();
    void** end = self->arr.last();

    for (void** it = items; it != end; ++it) {
        BSLight_RemoveFadeNode(*it, arg);
        self->cursor = -1;
    }

    if (self->arr.heap.data)
        self->arr.base.size = 0;
}
}   // namespace ns_BSShaderPropertyLightData_RemoveFromLights

// @f4 0x1428b98e0
namespace ns_BSShaderPropertyLightData_GetTotaledLuminanceAtPoint {
extern "C" float BSLight_GetLuminanceAtPoint(void* a, void* b, void* c);

struct Cls {
    uint8_t unk00[0x10];
    void** data;
    uint8_t unk18[8];
    uint32_t count;
};

extern "C" float BSShaderPropertyLightData_GetTotaledLuminanceAtPoint(Cls* self, void* b, void* c, uint32_t start)
{
    float sum = 0.0f;
    for (uint32_t i = start; i < self->count; ++i) {
        void** data = self->data;
        sum += BSLight_GetLuminanceAtPoint(data[i], b, c);
    }
    return sum;
}
}   // namespace ns_BSShaderPropertyLightData_GetTotaledLuminanceAtPoint

// @f4 0x1428b9960
namespace ns_BSShaderPropertyLightData_AttachLight {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) throw() : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() throw() { etMemContextS = previous; }
};

class BSLight;
class NiBound;

extern void BSTArray_BSLight_BSTArrayHeapAllocator_Remove(void *self, unsigned int aiIndex, unsigned int aiHowMany) throw();
extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase *self, void *arFunctor, void *apBuffer, unsigned int auiAllocSize,
                          unsigned int auiIndex, unsigned int auiElemSize) throw();

extern unsigned int BSShaderManager_St_uiFrameCount;

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned index) throw() { return static_cast<T *>(data)[index]; }
  unsigned Find(const T &value) throw() {
    unsigned idx = unsigned(-1);
    for (unsigned i = 0; i < size && idx == unsigned(-1); ++i)
      if (static_cast<T *>(data)[i] == value)
        idx = i;
    return idx;
  }
  void Remove(unsigned index, unsigned count) throw() { BSTArray_BSLight_BSTArrayHeapAllocator_Remove(this, index, count); }
  void Insert(unsigned index, const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (BSTArrayBase_InsertUninitialized(this, &functor, data, uiCapacity, index, sizeof(T)))
      new (static_cast<T *>(data) + index) T(value);
  }
  unsigned Add(const T &value) throw() {
    uint32_t uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, uiCapacity, sizeof(T));
    if (index != unsigned(-1))
      new (static_cast<T *>(data) + index) T(value);
    return index;
  }
};

class BSShaderPropertyLightData {
public:
  unsigned int uiLightListFence;
  unsigned int uiShadowAccumFlags;
  unsigned int uiLightListChanged;
  BSTArray<BSLight *> lLightList;

  void AttachLight(BSLight *apSSLight, NiBound *apObjBound);
};

// src: PC_PDB_2019 0x1428b9960
void BSShaderPropertyLightData::AttachLight(BSLight *apSSLight, NiBound *apObjBound) {
  MemoryContextScope context(0x1c);
  if (uiLightListFence != unsigned(-1)) {
    unsigned idx = lLightList.Find(apSSLight);
    if (idx != unsigned(-1)) {
      BSLight *pLight = lLightList[idx];
      lLightList.Remove(idx, 1);
      lLightList.Insert(uiLightListFence, pLight);
    } else {
      lLightList.Insert(uiLightListFence, apSSLight);
      uiLightListChanged = BSShaderManager_St_uiFrameCount;
    }
    ++uiLightListFence;
  } else if (lLightList.Find(apSSLight) == unsigned(-1)) {
    lLightList.Add(apSSLight);
    uiLightListChanged = BSShaderManager_St_uiFrameCount;
  }
}
}   // namespace ns_BSShaderPropertyLightData_AttachLight

// @f4 0x1428b9b50
namespace ns_BSShaderPropertyLightData_RemoveLight {
extern int BSShaderManager_St_uiFrameCount;

class Item;

// A BSTArray<Item*> that can remove an element by value.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight(Item* const& item);
};

struct Stand {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    ItemArray items;

    void BSShaderPropertyLightData_RemoveLight(Item* item);
};

// When the id is unset, drops the item from the array and resets the field at +0x08.
void Stand::BSShaderPropertyLightData_RemoveLight(Item* item)
{
    if (unk00 == -1) {
        items.RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight(item);
        unk08 = BSShaderManager_St_uiFrameCount;
    }
}
}   // namespace ns_BSShaderPropertyLightData_RemoveLight

// @f4 0x1428b9b90
namespace ns_BSShaderPropertyLightData_GetNumberofLights {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int unk20;
};

int BSShaderPropertyLightData_GetNumberofLights(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BSShaderPropertyLightData_GetNumberofLights

// @f4 0x1428b9ba0
namespace ns_BSShaderPropertyLightData_GetNumberofActiveLights {
struct Owner {
    char pad00[0x108];
    uint8_t flags;  // 108
};
struct Entry {
    char pad00[0x18];
    uint32_t kind;          // 18
    char pad1c[0x9c];
    Owner* owner; // B8
};
struct List {
    char pad00[0x10];
    Entry** entries;  // 10
    char pad18[8];
    uint32_t count;             // 20
};

// The number of entries that are set, not of kind 0xff, and whose owner lacks flag bit 0.
uint32_t BSShaderPropertyLightData_GetNumberofActiveLights(List* list)
{
    uint32_t count = list->count;
    uint32_t result = 0;
    if (count) {
        Entry** entry = list->entries;
        size_t n = count;
        do {
            Entry* e = *entry;
            if (e && e->kind != 0xFF && !(e->owner->flags & 1)) {
                ++result;
            }
            ++entry;
        } while (--n);
    }
    return result;
}
}   // namespace ns_BSShaderPropertyLightData_GetNumberofActiveLights

// @f4 0x1428b9bf0
namespace ns_BSShaderPropertyLightData_GetNumberofShadowLights {
int BSShaderPropertyLightData_GetNumberofShadowLights()
{
    return 0;
}
}   // namespace ns_BSShaderPropertyLightData_GetNumberofShadowLights

// @f4 0x1428b9c00
namespace ns_BSShaderPropertyLightData_FenceAllLights {
struct Obj {
    int m_value;
};

void BSShaderPropertyLightData_FenceAllLights(Obj* self) { self->m_value = 0; }
}   // namespace ns_BSShaderPropertyLightData_FenceAllLights

// @f4 0x1428b9c10
namespace ns_BSShaderPropertyLightData_RemoveFencedLights {
// src: reasoned name unknown; kept as the placeholder.
// Runs and removes the queued items from the back down to the cursor, then clears the cursor.

extern uint32_t BSShaderManager_St_uiFrameCount;   // the current time

struct Item;
void BSLight_RemoveFadeNode(Item* item, void* context);

// A BSTArray of item pointers.
struct ItemArray
{
    void RemoveAt(uint32_t index)
    {
        if (base.size == 1)
        {
            if (allocator.data)
                base.size = 0;
        }
        else
        {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(Item*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Queue
{
    uint32_t cursor;
    uint32_t unk04;
    uint32_t time;
    uint32_t unk0c;
    ItemArray items;

    void BSShaderPropertyLightData_RemoveFencedLights(void* context);
};

void Queue::BSShaderPropertyLightData_RemoveFencedLights(void* context)
{
    if (cursor != 0xffffffff)
        time = BSShaderManager_St_uiFrameCount;
    uint32_t i = items.base.size - 1;
    if (items.base.size)
    {
        do
        {
            if (i < cursor || i == 0xffffffff)
                break;
            BSLight_RemoveFadeNode(((Item**)items.allocator.data)[i], context);
            items.RemoveAt(i);
            --i;
        } while (items.base.size > 0);
    }
    cursor = 0xffffffff;
}
}   // namespace ns_BSShaderPropertyLightData_RemoveFencedLights

// @f4 0x1428b9cf0
namespace ns_BSShaderPropertyLightData_CreateActiveLightList {
struct NiLight
{
	uint8_t unk000[0x108];
	uint8_t ucFlags;  // 108
};

class BSLight
{
public:
	uint8_t unk00[0xB8];
	NiLight* pLight;  // B8
};

class ShadowSceneNode
{
public:
	uint8_t unk000[0x1F8];
	BSLight* pSunLight;        // 1F8
	uint64_t unk200;           // 200
	BSLight* pShadowDirLight;  // 208
};

class BSShaderPropertyLightData
{
public:
	unsigned CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir);

	uint8_t unk00[0x10];
	BSLight** pLights;     // 10
	uint64_t unk18;        // 18
	unsigned uiNumLights;  // 20
};

// src: PC_PDB_2019 0x1428b9cf0
unsigned BSShaderPropertyLightData::CreateActiveLightList(BSLight** const apLights, unsigned auiLightArraySize, ShadowSceneNode* apSSN, bool abShadowDir)
{
	apLights[0] = !abShadowDir ? apSSN->pSunLight : apSSN->pShadowDirLight;
	unsigned uiCount = 1;
	for (unsigned i = 0; i < uiNumLights && uiCount < auiLightArraySize; ++i) {
		BSLight* pLight = pLights[i];
		if (!pLight || !(pLight->pLight->ucFlags & 1))
			apLights[uiCount++] = pLight;
	}
	return uiCount;
}
}   // namespace ns_BSShaderPropertyLightData_CreateActiveLightList

// @f4 0x1428b9d80
namespace ns_BSShaderPropertyLightData_lambda_2ce9f3be_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

void BSResource_Streamer_RescheduleEntry_NiTexture(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSShaderPropertyLightData_lambda_2ce9f3be_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiTexture((char*)BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSShaderPropertyLightData_lambda_2ce9f3be_operator_call

// @f4 0x1428b9e10
namespace ns_BSShaderPropertyLightData_lambda_c06ad7b4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool BSShaderPropertyLightData_lambda_c06ad7b4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_BSShaderPropertyLightData_lambda_c06ad7b4_operator_call

// @f4 0x1428b9e30
namespace ns_BSShaderPropertyLightData_lambda_c06ad7b4_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool BSShaderPropertyLightData_lambda_c06ad7b4_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_BSShaderPropertyLightData_lambda_c06ad7b4_helper_func_cdecl

// @f4 0x1428b9e60
namespace ns_RemoveFirstEqual_BSLight {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BSLight(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BSLight

// @f4 0x1428b9f00
namespace ns_RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BSLight_BSTArrayHeapAllocator_BSLight

// @f4 0x1428b9fb0
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Insert {
struct BSTArray_BSLight_BSTArrayHeapAllocator_Insert_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts an 8-byte value at the given index of the heap-allocated array; returns whether room was made.
bool BSTArray_BSLight_BSTArrayHeapAllocator_Insert(BSTArray_BSLight_BSTArrayHeapAllocator_Insert_Array* array, uint32_t index, const uint64_t* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, 8);
    if (inserted) {
        uint64_t* slot = (uint64_t*)array->allocator.data + index;
        if (slot) {
            *slot = *value;
        }
    }
    return inserted;
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Insert

// @f4 0x1428ba020
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x142b4f930
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData {
void atexit_atonexit(void* object);
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData;

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData

// @f4 0x142c0b710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderPropertyLightData
