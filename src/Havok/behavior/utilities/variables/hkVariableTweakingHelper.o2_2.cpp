// Functions of Havok/behavior/utilities/variables/hkVariableTweakingHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141f54ed0
namespace ns_hkVariableTweakingHelper_ctor_hkbBehaviorGraph {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 via hklayout); no SDK .cpp exists; the real-value read hkbVariableValue_getReal is the Havok 2013 kit (projectanarchy_2013) Source/Behavior/Behavior/Variables/hkbVariableValue.inl:37-53 hkbVariableValue::get<hkReal> (HK_FORCE_INLINE, union copied verbatim) written as a free helper
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hkVariableTweakingHelper::hkVariableTweakingHelper (0x141f54ed0, 1300 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ??0hkVariableTweakingHelper@@QEAA@PEAVhkbBehaviorGraph@@@Z
// signature:  public: __cdecl hkVariableTweakingHelper::hkVariableTweakingHelper(class hkbBehaviorGraph *)
// params:     hkbBehaviorGraph * behavior
// locals:     boolInfo, intInfo, realInfo, info  (names only: the PDB facts carry no local types)
// inlined:    (none recorded)
// callee:     0x1414b0100 hkStringPtr::hkStringPtr
// callee:     0x1414b01e0 hkStringPtr::operator=
// callee:     0x1414d7200 hkArrayUtil::_reserveMore
// callee:     0x1414b0180 hkStringPtr::hkStringPtr
// callee:     0x1414b01c0 hkStringPtr::~hkStringPtr
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(void)
//   note:     hkStringPtr::operator= is a member of the shared hkStringPtr: public: class hkStringPtr & __cdecl hkStringPtr::operator=(char const *)
//   note:     hkArrayUtil::_reserveMore is a member of the shared hkArrayUtil: public: static void __cdecl hkArrayUtil::_reserveMore(class hkMemoryAllocator &,void *,int)
//   note:     hkStringPtr::hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::hkStringPtr(class hkStringPtr const &)
//   note:     hkStringPtr::~hkStringPtr is a member of the shared hkStringPtr: public: __cdecl hkStringPtr::~hkStringPtr(void)
// lines:      56 statement groups from the dev PDB line table (1.10.155 rva 0x1f54ec0, relocations only)
//   +0x00..+0x8e hkvariabletweakinghelper.cpp:28  34 ins
//   +0x8f..+0xb5 hkvariabletweakinghelper.cpp:29  11 ins
//   +0xb6..+0xc4 hkvariabletweakinghelper.cpp:31  3 ins
//   +0xc5..+0xcd hkvariabletweakinghelper.cpp:33  2 ins
//   +0xce..+0xf7 hkvariabletweakinghelper.cpp:39  9 ins
//   +0xf8..+0x101 hkvariabletweakinghelper.cpp:35  2 ins
//   +0x102..+0x10c hkvariabletweakinghelper.cpp:44  4 ins
//   +0x10d..+0x118 hkvariabletweakinghelper.cpp:46  3 ins
//   +0x119..+0x11a hkvariabletweakinghelper.cpp:48  1 ins
//   +0x11b..+0x121 hkvariabletweakinghelper.cpp:50  1 ins
//   +0x122..+0x140 hkvariabletweakinghelper.cpp:53  7 ins
//   +0x141..+0x149 hkvariabletweakinghelper.cpp:57  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x14a..+0x155 hkvariabletweakinghelper.cpp:59  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x156..+0x169 hkvariabletweakinghelper.cpp:60  4 ins
//   +0x16a..+0x16c hkvariabletweakinghelper.cpp:62  1 ins
//   +0x16d..+0x170 hkvariabletweakinghelper.cpp:61  1 ins
//   +0x171..+0x174 hkvariabletweakinghelper.cpp:60  1 ins
//   +0x175..+0x1bd hkvariabletweakinghelper.cpp:62  19 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x1be..+0x1f2 hkvariabletweakinghelper.cpp:63  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x1f3..+0x1f7 hkvariabletweakinghelper.cpp:65  1 ins
//   +0x1f8..+0x200 hkvariabletweakinghelper.cpp:71  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x201..+0x20c hkvariabletweakinghelper.cpp:73  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x20d..+0x21f hkvariabletweakinghelper.cpp:74  4 ins
//   +0x220..+0x222 hkvariabletweakinghelper.cpp:76  1 ins
//   +0x223..+0x226 hkvariabletweakinghelper.cpp:75  1 ins
//   +0x227..+0x229 hkvariabletweakinghelper.cpp:74  1 ins
//   +0x22a..+0x27d hkvariabletweakinghelper.cpp:76  22 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x27e..+0x2b2 hkvariabletweakinghelper.cpp:77  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x2b3..+0x2b7 hkvariabletweakinghelper.cpp:79  1 ins
//   +0x2b8..+0x2c0 hkvariabletweakinghelper.cpp:83  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x2c1..+0x2cc hkvariabletweakinghelper.cpp:85  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x2cd..+0x2df hkvariabletweakinghelper.cpp:86  4 ins
//   +0x2e0..+0x2e2 hkvariabletweakinghelper.cpp:88  1 ins
//   +0x2e3..+0x2e6 hkvariabletweakinghelper.cpp:87  1 ins
//   +0x2e7..+0x2e9 hkvariabletweakinghelper.cpp:86  1 ins
//   +0x2ea..+0x341 hkvariabletweakinghelper.cpp:88  22 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x342..+0x376 hkvariabletweakinghelper.cpp:89  13 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z
//   +0x377..+0x37b hkvariabletweakinghelper.cpp:91  1 ins
//   +0x37c..+0x384 hkvariabletweakinghelper.cpp:102  2 ins  calls ??0hkStringPtr@@QEAA@XZ
//   +0x385..+0x390 hkvariabletweakinghelper.cpp:104  3 ins  calls ??4hkStringPtr@@QEAAAEAV0@PEBD@Z
//   +0x391..+0x3a3 hkvariabletweakinghelper.cpp:105  4 ins
//   +0x3a4..+0x3a6 hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3a7..+0x3aa hkvariabletweakinghelper.cpp:105  1 ins
//   +0x3ab..+0x3af hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3b0..+0x3b3 hkvariabletweakinghelper.cpp:105  1 ins
//   +0x3b4..+0x3b7 hkvariabletweakinghelper.cpp:111  1 ins
//   +0x3b8..+0x3c0 hkvariabletweakinghelper.cpp:106  2 ins
//   +0x3c1..+0x3ca hkvariabletweakinghelper.cpp:107  2 ins
//   +0x3cb..+0x3d4 hkvariabletweakinghelper.cpp:108  2 ins
//   +0x3d5..+0x3d9 hkvariabletweakinghelper.cpp:109  1 ins
//   +0x3da..+0x3dd hkvariabletweakinghelper.cpp:110  1 ins
//   +0x3de..+0x3e2 hkvariabletweakinghelper.cpp:109  1 ins
//   +0x3e3..+0x44f hkvariabletweakinghelper.cpp:111  26 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??0hkStringPtr@@QEAA@AEBV0@@Z
//   +0x450..+0x49c hkvariabletweakinghelper.cpp:112  15 ins  calls ?_reserveMore@hkArrayUtil@@SAXAEAVhkMemoryAllocator@@PEAXH@Z, ??1hkStringPtr@@QEAA@XZ
//   +0x49d..+0x4b3 hkvariabletweakinghelper.cpp:39  6 ins
//   +0x4b4..+0x513 hkvariabletweakinghelper.cpp:124  32 ins
//   statement order: 28 29 31 33 39 35 44 46 48 50 53 57 59 60 62 61 60 62 63 65 71 73 74 76 75 74 76 77 79 83 85 86 88 87 86 88 89 91 102 104 105 111 105 111 105 111 106 107 108 109 110 109 111 112 39 124
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hkVariableTweakingHelper.obj  (module hkVariableTweakingHelper.obj, compiler 17.0.61030.0, build_diff relocations only, tier high)
// source:     Havok/Behavior/Utilities/Variables/hkVariableTweakingHelper.cpp
// flags:      -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH _UNICODE UNICODE
// class hdr:  Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:31
// types:      29 defined here, 19 forward-declared, 8 enums
// enums:      hkJobSpuType, hkJobType, hkbBehaviorGraph::VariableMode, hkbNode::CloneState, hkbNodeInfo::Flags, hkbNodeType, hkbStateMachine::StartStateMode, hkbStateMachine::StateMachineSelfTransitionMode (no class record: taken as enums, 4 bytes; enumerators not in the facts)
// Every field below is at its PDB offset; the checks at the end generate no code.


struct hkJob;
class hkPseudoRandomGenerator;
class hkVariableTweakingHelper;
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
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbVariableBindingSet;
struct hkbVariableBounds;
class hkbVariableInfo;
class hkbVariableValue;
class hkbVariableValueSet;
enum hkJobSpuType {};   // enumerators are not in the PDB facts
enum hkJobType {};   // enumerators are not in the PDB facts
enum hkbNodeType {};   // enumerators are not in the PDB facts
// Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:31  (size 0x88)
class hkVariableTweakingHelper
{
public:
    struct BoolVariableInfo;
    struct IntVariableInfo;
    struct RealVariableInfo;
    struct Vector4VariableInfo;
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:61  (size 0x10)
    struct BoolVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        hkBool m_value;   // 0x8
        hkBool m_tweakOn;   // 0x9
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:75  (size 0x10)
    struct IntVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        int m_value;   // 0x8
        hkBool m_tweakOn;   // 0xc
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:89  (size 0x10)
    struct RealVariableInfo
    {
        hkStringPtr m_name;   // 0x0
        float m_value;   // 0x8
        hkBool m_tweakOn;   // 0xc
    };
    // Havok/behavior/utilities/variables/hkvariabletweakinghelper.h:103  (size 0x20)
    struct Vector4VariableInfo
    {
        hkStringPtr m_name;   // 0x0
        float m_x;   // 0x8
        float m_y;   // 0xc
        float m_z;   // 0x10
        float m_w;   // 0x14
        hkBool m_tweakOn;   // 0x18
    };
    hkVariableTweakingHelper(hkbBehaviorGraph * behavior) throw();   // the target
    hkArray<hkVariableTweakingHelper::BoolVariableInfo,hkContainerHeapAllocator> m_boolVariableInfo;   // 0x0
    hkArray<hkVariableTweakingHelper::IntVariableInfo,hkContainerHeapAllocator> m_intVariableInfo;   // 0x10
    hkArray<hkVariableTweakingHelper::RealVariableInfo,hkContainerHeapAllocator> m_realVariableInfo;   // 0x20
    hkArray<hkVariableTweakingHelper::Vector4VariableInfo,hkContainerHeapAllocator> m_vector4VariableInfo;   // 0x30
    hkbBehaviorGraph* m_behavior;   // 0x40
    hkArray<int,hkContainerHeapAllocator> m_boolIndices;   // 0x48
    hkArray<int,hkContainerHeapAllocator> m_intIndices;   // 0x58
    hkArray<int,hkContainerHeapAllocator> m_realIndices;   // 0x68
    hkArray<int,hkContainerHeapAllocator> m_vector4Indices;   // 0x78
};
// havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h:16  (size 0x28)
class hkbGeneratorPartitionInfo
{
public:
    unsigned int m_boneMask[8];   // 0x0
    unsigned int m_partitionMask[1];   // 0x20
    short m_numBones;   // 0x24
    short m_numMaxPartitions;   // 0x26
};
// havok/source/behavior/behavior/node/hkbbindable.h:30  (size 0x30)
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;   // 0x10
    hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;   // 0x18
    hkBool m_areBindablesCached;   // 0x28
    hkBool m_hasEnableChanged;   // 0x29
};
// havok/source/behavior/behavior/node/hkbnode.h:191  (size 0x50)
class hkbNode : public hkbBindable
{
public:
    enum CloneState {};   // enumerators are not in the PDB facts
    unsigned __int64 m_userData;   // 0x30
    hkStringPtr m_name;   // 0x38
    unsigned short m_id;   // 0x40
    hkEnum<hkbNode::CloneState,signed char> m_cloneState;   // 0x42
    hkEnum<hkbNodeType,unsigned char> m_type;   // 0x43
    hkbNodeInfo* m_nodeInfo;   // 0x48
};
// havok/source/behavior/behavior/generator/hkbgenerator.h:25  (size 0x88)
class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorPartitionInfo m_partitionInfo;   // 0x50
    hkbGeneratorSyncInfo* m_syncInfo;   // 0x78
    char m_pad[4];   // 0x80
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:40  (size 0x1b0)
class hkbBehaviorGraph : public hkbGenerator
{
public:
    class GenerateWorkingData;
    class GlobalTransitionData;
    struct StateMachineInfo;
    enum VariableMode {};   // enumerators are not in the PDB facts
    // havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h:244  (size 0x60)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<hkbBehaviorGraph::StateMachineInfo,hkContainerHeapAllocator> m_stateMachineInfos;   // 0x10
        hkArray<int,hkContainerHeapAllocator> m_eventlessGlobalTransitionStateMachineIndices;   // 0x20
        hkPointerMap<hkbStateMachine *,int,hkContainerHeapAllocator> m_stateMachineTemplateToIndexMap;   // 0x30
        hkPointerMap<int,hkArray<int,hkContainerHeapAllocator> *,hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;   // 0x40
        hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator> m_idToStateMachineTemplateMap;   // 0x50
    };
    hkEnum<hkbBehaviorGraph::VariableMode,signed char> m_variableMode;   // 0x88
    hkArray<unsigned short,hkContainerHeapAllocator> m_uniqueIdPool;   // 0x90
    hkPointerMap<unsigned short,hkbStateMachine *,hkContainerHeapAllocator>* m_idToStateMachineTemplateMap;   // 0xa0
    hkArray<int,hkContainerHeapAllocator> m_mirroredExternalIdMap;   // 0xa8
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;   // 0xb8
    hkRefPtr<hkbGenerator> m_rootGenerator;   // 0xc0
    hkRefPtr<hkbBehaviorGraphData> m_data;   // 0xc8
    hkRefPtr<hkbBehaviorGraph> m_template;   // 0xd0
    hkbGenerator* m_rootGeneratorClone;   // 0xd8
    hkArray<hkbNodeInfo *,hkContainerHeapAllocator>* m_activeNodes;   // 0xe0
    hkRefPtr<hkbBehaviorGraph::GlobalTransitionData> m_globalTransitionData;   // 0xe8
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
    hkRefPtr<hkbSymbolIdMap> m_attributeIdMap;   // 0xf8
    hkRefPtr<hkbSymbolIdMap> m_variableIdMap;   // 0x100
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;   // 0x108
    hkbVariableValueSet* m_variableValueSet;   // 0x110
    hkPointerMap<hkbNode *,hkbNode *,hkContainerHeapAllocator>* m_nodeTemplateToCloneMap;   // 0x118
    hkPointerMap<hkbStateListener *,hkbStateListener *,hkContainerHeapAllocator>* m_stateListenerTemplateToCloneMap;   // 0x120
    hkArray<hkbNode *,hkContainerHeapAllocator> m_recentlyCreatedClones;   // 0x128
    hkbNodePartitionInfo* m_nodePartitionInfo;   // 0x138
    int m_numIntermediateOutputs;   // 0x140
    hkArray<short,hkContainerHeapAllocator> m_intermediateOutputSizes;   // 0x148
    hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator> m_jobs;   // 0x158
    hkArray<void *,hkContainerHeapAllocator> m_allPartitionMemory;   // 0x168
    hkArray<int,hkContainerHeapAllocator> m_internalToRootVariableIdMap;   // 0x178
    hkArray<int,hkContainerHeapAllocator> m_internalToCharacterCharacterPropertyIdMap;   // 0x188
    hkArray<int,hkContainerHeapAllocator> m_internalToRootAttributeIdMap;   // 0x198
    unsigned short m_nextUniqueId;   // 0x1a8
    hkBool m_isActive;   // 0x1aa
    hkBool m_isLinked;   // 0x1ab
    hkBool m_updateActiveNodes;   // 0x1ac
    hkBool m_updateActiveNodesForEnable;   // 0x1ad
    hkBool m_checkNodeValidity;   // 0x1ae
    hkBool m_stateOrTransitionChanged;   // 0x1af
};
// havok/source/behavior/behavior/variables/hkbvariablebindingset.h:25  (size 0x28)
class hkbVariableBindingSet : public hkReferencedObject
{
public:
    struct Binding;
    hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;   // 0x10
    int m_indexOfBindingToEnable;   // 0x20
    hkBool m_hasOutputBinding;   // 0x24
    hkBool m_initializedOffsets;   // 0x25
};
// havok/source/behavior/behavior/node/hkbnodeinfo.h:52  (size 0x40)
struct hkbNodeInfo
{
    enum Flags {};   // enumerators are not in the PDB facts
    hkbNode* m_nodeTemplate;   // 0x0
    hkbNode* m_nodeClone;   // 0x8
    hkbBehaviorGraph* m_behavior;   // 0x10
    hkbNode* m_rootwardmostParentClone;   // 0x18
    hkbNode* m_parentClone;   // 0x20
    hkArray<hkbNodeChildInfo,hkContainerHeapAllocator> m_activeChildren;   // 0x28
    short m_index;   // 0x38
    unsigned char m_numParents;   // 0x3a
    unsigned char m_countParents;   // 0x3b
    hkFlags<hkbNodeInfo::Flags,signed char> m_flags;   // 0x3c
};
// havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:23  (size 0xa8)
class hkbGeneratorSyncInfo
{
public:
    struct ActiveInterval;
    struct SyncPoint;
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:57  (size 0x8)
    struct SyncPoint
    {
        int m_id;   // 0x0
        float m_time;   // 0x4
    };
    // havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h:78  (size 0x14)
    struct ActiveInterval
    {
        hkbGeneratorSyncInfo::SyncPoint m_syncPoints[2];   // 0x0
        float m_fraction;   // 0x10
    };
    hkbGeneratorSyncInfo::SyncPoint m_syncPoints[16];   // 0x0
    float m_duration;   // 0x80
    float m_localTime;   // 0x84
    float m_playbackSpeed;   // 0x88
    char m_numSyncPoints;   // 0x8c
    hkBool m_isCyclic;   // 0x8d
    hkBool m_isMirrored;   // 0x8e
    hkBool m_isAdditive;   // 0x8f
    hkbGeneratorSyncInfo::ActiveInterval m_activeInterval;   // 0x90
    float m_nativePlaybackSpeed;   // 0xa4
};
// havok/source/behavior/behavior/event/hkbevent.h:22  (size 0x10)
class hkbEventBase
{
public:
    int m_id;   // 0x0
    hkbEventPayload* m_payload;   // 0x8
};
// havok/source/behavior/behavior/event/hkbevent.h:82  (size 0x18)
class hkbEvent : public hkbEventBase
{
public:
    hkbNode* m_sender;   // 0x10
};
// Havok/behavior/behavior/statemachine/hkbstatemachine.h:44  (size 0x148)
class hkbStateMachine : public hkbGenerator
{
public:
    struct ActiveTransitionInfo;
    struct DelayedTransitionInfo;
    class StateInfo;
    class TransitionInfoArray;
    enum StartStateMode {};   // enumerators are not in the PDB facts
    enum StateMachineSelfTransitionMode {};   // enumerators are not in the PDB facts
    hkbEvent m_eventToSendWhenStateOrTransitionChanges;   // 0x88
    hkRefPtr<hkbCustomIdSelector> m_startStateIdSelector;   // 0xa0
    int m_startStateId;   // 0xa8
    int m_returnToPreviousStateEventId;   // 0xac
    int m_randomTransitionEventId;   // 0xb0
    int m_transitionToNextHigherStateEventId;   // 0xb4
    int m_transitionToNextLowerStateEventId;   // 0xb8
    int m_syncVariableIndex;   // 0xbc
    int m_currentStateId;   // 0xc0
    hkBool m_wrapAroundStateId;   // 0xc4
    char m_maxSimultaneousTransitions;   // 0xc5
    hkEnum<hkbStateMachine::StartStateMode,signed char> m_startStateMode;   // 0xc6
    hkEnum<hkbStateMachine::StateMachineSelfTransitionMode,signed char> m_selfTransitionMode;   // 0xc7
    hkBool m_isActive;   // 0xc8
    hkArray<hkbStateMachine::StateInfo *,hkContainerHeapAllocator> m_states;   // 0xd0
    hkbStateMachine::TransitionInfoArray* m_wildcardTransitions;   // 0xe0
    hkPointerMap<int,int,hkContainerHeapAllocator>* m_stateIdToIndexMap;   // 0xe8
    hkArray<hkbStateMachine::ActiveTransitionInfo,hkContainerHeapAllocator> m_activeTransitions;   // 0xf0
    hkArray<unsigned char,hkContainerHeapAllocator> m_transitionFlags;   // 0x100
    hkArray<unsigned char,hkContainerHeapAllocator> m_wildcardTransitionFlags;   // 0x110
    hkArray<hkbStateMachine::DelayedTransitionInfo,hkContainerHeapAllocator> m_delayedTransitions;   // 0x120
    float m_timeInState;   // 0x130
    float m_lastLocalTime;   // 0x134
    int m_previousStateId;   // 0x138
    int m_nextStartStateIndexOverride;   // 0x13c
    hkBool m_stateOrTransitionChanged;   // 0x140
    hkBool m_echoNextUpdate;   // 0x141
    hkBool m_hasEventlessWildcardTransitions;   // 0x142
    unsigned short m_sCurrentStateIndexAndEntered;   // 0x144
};
// Havok/common/base/algorithm/pseudorandom/hkpseudorandomgenerator.h:15  (size 0x8)
class hkPseudoRandomGenerator
{
public:
    unsigned int m_seed;   // 0x0
    unsigned int m_current;   // 0x4
};
// havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h:25  (size 0x70)
class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkArray<float,hkContainerHeapAllocator> m_attributeDefaults;   // 0x10
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_variableInfos;   // 0x20
    hkArray<hkbVariableInfo,hkContainerHeapAllocator> m_characterPropertyInfos;   // 0x30
    hkArray<hkbEventInfo,hkContainerHeapAllocator> m_eventInfos;   // 0x40
    hkArray<hkbVariableBounds,hkContainerHeapAllocator> m_variableBounds;   // 0x50
    hkbVariableValueSet* m_variableInitialValues;   // 0x60
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;   // 0x68
};
// havok/source/behavior/behavior/linker/hkbsymbolidmap.h:18  (size 0x30)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    hkArray<int,hkContainerHeapAllocator> m_internalToExternalMap;   // 0x10
    hkPointerMap<int,int,hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};
