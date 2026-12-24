// Functions of shared/speedtree/BSTreeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x140697050
namespace ns_lambda_14de41dc_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_14de41dc_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_14de41dc_operator_call

// @f4 0x1406970e0
namespace ns_lambda_b986e69e_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_b986e69e_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_b986e69e_operator_call

// @f4 0x140697130
namespace ns_lambda_b986e69e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_b986e69e_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_b986e69e_helper_func_cdecl

// @f4 0x1406971b0
namespace ns_lambda_50590b6e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_50590b6e_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_50590b6e_operator_call

// @f4 0x1406971d0
namespace ns_lambda_50590b6e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_50590b6e_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_50590b6e_helper_func_cdecl

// @f4 0x140697200
namespace ns_BSTArray_Add_BSLeafAnimNode {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSLeafAnimNode(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSLeafAnimNode

// @f4 0x140697270
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Add_BSTreeNode {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Add_BSTreeNode(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Add_BSTreeNode

// @f4 0x140697470
namespace ns_ArrayPartitionRecursive_BSTreeManager {
class NiAVObject;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, F&, unsigned, unsigned);

typedef NiAVObject* ItemPtr;
typedef int ItemOrder(const NiAVObject*, const NiAVObject*);

// src: PC_PDB_2019 0x140697470
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BSTreeManager

// @f4 0x140697560
namespace ns_ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator

// @f4 0x1406975f0
namespace ns_ArrayQuickSortRecursive_BSTreeManager {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_BSTreeManager(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BSTreeManager(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_BSTreeManager(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_BSTreeManager(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BSTreeManager

// @f4 0x140697750
namespace ns_Find_BSTreeManager {
struct __declspec(align(16)) NiPoint4 {
    float m_pt[4];

    bool operator==(const NiPoint4& rhs) const {
        enum { allTrue = 0x80, allFalse = 0x20 };
        const int mask = _mm_movemask_ps(_mm_cmpeq_ps(_mm_load_ps(m_pt), _mm_load_ps(rhs.m_pt)));
        const unsigned int conditions = mask == 15 ? allTrue : mask == 0 ? allFalse : 0;
        return (conditions & allTrue) != 0;
    }
};

class NiMatrix3 {
public:
    NiPoint4 m_pEntry[3];

    bool operator==(const NiMatrix3& rhs) const {
        return m_pEntry[0] == rhs.m_pEntry[0] && m_pEntry[1] == rhs.m_pEntry[1] && m_pEntry[2] == rhs.m_pEntry[2];
    }
};

template <class T, class V>
struct ArrayEqualFunctor {
    bool operator()(const T& item, const V& value) const { return item == value; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T, class F, class A, class V>
unsigned int Find(const BSTArray<T, A>&, const V&, unsigned int, const F&);

// src: PC_PDB_2019 0x140697750
template <>
unsigned int Find<NiMatrix3, ArrayEqualFunctor<NiMatrix3, NiMatrix3>, BSTArrayHeapAllocator, NiMatrix3>(
    const BSTArray<NiMatrix3, BSTArrayHeapAllocator>& arArray, const NiMatrix3& arValue,
    unsigned int aiStartIndex, const ArrayEqualFunctor<NiMatrix3, NiMatrix3>& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const NiMatrix3*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_BSTreeManager

// @f4 0x140697950
namespace ns_BSTreeNodeUtils_Iterate_BSTreeManager_2 {
int64_t BSPrecisionTimer_GetTimer();  // current tick count
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer;  // budget start tick
extern int64_t BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime;  // budget length

struct ItemData
{
	uint8_t unk000[0xE0];
	void*   unkE0;  // E0
};

struct Item
{
	bool IsActive() const { return ((flags >> 42) & 1) != 0; }

	uint8_t   unk000[0xA0];
	float     position[4];  // A0
	uint8_t   unk0B0[0x58];
	uint64_t  flags;        // 108
	ItemData* data;         // 110
	uint8_t   unk118[0xA8];
	float     distanceSq;   // 1C0
	uint32_t  pad1C4;       // 1C4
	uint32_t  pad1C8;       // 1C8
	float     elapsed;      // 1CC
};

struct ItemArray
{
	Item**   data;      // 00
	uint32_t capacity;  // 08
	uint32_t pad0C;     // 0C
	uint32_t size;      // 10
};

struct UpdateContext
{
	__m128    origin;   // 00
	float     delta;    // 10
	uint32_t  pad14;    // 14
	uint32_t* counter;  // 18
};

void BSTreeNodeUtils_Iterate(ItemArray& a_items, UpdateContext& a_context)
{
	for (uint32_t i = 0; i < a_items.size; ++i) {
		if ((i & 3) == 0 && BSPrecisionTimer_GetTimer() - BSTreeNodeUtils_kTreeAnimationTimer > BSTreeNodeUtils_kTreeAnimationTimer_iTargetTime)
			return;
		Item* item = a_items.data[i];
		if (item && item->data && item->data->unkE0 && item->IsActive()) {
			item->elapsed += a_context.delta;
			__m128 diff = _mm_sub_ps(_mm_loadu_ps(item->position), a_context.origin);
			__m128 sq = _mm_mul_ps(diff, diff);
			__m128 yz = _mm_shuffle_ps(sq, sq, _MM_SHUFFLE(2, 1, 2, 1));
			sq = _mm_add_ss(sq, yz);
			yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
			_mm_store_ss(&item->distanceSq, _mm_add_ss(sq, yz));
			++*a_context.counter;
		}
	}
}
}   // namespace ns_BSTreeNodeUtils_Iterate_BSTreeManager_2

// @f4 0x140697a20
namespace ns_QuickSort_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSTreeNode_DoSortTrees_BSTArrayHeapAllocator

// @f4 0x140697aa0
namespace ns_QuickSort_BSTreeManager {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_BSTreeManager(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_BSTreeManager(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_BSTreeManager(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_BSTreeManager(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_BSTreeManager(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_BSTreeManager(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_BSTreeManager

// @f4 0x140697b20
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTreeNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_ctor

// @f4 0x140697b40
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_ctor {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(void*, void*, int, int);
void BSTArrayHeapAllocator_ctor(void*, int, int);

void* BSTArray_BoneData_BSTArrayHeapAllocator_ctor(Object* apArg1, int apArg2, int apArg3)
{
    StackObj20 tmp;
    BSTArrayHeapAllocator_ctor(apArg1, apArg2, apArg3);
    BSTArrayBase_ctor(&apArg1->m10);
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    apArg1->m10 = 0;
    tmp.m8 = apArg1;
    if ((BSTArrayBase_InitialReserve(&apArg1->m10, &tmp, ((unsigned int)apArg2 > (unsigned int)apArg3 ? apArg2 : apArg3), 0x40)) != 0 && apArg3 != 0)
    {
        apArg1->m10 = apArg3;
    }
    return apArg1;
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_ctor

// @f4 0x140697bd0
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_ctor

// @f4 0x140697bf0
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_ctor

// @f4 0x140697c10
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiMatrix3_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_ctor

// @f4 0x140697c80
namespace ns_BSFadeNodeCuller_ctor {
extern char BSFadeNodeCuller_vftable;

struct VtableObject {
    void* vtable;
};

void NiCullingProcess_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BSFadeNodeCuller_ctor(VtableObject* object)
{
    NiCullingProcess_ctor(object);
    object->vtable = &BSFadeNodeCuller_vftable;
    return object;
}
}   // namespace ns_BSFadeNodeCuller_ctor

// @f4 0x140697cb0
namespace ns_BaseTreeData_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<BoneData,BSTArrayHeapAllocator>::BSTArray(uint,uint)  // src: modding community (Buffout 4 PDB)
void BSTArray_BoneData_BSTArrayHeapAllocator_ctor(void* array, uint32_t count, uint32_t capacity);

// An array whose first block has a given size.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BoneDataArray {
    BoneDataArray(uint32_t count) { BSTArray_BoneData_BSTArrayHeapAllocator_ctor(this, count, count); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The bones of a tree model.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseTreeData {
public:
    BaseTreeData(uint32_t boneCount);

    uint32_t flags;
    BoneDataArray bones;
    BSTArray branches;
};

// src: modding community (Buffout 4 PDB)
BaseTreeData::BaseTreeData(uint32_t boneCount) : flags(0), bones(boneCount)
{
}
}   // namespace ns_BaseTreeData_ctor

// @f4 0x140697d60
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor {
struct BSTreeNode;  // BSTreeNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTreeNodePtrArray::BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_dtor

// @f4 0x140697da0
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor {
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
    void BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor() {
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
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_dtor

// @f4 0x140697e10
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor {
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
    void BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor() {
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
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_dtor

// @f4 0x140698010
namespace ns_UpdateSkinnedTreeAnimationsFunctor_operator_call {
// src: PC_PDB_2019 0x140698010 (declaration types; members are read and written at byte offsets)

void UpdateBranchAnimations_Impl_BSTreeNode_OBJ_TREE_BoneData_NiMatrix3_float(uint8_t*, uint8_t*, uint8_t*, uint8_t*, float);
void NiAVObject_UpdateSelected(uint8_t*, uint8_t*);

struct Acce0_uint64_t {
    uint8_t pad[0xe0];
    uint64_t f;
    uint64_t Get() const { return f; }
};

void UpdateSkinnedTreeAnimationsFunctor_operator_call(uint8_t* self, uint8_t* a1)
{
    uint64_t l28[4];
    uint64_t v0;
    uint64_t t0;
    if (((uint64_t)a1 != (uint64_t)0)) {
            v0 = (*(uint64_t*)(a1 + 0x110) != (uint64_t)0) ? ((const Acce0_uint64_t*)(*(uint64_t*)(a1 + 0x110)))->Get() : (uint64_t)0;
        if ((v0 != (uint64_t)0)) {
            t0 = *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x108);
            if ((t0 != (uint64_t)0)) {
                *(float*)(a1 + 0x1cc) = (*(float*)(a1 + 0x1cc) + *(float*)(self));
                UpdateBranchAnimations_Impl_BSTreeNode_OBJ_TREE_BoneData_NiMatrix3_float(a1, (uint8_t*)(v0 + (uint64_t)0xd8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8), (uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20), *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x10) + 0x78));
                *(uint64_t*)(a1 + 0x108) = (*(uint64_t*)(a1 + 0x108) | (uint64_t)0x10);
                *(float*)((uint8_t*)l28) = 0.0f;
                *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)0;
                *(uint64_t*)((uint8_t*)l28 + 0x14) = (uint64_t)0;
                *(uint32_t*)((uint8_t*)l28 + 0x10) = 0x200;
                NiAVObject_UpdateSelected(a1, ((uint8_t*)l28));
                *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) = (*(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x8)) + 1);
            }
        }
    }
}
}   // namespace ns_UpdateSkinnedTreeAnimationsFunctor_operator_call

// @f4 0x140698150
namespace ns_NiPointer_BSTreeNode_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSTreeNode_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSTreeNode_scalar_deleting_dtor

// @f4 0x1406981c0
namespace ns_BSFadeNodeCuller_scalar_deleting_dtor {
struct NiCullingProcess;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void NiCullingProcess_dtor(NiCullingProcess* process);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

NiCullingProcess* BSFadeNodeCuller_scalar_deleting_dtor(NiCullingProcess* process, uint32_t deletionFlags)
{
    NiCullingProcess_dtor(process);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, process, false);
    }
    return process;
}
}   // namespace ns_BSFadeNodeCuller_scalar_deleting_dtor

// @f4 0x140698230
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTreeNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Add

// @f4 0x140698290
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_Add {
// Row data of a 3x3 rotation matrix, stored as three 16-byte rows.  src: PC_PDB_2019 layout
struct __declspec(align(16)) NiPoint4 {
    float x, y, z, w;
};

struct NiMatrix3 {
    NiPoint4 m_pEntry[3];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&other.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&other.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&other.m_pEntry[2].x));
    }
};

// Private array template until the shared BSTArray lands.  src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aValue);

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x140698290
template <>
uint32_t BSTArray<NiMatrix3, BSTArrayHeapAllocator>::Add(const NiMatrix3& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t count = capacity;
    uint32_t index = BSTArrayBase::AddUninitialized(functor, count, sizeof(NiMatrix3));
    if (index != 0xFFFFFFFF) {
        new (&(*this)[index]) NiMatrix3(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_Add

// @f4 0x140698320
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTreeNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTreeNode*));
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140698360
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSLeafAnimNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406983a0
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTreeNodeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406983e0
namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_AddUninitialized {
struct NiMatrix3;  // NiMatrix3

// BSTArray<NiMatrix3, BSTArrayHeapAllocator>
struct NiMatrix3Array : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiMatrix3Array::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NiMatrix3) */);
}
}   // namespace ns_BSTArray_NiMatrix3_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140698420
namespace ns_NiCullingProcess_AppendVirtual {
extern void (*imp_DebugBreak)(void);

void NiCullingProcess_AppendVirtual(void)
{
    imp_DebugBreak();
    return;
}
}   // namespace ns_NiCullingProcess_AppendVirtual

// @f4 0x140698430
namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Clear {
struct BSTreeNode;  // BSTreeNode

// BSTArray<BSTreeNode*, BSTArrayHeapAllocator>
struct BSTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTreeNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTreeNode_BSTArrayHeapAllocator_Clear

// @f4 0x140698460
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear {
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

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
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
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Clear

// @f4 0x1406984e0
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear {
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

struct Elem8 {
    RefBase* obj;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct ScrapArr {
    Elem8* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear(bool freeMem) {
    Elem8* p = data;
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
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Clear

// @f4 0x140698580
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x1406985d0
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x140698620
namespace ns_BSPrecisionTimer_ElapsedTime {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern float BSPrecisionTimer_fFrequencyMSRecip;
unsigned __int64 BSPrecisionTimer_GetTimer();

float BSPrecisionTimer_ElapsedTime(Object* apThis)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	return (float)((__int64)(r0 - apThis->u0)) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace ns_BSPrecisionTimer_ElapsedTime

// @f4 0x140698690
namespace ns_BSFadeNodeCuller_GetRTTI {
extern void* BSFadeNodeCuller_ms_RTTI;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x146732c90.
void* BSFadeNodeCuller_GetRTTI()
{
    return &BSFadeNodeCuller_ms_RTTI;
}
}   // namespace ns_BSFadeNodeCuller_GetRTTI

// @f4 0x1406986a0
namespace ns_TESObjectTREE_GetTreeType {
struct Obj {
    char m_pad[0x110];
    int m_value;
};

int TESObjectTREE_GetTreeType(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectTREE_GetTreeType

// @f4 0x1406986b0
namespace ns_UpdateTreeAnimationsFunctor_InitCamV {
// src: Havok hkVector4
struct hkVector4_1406986b0
{
    __m128 quad;
};

// Reasoned: an object with four floats at 0xa0 (not 16-byte aligned).
struct UpdateTreeAnimationsFunctor_InitCamV_Object
{
    uint8_t unk00[0xa0];
    float   values[4]; // 0xa0
};

void UpdateTreeAnimationsFunctor_InitCamV(hkVector4_1406986b0& out, const UpdateTreeAnimationsFunctor_InitCamV_Object& object)
{
    out.quad = _mm_loadu_ps(object.values);
}
}   // namespace ns_UpdateTreeAnimationsFunctor_InitCamV

// @f4 0x1406986c0
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 64);
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialReserve

// @f4 0x140698700
namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor40ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x40) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_BoneData_BSTArrayHeapAllocator_InitialSetup

// @f4 0x140698760
namespace ns_NiCullingProcess_IsBhkBlendCollisionObject {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkBlendCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsBhkBlendCollisionObject

// @f4 0x140698770
namespace ns_NiCullingProcess_IsBhkLimitedHingeConstraint {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkLimitedHingeConstraint(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsBhkLimitedHingeConstraint

// @f4 0x140698780
namespace ns_NiCullingProcess_IsBhkNiCollisionObject {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkNiCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsBhkNiCollisionObject

// @f4 0x140698790
namespace ns_NiCullingProcess_IsBhkRigidBody {
class BSFadeNodeCuller;

int NiCullingProcess_IsBhkRigidBody(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsBhkRigidBody

// @f4 0x1406987a0
namespace ns_NiCullingProcess_IsDynamicTriShape {
class BSFadeNodeCuller;

int NiCullingProcess_IsDynamicTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsDynamicTriShape

// @f4 0x1406987b0
namespace ns_NiCullingProcess_IsFadeNode {
class BSFadeNodeCuller;

int NiCullingProcess_IsFadeNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsFadeNode

// @f4 0x1406987c0
namespace ns_NiCullingProcess_IsGeometry {
class BSFadeNodeCuller;

int NiCullingProcess_IsGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsGeometry

// @f4 0x1406987d0
namespace ns_NiCullingProcess_IsLight {
class BSFadeNodeCuller;

int NiCullingProcess_IsLight(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsLight

// @f4 0x1406987e0
namespace ns_NiCullingProcess_IsLinesGeom {
class BSFadeNodeCuller;

int NiCullingProcess_IsLinesGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsLinesGeom

// @f4 0x1406987f0
namespace ns_NiCullingProcess_IsMultiBoundNode {
class BSFadeNodeCuller;

int NiCullingProcess_IsMultiBoundNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsMultiBoundNode

// @f4 0x140698800
namespace ns_NiCullingProcess_IsNiGeometry {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiGeometry(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNiGeometry

// @f4 0x140698810
namespace ns_NiCullingProcess_IsNiTriBasedGeom {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriBasedGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNiTriBasedGeom

// @f4 0x140698820
namespace ns_NiCullingProcess_IsNiTriShape {
class BSFadeNodeCuller;

int NiCullingProcess_IsNiTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNiTriShape

// @f4 0x140698830
namespace ns_NiCullingProcess_IsNode_BSTreeManager {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode_BSTreeManager(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNode_BSTreeManager

// @f4 0x140698840
namespace ns_NiCullingProcess_IsNode_BSTreeManager_2 {
class BSFadeNodeCuller;

int NiCullingProcess_IsNode_BSTreeManager_2(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsNode_BSTreeManager_2

// @f4 0x140698850
namespace ns_NiCullingProcess_IsParticleSystem {
class BSFadeNodeCuller;

int NiCullingProcess_IsParticleSystem(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsParticleSystem

// @f4 0x140698860
namespace ns_NiCullingProcess_IsParticlesGeom {
class BSFadeNodeCuller;

int NiCullingProcess_IsParticlesGeom(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsParticlesGeom

// @f4 0x140698870
namespace ns_NiCullingProcess_IsSegmentedTriShape {
class BSFadeNodeCuller;

int NiCullingProcess_IsSegmentedTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsSegmentedTriShape

// @f4 0x140698880
namespace ns_NiCullingProcess_IsSubIndexTriShape {
class BSFadeNodeCuller;

int NiCullingProcess_IsSubIndexTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsSubIndexTriShape

// @f4 0x140698890
namespace ns_NiCullingProcess_IsSwitchNode {
class BSFadeNodeCuller;

int NiCullingProcess_IsSwitchNode(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsSwitchNode

// @f4 0x1406988a0
namespace ns_NiCullingProcess_IsTriShape {
class BSFadeNodeCuller;

int NiCullingProcess_IsTriShape(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsTriShape

// @f4 0x1406988b0
namespace ns_NiCullingProcess_IsTriStrips {
class BSFadeNodeCuller;

int NiCullingProcess_IsTriStrips(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsTriStrips

// @f4 0x1406988c0
namespace ns_NiCullingProcess_IsbhkNPCollisionObject {
class BSFadeNodeCuller;

int NiCullingProcess_IsbhkNPCollisionObject(const BSFadeNodeCuller*)
{
    return 0;
}
}   // namespace ns_NiCullingProcess_IsbhkNPCollisionObject

// @f4 0x1406988d0
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSLeafAnimNode;  // NiPointer<BSLeafAnimNode>

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSLeafAnimNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSLeafAnimNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x140698900
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_MoveItems {
struct NiPointerBSTreeNode;  // NiPointer<BSTreeNode>

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSTreeNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSTreeNode>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_MoveItems

// @f4 0x1406989d0
namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Remove {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSLeafAnimNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>
struct NiPointerBSLeafAnimNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x1406989d0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSLeafAnimNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSLeafAnimNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSLeafAnimNode>* items = (NiPointer<BSLeafAnimNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSLeafAnimNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSLeafAnimNode>));
        size -= count;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSLeafAnimNode_BSTArrayHeapAllocator_Remove

// @f4 0x140698ab0
namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Remove {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTreeNode : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>
struct NiPointerBSTreeNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x140698ab0
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerBSTreeNodeArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<BSTreeNode>();
            }
            size = 0;
        }
    } else {
        NiPointer<BSTreeNode>* items = (NiPointer<BSTreeNode>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<BSTreeNode>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<BSTreeNode>));
        size -= count;
    }
}
}   // namespace ns_BSTArray_NiPointer_BSTreeNode_BSTArrayHeapAllocator_Remove

// @f4 0x140698e50
namespace ns_DirectX_XMVectorSinCosEst {
// src: PC_PDB_2019 0x140698e50
// DirectX::XMVectorSinCosEst reduces to [-pi, pi], folds to [-pi/2, pi/2],
// then evaluates the 7/6-degree minimax sine and cosine polynomials.

namespace {
__declspec(align(16)) struct Vec4F { union { float f[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
__declspec(align(16)) struct Vec4I { union { int i[4]; __m128 v; }; inline operator __m128() const { return v; } inline operator __m128i() const { return _mm_castps_si128(v); } };
}
extern const Vec4F DirectX_g_XMNoFraction;
extern const Vec4I DirectX_g_XMAbsMask;
extern const Vec4F DirectX_g_XMOne;
extern const Vec4F DirectX_g_XMNegativeOne;
extern const Vec4I DirectX_g_XMNegativeZero;
extern const Vec4F DirectX_g_XMReciprocalTwoPi;
extern const Vec4F DirectX_g_XMTwoPi;
extern const Vec4F DirectX_g_XMPi;
extern const Vec4F DirectX_g_XMHalfPi;
extern const Vec4F DirectX_g_XMSinCoefficients1;
extern const Vec4F DirectX_g_XMCosCoefficients1;

inline __m128 Round(__m128 V)
{
    __m128i vTest = _mm_and_si128(_mm_castps_si128(V), DirectX_g_XMAbsMask);
    vTest = _mm_cmplt_epi32(vTest, DirectX_g_XMNoFraction);
    __m128i vInt = _mm_cvtps_epi32(V);
    __m128 vResult = _mm_cvtepi32_ps(vInt);
    vResult = _mm_and_ps(vResult, _mm_castsi128_ps(vTest));
    vTest = _mm_andnot_si128(vTest, _mm_castps_si128(V));
    return _mm_or_ps(vResult, _mm_castsi128_ps(vTest));
}
inline __m128 ModAngles(__m128 Angles)
{
    __m128 vResult = _mm_mul_ps(Angles, DirectX_g_XMReciprocalTwoPi);
    vResult = Round(vResult);
    vResult = _mm_mul_ps(vResult, DirectX_g_XMTwoPi);
    return _mm_sub_ps(Angles, vResult);
}
namespace DirectX {
void XMVectorSinCosEst(__m128* pSin, __m128* pCos, const __m128& V)
{
    __m128 x = ModAngles(V);
    __m128 sign = _mm_and_ps(x, (__m128)DirectX_g_XMNegativeZero);
    __m128 c = _mm_or_ps(DirectX_g_XMPi, sign);
    __m128 absx = _mm_andnot_ps(sign, x);
    __m128 rflx = _mm_sub_ps(c, x);
    __m128 comp = _mm_cmple_ps(absx, DirectX_g_XMHalfPi);
    __m128 select0 = _mm_and_ps(comp, x);
    __m128 select1 = _mm_andnot_ps(comp, rflx);
    x = _mm_or_ps(select0, select1);
    select0 = _mm_and_ps(comp, DirectX_g_XMOne);
    select1 = _mm_andnot_ps(comp, DirectX_g_XMNegativeOne);
    sign = _mm_or_ps(select0, select1);
    __m128 x2 = _mm_mul_ps(x, x);
    const __m128 SEC = DirectX_g_XMSinCoefficients1;
    __m128 k = _mm_shuffle_ps(SEC, SEC, 0xff);
    __m128 r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(SEC, SEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DirectX_g_XMOne); r = _mm_mul_ps(r, x); *pSin = r;
    const __m128 CEC = DirectX_g_XMCosCoefficients1;
    k = _mm_shuffle_ps(CEC, CEC, 0xff); r = _mm_mul_ps(k, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0xaa); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    k = _mm_shuffle_ps(CEC, CEC, 0x55); r = _mm_add_ps(r, k); r = _mm_mul_ps(r, x2);
    r = _mm_add_ps(r, DirectX_g_XMOne); r = _mm_mul_ps(r, sign); *pCos = r;
}
}
}   // namespace ns_DirectX_XMVectorSinCosEst
