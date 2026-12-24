// Functions of bshavok/BSClothExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "NiExtraData.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x141da7920
namespace ns_BSClothExtraData_ScaleSkinBones {
class Entry;
class Target;

extern "C" void BSClothUtils_ScaleSkinBones(Entry* entry, Target* target);

class EntryArray
{
public:
    void BSClothExtraData_ScaleSkinBones(Target* target);

    uint8_t unknown000[0x60];
    Entry** entries;
    uint8_t unknown068[0x8];
    uint32_t count;
};

void EntryArray::BSClothExtraData_ScaleSkinBones(Target* target)
{
    Entry** current = count == 0 ? 0 : entries;
    Entry** end = count == 0 ? 0 : entries + count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        BSClothUtils_ScaleSkinBones(entry, target);
    }
}
}   // namespace ns_BSClothExtraData_ScaleSkinBones

// @f4 0x141da7980
namespace ns_BSClothExtraData_GetTimingData {
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
        const T* ptr;
    public:
        const_iterator(const T* p) : ptr(p) {}
        const T& operator*() const { return *ptr; }
        const_iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const const_iterator& other) const { return ptr != other.ptr; }
    };
    const T* buffer() const { return static_cast<const T*>(this->data); }
    const_iterator begin() const { return size == 0 ? 0 : buffer(); }
    const_iterator end() const { return size ? buffer() + size : 0; }
};

class hclClothData;
class hclClothInstance
{
    unsigned char instanceState[0x1c];
public:
    float timing;
};
class BSClothExtraData : public NiExtraData
{
    BSTArray<hkRefPtr<hclClothData> > ClothDataA;
    struct SkeletonSetStorage { unsigned char storage[0x30]; } SkeletonSet;
    BSTArray<hkRefPtr<hclClothInstance> > ClothInstanceA;
public:
    float GetTimingData() const;
};

extern unsigned int bhkWorld_uiNumClothStepsS;

// src: PC_PDB_2019 0x141da7980
float BSClothExtraData::GetTimingData() const
{
    float total = 0.0f;
    for (const auto& instance : ClothInstanceA)
    {
        const float time = bhkWorld_uiNumClothStepsS * instance->timing;
        total += time > 0.0f ? time : 0.0f;
    }
    return total;
}
}   // namespace ns_BSClothExtraData_GetTimingData

// @f4 0x141da79f0
namespace ns_BSClothExtraData_SetTargetLODLevel {
struct SimClothInstance {
    uint8_t pad00[0x194];
    uint32_t targetLODLevel;
};

struct ClothInstance {
    uint8_t pad00[0x40];
    SimClothInstance** simCloths;
    int32_t simClothCount;
};

struct ClothInstanceArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    struct iterator {
        ClothInstance** ptr;
        iterator(ClothInstance** p) : ptr(p) {}
        ClothInstance*& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
    };

    iterator begin() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data));
    }

    iterator end() const {
        return iterator(base.size == 0 ? 0 : static_cast<ClothInstance**>(allocator.data) + base.size);
    }
};

struct BSClothExtraData {
    uint8_t pad00[0x60];
    ClothInstanceArray instances;
};

void BSClothExtraData_SetTargetLODLevel(BSClothExtraData* extraData, uint32_t targetLODLevel) {
    for (ClothInstance* instance : extraData->instances) {
        if (instance->simClothCount > 0) {
            instance->simCloths[0]->targetLODLevel = targetLODLevel;
        }
    }
}
}   // namespace ns_BSClothExtraData_SetTargetLODLevel

// @f4 0x141da7a40
namespace ns_BSClothExtraData_SetSettleOnTransitionToSim {
template <class Entry>
struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    Entry* Iterator(size_t index, uint32_t length) const
    {
        Entry* iterator = 0;
        if (length)
            iterator = entries + index;
        return iterator;
    }
};

struct BehaviorNode
{
    uint8_t runtimeState[0x1b7];
    bool enabled;
};

struct NodeGroup
{
    uint8_t groupState[0x40];
    BehaviorNode** nodes;
    int32_t nodeCount;
};

