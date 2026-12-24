// Functions of bsanimation/BShkbSaveLoadUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x14172f2f0
namespace ns_BShkbUtils_RestoreSaveInformation {
// src: PDB 1.10.155
struct hkbBehaviorGraph;
struct hkRefPtrBehaviorGraph
{
    hkbBehaviorGraph* m_pntr;
};

// src: PDB 1.10.155
struct hkbCharacter
{
    char m_base[0x10];
    char m_nearbyCharacters[0x10];
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    char m_pad2c[4];
    void* m_generatorOutput;
    void* m_name;
    void* m_ragdollDriver;
    void* m_ragdollInterface;
    void* m_characterControllerDriver;
    void* m_footIkDriver;
    void* m_handIkDriver;
    void* m_dockingDriver;
    void* m_aiControlDriver;
    void* m_setup;
    hkRefPtrBehaviorGraph m_behaviorGraph;
};

// src: PDB 1.10.155
struct GraphInspectionConfiguration
{
    float fOffsetTime;
    bool bCheckClips;
    bool bCheckStateMachines;
    bool bUpdateBehavior;
    bool bRecurseAllBlenderChildren;
    bool bCheckModifiers;
    bool bInitiallyInactive;
    bool bCheckAllMSGChildren;
    bool bActivateWhileRecursing;
    bool bRestoring;
};

// src: PDB 1.10.155
struct SaveDataRestoreFunctor
{
    const unsigned char* __vftable;
    const void* rDataToLoadC;
    const void* rEventToIDC;
    unsigned char SaveVersionC;
};

extern const unsigned char SaveDataRestoreFunctor_vftable[];

extern void BShkbUtils_GraphInspection(GraphInspectionConfiguration* aConfig,
                          hkbCharacter* aCharacter,
                          SaveDataRestoreFunctor* aFunctor);

// Restores saved behavior data when the character has a behavior graph.
// src: PDB 1.10.155 BShkbUtils::RestoreSaveInformation
void BShkbUtils_RestoreSaveInformation(hkbCharacter* arCharacter, const void* arLoadData,
                   const void* arEventToID, unsigned char aSaveVersionC)
{
    if (arCharacter->m_behaviorGraph.m_pntr == nullptr)
        return;

    GraphInspectionConfiguration config;
    SaveDataRestoreFunctor setupFunctor;

    setupFunctor.rDataToLoadC = arLoadData;
    config.fOffsetTime = 0.0f;
    config.bCheckClips = true;
    config.bCheckStateMachines = true;
    config.bUpdateBehavior = true;
    config.bRecurseAllBlenderChildren = false;
    config.bInitiallyInactive = false;
    config.bCheckAllMSGChildren = false;
    config.bActivateWhileRecursing = false;
    config.bRestoring = true;
    config.bCheckModifiers = true;
    setupFunctor.__vftable = SaveDataRestoreFunctor_vftable;
    setupFunctor.rEventToIDC = arEventToID;
    setupFunctor.SaveVersionC = aSaveVersionC;

    BShkbUtils_GraphInspection(&config, arCharacter, &setupFunctor);
}
}   // namespace ns_BShkbUtils_RestoreSaveInformation

// @f4 0x14172f360
namespace ns_BShkbUtils_GetActiveDynamicIdlesForCharacter {
// src: PC_PDB_2019 0x14172f360
class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* p;
};
struct BSTObjectArenaScrapAlloc {};
template<class T, class A, unsigned N> class BSTObjectArena { public: char pad[16]; };
template<class T, class A, unsigned N>
unsigned int AddUnique(BSTObjectArena<T, A, N>& arr, const T& v) throw();

class hkReferencedObject {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    void addReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
struct IdleNode { char pad0[0x30]; unsigned char flags; char pad1[0x43 - 0x31]; unsigned char type; char pad2[0x90 - 0x44]; unsigned long long name; };
struct IdleEntry { void* pad; IdleNode* node; };
struct IdleArray { IdleEntry** data; int size; };
struct hkbCharacter_sub : public hkReferencedObject { char pad[0xe0 - 0x10]; IdleArray* idles; char pad2[0x1aa - 0xe8]; char active; };
class hkbCharacter { public: char pad[0x80]; hkbCharacter_sub* sub; };
bool BShkbUtils_GetActiveDynamicIdlesForCharacter(const hkbCharacter& arCharacterC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arIdleFilenameA)
{
    bool added = false;
    hkbCharacter_sub* s = arCharacterC.sub;
    if (s) {
        s->addReference();
        if (s->active) {
            IdleEntry** it = s->idles->data;
            IdleEntry** end = it + s->idles->size;
            for (; it != end; ++it) {
                IdleEntry* e = *it;
                if (e && e->node) {
                    IdleNode* n = e->node;
                    if (n->type == 4 && (n->flags & 8)) {
                        AddUnique(arIdleFilenameA, BSFixedString((const char*)(n->name & ~1ULL)));
                        added = true;
                    }
                }
            }
        }
        s->removeReference();
    }
    return added;
}
}   // namespace ns_BShkbUtils_GetActiveDynamicIdlesForCharacter

