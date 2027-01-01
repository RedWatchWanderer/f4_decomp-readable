// Functions of gamebryo/corelibs/niparticle/NiPSysSphericalCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiTransform.h"
#include "NiPoint3.h"
#include "NiObject.h"
#include <new>
#include "NiAVObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiPSysSpawnModifier.h"
#include "types/NiPSysCollider.h"
#include "MemoryManager.h"

// @f4 0x141c79ad0  gamebryo/corelibs/niparticle/NiPSysSphericalCollider.cpp:178
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
// src: PC_PDB_2019 0x141c79ad0
class NiPSysSphericalCollider:public NiPSysCollider{public:NiAVObject*m_pkColliderObj;float m_fRadius,m_fScaledRadius,m_fRadiusSq;NiPoint3 m_kPosition;NiTransform m_kLastColliderTransform,m_kLastPSysTransform;NiPSysSphericalCollider(float,bool,bool,NiPSysSpawnModifier*,NiAVObject*,float);virtual NiObject*CreateClone(NiCloningProcess&);};
NiObject* NiPSysSphericalCollider::CreateClone(NiCloningProcess&kCloning){Tag tag(0x3e);void*memory=MemoryManager::Instance().Allocate(sizeof(NiPSysSphericalCollider),0,false);NiPSysSphericalCollider*pkObject=memory?new(memory)NiPSysSphericalCollider(1.f,false,false,0,0,1.f):0;CopyMembers(pkObject,kCloning);pkObject->m_fRadius=m_fRadius;return pkObject;}