struct NodeGraph
{
    uint8_t graphState[0x60];
    EntryArray<NodeGroup*> groups;

    void BSClothExtraData_SetSettleOnTransitionToSim(bool enabled);
};

void NodeGraph::BSClothExtraData_SetSettleOnTransitionToSim(bool enabled)
{
    const uint32_t count = groups.count;
    NodeGroup** current = groups.Iterator(0, count);
    NodeGroup** end = groups.Iterator(count, count);
    while (current != end)
    {
        NodeGroup* group = *current;
        if (group->nodeCount > 0)
            group->nodes[0]->enabled = enabled;
        ++current;
    }
}
}   // namespace ns_BSClothExtraData_SetSettleOnTransitionToSim

// @f4 0x141da7a90
namespace ns_BSClothExtraData_GatherDeformationBones {
struct SceneResource;
struct ResourceCollector;

struct ResourceGroup
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    SceneResource** resources;
    int32_t resourceCount;
};

struct GroupArray
{
    ResourceGroup** entries;
    uint64_t capacity;
    uint32_t count;

    ResourceGroup** IteratorAt(uint32_t index, uint32_t available) const
    {
        ResourceGroup** iterator = 0;
        if (available)
            iterator = entries + index;
        return iterator;
    }
};

struct ResourceGroups
{
    void* dispatch;
    uint64_t stateAt08;
    uint64_t stateAt10;
    uint64_t stateAt18;
    uint64_t stateAt20;
    uint64_t stateAt28;
    uint64_t stateAt30;
    uint64_t stateAt38;
    uint64_t stateAt40;
    uint64_t stateAt48;
    uint64_t stateAt50;
    uint64_t stateAt58;
    GroupArray groups;

    void BSClothExtraData_GatherDeformationBones(ResourceCollector* collector) const;
};

void BSClothUtils_BSTransformSet_GatherDeformationBones(SceneResource* resource, ResourceCollector* collector);

void ResourceGroups::BSClothExtraData_GatherDeformationBones(ResourceCollector* collector) const
{
    const uint32_t count = groups.count;
    ResourceGroup** current = groups.IteratorAt(0, count);
    ResourceGroup** end = groups.IteratorAt(count, count);
    for (; current != end; ++current)
    {
        ResourceGroup* group = *current;
        if (group->resourceCount > 0)
            BSClothUtils_BSTransformSet_GatherDeformationBones(group->resources[0], collector);
    }
}
}   // namespace ns_BSClothExtraData_GatherDeformationBones

// @f4 0x141da7b10
namespace ns_lambda_85e82267_operator_call {
union RefCountWord {
    long raw;
    struct {
        uint32_t count : 16;
        uint32_t flags : 16;
    } bits;
};

// Object with a 16-bit reference count in the low half of its count word.
class SharedResource {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void DeleteThis();

    bool IsCounted() const { return refFlags != 0; }
    void IncRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count + 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
    }
    uint16_t DecRef() {
        long oldValue;
        long newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count - 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
        return static_cast<uint16_t>(newValue);
    }

    union {
        volatile long refWord;
        struct {
            uint16_t refCount;
            uint16_t refFlags;
        };
    };
};

struct ResourceInsertHint {};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, SharedResource* key, uint32_t seed);

struct ResourceSet {
    uint8_t unk00[0x20];
    void* entries;

    bool BSTScatterTableKernel_SetAt_BSClothExtraData(void* tableEntries, uint32_t hash, SharedResource* const& key, SharedResource* const& value,
                       ResourceInsertHint& hint);
    void BSTScatterTableBase_Rehash_BSClothExtraData();
};

struct ResourceOwner {
    uint8_t unk00[0x38];
    ResourceSet resources;
};

struct ResourceRegistrar {
    ResourceOwner* owner;

    int lambda_85e82267_operator_call(SharedResource* resource);
};