// @f4 0x14172f480
namespace ns_GetStateNameByIndex {
// Copies the name of entry index (its tagged text pointer at +0x60, low bit masked off) into the caller's string and
// reports whether the result is non-empty. Real name unknown.

// src: symbol map (BSFixedString(const char*) and ~BSFixedString are bound)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString() throw();

    const char* data;
};

void BSFixedString_operator_assign_BSFixedString_2(BSFixedString* string, const BSFixedString& rhs) throw();   // BSFixedString assignment
uint32_t BSFixedString_QLength(const BSFixedString* string);                   // length

struct NamedEntry
{
    char unk00[0x60];
    uintptr_t nameBits;   // 60 (low bit is a flag)
};

struct NamedEntries
{
    bool GetName(int32_t index, BSFixedString& name) const;

    char unk00[0xd0];
    NamedEntry** entries;   // d0
    int32_t count;                   // d8
};

bool NamedEntries::GetName(int32_t index, BSFixedString& name) const
{
    if (index >= 0 && index < count)
        BSFixedString_operator_assign_BSFixedString_2(&name, BSFixedString((const char*)(entries[index]->nameBits & ~(uintptr_t)1)));
    return BSFixedString_QLength(&name) != 0;
}
}   // namespace ns_GetStateNameByIndex

// @f4 0x14172f4f0
namespace ns_GetStateNameByID {
extern "C" int hkbStateMachine_getStateIndex(void* self);
extern "C" void* BSFixedString_ctor_char(void* self, const char* str);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSFixedString_operator_assign_BSFixedString_2(void* self, void* other);
extern "C" int BSFixedString_QLength(void* self);

struct Cls {
    uint8_t unk00[0xd0];
    void** unk_d0;
    int unk_d8;
};

extern "C" bool GetStateNameByID(Cls* self, void* a2, void* out)
{
    int idx = hkbStateMachine_getStateIndex(self);
    if (idx >= 0 && idx < self->unk_d8) {
        void* entry = self->unk_d0[idx];
        const char* str = reinterpret_cast<const char*>(
            reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 0x60)) & ~1ULL);
        uint8_t tmp[8];
        void* r = BSFixedString_ctor_char(tmp, str);
        BSFixedString_operator_assign_BSFixedString_2(out, r);
        BSFixedString_dtor(tmp);
    }
    return BSFixedString_QLength(out) != 0;
}
}   // namespace ns_GetStateNameByID

// @f4 0x14172f570
namespace ns_FindStateIDByName {
struct NameKey;

bool operator_eq_BSFixedString_char(const NameKey* name, uintptr_t other);

// A named entry; bit 0 of the name pointer is a flag.
struct NamedSlot
{
    uint8_t pad00[0x60];
    uintptr_t taggedName;  // 0x60
    int32_t id;            // 0x68
};

struct SlotTable
{
    uint8_t pad00[0xd0];
    NamedSlot** slots;  // 0xd0
    int32_t count;      // 0xd8

    int32_t FindStateIDByName(const NameKey* name);
};

// Returns the ID of the first slot whose name matches, or -1.
int32_t SlotTable::FindStateIDByName(const NameKey* name)
{
    int32_t id = -1;
    for (int32_t i = 0; i < count && id == -1; ++i)
    {
        NamedSlot* slot = slots[i];
        if (operator_eq_BSFixedString_char(name, slot->taggedName & ~(uintptr_t)1))
            id = slot->id;
    }
    return id;
}
}   // namespace ns_FindStateIDByName

// @f4 0x14172f700
namespace ns_GetIDFromIdentifier {
class BSBehaviorGraphSwapSingleton;
class BShkbAnimationGraph;
struct SubgraphIdentifier;
class hkbBehaviorGraph;
namespace BShkbAnimationGraphHelpers { BShkbAnimationGraph * GetGraphFromRootBehavior(hkbBehaviorGraph const &); }
int GetIDFromIdentifier_BShkbSaveLoadUtils(uint8_t *a1,int64_t a2,int64_t *a3, uint8_t *a4);
class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph &, unsigned __int64, SubgraphIdentifier &);
};

