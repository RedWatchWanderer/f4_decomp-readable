// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x141703590
namespace ns_BShkbUtils_LinkClipsAndSetupAnimationBindings {
// src: PC_PDB_2019 0x141703590
//
// BShkbUtils::LinkClipsAndSetupAnimationBindings: builds a resource loader over the caller's handle
// array, joins the project root with the project's animation path, hands everything to the clip
// loader, then reports the animation binding set's capability word.

extern char string_2[];

class hkbCharacter;
class hkbCharacterSetup;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;

// A fixed-length string: the characters live in the object, the pointer and the length follow them.
template <int N>
class BSStaticStringT
{
public:
    char          m_buffer[N];
    char          m_padToPointer[4];
    char*         m_pString;
    unsigned int  m_len;

    BSStaticStringT() : m_pString(0), m_len(0) {}

    char const* c_str() const { return m_pString ? m_pString : string_2; }
};

namespace FilePathUtilities
{
    bool Join(char const* apLeft, char const* apRight, BSStaticStringT<260>& arOut);
}

// The animation binding set: a reference-counted object whose capability word sits at 0x18.
class hkbAnimationBindingSet
{
public:
    char          m_pad00[0x18];
    unsigned int  m_field18;   // 0x18
};

// A project string entry. Its character pointer carries a low tag bit that the accessor strips.
class hkbProjectString
{
public:
    char   m_pad00[0x50];
    char*  m_pTaggedString;   // 0x50

    char const* GetText() const { return (char const*)((uintptr_t)m_pTaggedString & ~(uintptr_t)1); }
};

// The project data: the string entry table and the animation database entry the loader reads.
class hkbProjectData
{
public:
    char               m_pad00[0x20];
    hkbProjectString*  m_pStrings;   // 0x20
    char               m_pad28[0xb0 - 0x28];
    void*              m_pDBEntry;   // 0xb0
};

// The setup's animation database holder.
class hkbSetupDB
{
public:
    char   m_pad00[0xb0];
    void*  m_pDBEntry;   // 0xb0
};

// The character setup: the generator output/behavior graph pointers and the database holder.
class hkbCharacterSetup
{
public:
    char          m_pad00[0x20];
    void*         m_field20;   // 0x20
    char          m_pad28[0x38 - 0x28];
    void*         m_field38;   // 0x38
    hkbSetupDB*   m_pDB;       // 0x40
};

class hkbCharacter
{
public:
    char                    m_pad00[0x78];
    hkbCharacterSetup*      m_setup;              // 0x78
    hkbBehaviorGraph*       m_behaviorGraph;      // 0x80
    hkbProjectData*         m_projectData;        // 0x88
    hkbAnimationBindingSet* m_animationBindingSet; // 0x90

    hkbAnimationBindingSet* accessAnimationBindingSet();
};

// The caller's handle array and the annotation-to-event-id map: only their addresses are used here.
class BSTArrayHandles
{
public:
    char m_pad00[0x10];
};

class BSTHashMapEvents
{
public:
    char m_pad00[0x30];
};

// The resource loader: constructed in place, torn down before the result is returned.
extern "C" void* BSResourceAssetLoader_ctor_BShkbUtils(void* pThis, void* pHandles);
extern "C" void  BSResourceAssetLoader_dtor(void* pThis);

// Loads the clips for the project into the character's binding set.
extern "C" void LoadClipsHelper_BShkbUtils(void* apDBEntry, hkbAnimationBindingSet* apBindingSet, void* apLoader,
                              hkbBehaviorGraph* apBehaviorGraph, char const* apPath,
                              BSTHashMapEvents const* apEvents, void* apField20,
                              bool* apbHasUserControlledGenerators);

unsigned int BShkbUtils_LinkClipsAndSetupAnimationBindings(char const* apProjectRootPath, hkbCharacter& arCharacter,
                           BSTHashMapEvents const& arAnnotationToEventIdMap, BSTArrayHandles& arHandleA,
                           bool& arbHasUserControlledGenerators)
{
    char loader[0x80];
    BSResourceAssetLoader_ctor_BShkbUtils(loader, &arHandleA);

    void*             pField20 = arCharacter.m_setup->m_field20;
    hkbBehaviorGraph* behaviorGraph = arCharacter.m_behaviorGraph;
    hkbSetupDB*       pDB = arCharacter.m_setup->m_pDB;
    hkbProjectData*   projectData = arCharacter.m_projectData;

    hkbAnimationBindingSet* bindingSet = arCharacter.accessAnimationBindingSet();

    BSStaticStringT<260> path;
    hkbProjectData* __restrict pd = projectData;
    FilePathUtilities::Join(apProjectRootPath, pd->m_pStrings->GetText(), path);

    if (pDB->m_pDBEntry)
    {
        LoadClipsHelper_BShkbUtils(pDB->m_pDBEntry, bindingSet, loader, behaviorGraph, path.c_str(),
                      &arAnnotationToEventIdMap, pField20, &arbHasUserControlledGenerators);
    }

    hkbAnimationBindingSet* result = arCharacter.m_animationBindingSet;
    if (!result)
    {
        result = arCharacter.m_setup ? (hkbAnimationBindingSet*)arCharacter.m_setup->m_field38 : 0;
    }
    unsigned int capabilities = result->m_field18;

    BSResourceAssetLoader_dtor(loader);
    return capabilities;
}
}   // namespace ns_BShkbUtils_LinkClipsAndSetupAnimationBindings

// @f4 0x1417036c0
namespace ns_BShkbUtils_SetupGlobalTransitionData {
void IDAllStateMachines(void*);
void SetupIDToStateMachineTemplateMap_hkbBehaviorGraph(void*);
void hkbBehaviorGraph_initializeGlobalTransitionData(void*);

void BShkbUtils_SetupGlobalTransitionData(void* apArg1)
{
    IDAllStateMachines(apArg1);
    hkbBehaviorGraph_initializeGlobalTransitionData(apArg1);
    SetupIDToStateMachineTemplateMap_hkbBehaviorGraph(apArg1);
}
}   // namespace ns_BShkbUtils_SetupGlobalTransitionData

// @f4 0x1417039f0
namespace ns_BShkbUtils_LinkSubBehavior {
struct State
{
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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint8_t unk1a8;
    uint8_t unk1a9;
    uint8_t unk1aa;
    bool unk1ab;
};

struct Expression
{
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
    void* unk80;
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
};

struct Params
{
    float unk00;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    bool unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
};

struct Functor
{
    const void* unk00;
};

extern const void* const CompileExpressionFunctor_vftable[];

void BShkbUtils_LinkSubBehaviorSymbols(State* state);
void LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(State* state, void* source, uint8_t flag, uint8_t value, uint8_t flag2);
void hkbCharacter_ctor_void(Expression* expression);
void hkbCharacter_setBehavior(Expression* expression, State* state);
void BSiStateTaggingUtils_TagStateMachinesForiState(Expression* expression);
void BShkbUtils_GraphInspection(Params* params, Expression* expression, Functor* functor);
void hkbCharacter_dtor(Expression* expression);

void BShkbUtils_LinkSubBehavior(State* state, void* source, bool value)
{
    Params params;
    Expression first;
    Expression second;

    state->unk1ab = true;
    BShkbUtils_LinkSubBehaviorSymbols(state);
    LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(state, source, 1, value, 1);

    hkbCharacter_ctor_void(&second);
    hkbCharacter_setBehavior(&second, state);
    BSiStateTaggingUtils_TagStateMachinesForiState(&second);

    hkbCharacter_ctor_void(&first);
    hkbCharacter_setBehavior(&first, state);

    if (first.unk80 != 0)
    {
        Functor functor;
        params.unk04 = 0;
        params.unk05 = 1;
        params.unk06 = 1;
        params.unk07 = 1;
        params.unk00 = 0.0f;
        functor.unk00 = CompileExpressionFunctor_vftable;
        params.unk09 = 1;
        params.unk0a = 1;
        params.unk0b = 0;
        params.unk0c = 0;
        params.unk08 = true;
        BShkbUtils_GraphInspection(&params, &first, &functor);
    }

    hkbCharacter_dtor(&first);
    hkbCharacter_dtor(&second);
}
}   // namespace ns_BShkbUtils_LinkSubBehavior

// @f4 0x141703b00
namespace ns_BShkbUtils_ClearLoadedBehaviorInfo {
struct hkbNode;
struct hkbSymbolIdMap;
struct hkbStateMachine;
struct hkbBehaviorReferenceGenerator;

// Layout from the class definition of the target's build. // src: PDB 1.10.155
struct hkbBehaviorGraph
{
    uint8_t pad00[0x40];
    uint16_t volatile m_id;             // 0x40
    uint8_t pad42[0x166];
    uint16_t volatile m_nextUniqueId;   // 0x1a8
    uint8_t pad1aa[1];
    uint8_t volatile m_isLinked; // 0x1ab
    uint8_t pad1ac[4];
};

// A visited node as far as this routine is concerned. // src: PDB 1.10.155
struct hkbNode
{
    uint8_t pad00[0x40];
    uint16_t m_id;             // 0x40
    uint8_t pad42[1];
    uint8_t m_typeStorage;     // 0x43
    uint8_t pad44[0x3c];
};

struct BSTObjectArenaStub
{
    uint8_t data[0x40];
};

struct BSTBTreePolicyStub
{
    uint8_t data[0x30];
};

struct GraphTraverser
{
    BSTObjectArenaStub visitQueue;    // 0x00
    BSTBTreePolicyStub seenNodes;     // 0x40
};

struct BShkbUtils
{
    static void ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior);
};

struct ZeroHolder
{
    int value;
};

void hkbBehaviorGraph_setAttributeIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setVariableIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setEventIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void hkbBehaviorGraph_setCharacterPropertyIdMap(hkbBehaviorGraph* graph, hkbSymbolIdMap* map);
void BShkbUtils_GraphTraverser_ctor(GraphTraverser* traverser, int count, hkbNode* node);
hkbNode* BShkbUtils_GraphTraverser_Next(GraphTraverser* traverser);
hkbStateMachine& BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
void hkbBehaviorReferenceGenerator_setBehavior(hkbBehaviorReferenceGenerator* node, hkbBehaviorGraph* behavior);
void BSTBTreePolicy_dtor_BShkbAnimationGraph(BSTBTreePolicyStub* policy);
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(BSTObjectArenaStub* arena);

// src: PC_PDB_2019 0x141703b00
void BShkbUtils::ClearLoadedBehaviorInfo(hkbBehaviorGraph& arBehavior)
{
    arBehavior.m_isLinked = 0;

    GraphTraverser traverser;
    ZeroHolder zero;
    zero.value = 0;

    arBehavior.m_id = (uint16_t)zero.value;
    arBehavior.m_nextUniqueId = (uint16_t)zero.value;

    hkbBehaviorGraph_setAttributeIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setVariableIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setEventIdMap(&arBehavior, nullptr);
    hkbBehaviorGraph_setCharacterPropertyIdMap(&arBehavior, nullptr);

    BShkbUtils_GraphTraverser_ctor(&traverser, zero.value + 12, (hkbNode*)&arBehavior);

    hkbNode* node = BShkbUtils_GraphTraverser_Next(&traverser);
    while (node != nullptr)
    {
        hkbStateMachine* templateMachine = &BSBehaviorGraphSwapUtils_GetTemplateStateMachine();
        int id = node != (hkbNode*)templateMachine ? 0 : node->m_id;
        bool clearBehavior = node->m_typeStorage == 2;
        node->m_id = (uint16_t)id;
        if (clearBehavior)
            hkbBehaviorReferenceGenerator_setBehavior((hkbBehaviorReferenceGenerator*)node, nullptr);
        node = BShkbUtils_GraphTraverser_Next(&traverser);
    }

    BSTBTreePolicy_dtor_BShkbAnimationGraph(&traverser.seenNodes);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&traverser.visitQueue);
}
}   // namespace ns_BShkbUtils_ClearLoadedBehaviorInfo

// @f4 0x141703be0
namespace ns_BShkbUtils_LinkBehaviorReferences {
void* LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(void* a, void* b, void* c, void* d, bool e);

// src: reasoned; LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8 with null third and fourth arguments and false fifth. Name unknown.
void* BShkbUtils_LinkBehaviorReferences(void* a, void* b)
{
    return LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(a, b, 0, 0, false);
}
}   // namespace ns_BShkbUtils_LinkBehaviorReferences

// @f4 0x141703c00
namespace ns_BShkbUtils_CloneRootGraph {
struct Result0;
struct Type1_b8;

struct Result0
{
	char pad00[0x88];
	unsigned char u88;
	char pad89[0x2f];
	Type1_b8* pb8;
};

struct Type1_b8
{
	unsigned int u0;
	unsigned int u4;
};

extern unsigned char bRandomizeGraphSeedS_uValue_str;
Result0* hkbBehaviorGraph_cloneShallow(unsigned __int64, unsigned int);
unsigned int BSRandom_Int_void();
void hkbCharacter_setBehavior(unsigned __int64, Result0*);

Result0* BShkbUtils_CloneRootGraph(unsigned __int64 auiArg0, unsigned __int64 auiArg1)
{
	Result0* r0 = hkbBehaviorGraph_cloneShallow(auiArg1, 0);
	if (r0)
	{
	Type1_b8* v0 = r0->pb8;
	if (v0)
	{
	if (bRandomizeGraphSeedS_uValue_str)
	{
	unsigned int r1 = BSRandom_Int_void();
	v0->u0 = (unsigned int)r1;
	v0->u4 = (unsigned int)r1;
	}
	}
	r0->u88 = 1;
	}
	hkbCharacter_setBehavior(auiArg0, r0);
	return r0;
}
}   // namespace ns_BShkbUtils_CloneRootGraph

// @f4 0x141705380
namespace ns_BShkbUtils_GetRootIndex {
struct IndexList {
    char unk00[0x18];
    int16_t* indices;
    int32_t count;
};

bool BShkbUtils_GetRootIndex(IndexList* list, int16_t* result)
{
    bool foundDuplicate = false;
    *result = -1;
    for (int i = 0; i < list->count; ++i) {
        if (foundDuplicate)
            break;
        if (list->indices[i] == -1) {
            if (*result == -1)
                *result = (int16_t)i;
            else
                foundDuplicate = true;
        }
    }
    if (!foundDuplicate && *result != -1)
        return true;
    return false;
}
}   // namespace ns_BShkbUtils_GetRootIndex

// @f4 0x1417053e0
namespace ns_BShkbUtils_RemoveControllersFunctor_operator_call {
extern "C" void* NiObjectNET_GetController(void* self, const void* key);
extern "C" void NiObjectNET_RemoveController(void* self, void* entry);
extern "C" void* NiTransformController_ms_RTTI;

extern "C" void* BShkbUtils_RemoveControllersFunctor_operator_call(void* self, void* obj)
{
    void* entry = NiObjectNET_GetController(obj, &NiTransformController_ms_RTTI);
    while (entry != nullptr) {
        NiObjectNET_RemoveController(obj, entry);
        entry = NiObjectNET_GetController(obj, &NiTransformController_ms_RTTI);
    }
    return nullptr;
}
}   // namespace ns_BShkbUtils_RemoveControllersFunctor_operator_call

// @f4 0x141705bc0
namespace ns_BShkbUtils_RetrieveBindingFromContainer {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
};

struct Object2
{
    char pad0[48];
    Object3* volatile m30;
    int32_t m38;
};

struct Object3
{
    void* m0;
};

extern unsigned char hkaAnimationContainerClass_2[];
void* hkClass_getName(void*, Object*);
Object2* hkRootLevelContainer_findObjectByType(void*, void*, int);

uint32_t BShkbUtils_RetrieveBindingFromContainer(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 0;
    uint32_t ret_p2;
    {
      Object2* result2 = (Object2*)(hkRootLevelContainer_findObjectByType(apArg1, (hkClass_getName(hkaAnimationContainerClass_2, apArg2)), 0));
    if (result2 != 0)
    {
        if (result2->m38 > 0)
        {
            apArg2->m0 = result2->m30->m0;
        }
        ret_p2 = (((result2->m38))); goto exit_p2;
    }

}
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BShkbUtils_RetrieveBindingFromContainer

// @f4 0x141705c30
namespace ns_BShkbUtils_GraphTraverser_ctor {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint32_t size);
extern "C" void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(void* self);
extern "C" void BSTBTreePolicy_SetAtImpl_hkbNode_hkbNode(void* self, void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    uint32_t unk38;
    uint8_t unk3c[4];
    uint8_t unk40[8];
    uint32_t unk48;
    uint32_t unk4c;
    void* unk50;
    void* unk58;
    uint32_t unk60;
};

extern "C" Cls* BShkbUtils_GraphTraverser_ctor(Cls* self, uint32_t arg2, void* arg3)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->unk08 = nullptr;
    self->unk10 = &self->unk08;
    self->unk18 = nullptr;
    self->unk20 = nullptr;
    self->unk28 = nullptr;
    self->unk30 = nullptr;
    self->unk38 = 0;
    BSTObjectArenaScrapAllocBase_ctor(&self->unk40);
    self->unk48 = 0;
    self->unk4c = 6;
    self->unk50 = nullptr;
    self->unk58 = nullptr;
    void* rax = BSTObjectArenaScrapAlloc_Allocate(&self->unk40, 0x80);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 0x68) = 0;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x30) = nullptr;
    self->unk50 = rax;
    self->unk60 = arg2;
    if (arg3 != nullptr) {
        void* p = BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(self);
        if (p != nullptr) {
            *reinterpret_cast<void**>(p) = arg3;
        }
        BSTBTreePolicy_SetAtImpl_hkbNode_hkbNode(&self->unk40, &arg3, &arg3);
    }
    return self;
}
}   // namespace ns_BShkbUtils_GraphTraverser_ctor

