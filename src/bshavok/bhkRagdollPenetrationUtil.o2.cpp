// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141db70b0
namespace ns_Find_bhkRagdollPenetrationUtil_2 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_bhkRagdollPenetrationUtil_2

// @f4 0x141db7190
namespace ns_bhkPhysicsSystem_ForEachBody_lambda_0feebe27 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern void hknpWorld_disableBodyFlags(uint64_t, uint64_t, uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_GetBody(uint64_t);
extern uint64_t bhkNPCollisionObject_GetBodyId(uint64_t, uint64_t);
extern uint64_t bhkNPCollisionObject_AccessWorld(uint64_t);

void bhkPhysicsSystem_ForEachBody_lambda_0feebe27(int64_t argument1)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;
  uint32_t * value4;
  uint64_t value5;
  int value6;
  uint8_t buffer8 [8];

  value1 = *(int64_t *)(argument1 + 0x18);
  int64_t value1_copy = value1;
  if ((value1) && (value6 = 0, 0 < *(int *)(value1 + 0x28))) {
    do {
      uint64_t arg2 = (uint64_t)(*(int64_t *)(value1 + 0x20) + (int64_t)value6 * 4);
      uint64_t arg1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x18) + 0x18);
      value2 = bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(arg1, arg2);
      if ((0 != value2) && (value3 = bhkNPCollisionObject_GetBody((uint64_t)(value2)), (*(uint32_t *)(value3 + 0x40) & 0x100) != 0)) {
        value4 = (uint32_t *)bhkNPCollisionObject_GetBodyId((uint64_t)(value2), (uint64_t)(buffer8));
        value5 = bhkNPCollisionObject_AccessWorld((uint64_t)(value2));
        hknpWorld_disableBodyFlags((uint64_t)(value5), (uint64_t)(*value4), (uint64_t)(0x100), (uint64_t)(0));
      }
      value6 = value6 + 1;
    } while (value6 < *(int *)(value1 + 0x28));
  }
  return;
}
}   // namespace ns_bhkPhysicsSystem_ForEachBody_lambda_0feebe27

// @f4 0x141db7240
namespace ns_bhkPhysicsSystem_ForEachBody_lambda_f184a036 {
struct Container {
    void* unk00;
    void* unk08;
    void* unk10;
    void* lookup;
    uint32_t* elements;
    int count;
};

struct Self {
    void* unk00;
    void* unk08;
    void* unk10;
    Container* container;
};

struct Result {
    bool* value;
};

void* bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(void* lookup, uint32_t* element);
bool bhkNPCollisionObject_IsBodyStaticOrKeyframed(void* item);

void bhkPhysicsSystem_ForEachBody_lambda_f184a036(Self* self, Result* result)
{
    Container* container = self->container;
    if (!container)
        return;

    int proceed = 1;
    for (int index = 0; index < container->count && proceed == 1; ++index)
    {
        uint32_t* element = &container->elements[index];
        void* lookup = self->container->lookup;
        void* item = bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(lookup, element);
        if (item)
        {
            *result->value = bhkNPCollisionObject_IsBodyStaticOrKeyframed(item);
            bool value = *result->value;
            proceed = value == 0;
        }
    }
}
}   // namespace ns_bhkPhysicsSystem_ForEachBody_lambda_f184a036

// @f4 0x141db72e0
namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_058319d3 {
struct hknpBSWorld;

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId
    : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId();
    explicit hknpBodyId(int value);
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle);
};

class bhkNPCollisionObject;

struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int lambda_058319d3_operator_call(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct RagdollView
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
};

