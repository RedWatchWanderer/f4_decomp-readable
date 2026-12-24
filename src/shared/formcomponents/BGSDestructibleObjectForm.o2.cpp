// Functions of shared/formcomponents/BGSDestructibleObjectForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include <string.h>
#include <cstring>
#include <xmmintrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x14013e040
namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor {
struct Guard{CRITICAL_SECTION* section;Guard* BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor(CRITICAL_SECTION*);};Guard* Guard::BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor(CRITICAL_SECTION* value){section=value;EnterCriticalSection(section);return this;}
}   // namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_ctor

// @f4 0x14013e070
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_ctor

// @f4 0x14013e0c0
namespace ns_NiTMap_ctor_BGSDestructibleObjectForm {
class TESObjectREFR;
template <uint32_t IndexBits, uint32_t AgeBits> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;

void NiTMapBase_RemoveAll_BGSDestructibleObjectForm(void* map);
void* NiMalloc_u_int64(uint32_t size);
void NiFree_void(void* buckets);

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    NiTMapBase(uint32_t capacity)
    {
        bucketCount = capacity;
        itemCount = 0;
        buckets = static_cast<NiTMapItem<Key, Value>**>(NiMalloc_u_int64(capacity * 8));
        memset(buckets, 0, static_cast<size_t>(bucketCount) * 8);
    }

    virtual ~NiTMapBase()
    {
        NiTMapBase_RemoveAll_BGSDestructibleObjectForm(this);
        NiFree_void(buckets);
    }

protected:
    uint32_t bucketCount;
    NiTMapItem<Key, Value>** buckets;
    uint32_t itemCount;
};

template <class Key, class Value>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value>
{
public:
    NiTMap(uint32_t capacity) : NiTMapBase<DFALL<NiTMapItem<Key, Value> >, Key, Value>(capacity) {}

    NiTMap* NiTMap_ctor(uint32_t capacity)
    {
        this->NiTMap::NiTMap(capacity);
        return this;
    }
};

template class NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, uint32_t>;
}   // namespace ns_NiTMap_ctor_BGSDestructibleObjectForm

// @f4 0x14013e120
namespace ns_NiTMapBase_ctor_BGSDestructibleObjectForm {
struct HandleMapEntry;

struct HandleMap
{
    const void* const* dispatch;
    uint32_t bucketCount;
    HandleMapEntry** buckets;
    uint32_t itemCount;
};

extern const void* const NiTMapBase_vftable_2[];
void* NiMalloc_u_int64(uint32_t bytes);

HandleMap* NiTMapBase_ctor_BGSDestructibleObjectForm(HandleMap* map, uint32_t bucketCount)
{
    map->dispatch = NiTMapBase_vftable_2;
    map->bucketCount = bucketCount;
    map->itemCount = 0;
    map->buckets = static_cast<HandleMapEntry**>(
        NiMalloc_u_int64(bucketCount * static_cast<uint32_t>(sizeof(*map->buckets))));
    std::memset(map->buckets, 0, static_cast<size_t>(map->bucketCount) * sizeof(*map->buckets));
    return map;
}
}   // namespace ns_NiTMapBase_ctor_BGSDestructibleObjectForm

// @f4 0x14013e190
namespace ns_BSCriticalSection_ctor {
struct Section:CRITICAL_SECTION{Section* BSCriticalSection_ctor();};Section* Section::BSCriticalSection_ctor(){InitializeCriticalSection(this);return this;}
}   // namespace ns_BSCriticalSection_ctor

// @f4 0x14013e1b0
namespace ns_DestructibleObjectStage_ctor {
struct CachedStringStorage {
  const char *entry;
};
extern void BSFixedString_ctor_void(CachedStringStorage *string);

struct CachedEntryState {
  CachedEntryState();
  bool selected;
  bool loaded;
  bool enabled;
  uint32_t flags;
  void *first;
  void *second;
  uint32_t count;
  void *owner;
  CachedStringStorage name;
};

// src: reasoned initialization of entry state and a cached default string.
CachedEntryState::CachedEntryState()
    : selected(false), loaded(false), enabled(false), flags(0), first(0), second(0), count(0), owner(0) {
  BSFixedString_ctor_void(&name);
}
}   // namespace ns_DestructibleObjectStage_ctor

// @f4 0x14013e220
namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_dtor {
struct LockOwner
{
    CRITICAL_SECTION* criticalSection;
};

void BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_dtor(LockOwner* owner)
{
    CRITICAL_SECTION* criticalSection = owner->criticalSection;
    if (criticalSection != NULL)
        LeaveCriticalSection(criticalSection);
}
}   // namespace ns_BSAutoLock_BSCriticalSection_BSAutoLockDefaultPolicy_dtor