// Adds the resource to the owner's set, growing the set until the insert succeeds.
int ResourceRegistrar::lambda_85e82267_operator_call(SharedResource* resource) {
    if (resource && resource->IsCounted())
        resource->IncRef();
    SharedResource* key = resource;
    ResourceSet& set = owner->resources;
    ResourceInsertHint hint;
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, resource, 0);
    uint32_t hash = crc;
    while (!set.BSTScatterTableKernel_SetAt_BSClothExtraData(set.entries, hash, key, key, hint))
        set.BSTScatterTableBase_Rehash_BSClothExtraData();
    if (resource && resource->IsCounted() && resource->DecRef() == 0)
        resource->DeleteThis();
    return 1;
}
}   // namespace ns_lambda_85e82267_operator_call

// @f4 0x141da7ec0
namespace ns_CreateNS_BSClothExtraData_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSClothExtraData_CreateObject();

void CreateNS_BSClothExtraData_Create(void)
{
    BSClothExtraData_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSClothExtraData_Create

// @f4 0x141da7ed0
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add_hclClothData {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();

    void IncRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue + 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
    }

    uint32_t refCount;
};

// A pointer that holds a reference while the object is live.
class RefCountedPointer {
public:
    RefCountedPointer(RefCountedObject* newObject)
    {
        if (newObject && (uint16_t)(newObject->refCount >> 16) != 0) {
            newObject->IncRef();
        }
        object = newObject;
    }

    RefCountedObject* object;
};

struct RefCountedPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

uint32_t BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add_hclClothData(RefCountedPointerArray* array, RefCountedObject* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefCountedPointer));
    if (index != 0xFFFFFFFF) {
        new (static_cast<RefCountedPointer*>(array->data) + index) RefCountedPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_Add_hclClothData

// @f4 0x141da7f60
namespace ns_BSTArray_Add_hclClothInstance {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();

    void IncRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue + 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
    }

    uint32_t refCount;
};

// A pointer that holds a reference while the object is live.
class RefCountedPointer {
public:
    RefCountedPointer(RefCountedObject* newObject)
    {
        if (newObject && (uint16_t)(newObject->refCount >> 16) != 0) {
            newObject->IncRef();
        }
        object = newObject;
    }

    RefCountedObject* object;
};

struct RefCountedPointerArray_141da7f60 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