// src: PC_PDB_2019 0x141db72e0
void bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_058319d3(
    RagdollView* this_,
    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = this_->spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(
                    this_->spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = lambda_058319d3_operator_call(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_058319d3

// @f4 0x141db7400
namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_b0ca7cc4 {
// twin propagate: copied from matched 0x141db72e0 (byte-identical normalised body), references renamed positionally

struct hknpBSWorld;

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpBodyId
    : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId();
    explicit hknpBodyId(int value);
    hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle);
};

class bhkNPCollisionObject;

struct ForEachBoneLambda
{
    bool operator()(int boneIdx, bhkNPCollisionObject* body) const;
};

extern "C" bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(
    const hknpBSWorld* apWorld, const hknpBodyId& aBodyId);

extern "C" int lambda_b0ca7cc4_operator_call(
    const ForEachBoneLambda* arFunctor, int boneIdx, bhkNPCollisionObject* body);

struct SystemView
{
    uint8_t pad00[0x18];
    hkRefPtr<hknpBSWorld> m_world;                               // 0x18
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;     // 0x20
    uint8_t pad30[0x18];
    hkArray<int, hkContainerHeapAllocator> m_boneIndices;        // 0x48
};

struct RagdollView
{
    uint8_t pad00[0x18];
    hkRefPtr<SystemView> spSystemInstance;                       // 0x18
};

// src: PC_PDB_2019 0x141db72e0
void bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_b0ca7cc4(
    RagdollView* this_,
    bool aIncludeBodiesNotInSkeleton,
    const ForEachBoneLambda& arFunctor)
{
    SystemView* system = this_->spSystemInstance;
    if (system != 0) {
        int result = 1;
        int i = 0;
        if (system->m_bodyIds.getSize() > 0) {
            do {
                if (result != 1)
                    break;
                bhkNPCollisionObject* body = bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(
                    this_->spSystemInstance->m_world,
                    system->m_bodyIds[i]);
                if (body != 0) {
                    const hknpBodyId bodyId = system->m_bodyIds[i];
                    hkArray<hknpBodyId, hkContainerHeapAllocator>& ids = system->m_bodyIds;
                    int bodyIdx = ids.indexOf(bodyId);
                    int boneIdx = bodyIdx != -1
                        ? system->m_boneIndices.indexOf(bodyIdx)
                        : -1;
                    if (boneIdx != -1 || aIncludeBodiesNotInSkeleton)
                        result = lambda_b0ca7cc4_operator_call(&arFunctor, boneIdx, body);
                }
                ++i;
            } while (i < system->m_bodyIds.getSize());
        }
    }
}
}   // namespace ns_bhkRagdollSystem_ForEachBoneIdxAndBody_lambda_b0ca7cc4

// @f4 0x141db7520
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_831599da {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_831599da_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_831599da(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_831599da_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_831599da(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_831599da

// @f4 0x141db7600
namespace ns_hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector_BonePenetration {
// src: PC_PDB_2019 0x0x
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}
namespace hkaNpRagdollPenetrationDetector
{
	class BonePenetration
	{
	public:
		~BonePenetration();

		char m_pad[48];
	};
}

struct Elem
{
	hkaNpRagdollPenetrationDetector::BonePenetration m_data;
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector_BonePenetration

// @f4 0x141db7650
namespace ns_BSTArray_ctor_bhkRagdollPenetrationUtil {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkRagdollPenetrationUtil: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkRagdollPenetrationUtil(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_bhkRagdollPenetrationUtil

// @f4 0x141db7670
namespace ns_BSTObjectArena_ctor_bhkRagdollPenetrationUtil {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_bhkRagdollPenetrationUtil(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_bhkRagdollPenetrationUtil

// @f4 0x141db76b0
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x141db7900
namespace ns_BSTArray_dtor_bhkRagdollPenetrationUtil {
struct BhkRagdollPenetrationUtil_ConstrainedSystem;  // bhkRagdollPenetrationUtil::ConstrainedSystem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem*, BSTArrayHeapAllocator>
struct BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_bhkRagdollPenetrationUtil();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkRagdollPenetrationUtil_ConstrainedSystemPtrArray::BSTArray_dtor_bhkRagdollPenetrationUtil()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_bhkRagdollPenetrationUtil

// @f4 0x141db7940
namespace ns_BSTObjectArena_dtor_bhkRagdollPenetrationUtil {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_bhkRagdollPenetrationUtil(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_bhkRagdollPenetrationUtil

// @f4 0x141db7a60
namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_bhkRagdollSystem_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141db7ba0
namespace ns_hkArray_dtor_bhkRagdollPenetrationUtil {
// src: PC_PDB_2019 0x141db7ba0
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

// src: PC_PDB_2019 0x141db7ba0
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
}   // namespace ns_hkArray_dtor_bhkRagdollPenetrationUtil

// @f4 0x141db7c40
namespace ns_hkaNpRagdollPenetrationDetector_Output_dtor {
// src: reasoned name unknown; kept as the placeholder.

struct Elem;
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor(Elem* elem);

// Element of 0x30 bytes whose destructor is hkaNpRagdollPenetrationDetector_BonePenetration_dtor.
struct Elem {
    uint8_t unk00[0x30];

    ~Elem() { hkaNpRagdollPenetrationDetector_BonePenetration_dtor(this); }
};

// Global heap allocator; the fifth virtual frees a buffer of a given byte size.
struct Allocator {
    virtual ~Allocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* p, int32_t numBytes);
    virtual void* BufAlloc(int32_t& reqNumBytes);
    virtual void BufFree(void* p, int32_t numBytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// Runs the destructors of count elements, last first.
template <typename T>
inline void DestructRange(T* t, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; i--) {
        t[i].~T();
    }
}

// Array with data pointer, signed count and capacity; the capacity's top bit marks memory it does not own.
struct Array141db7c40 {
    Elem* data;
    int32_t size;
    int32_t capacityAndFlags;

    void Clear()
    {
        DestructRange(data, size);
        size = 0;
    }

    int32_t GetCapacity() const { return capacityAndFlags & 0x3fffffff; }

    void ClearAndDeallocate(Allocator& alloc)
    {
        Clear();
        if ((capacityAndFlags & 0x80000000) == 0) {
            alloc.BufFree(data, GetCapacity() * (int32_t)sizeof(Elem));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    void hkaNpRagdollPenetrationDetector_Output_dtor();
};

void Array141db7c40::hkaNpRagdollPenetrationDetector_Output_dtor()
{
    ClearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_Output_dtor

// @f4 0x141db7cf0
namespace ns_hkaNpRagdollPenetrationDetector_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkaNpRagdollPenetrationDetector_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_operator_new

// @f4 0x141db7d20
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaNpRagdollPenetrationDetector_BonePenetration_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x30);
    }
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_operator_delete

// @f4 0x141db7d60
namespace ns_bhkRagdollPenetrationUtil_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkRagdollPenetrationUtil_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_bhkRagdollPenetrationUtil_operator_delete

// @f4 0x141db7da0
namespace ns_hkaNpRagdollRaycastInterface_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkaNpRagdollRaycastInterface_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 8);
    }
}
}   // namespace ns_hkaNpRagdollRaycastInterface_operator_delete

// @f4 0x141db7de0
namespace ns_hknpRagdollPenetrationHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpRagdollPenetrationHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_hknpRagdollPenetrationHitCollector_operator_delete

// @f4 0x141db7e20
namespace ns_NiPointer_bhkRagdollSystem_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_bhkRagdollSystem_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_bhkRagdollSystem_operator_assign

// @f4 0x141db7f90
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_dtor {
struct Result1;
class Type1_58;

struct Result1
{
	char pad00[0x58];
	Type1_58* p58;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

unsigned __int64 hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_dtor(unsigned __int64 auiArg0, unsigned int auiArg1)
{
	hkaNpRagdollPenetrationDetector_BonePenetration_dtor();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	if (auiArg0)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r1->p58->V2(auiArg0, 0x30);
	}
	}
	return auiArg0;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_scalar_deleting_dtor

// @f4 0x141db7fe0
namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkRagdollPenetrationUtil_ConstrainedSystem_dtor(void*, int);

void* bhkRagdollPenetrationUtil_ConstrainedSystem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkRagdollPenetrationUtil_ConstrainedSystem_dtor(apArg1, apArg2);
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
}   // namespace ns_bhkRagdollPenetrationUtil_ConstrainedSystem_scalar_deleting_dtor