// @f4 0x14013e240
namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_dtor {
// Does nothing (an empty override or callback).
void BSAutoLockDefaultPolicy_BSCriticalSection_dtor()
{
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_dtor

// @f4 0x14013e250
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_dtor {
struct NiNode;  // NiNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiNodePtrArray::BSTArray_NiNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_dtor

// @f4 0x14013e2a0
namespace ns_NiTMap_dtor_BGSDestructibleObjectForm {
// NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const NiTMap_vftable[];
extern const void* const NiTMapBase_vftable_2[];
// RemoveAll of this map type
void NiTMapBase_RemoveAll_BGSDestructibleObjectForm(NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint* map);
// NiFree
void NiFree_void(void* memory);

// src: RTTI: destructor of NiTMap<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, unsigned int> (NiTMapBase destructor inlined)
void DestroyNiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint(NiTMap_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_unsignedint* map)
{
    map->vtable = NiTMap_vftable;
    NiTMapBase_RemoveAll_BGSDestructibleObjectForm(map);
    map->vtable = NiTMapBase_vftable_2;
    NiTMapBase_RemoveAll_BGSDestructibleObjectForm(map);
    NiFree_void(map->m_ppkHashTable);
}
}   // namespace ns_NiTMap_dtor_BGSDestructibleObjectForm

// @f4 0x14013e2e0
namespace ns_NiTMapBase_dtor_BGSDestructibleObjectForm {
extern "C" {
    void* NiTMapBase_vftable_2[];
    void NiTMapBase_RemoveAll_BGSDestructibleObjectForm(void* self);
    void NiFree_void(void* ptr);
}

struct NiTMapBase {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void NiTMapBase_dtor_BGSDestructibleObjectForm(NiTMapBase* self)
{
    self->vtable = NiTMapBase_vftable_2;
    NiTMapBase_RemoveAll_BGSDestructibleObjectForm(self);
    NiFree_void(self->unk10);
}
}   // namespace ns_NiTMapBase_dtor_BGSDestructibleObjectForm

// @f4 0x14013e310
namespace ns_BSCriticalSection_dtor {
extern void (*imp_DeleteCriticalSection)(void);

void BSCriticalSection_dtor(void)
{
    imp_DeleteCriticalSection();
    return;
}
}   // namespace ns_BSCriticalSection_dtor

// @f4 0x14013e320
namespace ns_BGSObjectInstanceT_TESObjectWEAP_operator_assign {
void BGSObjectInstance_operator_assign(void* apThis);

void* BGSObjectInstanceT_TESObjectWEAP_operator_assign(void* apThis)
{
	BGSObjectInstance_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_operator_assign

// @f4 0x14013e380
namespace ns_NiMatrix3_operator_mul_NiMatrix3 {
struct NiPoint4 {
    NiPoint4() {}
    __m128 Packed() const { return _mm_load_ps(&x); }
    NiPoint4& operator=(const NiPoint4& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        w = arOther.w;
        return *this;
    }

    float x;   // 0x0
    float y;   // 0x4
    float z;   // 0x8
    float w;   // 0xc
};

class __declspec(align(16)) NiMatrix3 {
public:
    NiMatrix3() {}
    NiMatrix3(const __m128& arRow0, const __m128& arRow1, const __m128& arRow2)
    {
        _mm_store_ps(&m_pEntry[0].x, arRow0);
        _mm_store_ps(&m_pEntry[1].x, arRow1);
        _mm_store_ps(&m_pEntry[2].x, arRow2);
    }

    NiMatrix3 operator*(const NiMatrix3& mat) const;

    NiPoint4 m_pEntry[3];   // 0x0
};

// src: PC_PDB_2019 0x14013e380
NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const
{
    __m128 row0 = mat.m_pEntry[0].Packed();
    __m128 axis0 = m_pEntry[0].Packed();
    __m128 axis1 = m_pEntry[1].Packed();
    __m128 axis2 = m_pEntry[2].Packed();
    __m128 row1 = mat.m_pEntry[1].Packed();
    __m128 out0 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row0, row0, 0xaa), axis2));
    __m128 row2 = mat.m_pEntry[2].Packed();
    __m128 out1 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row1, row1, 0xaa), axis2));
    __m128 out2 = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x55), axis1), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0x00), axis0)), _mm_mul_ps(_mm_shuffle_ps(row2, row2, 0xaa), axis2));
    return NiMatrix3(out0, out1, out2);
}
}   // namespace ns_NiMatrix3_operator_mul_NiMatrix3