extern uint8_t * BSTSingletonSDMBase_pinstanceS_100;
uint8_t SubgraphIdentifier_ctor_void(int64_t *);

bool operator_eq_BSFixedString_char(uint8_t *, char *);

int GetIDFromIdentifier_BShkbSaveLoadUtils(uint8_t *a1,int64_t a2,int64_t *a3, uint8_t *a4)
{
    int64_t v1;
    bool v2;
    uint8_t *v3;
    int64_t v4;
    int v5;
    int v6;
    int v7;
    int64_t v8;
    int64_t home_10;
    int64_t *home_18;
    uint8_t *home_20;

    v7 = -1;
    v5 = 1;
    v6 = -1;
    if (1 < *(int *)(a2 + 0xd8)) {
        v8 = 8;
        home_18 = a3;
        home_20 = a4;
        do {
            if (v7 != -1) break;
            v3 = ((uint8_t *)(BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(*(hkbBehaviorGraph const *)(a1))));
            v1 = *(int64_t *)(v8 + *(int64_t *)(a2 + 0xd0));
            v4 = *(int64_t *)(v1 + 0x58);
            if ((v4 == 0) || (*(char *)(v4 + 0x43) != '\x01')) {
                v4 = 0;
            }
            SubgraphIdentifier_ctor_void(&home_10);
            if (!((((v3 == (uint8_t *)0x0) || (v4 == 0)) || (v2 = ((BSBehaviorGraphSwapSingleton *)(BSTSingletonSDMBase_pinstanceS_100))->GetSubGraphID(*(BShkbAnimationGraph *)(v3), *(uint64_t *)(v4 + 0x30), *(SubgraphIdentifier *)((uint8_t *)&home_10)), !v2)) || (home_10 != *home_18))) {
                v7 = *(int *)(v1 + 0x68);
            }
            else {
                if ((v6 == -1) && (v2 = operator_eq_BSFixedString_char(home_20, (char *)(*(uint64_t *)(v1 + 0x60) & 0xfffffffffffffffe)), v2)) {
                    v6 = *(int *)(v1 + 0x68);
                }
            }
            v5 = v5 + 1;
            v8 = v8 + 8;
        } while (v5 < *(int *)(a2 + 0xd8));
    }
    return (v7 != -1 ? v7 : v6);
}
}   // namespace ns_GetIDFromIdentifier

// @f4 0x14172f840
namespace ns_GetSubgraphNodeIDPrefix {
// Private minimal layouts: the shared headers do not define these yet.
struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

void SubgraphIdentifier_ctor_void(SubgraphIdentifier* self); // SubgraphIdentifier::SubgraphIdentifier

class BShkbAnimationGraph;
class hkbNode {
public:
    char pad0[0xd0];
};

struct SubgraphExtra {
    char pad0[0x40];
    uint16_t flags;
};

struct SubgraphNode {
    char pad0[0x30];
    uint64_t subgraphKey;
    char pad1[0x0b];
    uint8_t nodeKind;
    char pad2[0x7c];
    SubgraphExtra* extra;
};

struct hkbStateMachineStateInfo {
    char pad0[0x58];
    SubgraphNode* node;
};

struct StateArray {
    hkbStateMachineStateInfo** data;
    int size;
    hkbStateMachineStateInfo* operator[](int index) const { return data[index]; }
};

class hkbStateMachine : public hkbNode {
public:
    StateArray states;
};

class hkbBehaviorGraph {
public:
    hkbNode* getNodeClone(hkbNode* templateNode) const;
};

class BSBehaviorGraphSwapSingleton {
public:
    bool GetSubGraphID(BShkbAnimationGraph& graph, uint64_t key, SubgraphIdentifier& out);
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& root);
}
namespace BSBehaviorGraphSwapUtils {
hkbStateMachine& GetTemplateStateMachine();
}
extern BSBehaviorGraphSwapSingleton* BSTSingletonSDMBase_pinstanceS_100;

