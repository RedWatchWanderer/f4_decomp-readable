// Functions of bsanimation/AnimationSpeedInformationUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141884030
namespace ns_AnimationSpeedInformationUtils_CleanUpSubgraphFromSpeedInformation {
class hkbNode
{
public:
    uint8_t pad00[0x30];
    uint64_t m_flags;
    uint8_t pad38[0xb];
    uint8_t m_type;
};

class hkbGenerator
{
public:
    uint8_t pad00[0x100];
};

class hkbBehaviorGraph : public hkbGenerator
{
};

struct BSTObjectArenaScrapAlloc;
template <class T> struct BSTScrapSet { struct Entry; };

template <class K, class V, class E, class A, int N, int M> class BSTBTreePolicy
{
public:
    uint64_t data[6];
};

template <class T, class A, int N> class BSTObjectArena
{
public:
    uint64_t data[8];
};

namespace BShkbUtils {
class GraphTraverser
{
public:
    BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32> arena;
    BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> visited;
};
}

extern "C" void BShkbUtils_GraphTraverser_ctor(BShkbUtils::GraphTraverser* traverser, int flags, hkbNode* root);
extern "C" hkbNode* BShkbUtils_GraphTraverser_Next(BShkbUtils::GraphTraverser* traverser);
extern "C" void BSTBTreePolicy_dtor_BShkbAnimationGraph(BSTBTreePolicy<hkbNode*, hkbNode*, BSTScrapSet<hkbNode*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>* policy);
extern "C" void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(BSTObjectArena<hkbNode*, BSTObjectArenaScrapAlloc, 32>* arena);

namespace AnimationSpeedInformationUtils {
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot);

// src: PC_PDB_2019 0x141884030
void CleanUpSubgraphFromSpeedInformation(hkbBehaviorGraph& arSubGraphRoot)
{
    BShkbUtils::GraphTraverser traverser;
    BShkbUtils_GraphTraverser_ctor(&traverser, 4, (hkbNode*)&arSubGraphRoot);
    for (hkbNode* node = BShkbUtils_GraphTraverser_Next(&traverser); node; node = BShkbUtils_GraphTraverser_Next(&traverser))
    {
        if (node->m_type == 8)
            node->m_flags &= ~4ULL;
    }
    BSTBTreePolicy_dtor_BShkbAnimationGraph(&traverser.visited);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&traverser.arena);
}
}
}   // namespace ns_AnimationSpeedInformationUtils_CleanUpSubgraphFromSpeedInformation

// @f4 0x1418840b0
namespace ns_lambda_86f5e395_operator_call {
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
bool lambda_86f5e395_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_86f5e395_operator_call

// @f4 0x141884140
namespace ns_lambda_a7136321_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_a7136321_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_a7136321_operator_call

// @f4 0x141884190
namespace ns_lambda_a7136321_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a7136321_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_a7136321_helper_func_cdecl

// @f4 0x141884220
namespace ns_StateMachineSpeedInformationInitializationFunctor_operator_call {
bool AnimationSpeedInformation_GetContourForStateMachine(uint8_t *, uint8_t *, uint8_t *);
void BShkbUtils_CreateBehaviorPrependedName(uint8_t *, uint8_t *, uint8_t *);
bool BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call(uint8_t *, uint8_t *, uint8_t *, uint8_t *, uint8_t *);
uint64_t BSFixedString_ctor_char(uint8_t *, char *);
void BSFixedString_dtor(uint8_t *);

inline void decref_25(int * v1, uint64_t * home_8)
{
    if (_InterlockedDecrement((long *)&*v1) == 0) {
        (*(void (**)(uint64_t *, uint64_t))*home_8)(home_8,1);
    }
}

bool StateMachineSpeedInformationInitializationFunctor_operator_call(uint8_t *a1,uint8_t *a2, uint8_t *a3,uint8_t *a4, uint8_t *a5)
{
    int *v1;
    bool v2;
    uint8_t *v3;
    char *v4;
    uint64_t *home_8;
    uint64_t home_10;
    struct { uint8_t f0[264]; char *f1; uint32_t f2; } m_s138;

    m_s138.f1 = (char *)0x0;
    m_s138.f2 = 0;
    BShkbUtils_CreateBehaviorPrependedName (*(uint8_t **)(a2 + 0x10),(uint8_t *)(a3 + 0x38),m_s138.f0);
    v4 = "";
    if (m_s138.f1 != (char *)0x0) {
        v4 = m_s138.f1;
    }
    home_8 = (uint64_t *)0x0;
    v3 = (uint8_t *)BSFixedString_ctor_char((uint8_t *)(&home_10),v4);
    v2 = AnimationSpeedInformation_GetContourForStateMachine (*(uint8_t **)(a1 + 8),v3, (uint8_t *) &home_8);
    BSFixedString_dtor((uint8_t *)(&home_10));
    if (v2) {
        *(uint64_t *)(a3 + 0x30) = *(uint64_t *)(a3 + 0x30) | 4;
    }
    v2 = BShkbUtils_SearchAllStateMachineChildrenFunctor_operator_call(a1,a2,a3,a4,a5);
    if (home_8 != (uint64_t *)0x0) {
        v1 = (int *)(home_8 + 1);
        decref_25(v1, home_8);
    }
    return v2;
}
}   // namespace ns_StateMachineSpeedInformationInitializationFunctor_operator_call

// @f4 0x141884310
namespace ns_StateMachineSpeedInformationInitializationFunctor_scalar_deleting_dtor {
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

// src: RTTI (.?AVStateMachineSpeedInformationInitializationFunctor@?A0xbf325e0c@@; in an anonymous namespace in the original)
class StateMachineSpeedInformationInitializationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
public:
    virtual ~StateMachineSpeedInformationInitializationFunctor() {}
};

// src: RTTI (slot 0 of StateMachineSpeedInformationInitializationFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(StateMachineSpeedInformationInitializationFunctor* object, unsigned int flags)
{
    object->StateMachineSpeedInformationInitializationFunctor::~StateMachineSpeedInformationInitializationFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_StateMachineSpeedInformationInitializationFunctor_scalar_deleting_dtor
