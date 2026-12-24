// Functions of bsanimation/BSBehaviorGraphSwapUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416fd050
namespace ns_StateMachineDefaultConstruction_ctor {
void hkbStateMachine_ctor_void(void* self) throw();
void hkbReferencePoseGenerator_ctor_void(void* self) throw();
void hkbStateMachine_addState(void* self, void* a, void* b, void* c) throw();
void hkStringPtr_set(void* self, const char* name, int value) throw();

struct Machine
{
    char pad00[8];
    char graph[0x38];       // 0x08
    char name[8];           // 0x40
    uint16_t id;            // 0x48
    char pad4a[0xcf - 0x4a];
    uint8_t flag;           // 0xcf
    char padd0[0x150 - 0xd0];
    char state[8];          // 0x150
};

extern Machine* BSTSingletonSDMBase_pinstanceS_330;

Machine* StateMachineDefaultConstruction_ctor(Machine* self)
{
    BSTSingletonSDMBase_pinstanceS_330 = self;
    hkbStateMachine_ctor_void(self->graph);
    hkbReferencePoseGenerator_ctor_void(self->state);
    self->flag = 0;
    hkbStateMachine_addState(self->graph, 0, self->state, 0);
    self->id = 0x7f;
    hkStringPtr_set(self->name, "SwapTemplateState", -1);
    return self;
}
}   // namespace ns_StateMachineDefaultConstruction_ctor

// @f4 0x1416fd130
namespace ns_StateMachineDefaultConstruction_dtor {
struct Object;

struct Member8_Object
{
	char data[0x148];
};

struct Member150_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member150_Object k150;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_330;
unsigned __int64 hkbGenerator_dtor(void*);
unsigned __int64 hkbStateMachine_dtor(void*);

void StateMachineDefaultConstruction_dtor(Object* apThis)
{
	unsigned __int64 r0 = hkbGenerator_dtor(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = hkbStateMachine_dtor(&apThis->k8);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_330 = 0;
}
}   // namespace ns_StateMachineDefaultConstruction_dtor

// @f4 0x1416fd190
namespace ns_BehaviorGraphSwapInstanceInitializationFunctor_operator_call {
struct BehaviorGraph;
struct BehaviorGraphManager;
struct BehaviorGraphContext;
struct BehaviorGraphInstance;

struct BehaviorGraphSwapInstanceInitializationFunctor
{
    const void* dispatch;
    BehaviorGraphInstance* instance;
    bool initialized;
};

struct GraphNode
{
    uint8_t nodeState[0x43];
    uint8_t type;
};

extern BehaviorGraphManager* BSTSingletonSDMBase_pinstanceS_100;
BehaviorGraph* BShkbAnimationGraphHelpers_GetGraphFromContext(BehaviorGraphContext* context);
void BSBehaviorGraphSwapSingleton_InitializeGraphSwapData(BehaviorGraphManager* manager, BehaviorGraph* graph,
                   BehaviorGraphInstance* instance, BehaviorGraphContext* context);

void BehaviorGraphSwapInstanceInitializationFunctor_operator_call(BehaviorGraphSwapInstanceInitializationFunctor* functor,
                   BehaviorGraphContext* context, const GraphNode* node)
{
    if (!functor->initialized && node->type == 0x16) {
        functor->initialized = true;
        BehaviorGraph* graph = BShkbAnimationGraphHelpers_GetGraphFromContext(context);
        if (graph)
            BSBehaviorGraphSwapSingleton_InitializeGraphSwapData(BSTSingletonSDMBase_pinstanceS_100, graph, functor->instance, context);
    }
}
}   // namespace ns_BehaviorGraphSwapInstanceInitializationFunctor_operator_call

// @f4 0x1416fd1e0
namespace ns_BehaviorGraphSwapSetupFunctor_operator_call {
void BehaviorGraphSwapSetupFunctor_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3 + 0x43);
    if (!(value1 != 0x16)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        *reinterpret_cast<uint64_t*>(arg3 + 0x90) = value2;
        *reinterpret_cast<uint8_t*>(arg1 + 0x10) = 1;
    }
}
}   // namespace ns_BehaviorGraphSwapSetupFunctor_operator_call

// @f4 0x1416fd200
namespace ns_BehaviorGraphSwapInstanceInitializationFunctor_scalar_deleting_dtor {
// Globals bound by address in the shared data map.
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* registry, void* state);
void MemoryManager_Deallocate(void* registry, void* instance, uint32_t flags);

namespace BShkbUtils {

// Graph inspection callback functor.  src: RTTI (class key and vtable)
struct GraphInspectionFunctor {
    virtual void Inspect() = 0;

