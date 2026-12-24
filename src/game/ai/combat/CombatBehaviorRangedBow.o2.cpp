// Functions of game/ai/combat/CombatBehaviorRangedBow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <atomic>
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x14118a030
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorRangedBow {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorRangedBow(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorRangedBow

// @f4 0x14118a0d0
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorRangedBow {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorRangedBow(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorRangedBow

// @f4 0x14118a130
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorRangedBow {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorRangedBow();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::CombatStaticBlackboardMemberArray_dtor_CombatBehaviorRangedBow()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorRangedBow

// @f4 0x14118a1f0
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorRangedBow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextBow@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorRangedBow

// @f4 0x14118a250
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorRangedBow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextBow;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorRangedBow

// @f4 0x14118a2b0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorRangedBow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorRangedBow

// @f4 0x14118a310
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRangedBow {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBowAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorRangedBow

// @f4 0x14118a370
namespace ns_CombatBehaviorContextBow_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextBow_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextBow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextBow_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextBow_scalar_deleting_dtor

// @f4 0x14118a3d0
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Abort {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_CombatBehaviorContextBow_Abort();
    void CombatBehaviorContext_CombatBehaviorContextBow_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_CombatBehaviorContextBow_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_CombatBehaviorContextBow_Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Abort

// @f4 0x14118a440
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextBow_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextBow_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Abort

// @f4 0x14118a450
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Abort

// @f4 0x14118a480
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorRangedBow {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorRangedBow(Obj* self, int a) { memset_2(self->m_arr, 0, a); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorRangedBow

// @f4 0x14118a490
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorRangedBow {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorRangedBow()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorRangedBow

// @f4 0x14118a4a0
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Enter {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextBow_Enter()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Enter

// @f4 0x14118a4b0
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorRangedBow {
struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct IndexPair
{
    uint32_t first;
    uint32_t second;
};

struct Context;

struct Object
{
    Context* owner;
    IndexPair index;
};

struct Local
{
    uint64_t unk00;
    IndexPair pair;
};

struct Context
{
    uint8_t* buffer;
    uint32_t unk08;
    uint32_t offset;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t count;
    uint32_t unk11c;
    uint64_t unk120;
    Context* self;
    IndexPair index;
    uint64_t unk138;
    uint64_t unk140;
    uint32_t flag;
};

void CombatBehaviorStack_Allocate_CombatBehaviorRangedBow(Context* context, void* out, uint64_t* source);
void CombatBehaviorStack_CheckBuffer(void*,uint32_t);
void CombatBehaviorThread_Descend_u_int(Context* context, int unused);

void CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorRangedBow(Source* source, Context* context)
{
    Local local;
    CombatBehaviorStack_Allocate_CombatBehaviorRangedBow(context, &local, &source->unk28);

    uint32_t newOffset = context->offset + 0x10;
    CombatBehaviorStack_CheckBuffer((void*)context, newOffset);
    uint32_t oldOffset = (&context->offset)[0];
    context->offset = newOffset;

    Object* pair = (Object*)((&context->buffer)[0] + oldOffset);
    pair->owner = context->self;
    pair->index = context->index;

    uint32_t count = context->count;
    context->self = context;
    local.pair.first = count - 1;
    context->index = local.pair;

    if (context->flag != 1)
        CombatBehaviorThread_Descend_u_int(context, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorRangedBow

// @f4 0x14118a660
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorRangedBow {
// src: PDB 1.10.155 - CombatBehaviorThread and its nested stack/context types
struct CombatBehaviorThread;

struct ObjectPtr
{
    CombatBehaviorThread* pThread; // 0x0
    uint32_t uiStackIndex;         // 0x8
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;      // 0x0
    uint32_t uiBufferSize; // 0x8
    uint32_t uiSize;       // 0xc
};

struct CombatBehaviorThread
{
    CombatBehaviorStack stack;    // 0x000
    char stackFrameArray[0x108];  // 0x010
    uint32_t frameCount;          // 0x118
    uint32_t uiStackPosition;     // 0x11c
    char pad120[8];               // 0x120
    ObjectPtr contextPtr;         // 0x128
    char pad138[0x10];            // 0x138
    uint32_t eStatus;             // 0x148
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);     // CheckBuffer
extern "C" void CombatBehaviorThread_Descend_u_int(CombatBehaviorThread* thread, int childIndex);  // Descend

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::EnterContext  // src: PDB 1.10.155
extern "C" void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorRangedBow(void* /*this*/, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->stack, newSize);

    uint32_t oldSize = apThread->stack.uiSize;
    apThread->stack.uiSize = newSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    ObjectPtr* dest = reinterpret_cast<ObjectPtr*>(reinterpret_cast<char*>(apThread->stack.pBuffer) + oldSize);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    dest->pThread = apThread->contextPtr.pThread;
    *reinterpret_cast<uint64_t*>(&dest->uiStackIndex) = *reinterpret_cast<uint64_t*>(&apThread->contextPtr.uiStackIndex);

    uint32_t frameIndex = apThread->frameCount - 1;
    ObjectPtr newContext;
    newContext.pThread = apThread;
    newContext.uiStackIndex = frameIndex;
    apThread->contextPtr = newContext;

    if (apThread->eStatus != 1)
        CombatBehaviorThread_Descend_u_int(apThread, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorRangedBow

// @f4 0x14118a6f0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Exit {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextBow
{
public:
    ~CombatBehaviorContextBow();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 16;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct StackFrameArray_14118a6f0
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    StackFrameArray_14118a6f0 StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14118a6f0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBow>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorContextBow>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Exit

// @f4 0x14118a770
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Exit {
class CombatBehaviorBowAttack;
extern void CombatBehaviorContextBow_LowerBow(CombatBehaviorBowAttack*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorBowAttack {
    unsigned char state[12];
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x14118a770
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    CombatBehaviorContextBow_LowerBow(reinterpret_cast<CombatBehaviorBowAttack*>(frames->stack.pBuffer + entries[current.index].stackOffset));
    apThread->stack.uiSize -= sizeof(CombatBehaviorBowAttack);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Exit

// @f4 0x14118a7d0
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend_void(ScrapStack* stack);
void CombatBehaviorThread_Abort(ScrapStack* stack);

void CombatBehaviorContext_CombatBehaviorContextBow_Fail(void* address)
{
    ScrapStack* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend_void(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_Fail

// @f4 0x14118a840
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorRangedBow {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorRangedBow(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorRangedBow

// @f4 0x14118a900
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_117;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_94[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedBow();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_117 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_117 = CombatBehaviorTreeNodeObjectBase_local_static_guard_117 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_94, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedBow);
    }
    return CombatBehaviorTreeNodeObjectBase_type_94;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetClassType

// @f4 0x14118aa00
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedBow {
struct Data {
    char pad00[0x18];
    uint32_t value;  // 18
};
// The object's data block.
Data* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(void* object);

// The 32-bit value at +0x18 of the object's data block.
uint32_t CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedBow(void* object)
{
    return BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(object)->value;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorRangedBow

// @f4 0x14118aa20
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_GetObjectExtraSize {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();

unsigned int CombatBehaviorContext_CombatBehaviorContextBow_GetObjectExtraSize()
{
	Result0* r0 = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();
	return (r0->u18 + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_GetObjectExtraSize

// @f4 0x14118aa40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_117;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_94[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedBow();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_117 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_117 = CombatBehaviorTreeNodeObjectBase_local_static_guard_117 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_94, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedBow);
    }
    return CombatBehaviorTreeNodeObjectBase_type_94;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_GetType

// @f4 0x14118abc0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Blob1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Member8_Blob2
{
	char data[0x8];
};

struct Blob2
{
	char pad00[0x8];
	Member8_Blob2 k8;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void AITimer_LoadGame(Blob2*, unsigned __int64);
void AITimeStamp_LoadGame(void*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0xc;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	v2->u0 = 0xff7fffff;
	v2->u4 = 0xff7fffff;
	v2->u8 = 0xff7fffff;
	}
	Blob2* v3 = (Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120);
	AITimer_LoadGame(v3, auiArg2);
	AITimeStamp_LoadGame(&v3->k8, auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_LoadGame

// @f4 0x14118ac40
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedBow {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorRangedBow(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorRangedBow(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorRangedBow

// @f4 0x14118ad70
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedBow();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_38;
extern uint32_t BSTSingletonImplicit_local_static_guard_44;
extern SingletonArray BSTSingletonImplicit_instance_38;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_38;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_38, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_38;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_44 & 1)) {
        BSTSingletonImplicit_local_static_guard_44 |= 1;
        BSTSingletonImplicit_instance_38.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedBow);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_38 = 2;
    }
    return &BSTSingletonImplicit_instance_38;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow

// @f4 0x14118ae60
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_SaveGame {
uint64_t CombatStaticBlackboard_SaveGame_CombatBehaviorRangedBow(uint64_t, uint64_t);
uint64_t BGSEquipIndex_SaveGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_SaveGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    CombatStaticBlackboard_SaveGame_CombatBehaviorRangedBow((static_cast<uint64_t>(value1) + value2), arg3);
    BGSEquipIndex_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x8, arg3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    return CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, value5);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_SaveGame

// @f4 0x14118aeb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_SaveGame {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimeStamp {
public:
    // AITimeStamp::SaveGame  // src: modding community (Buffout 4 PDB)
    void SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBowAttack {
public:
    AITimer aiTimer00;
    AITimeStamp aiTimeStamp08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorBowAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorBowAttack* object = thread->GetObject<CombatBehaviorBowAttack>();
    object->aiTimer00.SaveGame(buffer);
    object->aiTimeStamp08.SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_SaveGame

// @f4 0x14118aef0
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorRangedBow {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorRangedBow(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorRangedBow

// @f4 0x14118afc0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBowAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update(BehaviorThread* thread)
{
    CombatBehaviorBowAttack_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Update

// @f4 0x14118afd0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorRangedBow {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Bow_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorRangedBow
