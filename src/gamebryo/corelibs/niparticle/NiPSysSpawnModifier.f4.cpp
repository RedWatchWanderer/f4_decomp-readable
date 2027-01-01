// Functions of gamebryo/corelibs/niparticle/NiPSysSpawnModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141c78cd0  gamebryo/corelibs/niparticle/NiPSysSpawnModifier.cpp:249
// src: checked FO4 clone template; target RTTI identifies NiPSysSpawnModifier. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
struct NiCloningProcess;struct Ctor_NiPSysModifier_ctor{virtual ~Ctor_NiPSysModifier_ctor();void* field8;void* field10;void* field18;void* field20;void* field28;Ctor_NiPSysModifier_ctor();void NiPSysModifier_CopyMembers(Ctor_NiPSysModifier_ctor*,NiCloningProcess*);};
struct NiPSysSpawnModifier:Ctor_NiPSysModifier_ctor{unsigned short m_usNumSpawnGenerations,field32;float m_fPercentageSpawned;unsigned short m_usMinNumToSpawn,m_usMaxNumToSpawn;unsigned m_fSpawnSpeedChaos,m_fSpawnDirChaos,m_fLifeSpan,m_fLifeSpanVar;NiPSysSpawnModifier():m_usNumSpawnGenerations(1),m_fPercentageSpawned(1.f),m_usMinNumToSpawn(1),m_usMaxNumToSpawn(1),m_fSpawnSpeedChaos(0),m_fSpawnDirChaos(0),m_fLifeSpan(0),m_fLifeSpanVar(0){}virtual ~NiPSysSpawnModifier();NiPSysSpawnModifier* CreateClone(NiCloningProcess&);};
NiPSysSpawnModifier* NiPSysSpawnModifier::CreateClone(NiCloningProcess& kCloning){Tag tag(0x3e);void* memory=MemoryManager::Instance().Allocate(sizeof(NiPSysSpawnModifier),0,false);NiPSysSpawnModifier* result=memory?new(memory)NiPSysSpawnModifier:0;NiPSysModifier_CopyMembers(result,&kCloning);result->m_usNumSpawnGenerations=m_usNumSpawnGenerations;result->m_fPercentageSpawned=m_fPercentageSpawned;result->m_usMinNumToSpawn=m_usMinNumToSpawn;result->m_usMaxNumToSpawn=m_usMaxNumToSpawn;result->m_fSpawnSpeedChaos=m_fSpawnSpeedChaos;result->m_fSpawnDirChaos=m_fSpawnDirChaos;result->m_fLifeSpan=m_fLifeSpan;result->m_fLifeSpanVar=m_fLifeSpanVar;return result;}