    GraphInspectionFunctor(uint32_t flags);
};

GraphInspectionFunctor::GraphInspectionFunctor(uint32_t flags) {
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}

} // namespace BShkbUtils
}   // namespace ns_BehaviorGraphSwapInstanceInitializationFunctor_scalar_deleting_dtor

// @f4 0x1416fd250
namespace ns_BehaviorGraphSwapSetupFunctor_scalar_deleting_dtor {
// `anonymous namespace'::BehaviorGraphSwapSetupFunctor::`scalar deleting destructor'  // src: PDB 1.10.155

extern const unsigned char BShkbUtils_GraphInspectionFunctor_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* param1, void* param2);
extern "C" void MemoryManager_Deallocate(void* param1, void* param2, bool param3);

struct BehaviorGraphSwapSetupFunctor {
  const unsigned char* vftable;
};

BehaviorGraphSwapSetupFunctor* BehaviorGraphSwapSetupFunctor_scalar_deleting_dtor(BehaviorGraphSwapSetupFunctor* thisObj, char deleteFlag) {
  thisObj->vftable = BShkbUtils_GraphInspectionFunctor_vftable;
  if ((deleteFlag & 1) != 0) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisObj, false);
  }
  return thisObj;
}
}   // namespace ns_BehaviorGraphSwapSetupFunctor_scalar_deleting_dtor

// @f4 0x1416fd2a0
namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (slot 0 of BShkbUtils::SearchAllStateMachineChildrenFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BShkbUtils::SearchAllStateMachineChildrenFunctor* object, unsigned int flags)
{
    object->BShkbUtils::SearchAllStateMachineChildrenFunctor::~SearchAllStateMachineChildrenFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BShkbUtils_SearchAllStateMachineChildrenFunctor_scalar_deleting_dtor

// @f4 0x1416fd2f0
namespace ns_StateMachineDefaultConstruction_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x147];
    unsigned char m150; // +0x150
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_330;
void* hkbStateMachine_dtor(void*);
void* hkbGenerator_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* StateMachineDefaultConstruction_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkbGenerator_dtor(&apArg1->m150, apArg2);
    hkbStateMachine_dtor(&apArg1->m8);
    BSTSingletonSDMBase_pinstanceS_330 = 0;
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
}   // namespace ns_StateMachineDefaultConstruction_scalar_deleting_dtor

// @f4 0x1416fd370
namespace ns_BSTSingletonSDMOpStaticBuffer_StateMachineDefaultConstruction_Destroy {
struct Object;

struct Member8_Object
{
	char data[0x148];
};

struct Member150_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member150_Object k150;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_330;
unsigned __int64 hkbGenerator_dtor(void*);
unsigned __int64 hkbStateMachine_dtor(void*);

void BSTSingletonSDMOpStaticBuffer_StateMachineDefaultConstruction_Destroy(Object* apThis)
{
	unsigned __int64 r0 = hkbGenerator_dtor(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = hkbStateMachine_dtor(&apThis->k8);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_330 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_StateMachineDefaultConstruction_Destroy

// @f4 0x1416fd3a0
namespace ns_BSTSingletonSDM_InitSDM_BSBehaviorGraphSwapUtils {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_206[];
extern void* BSTSingletonSDMBase_pinstanceS_330;
void* StateMachineDefaultConstruction_ctor(void*);

void BSTSingletonSDM_InitSDM_BSBehaviorGraphSwapUtils()
{
    if (BSTSingletonSDMBase_pinstanceS_330 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_330 = StateMachineDefaultConstruction_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_206);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BSBehaviorGraphSwapUtils

// @f4 0x1416fd3d0
namespace ns_BSTSingletonSDMBase_InitSDM_BSBehaviorGraphSwapUtils {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_206[];
extern void* BSTSingletonSDMBase_pinstanceS_330;
void* StateMachineDefaultConstruction_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSBehaviorGraphSwapUtils()
{
    if (BSTSingletonSDMBase_pinstanceS_330 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_330 = StateMachineDefaultConstruction_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_206);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSBehaviorGraphSwapUtils

// @f4 0x1416fd400
namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapUtils {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_330;

void BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapUtils()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_330;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    BSTSingletonSDMBase_pinstanceS_330 = 0;
    return;
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSBehaviorGraphSwapUtils

// @f4 0x1416fd440
namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapUtils {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_330;

void BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapUtils()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_330;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    BSTSingletonSDMBase_pinstanceS_330 = 0;
    return;
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSBehaviorGraphSwapUtils
