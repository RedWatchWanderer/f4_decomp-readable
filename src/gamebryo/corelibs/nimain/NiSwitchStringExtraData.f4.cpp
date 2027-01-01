// Functions of gamebryo/corelibs/nimain/NiSwitchStringExtraData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x141bd53a0  gamebryo/corelibs/nimain/NiSwitchStringExtraData.cpp:84
// src: checked FO4 clone template; target RTTI identifies NiSwitchStringExtraData. Field defaults, base constructor/copy bindings and TLS category recovered independently.
extern __declspec(thread) unsigned etMemContextS;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS){etMemContextS=v;}~Tag(){etMemContextS=old;}};struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};
struct NiCloningProcess;struct Ctor_NiExtraData_ctor{virtual ~Ctor_NiExtraData_ctor();void* field8;void* field10;Ctor_NiExtraData_ctor();void NiExtraData_CopyMembers(Ctor_NiExtraData_ctor*,NiCloningProcess*);};struct NiSwitchStringExtraData:Ctor_NiExtraData_ctor{unsigned count;const char** data;int selected;NiSwitchStringExtraData(){data=0;count=0;selected=-1;}virtual ~NiSwitchStringExtraData();void CopyMembers(NiSwitchStringExtraData*,NiCloningProcess*);NiSwitchStringExtraData* CreateClone(NiCloningProcess&);};
NiSwitchStringExtraData* NiSwitchStringExtraData::CreateClone(NiCloningProcess& kCloning){Tag tag(0x3c);void* memory=MemoryManager::Instance().Allocate(sizeof(NiSwitchStringExtraData),0,false);NiSwitchStringExtraData* result=memory?new(memory)NiSwitchStringExtraData:0;CopyMembers(result,&kCloning);return result;}