// @f4 0x14013e430
namespace ns_NiTMap_scalar_deleting_dtor_BGSDestructibleObjectForm {
void NiTMapBase_RemoveAll_BGSDestructibleObjectForm(void* map);
void NiFree_void(void* storage);
extern const void* const NiTMap_vftable[];
extern const void* const NiTMapBase_vftable_2[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI NiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UnsignedInt; REASONED destroys the object and conditionally releases its storage.
void* DeleteNiTMapBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UnsignedInt(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiTMap_vftable;
    NiTMapBase_RemoveAll_BGSDestructibleObjectForm(object);
    *static_cast<const void* const**>(object) = NiTMapBase_vftable_2;
    NiTMapBase_RemoveAll_BGSDestructibleObjectForm(object);
    NiFree_void(*reinterpret_cast<void**>(static_cast<unsigned char*>(object) + 0x10));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTMap_scalar_deleting_dtor_BGSDestructibleObjectForm

// @f4 0x14013e4b0
namespace ns_NiTMapBase_scalar_deleting_dtor_BGSDestructibleObjectForm {
class TESObjectREFR;
template <uint32_t IndexBits, uint32_t AgeBits> class BSUntypedPointerHandle;
template <class Object, class Handle> class BSPointerHandle;
template <class Key, class Value> class NiTMapItem;
template <class Item> class DFALL;

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiTMapBase_RemoveAll_BGSDestructibleObjectForm(void* map);
void NiFree_void(void* buckets);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Allocator, class Key, class Value>
class NiTMapBase
{
public:
    virtual ~NiTMapBase()
    {
        NiTMapBase_RemoveAll_BGSDestructibleObjectForm(this);
        NiFree_void(buckets);
    }

private:
    uint32_t bucketCount;
    uint32_t itemCount;
    NiTMapItem<Key, Value>** buckets;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;
typedef NiTMapItem<ReferenceHandle, uint32_t> ReferenceMapItem;
typedef NiTMapBase<DFALL<ReferenceMapItem>, ReferenceHandle, uint32_t> ReferenceMap;

ReferenceMap* NiTMapBase_scalar_deleting_dtor_BGSDestructibleObjectForm(ReferenceMap* map, uint32_t flags)
{
    map->ReferenceMap::~ReferenceMap();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, map, false);
    }
    return map;
}
}   // namespace ns_NiTMapBase_scalar_deleting_dtor_BGSDestructibleObjectForm

// @f4 0x14013e520
namespace ns_BGSDestructibleObjectForm_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char BGSDestructibleObjectForm_vftable[];
    extern char BaseFormComponent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void BGSDestructibleObjectForm_ClearDataComponent(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct BGSDestructibleObjectForm_scalar_deleting_dtor {
    void* vptr;

    BGSDestructibleObjectForm_scalar_deleting_dtor(int flag);
};

BGSDestructibleObjectForm_scalar_deleting_dtor::BGSDestructibleObjectForm_scalar_deleting_dtor(int flag)
{
    vptr = BGSDestructibleObjectForm_vftable;
    BGSDestructibleObjectForm_ClearDataComponent(this);
    vptr = BaseFormComponent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_scalar_deleting_dtor

// @f4 0x14013e590
namespace ns_DestructibleObjectData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void DestructibleObjectData_dtor(void* object);

void* DestructibleObjectData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    DestructibleObjectData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_DestructibleObjectData_scalar_deleting_dtor

// @f4 0x14013e5f0
namespace ns_DestructibleObjectStage_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* DestructibleObjectStage_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
    }
    BSFixedString_dtor(&apArg1->m28);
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
}   // namespace ns_DestructibleObjectStage_scalar_deleting_dtor

// @f4 0x14013e6a0
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add(NiNode* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t NiNodePtrArray::BSTArray_NiNode_BSTArrayHeapAllocator_Add(NiNode* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(NiNode*));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiNode**>(data)[index]) NiNode*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add

// @f4 0x14013e700
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiNode*));
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14013e740
namespace ns_BSTArray_AddUninitialized_BGSDestructibleObjectForm {
struct BSTTupleBGSExplosionFloat;  // BSTTuple<BGSExplosion*,float>
class ScrapHeap;

// BSTArray<BSTTuple<BGSExplosion*,float>, BSScrapArrayAllocator>
struct BSTTupleBGSExplosionFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBGSExplosionFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<BGSExplosion*,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSDestructibleObjectForm

// @f4 0x14013e780
namespace ns_DFALL_Allocate_BGSDestructibleObjectForm {
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* DFALL_Allocate(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}
}   // namespace ns_DFALL_Allocate_BGSDestructibleObjectForm

// @f4 0x14013e7d0
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Clear {
struct NiNode;  // NiNode

// BSTArray<NiNode*, BSTArrayHeapAllocator>
struct NiNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NiNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Clear

// @f4 0x14013e800
namespace ns_NiTMapBase_ClearValue_BGSDestructibleObjectForm {
// Does nothing (an empty override or callback).
void NiTMapBase_ClearValue_BGSDestructibleObjectForm()
{
}
}   // namespace ns_NiTMapBase_ClearValue_BGSDestructibleObjectForm

// @f4 0x14013e810
namespace ns_BGSDestructibleObjectForm_CreateData {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Child
{
    Child() throw() : a(0), b(0), c(0), d(0), e(0), f(0) {}

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }

    uint32_t a;         // 0x00
    uint16_t b;         // 0x04
    void* c;            // 0x08
    void* d;            // 0x10
    uint32_t e;         // 0x18
    void* f;            // 0x20
};

class Owner
{
public:
    void BGSDestructibleObjectForm_CreateData();

    char pad00[8];
    Child* child;     // 0x08
};

void Owner::BGSDestructibleObjectForm_CreateData()
{
    if (!child)
        child = new Child();
}
}   // namespace ns_BGSDestructibleObjectForm_CreateData

// @f4 0x14013e890
namespace ns_DFALL_Deallocate_BGSDestructibleObjectForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void DFALL_Deallocate_BGSDestructibleObjectForm(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_DFALL_Deallocate_BGSDestructibleObjectForm

// @f4 0x14013e8d0
namespace ns_NiTMap_DeleteItem_BGSDestructibleObjectForm {
struct MemoryManager;
struct AllocationOwner;

struct AllocationBlock
{
    void* data;
    uint32_t capacity;
    uint32_t count;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

void NiTMap_DeleteItem_BGSDestructibleObjectForm(AllocationOwner*, AllocationBlock* block)
{
    block->count = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_NiTMap_DeleteItem_BGSDestructibleObjectForm

// @f4 0x14013e960
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_GetAt {
// BSTArray_NiNode_BSTArrayHeapAllocator_GetAt: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object {
    uint64_t* data;  // 00

    uint64_t* BSTArray_NiNode_BSTArrayHeapAllocator_GetAt(uint32_t a_index);
};

uint64_t* Object::BSTArray_NiNode_BSTArrayHeapAllocator_GetAt(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_GetAt

// @f4 0x14013e970
namespace ns_BSTHashMapBase_GetAt_BSFixedString_NiControllerSequence {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence(void*);

void BSTHashMapBase_GetAt_BSFixedString_NiControllerSequence(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_NiControllerSequence

// @f4 0x14013e980
namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm_2

// @f4 0x14013e9e0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_NiControllerSequence

// @f4 0x14013eb60
namespace ns_NiTMapBase_GetNext_BGSDestructibleObjectForm {
// Reference: saved FNV bscriticalsection_console.inl iterator-advance body; misleading lock names not adopted. Target hash callback takes a temporary key reference.
struct Node {Node* next;unsigned key,value;unsigned GetKey()const{return key;}};
struct Map {virtual void slot0();virtual unsigned Hash(const unsigned&);unsigned bucketCount,fieldc;Node** buckets;void NiTMapBase_GetNext_BGSDestructibleObjectForm(Node**,unsigned*,unsigned*);};
void Map::NiTMapBase_GetNext_BGSDestructibleObjectForm(Node** entry,unsigned* key,unsigned* value){unsigned index;Node* current=*entry;*key=current->GetKey();*value=current->value;if(current->next){*entry=current->next;}else{index=Hash(current->GetKey());++index;for(;index<bucketCount;++index){current=buckets[index];if(current){*entry=current;return;}}*entry=0;}}
}   // namespace ns_NiTMapBase_GetNext_BGSDestructibleObjectForm

// @f4 0x14013ec10
namespace ns_NiControllerManager_GetSequenceByName {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x78];
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& key)
{
    void* value = 0;
    Entry* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_NiControllerManager_GetSequenceByName

// @f4 0x14013ed10
namespace ns_NiTMapBase_IsKeysEqual_BGSDestructibleObjectForm {
struct Self {
    int value;
};

// src: reasoned — compare the dwords behind the two pointer arguments
bool NiTMapBase_IsKeysEqual_BGSDestructibleObjectForm(void* self, Self* a, Self* b)
{
    return a->value == b->value;
}
}   // namespace ns_NiTMapBase_IsKeysEqual_BGSDestructibleObjectForm

// @f4 0x14013ed20
namespace ns_NiTMapBase_KeyToHashIndex_BGSDestructibleObjectForm {
struct HashTable {
    uint64_t unk00;
    uint32_t capacity;
};

// NiTMapBase_KeyToHashIndex_BGSDestructibleObjectForm: maps the key behind a pointer to a bucket index.  src: reasoned name (placeholder kept)
uint32_t NiTMapBase_KeyToHashIndex_BGSDestructibleObjectForm(HashTable* table, const uint32_t* key)
{
    return (uint32_t)((uint64_t)*key % table->capacity);
}
}   // namespace ns_NiTMapBase_KeyToHashIndex_BGSDestructibleObjectForm

// @f4 0x14013ed30
namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_Lock {
extern void (*imp_EnterCriticalSection)(void);

void BSAutoLockDefaultPolicy_BSCriticalSection_Lock(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace ns_BSAutoLockDefaultPolicy_BSCriticalSection_Lock

// @f4 0x14013ed40
namespace ns_BSCriticalSection_Lock {
extern void (*imp_EnterCriticalSection)(void);

void BSCriticalSection_Lock(void)
{
    imp_EnterCriticalSection();
    return;
}
}   // namespace ns_BSCriticalSection_Lock

// @f4 0x14013ed50
namespace ns_NiTMap_NewItem_BGSDestructibleObjectForm {
extern "C" void MemoryManager_UpdateInitState(void* self, void* a);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t alignment, uint32_t flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* NiTMap_NewItem(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    uint32_t r9 = 0;
    uint32_t r8 = 0;
    uint32_t size = r9 + 0x10;
    void* result = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, r8, 0);

    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(result) + 8) = 0;
        return result;
    }
    return nullptr;
}
}   // namespace ns_NiTMap_NewItem_BGSDestructibleObjectForm

// @f4 0x14013ee70
namespace ns_NiTMapBase_RemoveAll_BGSDestructibleObjectForm {
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* next;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10(MapEntry*);
    virtual void vf14();
    virtual void vf18(MapEntry*);

    unsigned int unk04;
    MapEntry** unk08;
    int unk0C;

    void __thiscall RemoveAll();
};
void __thiscall PointerMap::RemoveAll()
{
    unsigned int index;

    for (index = 0; index < this->unk04; ++index)
    {
        while (this->unk08[index] != 0)
        {
            MapEntry* item = this->unk08[index];
            this->unk08[index] = this->unk08[index]->next;
            this->vf10(item);
            this->vf18(item);
        }
    }

    this->unk0C = 0;
}
}   // namespace ns_NiTMapBase_RemoveAll_BGSDestructibleObjectForm

// @f4 0x14013ef20
namespace ns_NiTMapBase_RemoveAt_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
struct MapKey{unsigned value;MapKey(const MapKey& k):value(k.value){}};
struct RMapItem
{
    RMapItem* m_pkNext;
    MapKey m_key;
};

class RMapBase
{
  public:
    virtual void v00();
    virtual unsigned int KeyToHashIndex(MapKey key);
    virtual bool IsKeysEqual(MapKey key1, MapKey key2);
    virtual void v0C();
    virtual void ClearValue(RMapItem* pkItem);
    virtual void v14();
    virtual void DeleteItem(RMapItem* pkItem);

    unsigned int m_uiHashSize;
    RMapItem** m_ppkHashTable;
    unsigned int m_uiCount;

    bool NiTMapBase_RemoveAt_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(const MapKey& key);
};

bool RMapBase::NiTMapBase_RemoveAt_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(const MapKey& key)

{

    unsigned int uiIndex = KeyToHashIndex(key);

    RMapItem* pkItem = m_ppkHashTable[uiIndex];

    if (pkItem)

    {

        if (IsKeysEqual(key, pkItem->m_key))

        {

            m_ppkHashTable[uiIndex] = pkItem->m_pkNext;

            ClearValue(pkItem);

            DeleteItem(pkItem);

            m_uiCount--;

            return true;

        }

        else

        {

            RMapItem* pkPrev = pkItem;

            RMapItem* pkCurr = pkPrev->m_pkNext;

            while (pkCurr && !IsKeysEqual(key, pkCurr->m_key))

            {

                pkPrev = pkCurr;

                pkCurr = pkCurr->m_pkNext;

            }

            if (pkCurr)

            {

                pkPrev->m_pkNext = pkCurr->m_pkNext;

                ClearValue(pkCurr);

                DeleteItem(pkCurr);

                m_uiCount--;

                return true;

            }

        }

    }

    return false;

}
}   // namespace ns_NiTMapBase_RemoveAt_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5
