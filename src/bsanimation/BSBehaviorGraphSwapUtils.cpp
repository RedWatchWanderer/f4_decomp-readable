// Functions of bsanimation/BSBehaviorGraphSwapUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <atomic>
#include "MemoryManager.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x1416fcb70
namespace ns_BSBehaviorGraphSwapUtils_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_StateMachineDefaultConstruction[];
extern void* BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
void* StateMachineDefaultConstruction_ctor(void*);

void BSBehaviorGraphSwapUtils_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction == 0)
    {
        BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = StateMachineDefaultConstruction_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_StateMachineDefaultConstruction);
    }
}
}   // namespace ns_BSBehaviorGraphSwapUtils_InitSDM

// @f4 0x1416fcba0
namespace ns_BSBehaviorGraphSwapUtils_KillSDM {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;

void BSBehaviorGraphSwapUtils_KillSDM()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = 0;
    return;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_KillSDM

// @f4 0x1416fcbe0
namespace ns_BSBehaviorGraphSwapUtils_GetTemplateStateMachine {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;

unsigned __int64 BSBehaviorGraphSwapUtils_GetTemplateStateMachine()
{

	return BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction + 8;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_GetTemplateStateMachine

// @f4 0x1416fcc00
namespace ns_BSBehaviorGraphSwapUtils_OncePerLoadSetUpBehaviorGraphSwap {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern Object* BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
extern unsigned char BehaviorGraphSwapSetupFunctor_vftable[];
void BShkbUtils_GraphInspection(void*, void*, void*);

void BSBehaviorGraphSwapUtils_OncePerLoadSetUpBehaviorGraphSwap(void* apArg1)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m0 = BehaviorGraphSwapSetupFunctor_vftable;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp.m8 = &BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction->m8;
    tmp.m10 = 0;
    BShkbUtils_GraphInspection(&tmp2, apArg1, &tmp);
}
}   // namespace ns_BSBehaviorGraphSwapUtils_OncePerLoadSetUpBehaviorGraphSwap

// @f4 0x1416fcc70
namespace ns_BSBehaviorGraphSwapUtils_InitializeBehaviorSwapForInstance {
struct StackObj20
{
    float m0; // +0x0
    int m4; // +0x4
    uint8_t m8;
    uint8_t m8_hi; // +0x8
    unsigned char ma; // +0xa
    uint8_t mb;
    uint8_t mb_hi; // +0xb
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
};

extern unsigned char BehaviorGraphSwapInstanceInitializationFunctor_vftable[];
void BShkbUtils_GraphInspection(void*, void*, void*);

int BSBehaviorGraphSwapUtils_InitializeBehaviorSwapForInstance(void* apArg1, void* apArg2)
{
    StackObj30 tmp;
    StackObj20 tmp2;
    tmp.m8 = apArg2;
    tmp2.m0 = 0.0f;
    tmp2.m4 = 0x1010100;
    tmp2.m8 = 0x0; tmp2.m8_hi = 0x1;
    tmp2.mb = 0x0; tmp2.mb_hi = 0x0;
    tmp2.ma = 1;
    tmp.m0 = BehaviorGraphSwapInstanceInitializationFunctor_vftable;
    tmp.m10 = 0;
    BShkbUtils_GraphInspection(&tmp2, apArg1, &tmp);
    return tmp.m10;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_InitializeBehaviorSwapForInstance

// @f4 0x1416fccd0
namespace ns_BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState {
struct Target;
struct Registry;

// What the registry holds about a target.
struct Entry;

Entry* hkbBehaviorGraph_getNodeClone(Target* target, Registry* registry);

// The registry sits 0x150 bytes into the object the global points to.
struct RegistryOwner {
    uint64_t unk000;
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
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    Registry* GetRegistry() { return reinterpret_cast<Registry*>(&registry); }
    uint64_t registry;
};

extern RegistryOwner* BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;

// Something with a target that may be registered.
struct TargetHolder {
    bool BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState() const;

    Entry* FindEntry() const
    {
        if (target) {
            return hkbBehaviorGraph_getNodeClone(target, BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction->GetRegistry());
        }
        return 0;
    }

    uint64_t unk00;
    uint64_t unk08;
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
    Target* target;
};

// Whether the holder has a target that the registry knows.
bool TargetHolder::BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState() const
{
    return FindEntry() != 0;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_IsCharacterInReferencePoseState

// @f4 0x1416fcd20
namespace ns_BSBehaviorGraphSwapUtils_GetIDForContext {
struct SubgraphIdentifier // src: PC_PDB_2019 0x1416fcd20
{
    unsigned __int64 ulIdentifier; // 0x0
};

struct BehaviorGraphProjectData // src: PDB 1.10.155
{
    char pad00[0x138];
    SubgraphIdentifier Identifier; // 0x138
};

struct hkbBehaviorGraphInfo
{
    char pad00[0x30];
    unsigned __int64 m_userData; // 0x30
};

struct AnimationGraph : hkbBehaviorGraphInfo
{
    char pad38[0x338];
    BehaviorGraphProjectData* pProjectDBData; // 0x370
};

struct hkbCharacterInfo
{
    char pad00[0x80];
    hkbBehaviorGraphInfo* rootBehavior; // 0x80
};

struct hkbContext
{
    hkbCharacterInfo* m_character;          // 0x0
    hkbBehaviorGraphInfo* m_rootBehavior;   // 0x8
    hkbBehaviorGraphInfo* m_behavior;       // 0x10
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
extern "C" SubgraphIdentifier EmptyIdentifierSC_BSBehaviorGraphSwapUtils;

hkbBehaviorGraphInfo* BShkbAnimationGraphHelpers_GetGraphFromContext(const hkbContext& arContext);
bool BSBehaviorGraphSwapSingleton_GetSubGraphID(void* instance, AnimationGraph* graph, void* userData, SubgraphIdentifier& out);

namespace BSBehaviorGraphSwapUtils
{
bool GetIDForContext(const hkbContext& arContext, SubgraphIdentifier& arIdentifier) // src: PC_PDB_2019 0x1416fcd20
{
    hkbBehaviorGraphInfo* graphFromContext = BShkbAnimationGraphHelpers_GetGraphFromContext(arContext);
    AnimationGraph* v5 = static_cast<AnimationGraph*>(graphFromContext);

    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (graphFromContext)
    {
        hkbBehaviorGraphInfo* m_behavior = arContext.m_behavior;
        hkbBehaviorGraphInfo* m_rootBehavior = arContext.m_rootBehavior;
        BehaviorGraphProjectData*& pProjectDBData = v5->pProjectDBData;

        if (!m_rootBehavior)
            m_rootBehavior = arContext.m_character->rootBehavior;

        if (m_behavior != m_rootBehavior && m_behavior)
        {
            if (m_behavior->m_userData)
            {
                std::atomic_signal_fence(std::memory_order_seq_cst);
                AnimationGraph*& t0 = v5;
                AnimationGraph*& t2 = t0;
                return BSBehaviorGraphSwapSingleton_GetSubGraphID(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton, t2, (void*)m_behavior->m_userData, arIdentifier);
            }
        }

        arIdentifier = pProjectDBData ? pProjectDBData->Identifier : EmptyIdentifierSC_BSBehaviorGraphSwapUtils;
        return true;
    }
    return false;
}

}
}   // namespace ns_BSBehaviorGraphSwapUtils_GetIDForContext

// @f4 0x1416fcde0
namespace ns_BSBehaviorGraphSwapUtils_ConvertFromSubGraphIDToHandle {
struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

struct SubgraphHandle
{
    uint64_t ulHandle;
};

extern SubgraphHandle* SubgraphHandle_ctor_uint64(SubgraphHandle* result, uint64_t value);

class BSBehaviorGraphSwapUtils
{
public:
    static bool ConvertFromSubGraphIDToHandle(SubgraphIdentifier const& arulIdentifier, SubgraphHandle& arHandle);
};

// src: PC_PDB_2019 0x1416fcde0
bool BSBehaviorGraphSwapUtils::ConvertFromSubGraphIDToHandle(SubgraphIdentifier const& arulIdentifier, SubgraphHandle& arHandle)
{
    uint64_t value = arulIdentifier.ulIdentifier;
    bool valid = value != 0;
    uint64_t converted = valid ? ~value : 0;
    SubgraphHandle handle;
    SubgraphHandle* result = SubgraphHandle_ctor_uint64(&handle, converted);
    uint64_t resultValue = result->ulHandle;
    arHandle.ulHandle = resultValue;
    return resultValue != 0;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_ConvertFromSubGraphIDToHandle

// @f4 0x1416fce30
namespace ns_BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID {
struct Handle {
    uint64_t value;
};

Handle* SubgraphIdentifier_ctor_uint64(Handle* result, uint64_t key);

bool BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID(const uint64_t* self, uint64_t* out)
{
    uint64_t key = *self;
    Handle handle;
    uint64_t arg = key ? ~key : 0;
    uint64_t value = SubgraphIdentifier_ctor_uint64(&handle, arg)->value;
    *out = value;
    return value != 0;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_ConvertFromSubGraphHandleToID

// @f4 0x1416fce90
namespace ns_BSBehaviorGraphSwapUtils_lambda_037d895b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSBehaviorGraphSwapUtils_lambda_037d895b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_lambda_037d895b_operator_call

// @f4 0x1416fcf20
namespace ns_BSBehaviorGraphSwapUtils_lambda_d3ba6af6_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSBehaviorGraphSwapUtils_lambda_d3ba6af6_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_lambda_d3ba6af6_operator_call

// @f4 0x1416fcf70
namespace ns_BSBehaviorGraphSwapUtils_lambda_d3ba6af6_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSBehaviorGraphSwapUtils_lambda_d3ba6af6_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSBehaviorGraphSwapUtils_lambda_d3ba6af6_helper_func_cdecl

// @f4 0x1416fd050
namespace ns_StateMachineDefaultConstruction_ctor {
void hkbStateMachine_ctor(void* self) throw();
void hkbReferencePoseGenerator_ctor(void* self) throw();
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

extern Machine* BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;

Machine* StateMachineDefaultConstruction_ctor(Machine* self)
{
    BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = self;
    hkbStateMachine_ctor(self->graph);
    hkbReferencePoseGenerator_ctor(self->state);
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

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
unsigned __int64 hkbGenerator_dtor(void*);
unsigned __int64 hkbStateMachine_dtor(void*);

void StateMachineDefaultConstruction_dtor(Object* apThis)
{
	unsigned __int64 r0 = hkbGenerator_dtor(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = hkbStateMachine_dtor(&apThis->k8);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = 0;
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

extern BehaviorGraphManager* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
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
            BSBehaviorGraphSwapSingleton_InitializeGraphSwapData(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton, graph, functor->instance, context);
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
extern void* BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
void* hkbStateMachine_dtor(void*);
void* hkbGenerator_dtor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* StateMachineDefaultConstruction_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    hkbGenerator_dtor(&apArg1->m150, apArg2);
    hkbStateMachine_dtor(&apArg1->m8);
    BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = 0;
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

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
unsigned __int64 hkbGenerator_dtor(void*);
unsigned __int64 hkbStateMachine_dtor(void*);

void BSTSingletonSDMOpStaticBuffer_StateMachineDefaultConstruction_Destroy(Object* apThis)
{
	unsigned __int64 r0 = hkbGenerator_dtor(&apThis->k150);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = hkbStateMachine_dtor(&apThis->k8);
	unsigned __int64 v1 = r1;
	BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_StateMachineDefaultConstruction_Destroy

// @f4 0x1416fd3a0
namespace ns_BSTSingletonSDM_InitSDM_StateMachineDefaultConstruction {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_StateMachineDefaultConstruction[];
extern void* BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
void* StateMachineDefaultConstruction_ctor(void*);

void BSTSingletonSDM_InitSDM_StateMachineDefaultConstruction()
{
    if (BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction == 0)
    {
        BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = StateMachineDefaultConstruction_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_StateMachineDefaultConstruction);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_StateMachineDefaultConstruction

// @f4 0x1416fd3d0
namespace ns_BSTSingletonSDMBase_InitSDM_StateMachineDefaultConstruction {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_StateMachineDefaultConstruction[];
extern void* BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
void* StateMachineDefaultConstruction_ctor(void*);

void BSTSingletonSDMBase_InitSDM_StateMachineDefaultConstruction()
{
    if (BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction == 0)
    {
        BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = StateMachineDefaultConstruction_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_StateMachineDefaultConstruction);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_StateMachineDefaultConstruction

// @f4 0x1416fd400
namespace ns_BSTSingletonSDM_KillSDM_StateMachineDefaultConstruction {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;

void BSTSingletonSDM_KillSDM_StateMachineDefaultConstruction()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = 0;
    return;
}
}   // namespace ns_BSTSingletonSDM_KillSDM_StateMachineDefaultConstruction

// @f4 0x1416fd440
namespace ns_BSTSingletonSDMBase_KillSDM_StateMachineDefaultConstruction {
uint64_t hkbGenerator_dtor(uint64_t);
uint64_t hkbStateMachine_dtor(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;

void BSTSingletonSDMBase_KillSDM_StateMachineDefaultConstruction()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction;
    if (value1 == 0) {
        return;
    }
    hkbGenerator_dtor(value1 + 0x150);
    hkbStateMachine_dtor(value1 + 0x8);
    BSTSingletonSDMBase_pinstanceS_StateMachineDefaultConstruction = 0;
    return;
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_StateMachineDefaultConstruction

// @f4 0x142ae0fd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils

// @f4 0x142ae0fe0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapUtils {
extern unsigned char EmptyIdentifierSC_BSBehaviorGraphSwapUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSBehaviorGraphSwapUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSBehaviorGraphSwapUtils

// @f4 0x142bfc880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSBehaviorGraphSwapUtils
