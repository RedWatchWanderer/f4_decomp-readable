// Functions of bsmain/BSCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include <DirectXMath.h>

// @f4 0x141cd0180
namespace ns_CullingJob_BatchCull_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);

extern void* BSTSingletonSDMBase_pinstanceS_347;   // singleton instance

void BSJobs_JobList_dtor(void* worker);
void BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor(void* member);
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (BSTArray.h)

struct Array
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

class Service
{
public:
    ~Service();

    void* vtable00;                    // 0x00
    char member08[0x18];               // 0x08
    Array items;             // 0x20
    void* handle;                      // 0x38
    char worker40[0x8];                // 0x40
};

// Stops the worker, closes the handle, tears down the item array and the member at 0x08, and clears the singleton.
Service::~Service()
{
    BSJobs_JobList_dtor(worker40);
    CloseHandle(handle);
    Array* array = &items;
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
    BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_dtor(member08);
    BSTSingletonSDMBase_pinstanceS_347 = 0;
}
}   // namespace ns_CullingJob_BatchCull_dtor

// @f4 0x141cd0210
namespace ns_CullerArenaScrapHeap_dtor {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_346;
}

extern "C" void CullerArenaScrapHeap_dtor(void* self)
{

    ScrapHeap_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_346 = 0;
}
}   // namespace ns_CullerArenaScrapHeap_dtor

// @f4 0x141cd0230
namespace ns_CullingJob_SubGroupScrapHeap_dtor {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_348;
}

