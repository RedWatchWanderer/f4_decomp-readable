// Functions of Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141eee420
namespace ns_hkbManualSelectorTransitionEffect_ctor {
enum hkbNodeType { HKB_NODE_TYPE_MANUAL_SELECTOR_TRANSITION_EFFECT = 0x32 };
template <class T>
class hkArray {
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkbTransitionEffect {
public:
    hkbTransitionEffect(hkbNodeType nodeType);
    virtual ~hkbTransitionEffect();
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
};
class hkbCustomIdSelector;
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
public:
    hkbManualSelectorTransitionEffect();
    virtual ~hkbManualSelectorTransitionEffect();
    hkArray<hkbTransitionEffect*> m_transitionEffects;   // a8
    uint8_t m_selectedIndex;                             // b8
    hkbCustomIdSelector* m_indexSelector;                // c0
    uint64_t m_unkC8;                                    // c8
    void* m_currentTransitionEffect;                     // d0
    void* m_fromGenerator;                               // d8
    void* m_toGenerator;                                 // e0
};

// src: PC_PDB_2019 0x141eee420
hkbManualSelectorTransitionEffect::hkbManualSelectorTransitionEffect()
    : hkbTransitionEffect(HKB_NODE_TYPE_MANUAL_SELECTOR_TRANSITION_EFFECT), m_selectedIndex(0), m_indexSelector(0), m_currentTransitionEffect(0), m_fromGenerator(0), m_toGenerator(0) {
}
}   // namespace ns_hkbManualSelectorTransitionEffect_ctor

// @f4 0x141eee7d0
namespace ns_hkbManualSelectorTransitionEffect_activate {
class hkbBehaviorGraph;
class hkbGenerator;

// src: Havok (class name)
class hkbProjectData {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int8_t m_defaultEventMode;  // src: Havok
};

// src: Havok (class name)
class hkbCharacter {
public:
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
    hkbBehaviorGraph* m_behaviorGraph;  // src: Havok
    hkbProjectData* m_projectData;      // src: Havok

    // src: reasoned name
    hkbProjectData* getProjectData() const { return m_projectData; }
};

// src: Havok (class name)
class hkbContext {
public:
    // src: reasoned name
    hkbCharacter* getCharacter() const { return m_character; }

    hkbCharacter* m_character;         // src: Havok
    hkbBehaviorGraph* m_rootBehavior;  // src: Havok
};

// src: Havok (class name)
class hkbNode {
public:
    virtual ~hkbNode();
    virtual void vfunc08();
    virtual void vfunc10();
    virtual void vfunc18();
    virtual void vfunc20();
    virtual void vfunc28();
    virtual void vfunc30();
    virtual void vfunc38();
    virtual void vfunc40();
    virtual void vfunc48();
    virtual void vfunc50();
    virtual void vfunc58();
    virtual void vfunc60();
    virtual void vfunc68();
    virtual void vfunc70();
    virtual void vfunc78();
    virtual void vfunc80();
    virtual void vfunc88();
    virtual void vfunc90();
    virtual void vfunc98();
    virtual void vfuncA0();
    virtual void vfuncA8();
    virtual void vfuncB0();
    virtual void vfuncB8();
    virtual void vfuncC0();
    virtual void vfuncC8();
    virtual void vfuncD0();
    virtual void vfuncD8();
    virtual void vfuncE0();
    virtual void vfuncE8();
    virtual void vfuncF0();
    virtual void vfuncF8();
    virtual void vfunc100();
    virtual void vfunc108();
    // src: PC_PDB_2019 0x141eeec70
    virtual void computePatchedBindings(const hkbContext& context, const hkbBehaviorGraph& behaviorGraph);

