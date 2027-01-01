// Functions of gamebryo/corelibs/nimain/NiIntegersExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bc43c0  gamebryo/corelibs/nimain/NiIntegersExtraData.cpp:86
// src: checked FO4 clone template; target RTTI identifies NiIntegersExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
struct NiCloningProcess;struct Ctor_NiExtraData_ctor{virtual ~Ctor_NiExtraData_ctor();void* field8;void* field10;Ctor_NiExtraData_ctor();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor*,NiCloningProcess*);};struct NiIntegersExtraData:Ctor_NiExtraData_ctor{unsigned count;int* data;NiIntegersExtraData(){data=0;count=0;}virtual ~NiIntegersExtraData();void CopyMembers(NiIntegersExtraData*,NiCloningProcess*);NiIntegersExtraData* CreateClone(NiCloningProcess&);};
NiIntegersExtraData* NiIntegersExtraData::CreateClone(NiCloningProcess& kCloning){Tag tag(0x3c);void* memory=MemoryManager::Instance().Allocate(sizeof(NiIntegersExtraData),0,false);NiIntegersExtraData* result=memory?new(memory)NiIntegersExtraData:0;CopyMembers(result,&kCloning);return result;}
