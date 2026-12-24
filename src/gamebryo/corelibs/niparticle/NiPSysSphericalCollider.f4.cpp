// Functions of gamebryo/corelibs/niparticle/NiPSysSphericalCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>

// @f4 0x141c79ad0
namespace ns_NiPSysSphericalCollider_CreateClone {
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x141c79ad0
class NiCloningProcess;class NiPSysSpawnModifier;class NiAVObject;class NiObject{public:virtual ~NiObject();long refs;unsigned fC;};class NiPSysCollider:public NiObject{public:void*f10;void*f18;void*f20;void*f28;void*f30;void*f38;void CopyMembers(NiPSysCollider*,NiCloningProcess&);};class NiPoint3{public:float x,y,z;};class NiTransform{public:float matrix[3][4];NiPoint3 translation;float scale;};class NiPSysSphericalCollider:public NiPSysCollider{public:NiAVObject*m_pkColliderObj;float m_fRadius,m_fScaledRadius,m_fRadiusSq;NiPoint3 m_kPosition;NiTransform m_kLastColliderTransform,m_kLastPSysTransform;NiPSysSphericalCollider(float,bool,bool,NiPSysSpawnModifier*,NiAVObject*,float);virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* NiPSysSphericalCollider::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3e);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NiPSysSphericalCollider),0,false);NiPSysSphericalCollider*result=memory?new(memory)NiPSysSphericalCollider(1.f,false,false,0,0,1.f):0;CopyMembers(result,kCloning);result->m_fRadius=m_fRadius;return result;}
}   // namespace ns_NiPSysSphericalCollider_CreateClone
