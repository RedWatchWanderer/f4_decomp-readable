// Functions of bsanimation/BShkbGraphInspection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x14172b210
namespace ns_FindClipInStateMachine {
struct hkbGenerator
{
    char data[8];
};

class hkbNode
{
public:
    char data[8];
};

struct hkbBehaviorGraph;

struct hkbCharacter
{
    char data[0x80];
    hkbBehaviorGraph* behavior;
};

struct hkbBehaviorGraph
{
    char data[0x110];
    void* wildcardFlags;
    char data2[0x178 - 0x118];
    void* field178;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    char rest[96 - 24];
};

struct hkArray
{
    void* data;
    int size;
    int capacity;
};

struct StateInfo
{
    char data[0x58];
    hkbGenerator* clip;
};

class hkbStateMachine
{
public:
    char data[0xa8];
    int m_startStateId;
    char data2[0xc6 - 0xac];
    char m_startStateMode;
    char data3[0xd0 - 0xc7];
    hkArray m_states;
    char rest[328 - 0xe0];

public:
    int getStateIndex(int stateId) const;

private:
    int getStartStateId(const hkbContext& context);
    friend hkbGenerator* FindClipInStateMachine_hkbStateMachine_hkbContext_bool_int(hkbStateMachine&, const hkbContext&, bool, int);
};

namespace BShkbUtils
{
    void CopyVariablesToMembersToNode(hkbNode& node, const hkbContext& context);
}

// src: PC_PDB_2019 0x14172b210
hkbGenerator* FindClipInStateMachine_hkbStateMachine_hkbContext_bool_int(hkbStateMachine& arStateMachine, const hkbContext& arContext,
                            bool abInitiallyInactive, int aiStartStateID)
{
    hkbStateMachine* machine = &arStateMachine;
    const hkbContext* context = &arContext;
    int stateId = aiStartStateID;

    if (aiStartStateID == -1 && arStateMachine.m_states.size > 0)
    {
        stateId = arStateMachine.m_startStateId;
        if (!abInitiallyInactive)
            BShkbUtils::CopyVariablesToMembersToNode((hkbNode&)arStateMachine, arContext);

        if (arStateMachine.m_startStateMode == 1)
        {
            hkbBehaviorGraph* root = arContext.m_rootBehavior;
            hkbBehaviorGraph* graph = root ? root : arContext.m_character->behavior;
            if (!graph)
                goto foundState;
            if (!root)
                root = arContext.m_character->behavior;
            if (!root->wildcardFlags)
                goto foundState;
            hkbBehaviorGraph* behavior = arContext.m_behavior;
            if (!behavior)
                goto foundState;
            if (!behavior->field178)
                goto foundState;
        }
        stateId = arStateMachine.getStartStateId(arContext);
    }

foundState:
    int index = arStateMachine.getStateIndex(stateId);
    if (index < 0 || index >= arStateMachine.m_states.size)
        return nullptr;

    index = arStateMachine.getStateIndex(stateId);
    StateInfo* info = ((StateInfo**)arStateMachine.m_states.data)[index];
    hkbGenerator* clip = info->clip;
    return clip ? clip : nullptr;
}
}   // namespace ns_FindClipInStateMachine

// @f4 0x14172c830
namespace ns_lambda_56a6ebab_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_56a6ebab_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_56a6ebab_operator_call

// @f4 0x14172c8c0
namespace ns_lambda_ccf6d398_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ccf6d398_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_ccf6d398_operator_call

// @f4 0x14172c910
namespace ns_lambda_ccf6d398_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ccf6d398_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_ccf6d398_helper_func_cdecl

// @f4 0x14172c970
namespace ns_AllocateSufficient_BShkbUtils_StateRecursionData_BSScrapArrayAllocator {
// One stored element: three 64-bit words.
struct ScrapArrayItem
{
    uint64_t value[3];
};

// Where a scrap array gets its block from: a heap, the block itself and how many elements fit.
class BSScrapArrayAllocator
{
public:
    void* scrapHeap;         // 0x00
    ScrapArrayItem* buffer;  // 0x08
    uint32_t capacity;       // 0x10
};

// The array itself: the allocator state followed by the live element count.
struct ScrapArray : BSScrapArrayAllocator
{
    uint32_t count;          // 0x18
};

void BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* allocator,
                   uint32_t capacity, uint32_t required, uint32_t itemSize);

// Makes room for `extraCount` more elements, growing the block when the count would pass the capacity.
void AllocateSufficient_BShkbUtils_StateRecursionData_BSScrapArrayAllocator(ScrapArray* array, uint32_t extraCount)
{
    const uint32_t required = array->count + extraCount;
    const uint32_t capacity = array->capacity;
    if (required > capacity)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&array->count, &allocator, capacity, required, sizeof(ScrapArrayItem));
    }
}
}   // namespace ns_AllocateSufficient_BShkbUtils_StateRecursionData_BSScrapArrayAllocator

// @f4 0x14172c9b0
namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_ctor {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor18ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x18);
    return fields;
}
}   // namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_ctor

// @f4 0x14172ca20
namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>
class BShkbUtils_StateRecursionDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_StateRecursionDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_StateRecursionDataScrapBSTArray* BShkbUtils_StateRecursionDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 24  /* sizeof(BShkbUtils::StateRecursionData) */);
    return this;
}
}   // namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_ctor

// @f4 0x14172ca90
namespace ns_BSTBTree_ctor_BShkbGraphInspection {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BShkbGraphInspection(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BShkbGraphInspection

// @f4 0x14172cae0
namespace ns_BSTBTreePolicy_ctor_BShkbGraphInspection {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BShkbGraphInspection(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BShkbGraphInspection

// @f4 0x14172cb30
namespace ns_BSTHashMapBase_ctor_BShkbGraphInspection {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BShkbGraphInspection(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BShkbGraphInspection

// @f4 0x14172cb80
namespace ns_BSTScrapSet_hkbNode_ctor_u_int {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_hkbNode_ctor_u_int(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_hkbNode_ctor_u_int

// @f4 0x14172cc00
namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_dtor {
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

    void BSScrapArray_BShkbUtils_StateRecursionData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BShkbUtils_StateRecursionData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BShkbUtils_StateRecursionData_dtor

// @f4 0x14172cc30
namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor {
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

    void BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_dtor

// @f4 0x14172ccf0
namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BShkbUtils_StateRecursionData_BSScrapArrayAllocator_Clear

// @f4 0x14172cd30
namespace ns_BSTArray_InitialReserve_BShkbGraphInspection {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BShkbGraphInspection(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BShkbGraphInspection(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace ns_BSTArray_InitialReserve_BShkbGraphInspection

// @f4 0x14172cdd0
namespace ns_hkbUtils_convertInternalIdToInternalId {
struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual void U18();
  virtual uint32_t Slot20(uint32_t value);
  virtual uint32_t Slot28(uint32_t value);
};

uint32_t hkbUtils_convertInternalIdToInternalId(VirtualObject *first, VirtualObject *second,
                       uint32_t value) {
  if (first == second) {
    return value;
  }
  if (first) {
    value = first->Slot20(value);
  }
  if (second) {
    value = second->Slot28(value);
  }
  return value;
}
}   // namespace ns_hkbUtils_convertInternalIdToInternalId

// @f4 0x14172cf80
namespace ns_hkArray_int_hkContainerHeapAllocator_reserve {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_int_hkContainerHeapAllocator_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_reserve