extern "C" void CullingJob_SubGroupScrapHeap_dtor(void* self)
{

    ScrapHeap_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_348 = 0;
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_dtor

// @f4 0x141cd0250
namespace ns_NiPointer_NiAccumulator_operator_assign_NiPointer_NiAccumulator {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_NiAccumulator_operator_assign_NiPointer_NiAccumulator(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_NiAccumulator_operator_assign_NiPointer_NiAccumulator

// @f4 0x141cd0290
namespace ns_NiPointer_NiAccumulator_operator_assign_NiAccumulator {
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
RefCell42a* NiPointer_NiAccumulator_operator_assign_NiAccumulator(RefCell42a* self, RefCounted42a* next)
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
}   // namespace ns_NiPointer_NiAccumulator_operator_assign_NiAccumulator

// @f4 0x141cd0500
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSCullingProcess {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BSCullingProcess(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSCullingProcess

// @f4 0x141cd0550
namespace ns_BSCullingProcess_scalar_deleting_dtor {
// The culling process's virtual table.
extern const void* const BSCullingProcess_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct CullingSubobject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct DeletingMember
{
    virtual ~DeletingMember();
};

struct RefCountedHandle;

// A culling process: holds the scene culler state and releases it when destroyed.
struct BSCullingProcess
{
    const void* const* vtable; // 0x000
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    CullingSubobject unk128;   // 0x128
    DeletingMember* unk150;    // 0x150
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    RefCountedHandle* unk190;  // 0x190
};

struct RefCountedHandle
{
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;             // 0x08
};

void BSTScatterTableBase_dtor_BSCullingProcess(CullingSubobject* subobject);
void NiCullingProcess_dtor(BSCullingProcess* object);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, BSCullingProcess* object, int mode);

void* BSCullingProcess_scalar_deleting_dtor(BSCullingProcess* object, uint32_t flags)
{
    object->vtable = BSCullingProcess_vftable;

    if (object->unk150)
        delete object->unk150;

    RefCountedHandle* handle = object->unk190;
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->DeleteThis();

    BSTScatterTableBase_dtor_BSCullingProcess(&object->unk128);
    NiCullingProcess_dtor(object);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSCullingProcess_scalar_deleting_dtor

// @f4 0x141cd05f0
namespace ns_CullingJob_BatchCull_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void CullingJob_BatchCull_dtor(void*, int);

void* CullingJob_BatchCull_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CullingJob_BatchCull_dtor(apArg1, apArg2);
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
}   // namespace ns_CullingJob_BatchCull_scalar_deleting_dtor

// @f4 0x141cd0650
namespace ns_CullingJob_BatchCull_BatchParam_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x18];
	NiRefObject* p18;
};


Object* CullingJob_BatchCull_BatchParam_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->p18)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CullingJob_BatchCull_BatchParam_scalar_deleting_dtor

// @f4 0x141cd06c0
namespace ns_CullerArenaScrapHeap_scalar_deleting_dtor {
// Deleting destructor of a singleton: destroys the member at +0x08, clears the singleton pointer and, when bit 0 of
// the flags is set, frees the object to the game heap; returns the object.

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct Member08
{
	void ScrapHeap_dtor();
};

struct Singleton
{
	Singleton* CullerArenaScrapHeap_scalar_deleting_dtor(uint32_t a_flags);

	uint64_t unk00;   // 00
	Member08 unk08;   // 08
};

extern Singleton* BSTSingletonSDMBase_pinstanceS_346;

Singleton* Singleton::CullerArenaScrapHeap_scalar_deleting_dtor(uint32_t a_flags)
{
	unk08.ScrapHeap_dtor();
	BSTSingletonSDMBase_pinstanceS_346 = 0;
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_CullerArenaScrapHeap_scalar_deleting_dtor

// @f4 0x141cd0730
namespace ns_CullingJob_SubGroupScrapHeap_scalar_deleting_dtor {
extern "C" void ScrapHeap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_348;

extern "C" void* CullingJob_SubGroupScrapHeap_scalar_deleting_dtor(void* self, uint32_t flags)
{
    ScrapHeap_dtor(static_cast<uint8_t*>(self) + 8);
    BSTSingletonSDMBase_pinstanceS_348 = 0;
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_scalar_deleting_dtor

// @f4 0x141cd07b0
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add {
// Two flags that start as set and clear.  src: reasoned (stored as one 16-bit 1)
struct BatchFlags {
    BatchFlags() : enabled(true), flag2(false) {}

    bool enabled;
    bool flag2;
};

// CullingJob::BatchCull::BatchParam  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BatchParam {
    BatchParam() : object0(0), object1(0), object2(0), object3(0), object4(0), object5(0), object6(0), object7(0), object8(0), object9(0), object10(0), object11(0),
        count(0) {}

    void* object0;  // src: reasoned (cleared)
    void* object1;  // src: reasoned (cleared)
    void* object2;  // src: reasoned (cleared)
    void* object3;  // src: reasoned (cleared)
    void* object4;  // src: reasoned (cleared)
    void* object5;  // src: reasoned (cleared)
    void* object6;  // src: reasoned (cleared)
    void* object7;  // src: reasoned (cleared)
    void* object8;  // src: reasoned (cleared)
    void* object9;  // src: reasoned (cleared)
    void* object10;  // src: reasoned (cleared)
    void* object11;  // src: reasoned (cleared)
    uint32_t count;  // src: reasoned (0)
    BatchFlags flags;  // src: reasoned
};

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BatchParamArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BatchParam));
    if (index != (uint32_t)-1) {
        new (&static_cast<BatchParam*>(data)[index]) BatchParam;
    }
    return index;
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add

// @f4 0x141cd0840
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 40);
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Add

// @f4 0x141cd0880
namespace ns_CullingJob_BatchCull_AddGroupToBatch {
typedef uint64_t code_t(...);

extern "C" uint64_t BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add(int64_t *a1);

void CullingJob_BatchCull_AddGroupToBatch(int64_t a1, uint64_t a2, uint8_t a3, uint8_t a4,
                   int64_t *a5, uint64_t a6, uint64_t a7)
{
    uint32_t u3;
    uint64_t *pu4;
    int64_t *pl2;

    if (*(uint32_t *)(a1 + 0x18) < *(uint32_t *)(a1 + 0x10)) {
        u3 = (uint32_t)BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Add((int64_t *)(a1 + 8));
        pu4 = (uint64_t *)((uint64_t)u3 * 0x68 + *(int64_t *)(a1 + 8));
        *(pu4 + 1) = a6;
        *pu4 = a2;
        *(pu4 + 2) = a7;
        pl2 = (int64_t *)pu4[3];
        if (pl2 != a5) {
            if (a5 != (int64_t *)0) {
                _InterlockedIncrement((long *)((uint8_t *)a5 + 8));
            }
            pu4[3] = (uint64_t)a5;
            if (pl2 != (int64_t *)0) {
                long refCount = _InterlockedDecrement((long *)((uint8_t *)pl2 + 8));
                if (refCount == 0) {
                    (**(code_t **)(*pl2 + 8))();
                }
            }
        }
        *(uint8_t *)((uint8_t *)pu4 + 0x65) = a3;
        *(uint8_t *)((uint8_t *)pu4 + 0x64) = a4;
    }
}
}   // namespace ns_CullingJob_BatchCull_AddGroupToBatch

// @f4 0x141cd0920
namespace ns_BSCullingGroup_AddP1FadeNode {
struct Entry
{
    char pad00[0x10];
    void* target;               // 0x10
    uint32_t flags;             // 0x18
    uint32_t pad1c;

    bool Skip() const { return (flags & 1) != 0; }
    bool Bit2() const { return (flags >> 2) & 1; }
    bool Bit3() const { return (flags >> 3) & 1; }
    bool Bit4() const { return (flags >> 4) & 1; }
};

struct Source
{
    char pad00[0x168];
    Entry* entries;   // 0x168
    uint32_t pad170[2];
    uint32_t count;             // 0x178

    Entry* begin() { return count == 0 ? 0 : entries; }
    Entry* end() { return count == 0 ? 0 : entries + count; }
};

void BSFadeNode_AtomicUpdateGeomArray(Source* source, bool flag) throw();

struct Owner
{
    void BSCullingGroup_AddP1FadeNode(Source* source, void* extra);
    void BSCullingGroup_AddP1(void* target, Entry* entry, bool a, bool b, bool c, void* extra);
};

void Owner::BSCullingGroup_AddP1FadeNode(Source* source, void* extra)
{
    BSFadeNode_AtomicUpdateGeomArray(source, true);
    Entry* it = source->begin();
    Entry* last = source->end();
    for (; it != last; ++it)
    {
        if (!it->Skip())
            BSCullingGroup_AddP1(it->target, it, it->Bit2(), it->Bit4(), it->Bit3(), extra);
    }
}
}   // namespace ns_BSCullingGroup_AddP1FadeNode

// @f4 0x141cd09e0
namespace ns_BSCullingGroup_AddP1Node {
extern "C" void NiNode_ForEachChild_lambda_e672c220(void* arg2, void* context, void* arg3);

// src: reasoned name
struct Context
{
    void* m_pSelf;  // 0x00
    void* m_pArgs;  // 0x08
};

// src: reasoned name
void BSCullingGroup_AddP1Node(void* self, void* arg2, void* arg3)
{
    Context context;
    context.m_pSelf = self;
    context.m_pArgs = &arg3;
    NiNode_ForEachChild_lambda_e672c220(arg2, &context, arg3);
}
}   // namespace ns_BSCullingGroup_AddP1Node

// @f4 0x141cd0a10
namespace ns_BSTArray_AddUninitialized_BSCullingProcess {
struct CullingJob_BatchCull_BatchParam;  // CullingJob::BatchCull::BatchParam

// BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_BatchParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_BatchParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 104  /* sizeof(CullingJob::BatchCull::BatchParam) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSCullingProcess

// @f4 0x141cd0a50
namespace ns_BSTArray_AddUninitialized_BSCullingProcess_2 {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CullingJob_BatchCull_CullParamArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(CullingJob::BatchCull::CullParam) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSCullingProcess_2

// @f4 0x141cd0a90
namespace ns_BSTObjectArena_Allocate_BSCullingProcess {
extern "C" void* BSTObjectArena_Reserve_BSCullingProcess();

struct Node {
    uint64_t unk00;
    Node* unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t pad34;
    uint64_t unk38;
};

extern "C" Node* BSTObjectArena_Allocate_BSCullingProcess()
{
    Node* node = static_cast<Node*>(BSTObjectArena_Reserve_BSCullingProcess());
    uint64_t zero = 0;
    if (node != nullptr) {
        node->unk00 = zero;
        node->unk08 = node;
        node->unk10 = zero;
        node->unk18 = zero;
        node->unk20 = zero;
        node->unk28 = zero;
        node->unk30 = static_cast<uint32_t>(zero);
        node->unk38 = zero;
    } else {
        node = nullptr;
    }
    return node;
}
}   // namespace ns_BSTObjectArena_Allocate_BSCullingProcess

// @f4 0x141cd0ad0
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Allocate {
class CullingJob {
public:
    struct SubGroupAlloc;
};

struct CullState {
    bool planes[5];

    CullState()
    {
        planes[0] = false;
        planes[1] = false;
        planes[2] = false;
        planes[3] = false;
        planes[4] = false;
    }
};

class BSCuller {
    unsigned char frustumState[0x3060];
    CullState states[512];
    void* visibleSet;
    void* cullingGroup;

public:
    BSCuller() : visibleSet(nullptr), cullingGroup(nullptr) {}
};

template <class T, class Allocator, unsigned PageSize> class BSTObjectArena {
    void* Reserve();

public:
    T* Allocate();
};

// src: PC_PDB_2019 0x141cd0ad0
template <> BSCuller* BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Allocate()
{
    void* storage = Reserve();
    return storage ? new (storage) BSCuller : nullptr;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Allocate

// @f4 0x141cd0b30
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSCullingProcess {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSCullingProcess(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSCullingProcess

// @f4 0x141cd0b80
namespace ns_CullerArenaScrapHeap_Allocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Allocate_u_int64_u_int64(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t items;
    uint8_t pad9[0x8f];
    long lock;

    void Process(uint32_t value);
};

void Container::Process(uint32_t value)
{
    long* lockPtr = &lock;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lockPtr, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Allocate_u_int64_u_int64(&items, (uint64_t)value, 0x10);
    if (lockPtr) {
        _mm_mfence();
        _InterlockedExchange(lockPtr, 0);
    }
}
}   // namespace ns_CullerArenaScrapHeap_Allocate

// @f4 0x141cd0c10
namespace ns_CullingJob_SubGroupScrapHeap_Allocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Allocate_u_int64_u_int64(void* a, uint64_t b, uint32_t c);

class Container {
public:
    uint8_t pad0[0x8];
    uint8_t body;
    uint8_t pad9[0x8f];
    long lockWord;

    void Run(uint32_t value);
};

void Container::Run(uint32_t value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Allocate_u_int64_u_int64(&body, (uint64_t)value, 0x10);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_Allocate

// @f4 0x141cd0ca0
namespace ns_CullingJob_BatchCull_BatchAccum {
extern "C" void BSCullingGroup_AccumulatePasses(void* a, void* b);

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Obj {
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* unk18;
};

extern "C" void CullingJob_BatchCull_BatchAccum(Obj* self)
{
    BSCullingGroup_AccumulatePasses(self->unk00, self->unk18);
    RefCounted* p = self->unk18;
    if (p != nullptr) {
        self->unk18 = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(p);
        }
    }
}
}   // namespace ns_CullingJob_BatchCull_BatchAccum

// @f4 0x141cd0ce0
#pragma push_macro("NDEBUG")
namespace ns_CullingJob_BatchCull_BatchCullP1Arena {
#ifndef NDEBUG
#define NDEBUG
#endif

class NiPlane
{
public:
    NiPlane();
    NiPoint3 m_kNormal;
    float m_fConstant;
};

class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiFrustumPlanes
{
public:
    NiFrustumPlanes() : m_uiActivePlanes(0x3f), m_uiBasePlaneStates(0x3f) {}
    void Set(const NiFrustum& akFrustum, const NiTransform& akTransform);
    NiPlane m_akCullingPlanes[6];
    unsigned int m_uiActivePlanes;
    unsigned int m_uiBasePlaneStates;
    unsigned int m_Pad[2];
};

// Partial layout: the world transform and the view frustum.
class NiCamera
{
public:
    uint8_t unknown000[0x70];
    NiTransform m_kWorld;
    uint8_t unknown0B0[0xB0];
    NiFrustum m_kViewFrustum;
};

namespace BSPreCulledObjects
{
    bool QEnabled();
}

struct BSCompoundFrustum;

class CullingJob
{
public:
    class BatchCull
    {
    public:
        static void BatchCullP1Arena(void* apData);
    };
};

class BSCuller
{
    friend class CullingJob::BatchCull;

private:
    void ProcessCompoundFrustum(bool abFlag);
    void ProcessVectorFrustum(bool abFlag);

public:
    DirectX::XMFLOAT4A kPlanes[6];
    uint8_t unknown060[0x3A00];
    BSCompoundFrustum* pCompoundFrustum;
    unsigned int uiSize;
    uint8_t unknown3A6C[3];
    bool bIgnorePrecull;
};

struct BSCompoundFrustum
{
    uint8_t unknown000[0xC4];
    unsigned int uiNumOps;
};

struct SubGroupAlloc {};

template <class T, class Alloc, unsigned N>
struct BSTObjectArena : Alloc
{
    struct Page
    {
        T items[N];
        Page* next;
    };

    struct Iterator
    {
        Iterator(T* apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}
        Iterator(const Iterator& aRhs) : pPos(aRhs.pPos), pPage(aRhs.pPage) {}
        Iterator& operator=(const Iterator& aRhs)
        {
            pPos = aRhs.pPos;
            pPage = aRhs.pPage;
            return *this;
        }

        T* pPos;
        Page* pPage;

        bool operator==(const Iterator& aRhs) const { return pPos == aRhs.pPos; }
        bool operator!=(const Iterator& aRhs) const { return pPos != aRhs.pPos; }

        Iterator& operator++()
        {
            ++pPos;
            if (pPos >= pPage->items + N) {
                pPage = pPage->next;
                if (pPage)
                    pPos = pPage->items;
            }
            return *this;
        }
    };

    Iterator End() const
    {
        T* pos = reinterpret_cast<T*>(pCurrAddPos);
        if (pCurr && pos >= pCurr->items + N && pCurr->next)
            pos = pCurr->next->items;
        return Iterator(pos, 0);
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

typedef BSTObjectArena<BSCuller, SubGroupAlloc, 1> SubGroupArena;

// Partial layout: one sub group's cullers.
struct SubGroup
{
    SubGroupArena kCullers;
    uint8_t unknown038[8];
};

typedef BSTObjectArena<SubGroup, SubGroupAlloc, 16> GroupArena;

// Partial layout.
struct ArenaOwner
{
    uint8_t unknown000[0x60];
    GroupArena kArena;
};

// Partial layout: the job data shared by the arena cull jobs.
struct ArenaCullData
{
    ArenaOwner* pOwner;
    const NiCamera* pCamera;
    const NiPlane* pPlanes;
    void* unknown018;
    GroupArena::Iterator kGroupIter;
    GroupArena::Iterator kGroupEnd;
    SubGroupArena::Iterator kCullerIter;
    SubGroupArena::Iterator kCullerEnd;
    long lLock;
};

// src: PC_PDB_2019 0x141cd0ce0
void CullingJob::BatchCull::BatchCullP1Arena(void* apData)
{
    ArenaCullData* pData = static_cast<ArenaCullData*>(apData);
    DirectX::XMFLOAT4A f4planes[6];
    bool bPlanes = false;

    if (pData->pCamera) {
        NiFrustumPlanes kcamplanes;
        kcamplanes.Set(pData->pCamera->m_kViewFrustum, pData->pCamera->m_kWorld);
        bPlanes = true;
        for (int i = 0; i < 6; ++i)
            f4planes[i] = reinterpret_cast<const DirectX::XMFLOAT4A&>(kcamplanes.m_akCullingPlanes[i]);
    }

    if (pData->pPlanes) {
        for (int i = 0; i < 6; ++i)
            _mm_store_ps(&f4planes[i].x, _mm_loadu_ps(&pData->pPlanes[i].m_kNormal.x));
        bPlanes = true;
    }

    for (;;) {
        if (_InterlockedIncrement(&pData->lLock) == 1) {

        if (!pData->kGroupIter.pPos) {
            pData->kGroupIter = pData->pOwner->kArena.Begin();
            pData->kGroupEnd = pData->pOwner->kArena.End();
            pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
            pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
        } else if (pData->kCullerIter == pData->kCullerEnd && pData->kGroupIter != pData->kGroupEnd) {
            if (++pData->kGroupIter != pData->kGroupEnd) {
                pData->kCullerIter = pData->kGroupIter.pPos->kCullers.Begin();
                pData->kCullerEnd = pData->kGroupIter.pPos->kCullers.End();
            }
        }

        BSCuller* pCuller = pData->kCullerIter.pPos;
        if (pCuller == pData->kCullerEnd.pPos) {
            _InterlockedDecrement(&pData->lLock);
            return;
        }
        ++pData->kCullerIter;
        _InterlockedDecrement(&pData->lLock);

        if (bPlanes) {
            for (int i = 0; i < 6; ++i)
                _mm_store_ps(&pCuller->kPlanes[i].x, _mm_load_ps(&f4planes[i].x));
        }

        if (pCuller->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || pCuller->bIgnorePrecull)) {
            if (pCuller->pCompoundFrustum && pCuller->pCompoundFrustum->uiNumOps != 0)
                pCuller->ProcessCompoundFrustum(false);
            else
                pCuller->ProcessVectorFrustum(false);
        }
        } else {
            _InterlockedDecrement(&pData->lLock);
        }
    }
}
}   // namespace ns_CullingJob_BatchCull_BatchCullP1Arena
#pragma pop_macro("NDEBUG")