namespace {
// src: PC_PDB_2019 0x14172f840
unsigned short GetSubgraphNodeIDPrefix(const hkbBehaviorGraph& arRootBehavior, const SubgraphIdentifier& arIdentifierC)
{
    short prefix = 0;
    hkbStateMachine* machine = static_cast<hkbStateMachine*>(arRootBehavior.getNodeClone(&BSBehaviorGraphSwapUtils::GetTemplateStateMachine()));
    int i = 1;
    do {
        if (!machine || i >= machine->states.size)
            break;
        BShkbAnimationGraph* graph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
        hkbStateMachineStateInfo* state = machine->states[i];
        SubgraphNode* node = (state->node && state->node->nodeKind == 1) ? state->node : 0;
        SubgraphIdentifier identifierToTest;
        SubgraphIdentifier_ctor_void(&identifierToTest);
        if (graph && node && BSTSingletonSDMBase_pinstanceS_100->GetSubGraphID(*graph, node->subgraphKey, identifierToTest)
            && identifierToTest.ulIdentifier == arIdentifierC.ulIdentifier) {
            prefix = node->extra ? (node->extra->flags & ~0x1ff) : 0;
        }
        ++i;
    } while (prefix == 0);
    return prefix;
}
}
}   // namespace ns_GetSubgraphNodeIDPrefix

// @f4 0x14172f950
namespace ns_ValidateFromStateMachineID {
// src: PC_PDB_2019 0x14172f950 `anonymous namespace'::ValidateFromStateMachineID
class BSFixedString;
bool operator==(const BSFixedString& a, const char* b);
bool operator!=(const BSFixedString& a, const char* b);
struct SM14172f950 { char pad[0x38]; unsigned __int64 name; unsigned short id; }; // src: reasoned
struct SMInfo { SM14172f950* sm; char pad[0x28]; }; // src: reasoned
class hkbBehaviorGraph { public:
class GlobalTransitionData : public hkReferencedObject { // src: reasoned
public:
    SMInfo* infos; int count; char pad[0x34];
    hkMapBase<hkUlong, hkUlong> map;
};
    const GlobalTransitionData* getGlobalTransitionData() const; };

void ValidateFromStateMachineID_hkbBehaviorGraph_BSFixedString_short(const hkbBehaviorGraph& arRootBehaviorC, const BSFixedString& arNameC, short& arStateMachineID)
{
    const hkbBehaviorGraph::GlobalTransitionData* data = arRootBehaviorC.getGlobalTransitionData();
    if (data) {
        data->addReference();
        const SM14172f950* sm = (const SM14172f950*)data->map.getWithDefault((unsigned short)arStateMachineID, 0);
        if (!sm || arNameC != (const char*)(sm->name & ~1ULL)) {
            bool found = false;
            for (short i = 0; i < data->count; ++i) {
                if (found) break;
                const SM14172f950* e = data->infos[i].sm;
                if (e && ((e->id ^ (unsigned short)arStateMachineID) & 0xfe00) == 0 && arNameC == (const char*)(e->name & ~1ULL)) {
                    arStateMachineID = e->id;
                    found = true;
                }
            }
        }
        data->removeReference();
    }
}
}   // namespace ns_ValidateFromStateMachineID

// @f4 0x14172fc80
namespace ns_CreateIntervalSaveInformation {
struct Head
{
    char data[0x10];
};

struct Sub
{
    char pad00[8];
    uint32_t count;     // 0x08
};

struct Holder : public Head, public Sub
{
};

struct Entry
{
    char pad00[0x50];
    Holder* holder;   // 0x50
};

struct Owner
{
    char pad00[0x68];
    void* handler;              // 0x68
};

struct Object
{
    char pad00[0xc0];
    int key;                    // 0xc0
    char pad0c4[0xc];
    Entry** entries;  // 0xd0
    char pad0d8[8];
    Holder* extra;    // 0xe0
    char pad0e8[0x18];
    char first[0x10];           // 0x100
    char second[0x10];          // 0x110
};

struct Context
{
    char pad00[0xc8];
    Owner* owner;     // 0xc8
};

int hkbStateMachine_getStateIndex(Object* object, int key);
int CreateIntervalSaveInformationHelper_BShkbSaveLoadUtils(void* handler, Object* object, Sub* list, void* slot, bool flag, void* out);

int CreateIntervalSaveInformation_BShkbSaveLoadUtils(Context* context, Object* object, void* out)
{
    int result = 0;
    if (context->owner && context->owner->handler)
    {
        void* handler = context->owner->handler;
        int index = hkbStateMachine_getStateIndex(object, object->key);
        Holder* holder = object->entries[index]->holder;
        if (holder && holder->count)
            result = CreateIntervalSaveInformationHelper_BShkbSaveLoadUtils(handler, object, holder, object->first, false, out);
        Holder* extra = object->extra;
        if (extra)
        {
            Sub* list = extra;
            if (list && list->count)
                result += CreateIntervalSaveInformationHelper_BShkbSaveLoadUtils(handler, object, list, object->second, true, out);
        }
    }
    return result;
}
}   // namespace ns_CreateIntervalSaveInformation

// @f4 0x142bfca30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BShkbSaveLoadUtils