uint32_t BSTArray_Add_hclClothInstance(RefCountedPointerArray_141da7f60* array, RefCountedObject* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t index = array->AddUninitialized(functor, array->capacity, sizeof(RefCountedPointer));
    if (index != 0xFFFFFFFF) {
        new (static_cast<RefCountedPointer*>(array->data) + index) RefCountedPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_hclClothInstance

// @f4 0x141da7ff0
namespace ns_BSCRC32_CRC_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_u_int

// @f4 0x141da8010
namespace ns_BSCRC32_CRC_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_u_int_BSIntToType_8

// @f4 0x141da8150
namespace ns_BSTSetBase_CopyTo_BSClothExtraData {
// src: PC_PDB_2019 0x141da8150
// BSTSetBase<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::CopyTo<BSTSetTraits<hkRefPtr<hkaSkeleton>,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >

extern "C" {
    void BSTScatterTableKernel_NoOpFunctor_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(const void* a, const void* b);
    void BSTScatterTableBase_ForEachImpl_BSClothExtraData(const void* table, const void* shim);
}

struct HkRefObj {
    void* vptr;
    union {
        struct {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        unsigned int m_sizeAndCount;
    };

    void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = (long)m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange((long*)&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((unsigned short)newVal == 0)
                ((void (**)(const HkRefObj*))vptr)[3](this);
        }
    }
};

struct HkRefPtr {
    HkRefObj* ptr;
    __forceinline HkRefPtr& operator=(HkRefObj* p)
    {
        if (ptr) ptr->removeReference();
        ptr = p;
        return *this;
    }
};

struct Entry {
    HkRefPtr key;
    Entry* next;
};

struct Table {
    unsigned char pad0[4];
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    unsigned char pad1[0x10];
    Entry* entries;
};

struct SetBase {
    unsigned char base[8];
    Table table;
};

struct CopyValues {
    SetBase* dst;
};

struct Shim {
    const CopyValues* inner;
};

// src: PC_PDB_2019 0x141da8150
void CopyTo(const SetBase* this_, SetBase& rhs)
{
    if (this_ == &rhs)
        return;

    Entry* e = rhs.table.entries;
    unsigned int z = 0;
    if (e != (Entry*)z)
    {
        unsigned int count = rhs.table.count;
        if (count != 0)
        {
            do
            {
                --count;
                if (e->next != (Entry*)z)
                {
                    BSTScatterTableKernel_NoOpFunctor_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton(&e->key, &e->key);
                    e->next = (Entry*)z;
                    e->key = (HkRefObj*)z;
                }
                e = e + 1;
            } while (count != 0);
        }
    }
    else
    {
        rhs.table.count = z;
    }

    unsigned int n = rhs.table.count;
    rhs.table.field8 = n;
    rhs.table.fieldC = n;
    CopyValues cv = { &rhs };
    Shim shim = { &cv };
    BSTScatterTableBase_ForEachImpl_BSClothExtraData((const char*)this_ + 8, &shim);
}
}   // namespace ns_BSTSetBase_CopyTo_BSClothExtraData

// @f4 0x141da8230
namespace ns_BSTArray_CopyTo_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator {
class hclClothData : public hkReferencedObject {};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }

    const T* begin() const
    {
        return empty() ? 0 : static_cast<const T*>(data);
    }

    const T* end() const
    {
        return empty() ? 0 : static_cast<const T*>(data) + size;
    }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(data)[index];
    }

    bool SetAllocSize(uint32_t newCapacity)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::SetAllocSize(functor, capacity, newCapacity, sizeof(T));
    }

    bool SetSize(uint32_t newSize);
    uint32_t Add(const T& item);

    // src: PC_PDB_2019 0x141da8230
    template <class U, class A>
    bool CopyTo(BSTArray<U, A>& arDestArray) const;
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, A>& arDestArray) const
{
    bool result = false;
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (const T& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.SetSize(size);
        result = true;
    } else if (arDestArray.capacity >= size || arDestArray.SetAllocSize(size)) {
        uint32_t index = 0;
        const uint32_t destSize = arDestArray.size;
        for (const T& item : *this) {
            if (index < destSize) {
                arDestArray[index++] = item;
            } else {
                arDestArray.Add(item);
            }
        }
        result = true;
    }
    return result;
}

