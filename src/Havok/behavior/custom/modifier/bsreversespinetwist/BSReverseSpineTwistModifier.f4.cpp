// Functions of Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hkbGeneratorOutput.h"

// @f4 0x141f73b70  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:52
namespace ns_BSReverseSpineTwistModifier_ctor {
enum hkbNodeType { HKB_NODE_TYPE_BS_REVERSE_SPINE_TWIST = 0x78 };

class hkbNode : public hkReferencedObject {
public:
    char pad_hkbNode[0x50 - sizeof(hkReferencedObject)];
    hkbNode(hkbNodeType type);
};

class __declspec(novtable) hkbModifier : public hkbNode {
public:
    hkBool m_enable;
    char pad51[7];
    hkbModifier(hkbNodeType type) : hkbNode(type), m_enable(true) {}
};

unsigned char* BSSpringState_ctor(unsigned char* p);

struct BSSpringState {
    unsigned char m_data[0x18];
    BSSpringState() {
        BSSpringState_ctor(m_data);
    }
};

class BSReverseSpineTwistModifier : public hkbModifier {
public:
    hkBool m_isAdditive;
    char pad59;
    hkInt16 m_COMIndex;
    hkInt16 m_Bone0Index;
    char pad5e[2];
    hkVector4f m_Bone0Translate;
    hkQuaternionf m_Bone0Rotate;
    hkInt16 m_Bone1Index;
    char pad82[14];
    hkVector4f m_Bone1Translate;
    hkQuaternionf m_Bone1Rotate;
    hkInt16 m_Bone2Index;
    char padb2[2];
    float m_RunSpeed;
    float m_WalkSpeed;
    float m_MaxZRotationRun;
    float m_MaxZRotationWalk;
    float m_MaxTurnDeltaRun;
    float m_MaxTurnDeltaWalk;
    int m_IN_Speed;
    BSSpringState m_d0;
    hkArray<int> m_parentOfBone0ToCOMIndices;

    BSReverseSpineTwistModifier();
    virtual ~BSReverseSpineTwistModifier();
};

BSReverseSpineTwistModifier::BSReverseSpineTwistModifier()
    : hkbModifier(HKB_NODE_TYPE_BS_REVERSE_SPINE_TWIST)
    , m_isAdditive(true)
    , m_COMIndex(-1)
    , m_Bone0Index(-1)
    , m_Bone0Translate(0.0f, 0.0f, 0.0f, 0.0f)
    , m_Bone0Rotate(0.0f, 0.0f, 0.0f, 1.0f)
    , m_Bone1Index(-1)
    , m_Bone1Translate(0.0f, 0.0f, 0.0f, 0.0f)
    , m_Bone1Rotate(0.0f, 0.0f, 0.0f, 1.0f)
    , m_Bone2Index(-1)
    , m_RunSpeed(400.0f)
    , m_WalkSpeed(80.0f)
    , m_MaxZRotationRun(30.0f)
    , m_MaxZRotationWalk(30.0f)
    , m_MaxTurnDeltaRun(90.0f)
    , m_MaxTurnDeltaWalk(90.0f)
    , m_IN_Speed(0)
{
}
}   // namespace ns_BSReverseSpineTwistModifier_ctor

