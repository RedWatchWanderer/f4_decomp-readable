// Functions of Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f68ec0
namespace ns_BSLimbCycleModifier_ctor_BSLimbCycleModifier {
// src: PC_PDB_2019 0x141f68ec0
class hkReferencedObject{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void Release();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void AddReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;++next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);}}void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)Release();}}};
template<class T>class hkRefPtr{public:T* value;hkRefPtr(){}hkRefPtr(const hkRefPtr&other):value(0){T*next=other.value;if(next)next->AddReference();if(value)value->RemoveReference();value=next;}hkRefPtr&operator=(const hkRefPtr&other){T*next=other.value;if(next)next->AddReference();if(value)value->RemoveReference();value=next;return*this;}};
class hkbNode{public:virtual ~hkbNode();void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;protected:hkbNode(const hkbNode&);};
class hkbModifier:public hkbNode{public:bool enable;hkbModifier(const hkbModifier&other):hkbNode(other),enable(other.enable){}virtual ~hkbModifier();};
class hkbEventProperty{public:int id;hkRefPtr<hkReferencedObject>payload;};template<class T>class hkArray{public:T*data;int count;unsigned capacity;void Init(){data=0;count=0;capacity=0x80000000;}};class BSLimbCycleModifier:public hkbModifier{public:hkRefPtr<hkReferencedObject>m_limbBoneIndexA;hkbEventProperty m_EventCycleLeft,m_EventCycleRight,m_EventCycleReset;hkArray<hkArray<short> >m_boneChainIndexA;short m_iFrontIndex;virtual ~BSLimbCycleModifier();BSLimbCycleModifier(const BSLimbCycleModifier&);};
BSLimbCycleModifier::BSLimbCycleModifier(const BSLimbCycleModifier&arCopy):hkbModifier(arCopy){if(arCopy.m_limbBoneIndexA.value)arCopy.m_limbBoneIndexA.value->AddReference();m_limbBoneIndexA.value=arCopy.m_limbBoneIndexA.value;
m_EventCycleLeft.id=arCopy.m_EventCycleLeft.id;m_EventCycleLeft.payload.value=0;{hkReferencedObject*next=arCopy.m_EventCycleLeft.payload.value;if(next)next->AddReference();if(m_EventCycleLeft.payload.value)m_EventCycleLeft.payload.value->RemoveReference();m_EventCycleLeft.payload.value=next;}
m_EventCycleRight.id=arCopy.m_EventCycleRight.id;m_EventCycleRight.payload.value=0;{hkReferencedObject*next=arCopy.m_EventCycleRight.payload.value;if(next)next->AddReference();if(m_EventCycleRight.payload.value)m_EventCycleRight.payload.value->RemoveReference();m_EventCycleRight.payload.value=next;}
m_EventCycleReset.id=arCopy.m_EventCycleReset.id;m_EventCycleReset.payload.value=0;{hkReferencedObject*next=arCopy.m_EventCycleReset.payload.value;if(next)next->AddReference();if(m_EventCycleReset.payload.value)m_EventCycleReset.payload.value->RemoveReference();m_EventCycleReset.payload.value=next;}
m_boneChainIndexA.Init();m_iFrontIndex=arCopy.m_iFrontIndex;}
}   // namespace ns_BSLimbCycleModifier_ctor_BSLimbCycleModifier