// @f4 0x141705d00
namespace ns_BShkbUtils_GraphTraverser_PushNode {
extern bool BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_hkbNode(void *collection, void **first, void **last);
extern void **BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(void *owner);

// src: reasoned transfer of an accepted pointer into the next available slot.
uint32_t TransferAcceptedPointer(void *owner, void *value) {
  bool accepted = BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_hkbNode(static_cast<uint8_t *>(owner) + 0x40,
                               &value, &value);
  if (accepted) {
    void **slot = BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(owner);
    if (slot)
      *slot = value;
  }
  return accepted;
}
}   // namespace ns_BShkbUtils_GraphTraverser_PushNode

// @f4 0x141705fa0
namespace ns_BShkbUtils_CreateBehaviorPrependedName {
// String pointer whose lowest bit is an ownership flag.
struct TaggedString {
    uintptr_t stringAndFlag;

    const char* c_str() const { return reinterpret_cast<const char*>(stringAndFlag & ~static_cast<uintptr_t>(1)); }
};

// Behavior graph node: reference-counted header, bindings, user data and name.
struct GraphNode {
    const void* const* vtable;    // 0x00
    uint32_t refCount;            // 0x08
    void* bindingSet;             // 0x10
    void* bindablesData;          // 0x18
    int32_t bindablesSize;        // 0x20
    int32_t bindablesCapacity;    // 0x24
    bool bindablesCached;         // 0x28
    bool enableChanged;           // 0x29
    uint64_t userData;            // 0x30
    TaggedString name;            // 0x38
};

// Fixed-capacity path text buffer.
struct PathText {
    void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(const char* text, size_t length);   // Set
    void BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(const char* text);                  // Append
};

// Builds "<parent name>/<name>", or just the name when there is no parent.
void BShkbUtils_CreateBehaviorPrependedName(const GraphNode* parent, const TaggedString& name, PathText& path)
{
    path.BSStringT_char_260_FixedLengthMemoryManagementPol_Set("", 0);
    if (parent) {
        path.BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(parent->name.c_str());
        path.BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign("/");
    }
    path.BSStringT_char_260_FixedLengthMemoryManagementPol_operator_add_assign(name.c_str());
}
}   // namespace ns_BShkbUtils_CreateBehaviorPrependedName

// @f4 0x141706020
namespace ns_BShkbUtils_SetStateOfStateMachine {
struct ScriptRuntime;
struct ScriptFrame;
struct ScriptStack;

struct ScriptOwner
{
    uint8_t runtimeState[0x80];
    ScriptRuntime* runtime;
};

struct ScriptInvocation
{
    ScriptOwner* owner;
    ScriptRuntime* runtime;
    ScriptStack* stack;
    uint8_t executionState[0x28];
    bool suspended;
};

ScriptFrame* hkbBehaviorGraph_getNodeTemplate(ScriptRuntime* runtime, ScriptFrame* frame);
void hkbBehaviorGraph_setStateOfStateMachine(ScriptRuntime* runtime, ScriptStack* stack, ScriptFrame* frame,
                   uint32_t instruction, ScriptInvocation* invocation,
                   bool allowCallbacks, bool allowTasks, bool resume);

void BShkbUtils_SetStateOfStateMachine(ScriptInvocation* invocation, ScriptFrame* frame, uint32_t instruction)
{
    ScriptRuntime* runtime = invocation->runtime;
    ScriptStack* stack = invocation->stack;
    if (!runtime)
        runtime = invocation->owner->runtime;

    invocation->stack = 0;
    ScriptFrame* effectiveFrame = hkbBehaviorGraph_getNodeTemplate(runtime, frame);
    hkbBehaviorGraph_setStateOfStateMachine(runtime, stack, effectiveFrame, instruction, invocation, true, true, true);
    invocation->stack = stack;
    invocation->suspended = false;
}
}   // namespace ns_BShkbUtils_SetStateOfStateMachine

// @f4 0x1417068b0
namespace ns_BSResourceAssetLoader_unloadAsset {
// Does nothing (an empty override or callback).
void BSResourceAssetLoader_unloadAsset()
{
}
}   // namespace ns_BSResourceAssetLoader_unloadAsset

// @f4 0x1417068c0
namespace ns_BSResourceAssetLoader_loadAssetFromStream {
// src: reasoned; a stub that reports no value.
int BSResourceAssetLoader_loadAssetFromStream()
{
    return 0;
}
}   // namespace ns_BSResourceAssetLoader_loadAssetFromStream

// @f4 0x1417068d0
namespace ns_BSResourceAssetLoader_AddHandle {
namespace
{
struct AnimDBHandle;
struct AssetEntry;
struct AssetArena;
}

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& arCRC, uint64_t auiValue, uint32_t auiSeed);
void* BSTObjectArena_Reserve_BShkbUtils_3(AssetArena* apArena);
AnimDBHandle& BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(AnimDBHandle* apDest, const AnimDBHandle& arSrc);

namespace
{
struct AnimDBHandle
{
    void* pEntry;

    AnimDBHandle() : pEntry(0) {}
    AnimDBHandle& operator=(const AnimDBHandle& arOther)
    {
        return BSResource_RHandleType_operator_assign_AnimationFileManagerSingleton(this, arOther);
    }
};

struct AssetEntry
{
    AssetEntry* pNext;
    AnimDBHandle Handle;
};

struct AssetArena
{
    void* pFirstPage;
    void* pCurrentPage;
    void* pFreeList;
    uint32_t uiAllocatedCount;
    uint32_t uiPageCapacity;
    void* pAllocatorData;
    uint64_t uiReservedA;
    uint64_t uiReservedB;
    uint64_t uiReservedC;

    void* Reserve()
    {
        return BSTObjectArena_Reserve_BShkbUtils_3(this);
    }
};

struct BSResourceAssetLoader
{
    void* pVftable;
    void* pContext;
    AssetArena Entries;
    AssetEntry** ppBuckets;
    AssetEntry* pLastEntry;
    uint64_t uiBucketCount;
    uint64_t uiEntryCount;
    bool bInitialized;
    bool bSkipLookup;

    bool AddHandle(AnimDBHandle& arHandle);
};

// src: PC_PDB_2019 0x1417068d0
bool BSResourceAssetLoader::AddHandle(AnimDBHandle& arHandle)
{
    uint32_t uiHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(uiHash, reinterpret_cast<uint64_t>(arHandle.pEntry), 0);
    AssetEntry** ppBucket = &ppBuckets[uiHash & 0x1ff];
    bool bAdded = true;
    if (!bSkipLookup)
    {
        for (AssetEntry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            if (pEntry->Handle.pEntry == arHandle.pEntry)
            {
                pLastEntry = pEntry;
                bAdded = false;
                break;
            }
        }
    }
    if (bAdded)
    {
        AssetEntry* pNew = new (Entries.Reserve()) AssetEntry;
        pNew->pNext = *ppBucket;
        pNew->Handle = arHandle;
        *ppBucket = pNew;
        pLastEntry = pNew;
    }
    return bAdded;
}
}
}   // namespace ns_BSResourceAssetLoader_AddHandle

// @f4 0x1417069a0
namespace ns_LoadProjectData {
extern char hkbProjectDataClass_2[];

// The object queried; slot 4 creates a result for (first, second, context).
struct Builder {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* Create(void* first, void* second, void* context);
    char pad08[0x6a];
    bool succeeded;  // 72
};
void BSResourceAssetLoader_ReplicateLastLoadedHandle(Builder* builder, void* argument);

// Create a result from (first, second) into `*result`, pass `argument` on, and report whether it succeeded.
bool LoadProjectData(void* first, void* second, Builder* builder, void** result, void* argument)
{
    *result = builder->Create(first, second, hkbProjectDataClass_2);
    BSResourceAssetLoader_ReplicateLastLoadedHandle(builder, argument);
    return builder->succeeded;
}
}   // namespace ns_LoadProjectData

// @f4 0x141706c60
namespace ns_IDAllStateMachines {
struct Iter
{
    char pad[0x70];
};

struct Node
{
    char pad[0x40];
    uint16_t index;   // 0x40
    uint8_t pad42;
    uint8_t kind;     // 0x43
};

struct Owner
{
    char pad[0x98];
    uint32_t count;   // 0x98
    char pad2[0x1a8 - 0x9c];
    uint16_t total;   // 0x1a8
};

void BShkbUtils_GraphTraverser_ctor(Iter* it, int mode, Owner* owner) throw();
Node* BShkbUtils_GraphTraverser_Next(Iter* it) throw();
Node* BSBehaviorGraphSwapUtils_GetTemplateStateMachine() throw();
void BSTBTreePolicy_dtor_BShkbAnimationGraph(void* p) throw();
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(Iter* it) throw();

void IDAllStateMachines(Owner* owner)
{
    Iter it;
    BShkbUtils_GraphTraverser_ctor(&it, 4, owner);
    uint16_t n = 0;
    for (Node* node = BShkbUtils_GraphTraverser_Next(&it); node; node = BShkbUtils_GraphTraverser_Next(&it))
    {
        if (node->kind == 8 && node != BSBehaviorGraphSwapUtils_GetTemplateStateMachine())
        {
            node->index = n;
            ++n;
        }
    }
    owner->total = n;
    owner->count = 0;
    BSTBTreePolicy_dtor_BShkbAnimationGraph((char*)&it + 0x40);
    BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(&it);
}
}   // namespace ns_IDAllStateMachines

// @f4 0x141706d10
namespace ns_LoadSingleBehavior {
struct State {
    char unk00[0x58];
    unsigned int count;  // 58
};

struct Object {
    char unk00[0xc8];
    State* state;  // c8
};

Object* LoadBehaviorHelper_BShkbUtils(void* a, void* b);

// src: reasoned; clears the +0x58 counter of the state of what LoadBehaviorHelper_BShkbUtils finds. Name unknown.
Object* LoadSingleBehavior(void* a, void* b)
{
    Object* object = LoadBehaviorHelper_BShkbUtils(a, b);
    if (object) {
        State* state = object->state;
        if (state) {
            state->count = 0;
        }
    }
    return object;
}
}   // namespace ns_LoadSingleBehavior

// @f4 0x1417088a0
namespace ns_GetInformationFromTransitionInfoHelper {
struct NodeEntry;

struct StateMachine
{
    uint8_t unk00[0x42];
    uint8_t kind;
    uint8_t unk43[0x8d];
    NodeEntry** nodes;
};

struct NodeEntry
{
    uint8_t unk00[0x58];
    void* value;
};

struct Info
{
    uint8_t unk00[0x20];
    void* context;
    uint8_t unk28[0xc];
    int32_t stateId;
    uint8_t unk38[4];
    int32_t stateId2;
    uint8_t unk40[2];
    uint16_t unk42_0 : 13;
    uint16_t useTransition : 1;
    uint16_t unk42_2 : 2;
};

struct Context
{
    uint8_t unk00[0x43];
    uint8_t kind;
    uint8_t unk44[0x64];
    void* value;
};

struct Output
{
    StateMachine* node;
    void* extra;
    void* additional;
    int32_t stateId;
};

struct Transition
{
    void* node;
    void* extra;
    uint8_t unk10[0x10];
    int32_t** stateTable;
    uint8_t unk28[8];
};

struct Map
{
    uint8_t unk00[1];
};

struct GlobalTransitionData
{
    uint8_t unk00[0x10];
    Transition* transitions;
    int32_t count;
    uint8_t unk1c[0x14];
    Map map;
};

struct BehaviorGraph;

int hkbStateMachine_getStateIndex(StateMachine* machine, int stateId);
const GlobalTransitionData* hkbBehaviorGraph_getGlobalTransitionData(const BehaviorGraph* graph);
const void* hkbBehaviorGraph_getNodeTemplate(const BehaviorGraph* graph, const StateMachine* node);
uint64_t hkMapBase_getWithDefault_u_int64_u_int64(const Map* map, const void* key, uint64_t fallback);

bool GetInformationFromTransitionInfoHelper_BShkbUtils(StateMachine* machine, BehaviorGraph* graph,
                   void* extra, const Info* info, Output* output)
{
    int stateId = info->stateId;
    int stateId2 = -1;
    StateMachine* node = machine;
    void* extraValue = extra;

    if (info->useTransition)
    {
        int stateIndex = hkbStateMachine_getStateIndex(machine, stateId);
        if (hkbBehaviorGraph_getGlobalTransitionData(graph))
        {
            const GlobalTransitionData* data = hkbBehaviorGraph_getGlobalTransitionData(graph);
            const void* key;
            if (machine->kind == 2)
                key = hkbBehaviorGraph_getNodeTemplate(graph, machine);
            else
                key = machine;

            int index = (int)hkMapBase_getWithDefault_u_int64_u_int64(&data->map, key, (uint64_t)-1);
            if (index >= 0 && index < data->count)
            {
                const Transition* transition = data->transitions + index;
                if (transition && transition->stateTable)
                {
                    int next = (*transition->stateTable)[stateIndex];
                    if (next != -1)
                    {
                        const Transition* nextTransition = data->transitions + next;
                        void* found = nextTransition->node;
                        extraValue = nextTransition->extra;
                        if (found)
                        {
                            node = (StateMachine*)found;
                            stateId2 = info->stateId2;
                        }
                    }
                }
            }
        }
    }

    if (node)
    {
        if (hkbStateMachine_getStateIndex(machine, stateId) < 0)
            return false;
        if (stateId2 != -1 && hkbStateMachine_getStateIndex(node, stateId2) < 0)
            return false;

        output->node = node;
        output->extra = extraValue;
        output->stateId = stateId;

        const Context* context = (const Context*)info->context;
        if (context && context->kind == 0x31)
        {
            output->additional = context->value;
            return true;
        }

        if (stateId2 >= 0)
            stateId = stateId2;
        int tableIndex = hkbStateMachine_getStateIndex(node, stateId);
        NodeEntry* entry = node->nodes[tableIndex];
        if (entry)
            output->additional = entry->value;
        return true;
    }
    return false;
}
}   // namespace ns_GetInformationFromTransitionInfoHelper

// @f4 0x141708c60
namespace ns_GetMachineAndIDFromTransitionInfo {
// src: PC_PDB_2019 0x141708c60

// ---------------------------------------------------------------------------
// Havok behavior graph types. Only the parts these three utilities touch are
// declared: the node tree the transition lookup walks and the transition
// record itself.
// ---------------------------------------------------------------------------

template <typename T>
struct hkMapOperations;

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 defaultValue) const;

    void* m_elements;      // 0x00
    int m_numElements;     // 0x08
    int m_hashMod;         // 0x0c
};

template <typename T>
class hkArray
{
public:
    T& operator[](int index) { return m_data[index]; }
    const T& operator[](int index) const { return m_data[index]; }
    int getSize() const { return m_size; }

    T* m_data;             // 0x00
    int m_size;            // 0x08
    int m_capacity;        // 0x0c
};

template <typename ENUM, typename STORAGE>
class hkFlags
{
public:
    ENUM get() const { return (ENUM)m_storage; }

    STORAGE m_storage;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_referenceCount;      // 0x08
    unsigned int m_memSizeAndFlags;     // 0x0c
};

class hkbBindable : public hkReferencedObject
{
public:
    void* m_variableBindingSet;         // 0x10
    void* m_bindingData;                // 0x18
    int m_numBindings;                  // 0x20
    int m_bindingCapacityAndFlags;      // 0x24
    bool m_areBindingsFinalized;        // 0x28
};

class hkStringPtr
{
public:
    void* m_data;
};

// How a node relates to the template graph it was cloned from.
enum hkbCloneState
{
    CLONE_STATE_ACTIVE = 0,
    CLONE_STATE_TEMPLATE = 1,
    CLONE_STATE_CLONE = 2
};

class hkbNode : public hkbBindable
{
public:
    unsigned __int64 m_userData;        // 0x30
    hkStringPtr m_name;                 // 0x38
    unsigned short m_id;                // 0x40
    signed char m_cloneState;           // 0x42
    unsigned char m_type;               // 0x43
    void* m_nodeInfo;                   // 0x48
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph;

class hkbStateMachine : public hkbGenerator
{
public:
    class TimeInterval
    {
    public:
        float m_enterTime;              // 0x00
        float m_exitTime;               // 0x04
        float m_minimumTransitionTime;  // 0x08
        float m_maximumTransitionTime;  // 0x0c
    };

    class TransitionInfo
    {
    public:
        enum TransitionFlags
        {
            FLAG_USE_TRIGGER_INTERVAL = 1,
            FLAG_USE_INITIATE_INTERVAL = 2,
            FLAG_DISALLOW_RETURN_TO_PREVIOUS_STATE = 4,
            FLAG_DISABLE_CONDITION = 8,
            FLAG_ENABLE_EVENT_TRIGGER = 0x10,
            FLAG_IS_GLOBAL = 0x2000
        };