// havok/source/behavior/behavior/variables/hkbvariablevalueset.h:17  (size 0x40)
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<hkbVariableValue,hkContainerHeapAllocator> m_wordVariableValues;   // 0x10
    hkArray<hkVector4f,hkContainerHeapAllocator> m_quadVariableValues;   // 0x20
    hkArray<hkRefVariant,hkContainerHeapAllocator> m_variantVariableValues;   // 0x30
};
// Havok/behavior/behavior/statemachine/hkbstatelistener.h:25  (size 0x10)
class hkbStateListener : public hkReferencedObject
{
public:
};
// Havok/behavior/behavior/multithreaded/cpu/hkbcpuutils.h:22  (size 0x10)
struct hkbNodePartitionInfo
{
    int m_cpuOutputIndex;   // 0x0
    int m_numNodesInPartition;   // 0x4
    int m_numGeneratorsInPartition;   // 0x8
    hkBool m_runOnSpu;   // 0xc
    hkBool m_requiresOwnOutput;   // 0xd
};
// havok/source/common/base/thread/jobqueue/hkjobqueue.h:60  (size 0x10)
struct hkJob
{
    unsigned char m_jobSubType;   // 0x0
    hkEnum<hkJobType,unsigned char> m_jobType;   // 0x1
    hkEnum<hkJobSpuType,unsigned char> m_jobSpuType;   // 0x2
    unsigned short m_size;   // 0x4
    short m_threadAffinity;   // 0x6
    unsigned char pad_0008[0x8];
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:25  (size 0x20)
class hkbBehaviorJob : public hkJob
{
public:
    hkbBehaviorGraph::GenerateWorkingData* m_behaviorGenerateData;   // 0x10
    unsigned char pad_0018[0x8];
};
// havok/source/behavior/behavior/generator/hkbgeneratoroutput.h:18  (size 0x10)
class hkbGeneratorOutput
{
public:
    struct Tracks;
    hkbGeneratorOutput::Tracks* m_tracks;   // 0x0
    bool m_deleteTracks;   // 0x8
};
// Havok/behavior/behavior/multithreaded/hkbbehaviorjob.h:127  (size 0x80)
class hkbGenerateNodesJob : public hkbBehaviorJob
{
public:
    struct CharacterInfo;
    struct VariableAndAttributeSetup;
    hkbGenerateNodesJob::CharacterInfo* m_characterInfo;   // 0x20
    hkbGenerateNodesJobNodeSetup* m_nodeSetups;   // 0x28
    hkbGeneratorOutput::Tracks* m_tracksTemplate;   // 0x30
    hkbGenerateNodesJob::VariableAndAttributeSetup* m_variableAndAttributeSetups;   // 0x38
    hkVector4f* m_intermediateOutputTracksBufferCpu;   // 0x40
    short* m_intermediateOutputSizesSpu;   // 0x48
    unsigned int* m_intermediateOutputTracksBufferOffsetCpu;   // 0x50
    int* m_childrenIndices;   // 0x58
    float* m_attributes;   // 0x60
    unsigned int m_intermediateOutputTotalTracksBufferSizeSpu;   // 0x68
    unsigned int m_numIntermediateOutputsCpu;   // 0x6c
    unsigned short m_tracksTemplateSizeBytes;   // 0x70
    short m_childrenIndicesSizeBytes;   // 0x72
    short m_numVariableAndAttributeSetups;   // 0x74
    unsigned short m_numAttributes;   // 0x76
    unsigned char m_numNodes;   // 0x78
    unsigned char m_numIntermediateOutputsSpu;   // 0x79
    char m_nodeSetupIndexOfRootNode;   // 0x7a
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.

struct hkbRoleAttribute
{
    short m_role;
    short m_flags;
};
class hkbVariableInfo
{
public:
    enum VariableType { VARIABLE_TYPE_INVALID = -1, VARIABLE_TYPE_BOOL = 0, VARIABLE_TYPE_INT8 = 1, VARIABLE_TYPE_INT16 = 2, VARIABLE_TYPE_INT32 = 3, VARIABLE_TYPE_REAL = 4, VARIABLE_TYPE_POINTER = 5, VARIABLE_TYPE_VECTOR3 = 6, VARIABLE_TYPE_VECTOR4 = 7, VARIABLE_TYPE_QUATERNION = 8 };
    hkbRoleAttribute m_role;   // 0x0
    hkEnum<hkbVariableInfo::VariableType,signed char> m_type;   // 0x4
};
class hkbVariableValue
{
public:
    int m_value;   // 0x0
};
class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_eventNames;   // 0x10
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_attributeNames;   // 0x20
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_variableNames;   // 0x30
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_characterPropertyNames;   // 0x40
};

// src: projectanarchy_2013 Source/Behavior/Behavior/Variables/hkbVariableValue.inl:37-53 (hkbVariableValue::get<hkReal>, HK_FORCE_INLINE)
static __forceinline float hkbVariableValue_getReal(const hkbVariableValue& v)
{
    union { float r; int i; } u;
    u.i = v.m_value;
    return u.r;
}

hkVariableTweakingHelper::hkVariableTweakingHelper(hkbBehaviorGraph* behavior) throw()
    : m_behavior(behavior)
{
    m_behavior->addReference();
    hkbBehaviorGraphData* data = m_behavior->m_data;
    if (data)
    {
        const int n = data->m_variableInfos.getSize();
        hkbBehaviorGraphStringData* strings = data->m_stringData;
        for (int i = 0; i < n; i++)
        {
            const char* name = (strings && strings->m_variableNames.getSize() > i) ? strings->m_variableNames[i].cString() : "<null>";
            switch (data->m_variableInfos[i].m_type.val())
            {
            case hkbVariableInfo::VARIABLE_TYPE_BOOL:
                {
                    BoolVariableInfo info;
                    info.m_name = name;
                    info.m_value = (m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value != 0);
                    info.m_tweakOn = false;
                    m_boolVariableInfo.pushBack(info);
                    m_boolIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_INT8:
            case hkbVariableInfo::VARIABLE_TYPE_INT16:
            case hkbVariableInfo::VARIABLE_TYPE_INT32:
                {
                    IntVariableInfo info;
                    info.m_name = name;
                    info.m_value = m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value;
                    info.m_tweakOn = false;
                    m_intVariableInfo.pushBack(info);
                    m_intIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_REAL:
                {
                    RealVariableInfo info;
                    info.m_name = name;
                    info.m_value = hkbVariableValue_getReal(m_behavior->m_variableValueSet->m_wordVariableValues[i]);
                    info.m_tweakOn = false;
                    m_realVariableInfo.pushBack(info);
                    m_realIndices.pushBack(i);
                }
                break;
            case hkbVariableInfo::VARIABLE_TYPE_VECTOR3:
            case hkbVariableInfo::VARIABLE_TYPE_VECTOR4:
            case hkbVariableInfo::VARIABLE_TYPE_QUATERNION:
                {
                    Vector4VariableInfo info;
                    info.m_name = name;
                    const hkVector4f& v = m_behavior->m_variableValueSet->m_quadVariableValues[m_behavior->m_variableValueSet->m_wordVariableValues[i].m_value];
                    info.m_x = v(0);
                    info.m_y = v(1);
                    info.m_z = v(2);
                    info.m_w = v(3);
                    info.m_tweakOn = false;
                    m_vector4VariableInfo.pushBack(info);
                    m_vector4Indices.pushBack(i);
                }
                break;
            default:
                break;
            }
        }
    }
}
}   // namespace ns_hkVariableTweakingHelper_ctor_hkbBehaviorGraph