template bool BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>::CopyTo<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>(
    BSTArray<hkRefPtr<hclClothData>, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace ns_BSTArray_CopyTo_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator

// @f4 0x141da8450
namespace ns_BSTSetBase_ForEach_BSClothExtraData {
void BSTScatterTableBase_ForEachImpl_BSClothExtraData(void* self, void** value);

void BSTSetBase_ForEach_BSClothExtraData(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BSClothExtraData((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_BSClothExtraData

// @f4 0x141da8470
namespace ns_BSTArray_ForEach_lambda_044ceb00 {
struct Item;
struct Context;

uint32_t lambda_044ceb00_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_044ceb00(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_044ceb00_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_044ceb00

// @f4 0x141da84e0
namespace ns_BSTScrapSet_hkRefPtr_hkaSkeleton_ForEach_lambda_85e82267 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode_BSClothExtraData(void* object, void** value);
int lambda_85e82267_operator_call(void* value, void* object);

void BSTScrapSet_hkRefPtr_hkaSkeleton_ForEach_lambda_85e82267(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode_BSClothExtraData(*slot, &value) != 1) {
                        return;
                    }
                }
                if (lambda_85e82267_operator_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode_BSClothExtraData(*slot, &value);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_hkRefPtr_hkaSkeleton_ForEach_lambda_85e82267

// @f4 0x141da8570
namespace ns_BSTSetBase_ForEach_lambda_aad48b3b {
extern "C" uint32_t lambda_aad48b3b_operator_call(void* visitor, uint64_t key);

struct _141da8570_Entry {
    uint64_t key;
    _141da8570_Entry* next;
};

struct _141da8570_Iter {
    _141da8570_Entry* cur;
    _141da8570_Entry* end;

    _141da8570_Iter(_141da8570_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141da8570_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _141da8570_Entry* entries;

    _141da8570_Iter Begin() const {
        return _141da8570_Iter(entries, cap);
    }

    _141da8570_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _141da8570_TraverseEntries(_141da8570_Table* table, void* visitor) {
    _141da8570_Iter it = table->Begin();
    _141da8570_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_aad48b3b_operator_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_aad48b3b

// @f4 0x141da8620
namespace ns_BSTScatterTableBase_ForEachImpl_BSClothExtraData {
extern "C" {
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(void* outHash, uint64_t key, int seed);
    bool BSTScatterTableKernel_SetAt_BSClothExtraData(void* tbl, void* entries, uint32_t hash, const uint64_t* keyPtr, const uint64_t* valPtr, void* outCreated);
    void BSTScatterTableBase_Rehash_BSClothExtraData(void* tbl);
}

struct Entry {
    uint64_t key;
    Entry* next;
};

struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;

    void InsertOrGrow(const uint64_t& k) {
        uint32_t h;
        bool created;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, k, 0);
        uint32_t hh = h;
        if (!BSTScatterTableKernel_SetAt_BSClothExtraData(this, entries, hh, &k, &k, &created)) {
            do {
                BSTScatterTableBase_Rehash_BSClothExtraData(this);
            } while (!BSTScatterTableKernel_SetAt_BSClothExtraData(this, entries, hh, &k, &k, &created));
        }
    }
};

struct Outer {
    uint64_t pad0;
    Table tbl;
};

struct Mid {
    Outer* outer;
};

struct DstWrap {
    Mid* inner;
};

struct SrcTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    Entry* entries;
    void CopyTo(DstWrap* dst);
};

// Copies all occupied 16-byte set entries into the destination wrapper scatter table.
// src: PC_PDB_2019 0x141da8620
void SrcTable::CopyTo(DstWrap* dst) {
    Entry* cur = NULL;
    Entry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        dst->inner->outer->tbl.InsertOrGrow(cur->key);
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSClothExtraData

// @f4 0x141da8740
namespace ns_BSTScatterTableBase_ForEachImpl_BSClothExtraData_2 {
extern "C" uint32_t lambda_aad48b3b_operator_call(void* visitor, uint64_t key);

struct _141da8740_Entry {
    uint64_t key;
    _141da8740_Entry* next;
};

struct _141da8740_Iter {
    _141da8740_Entry* cur;
    _141da8740_Entry* end;

    _141da8740_Iter(_141da8740_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141da8740_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141da8740_Entry* entries;

    _141da8740_Iter Begin() const {
        return _141da8740_Iter(entries, cap);
    }

    _141da8740_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _141da8740_TraverseEntries(_141da8740_Table* table, void** visitorPtr) {
    _141da8740_Iter it = table->Begin();
    _141da8740_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_aad48b3b_operator_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSClothExtraData_2

// @f4 0x141da87e0
namespace ns_BSTBTreePolicy_IterateNode_BSClothExtraData {
int lambda_85e82267_operator_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_BSClothExtraData(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_BSClothExtraData(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_85e82267_operator_call(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_BSClothExtraData(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_BSClothExtraData

// @f4 0x141da8870
namespace ns_BSTScatterTableBase_KillTable_void_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_bool {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct HkObj
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

static inline void HkRemoveReference(void* p)
{
    HkObj* o = (HkObj*)p;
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

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_KillTable_void_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_bool(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    ((void (*)(void*, void*))apArg2)(pTable, pTable);
                    (&pTable->m8)[0] = zero;
                    void* value = pTable->m0;
                    if (value != nullptr)
                    {
                        HkRemoveReference(value);
                    }
                    pTable->m0 = zero;
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer[0], &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer[0], block, 0);
            (&apArg1->m4)[0] = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        (&apArg1->m4)[0] = 0;
    }
    int value = apArg1->m4;
    apArg1->m8 = value;
    apArg1->mc = value;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_hkRefPtr_hkaSkeleton_hkRefPtr_hkaSkeleton_bool

// @f4 0x141da8970
namespace ns_BSTScatterTableKernel_SetAt_BSClothExtraData {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (hkaSkeleton: a reference-counted Havok object)
class hkaSkeleton : public hkReferencedObject
{
};

struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// src: PC_PDB_2019 (BSTSetKeyValuePolicy: a set's entry holds the key only, 16 bytes: key, next)
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.val()), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        // a set keeps the key it already holds
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hkRefPtr<hkaSkeleton>>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<hkRefPtr<hkaSkeleton>, hkRefPtr<hkaSkeleton>, BSTSetKeyValuePolicy> >, 8>
    SkeletonSetTraits_t;
typedef BSTScatterTableKernel<SkeletonSetTraits_t> SkeletonSetKernel_t;

// src: PC_PDB_2019 0x141da8970
template bool SkeletonSetKernel_t::SetAt<SkeletonSetKernel_t::NoOpPreviousValueFunctor>(
    SkeletonSetKernel_t::Entry* apTable, unsigned int auiHashValue, const SkeletonSetKernel_t::Key& aKey, const SkeletonSetKernel_t::Value& aValue,
    SkeletonSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSClothExtraData

// @f4 0x141da8b00
namespace ns_BSTScatterTableBase_SetAtImpl_BSClothExtraData {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSClothExtraData(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSClothExtraData(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSClothExtraData(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSClothExtraData(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSClothExtraData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSClothExtraData

// @f4 0x141da8b90
namespace ns_hkArrayUtil_constructWithCopy_hkRootLevelContainer_NamedVariant {
// Copies one member object.  src: traced callee
extern "C" void* hkStringPtr_ctor_hkStringPtr(void* destination, const void* source);

// The flag word of a reference-counted object: low 16 bits are the count, high
// 16 bits are flags.  src: reasoned name
union RefWord {
    volatile long m_iWord;           // +0x08
    struct {
        unsigned short m_uCount;     // +0x08
        unsigned short m_uFlags;     // +0x0a
    };
};

// A reference-counted object referenced by one element.  src: reasoned name
struct RefObject {
    uint8_t m_pad00[0x08];
    RefWord m_uRefWord;  // +0x08
};

// One 0x18-byte element of the destination array.  src: reasoned name
struct Element {
    uint8_t m_member00[0x08];  // +0x00
    uint8_t m_member08[0x08];  // +0x08
    RefObject* m_pField10;     // +0x10
};

// Atomically increments the low 16 bits of the word, preserving the high 16.
// src: reasoned name
static void IncrementRef(volatile long* word)
{
    long old;
    long next;
    do {
        old = *word;
        next = (old & ~0xFFFF) | ((old + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, next, old) != old);
}

// src: reasoned name — fills count elements with copies of one element.
void hkArrayUtil_constructWithCopy_hkRootLevelContainer_NamedVariant(Element* destination, int32_t count, const Element* source)
{
    int64_t remaining = count;
    if (count <= 0)
        return;

    do {
        if (destination != NULL) {
            hkStringPtr_ctor_hkStringPtr(destination->m_member00, source->m_member00);
            hkStringPtr_ctor_hkStringPtr(destination->m_member08, source->m_member08);

            RefObject* object = source->m_pField10;
            if (object != NULL && object->m_uRefWord.m_uFlags != 0)
                IncrementRef(&object->m_uRefWord.m_iWord);

            destination->m_pField10 = source->m_pField10;
        }

        destination = (Element*)((char*)destination + 0x18);
    } while (--remaining != 0);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkRootLevelContainer_NamedVariant

// @f4 0x141da8c30
namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothData_BSTArrayHeapAllocator_ctor

// @f4 0x141da8c50
namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_hkRefPtr_hclClothInstance_BSTArrayHeapAllocator_ctor