        TimeInterval m_triggerInterval;             // 0x00
        TimeInterval m_initiateInterval;            // 0x10
        void* m_transition;                         // 0x20
        void* m_condition;                          // 0x28
        int m_eventId;                              // 0x30
        int m_toStateId;                            // 0x34
        int m_fromNestedStateId;                    // 0x38
        int m_toNestedStateId;                      // 0x3c
        short m_priority;                           // 0x40
        hkFlags<TransitionFlags, unsigned short> m_flags;    // 0x42
    };

    int getStateIndex(int stateId) const;
};

class hkbBehaviorGraph : public hkbGenerator
{
public:
    // The root graph's table of the transitions that live above every state
    // machine in the behavior.
    class GlobalTransitionData
    {
    public:
        // One state machine of the behavior: the machine, the graph it belongs
        // to, and the table that turns one of its state indices into the entry
        // of the machine that actually owns that state.
        struct StateMachineData
        {
            hkbStateMachine* m_stateMachine;    // 0x00
            hkbBehaviorGraph* m_behaviorGraph;  // 0x08
            void* m_transitionInfoArray;        // 0x10
            void* m_stateIdToIndexMap;          // 0x18
            hkArray<int>* m_stateToMachineIndex;    // 0x20
            void* m_wildcardTransitionInfoArray;    // 0x28
        };

        virtual ~GlobalTransitionData();

        unsigned int m_referenceCount;      // 0x08
        unsigned int m_memSizeAndFlags;     // 0x0c
        hkArray<StateMachineData> m_stateMachineData;   // 0x10
        hkArray<int> m_unused;              // 0x20
        hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_nodeToMachineIndex;    // 0x30
    };

    const GlobalTransitionData* getGlobalTransitionData() const;
    hkbNode* getNodeTemplate(const hkbNode* node) const;
};

namespace
{
    // Resolves a transition record to the state machine that owns its target
    // state. For a global transition the record's target lives in the root
    // graph's global transition table, so the machine and graph are taken from
    // there; otherwise the passed-in machine and graph are returned untouched.
    bool GetMachineAndIDFromTransitionInfo(
        hkbStateMachine& arStateMachine,
        const hkbBehaviorGraph& arRootGraph,
        hkbBehaviorGraph* apLocalBehavior,
        const hkbStateMachine::TransitionInfo& arTransitionInfo,
        BSTTuple<hkbStateMachine*, hkbBehaviorGraph*>& arMachine,
        int& ariToStateID,
        int& ariToNestedID)
    {
        arMachine.first = &arStateMachine;
        arMachine.second = apLocalBehavior;

        const int toStateId = arTransitionInfo.m_toStateId;
        ariToStateID = toStateId;

        if (arTransitionInfo.m_flags.get() & hkbStateMachine::TransitionInfo::FLAG_IS_GLOBAL)
        {
            const int stateIndex = arStateMachine.getStateIndex(toStateId);

            if (arRootGraph.getGlobalTransitionData())
            {
                const hkbBehaviorGraph::GlobalTransitionData* pData = arRootGraph.getGlobalTransitionData();

                // A clone is looked up through the template it came from; a
                // template is its own key.
                const hkbNode* pNodeTemplate = arMachine.first;
                if (pNodeTemplate->m_cloneState == CLONE_STATE_CLONE)
                    pNodeTemplate = arRootGraph.getNodeTemplate(pNodeTemplate);

                const int machineIndex =
                    (int)pData->m_nodeToMachineIndex.getWithDefault((unsigned __int64)pNodeTemplate, (unsigned __int64)-1);

                if (machineIndex >= 0 && machineIndex < pData->m_stateMachineData.getSize())
                {
                    const hkbBehaviorGraph::GlobalTransitionData::StateMachineData* pEntry =
                        &pData->m_stateMachineData[machineIndex];

                    if (pEntry && pEntry->m_stateToMachineIndex)
                    {
                        const int nestedIndex = (*pEntry->m_stateToMachineIndex)[stateIndex];

                        if (nestedIndex != -1)
                        {
                            hkbStateMachine* pNestedMachine = pData->m_stateMachineData[nestedIndex].m_stateMachine;

                            arMachine.second = pData->m_stateMachineData[nestedIndex].m_behaviorGraph;

                            if (pNestedMachine)
                            {
                                arMachine.first = pNestedMachine;
                                ariToNestedID = arTransitionInfo.m_toNestedStateId;
                            }
                        }
                    }
                }
            }
        }

        return arMachine.first != 0;
    }
}
}   // namespace ns_GetMachineAndIDFromTransitionInfo