// @f4 0x141f73cd0  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:76
namespace ns_BSReverseSpineTwistModifier_activate {
// src: PC_PDB_2019 0x141f741a0
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:static unsigned ReferenceCount(long bits){return (unsigned short)bits;}virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);PackedReferenceCount finalCount;finalCount.bits=after;if(finalCount.fields.references==0)DeleteThis();}}};
class hkaSkeleton:public hkReferencedObject{public:void*m_name;short*parents;int parentCount;unsigned unk24;void*f28;void*f30;void*referencePose;};
template<class T>class hkRefPtr{public:T*m_pntr;hkRefPtr(T*value=0):m_pntr(value){if(m_pntr)m_pntr->Add();}hkRefPtr(const hkRefPtr&other){if(other.m_pntr)other.m_pntr->Add();m_pntr=other.m_pntr;}~hkRefPtr(){if(m_pntr)m_pntr->Drop();}};
class hkbCharacterSetup{public:void*f0;void*f8;void*m_retargetingSkeletonMappers_m_data;void*f18;hkRefPtr<hkaSkeleton>m_animationSkeleton;};class hkbCharacter{public:void*f0;void*f8;void*m_nearbyCharacters_m_data;void*f18;unsigned __int64 m_userData;void*f28;void*m_generatorOutput;void*m_name;void*m_ragdollDriver;void*m_ragdollInterface;void*m_characterControllerDriver;void*m_footIkDriver;void*m_handIkDriver;void*m_dockingDriver;void*m_aiControlDriver; hkbCharacterSetup*m_setup;};
class hkbContext{public:hkbCharacter*m_character;};
extern unsigned char hkContainerHeapAllocator_s_alloc;void hkArrayUtil_reserve(unsigned*,void*,void*,int,int);void hkArrayUtil_reserveMore(void*,void*,int);
struct hkArray_short{short*m_data;int m_size,m_capacityAndFlags;void Append(short value){if(m_size==(m_capacityAndFlags&0x3fffffff))hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc,this,2);m_data[m_size++]=value;}};
class BSReverseSpineTwistModifier{public:virtual void activate(const hkbContext&);void*unk8;void*m_variableBindingSet;void*m_cachedBindables_m_data;void*unk20;void*unk28;unsigned __int64 m_userData;void*m_name;void*unk40;void*m_nodeInfo;void*unk50;bool m_isAdditive;unsigned char unk59;short m_COMIndex,m_Bone0Index;unsigned short unk5e;float m_Bone0Translate[4],m_Bone0Rotate[4];short m_Bone1Index;unsigned short unk82;unsigned unk84;void*unk88;float m_Bone1Translate[4],m_Bone1Rotate[4];short m_Bone2Index;unsigned short unkb2;float m_RunSpeed,m_WalkSpeed,m_MaxZRotationRun,m_MaxZRotationWalk,m_MaxTurnDeltaRun,m_MaxTurnDeltaWalk,m_IN_Speed;float m_SpringZ[6];hkArray_short m_parentOfBone0ToCOMIndices;};
// src: PC_PDB_2019 0x141f73cd0
void BSReverseSpineTwistModifier::activate(const hkbContext&context){unsigned result;hkaSkeleton*skeleton=(context.m_character&&context.m_character->m_setup?context.m_character->m_setup->m_animationSkeleton:hkRefPtr<hkaSkeleton>()).m_pntr;if(skeleton){int count=skeleton->parentCount;if(m_COMIndex>=0&&m_Bone0Index>=0&&m_Bone1Index>=0&&m_Bone2Index>=0&&m_COMIndex<count&&m_Bone0Index<count&&m_Bone1Index<count&&m_Bone2Index<count){int parent=skeleton->parents[m_Bone0Index];hkArray_short&array=m_parentOfBone0ToCOMIndices;int cap=array.m_capacityAndFlags&0x3fffffff;if(cap<count)hkArrayUtil_reserve(&result,&hkContainerHeapAllocator_s_alloc,&array,count<cap*2?cap*2:count,2);while(parent!=m_COMIndex&&parent>-1){if(array.m_size==(array.m_capacityAndFlags&0x3fffffff))hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc,&array,2);array.m_data[array.m_size++]=(short)parent;parent=skeleton->parents[parent];}}}}
}   // namespace ns_BSReverseSpineTwistModifier_activate

// @f4 0x141f741a0  Havok/behavior/custom/modifier/bsreversespinetwist/BSReverseSpineTwistModifier.cpp:169
namespace ns_BSReverseSpineTwistModifier_modify {
// src: PC_PDB_2019 0x141f741a0
union PackedReferenceCount{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;};
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();PackedReferenceCount count;void Add(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void Drop(){if(count.words.size){long before,after;do{before=count.bits;PackedReferenceCount next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
class hkaSkeleton:public hkReferencedObject{public:void*m_name;void*f18;void*f20;void*f28;void*f30;void*referencePose;};
template<class T>class hkRefPtr{public:T*m_pntr;hkRefPtr(T*value=0):m_pntr(value){if(m_pntr)m_pntr->Add();}hkRefPtr(const hkRefPtr&other){if(other.m_pntr)other.m_pntr->Add();m_pntr=other.m_pntr;}~hkRefPtr(){if(m_pntr)m_pntr->Drop();}};
class hkbCharacterSetup{public:void*f0;void*f8;void*m_retargetingSkeletonMappers_m_data;void*f18;hkRefPtr<hkaSkeleton>m_animationSkeleton;};class hkbCharacter{public:void*f0;void*f8;void*m_nearbyCharacters_m_data;void*f18;unsigned __int64 m_userData;void*f28;void*m_generatorOutput;void*m_name;void*m_ragdollDriver;void*m_ragdollInterface;void*m_characterControllerDriver;void*m_footIkDriver;void*m_handIkDriver;void*m_dockingDriver;void*m_aiControlDriver; hkbCharacterSetup*m_setup;};
class hkbContext{public:hkbCharacter*m_character;};class BSReverseSpineTwistModifier;
void BSReverseSpineTwistModifierUtils_modifyInternal(BSReverseSpineTwistModifier*,hkbGeneratorOutput*,void*);
class BSReverseSpineTwistModifier{public:virtual void modify(const hkbContext&,hkbGeneratorOutput&);};
void BSReverseSpineTwistModifier::modify(const hkbContext&context,hkbGeneratorOutput&inOut){hkaSkeleton*skeleton=(context.m_character&&context.m_character->m_setup?context.m_character->m_setup->m_animationSkeleton:hkRefPtr<hkaSkeleton>()).m_pntr;if(skeleton)BSReverseSpineTwistModifierUtils_modifyInternal(this,&inOut,skeleton->referencePose);}
}   // namespace ns_BSReverseSpineTwistModifier_modify