    uint64_t unk08;
    void* m_variableBindingSet;  // src: Havok
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

// src: Havok (class name)
class hkbTransitionEffect : public hkbNode {
public:
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    int8_t m_selfTransitionMode;  // src: Havok
    int8_t m_eventMode;           // src: Havok
    int8_t m_defaultEventMode;    // src: Havok
    uint64_t unk90;
    hkbGenerator* m_fromGenerator;  // src: Havok
    hkbGenerator* m_toGenerator;    // src: Havok
};

// src: Havok (class name)
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect {
public:
    virtual void activate(const hkbContext& context);

protected:
    void selectCurrentTransitionEffect(const hkbContext& context);

public:
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    hkbTransitionEffect* m_currentTransitionEffect;  // src: reasoned name
    const void* m_parentStateMachine;                // src: reasoned name
    const hkbBehaviorGraph* m_patchedBindingsGraph;  // src: reasoned name
};

// src: PC_PDB_2019 0x141eee7d0
void hkbManualSelectorTransitionEffect::activate(const hkbContext& context)
{
    selectCurrentTransitionEffect(context);

    m_selfTransitionMode = m_currentTransitionEffect->m_selfTransitionMode;
    m_eventMode = m_currentTransitionEffect->m_eventMode;
    m_defaultEventMode = context.getCharacter()->getProjectData()->m_defaultEventMode;

    if (m_patchedBindingsGraph != 0 && m_currentTransitionEffect->m_variableBindingSet != 0) {
        m_currentTransitionEffect->computePatchedBindings(context, *m_patchedBindingsGraph);
    }

    m_currentTransitionEffect->m_fromGenerator = m_fromGenerator;
    m_currentTransitionEffect->m_toGenerator = m_toGenerator;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_activate

// @f4 0x141eee880
namespace ns_hkbManualSelectorTransitionEffect_deactivate {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    void* md0; // +0xd0
};


void hkbManualSelectorTransitionEffect_deactivate(Object* apArg1)
{
    apArg1->md0 = 0;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_deactivate

// @f4 0x141eee8a0
namespace ns_hkbManualSelectorTransitionEffect_getMaxNumChildren {
// src: PC_PDB_2019 0x141eee8a0

// The selector transition effect is not part of the shared headers, so only what this accessor
// touches is declared here.

template <typename T>
class hkArray
{
public:
    T* m_data;               // 0x00
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c
};

class hkbManualSelectorTransitionEffect
{
public:
    virtual int getMaxNumChildren(int flags);

    unsigned char m_unk000[0xa0];        // 0x08
    hkArray<void*> m_transitionEffects;  // 0xa8
};

int hkbManualSelectorTransitionEffect::getMaxNumChildren(int flags)
{
    if (flags & 1)
        return 1;
    return m_transitionEffects.m_size;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_getMaxNumChildren

// @f4 0x141eee8c0
namespace ns_hkbManualSelectorTransitionEffect_getChildren {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?getChildren@hkbManualSelectorTransitionEffect@@UEAAXHAEAUChildrenInfo@hkbNode@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/TransitionEffect/ManualSelector/hkbManualSelectorTransitionEffect.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
struct hkJob;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBehaviorGraphStringData;
class hkbBehaviorJob;
class hkbBindable;
class hkbCustomIdSelector;
class hkbEvent;
class hkbEventBase;
class hkbEventInfo;
class hkbEventPayload;
class hkbGenerateNodesJob;
struct hkbGenerateNodesJobNodeSetup;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbManualSelectorTransitionEffect;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
class hkbNodeInternalStateInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbTransitionEffect;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
enum hkJobSpuType {};
enum hkJobType {};
enum hkbNodeType {};
class hkbBindable : public hkReferencedObject
{
public:
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	struct ChildrenInfo;
	enum CloneState {};
	struct ChildrenInfo
	{
		hkArray<hkbNodeChildInfo,hkContainerHeapAllocator>& m_childInfos;
	};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbGeneratorPartitionInfo
{
public:
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbTransitionEffect : public hkbGenerator
{
public:
	enum EventMode {};
	enum SelfTransitionMode {};
	hkEnum<hkbTransitionEffect::SelfTransitionMode,signed char> m_selfTransitionMode;
	hkEnum<hkbTransitionEffect::EventMode,signed char> m_eventMode;
	hkEnum<hkbTransitionEffect::EventMode,signed char> m_defaultEventMode;
	hkRefPtr<hkReferencedObject> m_patchedBindingInfo;
	hkbGenerator* m_fromGenerator;
	hkbGenerator* m_toGenerator;
};
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
	virtual void getChildren(int flags, hkbNode::ChildrenInfo & childrenInfo);
	hkArray<hkbTransitionEffect *,hkContainerHeapAllocator> m_transitionEffects;
	unsigned char m_selectedIndex;
	hkRefPtr<hkbCustomIdSelector> m_indexSelector;
	unsigned char m_currentTransitionEffectIndex;
	hkbTransitionEffect* m_currentTransitionEffect;
	const hkbStateMachine* m_parentStateMachine;
	const hkbBehaviorGraph* m_referenceBehavior;
};
struct hkbNodeChildInfo
{
	hkbNodeChildInfo() throw() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
	hkbNode* m_node;
	hkbNode* m_nodeClone;
	hkBool m_ignoreEvents;
	hkBool m_reset;
	hkBool m_syncToParent;
	hkBool m_stopped;
};
void hkbManualSelectorTransitionEffect::getChildren(int flags, hkbNode::ChildrenInfo& childrenInfo)
{
    if (flags & 1)
    {
        if (m_currentTransitionEffect)
        {
            childrenInfo.m_childInfos.setSize(1);
            childrenInfo.m_childInfos[0].m_node = m_currentTransitionEffect;
        }
    }
    else
    {
        childrenInfo.m_childInfos.setSize(m_transitionEffects.getSize());
        for (int i = 0; i < m_transitionEffects.getSize(); i++)
        {
            childrenInfo.m_childInfos[i].m_node = m_transitionEffects[i];
        }
    }
}
}   // namespace ns_hkbManualSelectorTransitionEffect_getChildren

// @f4 0x141eeea70
namespace ns_hkbManualSelectorTransitionEffect_isValid {
// src: PC_PDB_2019 0x141eeea70

extern "C" void hkStringPtr_operator_assign_char(void* self, const char* str);
extern "C" const char str_The_selection_Id_is_outside_the_availabl[];
extern "C" const char str_You_must_have_at_least_one_Transition_Ef[];
extern "C" const char str_All_Transition_Effects_must_be_assigned[];

// src: modding community
struct Validator {
    uint8_t pad[0xa8];
    void** effects;
    int count;
    uint8_t pad2[4];
    uint8_t max;
};

bool Validate(Validator* self, void* dummy, void* out) {
    int n = self->count;
    int64_t i = 0;
    if (n > 0) {
        void** p = self->effects;
        while (i < n) {
            if (!*p) { hkStringPtr_operator_assign_char(out, str_All_Transition_Effects_must_be_assigned); return false; }
            ++p; ++i;
        }
    }
    if (n == 0) { hkStringPtr_operator_assign_char(out, str_You_must_have_at_least_one_Transition_Ef); return false; }
    if ((int)self->max >= n) { hkStringPtr_operator_assign_char(out, str_The_selection_Id_is_outside_the_availabl); return false; }
    return true;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_isValid

// @f4 0x141eeeb10
namespace ns_hkbManualSelectorTransitionEffect_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbManualSelectorTransitionEffect_ctor(uint64_t, uint64_t);

void hkbManualSelectorTransitionEffect_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe8));
  if (value1 == 0) {
    return;
  }
  hkbManualSelectorTransitionEffect_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_cloneNode

// @f4 0x141eeeb60
namespace ns_hkbManualSelectorTransitionEffect_generate {
void hkbGeneratorOutputUtils_copyGeneratorOutput(void* a, void* b);

void hkbManualSelectorTransitionEffect_generate(void* unused1, void* unused2, void** slot, void* value)
{
    void* current = *slot;
    if (value != current)
        hkbGeneratorOutputUtils_copyGeneratorOutput(current, value);
}
}   // namespace ns_hkbManualSelectorTransitionEffect_generate

// @f4 0x141eeeb80
namespace ns_hkbManualSelectorTransitionEffect_updateSync {
extern DWORD hkMemoryRouter_s_memoryRouter;
void* hkbGeneratorSyncInfo_ctor(void* mem);
void hkString_memCpy(void* dest, void* src, uint32_t size);

struct Allocator {
    virtual void unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsBlock {
    char unk00[0x58];
    Allocator* allocator;
};

struct Owner {
    char unk00[0x78];
    void* cached;
    char unk80[0x50];
    void* source;
};

struct Cached {
    char unk00[0x8e];
    uint8_t flag;
};

void hkbManualSelectorTransitionEffect_updateSync(Owner* owner)
{
    void* source = *(void**)((char*)owner->source + 0x78);

    if (owner->cached == 0) {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* mem = tls->allocator->unk08(0xa8);
        if (mem)
            mem = hkbGeneratorSyncInfo_ctor(mem);
        owner->cached = mem;
    }

    Cached* cached = (Cached*)owner->cached;
    hkString_memCpy(cached, source, 0xa8);
    cached->flag = 0;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_updateSync

// @f4 0x141eeec00
namespace ns_hkbManualSelectorTransitionEffect_isDone {
// src: PC_PDB_2019 0x141eeec00

// The transition-effect class chain is not part of the shared headers, so the part of it
// this function needs is declared here.

// A transition effect in the behaviour graph. The virtual table the engine dispatches through
// has its "is done" slot at 0xf0; the state the node chain inherits fills the first 0xa8
// bytes and this function never reads it.
class hkbTransitionEffect
{
public:
    virtual void Unk_00();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void Unk_18();
    virtual void Unk_20();
    virtual void Unk_28();
    virtual void Unk_30();
    virtual void Unk_38();
    virtual void Unk_40();
    virtual void Unk_48();
    virtual void Unk_50();
    virtual void Unk_58();
    virtual void Unk_60();
    virtual void Unk_68();
    virtual void Unk_70();
    virtual void Unk_78();
    virtual void Unk_80();
    virtual void Unk_88();
    virtual void Unk_90();
    virtual void Unk_98();
    virtual void Unk_a0();
    virtual void Unk_a8();
    virtual void Unk_b0();
    virtual void Unk_b8();
    virtual void Unk_c0();
    virtual void Unk_c8();
    virtual void Unk_d0();
    virtual void Unk_d8();
    virtual void Unk_e0();
    virtual void Unk_e8();
    virtual bool isDone();                        // 0xf0

    unsigned __int64 m_nodeState[20];             // 0x08, the inherited node state
};

// A transition effect that plays one of a set of effects, chosen by an index selector.
class hkbManualSelectorTransitionEffect : public hkbTransitionEffect
{
public:
    virtual bool isDone();

    void* m_pTransitionEffects;                   // 0xa8, hkArray of the effects to choose from
    int m_numTransitionEffects;                   // 0xb0
    int m_transitionEffectsCapacity;              // 0xb4
    unsigned char m_selectedIndex;                // 0xb8
    void* m_pIndexSelector;                       // 0xc0, hkRefPtr to the selector
    unsigned char m_currentTransitionEffectIndex; // 0xc8
    hkbTransitionEffect* m_currentTransitionEffect;  // 0xd0
    const void* m_pParentStateMachine;            // 0xd8
    const void* m_pReferenceBehavior;             // 0xe0
};

// The effect is done once the effect it handed the work to is done; while no effect has been
// selected yet it has nothing to wait for.
bool hkbManualSelectorTransitionEffect::isDone()
{
    if (m_currentTransitionEffect)
        return m_currentTransitionEffect->isDone();
    return true;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_isDone

// @f4 0x141eeec20
namespace ns_hkbManualSelectorTransitionEffect_setParentStateMachine {
struct Object;

struct Object
{
    uint8_t pad0[0xd8];
    void* md8; // +0xd8
};


void hkbManualSelectorTransitionEffect_setParentStateMachine(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->md8 = apArg3;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_setParentStateMachine

// @f4 0x141eeec30
namespace ns_hkbManualSelectorTransitionEffect_getFromGeneratorBlendOutTime {
struct Vtable {
    void* pad0[31];
    float (*unkf8)(void* self);
};

struct Object {
    uint8_t pad0[0xd0];
    void* inner;
};

float hkbManualSelectorTransitionEffect_getFromGeneratorBlendOutTime(Object* self) {
    void* inner = self->inner;
    if (inner != 0) {
        Vtable* vt = *(Vtable**)inner;
        return vt->unkf8(inner);
    }
    return 0.0f;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_getFromGeneratorBlendOutTime

// @f4 0x141eeec50
namespace ns_hkbManualSelectorTransitionEffect_getToGeneratorBlendInTime {
struct Vtable {
    void* pad0[32];
    float (*unk100)(void* self);
};

struct Object {
    uint8_t pad0[0xd0];
    void* unkD0;
};

float hkbManualSelectorTransitionEffect_getToGeneratorBlendInTime(Object* self) {
    void* inner = self->unkD0;
    if (inner != 0) {
        Vtable* vt = *(Vtable**)inner;
        return vt->unk100(inner);
    }
    return 0.0f;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_getToGeneratorBlendInTime

// @f4 0x141eeec70
namespace ns_hkbManualSelectorTransitionEffect_computePatchedBindings {
struct Object;

struct Object
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
};

void hkbTransitionEffect_computePatchedBindings(void*, void*, void*);

void hkbManualSelectorTransitionEffect_computePatchedBindings(Object* apArg1, void* apArg2, void* apArg3)
{
    hkbTransitionEffect_computePatchedBindings(apArg1, apArg2, apArg3);
    apArg1->me0 = apArg3;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_computePatchedBindings

// @f4 0x141eeee30
namespace ns_hkMemoryAllocator_bufAlloc_hkbTransitionEffect {
struct Allocator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc_hkbTransitionEffect(Allocator* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkbTransitionEffect

// @f4 0x141eeee80
namespace ns_hkbCustomIdSelector_computeId_unsigned_char {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkbContext;
class hkbNode;

struct hkbCustomIdSelector
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(const hkbContext& context, const hkbNode& node, int value);
};

uint8_t hkbCustomIdSelector_computeId_unsigned_char(hkbCustomIdSelector* object, const hkbContext& context, const hkbNode& node, int index, uint8_t defaultId, int flags)
{
    uint8_t result = defaultId;
    if (object != NULL)
    {
        int selected = object->unknown028(context, node, -1);
        if (selected >= 0)
            result = (uint8_t)selected;
    }
    uint8_t limit = (uint8_t)flags;
    if (result > limit)
        result = limit;
    return result;
}
}   // namespace ns_hkbCustomIdSelector_computeId_unsigned_char

// @f4 0x141eeef70
namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141eeef70)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_dtor

// @f4 0x141eeefe0
namespace ns_hkbManualSelectorTransitionEffect_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbManualSelectorTransitionEffect_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbManualSelectorTransitionEffect_operator_new

// @f4 0x141eef010
namespace ns_hkbManualSelectorTransitionEffect_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbManualSelectorTransitionEffect_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbManualSelectorTransitionEffect_operator_delete

// @f4 0x141eef060
namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_operator_assign {
struct hkMemoryAllocator {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141eef060
hkArray& hkArray::operator=(const hkArray& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_operator_assign

// @f4 0x141eef130
namespace ns_hkbManualSelectorTransitionEffect_scalar_deleting_dtor {
// Destructor and deletion of one manual-selector transition effect: the
// effect is released and its block returned to the thread's scrap memory.

// Windows thread-local storage, and the slot the engine's thread state lives in.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;

// Memory router the engine allocates and frees through.
class hkMemoryRouter
{
public:
    virtual ~hkMemoryRouter();
    virtual void* Allocate(int numBytes);
    virtual void Deallocate(void* p, int numBytes);
};

// Header every reference-counted Havok object carries.
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    short m_referenceCount;            // 0x08
    unsigned short m_memSizeAndFlags;  // 0x0a
};

class hkbManualSelectorTransitionEffect : public hkReferencedObject
{
public:
    virtual ~hkbManualSelectorTransitionEffect();

    // Block size the allocator reserves for one effect.
    static const unsigned int kBlockSize = 232;
};

// src: PC_PDB_2019 0x141eef130
void* hkbManualSelectorTransitionEffect_scalar_deleting_dtor(hkbManualSelectorTransitionEffect* pThis, unsigned int flags)
{
    pThis->hkbManualSelectorTransitionEffect::~hkbManualSelectorTransitionEffect();

    if (flags & 1)
    {
        unsigned int size = hkbManualSelectorTransitionEffect::kBlockSize;
        if (pThis->m_memSizeAndFlags != 0xffff)
            size = pThis->m_memSizeAndFlags;

        void* pThreadState = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryRouter* pRouter = *(hkMemoryRouter**)((char*)pThreadState + 0x58);
        pRouter->Deallocate(pThis, size);
    }
    return pThis;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_scalar_deleting_dtor

// @f4 0x141eef190
namespace ns_hkArrayBase_hkbTransitionEffect_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkbTransitionEffect_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkbTransitionEffect_clearAndDeallocate

// @f4 0x141eef1f0
namespace ns_hkbManualSelectorTransitionEffect_canRecycleOutput {
// Constant affirmative answer for the interior-cell world location query.
bool hkbManualSelectorTransitionEffect_canRecycleOutput()
{
    return true;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_canRecycleOutput

// @f4 0x141eef200
namespace ns_hkArrayBase_hkbTransitionEffect_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkbTransitionEffect_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkbTransitionEffect_clear

// @f4 0x141eef210
namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141eef210)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkbTransitionEffect_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141eef2a0
namespace ns_hkArrayBase_hkbTransitionEffect_copyFromArray {
// src: PC_PDB_2019 0x141eef2a0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int32_t& reqNumBytesInOut);
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void** m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

hkArrayBase* target(hkArrayBase* self, hkMemoryAllocator& alloc, const hkArrayBase& other) {
    uint32_t capFlags = self->m_capacityAndFlags;
    int32_t cap = static_cast<int32_t>(capFlags & 0x3FFFFFFFu);
    if (cap < other.m_size) {
        if (static_cast<int32_t>(capFlags) >= 0) {
            alloc.blockFree(self->m_data, cap * 8);
        }
        int32_t req = other.m_size * 8;
        self->m_data = static_cast<void**>(alloc.bufAlloc(req));
        self->m_capacityAndFlags = static_cast<uint32_t>(req / 8);
    }
    int32_t n = other.m_size;
    self->m_size = n;
    void** dst = self->m_data;
    void* const* src = other.m_data;
    for (int32_t i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return self;
}
}   // namespace ns_hkArrayBase_hkbTransitionEffect_copyFromArray