// @f4 0x141708d80
namespace ns_lambda_dedab063_operator_call {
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
bool lambda_dedab063_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2((char*)BSTSingletonSDMBase_pinstanceS + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_dedab063_operator_call

// @f4 0x141708e10
namespace ns_lambda_7df6889e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7df6889e_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_7df6889e_operator_call

// @f4 0x141708e60
namespace ns_lambda_7df6889e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7df6889e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_7df6889e_helper_func_cdecl

// @f4 0x141708f10
namespace ns_BSTObjectArena_Add_BShkbUtils {
extern "C" void* BSTObjectArena_Reserve_BShkbUtils_2(void* self);
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_BSFixedString_float(Cls* self, void* src, float value)
{
    void* node = BSTObjectArena_Reserve_BShkbUtils_2(self);
    if (node != nullptr) {
        BSFixedString_ctor_BSFixedString(node, src);
        *reinterpret_cast<float*>(static_cast<uint8_t*>(node) + 8) = value;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BShkbUtils

// @f4 0x141708f70
namespace ns_BSTArray_Add_float_u_short_bool {
// Eight-byte array element: a float, a 16-bit value and a byte.
struct WeightEntry {
    float weight;     // 0x00
    uint16_t index;   // 0x04
    uint8_t flag;     // 0x06

    WeightEntry(float w, uint16_t i, uint8_t f) : weight(w), index(i), flag(f) {}
};

struct WeightArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_float_u_short_bool(float weight, uint16_t index, uint8_t flag);
};

// Appends one element built from the arguments; returns its index.
uint32_t WeightArray::BSTArray_Add_float_u_short_bool(float weight, uint16_t index, uint8_t flag)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t slot = AddUninitialized(functor, capacity, sizeof(WeightEntry));
    if (slot != 0xFFFFFFFF)
        new (static_cast<WeightEntry*>(data) + slot) WeightEntry(weight, index, flag);
    return slot;
}
}   // namespace ns_BSTArray_Add_float_u_short_bool

// @f4 0x141709000
namespace ns_BSTArray_Add_hkbBehaviorGraph {
typedef volatile long hkAtomicCount;

struct hkReferencedObject {
    __forceinline void addReference() {
        if (memSize != 0) {
            long old, next;
            do {
                old = memSizeAndRefCount;
                next = ((old + 1) ^ old) & 0xffff ^ old;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, old) != old);
        }
    }

    uint64_t vtable;
    union {
        hkAtomicCount memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

template<class T> struct hkRefPtr {
    __forceinline hkRefPtr(T* object) {
        if (object) {
            object->addReference();
        }
        this->object = object;
    }

    T* object;
};

struct RefPtrScrapArray {
    uint32_t BSTArray_Add_hkbBehaviorGraph(hkReferencedObject* object);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference to object and returns its index (or -1).
uint32_t RefPtrScrapArray::BSTArray_Add_hkbBehaviorGraph(hkReferencedObject* object) {
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<hkRefPtr<hkReferencedObject>*>(allocator.data)[index]) hkRefPtr<hkReferencedObject>(object);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_hkbBehaviorGraph

// @f4 0x141709090
namespace ns_BSTArray_Add_hkbGenerator_hkbBehaviorGraph_int_u_short {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned int u10;
	unsigned short u14;
	char pad16[0x2];
};

unsigned int BSTArray_Add_hkbGenerator_hkbBehaviorGraph_int_u_short(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3, unsigned short auiArg4)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x18);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = auiArg1;
	v1->u8 = auiArg2;
	v1->u14 = (unsigned short)((unsigned short)auiArg4);
	v1->u10 = (unsigned int)auiArg3;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_hkbGenerator_hkbBehaviorGraph_int_u_short

// @f4 0x141709120
namespace ns_AddUnique_LoadedBehavior_BSTObjectArenaScrapAlloc_32 {
// One arena element: an intrusive smart pointer to a behaviour graph.
// src: PC_PDB_2019 type (LoadedBehavior)
struct LoadedBehavior {
    void* m_pObject;   // +0x00 (BSTSmartPointer)
};

// The scrap-allocator base.  src: PC_PDB_2019 type
struct BSTObjectArenaScrapAlloc {
    uint8_t m_pad000[8];
};

// src: PC_PDB_2019 (BSTObjectArena<LoadedBehavior,BSTObjectArenaScrapAlloc,32>)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc {
public:
    struct Page;

    Page* pHead;               // +0x08
    Page** ppTail;             // +0x10
    Page* pCurr;               // +0x18
    Page* pAvail;              // +0x20
    char* pCurrAddPos;         // +0x28
    char* pCurrHeadPos;        // +0x30
    unsigned int Size;         // +0x38
};

// The segmented-array search; the third argument is a stack out-slot.
// src: traced callee 0x1417094a0
extern "C" int Find_BShkbUtils(const void* apArray, const void* const* apValue, void* apExtra);

// The arena's reserve.  src: traced callee 0x14170ec50
extern "C" void* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve(const void* apArena);

// The element copy constructor.  src: traced callee 0x1418843d0
extern "C" void LoadedBehavior_ctor_LoadedBehavior(void* apDst, const void* apSrc);

// Returns the existing index of arValue, or appends a copy and returns its index.
template <class T, class Alloc, unsigned int N>
unsigned int AddUnique(BSTObjectArena<T, Alloc, N>& arObjectArena, const T& arValue)
{
    uintptr_t extra;
    unsigned int index = (unsigned int)Find_BShkbUtils(&arObjectArena,
                                                    (const void* const*)&arValue, &extra);
    if (index == 0xFFFFFFFF)
    {
        index = arObjectArena.Size;
        void* p = BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve(&arObjectArena);
        if (p)
            LoadedBehavior_ctor_LoadedBehavior(p, &arValue);
    }
    return index;
}

template unsigned int AddUnique<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>&, const LoadedBehavior&);
}   // namespace ns_AddUnique_LoadedBehavior_BSTObjectArenaScrapAlloc_32

// @f4 0x141709180
namespace ns_AllocateSufficient_BShkbUtils {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_BShkbUtils(PointerArray* array, uint32_t additionalCount)
{
    uint32_t requested = array->size + additionalCount;
    if (requested > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
        BSTArrayBase_SetAllocSize(&array->size, &allocator, array->capacity, requested, sizeof(void*));
    }
}
}   // namespace ns_AllocateSufficient_BShkbUtils

// @f4 0x1417091c0
namespace ns_ArrayPartitionRecursive_BShkbUtils {
// src: PC_PDB_2019 0x1417091c0

struct BSBoneLODSetting {
	float fDistanceSquared;
	unsigned short usBoneCount;
	bool bFootIKEnabled;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

template <class T>
struct ArrayQuickSortFunctor;

template <>
struct ArrayQuickSortFunctor<BSBoneLODSetting> {
	int operator()(const BSBoneLODSetting& arLeft, const BSBoneLODSetting& arRight) const
	{
		if (arLeft.fDistanceSquared <= arRight.fDistanceSquared)
			return 0;
		return 1;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			unsigned __int64* pLeft = reinterpret_cast<unsigned __int64*>(&arArray[uiLow]);
			unsigned __int64* pRight = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
			unsigned __int64 kTemp = *pLeft;
			*pLeft = *pRight;
			*pRight = kTemp;
		}
	}
	unsigned __int64* pFirst = reinterpret_cast<unsigned __int64*>(&arArray[aiLowIndex]);
	unsigned __int64* pLast = reinterpret_cast<unsigned __int64*>(&arArray[uiHigh]);
	unsigned __int64 kTemp = *pFirst;
	*pFirst = *pLast;
	*pLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BSBoneLODSetting, ArrayQuickSortFunctor<BSBoneLODSetting>, BSTArrayHeapAllocator>(BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>&, const ArrayQuickSortFunctor<BSBoneLODSetting>&, unsigned int, unsigned int);
}   // namespace ns_ArrayPartitionRecursive_BShkbUtils

// @f4 0x1417092d0
namespace ns_ArrayQuickSortRecursive_BShkbUtils {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_BShkbUtils(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_BShkbUtils(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_BShkbUtils(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_BShkbUtils(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BShkbUtils

// @f4 0x141709370
namespace ns_BSCRC32_CRC_BShkbUtils {
// Computes a table-driven check value from a 64-bit key and a 32-bit seed.
// BSCRC32_GenerateCRC_u_int_u_int64_u_int writes the result through its out pointer.

int BSCRC32_GenerateCRC_u_int_u_int64_u_int(int* out, uint64_t key, int seed);

int BSCRC32_CRC_BShkbUtils(const uint64_t* owner, int seed)
{
    int result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&result, *owner, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_BShkbUtils

// @f4 0x141709390
namespace ns_BSCRC32_CRC_BShkbUtils_2 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BShkbUtils_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BShkbUtils_2

// @f4 0x1417094a0
namespace ns_Find_BShkbUtils {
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
}   // namespace ns_Find_BShkbUtils

// @f4 0x1417095e0
namespace ns_BSTScatterTableBase_ForEachImpl_BShkbUtils_CreateStateArrayFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: state names to ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class StateTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BShkbUtils::CreateStateArrayFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BShkbUtils_CreateStateArrayFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace BShkbUtils {
// Puts each state in an array.  src: modding community (Buffout 4 PDB, name)
struct CreateStateArrayFunctor {
    // CreateStateArrayFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult BShkbUtils_CreateStateArrayFunctor_operator_call(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return BShkbUtils_CreateStateArrayFunctor_operator_call(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void StateTable::BSTScatterTableBase_ForEachImpl_BShkbUtils_CreateStateArrayFunctor<BShkbUtils::CreateStateArrayFunctor>(BShkbUtils::CreateStateArrayFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BShkbUtils_CreateStateArrayFunctor

// @f4 0x141709680
namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils {
struct ScatterEntry
{
    uint64_t key;        // 00
    uint16_t value;      // 08
    ScatterEntry* next;  // 10
};

struct ScatterTable
{
    uint32_t pad00;          // 00
    uint32_t capacity;       // 04
    uint32_t free;           // 08
    uint32_t lastFree;       // 0C
    ScatterEntry* sentinel;  // 10

    bool BSTScatterTableKernel_GetAt_BShkbUtils(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint16_t& value) const;
};

// Looks the key up in its hash bucket chain and copies the stored value out when found.
bool ScatterTable::BSTScatterTableKernel_GetAt_BShkbUtils(ScatterEntry* entries, uint32_t hash, const uint64_t& key, uint16_t& value) const
{
    ScatterEntry* found = 0;
    if (entries)
    {
        size_t index = hash;
        ScatterEntry* entry = &entries[index & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok)
        value = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils

// @f4 0x1417096f0
namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_2 {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSFixedString_operator_assign_BSFixedString(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BShkbUtils_2(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedString_operator_assign_BSFixedString(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_2

// @f4 0x141709760
namespace ns_BSTBTreePolicy_InsertEntry_BShkbUtils {
class hkbNode;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    hkbNodeScrapTree;

template <>
class BSTBTreePolicy<hkbNode *, hkbNode *, BSTScrapSet<hkbNode *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef hkbNode *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BShkbUtils(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BShkbUtils(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the hkbNode * scrap set.
template <>
bool hkbNodeScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_BShkbUtils(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BShkbUtils(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BShkbUtils(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BShkbUtils

// @f4 0x141709a40
namespace ns_BSTBTreePolicy_InsertEntry_BShkbUtils_2 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct A141709a40 {
    void* f0;
    void* f8;
};

struct S141709a40 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BShkbUtils(Cls*, Node*, int*, A141709a40*, void*, void*, S141709a40*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BShkbUtils_2(Cls* self, Node** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node* cur = *pp;
    A141709a40 a;
    a.f8 = 0;
    int status = 0;
    S141709a40 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BShkbUtils(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BShkbUtils_2

// @f4 0x141709b20
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BShkbUtils {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BShkbUtils_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BShkbUtils(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BShkbUtils_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BShkbUtils

// @f4 0x141709bc0
namespace ns_IsInArray_BShkbUtils {
struct Array
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct Value
{
    void* value;
};

bool IsInArray_BShkbUtils(Array* array, Value* target)
{
    uint32_t count = array->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            void* entry = array->entries[index];
            if (target->value == entry)
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BShkbUtils

// @f4 0x141709c10
namespace ns_IsInArray_BShkbUtils_2 {
// src: reasoned (an array of pointers at 0x08, its size at 0x18)
struct PointerList
{
    bool IsInArray_BShkbUtils_2(void* const* item) const;

    uint64_t unk00;
    void**   items; // 0x08
    uint64_t unk10;
    uint32_t size;  // 0x18
};

// Whether the item is in the list.
bool PointerList::IsInArray_BShkbUtils_2(void* const* item) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (*item == items[i])
            index = i;
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_IsInArray_BShkbUtils_2

// @f4 0x141709c60
namespace ns_BSTScatterTableBase_KillTable_BShkbUtils {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    MapEntry* next;       // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_BShkbUtils(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BShkbUtils

// @f4 0x141709f40
namespace ns_LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8 {
struct State;

struct LoadedBehaviors {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct ScrapAllocator {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
};

struct LinkedBehaviorA {
    ScrapAllocator allocator;
    BSTArrayBase base;
};

struct AllocatorFunctor {
    void** vtable;
    ScrapAllocator* allocator;
};

struct RefObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    union {
        uint32_t countWord;
        struct {
            uint16_t refCount;
            uint16_t unk0a;
        };
    };
};

extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[4];

void BSTArrayBase_ctor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, AllocatorFunctor* functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(State* root, LoadedBehaviors* loaded, uint8_t setIDs, uint8_t prefix, ScrapAllocator* allocator, uint16_t* local, uint8_t assignClips);

static inline bool DecRefCount(RefObject* object)
{
    uint32_t oldCount;
    uint32_t delta;
    uint32_t newCount;
    do {
        oldCount = object->countWord;
        delta = (oldCount - 1) ^ oldCount;
        newCount = oldCount ^ (delta & 0xffffu);
    } while (_InterlockedCompareExchange((long*)&object->countWord, (long)newCount, (long)oldCount) != (long)oldCount);
    return (uint16_t)newCount == 0;
}

// src: PC_PDB_2019 0x141709f40
void LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8(State* arRoot, void* arLoadedSubBehaviorA, uint8_t abSetIDs, uint8_t ucNodeIDPrefix, uint8_t abAssignClipGeneratorsAsQuerySingletonC)
{
    uint32_t uscount = ((LoadedBehaviors*)arLoadedSubBehaviorA)->count;

    LinkedBehaviorA linked;
    linked.allocator.unk00 = 0;
    linked.allocator.data = 0;
    linked.allocator.capacity = 0;

    BSTArrayBase_ctor(&linked.base);

    AllocatorFunctor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = &linked.allocator;
    BSTArrayBase_InitialReserve(&linked.base, &functor, uscount, 8);

    uint16_t nodeId = 0;
    LinkBehaviorReferencesInternalHelper_BSTSmallArrayHeapAllocator_8(arRoot, (LoadedBehaviors*)arLoadedSubBehaviorA,abSetIDs, ucNodeIDPrefix, &linked.allocator, &nodeId, abAssignClipGeneratorsAsQuerySingletonC);

    RefObject** elements = (RefObject**)linked.allocator.data;
    if (elements != 0)
    {
        uint32_t count = linked.base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefObject* object = elements[i];
            if (object != 0)
            {
                if (object->unk0a != 0 && DecRefCount(object))
                    object->unk18();
            }
            elements[i] = 0;
        }
        BSScrapArrayAllocator_Deallocate(&linked.allocator);
        linked.base.size = 0;
    }
    BSTArrayBase_dtor(&linked.base);
}
}   // namespace ns_LinkBehaviorReferencesInternal_BSTSmallArrayHeapAllocator_8

// @f4 0x14170b000
namespace ns_BSTBTreePolicy_ctor_BShkbUtils {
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
BlockTree* BSTBTreePolicy_ctor_BShkbUtils(BlockTree* tree)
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
}   // namespace ns_BSTBTreePolicy_ctor_BShkbUtils

// @f4 0x14170b050
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_u_int {
void BSTScatterTableBase_ctor_BShkbUtils(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_u_int(void* apThis)
{
	BSTScatterTableBase_ctor_BShkbUtils(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_u_int

// @f4 0x14170b070
namespace ns_BSTHashMapBase_ctor_void_BShkbUtils {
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
BlockTree* BSTHashMapBase_ctor_void_BShkbUtils(BlockTree* tree)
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
}   // namespace ns_BSTHashMapBase_ctor_void_BShkbUtils

// @f4 0x14170b0c0
namespace ns_BSTHashMapBase_ctor_u_int_BShkbUtils {
void BSTScatterTableBase_ctor_BShkbUtils(void*);

void* BSTHashMapBase_ctor_u_int_BShkbUtils(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbUtils(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_u_int_BShkbUtils

// @f4 0x14170b0e0
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ctor {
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

void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x14170b120
namespace ns_BSTObjectArena_ctor_BShkbUtils {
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

void* BSTObjectArena_ctor_BShkbUtils(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BShkbUtils

// @f4 0x14170b160
namespace ns_BSTObjectArena_ctor_BShkbUtils_2 {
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

void* BSTObjectArena_ctor_BShkbUtils_2(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BShkbUtils_2

// @f4 0x14170b1a0
namespace ns_BSTScatterTableBase_ctor_BShkbUtils {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_342;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_342),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BShkbUtils

// @f4 0x14170b2b0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_int_ctor {
extern void* BSFixedString_ctor_BSFixedString(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_BSFixedString(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_int_ctor

// @f4 0x14170b300
namespace ns_BSTScatterTableEntry_ctor_BShkbUtils {
extern void* BSFixedString_ctor_BSFixedString(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_BSFixedString(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BShkbUtils

// @f4 0x14170b390
namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbUtils {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BShkbUtils(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BShkbUtils

// @f4 0x14170b3d0
namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_u_int {
void BSTScatterTableBase_ctor_BShkbUtils(void*);

void* BSTScrapHashMap_BSFixedString_BSFixedString_ctor_u_int(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BShkbUtils(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_u_int

// @f4 0x14170b3f0
namespace ns_BSTScrapSet_hkbNode_ctor_void {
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
BlockTree* BSTScrapSet_hkbNode_ctor_void(BlockTree* tree)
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
}   // namespace ns_BSTScrapSet_hkbNode_ctor_void

// @f4 0x14170b460
namespace ns_BSTTuple_BSFixedString_int_ctor_BSTTuple_BSFixedString_int {
void BSFixedString_ctor_BSFixedString(void*, void*);

void* BSTTuple_BSFixedString_int_ctor_BSTTuple_BSFixedString_int(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_int_ctor_BSTTuple_BSFixedString_int

// @f4 0x14170b490
namespace ns_BSTTuple_BSFixedString_int_ctor_void {
void BSFixedString_ctor_void(void* apThis);

void* BSTTuple_BSFixedString_int_ctor_void(void* apThis)
{
	BSFixedString_ctor_void(apThis);
	return apThis;
}
}   // namespace ns_BSTTuple_BSFixedString_int_ctor_void

// @f4 0x14170b4b0
namespace ns_BSTTuple_BSFixedString_float_ctor_BSFixedString_float {
extern void* BSFixedString_ctor_BSFixedString(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_BSFixedString(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace ns_BSTTuple_BSFixedString_float_ctor_BSFixedString_float

// @f4 0x14170b530
namespace ns_hkLocalArray_hkbStateMachine_ProspectiveTransitionInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// src: RTTI (class key)
class hkbStateMachine {
public:
    // class key unknown (no RTTI)
    struct ProspectiveTransitionInfo {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkbStateMachine::ProspectiveTransitionInfo>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkbStateMachine::ProspectiveTransitionInfo>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkbStateMachine_ProspectiveTransitionInfo_ctor

// @f4 0x14170b6c0
namespace ns_BSResourceAssetLoader_ctor_BShkbUtils {
extern const void* const BSResourceAssetLoader_vftable[];

struct Base {
    uint64_t unk00;
};

struct Bucket {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

void BSTObjectArenaScrapAllocBase_ctor(Base* base, void* arg);
void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(void* out, uint32_t size, uint32_t elementSize);

struct Loader {
    const void* dispatch;
    uint32_t flags;
    uint32_t unk0c;
    Base base;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    uint32_t count;
    uint32_t unk4c;
    Bucket* buckets;
    void* unk58;
    void* unk60;
    void* unk68;
    uint8_t mode;
    uint8_t mode_hi;
    uint8_t initialized;
};

Loader* BSResourceAssetLoader_ctor_BShkbUtils(Loader* self, void* arg)
{
    self->flags = 0xffff0001;
    self->dispatch = BSResourceAssetLoader_vftable;
    BSTObjectArenaScrapAllocBase_ctor(&self->base, arg);

    self->unk18 = 0;
    self->unk20 = &self->unk18;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->count = 0;
    MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&self->buckets, 0x1000, 8);

    self->unk58 = 0;
    (&self->unk60)[0] = 0;
    Bucket* buckets = self->buckets;
    uint32_t remaining = 0x40;
    self->unk68 = arg;
    self->mode = 0x1; self->mode_hi = 0x0;
    self->initialized = 0;

    for (uint32_t i = 0; i < remaining; ++i) {
        buckets->unk00 = 0;
        buckets->unk08 = 0;
        buckets->unk10 = 0;
        ++buckets;
        buckets[-1].unk18 = 0;
        buckets[-1].unk20 = 0;
        buckets[-1].unk28 = 0;
        buckets[-1].unk30 = 0;
        buckets[-1].unk38 = 0;
    }

    return self;
}
}   // namespace ns_BSResourceAssetLoader_ctor_BShkbUtils

// @f4 0x14170b790
namespace ns_BSResourceAssetLoader_ctor_bool {
extern const void* const BSResourceAssetLoader_vftable[];

struct Base;
void BSTObjectArenaScrapAllocBase_ctor(Base*, void*);
void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(void* state, uint32_t size, uint32_t alignment);

struct Loader
{
    const void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t unk48;
    uint32_t unk4c;
    uint64_t* entries;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t flag;
    uint8_t unk71;
    uint8_t unk72;
};

static inline void StoreHalfword(uint8_t* location, uint16_t value)
{
    *reinterpret_cast<uint16_t*>(location) = value;
}

Loader* BSResourceAssetLoader_ctor_bool(Loader* self, bool flag)
{
    self->unk08 = 0xffff0001;
    self->vtable = BSResourceAssetLoader_vftable;
    reinterpret_cast<void (*)(void*)>(&BSTObjectArenaScrapAllocBase_ctor)(&self->unk10);

    self->unk18 = 0;
    self->unk20 = &self->unk18;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk38 = 0;
    self->unk40 = 0;
    self->unk48 = 0;
    MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&self->entries, 0x1000, 8);

    self->unk58 = 0;
    (&self->unk60)[0] = 0;
    uint64_t* values = self->entries;
    uint64_t count = 64;
    self->unk68 = 0;
    self->flag = flag;
    StoreHalfword(&self->unk71, 0);

    for (; count != 0; --count)
    {
        values[0] = 0;
        values[1] = 0;
        values[2] = 0;
        values += 8;
        values[-5] = 0;
        values[-4] = 0;
        values[-3] = 0;
        values[-2] = 0;
        values[-1] = 0;
    }

    return self;
}
}   // namespace ns_BSResourceAssetLoader_ctor_bool

// @f4 0x14170b890
namespace ns_BShkbUtils_CreateStateArrayFunctor_ctor {
struct Node;
struct Source;

// src: reasoned name
struct Object {
    char unknown000[8];
    Node* head;
    Node** tail;
    void* slots[4];
    uint32_t count;
    char unknown03c[4];
    Source* source;
    int32_t index;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);

// Sets up the base, an empty list and the source, with no index.
Object* BShkbUtils_CreateStateArrayFunctor_ctor(Object* object, Source* source)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->head = 0;
    object->tail = &object->head;
    object->slots[0] = 0;
    object->slots[1] = 0;
    object->slots[2] = 0;
    object->slots[3] = 0;
    ((uint32_t*)object)[0x38/4] = 0;
    object->source = source;
    object->index = -1;
    return object;
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_ctor

// @f4 0x14170baa0
namespace ns_hkbAnimationBindingWithTriggers_Trigger_ctor {
// Base of Havok's reference-counted objects: the low half of the counter word is the reference count, the high half
// the memory size, and objects whose size is zero are not counted.  src: Havok SDK naming
class hkReferencedObject {
public:
    virtual ~hkReferencedObject() throw();
    virtual void unknown1() throw();
    virtual void unknown2() throw();
    virtual void deleteThisReferencedObject() throw();

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void addReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
        }
    }

    void removeReference() throw()
    {
        if (getMemorySizeAndFlags() != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                                        newValue, oldValue)) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// Counted pointer to a Havok object.  src: Havok SDK naming
template <class T>
class hkRefPtr {
public:
    hkRefPtr() throw() : m_pntr(0) {}

    __forceinline hkRefPtr& operator=(const hkRefPtr& other)
    {
        T* pntr = other.m_pntr;
        if (pntr) {
            pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = pntr;
        return *this;
    }

    T* m_pntr;
};

// A number and the object it belongs to.
struct NumberedObject {
    NumberedObject(uint32_t value) { number = value; }

    uint32_t number;
    hkRefPtr<hkReferencedObject> object;
};

// A key with a numbered object.
struct KeyedReference {
    KeyedReference(const KeyedReference& other);

    uint32_t key;
    NumberedObject value;
};

// Copies the key and the number and takes a reference on the other's object.
KeyedReference::KeyedReference(const KeyedReference& other) : key(other.key), value(other.value.number)
{
    value.object = other.value.object;
}
}   // namespace ns_hkbAnimationBindingWithTriggers_Trigger_ctor

// @f4 0x14170bb60
namespace ns_AnimationGraphData_WeightedClipData_ctor_AnimationGraphData_WeightedClipData {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t AnimationGraphData_WeightedClipData_ctor_AnimationGraphData_WeightedClipData(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    BSFixedString_ctor_BSFixedString((arg1 + 8), (arg2 + 8));
    BSFixedString_ctor_BSFixedString(arg1 + 0x10, arg2 + 0x10);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value9;
    const uint32_t value11 = *reinterpret_cast<const uint32_t*>(arg2 + 0x24);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value11;
    const uint8_t value13 = *reinterpret_cast<const uint8_t*>(arg2 + 0x28);
    *reinterpret_cast<uint8_t*>(arg1 + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value13));
    const uint8_t value15 = *reinterpret_cast<const uint8_t*>(arg2 + 0x29);
    *reinterpret_cast<uint8_t*>(arg1 + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value15));
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2a);
    *reinterpret_cast<uint8_t*>(arg1 + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    return arg1;
}
}   // namespace ns_AnimationGraphData_WeightedClipData_ctor_AnimationGraphData_WeightedClipData

// @f4 0x14170bbd0
namespace ns_AnimationGraphData_WeightedClipData_ctor_BShkbUtils {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    float m18; // +0x18
    float m1c; // +0x1c
    float m20; // +0x20
    float m24; // +0x24
    uint8_t m28; // +0x28
    unsigned char m29; // +0x29
    unsigned char m2a; // +0x2a
};

void BSFixedString_ctor_char(void*, void*);

void* AnimationGraphData_WeightedClipData_ctor_BShkbUtils(Object2* apArg1, Object* apArg2, void* apArg3, void* apArg4, float apArg5, float apArg6, float apArg7, float apArg8, unsigned char apArg9, unsigned char apArg10, unsigned char apArg11)
{
    apArg1->m0 = apArg2->m0;
    BSFixedString_ctor_char(&apArg1->m8, apArg3);
    BSFixedString_ctor_char(&apArg1->m10, apArg4);
    apArg1->m18 = apArg5;
    apArg1->m1c = apArg6;
    apArg1->m28 = apArg9;
    apArg1->m29 = apArg10;
    apArg1->m20 = apArg7;
    apArg1->m24 = apArg8;
    apArg1->m2a = apArg11;
    return apArg1;
}
}   // namespace ns_AnimationGraphData_WeightedClipData_ctor_BShkbUtils

// @f4 0x14170bc80
namespace ns_hkbEventProperty_ctor_hkbEventProperty {
// A reference-counted object (count in the low 16 bits of +0x08).  src: reasoned name
struct RefObject
{
    void (**m_pVtable)(void* self);  // 0x00
    uint16_t m_uRefCount;                        // 0x08
    uint16_t m_uFlags;                           // 0x0a
};

// src: reasoned name — increments the reference count.
static inline void AddRef(RefObject* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old + 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);
}

// src: reasoned name — decrements the reference count and releases at zero.
static inline void Release(RefObject* object)
{
    uint32_t old;
    uint32_t next;
    do
    {
        old = *(uint32_t*)&object->m_uRefCount;
        next = ((old - 1) ^ old) & 0xffffu;
        next ^= old;
    } while ((uint32_t)_InterlockedCompareExchange((long*)&object->m_uRefCount, next, old) != old);

    if ((uint16_t)next == 0)
        object->m_pVtable[3](object);
}

// src: reasoned name
struct Self
{
    uint32_t m_uField0;   // 0x00
    uint8_t m_auGap04[4];
    RefObject* m_pRef;    // 0x08
};

// src: reasoned name — copies the value and its reference.
Self* hkbEventProperty_ctor_hkbEventProperty(Self* self, const Self* rhs)
{
    self->m_uField0 = rhs->m_uField0;
    self->m_pRef = NULL;

    RefObject* object = rhs->m_pRef;
    if (object && object->m_uFlags)
        AddRef(object);

    RefObject* old = self->m_pRef;
    if (old && old->m_uFlags)
        Release(old);

    self->m_pRef = object;
    return self;
}
}   // namespace ns_hkbEventProperty_ctor_hkbEventProperty

// @f4 0x14170bd30
namespace ns_hkbEventProperty_ctor_int_hkbEventPayload {
struct Object;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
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

void* hkbEventProperty_ctor_int_hkbEventPayload(Object* apArg1, int apArg2, void* apArg3)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = 0;
    if (apArg3 != 0)
    {
        HkAddReference(apArg3);
    }
    if (apArg1->m8 != 0)
    {
        HkRemoveReference(apArg1->m8);
    }
    apArg1->m8 = apArg3;
    return apArg1;
}
}   // namespace ns_hkbEventProperty_ctor_int_hkbEventPayload

// @f4 0x14170bdf0
namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_dtor {
void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSScrapArray_hkRefPtr_hkbBehaviorGraph_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_dtor

// @f4 0x14170be10
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_dtor {
void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_dtor(void* apArg1)
{
    BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18));
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_dtor

// @f4 0x14170be70
namespace ns_BSTObjectArena_dtor_BShkbUtils {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint64_t val;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbUtils

// @f4 0x14170bf90
namespace ns_BSTObjectArena_dtor_BShkbUtils_2 {
struct DeferredSlot {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(DeferredSlot* slot, void* obj);

struct DeferredMgr {
    uint8_t pad00[0x22700];
    DeferredSlot slots[32];
    volatile uint32_t currentIndex;

    void Push(void* apObj) {
        uint32_t s = currentIndex + (32U - 1U);
        BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&slots[static_cast<size_t>(s) & (32U - 1U)], apObj);
    }
};

extern "C" {
extern DeferredMgr* BSTSingletonSDMBase_pinstanceS;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void* obj);

void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
void BSTObjectArenaScrapAllocBase_dtor(void* q);
}

struct Item {
    uint64_t unk00;
    void* obj;
    __forceinline ~Item() {
        void* p = obj;
        if (p) {
            DeferredMgr* mgr = BSTSingletonSDMBase_pinstanceS;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(p)) {
                mgr->Push(p);
            }
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// src: PC_PDB_2019 0x14170bf90
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BShkbUtils_2

// @f4 0x14170c200
namespace ns_hkArray_dtor_BShkbUtils {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 16-byte array element.
struct Element16
{
    uint64_t data[2];
};

// hkArray<Element16> (hkArrayBase layout: data, size, capacity with the "don't deallocate" flag in the top bit).
struct Element16Array
{
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    Element16* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArray_dtor_BShkbUtils();
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Empties the array and returns its buffer to the container heap unless the buffer is not owned.
void Element16Array::hkArray_dtor_BShkbUtils()
{
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Element16));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_dtor_BShkbUtils

// @f4 0x14170c330
namespace ns_hkRefPtr_hkaAnimation_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkaAnimation_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkaAnimation_dtor

// @f4 0x14170c390
namespace ns_hkRefPtr_hkbStringEventPayload_dtor {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hkbStringEventPayload_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hkbStringEventPayload_dtor

// @f4 0x14170c420
namespace ns_BSResourceAssetLoader_Entry_dtor {
struct EntryNode {
    uint64_t fields[4];
};

extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_BGSAIWorldLocation_3(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[32];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (32U - 1U);
        Buckets[s & (32U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[17632];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS;

struct RHandle {
    uint64_t prefix;
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x14170c420
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResourceAssetLoader_Entry_dtor

// @f4 0x14170c490
namespace ns_hkbAnimationBindingWithTriggers_Trigger_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x10.  src: reasoned
struct HavokReferenceOwner {
    void ClearReference();

    uint8_t unk000[0x10];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace ns_hkbAnimationBindingWithTriggers_Trigger_dtor

// @f4 0x14170c530
namespace ns_hkbAssetLoader_operator_delete {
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

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkbAssetLoader_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkbAssetLoader_operator_delete

// @f4 0x14170c5c0
namespace ns_hkRefPtr_hkaSkeletonMapper_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hkaSkeletonMapper_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkaSkeletonMapper_operator_assign

// @f4 0x14170c650
namespace ns_hkRefPtr_hkbCharacterSetup_operator_assign {
struct HavokClass;
struct StatisticsCollector;

union ReferenceState
{
    long word;
    struct
    {
        uint32_t count : 16;
        uint32_t allocationSize : 16;
    } fields;
};

struct HavokObject
{
    virtual ~HavokObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector* collector) const;
    virtual void DeleteThisReferencedObject() const;

    union
    {
        volatile long word;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
    } state;

    void AddReference()
    {
        if (!state.halves.allocationSize)
            return;

        ReferenceState previous;
        ReferenceState incremented;
        do
        {
            previous.word = state.word;
            incremented = previous;
            ++incremented.fields.count;
        }
        while (_InterlockedCompareExchange(&state.word, incremented.word, previous.word) != previous.word);
    }

    void RemoveReference()
    {
        if (!state.halves.allocationSize)
            return;

        long previous;
        long decremented;
        do
        {
            previous = state.word;
            decremented = (previous & ~0xffff) | ((previous - 1) & 0xffff);
        }
        while (_InterlockedCompareExchange(&state.word, decremented, previous) != previous);

        if (!static_cast<uint16_t>(decremented))
            DeleteThisReferencedObject();
    }
};

struct HavokReference
{
    HavokObject* object;
    void hkRefPtr_hkbCharacterSetup_operator_assign(HavokObject* replacement);
};

void HavokReference::hkRefPtr_hkbCharacterSetup_operator_assign(HavokObject* replacement)
{
    if (replacement)
        replacement->AddReference();
    HavokObject* previous = object;
    if (previous)
        previous->RemoveReference();
    object = replacement;
}
}   // namespace ns_hkRefPtr_hkbCharacterSetup_operator_assign

// @f4 0x14170c6e0
namespace ns_BSFlattenedBoneRef_operator_assign {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// A reference-counted pointer and a 32-bit value; BSFlattenedBoneRef_operator_assign is its copy assignment: the pointer as a counted
// assignment written out (new reference taken before the old one is dropped), then the value.
struct PointerWithValuec6e0
{
	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08

	PointerWithValuec6e0& BSFlattenedBoneRef_operator_assign(const PointerWithValuec6e0& a_source);
};

PointerWithValuec6e0& PointerWithValuec6e0::BSFlattenedBoneRef_operator_assign(const PointerWithValuec6e0& a_source)
{
	NiRefObject* object = a_source.m_object.m_object;
	NiRefObject* old = m_object.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_object.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
	m_value = a_source.m_value;
	return *this;
}
}   // namespace ns_BSFlattenedBoneRef_operator_assign

// @f4 0x14170c7a0
namespace ns_hkbEventProperty_operator_assign {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_14170c7a0 {
    // Starts empty.
    hkRefPtr_14170c7a0() : object(0) {}
    // Takes the new reference, drops the old one.
    __forceinline hkRefPtr_14170c7a0& operator=(hkReferencedObject* pointer)
    {
        if (pointer)
            pointer->addReference();
        if (object)
            object->removeReference();
        object = pointer;
        return *this;
    }
    hkReferencedObject* object;
};

// A value with a reference-counted Havok object.  src: reasoned
struct HavokValueReference {
    void Assign(const HavokValueReference& other);

    int32_t value;
    hkRefPtr_14170c7a0 object;
};

// src: reasoned (assignment: copies the value and the reference)
void HavokValueReference::Assign(const HavokValueReference& other)
{
    value = other.value;
    object = other.object.object;
}
}   // namespace ns_hkbEventProperty_operator_assign

// @f4 0x14170c8d0
namespace ns_hkStringPtr_operator_ne {
namespace hkString
{
    int strCmp(const char* a, const char* b);
}

// src: PC_PDB_2019 0x14170c8d0
class hkStringPtr
{
public:
    unsigned int operator!=(const char* cptr) const;

private:
    const char* m_stringAndFlag;

    const char* cString() const
    {
        return (const char*)((uintptr_t)m_stringAndFlag & ~(uintptr_t)1);
    }

    int compareTo(const char* rhs) const
    {
        const char* lhs = cString();
        if (lhs && rhs)
            return hkString::strCmp(lhs, rhs);
        if (lhs)
            return 1;
        if (rhs)
            return -1;
        return 0;
    }
};

unsigned int hkStringPtr::operator!=(const char* cptr) const
{
    return compareTo(cptr) != 0;
}
}   // namespace ns_hkStringPtr_operator_ne

// @f4 0x14170cc00
namespace ns_CompileExpressionFunctor_operator_call_hkbContext_hkbModifier_BShkbUtils_RecursionParameters {
// src: reasoned; a form whose type byte (+0x43) is checked against 0x49 before calling vtable slot 14
class Form {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    char unk08[0x3b];
    unsigned char type;  // 43
};

// src: reasoned; calls slot 14 on forms of type 0x49, always returns true (a visitor). Name unknown.
bool CompileExpressionFunctor_operator_call_hkbContext_hkbModifier_BShkbUtils_RecursionParameters(void* unused0, void* unused1, Form* form)
{
    if (form->type == 0x49) {
        form->Slot14();
    }
    return true;
}
}   // namespace ns_CompileExpressionFunctor_operator_call_hkbContext_hkbModifier_BShkbUtils_RecursionParameters

// @f4 0x14170cc20
namespace ns_CompileExpressionFunctor_operator_call_BShkbUtils {
extern "C" uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern "C" uint8_t BSTArrayBase_IAllocatorFunctor_vftable;

struct Trailer
{
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

struct Context
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct CapView
{
    volatile uint32_t cap;
};

struct SourceItem
{
    uint8_t unk00[0x50];
    Trailer* unk50;
    void* unk58;
    uint8_t unk60[8];
    volatile uint32_t unk68;
};

struct Source
{
    uint8_t unk00[0xd0];
    SourceItem** items;
    int32_t count;
    Trailer* trailer;
};

struct Meta
{
    uint8_t unk00[8];
    uint16_t unk08;
};

struct Owner
{
    uint8_t unk00[8];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Entry
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t unk14;
};

struct Functor
{
    void* vtable;
    Owner* allocator;
};

extern "C" void hkbBehaviorLinkingUtils_compileExpressionConditions(Context* context, void* data);
extern "C" void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                              uint32_t capacity, uint32_t count, uint32_t itemSize);
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor,
                                  uint32_t capacity, uint32_t itemSize);

// src: PC_PDB_2019 0x14170cc20
bool CompileExpressionFunctor_operator_call_BShkbUtils(void* unused, Context* context, Source* source,
                   Meta* meta, Owner* owner)
{
    int32_t count = source->count;
    void* contextValue = context->unk10;
    uint32_t capacity = owner->allocator.capacity;

    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = owner;
    BSTArrayBase_SetAllocSize(&owner->base, reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                  capacity, static_cast<uint32_t>(count), 0x18);

    int64_t index = 0;
    for (; index < static_cast<int64_t>(count); ++index)
    {
        SourceItem* item = source->items[index];
        Trailer* first = item->unk50;
        void* second = item->unk58;
        if (first)
            hkbBehaviorLinkingUtils_compileExpressionConditions(context, &first->unk10);
        if (second)
        {
            CapView* capView = (CapView*)&owner->allocator.capacity;
            uint32_t itemCapacity = capView->cap;
            uint16_t code = meta->unk08;
            uint32_t field = item->unk68;
            functor.allocator = owner;
            functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            uint32_t slot = BSTArrayBase_AddUninitialized(&owner->base,
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), itemCapacity, 0x18);
            functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
            if (slot != 0xffffffff)
            {
                Entry* entry = static_cast<Entry*>(owner->allocator.data) + slot;
                if (entry)
                {
                    entry->unk00 = second;
                    entry->unk10 = field;
                    entry->unk08 = contextValue;
                    entry->unk14 = code;
                }
            }
        }
    }

    Trailer* tail = source->trailer;
    void* pending = 0;
    if (tail)
        pending = &tail->unk10;
    if (pending)
        hkbBehaviorLinkingUtils_compileExpressionConditions(context, pending);
    return true;
}
}   // namespace ns_CompileExpressionFunctor_operator_call_BShkbUtils

// @f4 0x14170cee0
namespace ns_BSTTuple_BSFixedString_int_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_int_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTTuple_BSFixedString_int_scalar_deleting_dtor

// @f4 0x14170cf40
namespace ns_hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor {
// hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor: clears a 16-bit-counted resource pointer (dropping its reference, deleting the
// resource with the last one) and returns the pointer holder.

struct Ref16Resource
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    long refWord;
};

struct Ref16Ptr
{
    Ref16Ptr* hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor();

    Ref16Resource* ptr;
};

Ref16Ptr* Ref16Ptr::hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor()
{
    Ref16Resource* resource = ptr;
    if (resource && reinterpret_cast<unsigned short*>(&resource->refWord)[1] != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = resource->refWord;
            newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
        } while (_InterlockedCompareExchange(&resource->refWord, newValue, oldValue) != oldValue);
        if (static_cast<unsigned short>(newValue) == 0) {
            resource->DeleteThis();
        }
    }
    ptr = 0;
    return this;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_scalar_deleting_dtor

// @f4 0x14170cfb0
namespace ns_BSResourceAssetLoader_scalar_deleting_dtor {
void BSResourceAssetLoader_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSResourceAssetLoader; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSResourceAssetLoader(void* object, uint32_t flags) {
    BSResourceAssetLoader_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 120 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSResourceAssetLoader_scalar_deleting_dtor

// @f4 0x14170d010
namespace ns_ClipAddingFunctor_scalar_deleting_dtor {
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

// src: RTTI (.?AVClipAddingFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class ClipAddingFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~ClipAddingFunctor() {}
};

// src: RTTI (slot 0 of ClipAddingFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ClipAddingFunctor* object, unsigned int flags)
{
    object->ClipAddingFunctor::~ClipAddingFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ClipAddingFunctor_scalar_deleting_dtor

// @f4 0x14170d060
namespace ns_CompileExpressionFunctor_scalar_deleting_dtor {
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

// src: RTTI (.?AVCompileExpressionFunctor@?A0xd280367f@@; in an anonymous namespace in the original)
class CompileExpressionFunctor : public BShkbUtils::GraphInspectionFunctor {
public:
    virtual ~CompileExpressionFunctor() {}
};

// src: RTTI (slot 0 of CompileExpressionFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CompileExpressionFunctor* object, unsigned int flags)
{
    object->CompileExpressionFunctor::~CompileExpressionFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CompileExpressionFunctor_scalar_deleting_dtor

// @f4 0x14170d0b0
namespace ns_BSResourceAssetLoader_Entry_scalar_deleting_dtor {
class BSAnimationDBData;

namespace BShkbHkxDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x44e0];

        EntryBucketQueue<AnimationEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BShkbHkxDB::DBTraits>* BSTSingletonSDMBase_pinstanceS;

namespace
{
    class BSResourceAssetLoader
    {
    public:
        class Entry
        {
        public:
            void* pUnk00;
            BSResource::AnimationEntry* pEntry;

            void* BSResourceAssetLoader_Entry_scalar_deleting_dtor(unsigned int uiFlags);
        };
    };
}

// src: PC_PDB_2019 0x14170d0b0
void* BSResourceAssetLoader::Entry::BSResourceAssetLoader_Entry_scalar_deleting_dtor(unsigned int uiFlags)
{
    BSResource::AnimationEntry* pResource = pEntry;
    if (pResource)
    {
        BSResource::EntryDB<BShkbHkxDB::DBTraits>* pDatabase = BSTSingletonSDMBase_pinstanceS;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace ns_BSResourceAssetLoader_Entry_scalar_deleting_dtor

// @f4 0x14170d160
namespace ns_hkbAssetLoader_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAssetLoader_scalar_deleting_dtor

// @f4 0x14170d1c0
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Add {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x14170d1f0
namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_int {
extern "C" void* BSTObjectArena_Reserve_BShkbUtils(void* self);
extern "C" void BSFixedString_ctor_BSFixedString(void* dst, void* src);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

struct Cls_arg {
    uint8_t unk00[8];
    uint32_t field08;
};

extern "C" uint32_t BSTObjectArena_Add_BSTTuple_BSFixedString_int(Cls* self, Cls_arg* arg)
{
    void* obj = BSTObjectArena_Reserve_BShkbUtils(self);
    if (obj != nullptr) {
        BSFixedString_ctor_BSFixedString(obj, arg);
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(obj) + 8) = arg->field08;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSTTuple_BSFixedString_int

// @f4 0x14170d240
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Add {
uint64_t BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve();
uint64_t LoadedBehavior_ctor_LoadedBehavior(uint64_t, uint64_t);

uint32_t BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Add(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    LoadedBehavior_ctor_LoadedBehavior(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x14170d280
namespace ns_BSTObjectArena_Add_BShkbUtils_StateMachineActivated {
// A 0x20-byte record of four pointer-sized fields.
struct Record
{
    void* fields[4];
};

// Pool of records; the live count sits at 0x38.
struct RecordPool
{
    uint8_t header[0x38];
    int count;  // 0x38

    Record* BSTObjectArena_Reserve_BShkbUtils_4();
    int BSTObjectArena_Add_BShkbUtils_StateMachineActivated(const Record* record);
};

// Adds a copy of the record and returns its index.
int RecordPool::BSTObjectArena_Add_BShkbUtils_StateMachineActivated(const Record* record)
{
    Record* slot = BSTObjectArena_Reserve_BShkbUtils_4();
    if (slot)
        new (slot) Record(*record);
    return count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BShkbUtils_StateMachineActivated

// @f4 0x14170d2d0
namespace ns_BSTObjectArena_Add_AnimationGraphData_WeightedClipData {
uint64_t BSTObjectArena_Reserve_BShkbUtils_5();
uint64_t AnimationGraphData_WeightedClipData_ctor_AnimationGraphData_WeightedClipData(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add_AnimationGraphData_WeightedClipData(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_BShkbUtils_5();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    AnimationGraphData_WeightedClipData_ctor_AnimationGraphData_WeightedClipData(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace ns_BSTObjectArena_Add_AnimationGraphData_WeightedClipData

// @f4 0x14170d330
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_AddUninitialized {
struct BSBoneLODSetting;  // BSBoneLODSetting

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBoneLODSettingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSBoneLODSetting) */);
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14170d370
namespace ns_BSTArray_AddUninitialized_BShkbUtils {
struct BShkbUtils_StateRecursionData;  // BShkbUtils::StateRecursionData
class ScrapHeap;

// BSTArray<BShkbUtils::StateRecursionData, BSScrapArrayAllocator>
struct BShkbUtils_StateRecursionDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BShkbUtils_StateRecursionDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BShkbUtils::StateRecursionData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbUtils

// @f4 0x14170d3b0
namespace ns_BSTArray_AddUninitialized_BShkbUtils_2 {
struct HkRefPtrHkbBehaviorGraph;  // hkRefPtr<hkbBehaviorGraph>
class ScrapHeap;

// BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>
struct HkRefPtrHkbBehaviorGraphArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HkRefPtrHkbBehaviorGraphArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BShkbUtils_2

// @f4 0x14170d3f0
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BShkbUtils {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BShkbUtils(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BShkbUtils

// @f4 0x14170d440
namespace ns_BSTObjectArena_Allocate_BShkbUtils {
uint64_t BSTObjectArena_Reserve_BShkbUtils_3();

uint64_t BSTObjectArena_Allocate_BShkbUtils()
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_BShkbUtils_3();
    if (!(callResult1 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 0;
        return callResult1;
    }
    return callResult1;
}
}   // namespace ns_BSTObjectArena_Allocate_BShkbUtils

// @f4 0x14170d460
namespace ns_BSTScatterTableHeapAllocator_Allocate_BShkbUtils {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BShkbUtils(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BShkbUtils

// @f4 0x14170d4b0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BShkbUtils_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BShkbUtils_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BShkbUtils_2

// @f4 0x14170d520
namespace ns_BSTObjectArena_Begin_BShkbUtils {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BShkbUtils();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BShkbUtils() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbUtils

// @f4 0x14170d590
namespace ns_BSTObjectArena_Begin_BShkbUtils_2 {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_Begin_BShkbUtils_2();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_Begin_BShkbUtils_2() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_Begin_BShkbUtils_2

// @f4 0x14170d600
namespace ns_BShkbUtils_CreateStateArrayFunctor_Begin {
struct Pair
{
    uint64_t first;
    uint64_t second;
    Pair(uint64_t a, uint64_t b) : first(a), second(b) {}
    Pair(const Pair& o) : first(o.first), second(o.second) {}
};

struct Owner
{
    char pad[0x200];
    uint64_t limit;
};

struct Range
{
    char pad0[8];
    uint64_t link;
    char pad1[0x18 - 0x10];
    Owner* owner;
    char pad2[0x28 - 0x20];
    uint64_t begin;
    uint64_t cur;

    uint64_t Resolve() const
    {
        uint64_t r = begin;
        if (owner)
        {
            const uint64_t* lim = &owner->limit;
            if (r >= (uint64_t)lim)
            {
                uint64_t v = *lim;
                if (v)
                    r = v;
            }
        }
        return r;
    }

    Pair BShkbUtils_CreateStateArrayFunctor_Begin();
};

Pair Range::BShkbUtils_CreateStateArrayFunctor_Begin()
{
    return cur == begin ? Pair(Resolve(), 0) : Pair(link ? cur : 0, link);
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_Begin

// @f4 0x14170d6a0
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear {
// A reference-counted Havok object referenced by hkRefPtr. src: PDB 1.10.155
struct hkbBehaviorGraphRef {
    void** vtable;                 // +0
    long references;               // +8, packed: low word = refcount, high word = allocated size
};

// A single smart pointer slot in the array. src: PDB 1.10.155
typedef hkbBehaviorGraphRef* hkRefPtr_hkbBehaviorGraph;

// Lowers only the 16-bit reference count, leaving the allocated size intact.
static inline long StepRefCount(long value)
{
    return (value & 0xFFFF0000u) | ((value - 1) & 0xFFFFu);
}

// Stand-in for BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>.
// src: PC_PDB_2019 0x14170d6a0
class BSTArrayScrapArray {
public:
    char pad0[8];
    hkRefPtr_hkbBehaviorGraph* pBuffer;   // +8
    char pad1[0x8];
    uint32_t size;                        // +0x18 (BSTArrayBase)
};

// BSScrapArrayAllocator::Deallocate. src: call graph
extern "C" void BSScrapArrayAllocator_Deallocate(BSTArrayScrapArray* p);

void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear(BSTArrayScrapArray* p, bool abFreeMemory)  // src: PC_PDB_2019 0x14170d6a0
{
    hkRefPtr_hkbBehaviorGraph* pBuffer = p->pBuffer;
    if (pBuffer != nullptr) {
        uint32_t iSize = p->size;
        if (iSize != 0) {
            uint64_t i;
            for (i = iSize; i != 0; --i) {
                hkbBehaviorGraphRef* pElem = *pBuffer;
                if (pElem != nullptr && *(uint16_t*)((char*)pElem + 0xa) != 0) {
                    long oldRefs;
                    long newRefs;
                    do {
                        oldRefs = pElem->references;
                        newRefs = StepRefCount(oldRefs);
                    } while (_InterlockedCompareExchange(
                                 &pElem->references, newRefs, oldRefs) != oldRefs);
                    if ((uint16_t)newRefs == 0) {
                        ((void (*)(hkbBehaviorGraphRef*))pElem->vtable[3])(pElem);
                    }
                }
                *pBuffer++ = nullptr;
            }
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(p);
        }
        p->size = 0;
    }
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_Clear

// @f4 0x14170d750
namespace ns_BSTObjectArena_Clear_BShkbUtils {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    uint64_t a;
    uint64_t b;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbUtils

// @f4 0x14170d8a0
namespace ns_BSTObjectArena_Clear_BShkbUtils_2 {
// The real name is BSTObjectArena<`anonymous namespace'::BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::Clear,
// but the element type lives in an anonymous namespace, so this stand-in is spelled with a placeholder name.
struct EntryBase;
struct EntryQueue { char Storage[24]; };

struct EntryBase;
void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(EntryQueue* apQueue, EntryBase* apEntry);
struct EntryQueueSet {
    char Pad[0x22700];
    EntryQueue aQueues[32];
    volatile unsigned int uiIndex;
    void Push(EntryBase* apEntry) {
        unsigned int s = uiIndex + (32U - 1U);
        BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&aQueues[static_cast<size_t>(s) & (32U - 1U)], apEntry);
    }
};

class BSTObjectArenaScrapAlloc {
public:
    void Deallocate(void* p) const;
    void* pAllocatorState;
};

struct AssetLoaderEntry {
    void* pOwner;
    EntryBase* pEntry;
};

struct ArenaPage {
    char Data[0x200];
    ArenaPage* pNext;
};

extern EntryQueueSet* BSTSingletonSDMBase_pinstanceS;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryBase* apEntry);


class AssetEntryArena : public BSTObjectArenaScrapAlloc {
public:
    ArenaPage* pHead;
    ArenaPage** ppTail;
    ArenaPage* pCurr;
    ArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void ReleasePage(ArenaPage* apPage, bool abFreeMemory)
    {
        if (abFreeMemory) {
            Deallocate(apPage);
        } else {
            apPage->pNext = pAvail;
            pAvail = pHead;
        }
    }

    // BSTObjectArena_Clear_BShkbUtils
    void Clear(bool abFreeMemory);
};

void AssetEntryArena::Clear(bool abFreeMemory)
{
    while (Size) {
        AssetLoaderEntry* pItem = (AssetLoaderEntry*)pCurrHeadPos;
        EntryBase* pEntry = pItem->pEntry;
        if (pEntry) {
            EntryQueueSet* pSet = BSTSingletonSDMBase_pinstanceS;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                pSet->Push(pEntry);
            }
        }
        pCurrHeadPos += sizeof(AssetLoaderEntry);
        ArenaPage* pPage = pHead;
        if (pCurrHeadPos >= (char*)pPage + 0x200) {
            ArenaPage* pNext = pPage->pNext;
            if (pPage == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = (char*)pNext;
            }
            ReleasePage(pPage, abFreeMemory);
            pHead = pNext;
        }
        --Size;
    }
    while (pHead) {
        ArenaPage* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = (char*)pNext;
        }
        ReleasePage(pHead, abFreeMemory);
        pHead = pNext;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail) {
            ArenaPage* pNext = pAvail->pNext;
            Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BShkbUtils_2

// @f4 0x14170da30
namespace ns_BSTObjectArena_ClearFront_BShkbUtils {
// A 16-byte entry whose two reference-tracked pointers are released by the
// engine's reference helper.  src: reasoned (release helper only reads the
// first pointer and never advances past the entry).
struct RefEntry {
    void* resource;
    void* owner;
};

// A page of entries plus the link to the next page.  The link sits directly
// after the 32 entries, which is the address the cursor is compared against.
struct RefPage {
    RefEntry entries[32];
    RefPage* next;
};

// Cursor over a paged array of reference-tracked entries.  src: reasoned
// (release-current-then-advance shape shared with the neighbouring helpers).
struct RefCursor {
    void* unk00;
    RefPage* page;
    void** unk10;
    RefPage* unk18;
    RefPage* freePage;
    void* unk28;
    RefEntry* cursor;
    uint32_t liveCount;
};

// Releases the reference held by one entry.
void BSFixedString_dtor(RefEntry* entry);

// Moves the cursor to the next page; recycles or frees the page just left.
void BSTObjectArena_RemoveHeadPage_BShkbUtils(RefCursor* self, bool releasePage);

void BSTObjectArena_ClearFront_BShkbUtils(RefCursor* self, bool releasePage)
{
    BSFixedString_dtor(self->cursor);
    self->cursor += 1;
    if (self->cursor >= self->page->entries + 32)
        BSTObjectArena_RemoveHeadPage_BShkbUtils(self, releasePage);
    self->liveCount--;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbUtils

// @f4 0x14170da80
namespace ns_BSTObjectArena_ClearFront_BShkbUtils_2 {
class BSAnimationDBData;
namespace BShkbHkxDB {struct DBTraits;}
namespace BSResource {
struct EntryBase {};
class EntryDBBaseUtil {public:static bool ReleaseEntryAction(EntryBase*);};
template<class Traits>class EntryDB;
template<class Traits,class DB>struct EntryDBTraits {struct CArgs;};
template<class T,class Args>class Entry:public EntryBase {};
template<class T>class EntryQueue {public:unsigned char queueState[24];void Push(T*);};
template<class T,unsigned int Count>struct EntryBucketQueue {
    EntryQueue<T> Buckets[Count];
    volatile unsigned int uiStep;
    void Push(T* entry) {
        unsigned int index=uiStep+Count-1;
        index&=Count-1;
        Buckets[index].Push(entry);
    }
};
}
typedef BSResource::Entry<BSAnimationDBData*,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs> AnimationEntry;
struct AnimationDBABI {
    unsigned char databaseState[0x22700];
    BSResource::EntryBucketQueue<AnimationEntry,32> ReleaseQueue;
};
extern AnimationDBABI* BSTSingletonSDMBase_pinstanceS;
namespace BSResource {
template<class T,class DB>class RHandleType {
public:
    T* pEntry;
    ~RHandleType() {
        T* entry=pEntry;
        if(entry) {
            AnimationDBABI* database=BSTSingletonSDMBase_pinstanceS;
            if(EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                database->ReleaseQueue.Push(entry);
            }
        }
    }
};
}
namespace {
class BSResourceAssetLoader {
public:
    struct Entry {
        Entry* pNext;
        BSResource::RHandleType<AnimationEntry,BSResource::EntryDB<BShkbHkxDB::DBTraits> > Handle;
    };
};
}
class ScrapHeap;
class BSTObjectArenaScrapAlloc {public:ScrapHeap* heap;};
void BSTObjectArena_RemoveHeadPage_BShkbUtils_2(void*,bool);
template<class T,class Allocator,unsigned int Count>class BSTObjectArena:public Allocator {
public:
    struct Page {unsigned char Buffer[sizeof(T)*Count];Page* pNext;};
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
    void ClearFront(bool abFreeMemory);
};
// src: PC_PDB_2019 0x14170da80
 template<>void BSTObjectArena<BSResourceAssetLoader::Entry,BSTObjectArenaScrapAlloc,32>::ClearFront(bool abFreeMemory) {
    reinterpret_cast<BSResourceAssetLoader::Entry*>(pCurrHeadPos)->~Entry();
    pCurrHeadPos+=sizeof(BSResourceAssetLoader::Entry);
    if(pCurrHeadPos>=reinterpret_cast<char*>(pHead)+32*sizeof(BSResourceAssetLoader::Entry)) {
        BSTObjectArena_RemoveHeadPage_BShkbUtils_2(this,abFreeMemory);
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BShkbUtils_2

// @f4 0x14170db70
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbUtils {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString_1405cf000 {
    void* unk00;
    uint32_t unk08;
    uint32_t pad0c;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbUtils(BSFixedString_1405cf000* self, void* a2, const void* a3, uint32_t* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(self, a3);
    uint32_t value = *a4;
    self->unk10 = a2;
    self->unk08 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbUtils

// @f4 0x14170dbb0
namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbUtils_2 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString_14170dbb0 {
    void* data;
};

struct BSTScatterTableKernel_ConstructEntry_BShkbUtils_2_Struct {
    BSFixedString_14170dbb0 str0;
    BSFixedString_14170dbb0 str8;
    void* ptr10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BShkbUtils_2(BSTScatterTableKernel_ConstructEntry_BShkbUtils_2_Struct* self, void* a2, const void* a3, const void* a4)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(&self->str0, a3);
    BSFixedString_ctor_BSFixedString(&self->str8, a4);
    self->ptr10 = a2;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BShkbUtils_2

// @f4 0x14170dc10
namespace ns_BSTScatterTableKernel_DestructEntry_BShkbUtils {
extern "C" {
    void BSFixedString_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_0x00;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
};

void BSTScatterTableKernel_DestructEntry_BShkbUtils(TargetObject* self) {
    self->unk_field_0x10 = 0;
    BSFixedString_dtor((uint8_t*)self + 0x08);
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BShkbUtils

// @f4 0x14170dc40
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems {
struct HavokClass;
struct StatisticsCollector;

struct HavokObject
{
    virtual ~HavokObject();
    virtual const HavokClass* GetClassType() const;
    virtual void CalculateContentStatistics(StatisticsCollector*) const;
    virtual void DeleteThisReferencedObject() const;

    union ReferenceState
    {
        long word;
        volatile long atomic;
        struct
        {
            uint16_t count;
            uint16_t allocationSize;
        } halves;
        struct
        {
            unsigned long count : 16;
            unsigned long allocationSize : 16;
        } bits;
    } state;

    void RemoveReference()
    {
        if (state.halves.allocationSize)
        {
            long previous;
            uint32_t next;
            do
            {
                previous = state.atomic;
                ReferenceState updated;
                updated.word = previous;
                --updated.bits.count;
                next = updated.word;
            }
            while (_InterlockedCompareExchange(&state.atomic, next, previous) != previous);

            if (!static_cast<uint16_t>(next))
                DeleteThisReferencedObject();
        }
    }
};

struct ReferenceArray
{
    void* allocator;
    HavokObject** entries;

    void BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems(uint32_t start, uint32_t count);
};

void ReferenceArray::BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems(uint32_t start, uint32_t count)
{
    HavokObject** entry = entries + start;
    if (!count)
        return;

    size_t remaining = count;
    do
    {
        if (*entry)
            (*entry)->RemoveReference();
        *entry = 0;
        ++entry;
    }
    while (--remaining);
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_DestructItems

// @f4 0x14170dda0
namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_3 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BShkbUtils_3(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BShkbUtils_3(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_3

// @f4 0x14170de00
namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_4 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BShkbUtils_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BShkbUtils_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BShkbUtils_4

// @f4 0x14170de60
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_short {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,short,BSTScatterTableDefaultKVStorage,
// BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
// short,BSTScatterTableDefaultKVStorage> >,8> >::GetAtImpl  // src: PC_PDB_2019 0x14170de60

// Key and value of one table slot.  // src: PDB 1.10.155
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key Key_;     // +0x00  // src: PDB 1.10.155
    Value Value_; // +0x08  // src: PDB 1.10.155
};

// Composes a keyed table's storage, hash policy and allocator types.  // src: PDB 1.10.155
template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          int Size>
struct BSTScatterTableTraits
{
};

// Hashes a key.  // src: PDB 1.10.155
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// One slot: the key/value pair plus the chain link to the next slot in the bucket.
template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry<Key, Value, Storage>* pNext; // +0x10  // src: PDB 1.10.155
};

// Hands out slots from a scrap heap.  // src: PDB 1.10.155
template <class Entry>
struct BSTScatterTableScrapAllocator
{
    void* pThreadScrapHeap; // +0x00  // src: PDB 1.10.155
};

// Bucket and free counts plus the sentinel that ends every chain.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableKernel : Traits, Traits::HashPolicy
{
    bool hasValue;                           // +0x00
    unsigned int uiSize;                     // +0x04  // src: PDB 1.10.155
    unsigned int uiFree;                     // +0x08  // src: PDB 1.10.155
    unsigned int uiLastFree;                 // +0x0c  // src: PDB 1.10.155
    typename Traits::EntryType* pTerminator; // +0x10  // src: PDB 1.10.155
};

// The table itself: the above plus the bucket array.  // src: PDB 1.10.155
template <class Traits>
struct BSTScatterTableBase : BSTScatterTableKernel<Traits>, Traits::Allocator
{
    typename Traits::EntryType* pTable; // +0x20  // src: PDB 1.10.155

protected:
    bool GetAtImpl(BSFixedString const& aKey, short& aValue) const; // src: PC_PDB_2019 0x14170de60
};

// The entry and allocator shapes this table uses.  // src: PDB 1.10.155
typedef BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> FixedStringShortEntry;

// Pins the traits of the table the caller holds.  // src: reasoned
struct FixedStringShortTraits
{
    typedef FixedStringShortEntry EntryType;
    typedef BSTScatterTableDefaultHashPolicy<BSFixedString> HashPolicy;
    typedef BSTScatterTableScrapAllocator<FixedStringShortEntry> Allocator;
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
unsigned int* BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* pOut, void* pData, unsigned int uiSeed);

// Looks aKey up in the table and hands its value back through aValue.  // src: PC_PDB_2019 0x14170de60
template <class Traits>
bool BSTScatterTableBase<Traits>::GetAtImpl(BSFixedString const& aKey, short& aValue) const
{
    unsigned int uiHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&uiHash, aKey.pData, 0);

    FixedStringShortEntry* pTable = this->pTable;
    FixedStringShortEntry* pFound = nullptr;
    if (pTable != nullptr) {
        FixedStringShortEntry* pEntry = &pTable[uiHash & (this->uiSize - 1)];
        if (pEntry != nullptr && pEntry->pNext != nullptr) {
            while (pEntry->Key_.pData != aKey.pData) {
                pEntry = pEntry->pNext;
                if (pEntry == nullptr)
                    goto done;
                if (pEntry != this->pTerminator)
                    continue;
                goto done;
            }
            pFound = pEntry;
        }
    }
done:
    bool bFound = pFound != nullptr;
    if (bFound)
        aValue = pFound->Value_;
    return bFound;
}

// The one instantiation this unit needs.
template struct BSTScatterTableBase<FixedStringShortTraits>;
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_short

// @f4 0x14170df00
namespace ns_BSTScatterTableBase_GetAtImpl_BShkbUtils {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSFixedString_operator_assign_BSFixedString(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BShkbUtils(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSFixedString_operator_assign_BSFixedString(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BShkbUtils

// @f4 0x14170dfa0
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbUtils {
// BSTScatterTableEntry<ushort, hkbStateMachine*>: one slot of the hash table.
struct UshortHkbStateMachineEntry {
    uint16_t key;
    void* value;
    UshortHkbStateMachineEntry* next;
};

// BSTScatterTableKernel for keys ushort and values hkbStateMachine*: the counts of a hash table.
struct UshortHkbStateMachineEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UshortHkbStateMachineEntry* GetNewEntry(UshortHkbStateMachineEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UshortHkbStateMachineEntry* UshortHkbStateMachineEntryKernel::GetNewEntry(UshortHkbStateMachineEntry* entries)
{
    UshortHkbStateMachineEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbUtils

// @f4 0x14170e000
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbUtils_2 {
// BSTScatterTableEntry<BSFixedString, int>: one slot of the hash table.
struct BSFixedStringIntEntry {
    void* key;
    uint32_t value;
    BSFixedStringIntEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values int: the counts of a hash table.
struct BSFixedStringIntEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIntEntry* GetNewEntry(BSFixedStringIntEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIntEntry* BSFixedStringIntEntryKernel::GetNewEntry(BSFixedStringIntEntry* entries)
{
    BSFixedStringIntEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbUtils_2

// @f4 0x14170e060
namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbUtils_3 {
// BSTScatterTableEntry<BSFixedString, BSFixedString>: one slot of the hash table.
struct BSFixedStringBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSFixedString: the counts of a hash table.
struct BSFixedStringBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSFixedStringEntry* BSTScatterTableKernel_GetNewEntry_BShkbUtils_3(BSFixedStringBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSFixedStringEntry* BSFixedStringBSFixedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_BShkbUtils_3(BSFixedStringBSFixedStringEntry* entries)
{
    BSFixedStringBSFixedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BShkbUtils_3

// @f4 0x14170e1f0
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_InitialReserve

// @f4 0x14170e2a0
namespace ns_BSTBTreePolicy_MoveToNode_BShkbUtils {
// A node in the B-tree policy.  // src: PDB 1.10.155
struct BTreeNode
{
    void* Entries[6];        // +0x00
    BTreeNode* pNodes[7];    // +0x30
};

// BSTBTreePolicy<...>::MoveToNode  // src: PDB 1.10.155
void BSTBTreePolicy_MoveToNode_BShkbUtils(BTreeNode* apDestNode, unsigned int auiDestIndex, BTreeNode* apSourceNode, unsigned int auiSourceIndex, unsigned int auiCount)
{
    BTreeNode* pSrc = apSourceNode;
    BTreeNode* pDst = apDestNode;
    if (auiCount != 0)
    {
        size_t dstIdx = auiDestIndex;
        size_t byteCount = (size_t)auiCount * 8;
        size_t srcIdx = auiSourceIndex;
        memcpy_s(&pDst->Entries[dstIdx], byteCount, &pSrc->Entries[srcIdx], byteCount);
        memcpy_s(&pDst->pNodes[dstIdx + 1], byteCount, &pSrc->pNodes[srcIdx + 1], byteCount);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BShkbUtils

// @f4 0x14170e320
namespace ns_BSTBTreePolicy_NewNode_BShkbUtils {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BShkbUtils(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BShkbUtils

// @f4 0x14170e370
namespace ns_BSTScatterTableKernel_NoOpFunctor_BShkbUtils {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BShkbUtils()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BShkbUtils

// @f4 0x14170e380
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x14170e390
namespace ns_BSTObjectArena_PageEnd_BShkbUtils {
// Returns the address of the object at offset 0x200 from the given base pointer.
char* BSTObjectArena_PageEnd_BShkbUtils(char* p)
{
    return p + 0x200;
}
}   // namespace ns_BSTObjectArena_PageEnd_BShkbUtils

// @f4 0x14170e3a0
namespace ns_BSTObjectArena_PageEnd_BShkbUtils_2 {
void* BSTObjectArena_PageEnd_BShkbUtils_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEnd_BShkbUtils_2

// @f4 0x14170e3b0
namespace ns_BSTObjectArena_PageEnd_BShkbUtils_3 {
void* BSTObjectArena_PageEnd_BShkbUtils_3(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace ns_BSTObjectArena_PageEnd_BShkbUtils_3

// @f4 0x14170e3c0
namespace ns_BSTObjectArena_PageEndT_BShkbUtils {
void* BSTObjectArena_PageEndT_BShkbUtils(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEndT_BShkbUtils

// @f4 0x14170e3d0
namespace ns_BSTObjectArena_PageEndT_BShkbUtils_2 {
void* BSTObjectArena_PageEndT_BShkbUtils_2(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEndT_BShkbUtils_2

// @f4 0x14170e3e0
namespace ns_BSTArray_QAllocSize_BShkbUtils {
struct Object
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t BSTArray_QAllocSize_BShkbUtils(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTArray_QAllocSize_BShkbUtils

// @f4 0x14170e3f0
namespace ns_BSBoneLODExtraData_QBoneLOD {
struct Item
{
    uint8_t unk00[0x10];
};

struct Object
{
    Item* BSBoneLODExtraData_QBoneLOD(uint32_t index) const;

    uint8_t unk00[0x18];
    Item* items; // 0x18
};

// The address of the item at the index.
Item* Object::BSBoneLODExtraData_QBoneLOD(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSBoneLODExtraData_QBoneLOD

// @f4 0x14170e400
namespace ns_BSBoneLODTuple_QBoneName {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSBoneLODTuple_QBoneName(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSBoneLODTuple_QBoneName

// @f4 0x14170e410
namespace ns_BSBoneLODTuple_QDistance {
// src: reasoned; the object whose first word this reports.
struct ValueHolder
{
    int value;              // 0x00
};

int BSBoneLODTuple_QDistance(ValueHolder* object)
{
    return object->value;
}
}   // namespace ns_BSBoneLODTuple_QDistance

// @f4 0x14170e420
namespace ns_BSTObjectArena_QEmpty_BShkbUtils {
// src: reasoned - negated dword field test at 0x38
bool BSTObjectArena_QEmpty_BShkbUtils(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}
}   // namespace ns_BSTObjectArena_QEmpty_BShkbUtils

// @f4 0x14170e430
namespace ns_BSTObjectArena_QEmpty_BShkbUtils_2 {
// src: reasoned - negated dword field test at 0x38
bool BSTObjectArena_QEmpty_BShkbUtils_2(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}
}   // namespace ns_BSTObjectArena_QEmpty_BShkbUtils_2

// @f4 0x14170e440
namespace ns_BSResourceAssetLoader_QFoundLastFile {
struct UnkObject {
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
    uint16_t unk70;
    uint8_t unk72;
};

unsigned int BSResourceAssetLoader_QFoundLastFile(UnkObject* self) {
    return self->unk72;
}
}   // namespace ns_BSResourceAssetLoader_QFoundLastFile

// @f4 0x14170e450
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QFront {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QFront(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QFront

// @f4 0x14170e460
namespace ns_BShkbUtils_CreateStateArrayFunctor_QMaxID {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
};
int BShkbUtils_CreateStateArrayFunctor_QMaxID(const UnknownRecord* record)
{
    return record->unk48;
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_QMaxID

// @f4 0x14170e470
namespace ns_NiAVObject_QNoAnimSyncS {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QNoAnimSyncS() const;
};

// The 1-bit field at bit 19.
uint32_t Flags::NiAVObject_QNoAnimSyncS() const
{
    return (bits >> 19) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncS

// @f4 0x14170e480
namespace ns_NiAVObject_QNoAnimSyncX {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QNoAnimSyncX() const;
};

// The 1-bit field at bit 16.
uint32_t Flags::NiAVObject_QNoAnimSyncX() const
{
    return (bits >> 16) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncX

// @f4 0x14170e490
namespace ns_NiAVObject_QNoAnimSyncY {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QNoAnimSyncY() const;
};

// The 1-bit field at bit 17.
uint32_t Flags::NiAVObject_QNoAnimSyncY() const
{
    return (bits >> 17) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncY

// @f4 0x14170e4a0
namespace ns_NiAVObject_QNoAnimSyncZ {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t NiAVObject_QNoAnimSyncZ() const;
};

// The 1-bit field at bit 18.
uint32_t Flags::NiAVObject_QNoAnimSyncZ() const
{
    return (bits >> 18) & 1;
}
}   // namespace ns_NiAVObject_QNoAnimSyncZ

// @f4 0x14170e4b0
namespace ns_BSBoneLODExtraData_QNumBoneLOD {
struct Object
{
    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t BSBoneLODExtraData_QNumBoneLOD(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSBoneLODExtraData_QNumBoneLOD

// @f4 0x14170e4c0
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BShkbUtils {
// src: reasoned - indexed pointer at 0x30, index+1
void* BSTBTreePolicy_Node_QRightEntryNode_BShkbUtils(void* self, unsigned int index)
{
    return ((void**)((char*)self + 0x30))[index + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BShkbUtils

// @f4 0x14170e4d0
namespace ns_BSTHashMapBase_QSize_BShkbUtils {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BShkbUtils(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BShkbUtils

// @f4 0x14170e4e0
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QSize(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x14170e4f0
namespace ns_BSTObjectArena_QSize_BShkbUtils {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_BShkbUtils(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_QSize_BShkbUtils

// @f4 0x14170e500
namespace ns_BSTObjectArena_QSize_BShkbUtils_2 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_BShkbUtils_2(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_QSize_BShkbUtils_2

// @f4 0x14170e510
namespace ns_BSTObjectArena_QSize_BShkbUtils_3 {
struct Object
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t BSTObjectArena_QSize_BShkbUtils_3(const Object* object)
{
    return object->value;
}
}   // namespace ns_BSTObjectArena_QSize_BShkbUtils_3

// @f4 0x14170e520
namespace ns_BSTObjectArena_QSize_BShkbUtils_4 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BSTObjectArena_QSize_BShkbUtils_4(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BSTObjectArena_QSize_BShkbUtils_4

// @f4 0x14170e530
namespace ns_BShkbUtils_CreateStateArrayFunctor_QSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int BShkbUtils_CreateStateArrayFunctor_QSize(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BShkbUtils_CreateStateArrayFunctor_QSize

// @f4 0x14170e540
namespace ns_BSTScatterTableBase_QSizeImpl_BShkbUtils {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BShkbUtils(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BShkbUtils

// @f4 0x14170e550
namespace ns_BSBoneLODExtraData_QTag {
extern char BSBoneLODExtraData_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSBoneLODExtraData_QTag() const;
};

const void* BGSProcedureRangeExecState::BSBoneLODExtraData_QTag() const
{
    return &BSBoneLODExtraData_TagS;
}
}   // namespace ns_BSBoneLODExtraData_QTag

// @f4 0x14170e560
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BShkbUtils {
extern char BSTScatterTableKernel_deadbeef_342;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BShkbUtils() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BShkbUtils() const
{
    return &BSTScatterTableKernel_deadbeef_342;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BShkbUtils

// @f4 0x14170e570
namespace ns_BShkbHkxDB_ProjectDBData_QhkbProjectData {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* BShkbHkxDB_ProjectDBData_QhkbProjectData(Obj* self) { return self->m_value; }
}   // namespace ns_BShkbHkxDB_ProjectDBData_QhkbProjectData

// @f4 0x14170e580
namespace ns_BSTScatterTableBase_Rehash_BShkbUtils {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint16_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint16_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BShkbUtils_4(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BShkbUtils();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BShkbUtils() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BShkbUtils_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbUtils

// @f4 0x14170e690
namespace ns_BSTScatterTableBase_Rehash_BShkbUtils_2 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BShkbUtils_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BShkbUtils_2(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BShkbUtils_5(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbUtils_2

// @f4 0x14170e7a0
namespace ns_BSTScatterTableBase_Rehash_BShkbUtils_3 {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BShkbUtils_3();
};

extern void* ScrapHeap_Allocate_u_int64_u_int64(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BShkbUtils_6(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BShkbUtils_3()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate_u_int64_u_int64(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BShkbUtils_6(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BShkbUtils_3

// @f4 0x14170e870
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbUtils {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbUtils(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbUtils

// @f4 0x14170e8f0
namespace ns_BSTObjectArena_RemoveHeadPage_BShkbUtils_2 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_BShkbUtils_2(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BShkbUtils_2

// @f4 0x14170e970
namespace ns_BSResourceAssetLoader_ReplicateLastLoadedHandle {
// src: PC_PDB_2019 0x14170e970
// `anonymous namespace'::BSResourceAssetLoader::ReplicateLastLoadedHandle (BSAnimation/BShkbUtils.cpp): hands out
// another reference to the animation database entry loaded last, or releases the caller's handle if there is none.

namespace BSResource
{
    struct EntryBase;

    // src: PC_PDB_2019 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// The animation database entry (BSResource::Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, ...>::CArgs>).
struct AnimationDBEntry;

// RHandleType<Entry, EntryDB<BShkbHkxDB::DBTraits>>: a counted reference to a database entry.
struct AnimationDBHandle
{
    AnimationDBEntry* pEntry;
};

// EntryQueue<Entry>, one per frame slot of the database.
struct AnimationDBEntryQueue
{
    char data[0x18];
};

// EntryDB<BShkbHkxDB::DBTraits>: the release queues and the current queue index.
struct AnimationDB
{
    char unk0[0x22700];
    AnimationDBEntryQueue kReleaseQueues[32];   // 22700
    uint32_t uiCurrentQueue;                    // 22a00
};

extern AnimationDB* BSTSingletonSDMBase_pinstanceS;   // the animation database

// BSResource::Replicate<Entry, EntryDB>(RHandleType& arDest, const RHandleType& arSource)
void BSResource_Replicate_BShkbUtils(AnimationDBHandle& arDest, const AnimationDBHandle& arSource);
// BSResource::EntryQueue<Entry>::Push
void BSResource_EntryQueue_Push_BGSAIWorldLocation_3(AnimationDBEntryQueue* apQueue, AnimationDBEntry* apEntry);

// The entry loaded last: an asset record holding its handle at +8.
struct LoadedAnimationAsset
{
    void* pKey;
    AnimationDBHandle kHandle;   // 08
};

namespace
{
    class BSResourceAssetLoader
    {
    public:
        bool ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const;

        char unk0[0x58];
        LoadedAnimationAsset* pLastLoaded;   // 58
    };

    bool BSResourceAssetLoader::ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const
    {
        bool bResult = pLastLoaded != 0;
        if (bResult)
        {
            BSResource_Replicate_BShkbUtils(arHandle, pLastLoaded->kHandle);
        }
        else
        {
            AnimationDBEntry* pEntry = arHandle.pEntry;
            if (pEntry)
            {
                arHandle.pEntry = 0;
                AnimationDB* pDB = BSTSingletonSDMBase_pinstanceS;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(pEntry)))
                {
                    const uint32_t& ruiQueue = pDB->uiCurrentQueue + 31;
                    BSResource_EntryQueue_Push_BGSAIWorldLocation_3(&pDB->kReleaseQueues[ruiQueue & 31], pEntry);
                }
            }
        }
        return bResult;
    }
}
}   // namespace ns_BSResourceAssetLoader_ReplicateLastLoadedHandle

// @f4 0x14170ea10
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14170eaa0
namespace ns_BSTObjectArena_Reserve_BShkbUtils {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BShkbUtils(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbUtils

// @f4 0x14170eb30
namespace ns_BSTObjectArena_Reserve_BShkbUtils_2 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BShkbUtils_2(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbUtils_2

// @f4 0x14170ebc0
namespace ns_BSTObjectArena_Reserve_BShkbUtils_3 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BShkbUtils_3(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbUtils_3

// @f4 0x14170ec50
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x14170ece0
namespace ns_BSTObjectArena_Reserve_BShkbUtils_4 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BShkbUtils_4(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x20;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbUtils_4

// @f4 0x14170ed70
namespace ns_BSTObjectArena_Reserve_BShkbUtils_5 {
// An element of the pool: 48 bytes.
struct PoolItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// A block of 32 items, chained to the next block.
struct PoolBlock {
    PoolItem items[32];
    PoolBlock* next;
};

// The heap the pool takes its blocks from.
struct PoolAllocator {
    void* heap;
};

void* BSTObjectArenaScrapAlloc_Allocate(PoolAllocator* allocator, uint32_t size);

// A growing pool of 48-byte items, allocated 32 at a time; emptied blocks are kept for reuse.
struct ItemPool {
    PoolItem* Allocate();

    PoolAllocator allocator;
    void* unk08;
    PoolBlock** tail;
    PoolBlock* currentBlock;
    PoolBlock* freeBlocks;
    PoolItem* nextItem;
    PoolBlock* firstBlock;
    uint32_t count;
};

// src: reasoned name (hands out the next free item of the arena)
// Returns the next unused item, starting a new block when the current one is full.
PoolItem* ItemPool::Allocate()
{
    if (!currentBlock || nextItem == currentBlock->items + 32) {
        PoolBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock*>(BSTObjectArenaScrapAlloc_Allocate(&allocator, sizeof(PoolBlock)));
        }
        if (block) {
            block->next = 0;
            *tail = block;
            tail = &block->next;
        }
        currentBlock = block;
        nextItem = block->items;
        if (!firstBlock) {
            firstBlock = block;
        }
    }
    ++count;
    return nextItem++;
}
}   // namespace ns_BSTObjectArena_Reserve_BShkbUtils_5

// @f4 0x14170ee40
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14170ee80
namespace ns_BSTArray_SetAllocSize_BShkbUtils {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BShkbUtils(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BShkbUtils(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 24);
}
}   // namespace ns_BSTArray_SetAllocSize_BShkbUtils

// @f4 0x14170eec0
namespace ns_BSTArray_SetAllocSize_BShkbUtils_2 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BShkbUtils_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BShkbUtils_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BShkbUtils_2

// @f4 0x14170ef00
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetAt {
struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct Entry {
    RefCounted* ptr;
    uint32_t unk08;
    uint32_t pad0c;
};

struct Container {
    Entry* data;
};

extern "C" void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetAt(Container* self, uint32_t index, Entry* src)
{
    RefCounted* incoming = src->ptr;
    Entry* slot = &self->data[index];
    RefCounted* old = slot->ptr;
    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot->ptr = incoming;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vt = old->vtable;
                typedef void (*DtorFn)(RefCounted*);
                DtorFn fn = reinterpret_cast<DtorFn>(vt[1]);
                fn(old);
            }
        }
    }
    slot->unk08 = src->unk08;
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetAt

// @f4 0x14170efb0
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_4 {
struct ScatterEntry
{
    uint16_t key;
    uint16_t pad02[3];
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbUtils(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BShkbUtils_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbUtils(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_4

// @f4 0x14170f100
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_5 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbUtils_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BShkbUtils_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbUtils_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_5

// @f4 0x14170f250
namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_6 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BShkbUtils_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BShkbUtils_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BShkbUtils_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbUtils_6

// @f4 0x14170f3b0
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_hkbNode {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t keyCount;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_BShkbUtils(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_hkbNode(Tree* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_BShkbUtils(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_hkbNode_hkbNode

// @f4 0x14170f4d0
namespace ns_BSTBTreePolicy_SetAtImpl_hkbNode_hkbNode {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BShkbUtils(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_hkbNode_hkbNode(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_BShkbUtils(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_hkbNode_hkbNode

// @f4 0x14170f5f0
namespace ns_BSTScatterTableBase_SetAtImpl_u_short_hkbStateMachine {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct HashTable_14170f5f0
{
    void* unk00;    // 0x00
    void* unk08;    // 0x08
    void* unk10;    // 0x10
    void* unk18;    // 0x18
    void* entries;  // 0x20

    bool BSTScatterTableKernel_SetAt_BShkbUtils(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash_BShkbUtils();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_u_short_hkbStateMachine(const unsigned short* a_key, void* a_value);
};

void HashTable_14170f5f0::BSTScatterTableBase_SetAtImpl_u_short_hkbStateMachine(const unsigned short* a_key, void* a_value)
{
    const unsigned int hash = HashKey(*a_key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils(entries, hash, a_key, a_value, &existed)) {
        BSTScatterTableBase_Rehash_BShkbUtils();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_short_hkbStateMachine

// @f4 0x14170f680
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_int {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbUtils_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbUtils_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_int(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbUtils_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_int

// @f4 0x14170f710
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_BShkbUtils {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BShkbUtils_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BShkbUtils_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_BShkbUtils(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BShkbUtils_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BShkbUtils_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSFixedString_BShkbUtils

// @f4 0x14170f7d0
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class NiNode : public NiRefObject {
};

// src: PC_PDB_2019 (class name).  Reasoned fields: the bone node and its index (unset = -1).
class BSFlattenedBoneRef {
public:
    BSFlattenedBoneRef() : iBoneIndex(-1) {}

    NiPointer<NiNode> spBone;
    int iBoneIndex;
};

// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i) {
            new (pItem) T();
            ++pItem;
        }
    }
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x14170f7d0
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            const unsigned int uiCount = size;
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (bResult) {
            ConstructItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructItems(size, aiNewSize - size);
    }
    if (bResult) {
        size = aiNewSize;
    }
    return bResult;
}

template bool BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_SetSize

// @f4 0x14170f980
namespace ns_BSTBTreePolicy_ShiftRight_BShkbUtils {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BShkbUtils(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BShkbUtils

// @f4 0x14170fa20
namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate {
struct Element { void* agent; void* collidable; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ProspectiveTransitionInfo_clearAndDeallocate

// @f4 0x14170fa80
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_pushBack_BShkbUtils {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_hkbAnimationBindingWithTriggers_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_hkbAnimationBindingWithTriggers_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_pushBack_BShkbUtils

// @f4 0x14170fad0
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_pushBack {
struct hkMemoryAllocator;

// A 0x18-byte element whose copy constructor lives out of line.
struct hkArrayElement170 {
    hkArrayElement170(const hkArrayElement170& other) throw();
    char data[0x18];
};

struct hkArrayElement170Array {
    hkArrayElement170* m_data;
    int m_size;
    int m_capacityAndFlags;

    void pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& item);
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
void hkbAnimationBindingWithTriggers_Trigger_ctor(hkArrayElement170* dest, const hkArrayElement170& source) throw();

inline hkArrayElement170::hkArrayElement170(const hkArrayElement170& other) throw()
{
    hkbAnimationBindingWithTriggers_Trigger_ctor(this, other);
}

// src: reasoned name (hkArray::pushBack: grow when full, copy-construct the new last element)
void hkArrayElement170Array::pushBack(hkMemoryAllocator& alloc, const hkArrayElement170& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(alloc, this, sizeof(hkArrayElement170));
    }
    new (m_data + m_size) hkArrayElement170(item);
    m_size++;
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_Trigger_pushBack

// @f4 0x14170fbd0
namespace ns_hkArray_clearAndDeallocate_BShkbUtils {
// The Havok container heap allocator; slot 4 frees a buffer.
struct HeapAllocator {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void BufFree(void* buffer, int32_t bytes);
};
// The allocator instance (hkContainerHeapAllocator::s_alloc).
extern char hkContainerHeapAllocator_s_alloc[];

// A 16-byte element.
struct Item14170fbd0 {
    float v[4];
};

// hkArray<Item>: data, size, capacity (top bit = buffer not owned).
struct HavokArray {
    Item14170fbd0* data;  // 00
    int32_t size;         // 08
    int32_t capacity;     // 0C

    void hkArray_clearAndDeallocate_BShkbUtils();
};

// hkArray::clearAndDeallocate.
void HavokArray::hkArray_clearAndDeallocate_BShkbUtils()
{
    size = 0;
    if (capacity >= 0)
    {
        reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc)->BufFree(data, (capacity & 0x3fffffff) * static_cast<int32_t>(sizeof(Item14170fbd0)));
    }
    data = NULL;
    capacity = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkArray_clearAndDeallocate_BShkbUtils

// @f4 0x14170fca0
namespace ns_hkPointerMap_get {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x14170fca0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkArray<int, hkContainerHeapAllocator>* IntArrayPtr;

template hkResult hkPointerMap<int, IntArrayPtr, hkContainerHeapAllocator>::get(int key, IntArrayPtr* out) const;
}   // namespace ns_hkPointerMap_get

// @f4 0x14170feb0
namespace ns_hkbStateMachine_getStateInfoById_BShkbUtils {
int hkbStateMachine_getStateIndex(void* object);

struct Object {
    char unk00[0xd0];
    void** items;  // d0
};

// src: reasoned; the item at the index hkbStateMachine_getStateIndex gives. Name unknown.
void* hkbStateMachine_getStateInfoById_BShkbUtils(Object* object)
{
    return object->items[hkbStateMachine_getStateIndex(object)];
}
}   // namespace ns_hkbStateMachine_getStateInfoById_BShkbUtils

// @f4 0x14170ff50
namespace ns_hkbStateMachine_getTransitionInfo {
extern unsigned long long hkMapBase_getWithDefault_u_int64_u_int64(void *self, unsigned long long key,
                                        unsigned long long def);

class hkbBehaviorGraph {
public:
  struct Data {
    char m_pad[0x50];
    char m_idToStateMachineTemplateMap[1];
  };
  char m_pad[0xe8];
  Data *m_data;
};

class hkbStateMachine {
public:
  struct TransitionInfo {
    char m_data[72];
  };
  struct TransitionInfoReference {
    short m_fromStateIndex;
    short m_transitionIndex;
    short m_stateMachineId;
  };
  struct TransitionInfoArray {
    void *m_vtable;
    int m_memSizeAndFlags;
    int m_refCount;
    TransitionInfo *m_transitions;
    int m_size;
    int m_capacityAndFlags;
  };
  class StateInfo {
  public:
    char m_pad[0x50];
    TransitionInfoArray *m_transitions;
    TransitionInfo &getTransitionInfo(int index) const {
      return m_transitions->m_transitions[index];
    }
  };

  char m_pad[208];
  StateInfo **m_states;
  int m_numStates;
  int m_statesCap;
  TransitionInfoArray *m_wildcardTransitions;

  TransitionInfo *getTransitionInfo(
      const hkbBehaviorGraph &rootBehavior,
      const TransitionInfoReference &transitionInfoReference) const;
};

// src: PC_PDB_2019 0x14170ff50
hkbStateMachine::TransitionInfo *hkbStateMachine::getTransitionInfo(
    const hkbBehaviorGraph &rootBehavior,
    const TransitionInfoReference &transitionInfoReference) const {
  if (transitionInfoReference.m_fromStateIndex == -1) {
    const hkbStateMachine *sm = this;
    if (transitionInfoReference.m_stateMachineId != -1) {
      void *map = rootBehavior.m_data->m_idToStateMachineTemplateMap;
      sm = reinterpret_cast<const hkbStateMachine *>(hkMapBase_getWithDefault_u_int64_u_int64(
          map, static_cast<unsigned short>(transitionInfoReference.m_stateMachineId),
          0));
    }
    return &sm->m_wildcardTransitions
                ->m_transitions[transitionInfoReference.m_transitionIndex];
  }
  return &m_states[transitionInfoReference.m_fromStateIndex]
              ->getTransitionInfo(transitionInfoReference.m_transitionIndex);
}
}   // namespace ns_hkbStateMachine_getTransitionInfo

// @f4 0x1417100e0
namespace ns_hkArray_pushBack_BShkbUtils {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_BShkbUtils

// @f4 0x141710140
namespace ns_hkArray_pushBack_hkbAnimationBindingWithTriggers_Trigger {
extern "C" void hkArrayUtil_reserveMore(void* a, void* b, uint32_t c);
extern "C" void hkbAnimationBindingWithTriggers_Trigger_ctor(void* dst, void* src);
extern "C" float hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    int32_t size;
    uint32_t flags;
};

extern "C" void hkArray_pushBack_hkbAnimationBindingWithTriggers_Trigger(Cls* self, void* src)
{
    uint32_t cap = self->flags & 0x3FFFFFFF;
    if (self->size == static_cast<int32_t>(cap)) {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, self, 0x18);
    }
    int64_t idx = self->size;
    void* dst = static_cast<uint8_t*>(self->data) + idx * 0x18;
    if (dst != nullptr) {
        hkbAnimationBindingWithTriggers_Trigger_ctor(dst, src);
    }
    ++self->size;
}
}   // namespace ns_hkArray_pushBack_hkbAnimationBindingWithTriggers_Trigger

// @f4 0x1417101a0
namespace ns_hkRefPtr_hkbStringEventPayload_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hkbStringEventPayload_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hkbStringEventPayload_setAndDontIncrementRefCount

// @f4 0x141710250
namespace ns_hkbCharacter_setSetup {
// A reference-counted object. The 32-bit word at +0x08 holds the number of owning
// references in its low half and the allocation size and flags in its high half;
// an object whose flags are zero takes part in no reference counting.
// src: reasoned name (16-bit count above 16 bits of flags, as the atomics show)
class RefCountedObject {
public:
    virtual void Unknown00();   // +0x00
    virtual void Unknown08();   // +0x08
    virtual void Unknown10();   // +0x10
    virtual void Destroy();     // +0x18 releases an object whose last reference goes

    union RefCountWord {
        uint32_t value;             // +0x08 the whole word the atomics compare and swap
        struct {
            uint16_t referenceCount;   // +0x08 number of owning references
            uint16_t memSizeAndFlags;  // +0x0A allocation size and flags, zero for an untracked object
        };
    };
    RefCountWord refCount;   // +0x08
};

extern "C" long _InterlockedCompareExchange(long*, long, long);

// Tells the owner that one of its references changed.  src: reasoned name
void hkbCharacter_refreshOutput(void* owner);

// An object that holds one reference-counted child at +0x78.
class RefCountedOwner {
public:
    uint32_t unk00;   // +0x00
    uint32_t unk04;   // +0x04
    uint32_t unk08;   // +0x08
    uint32_t unk0C;   // +0x0C
    uint32_t unk10;   // +0x10
    uint32_t unk14;   // +0x14
    uint32_t unk18;   // +0x18
    uint32_t unk1C;   // +0x1C
    uint32_t unk20;   // +0x20
    uint32_t unk24;   // +0x24
    uint32_t unk28;   // +0x28
    uint32_t unk2C;   // +0x2C
    uint32_t unk30;   // +0x30
    uint32_t unk34;   // +0x34
    uint32_t unk38;   // +0x38
    uint32_t unk3C;   // +0x3C
    uint32_t unk40;   // +0x40
    uint32_t unk44;   // +0x44
    uint32_t unk48;   // +0x48
    uint32_t unk4C;   // +0x4C
    uint32_t unk50;   // +0x50
    uint32_t unk54;   // +0x54
    uint32_t unk58;   // +0x58
    uint32_t unk5C;   // +0x5C
    uint32_t unk60;   // +0x60
    uint32_t unk64;   // +0x64
    uint32_t unk68;   // +0x68
    uint32_t unk6C;   // +0x6C
    uint32_t unk70;   // +0x70
    uint32_t unk74;   // +0x74
    RefCountedObject* child;   // +0x78
};

// Replaces the owner's child reference with `object`: one reference is added for the
// new child, the reference the slot held is dropped, and the owner is notified.
void hkbCharacter_setSetup(RefCountedOwner* owner, RefCountedObject* object)
{
    // The slot itself, so the old reference is read once and the slot is written once.
    RefCountedObject** slot = &owner->child;

    if (object != 0) {
        if (object->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = object->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue + 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&object->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
        }
    }

    if (*slot != 0) {
        RefCountedObject* oldObject = *slot;
        if (oldObject->refCount.memSizeAndFlags != 0) {
            uint32_t oldValue;
            uint32_t newValue;
            do {
                oldValue = oldObject->refCount.value;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange((long*)&oldObject->refCount.value,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                oldObject->Destroy();
        }
    }

    *slot = object;
    return hkbCharacter_refreshOutput(owner);
}
}   // namespace ns_hkbCharacter_setSetup
